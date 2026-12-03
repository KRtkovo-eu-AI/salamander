// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Read RAW photo directories and Fujifilm EXIF previews | Show camera metadata from multiple manufacturers | | GPT-6 |
// | 2026-12-03 | Read Canon CR3 metadata boxes | Display the original RAW photo's EXIF tags | | GPT-6 |

#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <limits.h>
#include <crtdbg.h>

#include "exif.h"
#include "RawExif.h"
#include <libexif/exif-loader.h>
#include <libexif/exif-utils.h>
#include <libjpeg/jpeg-data.h>

#ifndef ARRAYSIZE
#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))
#endif

#pragma warning(push)
#pragma warning(disable : 4267) // FIXME_X64 - warning temporarily suppressed, fix it
#pragma warning(disable : 4133) // FIXME_X64 - warning temporarily suppressed, fix it

//
// Global variables
//

HINSTANCE HInstance = NULL; // Handle to this DLL itself.

struct CEnumData
{
    EXIFENUMPROC EnumFunc;
    LPARAM LParam;
};

BOOL WINAPI
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{

    if (dwReason == DLL_PROCESS_ATTACH)
    {
        HInstance = hInstance;
    }
    else if (dwReason == DLL_PROCESS_DETACH)
    {
        FreeTranslations();
    }
    return TRUE;
}

static void
show_entry(ExifEntry* entry, void* data)
{
    struct CEnumData* enumData = (struct CEnumData*)data;
    char value[256];
    ExifIfd ifd = exif_entry_get_ifd(entry);

    exif_entry_get_value(entry, value, sizeof(value));
    if (entry->tag == EXIF_TAG_MAKE || entry->tag == EXIF_TAG_MODEL)
    {
        size_t length = strlen(value);
        while (length && value[length - 1] == ' ')
            value[--length] = '\0';
    }
    enumData->EnumFunc(entry->tag,
                       exif_tag_get_title_in_ifd(entry->tag, ifd),
                       exif_tag_get_description_in_ifd(entry->tag, ifd),
                       value,
                       enumData->LParam);
}

static void
show_ifd(ExifContent* content, void* data)
{
    exif_content_foreach_entry(content, show_entry, data);
}

static BOOL
enumerate_exif_data(ExifData* ed, EXIFENUMPROC enumFunc, LPARAM lParam)
{
    if (!ed)
        return FALSE;

    ExifMnoteData* md = exif_data_get_mnote_data(ed);

    struct CEnumData data;
    data.EnumFunc = enumFunc;
    data.LParam = lParam;

    exif_data_foreach_content(ed, show_ifd, &data);

    if (md)
    {
        int c, i;
        unsigned prevId = -1, cnt = 0x1000;

        c = exif_mnote_data_count(md);
        for (i = 0; i < c; i++)
        {

            char val[256];
            const char* title;

            exif_mnote_data_get_value(md, i, val, sizeof(val));
            title = exif_mnote_data_get_title(md, i);
            // ignore unknown parts of Canon makernote
            if (title)
            {
                // We need the tag number to let the user highlight tags
                // he/she is interested in.
                // 0x5678 is a proprierary shift that helps us to distinguish mnote from ordinary tags
                unsigned int id = exif_mnote_data_get_id(md, i) + 0x5678;
                // There are multiple 'Settings (first part)' & 'Settings (second part)' values coming from Canon
                // We attempt here to give a unique ID to each of them.
                if (id == prevId)
                {
                    id += cnt++;
                }
                else
                {
                    prevId = id;
                }

                enumFunc(id, title, exif_mnote_data_get_description(md, i), val, lParam);
            }
        }
    }

    exif_data_unref(ed);

    return TRUE;
}

static wchar_t*
duplicate_extended_length_path(const wchar_t* path)
{
    if (!path || !*path)
        return NULL;

    if ((wcslen(path) >= 4) && (wcsncmp(path, L"\\\\?\\", 4) == 0))
        return _wcsdup(path);

    size_t length = wcslen(path);
    if (length < MAX_PATH)
        return _wcsdup(path);

    if ((length >= 2) && (wcsncmp(path, L"\\\\", 2) == 0))
    {
        const wchar_t prefix[] = L"\\\\?\\UNC\\";
        size_t prefixLen = ARRAYSIZE(prefix) - 1;
        size_t total = prefixLen + length - 2 + 1;
        wchar_t* extended = (wchar_t*)malloc(total * sizeof(wchar_t));
        if (!extended)
            return NULL;
        wcscpy(extended, prefix);
        wcscat(extended, path + 2);
        return extended;
    }

    const wchar_t prefix[] = L"\\\\?\\";
    size_t prefixLen = ARRAYSIZE(prefix) - 1;
    size_t total = prefixLen + length + 1;
    wchar_t* extended = (wchar_t*)malloc(total * sizeof(wchar_t));
    if (!extended)
        return NULL;

    wcscpy(extended, prefix);
    wcscat(extended, path);
    return extended;
}

typedef struct
{
    LONGLONG begin, end;
} BoxRange;

BOOL exif_read_at(HANDLE file, LONGLONG offset, void* buffer, DWORD size)
{
    LARGE_INTEGER position;
    DWORD read;
    position.QuadPart = offset;
    return SetFilePointerEx(file, position, NULL, FILE_BEGIN) &&
           ReadFile(file, buffer, size, &read, NULL) && read == size;
}

// ISO media box lengths include the header. Each search stays inside its parent
// and skips payloads (including the RAW image) by their declared length.
static BOOL find_box(HANDLE file, BoxRange parent, const char type[4],
                     const BYTE* uuid, BoxRange* contents)
{
    LONGLONG offset = parent.begin;
    while (parent.end - offset >= 8)
    {
        BYTE header[8];
        if (!exif_read_at(file, offset, header, sizeof(header)))
            break;
        ULONGLONG length = exif_get_long(header, EXIF_BYTE_ORDER_MOTOROLA);
        LONGLONG headerSize = 8;
        if (length == 1)
        {
            BYTE extended[8];
            if (parent.end - offset < 16 || !exif_read_at(file, offset + 8, extended, sizeof(extended)))
                break;
            length = ((ULONGLONG)exif_get_long(extended, EXIF_BYTE_ORDER_MOTOROLA) << 32) |
                     exif_get_long(extended + 4, EXIF_BYTE_ORDER_MOTOROLA);
            headerSize = 16;
        }
        else if (length == 0)
            length = parent.end - offset;
        if (length < (ULONGLONG)headerSize || length > (ULONGLONG)(parent.end - offset))
            break;

        LONGLONG begin = offset + headerSize;
        offset += (LONGLONG)length;
        if (memcmp(header + 4, type, 4))
            continue;
        if (uuid)
        {
            BYTE id[16];
            if (offset - begin < sizeof(id) || !exif_read_at(file, begin, id, sizeof(id)) ||
                memcmp(id, uuid, sizeof(id)))
                continue;
            begin += sizeof(id);
        }
        contents->begin = begin;
        contents->end = offset;
        return TRUE;
    }
    return FALSE;
}

static ExifData* read_cr3_exif(HANDLE file)
{
    static const BYTE canonMetadataId[16] = {0x85, 0xc0, 0xb6, 0x87, 0x82, 0x0f, 0x11, 0xe0,
                                             0x81, 0x11, 0xf4, 0xce, 0x46, 0x2b, 0x6a, 0x48};
    static const struct { const char* type; ExifIfd ifd; } directories[] = {
        {"CMT1", EXIF_IFD_0}, {"CMT2", EXIF_IFD_EXIF}, {"CMT4", EXIF_IFD_GPS}};
    LARGE_INTEGER size;
    if (!GetFileSizeEx(file, &size))
        return NULL;
    BoxRange entireFile = {0, size.QuadPart}, movie, metadata;
    if (!find_box(file, entireFile, "moov", NULL, &movie) ||
        !find_box(file, movie, "uuid", canonMetadataId, &metadata))
        return NULL;

    ExifData* data = exif_data_new();
    if (!data)
        return NULL;
    BOOL haveTags = FALSE;
    for (size_t i = 0; i < ARRAYSIZE(directories); ++i)
    {
        BoxRange box;
        if (!find_box(file, metadata, directories[i].type, NULL, &box))
            continue;
        // Only standard EXIF directories are needed. Never allocate an image-sized box.
        if (box.end - box.begin < 8 || box.end - box.begin > 16 * 1024 * 1024)
            continue;
        DWORD length = (DWORD)(box.end - box.begin);
        BYTE* tiff = malloc(length);
        if (!tiff)
            break;
        if (exif_read_at(file, box.begin, tiff, length))
        {
            exif_data_load_tiff_ifd(data, directories[i].ifd, tiff, length);
            if (data->ifd[directories[i].ifd]->count)
                haveTags = TRUE;
        }
        free(tiff);
    }
    if (haveTags)
        return data;
    exif_data_unref(data);
    return NULL;
}

static BOOL is_cr3_path(const wchar_t* path)
{
    const wchar_t* extension = wcsrchr(path, L'.');
    return extension && !_wcsicmp(extension, L".cr3");
}

BOOL has_camera_metadata(ExifData* data)
{
    return data && (exif_content_get_entry(data->ifd[EXIF_IFD_0], EXIF_TAG_MAKE) ||
                    exif_content_get_entry(data->ifd[EXIF_IFD_0], EXIF_TAG_MODEL) ||
                    data->ifd[EXIF_IFD_EXIF]->count || data->ifd[EXIF_IFD_GPS]->count);
}

static BOOL tiff_byte_order(const BYTE header[8], ExifByteOrder* order)
{
    if (!memcmp(header, "II", 2))
        *order = EXIF_BYTE_ORDER_INTEL;
    else if (!memcmp(header, "MM", 2))
        *order = EXIF_BYTE_ORDER_MOTOROLA;
    else
        return FALSE;
    const unsigned magic = exif_get_short(header + 2, *order);
    // Olympus ORF substitutes "OR"/"SR"; Panasonic RW2 uses 0x55.
    return magic == 42 || magic == 0x4f52 || magic == 0x5352 || magic == 0x55;
}

// TIFF-based RAWs can place data (including EXIF and GPS) anywhere in the
// file. Read only the tag tables and their referenced, recognized values.
static void read_tiff_directory(HANDLE file, LONGLONG fileSize, ExifData* data,
                                ExifIfd ifd, DWORD offsets[EXIF_IFD_COUNT],
                                DWORD* budget, BOOL probe)
{
    DWORD offset = offsets[ifd];
    BYTE countBytes[2];
    const ExifByteOrder order = exif_data_get_byte_order(data);
    if (offset < 8 || (LONGLONG)offset + 2 > fileSize || !exif_read_at(file, offset, countBytes, 2))
        return;
    unsigned count = exif_get_short(countBytes, order);
    DWORD tableSize = count * 12;
    if (!count || (LONGLONG)offset + 2 + tableSize > fileSize)
        return;
    BYTE* table = malloc(tableSize);
    if (!table)
        return;
    if (exif_read_at(file, (LONGLONG)offset + 2, table, tableSize))
    {
        for (unsigned i = 0; i < count; ++i)
        {
            const BYTE* record = table + 12 * i;
            ExifTag tag = (ExifTag)exif_get_short(record, order);
            ExifFormat format = (ExifFormat)exif_get_short(record + 2, order);
            DWORD components = exif_get_long(record + 4, order);
            DWORD value = exif_get_long(record + 8, order);
            if (ifd == EXIF_IFD_0 && format == EXIF_FORMAT_LONG && components == 1)
            {
                if (tag == EXIF_TAG_EXIF_IFD_POINTER)
                    offsets[EXIF_IFD_EXIF] = value;
                if (tag == EXIF_TAG_GPS_INFO_IFD_POINTER)
                    offsets[EXIF_IFD_GPS] = value;
            }
            if ((probe && ifd == EXIF_IFD_0 && tag != EXIF_TAG_MAKE && tag != EXIF_TAG_MODEL) ||
                tag == EXIF_TAG_STRIP_OFFSETS || tag == EXIF_TAG_STRIP_BYTE_COUNTS ||
                tag == EXIF_TAG_JPEG_INTERCHANGE_FORMAT || tag == EXIF_TAG_JPEG_INTERCHANGE_FORMAT_LENGTH ||
                tag == EXIF_TAG_EXIF_IFD_POINTER || tag == EXIF_TAG_GPS_INFO_IFD_POINTER ||
                tag == EXIF_TAG_INTEROPERABILITY_IFD_POINTER || tag == EXIF_TAG_MAKER_NOTE ||
                !exif_tag_get_name_in_ifd(tag, ifd))
                continue;
            unsigned unit = exif_format_get_size(format);
            if (!unit || !components || components > *budget / unit)
                continue;
            DWORD bytes = components * unit;
            if (bytes > 4 && (LONGLONG)value + bytes > fileSize)
                continue;
            ExifEntry* entry = exif_entry_new();
            if (!entry)
                break;
            entry->tag = tag;
            entry->format = format;
            entry->components = components;
            entry->size = bytes;
            entry->data = malloc(bytes);
            if (entry->data && (bytes <= 4 || exif_read_at(file, value, entry->data, bytes)))
            {
                if (bytes <= 4)
                    memcpy(entry->data, record + 8, bytes);
                exif_content_add_entry(data->ifd[ifd], entry);
                *budget -= bytes;
            }
            exif_entry_unref(entry);
            if (probe && data->ifd[ifd]->count)
                break;
        }
    }
    free(table);
}

static ExifData* read_tiff_exif(HANDLE file, const BYTE header[8], ExifByteOrder order, BOOL probe)
{
    LARGE_INTEGER size;
    if (!GetFileSizeEx(file, &size))
        return NULL;
    ExifData* data = exif_data_new();
    if (!data)
        return NULL;
    exif_data_set_byte_order(data, order);
    DWORD offsets[EXIF_IFD_COUNT] = {0};
    offsets[EXIF_IFD_0] = exif_get_long(header + 4, order);
    DWORD budget = 16 * 1024 * 1024;
    const ExifIfd directories[] = {EXIF_IFD_0, EXIF_IFD_EXIF, EXIF_IFD_GPS};
    for (unsigned i = 0; i < ARRAYSIZE(directories); ++i)
    {
        ExifIfd ifd = directories[i];
        read_tiff_directory(file, size.QuadPart, data, ifd, offsets, &budget, probe);
        if (probe && data->ifd[ifd]->count)
            break;
    }
    if (has_camera_metadata(data))
        return data;
    exif_data_unref(data);
    return NULL;
}

// Some cameras keep a standard field in a vendor directory (e.g. Panasonic
// ISO). Keep every native value and ask the camera codec only for missing ones.
static void supplement_photo_tags(ExifData* data, const wchar_t* path)
{
    static const struct { ExifIfd ifd; ExifTag tag; } photoTags[] = {
        {EXIF_IFD_0, EXIF_TAG_MAKE}, {EXIF_IFD_0, EXIF_TAG_MODEL}, {EXIF_IFD_0, EXIF_TAG_ORIENTATION},
        {EXIF_IFD_EXIF, EXIF_TAG_EXPOSURE_TIME},
        {EXIF_IFD_EXIF, EXIF_TAG_FNUMBER}, {EXIF_IFD_EXIF, EXIF_TAG_ISO_SPEED_RATINGS},
        {EXIF_IFD_EXIF, EXIF_TAG_FOCAL_LENGTH}, {EXIF_IFD_EXIF, EXIF_TAG_DATE_TIME_ORIGINAL},
        {EXIF_IFD_EXIF, EXIF_TAG_LENS_MODEL}};
    ExifData* codec = NULL;
    for (unsigned i = 0; i < ARRAYSIZE(photoTags); ++i)
    {
        ExifContent* dest = data->ifd[photoTags[i].ifd];
        if (exif_content_get_entry(dest, photoTags[i].tag))
            continue;
        if (!codec)
        {
            codec = read_wic_raw_exif(path);
            if (!codec)
                return;
            exif_data_set_byte_order(codec, exif_data_get_byte_order(data));
        }
        ExifContent* source = codec->ifd[photoTags[i].ifd];
        ExifEntry* entry = exif_content_get_entry(source, photoTags[i].tag);
        if (entry)
        {
            exif_entry_ref(entry);
            exif_content_remove_entry(source, entry);
            exif_content_add_entry(dest, entry);
            exif_entry_unref(entry);
        }
    }
    if (codec)
        exif_data_unref(codec);
}

static ExifData* read_jpeg_exif(HANDLE file, ULONGLONG remaining, BOOL embedded)
{
    ExifLoader* loader = exif_loader_new();
    if (!loader)
        return NULL;
    BYTE buffer[1024];
    DWORD bytesRead;
    while (remaining &&
           ReadFile(file, buffer, (DWORD)min(sizeof(buffer), remaining), &bytesRead, NULL) && bytesRead)
    {
        remaining -= bytesRead;
        if (!exif_loader_write(loader, buffer, bytesRead))
            break;
    }
    ExifData* data = NULL;
    if (embedded)
    {
        const unsigned char* bytes = NULL;
        unsigned length = 0;
        exif_loader_get_buf(loader, &bytes, &length);
        if (bytes && length)
        {
            data = exif_data_new();
            if (data)
            {
                // In a RAW preview, report only the tags recorded by the camera.
                exif_data_unset_option(data, EXIF_DATA_OPTION_FOLLOW_SPECIFICATION);
                exif_data_load_data(data, bytes, length);
                if (!has_camera_metadata(data))
                {
                    exif_data_unref(data);
                    data = NULL;
                }
            }
        }
    }
    else
        data = exif_loader_get_data(loader);
    exif_loader_unref(loader);
    return data;
}

static ExifData* read_raf_exif(HANDLE file)
{
    BYTE location[8];
    LARGE_INTEGER size, start;
    if (!GetFileSizeEx(file, &size) || !exif_read_at(file, 84, location, sizeof(location)))
        return NULL;
    start.QuadPart = exif_get_long(location, EXIF_BYTE_ORDER_MOTOROLA);
    DWORD length = exif_get_long(location + 4, EXIF_BYTE_ORDER_MOTOROLA);
    if (start.QuadPart < 92 || !length || start.QuadPart + length > size.QuadPart ||
        !SetFilePointerEx(file, start, NULL, FILE_BEGIN))
        return NULL;
    return read_jpeg_exif(file, length, TRUE);
}

static ExifData*
read_exif_file_w(const wchar_t* fileName, BOOL rawProbe)
{
    if (!fileName)
        return NULL;

    wchar_t* extended = duplicate_extended_length_path(fileName);
    const wchar_t* pathToOpen = extended ? extended : fileName;

    HANDLE file = CreateFileW(pathToOpen,
                              GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              NULL,
                              OPEN_EXISTING,
                              FILE_FLAG_SEQUENTIAL_SCAN,
                              NULL);
    ExifData* data = NULL;
    if (file != INVALID_HANDLE_VALUE)
    {
        BYTE header[16] = {0};
        ExifByteOrder order;
        exif_read_at(file, 0, header, sizeof(header));
        BOOL ciff = (!memcmp(header, "II", 2) || !memcmp(header, "MM", 2)) &&
                    !memcmp(header + 6, "HEAPCCDR", 8);
        if (!memcmp(header, "FUJIFILMCCD-RAW ", 16))
            data = read_raf_exif(file);
        else if (ciff || tiff_byte_order(header, &order))
        {
            data = ciff ? read_ciff_exif(file) : read_tiff_exif(file, header, order, rawProbe);
            if (!data)
                data = read_wic_raw_exif(pathToOpen);
            else if (!rawProbe)
                supplement_photo_tags(data, pathToOpen);
        }
        else if (is_cr3_path(fileName) || !memcmp(header + 4, "ftypcrx ", 8))
            data = read_cr3_exif(file);
        else
        {
            if (header[0] != 0xff)
                data = read_wic_raw_exif(pathToOpen);
            if (!data && !rawProbe)
            {
                LARGE_INTEGER start = {0};
                if (SetFilePointerEx(file, start, NULL, FILE_BEGIN))
                    data = read_jpeg_exif(file, MAXULONGLONG, FALSE);
            }
        }
        CloseHandle(file);
    }
    free(extended);
    return data;
}

DWORD WINAPI
EXIFGetVersion()
{
    return EXIF_DLL_VERSION;
}

static wchar_t* exif_path_to_wide(const char* name);

static ExifData* read_exif_file(const char* fileName)
{
    wchar_t* path = exif_path_to_wide(fileName);
    ExifData* data = read_exif_file_w(path, FALSE);
    free(path);
    return data;
}

BOOL WINAPI EXIFHasRawMetadataW(const wchar_t* fileName)
{
    ExifData* data = read_exif_file_w(fileName, TRUE);
    if (!data)
        return FALSE;
    exif_data_unref(data);
    return TRUE;
}

BOOL WINAPI
EXIFGetInfo(const char* fileName, int dataLen, EXIFENUMPROC enumFunc, LPARAM lParam)
{
    if (dataLen)
    {
        return enumerate_exif_data(exif_data_new_from_data(fileName, dataLen), enumFunc, lParam);
    }
    else
    {
        return enumerate_exif_data(read_exif_file(fileName), enumFunc, lParam);
    }
}

BOOL WINAPI
EXIFGetInfoW(const wchar_t* fileName, int dataLen, EXIFENUMPROC enumFunc, LPARAM lParam)
{
    if (dataLen)
        return FALSE;

    return enumerate_exif_data(read_exif_file_w(fileName, FALSE), enumFunc, lParam);
}

BOOL WINAPI
EXIFGetInfoFromData(const unsigned char* data, unsigned int dataLen, EXIFENUMPROC enumFunc, LPARAM lParam)
{
    if (!data || !dataLen)
        return FALSE;

    return enumerate_exif_data(exif_data_new_from_data(data, dataLen), enumFunc, lParam);
}

// Read through the native wide API. The JPEG parser already consumes complete
// byte buffers; keep filesystem paths out of the legacy libjpeg fopen interface.
static unsigned char* read_thumbnail_source_w(const wchar_t* name, unsigned int* size)
{
    wchar_t* path = duplicate_extended_length_path(name);
    HANDLE file;
    LARGE_INTEGER length;
    unsigned char* data;
    DWORD read;
    *size = 0;
    if (!path) return NULL;
    file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                       NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    free(path);
    if (file == INVALID_HANDLE_VALUE) return NULL;
    if (!GetFileSizeEx(file, &length) || length.QuadPart <= 0 || (ULONGLONG)length.QuadPart > 0xffffffffULL)
    { CloseHandle(file); return NULL; }
    data = malloc((size_t)length.QuadPart);
    if (!data) { CloseHandle(file); return NULL; }
    if (!ReadFile(file, data, (DWORD)length.QuadPart, &read, NULL) || read != (DWORD)length.QuadPart)
    { free(data); CloseHandle(file); return NULL; }
    CloseHandle(file);
    *size = read;
    return data;
}

// Preserve the original no-fixups EXIF semantics when loading the same bytes.
static ExifData* get_exif_data_no_fixups_memory(unsigned char* data, unsigned int size)
{
    ExifLoader* loader = exif_loader_new();
    ExifData* result;
    const unsigned char* buffer;
    unsigned int length;
    if (!loader) return NULL;
    exif_loader_write(loader, data, size);
    exif_loader_get_buf(loader, &buffer, &length);
    if (!length) { exif_loader_unref(loader); return NULL; }
    result = exif_data_new();
    if (result)
    {
        exif_data_unset_option(result, ~0);
        exif_data_set_data_type(result, EXIF_DATA_TYPE_UNKNOWN);
        exif_data_load_data(result, buffer, (unsigned int)length);
    }
    exif_loader_unref(loader);
    return result;
}

static BOOL save_thumbnail_file_w(JPEGData* jpeg, const wchar_t* name)
{
    unsigned char* data = NULL;
    unsigned int size = 0;
    DWORD written = 0;
    HANDLE file;
    BOOL result = FALSE;
    wchar_t* path = duplicate_extended_length_path(name);
    if (!path) return FALSE;
    jpeg_data_save_data(jpeg, &data, &size);
    if (!data) { free(path); return FALSE; }
    file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE)
    {
        result = WriteFile(file, data, size, &written, NULL) && written == size && FlushFileBuffers(file);
        CloseHandle(file);
        if (!result) DeleteFileW(path);
    }
    free(data);
    free(path);
    return result;
}

BOOL WINAPI EXIFReplaceThumbnailW(const wchar_t* fileName, const wchar_t* newFile, unsigned char* pData, int size)
{
    JPEGData* pJpeg;
    ExifData* pExif;
    BOOL ret = FALSE;

    unsigned int sourceSize;
    unsigned char* source;
    if (!fileName || !newFile || size < 0 || size > INT_MAX - 6 || (!pData && size != 0)) return FALSE;
    source = read_thumbnail_source_w(fileName, &sourceSize);
    if (!source) return FALSE;
    pJpeg = jpeg_data_new_from_data(source, sourceSize);
    if (pJpeg)
    {
        // NOTE: since sometime in 2009, exif_loader_get_data automatically calls
        // exif_data_fix that fixes or removes bogus tags.
        // I think (Patera 2009.10.06) that we better don't do it.
        //      pExif = jpeg_data_get_exif_data(pJpeg);
        pExif = get_exif_data_no_fixups_memory(source, sourceSize);
        if (pExif)
        {
            // It is possible there is uncompressed one
            // (e.g. Kodak-210 or Sony-D700) -> smash out all traces of it
            // We also remove all tags that may longer have correct values
            static int tags[] = {
                EXIF_TAG_IMAGE_WIDTH,
                EXIF_TAG_IMAGE_LENGTH,
                EXIF_TAG_BITS_PER_SAMPLE,
                EXIF_TAG_COMPRESSION,
                EXIF_TAG_PHOTOMETRIC_INTERPRETATION,
                EXIF_TAG_STRIP_OFFSETS,
                EXIF_TAG_SAMPLES_PER_PIXEL,
                EXIF_TAG_ROWS_PER_STRIP,
                EXIF_TAG_STRIP_BYTE_COUNTS,
                EXIF_TAG_PLANAR_CONFIGURATION,
                EXIF_TAG_JPEG_PROC,
                EXIF_TAG_YCBCR_COEFFICIENTS,
                EXIF_TAG_YCBCR_SUB_SAMPLING,
                EXIF_TAG_YCBCR_POSITIONING};
            ExifEntry* e;
            ExifContent* ifd = pExif->ifd[EXIF_IFD_1];
            int i;

            for (i = 0; i < sizeof(tags) / sizeof(tags[0]); i++)
            {
                e = exif_content_get_entry(ifd, tags[i]);
                exif_content_remove_entry(ifd, e);
            }
            free(pExif->data);
            if (pData)
            {
                pExif->size = size;
                pExif->data = malloc(size);
                if (!pExif->data) { exif_data_unref(pExif); jpeg_data_unref(pJpeg); free(source); return FALSE; }
                memcpy(pExif->data, pData, size);
                e = exif_entry_new();
                if (!e) { exif_data_unref(pExif); jpeg_data_unref(pJpeg); free(source); return FALSE; }
                exif_content_add_entry(ifd, e);
                exif_entry_initialize(e, EXIF_TAG_COMPRESSION);
                if (!e->data) { exif_entry_unref(e); exif_data_unref(pExif); jpeg_data_unref(pJpeg); free(source); return FALSE; }
                // JPEG compression
                exif_set_short(e->data, exif_data_get_byte_order(pExif), 6);
                exif_entry_unref(e);
            }
            else
            {
                pExif->size = 0;
                pExif->data = NULL;
            }
            jpeg_data_set_exif_data(pJpeg, pExif);
            exif_data_unref(pExif);
            ret = save_thumbnail_file_w(pJpeg, newFile);
        }
        else
        {
            // No APP1 EXIF marker -> make APP0 JFXX
            unsigned int i = 0;
            JPEGSection* pSect = pJpeg->sections;

            while (i < pJpeg->count)
            {
                switch (pSect->marker)
                {
                case JPEG_MARKER_APP0:
                    if ((pSect->content.generic.size < 4) || (*(DWORD*)pSect->content.generic.data == 'XXFJ'))
                    {
                        // invalid or existing JFXX marker -> remove it
                        free(pSect->content.generic.data);
                        memmove(pSect, &pSect[1], (--pJpeg->count - i) * sizeof(JPEGSection));
                        break;
                    }
                    // fall through
                case JPEG_MARKER_SOI:
                    pSect++;
                    i++;
                    break;
                default:
                    // any non-APP0 marker -> insert JFXX before it
                    {
                        unsigned int previousCount = pJpeg->count;
                        jpeg_data_append_section(pJpeg);
                        if (pJpeg->count == previousCount) { jpeg_data_unref(pJpeg); free(source); return FALSE; }
                    }
                    pSect = &pJpeg->sections[i];
                    memmove(&pSect[1], pSect, (pJpeg->count - i - 1) * sizeof(JPEGSection));
                    pSect->marker = JPEG_MARKER_APP0;
                    pSect->content.generic.size = (6 + size);
                    pSect->content.generic.data = malloc(6 + size);
                    if (!pSect->content.generic.data) { jpeg_data_unref(pJpeg); free(source); return FALSE; }
                    *(DWORD*)pSect->content.generic.data = 'XXFJ';
                    // NULL temrination of JFXX, version number
                    ((WORD*)pSect->content.generic.data)[2] = 0x1000;
                    memcpy((char*)pSect->content.generic.data + 6, pData, size);
                    ret = save_thumbnail_file_w(pJpeg, newFile);
                    i = pJpeg->count;
                }
            }
        }
        jpeg_data_unref(pJpeg);
    }
    free(source);
    return ret;
}

static wchar_t* exif_path_to_wide(const char* name)
{
    UINT cp;
    int length;
    wchar_t* result;
    if (!name || !*name) return NULL;
    cp = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, name, -1, NULL, 0) > 0 ? CP_UTF8 : CP_ACP;
    length = MultiByteToWideChar(cp, 0, name, -1, NULL, 0);
    if (length <= 0) return NULL;
    result = malloc((size_t)length * sizeof(wchar_t));
    if (!result) return NULL;
    if (MultiByteToWideChar(cp, 0, name, -1, result, length) != length) { free(result); return NULL; }
    return result;
}

// Retain the existing exported ABI for older PictView callers.
BOOL WINAPI EXIFReplaceThumbnail(char* fileName, char* newFile, unsigned char* data, int size)
{
    wchar_t* source = exif_path_to_wide(fileName);
    wchar_t* target = exif_path_to_wide(newFile);
    BOOL result = source && target && EXIFReplaceThumbnailW(source, target, data, size);
    free(source);
    free(target);
    return result;
}


static void orient_enum_entry(ExifEntry* entry, void* data)
{
    ExifIfd ifd = exif_entry_get_ifd(entry);
    char value[256];

    if (entry->tag == 274 /* orientation */)
    {
        static const char* TR = NULL;
        static const char* BR = NULL;
        static const char* BL = NULL;
        static const char* LT = NULL;
        static const char* RT = NULL;
        static const char* RB = NULL;
        static const char* LB = NULL;
        static int bInited = FALSE;
        PThumbExifInfo pInfo = (PThumbExifInfo)data;

        if (!bInited)
        {
            bInited = TRUE;
            TR = TranslateText("Top-right");
            BR = TranslateText("Bottom-right");
            BL = TranslateText("Bottom-left");
            LT = TranslateText("Left-top");
            RT = TranslateText("Right-top");
            RB = TranslateText("Right-bottom");
            LB = TranslateText("Left-bottom");
        }
        exif_entry_get_value(entry, value, sizeof(value));

        //     if (!stricmp(value, "top - left")) pInfo->Orient = 1; /* default */
        if (!_stricmp(value, TR))
            pInfo->Orient = 2;
        if (!_stricmp(value, BR))
            pInfo->Orient = 3;
        if (!_stricmp(value, BL))
            pInfo->Orient = 4;
        if (!_stricmp(value, LT))
            pInfo->Orient = 5;
        if (!_stricmp(value, RT))
            pInfo->Orient = 6;
        if (!_stricmp(value, RB))
            pInfo->Orient = 7;
        if (!_stricmp(value, LB))
            pInfo->Orient = 8;
        pInfo->flags |= TEI_ORIENT;
    }
    if (entry->tag == 0xa002)
    {
        PThumbExifInfo pInfo = (PThumbExifInfo)data;

        exif_entry_get_value(entry, value, sizeof(value));
        pInfo->Width = atoi(value);
        pInfo->flags |= TEI_WIDTH;
    }
    if (entry->tag == 0xa003)
    {
        PThumbExifInfo pInfo = (PThumbExifInfo)data;

        exif_entry_get_value(entry, value, sizeof(value));
        pInfo->Height = atoi(value);
        pInfo->flags |= TEI_HEIGHT;
    }
} /* orient_enum_entry */

static void orient_enum_ifd(ExifContent* content, void* data)
{
    exif_content_foreach_entry(content, orient_enum_entry, data);
}

static BOOL
populate_orientation_info(ExifData* ed, PThumbExifInfo pInfo)
{
    if (!ed)
        return FALSE;

    pInfo->Orient = pInfo->flags = 0;

    exif_data_foreach_content(ed, orient_enum_ifd, pInfo);

    exif_data_unref(ed);

    return TRUE;
}

BOOL WINAPI EXIFGetOrientationInfo(const char* fileName, PThumbExifInfo pInfo)
{
    return populate_orientation_info(read_exif_file(fileName), pInfo);
}

BOOL WINAPI EXIFGetOrientationInfoW(const wchar_t* fileName, PThumbExifInfo pInfo)
{
    return populate_orientation_info(read_exif_file_w(fileName, FALSE), pInfo);
}

BOOL WINAPI EXIFGetOrientationInfoFromData(const unsigned char* buffer,
                                           unsigned int dataLen,
                                           PThumbExifInfo pInfo)
{
    if (!buffer || !dataLen)
        return FALSE;

    return populate_orientation_info(exif_data_new_from_data(buffer, dataLen), pInfo);
}

#pragma warning(pop) // FIXME_X64 - warning temporarily suppressed, fix it
