// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Read Canon CR3 metadata boxes | Display the original RAW photo's EXIF tags | | GPT-6 |

#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <limits.h>
#include <crtdbg.h>

#include "exif.h"
#include <libexif/exif-data.h>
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

    enumData->EnumFunc(entry->tag,
                       exif_tag_get_title_in_ifd(entry->tag, ifd),
                       exif_tag_get_description_in_ifd(entry->tag, ifd),
                       exif_entry_get_value(entry, value, sizeof(value)),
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

static BOOL read_at(HANDLE file, LONGLONG offset, void* buffer, DWORD size)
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
        if (!read_at(file, offset, header, sizeof(header)))
            break;
        ULONGLONG length = exif_get_long(header, EXIF_BYTE_ORDER_MOTOROLA);
        LONGLONG headerSize = 8;
        if (length == 1)
        {
            BYTE extended[8];
            if (parent.end - offset < 16 || !read_at(file, offset + 8, extended, sizeof(extended)))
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
            if (offset - begin < sizeof(id) || !read_at(file, begin, id, sizeof(id)) ||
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
        if (read_at(file, box.begin, tiff, length))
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

static ExifData*
exif_data_new_from_file_w(const wchar_t* fileName)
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
    if (extended)
        free(extended);

    if (file == INVALID_HANDLE_VALUE)
        return NULL;

    if (is_cr3_path(fileName))
    {
        ExifData* data = read_cr3_exif(file);
        CloseHandle(file);
        return data;
    }

    ExifLoader* loader = exif_loader_new();
    if (!loader)
    {
        CloseHandle(file);
        return NULL;
    }

    unsigned char buffer[1024];
    DWORD bytesRead = 0;
    while (ReadFile(file, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead > 0)
    {
        if (!exif_loader_write(loader, buffer, bytesRead))
            break;
    }

    CloseHandle(file);

    ExifData* ed = exif_loader_get_data(loader);
    exif_loader_unref(loader);
    return ed;
}

DWORD WINAPI
EXIFGetVersion()
{
    return EXIF_DLL_VERSION;
}

static wchar_t* exif_path_to_wide(const char* name);

static ExifData* read_exif_file(const char* fileName)
{
    const char* extension = fileName ? strrchr(fileName, '.') : NULL;
    if (extension && !_stricmp(extension, ".cr3"))
    {
        wchar_t* path = exif_path_to_wide(fileName);
        ExifData* data = exif_data_new_from_file_w(path);
        free(path);
        return data;
    }
    return exif_data_new_from_file(fileName);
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

    return enumerate_exif_data(exif_data_new_from_file_w(fileName), enumFunc, lParam);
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
    return populate_orientation_info(exif_data_new_from_file_w(fileName), pInfo);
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
