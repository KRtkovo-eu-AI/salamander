// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Read Canon CIFF camera and capture records. | Preserve original CRW shooting details independently of the Windows codec. | | GPT-6 (Codex) |

#include "RawExif.h"

#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <libexif/exif-utils.h>

typedef struct
{
    LONGLONG begin, size;
} CiffRange;

// Each CIFF heap ends with a relative pointer to its record table. Out-of-line
// values live in the data area preceding that table; inline values occupy
// the last eight bytes of the ten-byte record itself.
static BOOL find_record(HANDLE file, ExifByteOrder order, CiffRange heap, unsigned tag, CiffRange* result)
{
    BYTE pointer[4], countBytes[2];
    if (heap.size < 6 || !exif_read_at(file, heap.begin + heap.size - 4, pointer, 4))
        return FALSE;
    DWORD table = exif_get_long(pointer, order);
    if (table > heap.size - 6 || !exif_read_at(file, heap.begin + table, countBytes, 2))
        return FALSE;
    unsigned count = exif_get_short(countBytes, order);
    DWORD bytes = count * 10;
    if (!count || bytes > heap.size - table - 6)
        return FALSE;
    BYTE* records = malloc(bytes);
    if (!records)
        return FALSE;
    BOOL found = FALSE;
    if (exif_read_at(file, heap.begin + table + 2, records, bytes))
    {
        for (unsigned i = 0; i < count; ++i)
        {
            const BYTE* record = records + 10 * i;
            unsigned type = exif_get_short(record, order);
            if (type == (tag | 0x4000))
            {
                result->begin = heap.begin + table + 2 + i * 10 + 2;
                result->size = 8;
            }
            else if (type == tag)
            {
                DWORD size = exif_get_long(record + 2, order);
                DWORD offset = exif_get_long(record + 6, order);
                if (!size || offset > table || size > table - offset)
                    continue;
                result->begin = heap.begin + offset;
                result->size = size;
            }
            else
                continue;
            found = TRUE;
            break;
        }
    }
    free(records);
    return found;
}

static void add_value(ExifContent* content, ExifTag tag, ExifFormat format, const void* value, unsigned size)
{
    ExifEntry* entry = exif_entry_new();
    if (!entry)
        return;
    entry->data = malloc(size);
    if (entry->data)
    {
        memcpy(entry->data, value, size);
        entry->tag = tag;
        entry->format = format;
        entry->components = size / exif_format_get_size(format);
        entry->size = size;
        exif_content_add_entry(content, entry);
    }
    exif_entry_unref(entry);
}

// Canon CIFF ShotInfo contains the actual shutter value at word 22, after
// the length word at index 0. Canon encodes whole APEX stops in units of 32
// and uses 12 and 20 for the one-third and two-third stop settings.
static void add_exposure(ExifData* data, int code)
{
    int magnitude = abs(code);
    int fraction = magnitude % 32;
    double fractionalStops = fraction / 32.0;
    if (fraction == 12)
        fractionalStops = 1.0 / 3;
    else if (fraction == 20)
        fractionalStops = 2.0 / 3;
    double stops = magnitude / 32 + fractionalStops;
    double seconds = exp2(code >= 0 ? -stops : stops);
    if (!(seconds >= 0.000001 && seconds <= UINT_MAX / 1000000.0))
        return;
    ExifRational exposure = {(ExifLong)(seconds * 1000000.0 + 0.5), 1000000};
    BYTE bytes[8];
    exif_set_rational(bytes, exif_data_get_byte_order(data), exposure);
    add_value(data->ifd[EXIF_IFD_EXIF], EXIF_TAG_EXPOSURE_TIME, EXIF_FORMAT_RATIONAL, bytes, sizeof(bytes));
}

ExifData* read_ciff_exif(HANDLE file)
{
    LARGE_INTEGER size;
    BYTE header[14];
    if (!GetFileSizeEx(file, &size) || !exif_read_at(file, 0, header, sizeof(header)) ||
        memcmp(header + 6, "HEAPCCDR", 8))
        return NULL;
    ExifByteOrder order;
    if (!memcmp(header, "II", 2))
        order = EXIF_BYTE_ORDER_INTEL;
    else if (!memcmp(header, "MM", 2))
        order = EXIF_BYTE_ORDER_MOTOROLA;
    else
        return NULL;

    DWORD start = exif_get_long(header + 2, order);
    CiffRange root = {start, size.QuadPart - start}, props, directory, field;
    if (start < 26 || !find_record(file, order, root, 0x300a, &props))
        return NULL;
    ExifData* data = exif_data_new();
    if (!data)
        return NULL;
    exif_data_set_byte_order(data, order);
    if (find_record(file, order, props, 0x2807, &directory) &&
        find_record(file, order, directory, 0x080a, &field))
    {
        char names[256];
        DWORD length = (DWORD)min(field.size, sizeof(names));
        if (exif_read_at(file, field.begin, names, length))
        {
            const char* endMake = memchr(names, '\0', length);
            if (endMake && endMake != names)
            {
                unsigned makeSize = (unsigned)(endMake + 1 - names);
                add_value(data->ifd[EXIF_IFD_0], EXIF_TAG_MAKE, EXIF_FORMAT_ASCII, names, makeSize);
                const char* model = endMake + 1;
                const char* endModel = memchr(model, '\0', length - makeSize);
                if (endModel && model != endModel)
                    add_value(data->ifd[EXIF_IFD_0], EXIF_TAG_MODEL, EXIF_FORMAT_ASCII, model,
                              (unsigned)(endModel + 1 - model));
            }
        }
    }
    BYTE captured[12];
    if (find_record(file, order, props, 0x180e, &field) && field.size >= sizeof(captured) &&
        exif_read_at(file, field.begin, captured, sizeof(captured)))
    {
        const __time64_t timestamp = exif_get_long(captured, order);
        ExifSLong zoneOffset = exif_get_slong(captured + 4, order);
        ExifLong zoneInfo = exif_get_long(captured + 8, order);
        // A camera with no recorded time zone stores its displayed clock here.
        // A zero offset gives the same clock. Defer other offsets to the codec.
        if (timestamp && (!zoneInfo || !zoneOffset))
        {
            struct tm clock;
            char date[20];
            if (!_gmtime64_s(&clock, &timestamp) && strftime(date, sizeof(date), "%Y:%m:%d %H:%M:%S", &clock))
                add_value(data->ifd[EXIF_IFD_EXIF], EXIF_TAG_DATE_TIME_ORIGINAL, EXIF_FORMAT_ASCII, date, sizeof(date));
        }
    }
    BYTE shotInfo[46];
    if (find_record(file, order, props, 0x300b, &directory) &&
        find_record(file, order, directory, 0x102a, &field) && field.size >= sizeof(shotInfo) &&
        exif_read_at(file, field.begin, shotInfo, sizeof(shotInfo)))
    {
        unsigned length = exif_get_short(shotInfo, order);
        if (length >= sizeof(shotInfo) && length <= field.size)
            add_exposure(data, exif_get_sshort(shotInfo + 22 * 2, order));
    }
    if (data->ifd[EXIF_IFD_0]->count || data->ifd[EXIF_IFD_EXIF]->count)
        return data;
    exif_data_unref(data);
    return NULL;
}
