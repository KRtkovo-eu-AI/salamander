// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-02 | Open Tree View file commands from the node menu. | Copy, move, delete, rename, a new folder, and properties use the selected path. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
// | 2026-12-02 | Share native icon lookup and explicit-path file operations. | Salamatrix, Tree View, and plug-ins use one host implementation. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |

#include "precomp.h"

#include "pathops.h"

#include "common/widepath.h"
#include "cfgdlg.h"
#include "dialogs.h"
#include "fileswnd.h"
#include "geticon.h"
#include "mainwnd.h"
#include "operationrecycle.h"
#include "salamand.h"
#include "shellib.h"

#include <shlobj.h>

#include <vector>

namespace
{

const int MaxExplicitPaths = 1024;
const int MaxCachedIcons = 32;

struct CachedIcon
{
    std::string Key;
    std::vector<BYTE> Png;
    int Width;
    int Height;
    BOOL UsedFallback;
};

std::vector<CachedIcon> IconCache;

void ClearResult(CSalamanderPathOperationResult* result, int code)
{
    if (result == NULL)
        return;
    result->Code = code;
    result->Accepted = 0;
    result->Rejected = 0;
    result->Started = FALSE;
}

BOOL RequireMainThread(CSalamanderPathOperationResult* result)
{
    if (MainThreadID == GetCurrentThreadId())
        return TRUE;
    TRACE_E("Explicit path operations can be called only from the main thread.");
    ClearResult(result, SAL_PATHOP_NOT_AVAILABLE);
    return FALSE;
}

CFilesWindow* PathOperationPanel()
{
    if (MainWindow == NULL)
        return NULL;
    CFilesWindow* panel = MainWindow->GetActivePanel();
    if (panel == NULL)
        panel = MainWindow->LeftPanel;
    return panel;
}

BOOL OperationBusy(CFilesWindow* panel)
{
    return panel != NULL && panel->FilesActionInProgress;
}

void ShowPathError(DWORD error)
{
    HWND parent = MainWindow != NULL ? MainWindow->HWindow : NULL;
    const char* text = GetErrorText(error);
    SalMessageBox(parent, text != NULL && text[0] != 0 ? text : LoadStr(IDS_ERRORTITLE),
                  LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
}

std::wstring ExtendedPath(const wchar_t* path)
{
    if (path == NULL)
        return std::wstring();
    return SalPathAddExtendedPrefixW(path);
}

std::wstring ParentDirectory(const std::wstring& path, std::wstring* leaf)
{
    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos || slash == 0)
        return std::wstring();
    *leaf = path.substr(slash + 1);
    if (leaf->empty())
        return std::wstring();
    std::wstring parent = path.substr(0, slash);
    if (!parent.empty() && parent.back() == L':')
        parent.push_back(L'\\');
    return parent;
}

BOOL IsSafeLeafName(const std::wstring& name)
{
    if (name.empty() || name == L"." || name == L"..")
        return FALSE;
    for (size_t index = 0; index < name.size(); ++index)
    {
        const wchar_t ch = name[index];
        if (ch < 32 || wcschr(L"\\/:*?\"<>|", ch) != NULL)
            return FALSE;
    }
    return TRUE;
}

std::wstring Utf8ToWide(const char* text)
{
    if (text == NULL || text[0] == 0)
        return std::wstring();
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (count <= 0)
    {
        count = MultiByteToWideChar(CP_ACP, 0, text, -1, NULL, 0);
        codePage = CP_ACP;
        flags = 0;
    }
    if (count <= 1)
        return std::wstring();
    std::wstring wide(static_cast<size_t>(count - 1), L'\0');
    if (MultiByteToWideChar(codePage, flags, text, -1, &wide[0], count) == 0)
        return std::wstring();
    return wide;
}

DWORD Crc32(const BYTE* data, size_t length)
{
    static DWORD table[256];
    static BOOL ready = FALSE;
    if (!ready)
    {
        for (DWORD index = 0; index < 256; ++index)
        {
            DWORD value = index;
            for (int bit = 0; bit < 8; ++bit)
                value = (value & 1) ? (0xEDB88320u ^ (value >> 1)) : (value >> 1);
            table[index] = value;
        }
        ready = TRUE;
    }
    DWORD crc = 0xFFFFFFFFu;
    for (size_t index = 0; index < length; ++index)
        crc = table[(crc ^ data[index]) & 0xFF] ^ (crc >> 8);
    return crc ^ 0xFFFFFFFFu;
}

DWORD Adler32(const BYTE* data, size_t length)
{
    DWORD a = 1;
    DWORD b = 0;
    for (size_t index = 0; index < length; ++index)
    {
        a = (a + data[index]) % 65521;
        b = (b + a) % 65521;
    }
    return (b << 16) | a;
}

void WriteU32(std::vector<BYTE>* out, DWORD value)
{
    out->push_back(static_cast<BYTE>(value >> 24));
    out->push_back(static_cast<BYTE>(value >> 16));
    out->push_back(static_cast<BYTE>(value >> 8));
    out->push_back(static_cast<BYTE>(value));
}

void WriteChunk(std::vector<BYTE>* out, const char* type, const BYTE* data, size_t length)
{
    WriteU32(out, static_cast<DWORD>(length));
    const size_t typeAt = out->size();
    out->push_back(static_cast<BYTE>(type[0]));
    out->push_back(static_cast<BYTE>(type[1]));
    out->push_back(static_cast<BYTE>(type[2]));
    out->push_back(static_cast<BYTE>(type[3]));
    if (length > 0 && data != NULL)
        out->insert(out->end(), data, data + length);
    const DWORD crc = Crc32(&(*out)[typeAt], 4 + length);
    WriteU32(out, crc);
}

BOOL EncodeStoredPng(const BYTE* rgba, int width, int height, std::vector<BYTE>* png)
{
    if (rgba == NULL || width <= 0 || height <= 0 || width > 256 || height > 256)
        return FALSE;
    const size_t stride = static_cast<size_t>(width) * 4;
    const size_t rawSize = static_cast<size_t>(height) * (stride + 1);
    std::vector<BYTE> raw(rawSize);
    for (int row = 0; row < height; ++row)
    {
        BYTE* dest = &raw[static_cast<size_t>(row) * (stride + 1)];
        dest[0] = 0;
        memcpy(dest + 1, rgba + static_cast<size_t>(row) * stride, stride);
    }

    std::vector<BYTE> zlib;
    zlib.push_back(0x78);
    zlib.push_back(0x01);
    size_t offset = 0;
    while (offset < raw.size())
    {
        const size_t chunk = raw.size() - offset > 65535 ? 65535 : raw.size() - offset;
        const BOOL finalBlock = offset + chunk == raw.size();
        const unsigned short storedLength = static_cast<unsigned short>(chunk);
        const unsigned short storedComplement = static_cast<unsigned short>(~storedLength);
        zlib.push_back(finalBlock ? 0x01 : 0x00);
        zlib.push_back(static_cast<BYTE>(storedLength & 0xFF));
        zlib.push_back(static_cast<BYTE>((storedLength >> 8) & 0xFF));
        zlib.push_back(static_cast<BYTE>(storedComplement & 0xFF));
        zlib.push_back(static_cast<BYTE>((storedComplement >> 8) & 0xFF));
        zlib.insert(zlib.end(), raw.begin() + offset, raw.begin() + offset + chunk);
        offset += chunk;
    }
    const DWORD adler = Adler32(&raw[0], raw.size());
    WriteU32(&zlib, adler);

    png->clear();
    static const BYTE signature[] = {137, 80, 78, 71, 13, 10, 26, 10};
    png->insert(png->end(), signature, signature + sizeof(signature));
    BYTE ihdr[13];
    ihdr[0] = 0;
    ihdr[1] = 0;
    ihdr[2] = static_cast<BYTE>((width >> 8) & 0xFF);
    ihdr[3] = static_cast<BYTE>(width & 0xFF);
    ihdr[4] = 0;
    ihdr[5] = 0;
    ihdr[6] = static_cast<BYTE>((height >> 8) & 0xFF);
    ihdr[7] = static_cast<BYTE>(height & 0xFF);
    ihdr[8] = 8;
    ihdr[9] = 6;
    ihdr[10] = 0;
    ihdr[11] = 0;
    ihdr[12] = 0;
    WriteChunk(png, "IHDR", ihdr, sizeof(ihdr));
    WriteChunk(png, "IDAT", &zlib[0], zlib.size());
    WriteChunk(png, "IEND", NULL, 0);
    return TRUE;
}

BOOL ReadBitmap(HBITMAP bitmap, int width, int height, std::vector<BYTE>* pixels)
{
    if (bitmap == NULL || width <= 0 || height <= 0)
        return FALSE;
    BITMAPINFO info;
    memset(&info, 0, sizeof(info));
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    pixels->assign(static_cast<size_t>(width) * static_cast<size_t>(height) * 4, 0);
    HDC dc = GetDC(NULL);
    const int rows = dc != NULL ? GetDIBits(dc, bitmap, 0, height, &(*pixels)[0], &info, DIB_RGB_COLORS) : 0;
    if (dc != NULL)
        ReleaseDC(NULL, dc);
    return rows == height;
}

BOOL IconToRgba(HICON icon, std::vector<BYTE>* rgba, int* width, int* height)
{
    ICONINFO info;
    memset(&info, 0, sizeof(info));
    if (icon == NULL || !GetIconInfo(icon, &info))
        return FALSE;
    BITMAP color;
    memset(&color, 0, sizeof(color));
    const BOOL haveColor = info.hbmColor != NULL && GetObject(info.hbmColor, sizeof(color), &color) == sizeof(color);
    int pixelsWide = haveColor ? color.bmWidth : 0;
    int pixelsHigh = haveColor ? color.bmHeight : 0;
    if (!haveColor && info.hbmMask != NULL)
    {
        BITMAP mask;
        memset(&mask, 0, sizeof(mask));
        if (GetObject(info.hbmMask, sizeof(mask), &mask) == sizeof(mask))
        {
            pixelsWide = mask.bmWidth;
            pixelsHigh = mask.bmHeight / 2 > 0 ? mask.bmHeight / 2 : mask.bmHeight;
        }
    }
    std::vector<BYTE> colorPixels;
    const BOOL readColor = haveColor && ReadBitmap(info.hbmColor, pixelsWide, pixelsHigh, &colorPixels);
    std::vector<BYTE> maskPixels;
    const BOOL readMask = info.hbmMask != NULL && ReadBitmap(info.hbmMask, pixelsWide, pixelsHigh, &maskPixels);
    if (info.hbmColor != NULL)
        DeleteObject(info.hbmColor);
    if (info.hbmMask != NULL)
        DeleteObject(info.hbmMask);
    if (pixelsWide <= 0 || pixelsHigh <= 0 || (!readColor && !readMask))
        return FALSE;

    rgba->assign(static_cast<size_t>(pixelsWide) * static_cast<size_t>(pixelsHigh) * 4, 0);
    BOOL anyAlpha = FALSE;
    for (int index = 0; index < pixelsWide * pixelsHigh; ++index)
    {
        BYTE blue = 0, green = 0, red = 0, alpha = 255;
        if (readColor)
        {
            blue = colorPixels[index * 4];
            green = colorPixels[index * 4 + 1];
            red = colorPixels[index * 4 + 2];
            alpha = colorPixels[index * 4 + 3];
            if (alpha != 0)
                anyAlpha = TRUE;
        }
        (*rgba)[index * 4] = red;
        (*rgba)[index * 4 + 1] = green;
        (*rgba)[index * 4 + 2] = blue;
        (*rgba)[index * 4 + 3] = alpha;
    }
    if (!anyAlpha)
    {
        for (int index = 0; index < pixelsWide * pixelsHigh; ++index)
        {
            BOOL transparent = FALSE;
            if (readMask)
                transparent = maskPixels[index * 4] > 127;
            (*rgba)[index * 4 + 3] = transparent ? 0 : 255;
        }
    }
    *width = pixelsWide;
    *height = pixelsHigh;
    return TRUE;
}

CIconSizeEnum IconSizeFromPixels(int sizePixels)
{
    if (sizePixels == 32)
        return ICONSIZE_32;
    if (sizePixels == 48)
        return ICONSIZE_48;
    return ICONSIZE_16;
}

BOOL BuildIconPng(const char* path, int sizePixels, BOOL fallback, BOOL directoryHint,
                  std::vector<BYTE>* png, int* width, int* height, BOOL* usedFallback)
{
    std::wstring wide = Utf8ToWide(path);
    const std::wstring extended = ExtendedPath(wide.c_str());
    DWORD attributes = INVALID_FILE_ATTRIBUTES;
    if (!extended.empty())
        attributes = GetFileAttributesW(extended.c_str());
    const BOOL directory = attributes != INVALID_FILE_ATTRIBUTES
                               ? (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0
                               : directoryHint;
    if (usedFallback != NULL)
        *usedFallback = attributes == INVALID_FILE_ATTRIBUTES && fallback;
    HICON icon = NULL;
    if (!GetFileIcon(path, FALSE, &icon, IconSizeFromPixels(sizePixels), fallback, directory) ||
        icon == NULL)
        return FALSE;
    std::vector<BYTE> rgba;
    int imageWidth = 0;
    int imageHeight = 0;
    const BOOL converted = IconToRgba(icon, &rgba, &imageWidth, &imageHeight);
    DestroyIcon(icon);
    if (!converted || !EncodeStoredPng(&rgba[0], imageWidth, imageHeight, png))
        return FALSE;
    if (width != NULL)
        *width = imageWidth;
    if (height != NULL)
        *height = imageHeight;
    return TRUE;
}

std::string IconCacheKey(const char* path, int sizePixels, BOOL directoryHint)
{
    std::wstring wide = Utf8ToWide(path);
    WIN32_FILE_ATTRIBUTE_DATA data;
    memset(&data, 0, sizeof(data));
    const std::wstring extended = ExtendedPath(wide.c_str());
    const BOOL have = !extended.empty() &&
                      GetFileAttributesExW(extended.c_str(), GetFileExInfoStandard, &data);
    std::string key = path != NULL ? path : "";
    key.push_back('\n');
    key += std::to_string(sizePixels);
    key.push_back('\n');
    key += directoryHint ? "1" : "0";
    if (have)
    {
        key.push_back('\n');
        key += std::to_string(data.ftLastWriteTime.dwLowDateTime);
        key.push_back(':');
        key += std::to_string(data.ftLastWriteTime.dwHighDateTime);
    }
    return key;
}

BOOL CopyPng(const std::vector<BYTE>& png, BYTE** pngBytes, DWORD* pngSize)
{
    if (png.empty() || pngBytes == NULL || pngSize == NULL)
        return FALSE;
    BYTE* copy = static_cast<BYTE*>(malloc(png.size()));
    if (copy == NULL)
    {
        TRACE_E(LOW_MEMORY);
        return FALSE;
    }
    memcpy(copy, &png[0], png.size());
    *pngBytes = copy;
    *pngSize = static_cast<DWORD>(png.size());
    return TRUE;
}

void RememberIcon(const std::string& key, const std::vector<BYTE>& png, int width, int height, BOOL usedFallback)
{
    if (key.empty() || png.empty())
        return;
    for (size_t index = 0; index < IconCache.size(); ++index)
    {
        if (IconCache[index].Key == key)
        {
            IconCache[index].Png = png;
            IconCache[index].Width = width;
            IconCache[index].Height = height;
            IconCache[index].UsedFallback = usedFallback;
            return;
        }
    }
    if (IconCache.size() >= MaxCachedIcons)
        IconCache.erase(IconCache.begin());
    CachedIcon entry;
    entry.Key = key;
    entry.Png = png;
    entry.Width = width;
    entry.Height = height;
    entry.UsedFallback = usedFallback;
    IconCache.push_back(entry);
}

} // namespace

BOOL SalLookupFileIconPng(const char* path, int sizePixels, BOOL fallbackToDefault,
                          BOOL directoryHint, BYTE** pngBytes, DWORD* pngSize,
                          int* width, int* height, BOOL* usedFallback)
{
    if (pngBytes != NULL)
        *pngBytes = NULL;
    if (pngSize != NULL)
        *pngSize = 0;
    if (path == NULL || path[0] == 0 || pngBytes == NULL || pngSize == NULL)
        return FALSE;
    if (sizePixels != 16 && sizePixels != 32 && sizePixels != 48)
        return FALSE;
    if (!RequireMainThread(NULL))
        return FALSE;

    const std::string key = IconCacheKey(path, sizePixels, directoryHint);
    for (size_t index = 0; index < IconCache.size(); ++index)
    {
        if (IconCache[index].Key != key)
            continue;
        if (width != NULL)
            *width = IconCache[index].Width;
        if (height != NULL)
            *height = IconCache[index].Height;
        if (usedFallback != NULL)
            *usedFallback = IconCache[index].UsedFallback;
        return CopyPng(IconCache[index].Png, pngBytes, pngSize);
    }

    std::vector<BYTE> png;
    int imageWidth = 0;
    int imageHeight = 0;
    BOOL fallback = FALSE;
    if (!BuildIconPng(path, sizePixels, fallbackToDefault, directoryHint,
                      &png, &imageWidth, &imageHeight, &fallback))
        return FALSE;
    if (width != NULL)
        *width = imageWidth;
    if (height != NULL)
        *height = imageHeight;
    if (usedFallback != NULL)
        *usedFallback = fallback;
    RememberIcon(key, png, imageWidth, imageHeight, fallback);
    return CopyPng(png, pngBytes, pngSize);
}

void SalCopyMovePaths(BOOL copy, const wchar_t* const* paths, int pathCount,
                      const wchar_t* destination, CSalamanderPathOperationResult* result)
{
    ClearResult(result, SAL_PATHOP_ERROR);
    if (!RequireMainThread(result))
        return;
    CFilesWindow* panel = PathOperationPanel();
    if (panel == NULL || OperationBusy(panel))
    {
        ClearResult(result, SAL_PATHOP_NOT_AVAILABLE);
        return;
    }
    if (paths == NULL || pathCount <= 0 || pathCount > MaxExplicitPaths ||
        destination == NULL || destination[0] == 0)
    {
        if (result != NULL)
            result->Rejected = pathCount > 0 ? pathCount : 0;
        return;
    }

    const std::wstring destinationExtended = ExtendedPath(destination);
    DWORD destinationAttributes = GetFileAttributesW(destinationExtended.c_str());
    if (destinationAttributes == INVALID_FILE_ATTRIBUTES)
    {
        if (!CheckAndCreateDirectoryW(destination, MainWindow->HWindow, FALSE, NULL, TRUE))
        {
            ShowPathError(GetLastError());
            if (result != NULL)
                result->Rejected = pathCount;
            return;
        }
        destinationAttributes = GetFileAttributesW(ExtendedPath(destination).c_str());
    }
    if (destinationAttributes == INVALID_FILE_ATTRIBUTES ||
        (destinationAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0)
    {
        if (result != NULL)
            result->Rejected = pathCount;
        return;
    }

#ifdef new
#undef new
#define RESTORE_PATHOPS_DEBUG_NEW
#endif
    CCopyMoveData* data = new (std::nothrow) CCopyMoveData(pathCount > 0 ? pathCount : 1, 50);
#ifdef RESTORE_PATHOPS_DEBUG_NEW
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_PATHOPS_DEBUG_NEW
#endif
    if (data == NULL)
    {
        TRACE_E(LOW_MEMORY);
        if (result != NULL)
            result->Rejected = pathCount;
        return;
    }
    data->MakeCopyOfName = FALSE;
    int accepted = 0;
    int rejected = 0;
    for (int index = 0; index < pathCount; ++index)
    {
        if (paths[index] == NULL || paths[index][0] == 0)
        {
            ++rejected;
            continue;
        }
        const std::wstring source = paths[index];
        if (GetFileAttributesW(ExtendedPath(source.c_str()).c_str()) == INVALID_FILE_ATTRIBUTES)
        {
            ++rejected;
            continue;
        }
#ifdef new
#undef new
#define RESTORE_PATHOPS_RECORD_DEBUG_NEW
#endif
        CCopyMoveRecord* record = new (std::nothrow) CCopyMoveRecord(source.c_str(), "");
#ifdef RESTORE_PATHOPS_RECORD_DEBUG_NEW
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_PATHOPS_RECORD_DEBUG_NEW
#endif
        if (record == NULL || record->FileNameW == NULL)
        {
            if (record != NULL)
            {
                free(record->FileName);
                free(record->MapName);
                free(record->FileNameW);
                free(record->MapNameW);
                delete record;
            }
            ++rejected;
            continue;
        }
        data->Add(record);
        ++accepted;
    }
    if (accepted == 0)
    {
        DestroyCopyMoveData(data);
        if (result != NULL)
            result->Rejected = pathCount;
        return;
    }

    const std::string targetUtf8 = SalWideToMultiBytePath(destination, CP_UTF8);
    std::vector<char> target(targetUtf8.begin(), targetUtf8.end());
    target.push_back('\0');
    const int outcome = panel->DropCopyMove(copy, &target[0], data);
    DestroyCopyMoveData(data);
    if (result == NULL)
        return;
    if (outcome == 1)
    {
        result->Code = SAL_PATHOP_OK;
        result->Started = TRUE;
        result->Accepted = accepted;
        result->Rejected = rejected;
    }
    else if (outcome == 2)
    {
        result->Code = SAL_PATHOP_CANCEL;
        result->Rejected = pathCount;
    }
    else if (outcome == 0)
    {
        result->Code = SAL_PATHOP_NOT_AVAILABLE;
    }
    else
    {
        result->Code = SAL_PATHOP_ERROR;
        result->Rejected = pathCount;
    }
}

void SalDeletePaths(const wchar_t* const* paths, int pathCount, BOOL permanent,
                    CSalamanderPathOperationResult* result)
{
    ClearResult(result, SAL_PATHOP_ERROR);
    if (!RequireMainThread(result))
        return;
    CFilesWindow* panel = PathOperationPanel();
    if (panel == NULL || OperationBusy(panel))
    {
        ClearResult(result, SAL_PATHOP_NOT_AVAILABLE);
        return;
    }
    if (paths == NULL || pathCount <= 0 || pathCount > MaxExplicitPaths)
    {
        if (result != NULL && pathCount > 0)
            result->Rejected = pathCount;
        return;
    }

    std::vector<std::wstring> shellPaths;
    shellPaths.reserve(static_cast<size_t>(pathCount));
    for (int index = 0; index < pathCount; ++index)
    {
        std::wstring shellPath;
        if (paths[index] == NULL || paths[index][0] == 0 ||
            FAILED(OperationRecyclePath(paths[index], shellPath)))
        {
            if (result != NULL)
                result->Rejected = pathCount;
            return;
        }
        shellPaths.push_back(shellPath);
    }

    IFileOperation* operation = NULL;
    HRESULT hr = CoCreateInstance(CLSID_FileOperation, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&operation));
    if (FAILED(hr) || operation == NULL)
    {
        if (result != NULL)
            result->Rejected = pathCount;
        return;
    }
    const DWORD flags = permanent
                            ? (FOF_NOERRORUI | FOFX_EARLYFAILURE | FOF_WANTNUKEWARNING | FOFX_ADDUNDORECORD)
                            : OperationRecycleFlags;
    hr = operation->SetOwnerWindow(MainWindow->HWindow);
    if (SUCCEEDED(hr))
        hr = operation->SetOperationFlags(flags);
    for (size_t index = 0; index < shellPaths.size() && SUCCEEDED(hr); ++index)
    {
        IShellItem* item = NULL;
        hr = SHCreateItemFromParsingName(shellPaths[index].c_str(), NULL, IID_PPV_ARGS(&item));
        if (SUCCEEDED(hr) && item != NULL)
        {
            hr = operation->DeleteItem(item, NULL);
            item->Release();
        }
    }
    if (SUCCEEDED(hr))
        hr = operation->PerformOperations();
    BOOL aborted = FALSE;
    if (SUCCEEDED(hr))
        hr = operation->GetAnyOperationsAborted(&aborted);
    operation->Release();
    hr = NormalizeRecycleResult(hr);
    if (SUCCEEDED(hr) && aborted)
        hr = HRESULT_FROM_WIN32(ERROR_CANCELLED);
    if (result == NULL)
        return;
    if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED) || hr == COPYENGINE_E_USER_CANCELLED)
    {
        result->Code = SAL_PATHOP_CANCEL;
        result->Rejected = pathCount;
        return;
    }
    if (FAILED(hr))
    {
        const DWORD win32 = HRESULT_FACILITY(hr) == FACILITY_WIN32 ? HRESULT_CODE(hr) : ERROR_GEN_FAILURE;
        ShowPathError(win32);
        result->Rejected = pathCount;
        return;
    }
    result->Code = SAL_PATHOP_OK;
    result->Started = FALSE;
    result->Accepted = pathCount;
}

void SalRenamePath(const wchar_t* path, const wchar_t* newName,
                   CSalamanderPathOperationResult* result)
{
    ClearResult(result, SAL_PATHOP_ERROR);
    if (!RequireMainThread(result))
        return;
    CFilesWindow* panel = PathOperationPanel();
    if (panel == NULL || OperationBusy(panel) || MainWindow == NULL)
    {
        ClearResult(result, SAL_PATHOP_NOT_AVAILABLE);
        return;
    }
    if (path == NULL || path[0] == 0)
        return;
    std::wstring leaf;
    const std::wstring parent = ParentDirectory(path, &leaf);
    if (parent.empty() || !IsSafeLeafName(leaf))
        return;
    std::wstring initial = leaf;
    if (newName != NULL && newName[0] != 0)
    {
        if (!IsSafeLeafName(newName))
        {
            SalMessageBox(MainWindow->HWindow, LoadStr(IDS_PATHOP_BADNAME),
                          LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            return;
        }
        initial = newName;
    }
    const std::string initialUtf8 = SalWideToMultiBytePath(initial.c_str(), CP_UTF8);
    if (initialUtf8.empty() || initialUtf8.size() >= SAL_MAX_PATH)
        return;
    std::vector<char> buffer(SAL_MAX_PATH, 0);
    memcpy(&buffer[0], initialUtf8.c_str(), initialUtf8.size());
    CTruncatedString subject;
    subject.SetW(L"%s", initial.c_str());
    CCopyMoveDialog dialog(MainWindow->HWindow, &buffer[0], SAL_MAX_PATH, LoadStr(IDS_RENAME_TITLE),
                           &subject, IDD_RENAMEDIALOG, Configuration.QuickRenameHistory,
                           QUICKRENAME_HISTORY_SIZE, FALSE);
    if (dialog.Execute() != IDOK)
    {
        ClearResult(result, SAL_PATHOP_CANCEL);
        return;
    }
    const std::wstring chosen = Utf8ToWide(&buffer[0]);
    if (!IsSafeLeafName(chosen))
    {
        SalMessageBox(MainWindow->HWindow, LoadStr(IDS_PATHOP_BADNAME),
                      LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
        return;
    }
    if (CompareStringW(LOCALE_INVARIANT, 0, chosen.c_str(), -1, leaf.c_str(), -1) == CSTR_EQUAL)
    {
        ClearResult(result, SAL_PATHOP_OK);
        if (result != NULL)
            result->Accepted = 1;
        return;
    }
    std::wstring target = parent;
    if (!target.empty() && target.back() != L'\\')
        target.push_back(L'\\');
    target += chosen;
    if (!MoveFileW(ExtendedPath(path).c_str(), ExtendedPath(target.c_str()).c_str()))
    {
        ShowPathError(GetLastError());
        return;
    }
    ClearResult(result, SAL_PATHOP_OK);
    if (result != NULL)
        result->Accepted = 1;
}

void SalCreateDirectoryPath(const wchar_t* path, CSalamanderPathOperationResult* result)
{
    ClearResult(result, SAL_PATHOP_ERROR);
    if (!RequireMainThread(result))
        return;
    CFilesWindow* panel = PathOperationPanel();
    if (panel == NULL || OperationBusy(panel) || MainWindow == NULL)
    {
        ClearResult(result, SAL_PATHOP_NOT_AVAILABLE);
        return;
    }
    if (path == NULL || path[0] == 0)
        return;
    if (!CheckAndCreateDirectoryW(path, MainWindow->HWindow, FALSE, NULL, TRUE))
    {
        ShowPathError(GetLastError());
        return;
    }
    ClearResult(result, SAL_PATHOP_OK);
    if (result != NULL)
        result->Accepted = 1;
}

BOOL SalTryTreeViewFileCommand(UINT command)
{
    if (MainWindow == NULL ||
        (command != CM_COPYFILES && command != CM_MOVEFILES &&
         command != CM_DELETEFILES && command != CM_RENAMEFILE &&
         command != CM_CREATEDIR && command != CM_PROPERTIES &&
         command != CM_EDITPROPERTIES))
        return FALSE;
    HWND focus = GetFocus();
    CFilesWindow* owner = NULL;
    if (MainWindow->LeftPanel != NULL && MainWindow->LeftPanel->HTreeView == focus)
        owner = MainWindow->LeftPanel;
    else if (MainWindow->RightPanel != NULL && MainWindow->RightPanel->HTreeView == focus)
        owner = MainWindow->RightPanel;
    if (owner == NULL || owner->HTreeView == NULL)
        return FALSE;
    HTREEITEM selected = TreeView_GetSelection(owner->HTreeView);
    CTreeViewNodeData* data = selected != NULL ? GetTreeViewItemDataPtr(owner->HTreeView, selected) : NULL;
    if (data == NULL || data->FullPath == NULL || data->FullPath[0] == 0)
        return TRUE;
    const std::wstring path = Utf8ToWide(data->FullPath);
    if (path.empty())
        return TRUE;
    const wchar_t* paths[] = {path.c_str()};
    CSalamanderPathOperationResult operation;
    if (command == CM_PROPERTIES || command == CM_EDITPROPERTIES)
    {
        if (!SHObjectProperties(MainWindow->HWindow, SHOP_FILEPATH, path.c_str(), NULL))
        {
            DWORD error = GetLastError();
            ShowPathError(error != 0 ? error : ERROR_GEN_FAILURE);
        }
        return TRUE;
    }
    if (command == CM_CREATEDIR)
    {
        std::wstring leaf;
        const std::wstring parent = data->Type == tvntDirectory ? path : ParentDirectory(path, &leaf);
        if (parent.empty())
            return TRUE;
        std::vector<char> buffer(SAL_MAX_PATH, 0);
        CTruncatedString subject;
        subject.SetW(L"%s", path.c_str());
        char* history[1];
        history[0] = NULL;
        CCopyMoveDialog dialog(MainWindow->HWindow, &buffer[0], SAL_MAX_PATH,
                               LoadStr(IDS_CREATEDIRECTORY_TITLE), &subject, IDD_RENAMEDIALOG,
                               history, 0, FALSE);
        if (dialog.Execute() != IDOK)
            return TRUE;
        const std::wstring chosen = Utf8ToWide(&buffer[0]);
        if (!IsSafeLeafName(chosen))
        {
            SalMessageBox(MainWindow->HWindow, LoadStr(IDS_PATHOP_BADNAME),
                          LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            return TRUE;
        }
        std::wstring created = parent;
        if (created.empty() || (created.back() != L'\\' && created.back() != L'/'))
            created += L'\\';
        created += chosen;
        SalCreateDirectoryPath(created.c_str(), &operation);
    }
    else if (command == CM_RENAMEFILE)
    {
        SalRenamePath(path.c_str(), NULL, &operation);
    }
    else if (command == CM_DELETEFILES)
    {
        const BOOL invert = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        const BOOL permanent = Configuration.UseRecycleBin == 0 ? !invert : invert;
        SalDeletePaths(paths, 1, permanent, &operation);
    }
    else
    {
        CFilesWindow* other = owner == MainWindow->LeftPanel ? MainWindow->RightPanel : MainWindow->LeftPanel;
        if (other == NULL || !other->Is(ptDisk) || other->GetPathW()[0] == 0)
        {
            SalMessageBox(owner->HWindow, LoadStr(IDS_PATHOP_NOTDISK),
                          LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
            return TRUE;
        }
        SalCopyMovePaths(command == CM_COPYFILES, paths, 1, other->GetPathW(), &operation);
    }
    if (operation.Code == SAL_PATHOP_NOT_AVAILABLE)
    {
        SalMessageBox(owner->HWindow, LoadStr(IDS_PATHOP_BUSY),
                      LoadStr(IDS_ERRORTITLE), MB_OK | MB_ICONEXCLAMATION);
    }
    return TRUE;
}

BOOL SalShowTreeViewContextMenu(HWND tree, int screenX, int screenY)
{
    if (tree == NULL || MainWindow == NULL)
        return FALSE;
    HTREEITEM item = NULL;
    if (screenX == -1 && screenY == -1)
    {
        item = TreeView_GetSelection(tree);
    }
    else
    {
        POINT point;
        point.x = screenX;
        point.y = screenY;
        ScreenToClient(tree, &point);
        TVHITTESTINFO hit;
        memset(&hit, 0, sizeof(hit));
        hit.pt = point;
        item = TreeView_HitTest(tree, &hit);
        if (item == NULL || (hit.flags & (TVHT_ONITEMICON | TVHT_ONITEMLABEL | TVHT_ONITEM)) == 0)
            return FALSE;
        TreeView_SelectItem(tree, item);
    }
    if (item == NULL)
        return FALSE;
    HMENU menu = CreatePopupMenu();
    if (menu == NULL)
        return FALSE;
    AppendMenu(menu, MF_STRING, CM_COPYFILES, LoadStr(IDS_TBTT_COPY));
    AppendMenu(menu, MF_STRING, CM_MOVEFILES, LoadStr(IDS_TBTT_MOVE));
    AppendMenu(menu, MF_STRING, CM_DELETEFILES, LoadStr(IDS_TBTT_DELETE));
    AppendMenu(menu, MF_STRING, CM_RENAMEFILE, LoadStr(IDS_TBTT_QUICKRENAME));
    AppendMenu(menu, MF_STRING, CM_CREATEDIR, LoadStr(IDS_TBTT_CREATEDIR));
    AppendMenu(menu, MF_SEPARATOR, 0, NULL);
    AppendMenu(menu, MF_STRING, CM_PROPERTIES, LoadStr(IDS_TBTT_PROPERTIES));
    if (screenX == -1 && screenY == -1)
    {
        RECT rect;
        if (TreeView_GetItemRect(tree, item, &rect, TRUE))
        {
            POINT origin;
            origin.x = rect.left;
            origin.y = rect.bottom;
            ClientToScreen(tree, &origin);
            screenX = origin.x;
            screenY = origin.y;
        }
    }
    SetFocus(tree);
    const UINT command = static_cast<UINT>(TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, screenX, screenY, 0, tree, NULL));
    DestroyMenu(menu);
    if (command != 0)
        SalTryTreeViewFileCommand(command);
    return TRUE;
}
