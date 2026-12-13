// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-13 | Match stable plugin identities by DLL name as a fallback. | Associations persisted when a plugin identity was its DLL path must still resolve after the plugin gains or loses a registry key name. | https://github.com/KRtkovo-eu-AI/salamander/issues/987 | meta/muse-ember-1.1:free |
// | 2026-12-09 | Keep one registration for each Salamatrix runtime. | A stray copy outside plugins\extension-runtimes must not be loaded beside the canonical module. | | Grok 4.7 |
// | 2026-12-06 | Move missing-runtime notices out of plugin loading. | The notice could hold open an updater dialog before the application window was visible. | https://github.com/KRtkovo-eu-AI/salamander/issues/943 | GPT-6 |
// | 2026-12-02 | Share the Last Command label with another menu. | Extensions mirrors the Plugins item, including its shortcut. | | Grok 4.7 |
// | 2026-11-28 | Restore native updater workers when global unload is aborted. | Preserve process-close preflight and allow retry after a plugin refuses shutdown. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-10 | Stop classifying Encrypt as unsupported on x64 by path. | Allow a working x64 Encrypt plug-in to reach normal DLL loading while retaining the WinSCP exception. | | GPT-6 (Codex) |
// | 2026-11-08 | Resolve plugins by stable registry identity. | Allow canonical file associations to locate the current session plugin without using an ordinal heuristic. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-06 | Retain deferred modules when a plug-in refuses shutdown. | A failed Release may leave a consumer executing provider code until a successful retry. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
// | 2026-11-05 | Flatten extension toolbar SVG icons with BGRA channel order. | Premul composite was mixing the red background into the blue channel. | | Composer |
// | 2026-11-04 | Unmap plug-in DLLs only after every plug-in Release returns. | Salamatrix pump threads were still executing inside javascriptruntime.spl and powershellruntime.spl when those DLLs were unloaded on exit. | https://github.com/KRtkovo-eu-AI/salamander/issues/770 https://github.com/KRtkovo-eu-AI/salamander/issues/750 | Grok 4.7 |
// | 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |
// | 2026-11-04 | Report extensions whose runtime is missing after startup. | Activation was skipped with no dialog when Node.js, Python, or another interpreter was not installed. | | Grok 4.7 |

#include "precomp.h"

#include <string>

#include "menu.h"
#include "drivelst.h"
#include "cfgdlg.h"
#include "plugins.h"
#include "fileswnd.h"
#include "mainwnd.h"
#include "toolbar.h"
#include "svg.h"
#include "zip.h"
#include "pack.h"
#include "dialogs.h"
#include "common/winlibdpi.h"
#include "common/widepath.h"

// header for saving a DIB to the registry

#define DIB_METHOD_STORE 1   // direct storage 1:1
#define DIB_METHOD_HUFFMAN 2 // static huffman codec

namespace
{
BOOL NormalizeStoredPluginVersionWithLeadingZero(char* version, int versionSize)
{
    if (version == NULL || versionSize <= 0)
        return FALSE;

    const char* dot = strchr(version, '.');
    if (dot == NULL || dot[1] != '0' || dot[2] < '1' || dot[2] > '9')
        return FALSE;

    const char* patchEnd = dot + 2;
    while (*patchEnd >= '0' && *patchEnd <= '9')
        ++patchEnd;
    if (*patchEnd == '.')
        return FALSE; // already a three-component version

    char migrated[MAX_PATH];
    const int prefixLength = static_cast<int>(dot - version) + 2;
    _snprintf_s(migrated, _countof(migrated), _TRUNCATE,
                "%.*s.%s", prefixLength, version, dot + 2);
    lstrcpyn(version, migrated, versionSize);
    return TRUE;
}

BOOL NormalizeStoredPluginVersion(char* version, int versionSize,
                                  const char* pluginsDir, const char* dllName)
{
    if (version == NULL || versionSize <= 0 || pluginsDir == NULL || dllName == NULL)
        return FALSE;

    std::wstring modulePath = SalMultiByteToWidePath(pluginsDir, CP_UTF8);
    std::wstring moduleName = SalMultiByteToWidePath(dllName, CP_UTF8);
    if (modulePath.empty() || moduleName.empty())
        return NormalizeStoredPluginVersionWithLeadingZero(version, versionSize);
    if ((moduleName.size() >= 2 && moduleName[1] == L':') ||
        (moduleName.size() >= 2 && moduleName[0] == L'\\' && moduleName[1] == L'\\'))
    {
        modulePath = moduleName;
    }
    else if (!SalPathAppendW(modulePath, moduleName.c_str()))
    {
        return NormalizeStoredPluginVersionWithLeadingZero(version, versionSize);
    }
    modulePath = SalPathAddExtendedPrefixW(modulePath.c_str());

    HINSTANCE module = NOHANDLES(LoadLibraryExW(
        modulePath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE));
    HANDLES_ADD(__htLibrary, __hoLoadLibraryEx, module);
    if (module == NULL)
        return NormalizeStoredPluginVersionWithLeadingZero(version, versionSize);

    BOOL normalized = FALSE;
    HRSRC resource = FindResource(module, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (resource != NULL)
    {
        HGLOBAL loadedResource = LoadResource(module, resource);
        DWORD resourceSize = SizeofResource(module, resource);
        const BYTE* first = loadedResource != NULL
                                ? static_cast<const BYTE*>(LockResource(loadedResource))
                                : NULL;
        const BYTE* end = first != NULL ? first + resourceSize : NULL;
        const DWORD signature = 0xFEEF04BD;
        const BYTE* iterator = first;
        while (iterator != NULL && iterator + sizeof(signature) <= end &&
               memcmp(iterator, &signature, sizeof(signature)) != 0)
        {
            ++iterator;
        }
        if (iterator != NULL && iterator + sizeof(VS_FIXEDFILEINFO) <= end)
        {
            const VS_FIXEDFILEINFO* info =
                reinterpret_cast<const VS_FIXEDFILEINFO*>(iterator);
            const unsigned major = HIWORD(info->dwFileVersionMS);
            const unsigned minor = LOWORD(info->dwFileVersionMS);
            const unsigned patch = HIWORD(info->dwFileVersionLS);
            if (patch != 0)
            {
                char legacy[64];
                char semantic[64];
                _snprintf_s(legacy, _countof(legacy), _TRUNCATE,
                            "%u.%u%u", major, minor, patch);
                _snprintf_s(semantic, _countof(semantic), _TRUNCATE,
                            "%u.%u.%u", major, minor, patch);
                const size_t legacyLength = strlen(legacy);
                const size_t storedLength = strlen(version);
                const char boundary = storedLength >= legacyLength
                                          ? version[legacyLength]
                                          : 0;
                if (storedLength >= legacyLength &&
                    strncmp(version, legacy, legacyLength) == 0 &&
                    (boundary == 0 ||
                     ((boundary < '0' || boundary > '9') && boundary != '.')))
                {
                    char migrated[MAX_PATH];
                    _snprintf_s(migrated, _countof(migrated), _TRUNCATE,
                                "%s%s", semantic, version + legacyLength);
                    lstrcpyn(version, migrated, versionSize);
                    normalized = TRUE;
                }
            }
        }
    }
    HANDLES(FreeLibrary(module));
    if (!normalized)
        normalized = NormalizeStoredPluginVersionWithLeadingZero(version, versionSize);
    return normalized;
}
}

struct CDIBHeader
{
    BYTE Method; // DIB_METHOD_xxx
    WORD bmWidth;
    WORD bmHeight;
    WORD bmWidthBytes;
    BYTE bmPlanes;
    BYTE bmBitsPixel;
};

//****************************************************************************
//
// CreateGrayscaleAndMaskBitmaps
//
// Creates a new 24-bit bitmap, copies the source bitmap into it
// and converts it to grayscale (leaving the transparent color unchanged).
//

BOOL CreateGrayscaleDIB(HBITMAP hSource, COLORREF transparent, HBITMAP& hGrayscale)
{
    CALL_STACK_MESSAGE1("CreateGrayscaleDIB(, , ,)");
    BOOL ret = FALSE;
    VOID* lpvBits = NULL;
    hGrayscale = NULL;
    HDC hDC = HANDLES(GetDC(NULL));

    // retrieve the bitmap dimensions
    BITMAPINFO bi;
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biBitCount = 0; // we don't want a palette

    if (!GetDIBits(hDC,
                   hSource,
                   0, 0,
                   NULL,
                   &bi,
                   DIB_RGB_COLORS))
    {
        TRACE_E("GetDIBits failed");
        goto exitus;
    }

    if (bi.bmiHeader.biSizeImage == 0)
    {
        TRACE_E("bi.bmiHeader.biSizeImage = 0");
        goto exitus;
    }

    // required color depth is 24 bits
    bi.bmiHeader.biSizeImage = ((((bi.bmiHeader.biWidth * 24) + 31) & ~31) >> 3) * bi.bmiHeader.biHeight;
    // allocate the required space
    lpvBits = malloc(bi.bmiHeader.biSizeImage);
    if (lpvBits == NULL)
    {
        TRACE_E("malloc failed");
        goto exitus;
    }

    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 24;
    bi.bmiHeader.biCompression = BI_RGB;

    // retrieve the actual bitmap data
    if (!GetDIBits(hDC,
                   hSource,
                   0, bi.bmiHeader.biHeight,
                   lpvBits,
                   &bi,
                   DIB_RGB_COLORS))
    {
        TRACE_E("GetDIBits failed");
        goto exitus;
    }

    // convert to grayscale
    BYTE* rgb;
    rgb = (BYTE*)lpvBits;
    int i;
    for (i = 0; i < bi.bmiHeader.biWidth * bi.bmiHeader.biHeight; i++)
    {
        BYTE r = rgb[2];
        BYTE g = rgb[1];
        BYTE b = rgb[0];
        if (transparent != RGB(r, g, b))
        {
            BYTE brightness = GetGrayscaleFromRGB(r, g, b);
            rgb[0] = rgb[1] = rgb[2] = brightness;
        }
        rgb += 3;
    }

    // create a new bitmap from the grayscale data
    hGrayscale = HANDLES(CreateDIBitmap(hDC,
                                        &bi.bmiHeader,
                                        (LONG)CBM_INIT,
                                        lpvBits,
                                        &bi,
                                        DIB_RGB_COLORS));
    if (hGrayscale == NULL)
    {
        TRACE_E("CreateDIBitmap failed");
        goto exitus;
    }

    ret = TRUE;
exitus:
    if (lpvBits != NULL)
        free(lpvBits);
    if (hDC != NULL)
        HANDLES(ReleaseDC(NULL, hDC));
    return ret;
}

BOOL SaveIconList(HKEY hKey, const char* valueName, CIconList* iconList)
{
    BYTE* rawPNG;
    DWORD rawPNGSize;
    if (iconList->SaveToPNG(&rawPNG, &rawPNGSize))
    {
        BOOL ret = SetValue(hKey, valueName, REG_BINARY, rawPNG, rawPNGSize);
        free(rawPNG);
        return ret;
    }
    else
        return FALSE;
}

BOOL LoadIconList(HKEY hKey, const char* valueName, CIconList** iconList)
{
    DWORD bufferSize;
    if (!GetSize(hKey, valueName, REG_BINARY, bufferSize))
        return FALSE;

    BYTE* buff = (BYTE*)malloc(bufferSize);
    if (buff == NULL)
        return FALSE;

    if (!GetValue(hKey, valueName, REG_BINARY, buff, bufferSize))
    {
        free(buff);
        return FALSE;
    }

    *iconList = new CIconList();
    //(*iconList)->Dump = TRUE;
    BOOL ret = (*iconList)->CreateFromRawPNG(buff, bufferSize, 16);
    if (!ret)
    {
        delete *iconList;
        *iconList = NULL;
    }
    free(buff);
    return ret;
}

/*
BOOL
SaveDIB(HKEY hKey, const char *valueName, HBITMAP hBitmap)
{
  BITMAP bmp;
  if (GetObject(hBitmap, sizeof(bmp), &bmp) == 0 || bmp.bmBits == NULL)
  {
    TRACE_E("GetObject failed");
    return FALSE;
  }

  DWORD buffSize = sizeof(CDIBHeader) + bmp.bmWidthBytes * bmp.bmHeight;
  BYTE *buff = (BYTE*)malloc(buffSize);
  if (buff == NULL)
  {
    TRACE_E(LOW_MEMORY);
    return FALSE;
  }

  CDIBHeader *hdr = (CDIBHeader*)buff;
  hdr->Method = DIB_METHOD_HUFFMAN;
  hdr->bmWidth = (BYTE)bmp.bmWidth;
  hdr->bmHeight = (WORD)bmp.bmHeight;
  hdr->bmWidthBytes = (WORD)bmp.bmWidthBytes;
  hdr->bmPlanes = (BYTE)bmp.bmPlanes;
  hdr->bmBitsPixel = (BYTE)bmp.bmBitsPixel;

  // try to compress the data using the codec
  CStaticHuffmanCodec codec;
  DWORD compressed;
  compressed = codec.EncodeBuffer((const BYTE *)bmp.bmBits,
                                  buff + sizeof(CDIBHeader),
                                  bmp.bmWidthBytes * bmp.bmHeight);
  if (compressed == 0)
  {
    hdr->Method = DIB_METHOD_STORE;
    compressed = bmp.bmWidthBytes * bmp.bmHeight;
    memcpy(buff + sizeof(CDIBHeader), bmp.bmBits, compressed);
  }

  LONG res = RegSetValueEx(hKey, valueName, 0, REG_BINARY, buff, sizeof(CDIBHeader) + compressed);
  delete(buff);

  return TRUE;
}

BOOL
LoadDIB(HKEY hKey, const char *valueName, HBITMAP *hBitmap)
{
  DWORD gettedType;
  DWORD bufferSize;
  LONG res = SalRegQueryValueEx(hKey, valueName, 0, &gettedType, NULL, &bufferSize);
  if (res != ERROR_SUCCESS || gettedType != REG_BINARY)
    return FALSE;

  BYTE *buff = (BYTE*)malloc(bufferSize + 4);  // +4 because CStaticHuffmanCodec::DecodeBuffer() reads four bytes past the buffer (it doesn't use the values but reading beyond the allocated buffer sometimes caused exceptions)
  if (buff == NULL)
  {
    TRACE_E(LOW_MEMORY);
    return FALSE;
  }
  *(DWORD *)(buff + bufferSize) = 0;  // clear the buffer overflow so it does not contain random values
  DWORD bufferSize2 = bufferSize;
  res = SalRegQueryValueEx(hKey, valueName, 0, &gettedType, buff, &bufferSize2);
  if (res != ERROR_SUCCESS || bufferSize2 != bufferSize)
  {
    free(buff);
    return FALSE;
  }
  CDIBHeader *hdr = (CDIBHeader*)buff;
  if (hdr->Method != DIB_METHOD_STORE && hdr->Method != DIB_METHOD_HUFFMAN)
  {
    TRACE_E("LoadDIB: unknown CDIBHeader Method");
    free(buff);
    return FALSE;
  }

  BITMAPINFO *bi = (BITMAPINFO*) calloc(sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD), 1);
  if (bi == NULL)
  {
    TRACE_E(LOW_MEMORY);
    free(buff);
    return FALSE;
  }

  bi->bmiHeader.biSize = sizeof(bi->bmiHeader);
  bi->bmiHeader.biWidth = hdr->bmWidth;
  bi->bmiHeader.biHeight = -hdr->bmHeight;  // top-down
  bi->bmiHeader.biPlanes = hdr->bmPlanes;
  bi->bmiHeader.biBitCount = hdr->bmBitsPixel;
  bi->bmiHeader.biCompression = BI_RGB;
  bi->bmiHeader.biClrUsed = 256;
  memcpy(bi->bmiColors, ColorTable, 256 * sizeof(RGBQUAD));

  void *lpBits = NULL;
  HBITMAP hBmp = HANDLES(CreateDIBSection(NULL, bi, DIB_RGB_COLORS, &lpBits, NULL, 0));
  free(bi);
  if (hBmp == NULL)
  {
    TRACE_E("CreateDIBSection failed");
    free(buff);
    return FALSE;
  }

  if (hdr->Method == DIB_METHOD_STORE)
    memcpy(lpBits, buff + sizeof(CDIBHeader), hdr->bmWidthBytes * hdr->bmHeight);
  else
  {
    // DIB_METHOD_HUFFMAN
    CStaticHuffmanCodec codec;
    DWORD uncompressed;
    uncompressed = codec.DecodeBuffer((const BYTE *)buff + sizeof(CDIBHeader),
                                      bufferSize2 - sizeof(CDIBHeader),
                                      (BYTE*)lpBits,
                                      hdr->bmWidthBytes * hdr->bmHeight);
    if (uncompressed == 0 ||
        uncompressed != (DWORD)(hdr->bmWidthBytes * hdr->bmHeight))
    {
      TRACE_E("Error in decompression of DIB (Huffman)");
      free(buff);
      DeleteObject(hBmp);
      return FALSE;
    }
  }
  free(buff);
  *hBitmap = hBmp;

  return TRUE;
}
*/
/*
#define ROP_DSna 0x00220326
HICON GetIconFromDIB(HBITMAP hBitmap, int index)
{
  // create a B&W mask and a color bitmap according to the display
  HDC hDC = HANDLES(GetDC(NULL));
  HBITMAP hMask = HANDLES(CreateBitmap(16, 16, 1, 1, NULL));
  HBITMAP hColor = HANDLES(CreateCompatibleBitmap(hDC, 16, 16));
  HANDLES(ReleaseDC(NULL, hDC));

  hDC = HANDLES(CreateCompatibleDC(NULL));
  SelectObject(hDC, hColor);

  // borrow hDCMask to copy the source bitmap into hDC
  HDC hDCMask = HANDLES(CreateCompatibleDC(NULL));
  SelectObject(hDCMask, hBitmap);
  BitBlt(hDC, 0, 0, 16, 16, hDCMask, 0, 0, SRCCOPY);

  // select the mask into hDCMask
  SelectObject(hDCMask, hMask);

  // purple is the transparent color
  SetBkColor(hDC, RGB(255, 0, 255));

  BitBlt(hDCMask, 0, 0, 16, 16, hDC, 0, 0, SRCCOPY);
  BitBlt(hDC, 0, 0, 16, 16, hDCMask, 0, 0, ROP_DSna);

  HANDLES(DeleteDC(hDC));
  HANDLES(DeleteDC(hDCMask));

  ICONINFO ii;
  ii.fIcon    = TRUE;
  ii.xHotspot = 0;
  ii.yHotspot = 0;
  ii.hbmColor = hColor;
  ii.hbmMask  = hMask;
  HICON hIcon = HANDLES(CreateIconIndirect(&ii));

  HANDLES(DeleteObject(hColor));
  HANDLES(DeleteObject(hMask));

  return hIcon;
}
*/
/* this version did not work on older Windows (before W2K), icons had transparent areas
HICON GetIconFromDIB(HBITMAP hBitmap, int index)
{
  // the color bitmap must be compatible with the display
  HDC hDC = HANDLES(GetDC(NULL));
  HBITMAP hMask = HANDLES(CreateBitmap(16, 16, 1, 1, NULL)); // the mask must be B&W
  HBITMAP hColor = HANDLES(CreateCompatibleBitmap(hDC, 16, 16));
  HANDLES(ReleaseDC(NULL, hDC));

  HDC hSrcDC = HANDLES(CreateCompatibleDC(NULL));
  HBITMAP hOldSrcBmp = (HBITMAP)SelectObject(hSrcDC, hBitmap);

  HDC hDstDC = HANDLES(CreateCompatibleDC(NULL));
  HBITMAP hOldDstBmp = (HBITMAP)SelectObject(hDstDC, hMask);

  // mask: purple becomes white, others black
  SetBkColor(hSrcDC, RGB(255, 0, 255));
  BitBlt(hDstDC, 0, 0, 16, 16, hSrcDC, 0, 0, SRCCOPY);

  // color part: copy colors
  SelectObject(hDstDC, hColor);
  BitBlt(hDstDC, 0, 0, 16, 16, hSrcDC, 0, 0, SRCCOPY);
  // the masked part must be blackened
  SelectObject(hSrcDC, hMask);
  BitBlt(hDstDC, 0, 0, 16, 16, hSrcDC, 0, 0, 0x00220326); // "DSna" Ternary Raster Operations

  SelectObject(hDstDC, hOldDstBmp);
  HANDLES(DeleteDC(hDstDC));

  SelectObject(hSrcDC, hOldSrcBmp);
  HANDLES(DeleteDC(hSrcDC));

  ICONINFO ii;
  ii.fIcon = TRUE;
  ii.xHotspot = 0;
  ii.yHotspot = 0;
  ii.hbmMask = hMask;
  ii.hbmColor = hColor;
  HICON hIcon = HANDLES(CreateIconIndirect(&ii));
  HANDLES(DeleteObject(hMask));
  HANDLES(DeleteObject(hColor));
  return hIcon;
}

*/

//
// ****************************************************************************
// CPlugins
//

CPlugins::~CPlugins()
{
    int i;
    for (i = 0; i < Order.Count; i++)
        free(Order[i].DLLName);
    Order.DetachMembers();

    if (LastPlgCmdPlugin != NULL)
    {
        free(LastPlgCmdPlugin);
        LastPlgCmdPlugin = NULL;
    }
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->GetLoaded())
        {
            TRACE_E("Plugin " << Data[i]->Name << " is still loaded!");
        }
    }
    HANDLES(DeleteCriticalSection(&DataCS));
}

BOOL CPlugins::IsPluginFS(const char* fsName, int& index, int& fsNameIndex)
{
    index = -1;
    fsNameIndex = -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->SupportFS)
        {
            int j;
            for (j = 0; j < p->FSNames.Count; j++)
            {
                if (StrICmp(p->FSNames[j], fsName) == 0)
                {
                    index = i;
                    fsNameIndex = j;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

BOOL CPlugins::AreFSNamesFromSamePlugin(const char* fsName1, const char* fsName2, int& fsName2Index)
{
    fsName2Index = -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->SupportFS)
        {
            int j;
            for (j = 0; j < p->FSNames.Count; j++)
            {
                if (StrICmp(p->FSNames[j], fsName1) == 0) // fsName1 found
                {
                    int k;
                    for (k = 0; k < p->FSNames.Count; k++)
                    {
                        if (StrICmp(p->FSNames[k], fsName2) == 0)
                        {
                            fsName2Index = k;
                            return TRUE; // fsName2 found in the same plugin
                        }
                    }
                    return FALSE;
                }
            }
        }
    }
    return FALSE;
}

BOOL CPlugins::FindLastCommand(int* pluginIndex, int* menuItemIndex, BOOL rebuildDynMenu, HWND parent)
{
    // we must know the path to the plugin that owned the last command
    if (LastPlgCmdPlugin != NULL)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            CPluginData* p = Data[i];
            // locate the plugin
            if (stricmp(p->DLLName, LastPlgCmdPlugin) == 0)
            {
                if (p->GetLoaded()) // if the plugin isn't loaded we pretend we didn't find anything
                {
                    // last-cmd from dynamic menu: rebuild required so we show the item from the
                    // updated menu version (otherwise after opening a submenu and rebuilding the menu, the last-cmd item could disappear)
                    if (!rebuildDynMenu || !p->SupportDynMenuExt || p->BuildMenu(parent, FALSE))
                    {
                        // find LastPlgCmdID in the plugin menu
                        int j;
                        for (j = 0; j < p->MenuItems.Count; j++)
                        {
                            CPluginMenuItem* menuItem = p->MenuItems[j];
                            if (menuItem->ID == LastPlgCmdID && menuItem->Type == pmitItemOrSeparator &&
                                menuItem->Name != NULL)
                            {
                                *pluginIndex = i;
                                *menuItemIndex = j;
                                return TRUE;
                            }
                        }
                    }
                }
                break; // no further match of DLLName is possible
            }
        }
        // command was not found, clear Last Command item to avoid "resurrection" of old commands after reloading the plugin or re-adding an item to the dynamic menu
        if (LastPlgCmdPlugin != NULL)
            free(LastPlgCmdPlugin);
        LastPlgCmdPlugin = NULL;
    }
    return FALSE;
}

BOOL CPlugins::OnLastCommand(CFilesWindow* panel, HWND parent)
{
    int pluginIndex;
    int menuItemIndex;
    if (FindLastCommand(&pluginIndex, &menuItemIndex, FALSE, parent)) // returns FALSE if the plugin isn't loaded
    {
        CPluginData* pluginData = Data[pluginIndex];
        const int commandID = LastPlgCmdID;
        // Reject an unaudited last command before querying plugin state.
        if (panel != NULL && panel->IsBranchView() &&
            !pluginData->IsBranchCommandAllowed(commandID)) return FALSE;

        // OnLastCommand can be triggered via Ctrl+I so the menu may not be shown
        // and the state cache might not be computed
        CalculateStateCache();

        MENU_ITEM_INFO dummy;
        if (pluginData->GetMenuItemStateType(pluginIndex, menuItemIndex, &dummy))
        {
            BOOL unselect;
            if (pluginData->ExecuteMenuItem2(panel, parent, pluginIndex, commandID, unselect))
            {
                return unselect; // processed, stop
            }
        }
    }
    return FALSE;
}

BOOL CPlugins::ExecuteCommand(int pluginIndex, int menuItemIndex, CFilesWindow* panel, HWND parent)
{
    CPluginData* pluginData = Get(pluginIndex);
    if (pluginData == NULL || menuItemIndex < 0 || menuItemIndex >= pluginData->MenuItems.Count)
        return FALSE;
    if (panel != NULL && panel->IsBranchView() &&
        !pluginData->IsBranchCommandAllowed(pluginData->MenuItems[menuItemIndex]->ID)) return FALSE;
    CalculateStateCache();

    if (pluginData->InitDLL(parent)) // to call GetMenuItemStateType(), PluginIfaceForMenuExt must be initialized
    {
        MENU_ITEM_INFO dummy;
        if (pluginData->GetMenuItemStateType(pluginIndex, menuItemIndex, &dummy))
        {
            int id = pluginData->MenuItems[menuItemIndex]->ID;
            BOOL unselect;
            if (pluginData->ExecuteMenuItem2(panel, parent, pluginIndex, id, unselect))
            {
                return unselect; // processed, stop
            }
        }
    }
    return FALSE;
}

void CPlugins::InitMenuItems(HWND parent, CMenuPopup* root)
{
    // build individual submenus for plugins

    // clear SUIDs and allow potential BuildMenu() calls in all menus
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        Data[i]->ClearSUID();
        Data[i]->DynMenuWasAlreadyBuild = FALSE;
    }

    LastSUID = CM_PLUGINCMD_MIN; // we initialize the counter used for generating SUIDs

    // clear previous items or determine the original count of items in the root menu
    int count = root->GetItemCount();
    if (RootMenuItemsCount == -1)
        RootMenuItemsCount = count;
    if (count > RootMenuItemsCount)
        if (!root->RemoveItemsRange(RootMenuItemsCount, count - 1))
            return; // error

    // add submenus for plugins that have any items and clear their SUIDs
    // (new numbers will be assigned)
    count = RootMenuItemsCount;
    UpdatePluginsOrder(Configuration.KeepPluginsSorted);
    for (i = 0; i < Order.Count; i++)
    {
        int orderIndex = Order[i].Index;
        CPluginData* p = Data[orderIndex];
        p->SubMenu = NULL;                                  // this plugin has no submenu yet
        if (p->SupportDynMenuExt || p->MenuItems.Count > 0) // dynamic menu or it has some items
        {
            // due to SkillLevel reduction the submenu might be empty; skip empty submenus
            BOOL containVisibleItem = p->SupportDynMenuExt;
            if (!containVisibleItem)
            {
                int j;
                for (j = 0; j < p->MenuItems.Count; j++)
                {
                    if (p->MenuItems[j]->SkillLevel & CfgSkillLevelToMenu(Configuration.SkillLevel))
                    {
                        containVisibleItem = TRUE;
                        break;
                    }
                    else
                    {
                        if (p->MenuItems[j]->Type == pmitStartSubmenu)
                        { // if this is a submenu we must skip all its items and submenus
                            int level = 1;
                            for (j++; j < p->MenuItems.Count; j++)
                            {
                                CPluginMenuItemType type = p->MenuItems[j]->Type;
                                if (type == pmitStartSubmenu)
                                    level++;
                                else
                                {
                                    if (type == pmitEndSubmenu && --level == 0)
                                        break; // end of submenu reached
                                }
                            }
                        }
                    }
                }
            }
            if (containVisibleItem)
            {
                MENU_ITEM_INFO mi;
                if (count == RootMenuItemsCount && RootMenuItemsCount != 0)
                { // first submenu -> a separator must be added
                    mi.Mask = MENU_MASK_TYPE;
                    mi.Type = MENU_TYPE_SEPARATOR;
                    root->InsertItem(count++, TRUE, &mi);
                }

                // insert an empty submenu for the plugin
                mi.Mask = MENU_MASK_TYPE | MENU_MASK_SUBMENU | MENU_MASK_STRING |
                          MENU_MASK_IMAGEINDEX | MENU_MASK_ID;
                mi.Type = MENU_TYPE_STRING;

#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
                if (IsPluginUnsupportedOnX64(p->DLLName))
                {
                    mi.Mask |= MENU_MASK_STATE;
                    mi.State = MENU_STATE_GRAYED;
                }
#endif // _WIN64

                char pluginName[300];
                lstrcpyn(pluginName, p->Name, 299);
                DuplicateAmpersands(pluginName, 299); // plugin name can contain '&'

                mi.String = pluginName;
                mi.ImageIndex = (p->PluginSubmenuIconIndex != -1) ? orderIndex : -1;
                mi.SubMenu = new CMenuPopup();
                p->SubMenu = (CMenuPopup*)mi.SubMenu; // assign this submenu to this plugin
                mi.ID = CML_PLUGINS_SUBMENU;
                root->InsertItem(count++, TRUE, &mi);
            }
        }
    }

    // compute a new CPluginsStateCache::ActualStateMask and other variables (if worthwhile)
    // later CPluginData::GetMaskForMenuItems will determine the mask from them
    CalculateStateCache();
    UpdateLastCommandItem(parent, root);
}

void CPlugins::UpdateLastCommandItem(HWND parent, CMenuPopup* root)
{
    if (root == NULL)
        return;

    // set the Last Command item
    char lastCmdStr[800];
    MENU_ITEM_INFO lcmii;
    lcmii.Type = MENU_TYPE_STRING;
    lcmii.Mask = MENU_MASK_TYPE | MENU_MASK_STRING | MENU_MASK_STATE | MENU_MASK_FLAGS;
    lcmii.Flags = MENU_FLAG_NOHOTKEY; // prevent AssignHotKeys from adding a hot key to this item
    lcmii.String = lastCmdStr;
    BOOL setToDefaultItem = TRUE;
    int pluginIndex;
    int menuItemIndex;
    if (FindLastCommand(&pluginIndex, &menuItemIndex, TRUE, parent))
    {
        CPluginData* pluginData = Data[pluginIndex];
        CPluginMenuItem* menuItem = pluginData->MenuItems[menuItemIndex];
        if (menuItem->Name != NULL) // display the item even if it doesn't match the current skill level
        {
            lcmii.State = 0;
            pluginData->GetMenuItemStateType(pluginIndex, menuItemIndex, &lcmii);

            lstrcpyn(lastCmdStr, pluginData->Name, 299);
            char* s = strchr(lastCmdStr, '('); // drop text in parentheses from plugin name ("WinSCP (SFTP/SCP Client)" -> "WinSCP")
            if (s != NULL)
            {
                char* e = strchr(s + 1, ')');
                if (s > lastCmdStr && *(s - 1) == ' ')
                    s--;
                if (e != NULL)
                    memmove(s, e + 1, strlen(e + 1) + 1);
            }
            DuplicateAmpersands(lastCmdStr, 299); // plugin name may contain '&'character
            strcat(lastCmdStr, ": ");
            int cmdNameOffset = (int)strlen(lastCmdStr);
            strcpy(lastCmdStr + cmdNameOffset, menuItem->Name);

            // remove the hint from the text if it is present
            if ((menuItem->HotKey & HOTKEY_HINT) != 0)
            {
                char* p = lastCmdStr + cmdNameOffset;
                while (*p != 0)
                {
                    if (*p == '\t')
                    {
                        *p = 0;
                        break;
                    }
                    p++;
                }
            }

            // append the hot key from the original string
            const char* hotKey = LoadStr(IDS_MENU_PLG_LASTCMD);
            while (*hotKey != 0 && *hotKey != '\t')
                hotKey++;
            strcat(lastCmdStr, hotKey);
            // remove the ampersand so it doesn't interfere with plugin hot keys
            RemoveAmpersands(lastCmdStr + cmdNameOffset);
            DuplicateAmpersands(lastCmdStr + cmdNameOffset, 500); // if the command contained &&, we need to restore it
            setToDefaultItem = FALSE;
        }
    }
    if (setToDefaultItem)
    {
        // the old command isn't available, insert a disabled default item there
        lcmii.State = MENU_STATE_GRAYED;
        strcpy(lastCmdStr, LoadStr(IDS_MENU_PLG_LASTCMD));
    }
    root->SetItemInfo(CM_LAST_PLUGIN_CMD, FALSE, &lcmii);
}

BOOL CPlugins::InitPluginsBar(CToolBar* bar)
{
    UpdatePluginsOrder(Configuration.KeepPluginsSorted);
    TLBI_ITEM_INFO2 tii;
    int i;
    for (i = 0; i < Order.Count; i++)
    {
        int orderIndex = Order[i].Index;
        CPluginData* plugin = Plugins.Get(orderIndex);
        if (plugin == NULL || plugin->MenuItems.Count == 0 && !plugin->SupportDynMenuExt || !GetShowInBar(orderIndex))
            continue;

        tii.Mask = TLBI_MASK_STYLE | TLBI_MASK_IMAGEINDEX | TLBI_MASK_ID;
        tii.Style = TLBI_STYLE_WHOLEDROPDOWN | TLBI_STYLE_DROPDOWN;
        tii.ImageIndex = orderIndex;
        tii.ID = CM_PLUGINCMD_MIN + orderIndex; // mainwnd3 receives this as WM_USER_TBDROPDOWN
        bar->InsertItem2(0xFFFFFFFF, TRUE, &tii);
    }
    return TRUE;
}

BOOL CPlugins::InitPluginMenuItemsForBar(HWND parent, int index, CMenuPopup* menu)
{
    CPluginData* plugin = Plugins.Get(index);
    if (plugin == NULL)
    {
        TRACE_E("Plugin does not exist, index=" << index);
        return FALSE;
    }
    // clear SUIDs and allow potential BuildMenu() calls in all menus
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        Data[i]->ClearSUID();
        Data[i]->DynMenuWasAlreadyBuild = FALSE;
    }

    LastSUID = CM_PLUGINCMD_MIN; // initialize the counter used for generating SUIDs
    CalculateStateCache();
    if (menu->GetPopupID() != CML_PLUGINS_SUBMENU)
        TRACE_E("CPlugins::InitPluginMenuItemsForBar() internal warning: wrong menu ID in, imagelists will not be destroyed!");
    plugin->InitMenuItems(parent, index, menu);
    int pixelSize = GetIconSizeForDPI(ICONSIZE_16, (int)WinLibDPIGetWindowDPI(parent));
    menu->SetImageList(plugin->CreateImageList(TRUE, pixelSize), TRUE); // the imagelist is destroyed in CMainWindow::WindowProc / WM_USER_UNINITMENUPOPUP (menu must have ID CML_PLUGINS_SUBMENU)
    menu->SetHotImageList(plugin->CreateImageList(FALSE, pixelSize), TRUE);
    plugin->ReleasePluginDynMenuIcons(); // icons are in the menu image lists and this object is no longer needed (everything is obtained again when the menu shows next time)
    return TRUE;
}

static int FocusedArchiveFormat(const CFileData* file)
{
    if (file == NULL)
        return 0;
    try
    {
        if (file->UseWideName())
        {
            // Name may be a shortened display alias without its extension.
            if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, file->NameW, -1, NULL, 0, NULL, NULL) <= 0)
                return 0;
            const std::string name = SalWideToMultiBytePath(file->NameW, CP_UTF8);
            return name.empty() ? 0 : PackerFormatConfig.PackIsArchive(name.c_str());
        }
        return file->Name != NULL ? PackerFormatConfig.PackIsArchive(file->Name) : 0;
    }
    catch (const std::bad_alloc&)
    {
        return 0;
    }
}

void CPlugins::CalculateStateCache()
{
    StateCache.Clean();
    StateCache.ActualStateMask = MENU_EVENT_TRUE;
    //  if (count > RootMenuItemsCount)
    //  {
    // MENU_EVENT_THIS_PLUGIN_XXX and MENU_EVENT_TARGET_THIS_PLUGIN_XXX are set for
    // each plugin separately in CPluginData::InitMenuItems

    // MENU_EVENT_DISK, ActiveUnpackerIndex, ActivePackerIndex, ActiveFSIndex
    if (MainWindow->GetActivePanel()->Is(ptDisk))
        StateCache.ActualStateMask |= MENU_EVENT_DISK;
    else
    {
        if (MainWindow->GetActivePanel()->Is(ptZIPArchive))
        {
            int format = PackerFormatConfig.PackIsArchive(MainWindow->GetActivePanel()->GetZIPArchive());
            CPluginData* archivePlugin = NULL;
            if (format != 0) // not an error
            {
                format--;
                int index = PackerFormatConfig.GetUnpackerIndex(format);
                if (index < 0)
                    StateCache.ActiveUnpackerIndex = -index - 1; // it's a plugin
                if (PackerFormatConfig.GetUsePacker(format))
                {
                    index = PackerFormatConfig.GetPackerIndex(format);
                    if (index < 0)
                        StateCache.ActivePackerIndex = -index - 1; // it's a plugin
                }
            }
            else
            {
                archivePlugin = PackGetPluginForArchiveFile(MainWindow->GetActivePanel()->GetZIPArchive(),
                                                           MainWindow->GetActivePanel());
                if (archivePlugin != NULL)
                {
                    StateCache.ActiveUnpackerIndex = Plugins.GetIndex(archivePlugin->GetPluginInterface()->GetInterface());
                    if (archivePlugin->SupportPanelEdit)
                        StateCache.ActivePackerIndex = StateCache.ActiveUnpackerIndex;
                }
            }
        }
        else
        {
            if (MainWindow->GetActivePanel()->Is(ptPluginFS))
            {
                CPluginFSInterfaceEncapsulation* fs = MainWindow->GetActivePanel()->GetPluginFS();
                if (fs->NotEmpty()) // should be "always true"
                {                   // according to the interface, we find the plug-in index in the active panel
                    StateCache.ActiveFSIndex = Plugins.GetIndex(fs->GetPluginInterface());
                }
            }
        }
    }

    // MENU_EVENT_TARGET_DISK, NonactiveUnpackerIndex, NonactivePackerIndex, NonactiveFSIndex
    if (MainWindow->GetNonActivePanel()->Is(ptDisk))
        StateCache.ActualStateMask |= MENU_EVENT_TARGET_DISK;
    else
    {
        if (MainWindow->GetNonActivePanel()->Is(ptZIPArchive))
        {
            int format = PackerFormatConfig.PackIsArchive(MainWindow->GetNonActivePanel()->GetZIPArchive());
            CPluginData* archivePlugin = NULL;
            if (format != 0) // not an error
            {
                format--;
                int index = PackerFormatConfig.GetUnpackerIndex(format);
                if (index < 0)
                    StateCache.NonactiveUnpackerIndex = -index - 1; // it's a plugin
                if (PackerFormatConfig.GetUsePacker(format))
                {
                    index = PackerFormatConfig.GetPackerIndex(format);
                    if (index < 0)
                        StateCache.NonactivePackerIndex = -index - 1; // it's a plugin
                }
            }
            else
            {
                archivePlugin = PackGetPluginForArchiveFile(MainWindow->GetNonActivePanel()->GetZIPArchive(),
                                                           MainWindow->GetNonActivePanel());
                if (archivePlugin != NULL)
                {
                    StateCache.NonactiveUnpackerIndex = Plugins.GetIndex(archivePlugin->GetPluginInterface()->GetInterface());
                    if (archivePlugin->SupportPanelEdit)
                        StateCache.NonactivePackerIndex = StateCache.NonactiveUnpackerIndex;
                }
            }
        }
        else
        {
            if (MainWindow->GetNonActivePanel()->Is(ptPluginFS))
            {
                CPluginFSInterfaceEncapsulation* fs = MainWindow->GetNonActivePanel()->GetPluginFS();
                if (fs->NotEmpty()) // should be "always true"
                {                   // according to the interface, we find the plug-in index in the non-active panel
                    StateCache.NonactiveFSIndex = Plugins.GetIndex(fs->GetPluginInterface());
                }
            }
        }
    }

    // MENU_EVENT_SUBDIR
    BOOL upDir = (MainWindow->GetActivePanel()->Dirs->Count != 0 &&
                  strcmp(MainWindow->GetActivePanel()->Dirs->At(0).Name, "..") == 0);
    if (upDir)
        StateCache.ActualStateMask |= MENU_EVENT_SUBDIR;

    // MENU_EVENT_FILE_FOCUSED, MENU_EVENT_DIR_FOCUSED and MENU_EVENT_UPDIR_FOCUSED
    // + computation of FileUnpackerIndex and FilePackerIndex
    int caret = MainWindow->GetActivePanel()->GetCaretIndex();
    if (caret >= 0)
    {
        if (caret == 0 && upDir)
            StateCache.ActualStateMask |= MENU_EVENT_UPDIR_FOCUSED;
        else
        {
            if (caret < MainWindow->GetActivePanel()->Dirs->Count)
                StateCache.ActualStateMask |= MENU_EVENT_DIR_FOCUSED;
            else
            {
                if (caret < MainWindow->GetActivePanel()->Dirs->Count +
                                MainWindow->GetActivePanel()->Files->Count)
                {
                    StateCache.ActualStateMask |= MENU_EVENT_FILE_FOCUSED;

                    CFileData* file = &MainWindow->GetActivePanel()->Files->At(caret -
                                                                               MainWindow->GetActivePanel()->Dirs->Count);

                    int format = FocusedArchiveFormat(file);
                    if (format != 0) // not an error
                    {
                        format--;
                        int index = PackerFormatConfig.GetUnpackerIndex(format);
                        if (index < 0)
                            StateCache.FileUnpackerIndex = -index - 1; // it's a plugin
                        if (PackerFormatConfig.GetUsePacker(format))
                        {
                            index = PackerFormatConfig.GetPackerIndex(format);
                            if (index < 0)
                                StateCache.FilePackerIndex = -index - 1; // it's a plugin
                        }
                    }
                }
            }
        }
    }

    // MENU_EVENT_FILES_SELECTED a MENU_EVENT_DIRS_SELECTED
    int count = MainWindow->GetActivePanel()->GetSelCount();
    if (count > 0)
    {
        int* buf = (int*)malloc(sizeof(int) * count);
        if (buf != NULL)
        {
            if (MainWindow->GetActivePanel()->GetSelItems(count, buf) == count)
            {
                while (count-- > 0)
                {
                    if (buf[count] > 0 || buf[count] == 0 && !upDir)
                    {
                        if (buf[count] < MainWindow->GetActivePanel()->Dirs->Count)
                            StateCache.ActualStateMask |= MENU_EVENT_DIRS_SELECTED;
                        else
                            StateCache.ActualStateMask |= MENU_EVENT_FILES_SELECTED;
                    }
                }
            }
            free(buf);
        }
        else
            TRACE_E(LOW_MEMORY);
    }
    //  }
}

void CPlugins::InitSubMenuItems(HWND parent, CMenuPopup* submenu)
{
    // we check whether they are not entering any of the plug-in's submenus
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->SubMenu == submenu) // plugin submenu initialization
        {
            if (submenu->GetPopupID() != CML_PLUGINS_SUBMENU)
                TRACE_E("CPlugins::InitSubMenuItems() internal warning: wrong menu ID in, imagelists will not be destroyed!");
            p->InitMenuItems(parent, i, p->SubMenu);
            int pixelSize = GetIconSizeForDPI(ICONSIZE_16, (int)WinLibDPIGetWindowDPI(parent));
            submenu->SetImageList(p->CreateImageList(TRUE, pixelSize), TRUE); // the imagelist is destroyed in CMainWindow::WindowProc / WM_USER_UNINITMENUPOPUP (menu must have ID CML_PLUGINS_SUBMENU)
            submenu->SetHotImageList(p->CreateImageList(FALSE, pixelSize), TRUE);
            break;
        }
    }
}

BOOL CPlugins::ExecuteMenuItem(CFilesWindow* panel, HWND parent, int suid)
{
    BOOL unselect;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* pluginData = Data[i];
        if (pluginData->ExecuteMenuItem(panel, parent, i, suid, unselect))
            return unselect; // processed, stop
    }
    return FALSE;
}

BOOL CPlugins::HelpForMenuItem(HWND parent, int suid)
{
    BOOL helpDisplayed;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* pluginData = Data[i];
        if (pluginData->HelpForMenuItem(parent, i, suid, helpDisplayed))
            return helpDisplayed; // processed, stop
    }
    return FALSE;
}

HIMAGELIST
CPlugins::CreateIconsList(BOOL gray, HWND dpiWindow)
{
    int iconDPI = dpiWindow != NULL ? (int)WinLibDPIGetWindowDPI(dpiWindow) : GetSystemDPI();
    int iconSize = GetIconSizeForDPI(ICONSIZE_16, iconDPI);
    HIMAGELIST hIL = ImageList_Create(iconSize, iconSize, GetImageListColorFlags() | ILC_MASK, 0, 1);
    if (hIL != NULL)
    {
        HICON hDefIcon = SalLoadIcon(HInstance, IDI_PLUGIN, iconSize);
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            CPluginData* p = Data[i];
            if (p->PluginIcons != NULL && p->PluginIconIndex != -1)
            {
                CIconList* iconList = gray ? p->PluginIconsGray : p->PluginIcons;
                if (p->PluginIconsGray == NULL)
                    iconList = p->PluginIcons;
                HICON hIcon = iconList->GetIcon(p->PluginIconIndex, TRUE);
                HICON sizedIcon = hIcon != NULL ?
                                      (HICON)HANDLES_Q(CopyImage(hIcon, IMAGE_ICON, iconSize, iconSize, 0)) :
                                      NULL;
                ImageList_AddIcon(hIL, sizedIcon != NULL ? sizedIcon : hIcon);
                if (sizedIcon != NULL)
                    HANDLES(DestroyIcon(sizedIcon));
                HANDLES(DestroyIcon(hIcon));
            }
            else
                ImageList_AddIcon(hIL, hDefIcon);
        }
        HANDLES(DestroyIcon(hDefIcon));
    }
    return hIL;
}

void CPlugins::AddNamesToListView(HWND hListView, BOOL setOnly, int* numOfLoaded)
{
    CALL_STACK_MESSAGE3("CPlugins::AddNamesToListView(0x%p, %d)", hListView, setOnly);

    // prepare the Order array
    UpdatePluginsOrder(Configuration.KeepPluginsSorted);

    if (!setOnly)
        ListView_DeleteAllItems(hListView);

    int loaded = 0;
    int i;
    for (i = 0; i < Order.Count; i++)
    {
        int orderIndex = Order[i].Index;
        CPluginData* plugin = Data[orderIndex];
        if (plugin->GetLoaded())
            loaded++;
        if (!setOnly)
        {
            LVITEM lvi;
            lvi.mask = LVIF_TEXT;
            lvi.iItem = i;
            lvi.iSubItem = 0;
            char buffEmpty[] = "";
            lvi.pszText = buffEmpty;
            ListView_InsertItem(hListView, &lvi);
        }
        // icon
        LVITEM lvi;
        lvi.mask = LVIF_IMAGE;
        lvi.iItem = i;
        lvi.iSubItem = 0;
        lvi.iImage = orderIndex;
        ListView_SetItem(hListView, &lvi);
        // plugin name
        ListView_SetItemText(hListView, i, 0, plugin->Name);
        // loaded
        ListView_SetItemText(hListView, i, 1,
                             LoadStr(plugin->GetLoaded() ? IDS_PLUGINS_LOADED_YES : IDS_PLUGINS_LOADED_NO));
        // version
        char displayVersion[MAX_PATH];
        lstrcpyn(displayVersion, plugin->Version, _countof(displayVersion));
        NormalizeStoredPluginVersionWithLeadingZero(
            displayVersion, _countof(displayVersion));
        ListView_SetItemText(hListView, i, 2, displayVersion);
        // location
        ListView_SetItemText(hListView, i, 3, plugin->DLLName);
    }
    *numOfLoaded = loaded;
}

void CPlugins::AddThumbLoaderPlugins(TIndirectArray<CPluginData>& thumbLoaderPlugins)
{
    CALL_STACK_MESSAGE1("CPlugins::AddThumbLoaderPlugins()");
    if (MainWindow != NULL && !MainWindow->DoNotLoadAnyPlugins)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            CPluginData* data = Data[i];
            if (data->ThumbnailMasks.GetMasksString()[0] != 0 && // provides thumbnails
                !data->ThumbnailMasksDisabled)                   // not being unloaded/removed
            {
                thumbLoaderPlugins.Add(data);
                if (!thumbLoaderPlugins.IsGood())
                {
                    // thumbLoaderPlugins.ResetState();  // array state reset outside this method (used to detect errors)
                    break;
                }
            }
        }
    }
}

BOOL CPlugins::AddNamesToMenu(CMenuPopup* menu, DWORD firstID, int maxCount, BOOL configurableOnly)
{
    CALL_STACK_MESSAGE5("CPlugins::AddNamesToMenu(0x%p, %u, %d, %d)", menu, firstID, maxCount, configurableOnly);
    UpdatePluginsOrder(Configuration.KeepPluginsSorted);
    int count = min(Order.Count, maxCount);
    MENU_ITEM_INFO mii;
    mii.Mask = MENU_MASK_TYPE | MENU_MASK_ID | MENU_MASK_STRING | MENU_MASK_IMAGEINDEX;
    mii.Type = MENU_TYPE_STRING;
    int i;
    for (i = 0; i < count; i++)
    {
        int orderIndex = Order[i].Index;
        CPluginData* data = Data[orderIndex];
        if (!configurableOnly || data->SupportConfiguration)
        {
            mii.ID = firstID + orderIndex;

            char pluginName[300];
            lstrcpyn(pluginName, data->Name, 299);
            DuplicateAmpersands(pluginName, 299); // plugin name may contain '&' character

            mii.String = (LPTSTR)pluginName;
            mii.ImageIndex = (data->PluginIconIndex != -1) ? orderIndex : -1;
            menu->InsertItem(0xFFFFFFFF, TRUE, &mii);
        }
    }
    if (menu->GetItemCount() == 0)
    {
        mii.Mask = MENU_MASK_TYPE | MENU_MASK_STATE | MENU_MASK_STRING;
        mii.Type = MENU_TYPE_STRING;
        mii.State = MENU_STATE_GRAYED;
        mii.String = LoadStr(configurableOnly ? IDS_EMPTYPLUGINSMENU2 : IDS_EMPTYPLUGINSMENU1);
        menu->InsertItem(0xFFFFFFFF, TRUE, &mii);
        return FALSE; // suppress hot key assignment
    }
    return TRUE; // we want hot keys for added items
}

BOOL CPlugins::AddItemsToChangeDrvMenu(CDrivesList* drvList, int& currentFSIndex,
                                       CPluginInterfaceForFSAbstract* ifaceForFS,
                                       BOOL getGrayIcons)
{
    CDriveData drv;
    drv.DriveType = drvtPluginCmd;
    drv.Param = 0;
    drv.Accessible = FALSE;
    drv.Shared = FALSE;
    drv.PluginFS = NULL; // just to be sure

    UpdatePluginsOrder(Configuration.KeepPluginsSorted);
    int i;
    for (i = 0; i < Order.Count; i++)
    {
        int orderIndex = Order[i].Index;
        CPluginData* p = Data[orderIndex];
        if (p->SupportFS && p->ChDrvMenuFSItemName != NULL && p->ChDrvMenuFSItemVisible)
        {
            drv.DriveText = DupStr(p->ChDrvMenuFSItemName);
            if (drv.DriveText == NULL)
                return FALSE;
            if (p->PluginIcons != NULL && p->ChDrvMenuFSItemIconIndex != -1)
            {
                drv.HIcon = p->PluginIcons->GetIcon(p->ChDrvMenuFSItemIconIndex, TRUE);
                if (getGrayIcons && p->PluginIconsGray != NULL)
                    drv.HGrayIcon = p->PluginIconsGray->GetIcon(p->ChDrvMenuFSItemIconIndex, TRUE);
                else
                    drv.HGrayIcon = NULL;
                drv.DestroyIcon = TRUE;
            }
            else
            {
                drv.HIcon = SalLoadIcon(HInstance, IDI_PLUGINFS, IconSizes[ICONSIZE_16]);
                drv.HGrayIcon = NULL;
                drv.DestroyIcon = TRUE;
            }
            drv.DLLName = p->DLLName;
            int index;
            drvList->AddDrive(drv, index);
            if (currentFSIndex == -1 && ifaceForFS != NULL &&
                p->GetPluginInterfaceForFS()->GetInterface() == ifaceForFS)
            {
                currentFSIndex = index;
            }
        }
    }
    return TRUE;
}

void CPlugins::OnPluginAbout(HWND hParent, int index)
{
    CPluginData* p = Get(index);
    if (p != NULL)
        p->About(hParent);
    else
        TRACE_E("Unexpected situation in CPlugins::OnPluginAbout.");
}

void CPlugins::OnPluginConfiguration(HWND hParent, int index)
{
    CPluginData* p = Get(index);
    if (p != NULL)
    {
        if (p->SupportConfiguration)
            p->Configuration(hParent);
    }
    else
        TRACE_E("Unexpected situation in CPlugins::OnPluginConfiguration.");
}

BOOL LoadFSNames(HKEY itemKey, TIndirectArray<char>* fsNames)
{
    char buf[1000];
    if (GetValue(itemKey, SALAMANDER_PLUGINS_FSNAME, REG_SZ, buf, 1000))
    {
        fsNames->DestroyMembers();
        char* s = buf;
        char* end = s;
        while (*end != 0)
        {
            while (*end != 0 && *end != ':')
                end++;
            if (end > s)
            {
                char* name = (char*)malloc((end - s) + 1);
                if (name != NULL)
                {
                    memcpy(name, s, end - s);
                    name[end - s] = 0;
                    fsNames->Add(name);
                    if (!fsNames->IsGood())
                    {
                        free(name);
                        fsNames->ResetState();
                        fsNames->DestroyMembers();
                        return FALSE;
                    }
                }
                else
                {
                    TRACE_E(LOW_MEMORY);
                    fsNames->DestroyMembers();
                    return FALSE;
                }
            }
            if (*end != 0)
                end++;
            s = end;
        }
        return TRUE;
    }
    else
        return FALSE;
}

void SaveFSNames(HKEY itemKey, TIndirectArray<char>* fsNames)
{
    char buf[1000];
    buf[0] = 0;
    int remainingSize = sizeof(buf); // we store the list of fs-names into 'buf', with names separated by ':'
    int i;
    for (i = 0; remainingSize > 1 && i < fsNames->Count; i++)
    {
        int len = _snprintf_s(buf + (sizeof(buf) - remainingSize), remainingSize, _TRUNCATE,
                              (i + 1 != fsNames->Count) ? "%s:" : "%s", fsNames->At(i));
        if (len < 0)
        { // small buffer
            TRACE_E("Fatal error: small buffer for storing fs-names to registry!");
            buf[(sizeof(buf) - remainingSize)] = 0;
            if ((sizeof(buf) - remainingSize) > 0 && buf[(sizeof(buf) - remainingSize) - 1] == ':')
                buf[(sizeof(buf) - remainingSize) - 1] = 0;
            break;
        }
        remainingSize -= len;
    }
    SetValue(itemKey, SALAMANDER_PLUGINS_FSNAME, REG_SZ, buf, -1);
}

void CPlugins::Load(HWND parent, HKEY regKey)
{
    CALL_STACK_MESSAGE1("CPlugins::Load(,)");
    HANDLES(EnterCriticalSection(&DataCS));
    Data.DestroyMembers();
    HANDLES(LeaveCriticalSection(&DataCS));
    DefaultConfiguration = FALSE;
    if (regKey != NULL)
    {
        char pluginsDir[SAL_MAX_PATH];
        GetModuleFileName(HInstance, pluginsDir, SAL_MAX_PATH);
        char* s = strrchr(pluginsDir, '\\');
        if (s != NULL)
            strcpy(s + 1, "plugins");

        HKEY itemKey;
        char buf[30];
        int i = 1;
        strcpy(buf, "1");
        BOOL view, edit, pack, unpack, config, loadsave, viewer, fs, loadOnStart, dynMenuExt, automationFramework;
        char name[MAX_PATH];
        char dllName[MAX_PATH];
        char version[MAX_PATH];
        char copyright[MAX_PATH];
        char extensions[MAX_PATH];
        char description[MAX_PATH];
        char regKeyName[MAX_PATH];
        TIndirectArray<char> fsNames(1, 10);
        char fsCmdName[MAX_PATH];
        char lastSLGName[MAX_PATH];
        char pluginHomePageURL[MAX_PATH];
        char thumbnailMasks[MAX_GROUPMASK];
        CIconList* pluginIcons;
        int pluginIconIndex;
        int pluginSubmenuIconIndex;
        BOOL showSubmenuPluginsBar;
        while (OpenKey(regKey, buf, itemKey))
        {
            BOOL err = TRUE;
            BOOL ok = FALSE;
            loadOnStart = FALSE;
            automationFramework = FALSE;
            thumbnailMasks[0] = 0;
            lastSLGName[0] = 0;
            pluginHomePageURL[0] = 0;
            pluginIcons = NULL;
            pluginIconIndex = -1;
            pluginSubmenuIconIndex = -1;
            showSubmenuPluginsBar = TRUE;
            if (Configuration.ConfigVersion < 7) // old version (functions stored separately as BOOLs)
            {
                ok = GetValue(itemKey, SALAMANDER_PLUGINS_NAME, REG_SZ, name, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_DLLNAME, REG_SZ, dllName, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_VERSION, REG_SZ, version, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_COPYRIGHT, REG_SZ, copyright, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_EXTENSIONS, REG_SZ, extensions, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_DESCRIPTION, REG_SZ, description, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_REGKEYNAME, REG_SZ, regKeyName, MAX_PATH) &&
                     LoadFSNames(itemKey, &fsNames) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_PANELVIEW, REG_DWORD, &view, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_PANELEDIT, REG_DWORD, &edit, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_CUSTPACK, REG_DWORD, &pack, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_CUSTUNPACK, REG_DWORD, &unpack, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_CONFIG, REG_DWORD, &config, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_LOADSAVE, REG_DWORD, &loadsave, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_VIEWER, REG_DWORD, &viewer, sizeof(DWORD)) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_FS, REG_DWORD, &fs, sizeof(DWORD));
                dynMenuExt = FALSE;
                automationFramework = FALSE;
            }
            else // new version (fstores functions in a single DWORD using bit fields)
            {
                DWORD functions = 0;
                ok = GetValue(itemKey, SALAMANDER_PLUGINS_NAME, REG_SZ, name, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_DLLNAME, REG_SZ, dllName, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_VERSION, REG_SZ, version, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_COPYRIGHT, REG_SZ, copyright, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_EXTENSIONS, REG_SZ, extensions, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_DESCRIPTION, REG_SZ, description, MAX_PATH) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_REGKEYNAME, REG_SZ, regKeyName, MAX_PATH) &&
                     LoadFSNames(itemKey, &fsNames) &&
                     GetValue(itemKey, SALAMANDER_PLUGINS_FUNCTIONS, REG_DWORD, &functions, sizeof(DWORD));

                view = (functions & FUNCTION_PANELARCHIVERVIEW) != 0;
                edit = (functions & FUNCTION_PANELARCHIVEREDIT) != 0;
                pack = (functions & FUNCTION_CUSTOMARCHIVERPACK) != 0;
                unpack = (functions & FUNCTION_CUSTOMARCHIVERUNPACK) != 0;
                config = (functions & FUNCTION_CONFIGURATION) != 0;
                loadsave = (functions & FUNCTION_LOADSAVECONFIGURATION) != 0;
                viewer = (functions & FUNCTION_VIEWER) != 0;
                fs = (functions & FUNCTION_FILESYSTEM) != 0;
                dynMenuExt = (functions & FUNCTION_DYNAMICMENUEXT) != 0;
                automationFramework = (functions & FUNCTION_AUTOMATIONFRAMEWORK) != 0;

                // Upgrade configurations saved before FUNCTION_AUTOMATIONFRAMEWORK existed.
                if (!automationFramework && StrICmp(regKeyName, "SALAMATRIX") == 0)
                    automationFramework = TRUE;

                DWORD loadOnStartDWORD;
                if (GetValue(itemKey, SALAMANDER_PLUGINS_LOADONSTART, REG_DWORD, &loadOnStartDWORD, sizeof(DWORD)))
                {
                    loadOnStart = loadOnStartDWORD != 0;
                }

                // Salamatrix packages and AI providers must be initialized
                // before any menu command is invoked. Keep existing
                // installations compatible with that contract even when they
                // predate the persisted load-on-start flags.
                if (!loadOnStart &&
                    (StrICmp(dllName, "automation.spl") == 0 ||
                     StrICmp(dllName, "salamatrixai.spl") == 0 ||
                     StrICmp(dllName, "salamatrixailocalllama.spl") == 0 ||
                     StrICmp(dllName, "javascriptruntime.spl") == 0 ||
                     StrICmp(dllName, "pythonruntime.spl") == 0 ||
                     StrICmp(dllName, "phpruntime.spl") == 0 ||
                     StrICmp(dllName, "powershellruntime.spl") == 0))
                {
                    loadOnStart = TRUE;
                }

                // these values don't have to be loaded (they may be missing in the configuration)
                GetValue(itemKey, SALAMANDER_PLUGINS_LASTSLGNAME, REG_SZ, lastSLGName, MAX_PATH);
                GetValue(itemKey, SALAMANDER_PLUGINS_HOMEPAGE, REG_SZ, pluginHomePageURL, MAX_PATH);
                GetValue(itemKey, SALAMANDER_PLUGINS_THUMBMASKS, REG_SZ, thumbnailMasks, MAX_GROUPMASK);
                GetValue(itemKey, SALAMANDER_PLUGINS_PLGICONINDEX, REG_DWORD, &pluginIconIndex, sizeof(DWORD));
                GetValue(itemKey, SALAMANDER_PLUGINS_PLGSUBMENUICONINDEX, REG_DWORD, &pluginSubmenuIconIndex, sizeof(DWORD));
                if (!GetValue(itemKey, SALAMANDER_PLUGINS_SUBMENUINPLUGINSBAR, REG_DWORD, &showSubmenuPluginsBar, sizeof(DWORD)))
                {
                    if (Configuration.ConfigVersion < 25)
                        showSubmenuPluginsBar = PluginVisibleInBar(dllName);
                }

                LoadIconList(itemKey, SALAMANDER_PLUGINS_PLGICONLIST, &pluginIcons);
            }
            if (ok)
            {
                char normalizedDLLName[MAX_PATH];
                if (StrNICmp(dllName, pluginsDir, (int)strlen(pluginsDir)) == 0 && dllName[(int)strlen(pluginsDir)] == '\\')
                {
                    memmove(normalizedDLLName, dllName + strlen(pluginsDir) + 1, strlen(dllName) - strlen(pluginsDir) + 1 - 1);
                }
                else
                    strcpy(normalizedDLLName, dllName);
                NormalizeStoredPluginVersion(version, _countof(version),
                                             pluginsDir, normalizedDLLName);
                int dummyIndex;
                if (Plugins.FindDLL(normalizedDLLName, dummyIndex))
                {
                    err = FALSE; // although it's an error, we try to recover
                }
                else
                {
                    if (AddPlugin(name, normalizedDLLName, view, edit, pack, unpack, config, loadsave, viewer, fs,
                                  dynMenuExt, automationFramework, version, copyright, description, regKeyName, extensions, &fsNames,
                                  loadOnStart, lastSLGName, pluginHomePageURL[0] != 0 ? pluginHomePageURL : NULL))
                    {
                        err = FALSE;
                        CPluginData* p = Get(Data.Count - 1);

                        if (p->PluginIcons != NULL)
                            delete p->PluginIcons; // just to be safe (the constructor currently creates an empty bitmap)
                        p->PluginIcons = pluginIcons;
                        if (p->PluginIconsGray != NULL)
                        {
                            delete p->PluginIconsGray; // just to be safe (the constructor currently creates an empty bitmap)
                            p->PluginIconsGray = NULL;
                        }
                        if (pluginIcons != NULL)
                        {
                            p->PluginIconsGray = new CIconList();
                            if (!p->PluginIconsGray->CreateAsCopy(pluginIcons, TRUE))
                            {
                                delete p->PluginIconsGray;
                                p->PluginIconsGray = NULL;
                            }
                        }

                        pluginIcons = NULL; // the bitmap no longer needs to be deallocated

                        // we assign the icons here because doing it in AddPlugin() makes no sense (values must be changed
                        // during the first plugin load and since we don’t have the bitmap with icons before that anyway)
                        p->PluginIconIndex = pluginIconIndex;
                        p->PluginSubmenuIconIndex = pluginSubmenuIconIndex;
                        p->ShowSubmenuInPluginsBar = showSubmenuPluginsBar;

                        if (thumbnailMasks[0] != 0)
                        {
                            p->ThumbnailMasks.SetMasksString(thumbnailMasks);
                            int err2;
                            if (!p->ThumbnailMasks.PrepareMasks(err2)) // error
                            {
                                p->ThumbnailMasks.SetMasksString("");
                            }
                        }

                        if (GetValue(itemKey, SALAMANDER_PLUGINS_FSCMDNAME, REG_SZ, fsCmdName, MAX_PATH))
                        {
                            p->ChDrvMenuFSItemName = DupStr(fsCmdName);
                            if (p->ChDrvMenuFSItemName != NULL)
                            {
                                // ChDrvMenuFSItemIconIndex isn't stored when it is -1 (handles old configuration conversion as well)
                                if (!GetValue(itemKey, SALAMANDER_PLUGINS_FSCMDICON, REG_DWORD,
                                              &(p->ChDrvMenuFSItemIconIndex), sizeof(DWORD)))
                                {
                                    p->ChDrvMenuFSItemIconIndex = -1;
                                }
                            }
                        }

                        if (!GetValue(itemKey, SALAMANDER_PLUGINS_FSCMDVISIBLE, REG_DWORD, &p->ChDrvMenuFSItemVisible, sizeof(DWORD)))
                            p->ChDrvMenuFSItemVisible = TRUE;

                        if (!GetValue(itemKey, SALAMANDER_PLUGINS_ISNETHOOD, REG_DWORD, &p->PluginIsNethood, sizeof(DWORD)))
                            p->PluginIsNethood = FALSE;

                        if (!GetValue(itemKey, SALAMANDER_PLUGINS_USESPASSWDMAN, REG_DWORD, &p->PluginUsesPasswordManager, sizeof(DWORD)))
                            p->PluginUsesPasswordManager = FALSE;

                        HKEY menuKey;
                        if (p != NULL && OpenKey(itemKey, SALAMANDER_PLUGINS_MENU, menuKey))
                        {
                            HKEY menuItemKey;
                            char buf2[30];
                            int i2 = 1;
                            strcpy(buf2, "1");
                            while (OpenKey(menuKey, buf2, menuItemKey))
                            {
                                DWORD state, id, skillLevel, iconIndex, type, hotKey;
                                BOOL stateLoaded, idLoaded;
                                idLoaded = GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMID, REG_DWORD, &id, sizeof(DWORD));
                                stateLoaded = GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMSTATE, REG_DWORD, &state, sizeof(DWORD));

                                // SkillLevel is saved only if it differs from MENU_SKILLLEVEL_ALL
                                // saving registry space and ensures the conversion of old configurations
                                if (!GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMSKILLLEVEL, REG_DWORD, &skillLevel, sizeof(DWORD)))
                                    skillLevel = MENU_SKILLLEVEL_ALL;

                                // IconIndex is stored only if it differs from -1 (no icon)
                                // saving registry space and ensures the conversion of old configurations;
                                // for dynamic menus the icon isn't saved, therefore its index isn't saved either
                                if (dynMenuExt ||
                                    !GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMICONINDEX, REG_DWORD, &iconIndex, sizeof(DWORD)))
                                    iconIndex = -1;

                                // Type is stored only if it differs from pmitItemOrSeparator
                                // saving registry space and ensures the conversion of old configurations
                                if (!GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMTYPE, REG_DWORD, &type, sizeof(DWORD)))
                                    type = pmitItemOrSeparator;

                                // HotKey is stored only if it differs from 0
                                // saving registry space and ensures the conversion of old configurations
                                if (!GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMHOTKEY, REG_DWORD, &hotKey, sizeof(DWORD)))
                                    hotKey = 0;

                                if (GetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMNAME, REG_SZ, name, MAX_PATH) &&
                                    stateLoaded && idLoaded &&
                                    (type == pmitItemOrSeparator || type == pmitStartSubmenu))
                                { // regular or start-submenu menu item
                                    p->AddMenuItem(iconIndex, name, hotKey, id, state == -1, HIWORD(state), LOWORD(state),
                                                   skillLevel, (CPluginMenuItemType)type);
                                }
                                else // separator or end-submenu
                                {
                                    if (type == pmitItemOrSeparator)
                                    {
                                        p->AddMenuItem(-1, NULL, 0, idLoaded ? id : 0, stateLoaded && state == -1, 0, 0,
                                                       skillLevel, (CPluginMenuItemType)type);
                                    }
                                    else
                                    {
                                        p->AddMenuItem(-1, NULL, 0, 0, FALSE, 0, 0, MENU_SKILLLEVEL_ALL, pmitEndSubmenu);
                                    }
                                }

                                CloseKey(menuItemKey);
                                itoa(++i2, buf2, 10);
                            }
                            CloseKey(menuKey);
                        }
                        p->HotKeysEnsureIntegrity();
                    }
                }
            }
            CloseKey(itemKey);

            // release the bitmap if we didn't assign it
            if (pluginIcons != NULL)
                delete pluginIcons;

            if (err) // error, we can`t afford that ...
            {
                HANDLES(EnterCriticalSection(&DataCS));
                Data.DestroyMembers();
                HANDLES(LeaveCriticalSection(&DataCS));
                break;
            }

            itoa(++i, buf, 10);
        }
    }
    else // default values
    {
        if (!AddPlugin("ZIP", "zip\\zip.spl",
                       TRUE, TRUE, TRUE, TRUE, TRUE, TRUE, FALSE, FALSE, FALSE, FALSE, "1.32",
                       "Copyright © 2000-2026 Open Salamander Authors, Open Samandarin Authors",
                       "ZIP archives support for Open Samandarin.",
                       "ZIP", "zip;pk3;jar", NULL, FALSE, NULL, NULL) ||
            !AddPlugin("TAR", "tar\\tar.spl",
                       TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE, FALSE, FALSE, "3.3",
                       "Copyright © 1999-2026 Open Salamander Authors, Open Samandarin Authors",
                       "Unix archives readonly support for Open Samandarin.",
                       "TAR", "tar;tgz;taz;tbz;gz;bz;bz2;z;rpm;cpio", NULL, FALSE, NULL, NULL) ||
            !AddPlugin("DiskDir", "diskdir\\diskdir.spl",
                       TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE, FALSE, FALSE, FALSE, "1.0",
                       "Copyright © 2026 Open Salamander Authors, Open Samandarin Authors",
                       "Creates and browses Total Commander DiskDir-compatible file catalogs.",
                       "DISKDIR", "lst", NULL, FALSE, NULL, "samandarin.net") ||
            !AddPlugin("PAK", "pak\\pak.spl",
                       TRUE, TRUE, TRUE, TRUE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, "1.68",
                       "Copyright © 1999-2026 Open Salamander Authors, Open Samandarin Authors",
                       "This plug-ing adds support for Quake PAK archives.",
                       "PAK", "pak", NULL, FALSE, NULL, NULL) ||
            !AddPlugin("Internet Explorer Viewer", "ieviewer\\ieviewer.spl",
                       FALSE, FALSE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE, FALSE, FALSE,
                       "1.1", "Copyright © 1999-2026 Open Salamander Authors, Open Samandarin Authors",
                       "Internet Explorer Viewer for Open Samandarin.",
                       "IEVIEWER", "", NULL, FALSE, NULL, NULL))
        {
            HANDLES(EnterCriticalSection(&DataCS));
            Data.DestroyMembers();
            HANDLES(LeaveCriticalSection(&DataCS));
        }
        else
            DefaultConfiguration = TRUE;
    }
}

void CPlugins::LoadOrder(HWND parent, HKEY regKey)
{
    HiddenExtensionBarItems.clear();
    if (regKey != NULL)
    {
        char dllName[MAX_PATH];
        DWORD showInBar;
        HKEY itemKey;
        char buf[30];
        int i = 1;
        strcpy(buf, "1");
        while (OpenKey(regKey, buf, itemKey))
        {
            if (!GetValue(itemKey, SALAMANDER_PLUGINSORDER_SHOW, REG_DWORD, &showInBar, sizeof(DWORD)))
                showInBar = TRUE;
            if (GetValue(itemKey, SALAMANDER_PLUGINS_DLLNAME, REG_SZ, dllName, MAX_PATH))
            {
                AddPluginToOrder(dllName, showInBar);
            }
            itoa(++i, buf, 10);
            CloseKey(itemKey);
        }

        HKEY hiddenKey;
        if (OpenKey(regKey, "Extension Bar Hidden", hiddenKey))
        {
            char stableId[512];
            int hiddenIndex = 1;
            strcpy(buf, "1");
            while (OpenKey(hiddenKey, buf, itemKey))
            {
                if (GetValue(itemKey, "StableId", REG_SZ,
                             stableId, _countof(stableId)))
                    HiddenExtensionBarItems.push_back(stableId);
                itoa(++hiddenIndex, buf, 10);
                CloseKey(itemKey);
            }
            CloseKey(hiddenKey);
        }
    }
}

void CPlugins::Save(HWND parent, HKEY regKey, HKEY regKeyConfig, HKEY regKeyOrder)
{
    CALL_STACK_MESSAGE1("CPlugins::Save(, ,)");
    if (regKey != NULL)
    {
        ClearKey(regKey);
        HKEY itemKey;
        char buf[30];
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            itoa(i + 1, buf, 10);
            if (CreateKey(regKey, buf, itemKey))
            {
                CPluginData* p = Data[i];

                SetValue(itemKey, SALAMANDER_PLUGINS_NAME, REG_SZ, p->Name, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_DLLNAME, REG_SZ, p->DLLName, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_VERSION, REG_SZ, p->Version, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_COPYRIGHT, REG_SZ, p->Copyright, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_EXTENSIONS, REG_SZ, p->Extensions, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_DESCRIPTION, REG_SZ, p->Description, -1);
                SetValue(itemKey, SALAMANDER_PLUGINS_REGKEYNAME, REG_SZ, p->RegKeyName, -1);
                SaveFSNames(itemKey, &p->FSNames);

                DWORD functions = 0;
                functions |= p->SupportPanelView ? FUNCTION_PANELARCHIVERVIEW : 0;
                functions |= p->SupportPanelEdit ? FUNCTION_PANELARCHIVEREDIT : 0;
                functions |= p->SupportCustomPack ? FUNCTION_CUSTOMARCHIVERPACK : 0;
                functions |= p->SupportCustomUnpack ? FUNCTION_CUSTOMARCHIVERUNPACK : 0;
                functions |= p->SupportConfiguration ? FUNCTION_CONFIGURATION : 0;
                functions |= p->SupportLoadSave ? FUNCTION_LOADSAVECONFIGURATION : 0;
                functions |= p->SupportViewer ? FUNCTION_VIEWER : 0;
                functions |= p->SupportFS ? FUNCTION_FILESYSTEM : 0;
                functions |= p->SupportDynMenuExt ? FUNCTION_DYNAMICMENUEXT : 0;
                BOOL supportAutomationFramework = p->SupportAutomationFramework ||
                                                (p->RegKeyName != NULL && StrICmp(p->RegKeyName, "SALAMATRIX") == 0);
                functions |= supportAutomationFramework ? FUNCTION_AUTOMATIONFRAMEWORK : 0;

                SetValue(itemKey, SALAMANDER_PLUGINS_FUNCTIONS, REG_DWORD, &functions, sizeof(DWORD));

                if (p->LoadOnStart) // will store only TRUE to save space in the registry
                {
                    DWORD loadOnStartDWORD = TRUE;
                    SetValue(itemKey, SALAMANDER_PLUGINS_LOADONSTART, REG_DWORD, &loadOnStartDWORD, sizeof(DWORD));
                }

                if (p->ChDrvMenuFSItemName != NULL) // we have an FS command for the change-drive menu
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_FSCMDNAME, REG_SZ, p->ChDrvMenuFSItemName, -1);

                    // ChDrvMenuFSItemIconIndex isn't saved when it is -1 (handles old configuration conversion)
                    if (p->ChDrvMenuFSItemIconIndex != -1)
                    {
                        SetValue(itemKey, SALAMANDER_PLUGINS_FSCMDICON, REG_DWORD,
                                 &(p->ChDrvMenuFSItemIconIndex), sizeof(DWORD));
                    }
                }

                if (!p->ChDrvMenuFSItemVisible)
                    SetValue(itemKey, SALAMANDER_PLUGINS_FSCMDVISIBLE, REG_DWORD, &p->ChDrvMenuFSItemVisible, sizeof(DWORD));

                if (p->PluginIsNethood)
                    SetValue(itemKey, SALAMANDER_PLUGINS_ISNETHOOD, REG_DWORD, &p->PluginIsNethood, sizeof(DWORD));

                if (p->PluginUsesPasswordManager)
                    SetValue(itemKey, SALAMANDER_PLUGINS_USESPASSWDMAN, REG_DWORD, &p->PluginUsesPasswordManager, sizeof(DWORD));

                if (p->LastSLGName != NULL && p->LastSLGName[0] != 0) // store it if it is not an empty string
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_LASTSLGNAME, REG_SZ, p->LastSLGName, -1);
                }
                if (p->PluginHomePageURL != NULL && p->PluginHomePageURL[0] != 0) // store it if is not an empty string
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_HOMEPAGE, REG_SZ, p->PluginHomePageURL, -1);
                }
                if (p->ThumbnailMasks.GetMasksString()[0] != 0) // store it if it is not an empty string
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_THUMBMASKS, REG_SZ, p->ThumbnailMasks.GetMasksString(), -1);
                }
                if (p->PluginIcons != NULL) // store only if it exists
                {
                    SaveIconList(itemKey, SALAMANDER_PLUGINS_PLGICONLIST, p->PluginIcons);
                }
                if (p->PluginIconIndex != -1) // store only if it is not -1
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_PLGICONINDEX, REG_DWORD, &(p->PluginIconIndex), sizeof(DWORD));
                }
                if (p->PluginSubmenuIconIndex != -1) // store only if it is not -1
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_PLGSUBMENUICONINDEX, REG_DWORD, &(p->PluginSubmenuIconIndex), sizeof(DWORD));
                }
                if (!p->ShowSubmenuInPluginsBar) // store only if it is not TRUE
                {
                    SetValue(itemKey, SALAMANDER_PLUGINS_SUBMENUINPLUGINSBAR, REG_DWORD, &(p->ShowSubmenuInPluginsBar), sizeof(DWORD));
                }

                HKEY menuKey;
                if (p->MenuItems.Count > 0 && CreateKey(itemKey, SALAMANDER_PLUGINS_MENU, menuKey))
                { // store new values
                    HKEY menuItemKey;
                    char buf2[30];
                    int i2;
                    for (i2 = 0; i2 < p->MenuItems.Count; i2++)
                    {
                        itoa(i2 + 1, buf2, 10);
                        if (CreateKey(menuKey, buf2, menuItemKey))
                        {
                            CPluginMenuItem* item = p->MenuItems[i2];
                            if (item->Name != NULL || item->StateMask == -1)
                            {                                                              // we store "state" only if it is an item or a separator with "call-get-state"
                                DWORD state = p->SupportDynMenuExt ? -1 : item->StateMask; // dynamic menu: this hack handles the situation when a plugin with a dynamic menu switches to a static one during loading and fails in the entry point (the dynamic menu contents remain and if it lacks call-get-state items, the menu might appear even without loading the plugin)
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMSTATE, REG_DWORD,
                                         &state, sizeof(DWORD));
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMID, REG_DWORD,
                                         &(item->ID), sizeof(DWORD));
                            }
                            if (item->Name != NULL) // regular item - store the name
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMNAME, REG_SZ, item->Name, -1);

                            // SkillLevel is saved only if it differs from MENU_SKILLLEVEL_ALL
                            // saving registry space and ensuring the conversion of old configurations
                            if (item->SkillLevel != MENU_SKILLLEVEL_ALL)
                            {
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMSKILLLEVEL, REG_DWORD,
                                         &(item->SkillLevel), sizeof(DWORD));
                            }

                            // IconIndex is stored only if it differs from -1 (no icon)
                            // saving registry space and ensuring the conversion of old configurations;
                            // for dynamic menus the icon is not stored, therefore we don’t save its index either
                            if (!p->SupportDynMenuExt && item->IconIndex != -1)
                            {
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMICONINDEX, REG_DWORD,
                                         &(item->IconIndex), sizeof(DWORD));
                            }

                            // Type is stored only when it differs from pmitItemOrSeparator
                            // saving registry space and ensuring the conversion of old configurations
                            if (item->Type != pmitItemOrSeparator)
                            {
                                DWORD type = item->Type;
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMTYPE, REG_DWORD, &type, sizeof(DWORD));
                            }

                            // HotKey is stored only when it differs from zero
                            // saving registry space and ensuring the conversion of old configurations
                            if (item->HotKey != 0)
                            {
                                DWORD hotKey = item->HotKey;
                                SetValue(menuItemKey, SALAMANDER_PLUGINS_MENUITEMHOTKEY, REG_DWORD, &hotKey, sizeof(DWORD));
                            }

                            CloseKey(menuItemKey);
                        }
                    }
                    CloseKey(menuKey);
                }

                if (p->GetLoaded() && regKeyConfig != NULL)
                    p->Save(parent, regKeyConfig);

                CloseKey(itemKey);
            }
            else
                break;
        }
    }
    if (regKeyOrder != NULL)
    {
        ClearKey(regKeyOrder);
        HKEY itemKey;
        char buf[30];
        int i;
        for (i = 0; i < Order.Count; i++)
        {
            itoa(i + 1, buf, 10);
            if (CreateKey(regKeyOrder, buf, itemKey))
            {
                CPluginOrder* order = &Order[i];
                SetValue(itemKey, SALAMANDER_PLUGINS_DLLNAME, REG_SZ, order->DLLName, -1);
                CloseKey(itemKey);
            }
        }

        HKEY hiddenKey;
        if (!HiddenExtensionBarItems.empty() &&
            CreateKey(regKeyOrder, "Extension Bar Hidden", hiddenKey))
        {
            for (size_t hiddenIndex = 0;
                 hiddenIndex < HiddenExtensionBarItems.size();
                 ++hiddenIndex)
            {
                itoa(static_cast<int>(hiddenIndex) + 1, buf, 10);
                if (CreateKey(hiddenKey, buf, itemKey))
                {
                    SetValue(itemKey, "StableId", REG_SZ,
                             HiddenExtensionBarItems[hiddenIndex].c_str(), -1);
                    CloseKey(itemKey);
                }
            }
            CloseKey(hiddenKey);
        }
    }
}

BOOL CPlugins::Remove(HWND parent, int index, BOOL canDelPluginRegKey)
{
    CALL_STACK_MESSAGE3("CPlugins::Remove(, %d, %d)", index, canDelPluginRegKey);
    if (index >= 0 && index < Data.Count)
    {
        if (Data[index]->Remove(parent, index, canDelPluginRegKey))
        {
            HANDLES(EnterCriticalSection(&DataCS));
            Data.Delete(index);
            HANDLES(LeaveCriticalSection(&DataCS));
            // notify the main window that a plugin was removed
            MainWindow->OnPluginsStateChanged();
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CPlugins::UnloadAll(
    HWND parent, CSalamanderShutdownProgressAbstract* progress)
{
    CALL_STACK_MESSAGE1("CPlugins::UnloadAll()");
    // Drain Samandarin's native worker before any plug-in Release can tear down
    // a service that the worker may be querying.
    if (UnloadingPluginsForMainWindowClose)
    {
        for (int index = 0; index < Data.Count; ++index)
            if (Data[index]->GetLoaded() && !Data[index]->PrepareNativeProcessExit(FALSE))
            {
                TRACE_E("Samandarin native updater is still active; close deferred before unloading plugins.");
                for (int resumeIndex = 0; resumeIndex < Data.Count; ++resumeIndex)
                    if (Data[resumeIndex]->GetLoaded())
                        Data[resumeIndex]->ResumeNativeProcessExit();
                return FALSE;
            }
    }
    BOOL ret = TRUE;
    int loadedCount = 0;
    for (int index = 0; index < Data.Count; ++index)
        if (Data[index]->GetLoaded())
            ++loadedCount;
    int unloaded = 0;
    int i;
    // Release every plug-in before unmapping any plug-in DLL. Salamatrix pump
    // threads execute inside the runtime plug-ins. FreeLibrary of those
    // providers first leaves the pump thread running in unmapped code.
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->GetLoaded())
        {
            if (progress != NULL)
                progress->ReportShutdownProgress(
                    ssdpUnloadingPlugins, Data[i]->Name,
                    unloaded + 1, loadedCount);
            if (!Data[i]->Unload(parent, FALSE, FALSE))
                ret = FALSE;
            ++unloaded;
        }
    }
    // A refusing consumer may still execute provider code. Keep all deferred
    // modules mapped until every Release succeeds, including on a later retry.
    if (ret)
        for (i = Data.Count - 1; i >= 0; i--)
            Data[i]->FreeDeferredModule();
    else if (UnloadingPluginsForMainWindowClose)
        for (i = 0; i < Data.Count; ++i)
            if (Data[i]->GetLoaded())
                Data[i]->ResumeNativeProcessExit();
    return ret;
}

enum CPluginFunctionType
{
    pftPanelView,
    pftPanelEdit,
    pftCustomPack,
    pftCustomUnpack
};

BOOL IsArchiveIndexOK(int i, CPluginFunctionType type)
{
    if (i < 0)
    {
        CPluginData* p = Plugins.Get(-i - 1); // plugin index
        if (p != NULL)                        // plugin exists; check whether it has the requested function
        {
            return type == pftPanelView && p->SupportPanelView ||
                   type == pftPanelEdit && p->SupportPanelEdit ||
                   type == pftCustomPack && p->SupportCustomPack ||
                   type == pftCustomUnpack && p->SupportCustomUnpack;
        }
        else
            return FALSE;
    }
    else
        return i < ArchiverConfig.GetArchiversCount(); // external archiver index
}

int CPlugins::GetIndexJustForConnect(const CPluginData* plugin)
{
    if (plugin != NULL)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            if (Data[i] == plugin)
                return i;
        }
    }
    return -1;
}

int CPlugins::GetIndex(const CPluginInterfaceAbstract* plugin)
{
    HANDLES(EnterCriticalSection(&DataCS));
    if (plugin != NULL)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            if (Data[i]->GetPluginInterface()->Contains(plugin))
            {
                HANDLES(LeaveCriticalSection(&DataCS));
                return i;
            }
        }
    }
    HANDLES(LeaveCriticalSection(&DataCS));
    return -1;
}

CPluginData*
CPlugins::GetPluginData(const CPluginInterfaceForFSAbstract* plugin)
{
    if (plugin != NULL)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            if (Data[i]->GetPluginInterfaceForFS()->Contains(plugin))
                return Data[i];
        }
    }
    return NULL;
}

CPluginData*
CPlugins::GetPluginData(const CPluginInterfaceAbstract* plugin, int* lastIndex)
{
    if (plugin != NULL)
    {
        if (lastIndex != NULL && *lastIndex >= 0 && *lastIndex < Data.Count &&
            Data[*lastIndex]->GetPluginInterface()->Contains(plugin))
        {
            return Data[*lastIndex];
        }
        for (int i = 0; i < Data.Count; i++)
        {
            if (Data[i]->GetPluginInterface()->Contains(plugin))
            {
                if (lastIndex != NULL)
                    *lastIndex = i;
                return Data[i];
            }
        }
    }
    if (lastIndex != NULL)
        *lastIndex = -1;
    return NULL;
}

CPluginData*
CPlugins::GetPluginData(const char* dllName)
{
    if (dllName != NULL)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        { // here we compare DLLName pointers (allocated only once -> uniquely identifies the plugin)
            if (Data[i]->DLLName == dllName)
                return Data[i];
        }
    }
    return NULL;
}

int CPlugins::FindByStableId(const char* stableId) const
{
    if (stableId == NULL || stableId[0] == 0)
        return -1;

    CPlugins* mutableThis = const_cast<CPlugins*>(this);
    HANDLES(EnterCriticalSection(&mutableThis->DataCS));
    int found = -1;
    // A plugin's stable identity is its registry key name when it has one
    // and its DLL path otherwise. The preferred form can change between
    // versions (for example when load/save support or registration state
    // changes), so fall back to DLL-name matching, including a path-tail
    // match for identities captured as absolute paths.
    for (int pass = 0; pass < 3 && found < 0; ++pass)
    {
        for (int i = 0; i < mutableThis->Data.Count; ++i)
        {
            CPluginData* plugin = mutableThis->Data[i];
            const char* candidate = pass == 0 ? plugin->GetStableId() : plugin->DLLName;
            if (candidate == NULL || candidate[0] == 0)
                continue;
            if (pass < 2)
            {
                if (_stricmp(candidate, stableId) == 0)
                    found = i;
            }
            else
            {
                const size_t candidateLength = strlen(candidate);
                const size_t stableLength = strlen(stableId);
                if (candidateLength > stableLength &&
                    _stricmp(candidate + candidateLength - stableLength, stableId) == 0 &&
                    (candidate[candidateLength - stableLength - 1] == '\\' ||
                     candidate[candidateLength - stableLength - 1] == '/'))
                    found = i;
                else if (stableLength > candidateLength &&
                         _stricmp(stableId + stableLength - candidateLength, candidate) == 0 &&
                         (stableId[stableLength - candidateLength - 1] == '\\' ||
                          stableId[stableLength - candidateLength - 1] == '/'))
                    found = i;
            }
            if (found >= 0)
                break;
        }
    }
    HANDLES(LeaveCriticalSection(&mutableThis->DataCS));
    return found;
}

CPluginData*
CPlugins::GetPluginDataFromSuffix(const char* dllSuffix)
{
    CALL_STACK_MESSAGE2("CPlugins::GetPluginDataFromSuffix(%s)", dllSuffix);
    if (dllSuffix != NULL)
    {
        // obtain the full name of the plugins directory
        char fullDLLName[SAL_MAX_PATH];
        GetModuleFileName(HInstance, fullDLLName, SAL_MAX_PATH);
        char* name = strrchr(fullDLLName, '\\') + 1;
        strcpy(name, "plugins\\");
        name += strlen(name);

        int sufLen = (int)strlen(dllSuffix);
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            CPluginData* data = Data[i];
            char* s = data->DLLName;
            if ((*s != '\\' || *(s + 1) != '\\') && // not UNC
                (*s == 0 || *(s + 1) != ':'))       // not "c:" -> realtive path to plugins
            {
                strcpy(name, data->DLLName);
                s = fullDLLName;
            }
            int len = (int)strlen(s);
            if (len >= sufLen && StrNICmp(s + len - sufLen, dllSuffix, sufLen) == 0)
            {
                return data; // found
            }
        }
    }
    return NULL; // not found
}

void CPlugins::CheckData()
{
    CALL_STACK_MESSAGE1("CPlugins::CheckData()");
    if (!DefaultConfiguration) // not the default plugin configuration -> we remove all old ZIP+TAR+PAK
    {                          // and convert the old "external" type for "custom pack/unpack"
                               // and mark all data as new
                               // also clean up internal ones and convert external viewers
        int i;
        for (i = 0; i < PackerFormatConfig.GetFormatsCount(); i++)
        {
            if (PackerFormatConfig.GetOldType(i))
            {
                if (PackerFormatConfig.GetUsePacker(i) && PackerFormatConfig.GetPackerIndex(i) < 0 ||
                    PackerFormatConfig.GetUnpackerIndex(i) < 0)
                {
                    PackerFormatConfig.DeleteFormat(i--);
                }
                else
                    PackerFormatConfig.SetOldType(i, FALSE);
            }
        }

        for (i = 0; i < PackerConfig.GetPackersCount(); i++)
        {
            if (PackerConfig.GetPackerOldType(i))
            {
                if (PackerConfig.GetPackerType(i) != 1)
                    PackerConfig.DeletePacker(i--); // not external
                else
                {
                    PackerConfig.SetPackerType(i, CUSTOMPACKER_EXTERNAL);
                    PackerConfig.SetPackerOldType(i, FALSE);
                }
            }
        }

        for (i = 0; i < UnpackerConfig.GetUnpackersCount(); i++)
        {
            if (UnpackerConfig.GetUnpackerOldType(i))
            {
                if (UnpackerConfig.GetUnpackerType(i) != 1)
                    UnpackerConfig.DeleteUnpacker(i--); // not external
                else
                {
                    UnpackerConfig.SetUnpackerType(i, CUSTOMUNPACKER_EXTERNAL);
                    UnpackerConfig.SetUnpackerOldType(i, FALSE);
                }
            }
        }

        CViewerMasks* viewerMasks;
        MainWindow->EnterViewerMasksCS();
        int k;
        for (k = 0; k < 2; k++)
        {
            if (k == 0)
                viewerMasks = MainWindow->ViewerMasks;
            else
                viewerMasks = MainWindow->AltViewerMasks;
            for (i = 0; i < viewerMasks->Count; i++)
            {
                if (viewerMasks->At(i)->OldType)
                {
                    if (viewerMasks->At(i)->ViewerType != 2) // not external
                    {
                        if (viewerMasks->At(i)->ViewerType != 0) // not an internal hex/text viewer
                        {
                            viewerMasks->Delete(i--);
                        }
                        else
                        {
                            viewerMasks->At(i)->OldType = FALSE;
                            viewerMasks->At(i)->ViewerType = VIEWER_INTERNAL;
                        }
                    }
                    else
                    {
                        viewerMasks->At(i)->OldType = FALSE;
                        viewerMasks->At(i)->ViewerType = VIEWER_EXTERNAL;
                    }
                }
            }
        }
        MainWindow->LeaveViewerMasksCS();
    }
    else // default configuration, convert old external+ZIP+TAR+PAK types for "custom pack/unpack"
    {    // and mark all data as new, also convert old types for "file viewer" and mark
        // the data as new

        // PackerFormatConfig.GetPackerIndex(i) remains -1 for ZIP, -2 for TAR, -3 for PAK
        // PackerFormatConfig.GetUnpackerIndex(i) remains -1 for ZIP, -2 for TAR, -3 for PAK
        int i;
        for (i = 0; i < PackerFormatConfig.GetFormatsCount(); i++)
        {
            if (PackerFormatConfig.GetOldType(i))
                PackerFormatConfig.SetOldType(i, FALSE);
        }

        // conversions for "custom pack"
        for (i = 0; i < PackerConfig.GetPackersCount(); i++)
        {
            if (PackerConfig.GetPackerOldType(i)) // convert old values
            {
                PackerConfig.SetPackerOldType(i, FALSE);
                switch (PackerConfig.GetPackerType(i))
                {
                case 0:
                    PackerConfig.SetPackerType(i, -1);
                    break; // ZIP
                case 1:
                    PackerConfig.SetPackerType(i, CUSTOMPACKER_EXTERNAL);
                    break; // external
                case 2:
                    PackerConfig.SetPackerType(i, -2);
                    break; // TAR
                case 3:
                    PackerConfig.SetPackerType(i, -3);
                    break; // PAK
                default:
                    PackerConfig.DeletePacker(i--);
                    break; // error
                }
            }
        }

        // conversions for "custom unpack"
        for (i = 0; i < UnpackerConfig.GetUnpackersCount(); i++)
        {
            if (UnpackerConfig.GetUnpackerOldType(i)) // convert old values
            {
                UnpackerConfig.SetUnpackerOldType(i, FALSE);
                switch (UnpackerConfig.GetUnpackerType(i))
                {
                case 0:
                    UnpackerConfig.SetUnpackerType(i, -1);
                    break; // ZIP
                case 1:
                    UnpackerConfig.SetUnpackerType(i, CUSTOMUNPACKER_EXTERNAL);
                    break; // external
                case 2:
                    UnpackerConfig.SetUnpackerType(i, -2);
                    break; // TAR
                case 3:
                    UnpackerConfig.SetUnpackerType(i, -3);
                    break; // PAK
                default:
                    UnpackerConfig.DeleteUnpacker(i--);
                    break; // error
                }
            }
        }

        CViewerMasks* viewerMasks;
        MainWindow->EnterViewerMasksCS();
        int k;
        for (k = 0; k < 2; k++)
        {
            if (k == 0)
                viewerMasks = MainWindow->ViewerMasks;
            else
                viewerMasks = MainWindow->AltViewerMasks;
            for (i = 0; i < viewerMasks->Count; i++)
            {
                if (viewerMasks->At(i)->OldType) // convert old values
                {
                    viewerMasks->At(i)->OldType = FALSE;
                    switch (viewerMasks->At(i)->ViewerType)
                    {
                    case 0:
                        viewerMasks->At(i)->ViewerType = VIEWER_INTERNAL;
                        break; // internal viewer
                    case 1:
                        viewerMasks->At(i)->ViewerType = -4;
                        break; // IE viewer
                    case 2:
                        viewerMasks->At(i)->ViewerType = VIEWER_EXTERNAL;
                        break; // external
                    default:
                        viewerMasks->Delete(i--);
                        break; // error
                    }
                }
            }
        }
        MainWindow->LeaveViewerMasksCS();
    }

    // check the indices/types of archivers/plugins and delete invalid entries when needed
    int i;
    for (i = 0; i < PackerFormatConfig.GetFormatsCount(); i++)
    {
        if (PackerFormatConfig.GetUsePacker(i))
        {
            if (!IsArchiveIndexOK(PackerFormatConfig.GetPackerIndex(i), pftPanelEdit))
            {
                TRACE_E("Invalid packer index in PackerFormatConfig, ext = " << PackerFormatConfig.GetExt(i)); // when importing configuration from version 2.0, this error is reported because UnCAB released with version 2.0 incorrectly claimed that it could pack archives; (which is nonsense, and this is where the error is corrected) — no further action needed...
                PackerFormatConfig.SetUsePacker(i, FALSE);                                                     // invalid packer index -> "packing is not supported"
            }
        }
        if (!IsArchiveIndexOK(PackerFormatConfig.GetUnpackerIndex(i), pftPanelView))
        {
            TRACE_E("Invalid unpacker index in PackerFormatConfig, ext = " << PackerFormatConfig.GetExt(i));
            PackerFormatConfig.DeleteFormat(i--);
        }
    }
    PackerFormatConfig.BuildArray();

    for (i = 0; i < PackerConfig.GetPackersCount(); i++)
    {
        int t = PackerConfig.GetPackerType(i);
        if (t > 0 || t < 0 && !IsArchiveIndexOK(t, pftCustomPack))
        {
            TRACE_E("Invalid packer type in PackerConfig, title = " << PackerConfig.GetPackerTitle(i));
            PackerConfig.DeletePacker(i--);
        }
    }

    for (i = 0; i < UnpackerConfig.GetUnpackersCount(); i++)
    {
        int t = UnpackerConfig.GetUnpackerType(i);
        if (t > 0 || t < 0 && !IsArchiveIndexOK(t, pftCustomUnpack))
        {
            TRACE_E("Invalid unpacker type in UnpackerConfig, title = " << UnpackerConfig.GetUnpackerTitle(i));
            UnpackerConfig.DeleteUnpacker(i--);
        }
    }

}

void CPlugins::CheckViewerData()
{
    CALL_STACK_MESSAGE1("CPlugins::CheckViewerData()");
    CViewerMasks* viewerMasks;
    MainWindow->EnterViewerMasksCS();
    for (int k = 0; k < 2; ++k)
    {
        viewerMasks = k == 0 ? MainWindow->ViewerMasks : MainWindow->AltViewerMasks;
        for (int i = 0; i < viewerMasks->Count; ++i)
        {
            const int type = viewerMasks->At(i)->ViewerType;
            if (type == VIEWER_EXTERNAL || type == VIEWER_INTERNAL)
                continue;
            if (type < 0)
            {
                if (Get(-type - 1) == NULL)
                {
                    // Keep unresolved plug-in associations. The plug-in list can be
                    // temporarily incomplete during an update or a partial local build;
                    // deleting these rows would make the next configuration save permanent.
                    TRACE_E("Unresolved plug-in viewer-type preserved in (Alt)ViewerMasks, masks = "
                            << (viewerMasks->At(i)->Masks != NULL
                                    ? viewerMasks->At(i)->Masks->GetMasksString() : "NULL"));
                }
                continue;
            }
            TRACE_E("Invalid viewer-type in (Alt)ViewerMasks, masks = "
                    << (viewerMasks->At(i)->Masks != NULL
                            ? viewerMasks->At(i)->Masks->GetMasksString() : "NULL"));
            viewerMasks->Delete(i--);
        }
    }
    MainWindow->LeaveViewerMasksCS();
}

BOOL CPlugins::AddPlugin(HWND parent, const char* fileName)
{
    CALL_STACK_MESSAGE2("CPlugins::AddPlugin(, %s)", fileName);
    static char emptyBuffer[] = "";
    if (AddPlugin(emptyBuffer, fileName, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE,
                  emptyBuffer, emptyBuffer, emptyBuffer, emptyBuffer, emptyBuffer, NULL, FALSE, emptyBuffer, NULL))
    {
        LoadInfoBase |= LOADINFO_INSTALL;
        BOOL ret = Data[Data.Count - 1]->InitDLL(parent);
        LoadInfoBase &= ~LOADINFO_INSTALL;

        if (!ret)
        {
            HANDLES(EnterCriticalSection(&DataCS));
            Data.Delete(Data.Count - 1);
            HANDLES(LeaveCriticalSection(&DataCS));
        }
        else
        {
            // notify the main window that a plugin was added
            MainWindow->OnPluginsStateChanged();
            return TRUE;
        }
    }
    return FALSE;
}

void CPlugins::GetUniqueRegKeyName(char* uniqueKeyName, const char* regKeyName)
{
    CALL_STACK_MESSAGE2("CPlugins::GetUniqueRegKeyName(, %s)", regKeyName);
    int number = 2;
    strcpy(uniqueKeyName, regKeyName);
    if (regKeyName[0] != 0)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
        {
            if (StrICmp(uniqueKeyName, Data[i]->RegKeyName) == 0) // not unique
            {
                sprintf(uniqueKeyName + strlen(regKeyName), " (%d)", number++); // change key name
                i = -1;                                                         // compare again
            }
        }
    }
}

void CPlugins::GetUniqueFSName(char* uniqueFSName, const char* fsName, TIndirectArray<char>* uniqueFSNames,
                               TIndirectArray<char>* oldFSNames)
{
    CALL_STACK_MESSAGE2("CPlugins::GetUniqueFSName(, %s, ,)", fsName);
    int number = 2;
    lstrcpyn(uniqueFSName, fsName, MAX_PATH - 9); // leave a 9-character reserve at the end of the fs-name for digits when searching for a unique name
    int offset = (int)strlen(uniqueFSName);
    if (offset < 2)
    {
        TRACE_E("File system name is too short (" << fsName << ")");
        strcpy(uniqueFSName, "fs");
        offset = 2;
    }
    int i;
    for (i = 0; i < offset; i++)
    {
        if ((uniqueFSName[i] < 'a' || uniqueFSName[i] > 'z') &&
            (uniqueFSName[i] < 'A' || uniqueFSName[i] > 'Z') &&
            (uniqueFSName[i] < '0' || uniqueFSName[i] > '9') &&
            uniqueFSName[i] != '_' &&
            uniqueFSName[i] != '+' &&
            uniqueFSName[i] != '-')
        {
            TRACE_E("File system name '" << fsName << "' contains illegal character: '" << uniqueFSName[i] << "'");
            uniqueFSName[i] = '_';
        }
    }

    BOOL oldFSNameUsed = FALSE;
    if (oldFSNames != NULL)
    {
        for (i = 0; i < oldFSNames->Count; i++)
        {
            char* s = oldFSNames->At(i);
            int len = (int)strlen(s);
            if (len >= offset && StrNICmp(s, uniqueFSName, offset) == 0)
            { // match except for a possible suffix; check if suffix is numeric (numbers are added when searching for a unique name)
                char* num = s + offset;
                while (*num != 0 && *num >= '0' && *num <= '9')
                    num++;
                if (*num == 0) // numeric suffix -> this old fs-name can be used for the sought fs-name
                {
                    lstrcpyn(uniqueFSName + offset, s + offset, MAX_PATH - offset);
                    oldFSNameUsed = TRUE;
                    oldFSNames->Delete(i); // remove the used fs-name from the array (reusing it makes no sense, even if the name is not unique)
                    if (!oldFSNames->IsGood())
                        oldFSNames->ResetState(); // deletion succeeded, nothing else matters
                    break;
                }
            }
        }
    }

    for (i = 0; i < Data.Count; i++)
    {
        if (i == 0 && uniqueFSNames != NULL)
        {
            int j;
            for (j = 0; j < uniqueFSNames->Count; j++)
            {
                if (StrICmp(uniqueFSName, uniqueFSNames->At(j)) == 0) // not unique
                {
                    if (!oldFSNameUsed)
                        sprintf(uniqueFSName + offset, "%d", number++); // change the key name
                    else                                                // old name is no longer unique, search for another unique name
                    {
                        oldFSNameUsed = FALSE;
                        uniqueFSName[offset] = 0;
                    }
                    i = -1; // compare again
                    break;
                }
            }
            if (i == -1)
                continue;
        }

        CPluginData* plugin = Data[i];
        int j;
        for (j = 0; j < plugin->FSNames.Count; j++)
        {
            if (StrICmp(uniqueFSName, plugin->FSNames[j]) == 0) // not unique
            {
                if (!oldFSNameUsed)
                    sprintf(uniqueFSName + offset, "%d", number++); // change the key name
                else                                                // old name is no longer unique, search for another unique name
                {
                    oldFSNameUsed = FALSE;
                    uniqueFSName[offset] = 0;
                }
                i = -1; // compare again
                break;
            }
        }
    }
}

BOOL CPlugins::AddPlugin(const char* name, const char* dllName, BOOL supportPanelView,
                         BOOL supportPanelEdit, BOOL supportCustomPack, BOOL supportCustomUnpack,
                         BOOL supportConfiguration, BOOL supportLoadSave, BOOL supportViewer,
                         BOOL supportFS, BOOL supportDynMenuExt, BOOL supportAutomationFramework, const char* version,
                         const char* copyright, const char* description, const char* regKeyName,
                         const char* extensions, TIndirectArray<char>* fsNames, BOOL loadOnStart,
                         char* lastSLGName, const char* pluginHomePageURL)
{
    CALL_STACK_MESSAGE21("CPlugins::AddPlugin(%s, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s, %s, %s, %s, %s, , %d, %s, %s)",
                         name, dllName, supportPanelView, supportPanelEdit, supportCustomPack,
                         supportCustomUnpack, supportConfiguration, supportLoadSave, supportViewer,
                         supportFS, supportDynMenuExt, supportAutomationFramework, version, copyright, description, regKeyName, extensions,
                         loadOnStart, lastSLGName, pluginHomePageURL);
    BOOL ret = FALSE;

    char uniqueKeyName[MAX_PATH];
    if (supportLoadSave)
        GetUniqueRegKeyName(uniqueKeyName, regKeyName);
    else
        uniqueKeyName[0] = 0;
    TIndirectArray<char>* uniqueFSNames = NULL;
    if (supportFS && fsNames != NULL)
    {
        uniqueFSNames = new TIndirectArray<char>(1, 10);
        if (uniqueFSNames != NULL)
        {
            int i;
            for (i = 0; i < fsNames->Count; i++)
            {
                char uniqueFSName[MAX_PATH];
                GetUniqueFSName(uniqueFSName, fsNames->At(i), uniqueFSNames, NULL);

                char* s = DupStr(uniqueFSName);
                if (s != NULL)
                {
                    uniqueFSNames->Add(s);
                    if (!uniqueFSNames->IsGood())
                    {
                        uniqueFSNames->ResetState();
                        free(s);
                        delete uniqueFSNames;
                        uniqueFSNames = NULL;
                        break;
                    }
                }
                else
                {
                    delete uniqueFSNames;
                    uniqueFSNames = NULL;
                    break;
                }
            }
        }
        else
            TRACE_E(LOW_MEMORY);
    }

    if (!supportFS || fsNames == NULL || uniqueFSNames != NULL)
    {
        CPluginData* item = new CPluginData(name, dllName, supportPanelView,
                                            supportPanelEdit, supportCustomPack, supportCustomUnpack,
                                            supportConfiguration, supportLoadSave, supportViewer, supportFS,
                                            supportDynMenuExt, supportAutomationFramework, version, copyright, description,
                                            uniqueKeyName, extensions, uniqueFSNames, loadOnStart,
                                            lastSLGName, pluginHomePageURL);
        if (item != NULL && item->IsGood())
        {
            HANDLES(EnterCriticalSection(&DataCS));
            Data.Add(item);
            HANDLES(LeaveCriticalSection(&DataCS));
            if (!Data.IsGood())
                Data.ResetState();
            else
            {
                ret = TRUE;
                item = NULL;
            }
        }
        if (item != NULL)
            delete item;
    }
    if (uniqueFSNames != NULL)
        delete uniqueFSNames;
    return ret;
}

BOOL CPlugins::QueryService(const CSalamanderServiceQuery* query,
                            CSalamanderServiceResult* result)
{
    // CSalamanderGeneral::QueryService is a process-wide registry lookup. A
    // plugin-owned general object is sufficient to reach it; keeping this
    // small core wrapper avoids making Plugin Manager pretend that a
    // manifest extension is a loadable .SPL module.
    if (Data.Count == 0)
    {
        if (result != NULL)
        {
            result->Interface = NULL;
            result->Version = 0;
            result->ProviderName = NULL;
        }
        return FALSE;
    }
    return Data[0]->SalamanderGeneral.QueryService(query, result);
}

BOOL CPlugins::RegisterToolbarButton(CPluginInterfaceAbstract* owner,
                                     const CSalamanderToolbarButton* button)
{
    if (owner == NULL || button == NULL || button->Title == NULL ||
        button->Title[0] == 0 || button->StructSize < sizeof(DWORD) + sizeof(int) + sizeof(const char*))
        return FALSE;

    const char* stableId = NULL;
    const DWORD stableIdEnd = static_cast<DWORD>(offsetof(
        CSalamanderToolbarButton, StableId) + sizeof(const char*));
    if (button->StructSize >= stableIdEnd && button->StableId != NULL &&
        button->StableId[0] != 0 && strchr(button->StableId, ',') == NULL)
    {
        if (strlen(button->StableId) < 512)
            stableId = button->StableId;
    }
    const DWORD enabledEnd = static_cast<DWORD>(offsetof(
        CSalamanderToolbarButton, Enabled) + sizeof(BOOL));
    const BOOL enabled =
        button->StructSize >= enabledEnd ? button->Enabled : TRUE;
    std::vector<CPluginToolbarMenuItem> menuItems;
    const DWORD menuEnd = static_cast<DWORD>(offsetof(
        CSalamanderToolbarButton, MenuItemCount) + sizeof(int));
    if (button->StructSize >= menuEnd)
    {
        if (button->MenuItemCount < 0 || button->MenuItemCount > 64 ||
            (button->MenuItemCount > 0 && button->MenuItems == NULL))
        {
            return FALSE;
        }
        for (int menuIndex = 0;
             menuIndex < button->MenuItemCount; ++menuIndex)
        {
            const CSalamanderToolbarMenuItem& source =
                button->MenuItems[menuIndex];
            const DWORD requiredEnd = static_cast<DWORD>(offsetof(
                CSalamanderToolbarMenuItem, Title) + sizeof(const char*));
            if (source.StructSize < requiredEnd || source.Title == NULL ||
                source.Title[0] == 0)
            {
                return FALSE;
            }
            CPluginToolbarMenuItem target;
            target.CommandId = source.CommandId;
            lstrcpynA(target.Title, source.Title, ARRAYSIZE(target.Title));
            const DWORD itemEnabledEnd = static_cast<DWORD>(offsetof(
                CSalamanderToolbarMenuItem, Enabled) + sizeof(BOOL));
            target.Enabled =
                source.StructSize >= itemEnabledEnd ? source.Enabled : TRUE;
            const DWORD itemIconsEnd = static_cast<DWORD>(offsetof(
                CSalamanderToolbarMenuItem, IconDarkPath) +
                                                           sizeof(const char*));
            if (source.StructSize >= itemIconsEnd)
            {
                if (source.IconPath != NULL)
                    target.IconPath = source.IconPath;
                if (source.IconDarkPath != NULL)
                    target.IconDarkPath = source.IconDarkPath;
            }
            menuItems.push_back(target);
        }
    }

    for (int index = 0; index < ToolbarButtons.Count; ++index)
    {
        CPluginToolbarButton& item = ToolbarButtons[index];
        if (item.Owner == owner && item.CommandId == button->CommandId)
        {
            lstrcpynA(item.Title, button->Title, ARRAYSIZE(item.Title));
            item.SetIcons(button->IconPath, button->IconDarkPath);
            item.Enabled = enabled;
            item.MenuItems = menuItems;
            if (stableId != NULL)
                lstrcpynA(item.StableId, stableId, ARRAYSIZE(item.StableId));
            if (MainWindow != NULL)
                MainWindow->RefreshExtensionToolbars();
            return TRUE;
        }
    }

    // Toolbar command IDs are a deliberately small Win32 command range.
    // Registrations can be transient (for example while extension runtimes
    // are refreshed), so a monotonic allocator eventually exhausted all 199
    // IDs even though most of them had already been unregistered. Reuse a
    // free slot instead; simultaneous registrations remain bounded by the
    // range, while repeated refreshes no longer make the Extension Bar empty.
    DWORD toolbarId = NextToolbarButtonId;
    BOOL foundToolbarId = FALSE;
    const DWORD toolbarIdCount = CM_EXTTOOLBAR_MAX - CM_EXTTOOLBAR_MIN + 1;
    for (DWORD attempt = 0; attempt < toolbarIdCount; ++attempt)
    {
        if (toolbarId < CM_EXTTOOLBAR_MIN || toolbarId > CM_EXTTOOLBAR_MAX)
            toolbarId = CM_EXTTOOLBAR_MIN;
        BOOL used = FALSE;
        for (int index = 0; index < ToolbarButtons.Count; ++index)
        {
            if (ToolbarButtons[index].ToolbarId == toolbarId)
            {
                used = TRUE;
                break;
            }
        }
        if (!used)
        {
            foundToolbarId = TRUE;
            break;
        }
        ++toolbarId;
    }
    if (!foundToolbarId)
        return FALSE;

    CPluginToolbarButton item;
    item.Owner = owner;
    item.ToolbarId = toolbarId;
    NextToolbarButtonId = toolbarId == CM_EXTTOOLBAR_MAX
                              ? CM_EXTTOOLBAR_MIN
                              : toolbarId + 1;
    item.CommandId = button->CommandId;
    item.Enabled = enabled;
    item.MenuItems = menuItems;
    lstrcpynA(item.Title, button->Title, ARRAYSIZE(item.Title));
    item.SetIcons(button->IconPath, button->IconDarkPath);
    if (stableId != NULL)
        lstrcpynA(item.StableId, stableId, ARRAYSIZE(item.StableId));
    else
    {
        int pluginIndex = GetIndex(owner);
        if (pluginIndex >= 0 && Data[pluginIndex] != NULL)
        {
            _snprintf_s(item.StableId, ARRAYSIZE(item.StableId), _TRUNCATE,
                        "plugin:%s:%d", Data[pluginIndex]->DLLName,
                        button->CommandId);
            if (strchr(item.StableId, ',') != NULL)
                item.StableId[0] = 0;
        }
    }
    int index = ToolbarButtons.Add(item);
    if (index < 0 || !ToolbarButtons.IsGood())
    {
        ToolbarButtons.ResetState();
        return FALSE;
    }

    if (MainWindow != NULL)
        MainWindow->RefreshExtensionToolbars();
    return TRUE;
}

BOOL CPlugins::UnregisterToolbarButton(CPluginInterfaceAbstract* owner,
                                       int commandId)
{
    if (owner == NULL)
        return FALSE;

    for (int index = 0; index < ToolbarButtons.Count; ++index)
    {
        if (ToolbarButtons[index].Owner == owner &&
            ToolbarButtons[index].CommandId == commandId)
        {
            ToolbarButtons.Delete(index);
            if (MainWindow != NULL)
                MainWindow->RefreshExtensionToolbars();
            return TRUE;
        }
    }
    return FALSE;
}

void CPlugins::UnregisterToolbarButtons(CPluginInterfaceAbstract* owner)
{
    if (owner == NULL)
        return;

    BOOL changed = FALSE;
    for (int index = ToolbarButtons.Count - 1; index >= 0; --index)
    {
        if (ToolbarButtons[index].Owner == owner)
        {
            ToolbarButtons.Delete(index);
            changed = TRUE;
        }
    }
    if (changed && MainWindow != NULL)
        MainWindow->RefreshExtensionToolbars();
}

BOOL CPlugins::GetToolbarButtonInfo(int index, DWORD* toolbarId,
                                    const char** title, int* imageIndex,
                                    BOOL* enabled, BOOL* menu)
{
    if (index < 0 || index >= ToolbarButtons.Count ||
        toolbarId == NULL || title == NULL || imageIndex == NULL)
        return FALSE;
    *toolbarId = ToolbarButtons[index].ToolbarId;
    *title = ToolbarButtons[index].Title;
    *imageIndex = ToolbarButtons[index].ImageIndex;
    if (enabled != NULL)
        *enabled = ToolbarButtons[index].Enabled;
    if (menu != NULL)
        *menu = !ToolbarButtons[index].MenuItems.empty();
    return TRUE;
}

BOOL CPlugins::GetExtensionBarVisible(int index)
{
    return index >= 0 && index < ToolbarButtons.Count &&
           GetExtensionBarVisible(ToolbarButtons[index].StableId);
}

BOOL CPlugins::GetExtensionBarVisible(const char* stableId) const
{
    if (stableId == NULL || stableId[0] == 0)
        return TRUE;
    for (size_t index = 0; index < HiddenExtensionBarItems.size(); ++index)
        if (_stricmp(HiddenExtensionBarItems[index].c_str(), stableId) == 0)
            return FALSE;
    return TRUE;
}

BOOL CPlugins::HasExtensionBarButton(const char* stableId)
{
    if (stableId == NULL || stableId[0] == 0)
        return FALSE;
    for (int index = 0; index < ToolbarButtons.Count; ++index)
        if (_stricmp(ToolbarButtons[index].StableId, stableId) == 0)
            return TRUE;
    return FALSE;
}

void CPlugins::SetExtensionBarVisible(const char* stableId, BOOL visible)
{
    if (stableId == NULL || stableId[0] == 0)
        return;
    for (std::vector<std::string>::iterator item =
             HiddenExtensionBarItems.begin();
         item != HiddenExtensionBarItems.end(); ++item)
    {
        if (_stricmp(item->c_str(), stableId) == 0)
        {
            if (visible)
                HiddenExtensionBarItems.erase(item);
            if (MainWindow != NULL)
                MainWindow->RefreshExtensionToolbars();
            return;
        }
    }
    if (!visible)
    {
        HiddenExtensionBarItems.push_back(stableId);
        if (MainWindow != NULL)
            MainWindow->RefreshExtensionToolbars();
    }
}

BOOL CPlugins::GetToolbarButtonConfigKey(int index, char* key, int keySize)
{
    if (index < 0 || index >= ToolbarButtons.Count || key == NULL || keySize <= 0)
        return FALSE;
    key[0] = 0;
    if (ToolbarButtons[index].StableId[0] == 0)
        return FALSE;
    if (static_cast<int>(strlen(ToolbarButtons[index].StableId)) >= keySize)
        return FALSE;
    lstrcpyA(key, ToolbarButtons[index].StableId);
    return TRUE;
}

int CPlugins::FindToolbarButtonByConfigKey(const char* key)
{
    if (key == NULL || key[0] == 0)
        return -1;
    for (int index = 0; index < ToolbarButtons.Count; ++index)
    {
        if (strcmp(ToolbarButtons[index].StableId, key) == 0)
            return index;
    }
    return -1;
}

static BOOL CompositeExtensionToolbarBitmap(HBITMAP bitmap,
                                            COLORREF background)
{
    if (bitmap == NULL || background == CLR_NONE)
        return FALSE;

    DIBSECTION section;
    ZeroMemory(&section, sizeof(section));
    if (GetObject(bitmap, sizeof(section), &section) != sizeof(section) ||
        section.dsBm.bmBits == NULL || section.dsBm.bmBitsPixel != 32 ||
        section.dsBm.bmWidth <= 0 || section.dsBm.bmHeight == 0)
        return FALSE;

    const BYTE backgroundRed = GetRValue(background);
    const BYTE backgroundGreen = GetGValue(background);
    const BYTE backgroundBlue = GetBValue(background);
    const int height = abs(section.dsBm.bmHeight);
    BYTE* row = static_cast<BYTE*>(section.dsBm.bmBits);
    for (int y = 0; y < height; ++y)
    {
        BYTE* pixel = row;
        for (int x = 0; x < section.dsBm.bmWidth; ++x, pixel += 4)
        {
            const BYTE alpha = pixel[3];
            const UINT inverseAlpha = 255 - alpha;
            // RenderSVGIconBitmapFromFile returns premultiplied BGRA. The
            // toolbar image lists are mask-based DDBs and discard alpha, so
            // flatten each pixel onto their real light/dark background first.
            pixel[0] = static_cast<BYTE>(
                min(255U, static_cast<UINT>(pixel[0]) +
                              backgroundBlue * inverseAlpha / 255));
            pixel[1] = static_cast<BYTE>(
                min(255U, static_cast<UINT>(pixel[1]) +
                              backgroundGreen * inverseAlpha / 255));
            pixel[2] = static_cast<BYTE>(
                min(255U, static_cast<UINT>(pixel[2]) +
                              backgroundRed * inverseAlpha / 255));
            pixel[3] = 255;
        }
        row += section.dsBm.bmWidthBytes;
    }
    return TRUE;
}

BOOL CPlugins::EnsureToolbarButtonImages(HIMAGELIST hotImageList,
                                         HIMAGELIST grayImageList)
{
    if (hotImageList == NULL || grayImageList == NULL)
        return FALSE;

    int hotCount = ImageList_GetImageCount(hotImageList);
    int grayCount = ImageList_GetImageCount(grayImageList);
    if (hotCount != grayCount)
        return FALSE;

    int iconWidth = 0;
    int iconHeight = 0;
    if (!ImageList_GetIconSize(hotImageList, &iconWidth, &iconHeight) ||
        iconWidth <= 0 || iconHeight <= 0 || iconWidth != iconHeight)
        return FALSE;
    const int iconSize = iconWidth;
    for (int index = 0; index < ToolbarButtons.Count; ++index)
    {
        CPluginToolbarButton& item = ToolbarButtons[index];
        if (item.ImageIndex >= 0 && item.ImageIndex < hotCount)
            continue;

        const char* source = item.IconPath;
        if (source == NULL || source[0] == 0)
            continue;
        const char* preferred = DarkModeIsWindowsDarkSchemeSelected() &&
                                        item.IconDarkPath != NULL &&
                                        item.IconDarkPath[0] != 0
                                    ? item.IconDarkPath
                                    : source;

        HBITMAP hotBitmap = NULL;
        HBITMAP grayBitmap = NULL;
        BOOL rendered = RenderSVGIconBitmapFromFile(
                            preferred, iconSize, TRUE, &hotBitmap) &&
                        RenderSVGIconBitmapFromFile(
                            preferred, iconSize, FALSE, &grayBitmap);
        if (!rendered && preferred != source)
        {
            if (hotBitmap != NULL)
                HANDLES(DeleteObject(hotBitmap));
            if (grayBitmap != NULL)
                HANDLES(DeleteObject(grayBitmap));
            hotBitmap = NULL;
            grayBitmap = NULL;
            rendered = RenderSVGIconBitmapFromFile(
                           source, iconSize, TRUE, &hotBitmap) &&
                       RenderSVGIconBitmapFromFile(
                           source, iconSize, FALSE, &grayBitmap);
        }
        if (!rendered)
        {
            if (hotBitmap != NULL)
                HANDLES(DeleteObject(hotBitmap));
            if (grayBitmap != NULL)
                HANDLES(DeleteObject(grayBitmap));
            continue;
        }

        COLORREF hotBackground = ImageList_GetBkColor(hotImageList);
        COLORREF grayBackground = ImageList_GetBkColor(grayImageList);
        if (hotBackground == CLR_NONE)
            hotBackground = GetSysColor(COLOR_BTNFACE);
        if (grayBackground == CLR_NONE)
            grayBackground = hotBackground;
        CompositeExtensionToolbarBitmap(hotBitmap, hotBackground);
        CompositeExtensionToolbarBitmap(grayBitmap, grayBackground);

        int hotIndex = ImageList_Add(hotImageList, hotBitmap, NULL);
        int grayIndex = ImageList_Add(grayImageList, grayBitmap, NULL);
        HANDLES(DeleteObject(hotBitmap));
        HANDLES(DeleteObject(grayBitmap));
        if (hotIndex < 0 || grayIndex < 0 || hotIndex != grayIndex)
        {
            if (hotIndex >= 0)
                ImageList_Remove(hotImageList, hotIndex);
            if (grayIndex >= 0)
                ImageList_Remove(grayImageList, grayIndex);
            continue;
        }
        item.ImageIndex = hotIndex;
        hotCount = ImageList_GetImageCount(hotImageList);
        grayCount = ImageList_GetImageCount(grayImageList);
    }
    return TRUE;
}

BOOL CPlugins::ExecuteToolbarButton(CFilesWindow* panel, HWND parent,
                                    DWORD toolbarId, BOOL& unselect,
                                    const RECT* menuAnchor)
{
    unselect = FALSE;
    for (int index = 0; index < ToolbarButtons.Count; ++index)
    {
        CPluginToolbarButton& item = ToolbarButtons[index];
        if (item.ToolbarId != toolbarId)
            continue;
        if (!item.Enabled)
            return TRUE;

        int pluginIndex = GetIndex(item.Owner);
        CPluginData* plugin = pluginIndex >= 0 ? Get(pluginIndex) : NULL;
        if (plugin == NULL || !plugin->GetLoaded())
            return TRUE;

        if (!item.MenuItems.empty())
        {
            CalculateStateCache();
            CMenuPopup menu;
            HIMAGELIST menuImages = ImageList_Create(
                16, 16, ILC_COLOR32, 0,
                static_cast<int>(item.MenuItems.size()));
            HIMAGELIST menuHotImages = ImageList_Create(
                16, 16, ILC_COLOR32, 0,
                static_cast<int>(item.MenuItems.size()));
            if (menuImages == NULL || menuHotImages == NULL)
            {
                if (menuImages != NULL)
                    ImageList_Destroy(menuImages);
                if (menuHotImages != NULL)
                    ImageList_Destroy(menuHotImages);
                menuImages = NULL;
                menuHotImages = NULL;
            }
            if (menuImages != NULL)
            {
                menu.SetImageList(menuImages);
                menu.SetHotImageList(menuHotImages);
            }
            std::vector<BOOL> enabledStates;
            BOOL menuBuilt = TRUE;
            for (size_t menuIndex = 0;
                 menuIndex < item.MenuItems.size(); ++menuIndex)
            {
                BOOL menuEnabled =
                    item.MenuItems[menuIndex].Enabled;
                BOOL commandFound = FALSE;
                for (int pluginMenuIndex = 0;
                     pluginMenuIndex < plugin->MenuItems.Count;
                     ++pluginMenuIndex)
                {
                    if (plugin->MenuItems[pluginMenuIndex]->ID !=
                        item.MenuItems[menuIndex].CommandId)
                        continue;
                    commandFound = TRUE;
                    if (menuEnabled)
                    {
                        MENU_ITEM_INFO state;
                        memset(&state, 0, sizeof(state));
                        menuEnabled = plugin->GetMenuItemStateType(
                            pluginIndex, pluginMenuIndex, &state);
                    }
                    break;
                }
                if (!commandFound)
                    menuEnabled = FALSE;
                enabledStates.push_back(menuEnabled);

                MENU_ITEM_INFO info;
                memset(&info, 0, sizeof(info));
                info.Mask = MENU_MASK_TYPE | MENU_MASK_STRING |
                            MENU_MASK_ID | MENU_MASK_STATE;
                info.Type = MENU_TYPE_STRING;
                info.State = menuEnabled
                                 ? 0
                                 : MENU_STATE_GRAYED;
                info.ID = static_cast<DWORD>(menuIndex + 1);
                info.String = item.MenuItems[menuIndex].Title;
                info.ImageIndex = -1;
                if (menuImages != NULL &&
                    !item.MenuItems[menuIndex].IconPath.empty())
                {
                    const char* source =
                        item.MenuItems[menuIndex].IconPath.c_str();
                    const char* preferred =
                        DarkModeIsWindowsDarkSchemeSelected() &&
                                !item.MenuItems[menuIndex].IconDarkPath.empty()
                            ? item.MenuItems[menuIndex].IconDarkPath.c_str()
                            : source;
                    HBITMAP hotBitmap = NULL;
                    HBITMAP grayBitmap = NULL;
                    BOOL rendered = RenderSVGIconBitmapFromFile(
                                        preferred, 16, TRUE, &hotBitmap) &&
                                    RenderSVGIconBitmapFromFile(
                                        preferred, 16, FALSE, &grayBitmap);
                    if (!rendered && preferred != source)
                    {
                        if (hotBitmap != NULL)
                            HANDLES(DeleteObject(hotBitmap));
                        if (grayBitmap != NULL)
                            HANDLES(DeleteObject(grayBitmap));
                        hotBitmap = NULL;
                        grayBitmap = NULL;
                        rendered = RenderSVGIconBitmapFromFile(
                                       source, 16, TRUE, &hotBitmap) &&
                                   RenderSVGIconBitmapFromFile(
                                       source, 16, FALSE, &grayBitmap);
                    }
                    if (rendered)
                    {
                        const int hotIndex =
                            ImageList_Add(menuHotImages, hotBitmap, NULL);
                        const int grayIndex =
                            ImageList_Add(menuImages, grayBitmap, NULL);
                        if (hotIndex >= 0 && grayIndex == hotIndex)
                            info.ImageIndex = hotIndex;
                        else
                        {
                            if (hotIndex >= 0)
                                ImageList_Remove(menuHotImages, hotIndex);
                            if (grayIndex >= 0)
                                ImageList_Remove(menuImages, grayIndex);
                        }
                    }
                    if (hotBitmap != NULL)
                        HANDLES(DeleteObject(hotBitmap));
                    if (grayBitmap != NULL)
                        HANDLES(DeleteObject(grayBitmap));
                }
                if (info.ImageIndex >= 0)
                    info.Mask |= MENU_MASK_IMAGEINDEX;
                if (!menu.InsertItem(0xFFFFFFFF, TRUE, &info))
                {
                    menuBuilt = FALSE;
                    break;
                }
            }

            RECT fallback;
            if (menuAnchor == NULL)
            {
                POINT point;
                GetCursorPos(&point);
                fallback.left = point.x;
                fallback.right = point.x + 1;
                fallback.top = point.y;
                fallback.bottom = point.y + 1;
                menuAnchor = &fallback;
            }
            const DWORD selected =
                menuBuilt
                    ? menu.Track(
                          MENU_TRACK_RETURNCMD | MENU_TRACK_RIGHTBUTTON,
                          menuAnchor->left, menuAnchor->bottom,
                          parent, menuAnchor)
                    : 0;
            menu.SetImageList(NULL);
            menu.SetHotImageList(NULL);
            if (menuImages != NULL)
                ImageList_Destroy(menuImages);
            if (menuHotImages != NULL)
                ImageList_Destroy(menuHotImages);
            if (selected > 0 &&
                selected <= static_cast<DWORD>(item.MenuItems.size()) &&
                enabledStates[selected - 1])
            {
                plugin->ExecuteMenuItem2(
                    panel, parent, pluginIndex,
                    item.MenuItems[selected - 1].CommandId, unselect);
            }
            return TRUE;
        }

        if (!plugin->ExecuteMenuItem2(panel, parent, pluginIndex,
                                      item.CommandId, unselect))
        {
            plugin->ExecuteToolbarCommand(panel, parent, pluginIndex,
                                          item.CommandId, unselect);
        }
        return TRUE;
    }
    return FALSE;
}

void CPlugins::FindViewEdit(const char* extensions, int exclude, BOOL& viewFound, int& view,
                            BOOL& editFound, int& edit)
{
    CALL_STACK_MESSAGE3("CPlugins::FindViewEdit(%s, %d, , , , )", extensions, exclude);
    viewFound = editFound = FALSE;
    // obtain an array of extensions from the extension string (extensions)
    char ext[300];
    int len = (int)strlen(extensions);
    if (len > 299)
        len = 299;
    memcpy(ext, extensions, len);
    ext[len] = 0;
    TDirectArray<char*> extArray(10, 5); // array of extensions
    char* s = ext + len;
    while (s > ext)
    {
        while (--s >= ext && *s != ';')
            ;
        if (s >= ext)
            *s = 0;
        extArray.Add(s + 1); // either the first or one of a series of extensions
    }

    char ext2[300]; // copy of Extensions from all plugins, one by one
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (i == exclude)
            continue; // this index cannot be the result

        CPluginData* p = Data[i];
        len = (int)strlen(p->Extensions);
        if (len > 299)
            len = 299;
        memcpy(ext2, p->Extensions, len);
        ext2[len] = 0;
        s = ext2 + len;
        while (s > ext2)
        {
            while (--s >= ext2 && *s != ';')
                ;
            if (s >= ext2)
                *s = 0;
            int j;
            for (j = 0; j < extArray.Count; j++)
            {
                if (StrICmp(s + 1, extArray[j]) == 0) // the sets of extensions have a non-empty intersection
                {
                    if (p->SupportPanelView && !viewFound)
                    {
                        view = -i - 1;
                        viewFound = TRUE;
                    }
                    if (p->SupportPanelEdit && !editFound)
                    {
                        edit = -i - 1;
                        editFound = TRUE;
                    }
                    break;
                }
            }
            if (j < extArray.Count)
                break; // already found, no point in continuing with 'i'
        }
        if (viewFound && editFound)
            break;
    }

    if (!viewFound || !editFound)
    {
        // NOTE: if you change the order of external archivers, you must also update the order
        // in the externalArchivers array in CPlugins::FindViewEdit method
        struct
        {
            const char* ext;
            int index;
        } externalArchivers[] =
            {
                {"J", 0},
                {"RAR", 1},
                // {"ARJ", 2},
                {"LZH", 3},
                {"UC2", 4},
                // {"J", 5},
                // {"RAR", 6},
                {"ZIP", 7},
                {"PK3", 7},
                {"JAR", 7},
                // {"ZIP;PK3;JAR", 8},
                {"ARJ", 9},
                {"ACE", 10},
                // {"ACE", 11},
                {NULL, 0}};

        i = 0;
        while (externalArchivers[i].ext != NULL)
        {
            int j;
            for (j = 0; j < extArray.Count; j++)
            {
                if (StrICmp(externalArchivers[i].ext, extArray[j]) == 0) // ext. archiver found
                {
                    if (!viewFound)
                    {
                        view = externalArchivers[i].index;
                        viewFound = TRUE;
                    }
                    if (!editFound)
                    {
                        edit = externalArchivers[i].index;
                        editFound = TRUE;
                    }
                    break;
                }
            }
            if (viewFound && editFound)
                break;
            i++;
        }
    }
}

BOOL CPlugins::FindDLL(const char* dllName, int& index)
{
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (StrICmp(Data[i]->DLLName, dllName) == 0)
        {
            index = i;
            return TRUE;
        }
    }
    return FALSE;
}

int CPlugins::GetCustomPackerIndex(int count)
{
    CALL_STACK_MESSAGE2("CPlugins::GetCustomPackerIndex(%d)", count);
    if (count < 0)
        return -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->SupportCustomPack && count-- == 0)
            return i;
    }
    return -1;
}

int CPlugins::GetCustomPackerCount(int index)
{
    CALL_STACK_MESSAGE2("CPlugins::GetCustomPackerCount(%d)", index);
    if (index < 0 || index >= Data.Count)
        return -1;
    int count = 0;
    int i;
    for (i = 0; i < index; i++)
    {
        if (Data[i]->SupportCustomPack)
            count++;
    }
    return count;
}

int CPlugins::GetCustomUnpackerIndex(int count)
{
    CALL_STACK_MESSAGE2("CPlugins::GetCustomUnpackerIndex(%d)", count);
    if (count < 0)
        return -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->SupportCustomUnpack && count-- == 0)
            return i;
    }
    return -1;
}

int CPlugins::GetCustomUnpackerCount(int index)
{
    CALL_STACK_MESSAGE2("CPlugins::GetCustomUnpackerCount(%d)", index);
    if (index < 0 || index >= Data.Count)
        return -1;
    int count = 0;
    int i;
    for (i = 0; i < index; i++)
    {
        if (Data[i]->SupportCustomUnpack)
            count++;
    }
    return count;
}

int CPlugins::GetPanelViewIndex(int count)
{
    CALL_STACK_MESSAGE2("CPlugins::GetPanelViewIndex(%d)", count);
    if (count < 0)
        return -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->SupportPanelView && count-- == 0)
            return i;
    }
    return -1;
}

int CPlugins::GetPanelViewCount(int index)
{
    CALL_STACK_MESSAGE2("CPlugins::GetPanelViewCount(%d)", index);
    if (index < 0 || index >= Data.Count)
        return -1;
    int count = 0;
    int i;
    for (i = 0; i < index; i++)
    {
        if (Data[i]->SupportPanelView)
            count++;
    }
    return count;
}

int CPlugins::GetPanelEditIndex(int count)
{
    CALL_STACK_MESSAGE2("CPlugins::GetPanelEditIndex(%d)", count);
    if (count < 0)
        return -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->SupportPanelEdit && count-- == 0)
            return i;
    }
    return -1;
}

int CPlugins::GetPanelEditCount(int index)
{
    CALL_STACK_MESSAGE2("CPlugins::GetPanelEditCount(%d)", index);
    if (index < 0 || index >= Data.Count)
        return -1;
    int count = 0;
    int i;
    for (i = 0; i < index; i++)
    {
        if (Data[i]->SupportPanelEdit)
            count++;
    }
    return count;
}

int CPlugins::GetViewerIndex(int count)
{
    CALL_STACK_MESSAGE2("CPlugins::GetViewerIndex(%d)", count);
    if (count < 0)
        return -1;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (Data[i]->SupportViewer && count-- == 0)
            return i;
    }
    return -1;
}

int CPlugins::GetViewerCount(int index)
{
    CALL_STACK_MESSAGE2("CPlugins::GetViewerCount(%d)", index);
    if (index < 0 || index >= Data.Count)
        return -1;
    int count = 0;
    int i;
    for (i = 0; i < index; i++)
    {
        if (Data[i]->SupportViewer)
            count++;
    }
    return count;
}

static const char* ExtensionRuntimePluginId(const char* dllName)
{
    static const char* ids[] = {
        "javascriptruntime", "luaruntime", "phpruntime", "powershellruntime", "pythonruntime"};
    if (dllName == NULL || dllName[0] == 0) return NULL;
    const char* base = strrchr(dllName, '\\');
    if (base == NULL) base = strrchr(dllName, '/');
    base = base != NULL ? base + 1 : dllName;
    const char* dot = strrchr(base, '.');
    if (dot == NULL || StrICmp(dot, ".spl") != 0) return NULL;
    const size_t length = (size_t)(dot - base);
    char stem[64];
    if (length == 0 || length >= sizeof(stem)) return NULL;
    memcpy(stem, base, length);
    stem[length] = 0;
    for (const char* id : ids)
        if (StrICmp(stem, id) == 0) return id;
    return NULL;
}

static BOOL IsCanonicalExtensionRuntimeModule(const char* dllName, const char* id)
{
    char suffix[96];
    if (dllName == NULL || id == NULL) return FALSE;
    sprintf_s(suffix, "extension-runtimes\\%s\\%s.spl", id, id);
    const size_t suffixLength = strlen(suffix);
    const size_t nameLength = strlen(dllName);
    if (nameLength < suffixLength || StrICmp(dllName + nameLength - suffixLength, suffix) != 0) return FALSE;
    return nameLength == suffixLength || dllName[nameLength - suffixLength - 1] == '\\' ||
           dllName[nameLength - suffixLength - 1] == '/';
}

static BOOL CanonicalExtensionRuntimeFileExists(const char* id)
{
    std::wstring path;
    DWORD capacity = 512;
    for (;;)
    {
        path.assign(capacity, L'\0');
        const DWORD length = GetModuleFileNameW(NULL, &path[0], capacity);
        if (length == 0) return FALSE;
        if (length < capacity)
        {
            path.resize(length);
            break;
        }
        if (capacity >= 32768) return FALSE;
        capacity *= 2;
    }
    const size_t slash = path.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return FALSE;
    path.resize(slash + 1);
    path += L"plugins\\extension-runtimes\\";
    for (const char* character = id; *character != 0; ++character)
        path.push_back(static_cast<wchar_t>(static_cast<unsigned char>(*character)));
    path += L'\\';
    for (const char* character = id; *character != 0; ++character)
        path.push_back(static_cast<wchar_t>(static_cast<unsigned char>(*character)));
    path += L".spl";
    std::wstring extended = path;
    if (extended.size() >= 248 && extended.compare(0, 4, L"\\\\?\\") != 0)
    {
        if (extended.size() >= 2 && extended[0] == L'\\' && extended[1] == L'\\')
            extended = L"\\\\?\\UNC\\" + extended.substr(2);
        else
            extended = L"\\\\?\\" + extended;
    }
    const DWORD attributes = GetFileAttributesW(extended.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static BOOL IsStrayExtensionRuntimeModule(const char* dllName)
{
    const char* id = ExtensionRuntimePluginId(dllName);
    if (id == NULL || IsCanonicalExtensionRuntimeModule(dllName, id)) return FALSE;
    return CanonicalExtensionRuntimeFileExists(id);
}

void CPlugins::CollapseDuplicateExtensionRuntimes(HWND parent)
{
    BOOL replaced[5] = {FALSE, FALSE, FALSE, FALSE, FALSE};
    static const char* ids[] = {
        "javascriptruntime", "luaruntime", "phpruntime", "powershellruntime", "pythonruntime"};
    for (int index = Data.Count - 1; index >= 0; --index)
    {
        const char* id = ExtensionRuntimePluginId(Data[index]->DLLName);
        if (id == NULL || IsCanonicalExtensionRuntimeModule(Data[index]->DLLName, id)) continue;
        if (!CanonicalExtensionRuntimeFileExists(id)) continue;
        if (!Remove(parent, index, FALSE)) continue;
        for (int idIndex = 0; idIndex < 5; ++idIndex)
            if (StrICmp(id, ids[idIndex]) == 0) replaced[idIndex] = TRUE;
    }
    for (int idIndex = 0; idIndex < 5; ++idIndex)
    {
        if (!replaced[idIndex]) continue;
        BOOL alreadyRegistered = FALSE;
        for (int index = 0; index < Data.Count; ++index)
        {
            if (IsCanonicalExtensionRuntimeModule(Data[index]->DLLName, ids[idIndex]))
                alreadyRegistered = TRUE;
        }
        if (alreadyRegistered) continue;
        char relative[96];
        sprintf_s(relative, "extension-runtimes\\%s\\%s.spl", ids[idIndex], ids[idIndex]);
        AddPlugin(parent, relative);
    }
}

// helper function for CPlugins::AutoInstallStdPluginsDir
void SearchForSPLs(char* buf, char* s, TIndirectArray<char>& foundFiles, WIN32_FIND_DATA& data)
{
    strcpy(s++, "\\*");
    HANDLE find = HANDLES_Q(FindFirstFile(buf, &data));
    if (find != INVALID_HANDLE_VALUE)
    {
        do
        {
            if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) // it's a file
            {
                char* str = strrchr(data.cFileName, '.');
                //        if (str != NULL && str > data.cFileName && StrICmp(str, ".spl") == 0) // ".cvspass" in Windows is treated as an extension ...
                if (str != NULL && StrICmp(str, ".spl") == 0)
                { // SPL extension, add to the list of found files
                    strcpy(s, data.cFileName);
                    str = DupStr(buf);
                    if (str != NULL)
                    {
                        foundFiles.Add(str);
                        if (!foundFiles.IsGood())
                        {
                            // foundFiles.ResetState();   // called outside the function, used for error detection
                            free(str); // tough luck ...
                        }
                    }
                    else
                        TRACE_E(LOW_MEMORY);
                }
            }
            else // it's a directory
            {
                if (data.cFileName[0] != 0 && strcmp(data.cFileName, ".") != 0 && strcmp(data.cFileName, "..") != 0)
                { // not "." or "..", search the subdirectory...
                    strcpy(s, data.cFileName);
                    SearchForSPLs(buf, s + strlen(s), foundFiles, data);
                }
            }
        } while (FindNextFile(find, &data));
        HANDLES(FindClose(find));
    }
}

BOOL SearchForAddedSPLs(char* buf, char* s, TIndirectArray<char>& foundFiles)
{ // returns TRUE if plugins from 'foundFiles' should be installed and all plugins loaded
    strcpy(s, "\\plugins.ver");
    HANDLE file = HANDLES_Q(CreateFile(buf, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                       FILE_FLAG_SEQUENTIAL_SCAN, NULL));
    if (file != INVALID_HANDLE_VALUE)
    {
        BOOL isPluginVerNew = FALSE;
        int lastPluginVer = 0;
        char line[MAX_PATH + 20];
        BOOL isEOF = FALSE;
        BOOL firstRow = TRUE;
        DWORD read, off;
        off = 0;
        while (isEOF || ReadFile(file, line + off, firstRow ? 20 : MAX_PATH + 20 - off, &read, NULL))
        {
            if (read == 0)
                isEOF = TRUE;              // EOF, no point in reading the file further, just process the remaining buffer
            char* end = line + off + read; // end of valid bytes in buffer
            char* eol = line;              // first EOL byte (marks line end)
            while (eol < end && (*eol == '\r' || *eol == '\n'))
                eol++;         // skip EOLs (even multiple)
            char* start = eol; // first byte of the line
            while (eol < end && *eol != '\r' && *eol != '\n')
                eol++; // search for EOL

            // (start, eol) - next line, process it
            if (start < eol) // not an empty line
            {
                char* sep = start;
                while (sep < eol && *sep != ':')
                    sep++;
                char num[20];
                lstrcpyn(num, start, (int)min(20, sep - start + 1));
                int ver = atoi(num);
                char name[MAX_PATH];
                if (sep + 1 < eol)
                {
                    lstrcpyn(name, sep + 1, (int)min(MAX_PATH, (eol - sep) - 1 + 1));
                }
                else
                    name[0] = 0;

                // (ver + name) - contents of the currently read line
                if (firstRow) // first line of the file
                {
                    firstRow = FALSE;
                    if (ver <= Configuration.LastPluginVer)
                        break; // we already processed this plugins.ver
                    else       // newer version, we must process the whole file
                    {
                        lastPluginVer = Configuration.LastPluginVer;
                        Configuration.LastPluginVer = ver; // remember the number of this plugins.ver file
                        isPluginVerNew = TRUE;             // at minimum, we will need to load all plugins
                    }
                }
                else // other lines of the file
                {
                    if (ver > lastPluginVer && // newly added plugin
                        name[0] != 0)          // only if the line is OK
                    {
                        if ((name[0] != '\\' || name[1] != '\\') && // not a UNC path
                            name[1] != ':')                         // not a normal full path
                        {                                           // path relative to the plugins directory
                            int l = (int)(s - buf + 1);
                            memmove(name + l, name, min((int)strlen(name) + 1, MAX_PATH - l));
                            memcpy(name, buf, l); // assumes buf contains the path including backslash
                        }
                        DWORD attrs = SalGetFileAttributes(name);
                        if (attrs != 0xFFFFFFFF && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0)
                        { // the name exists and it's a file
                            char* str = DupStr(name);
                            if (str != NULL)
                            {
                                foundFiles.Add(str);
                                if (!foundFiles.IsGood())
                                {
                                    // foundFiles.ResetState();   // called outside the function, used for error detection
                                    free(str); // unfortunate ...
                                }
                            }
                            else
                                TRACE_E(LOW_MEMORY);
                        }
                    }
                }
            }

            // cut off the processed part of the buffer
            off = (DWORD)(end - eol);
            if (off == 0 && isEOF)
                break;
            memmove(line, eol, off);
        }
        HANDLES(CloseHandle(file));
        return isPluginVerNew;
    }
    else
    {
        TRACE_I("Unable to open file plugins.ver");
        return FALSE; // nothing new
    }
}

#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
BOOL IsPluginUnsupportedOnX64(const char* dllName, const char** pluginNameEN)
{
    const char* nameEN = "";
    if (_stricmp(dllName, "winscp\\winscp.spl") == 0)
        nameEN = "WinSCP (SFTP/SCP Client)";
    if (pluginNameEN != NULL)
        *pluginNameEN = nameEN;
    return nameEN[0] != 0;
}
#endif // _WIN64

BOOL CPlugins::ReadPluginsVer(HWND parent, BOOL importFromOldConfig)
{
    CALL_STACK_MESSAGE2("CPlugins::ReadPluginsVer(, %d)", importFromOldConfig);

    CollapseDuplicateExtensionRuntimes(parent);
    BOOL ret = FALSE;

    // obtain the "plugins" directory
    static char buf[SAL_MAX_PATH + 20];
    GetModuleFileName(HInstance, buf, SAL_MAX_PATH);
    char* s = strrchr(buf, '\\');
    if (s != NULL)
    {
        strcpy(s + 1, "plugins");
        s = s + strlen(s);
    }
    else
    {
        TRACE_E("Unexpected situation in CPlugins::ReadPluginsVer().");
        return ret; // should not happen
    }

    LoadInfoBase |= LOADINFO_NEWPLUGINSVER;

    // we will search for added plugins listed in the plugins.ver file
    TIndirectArray<char> foundFiles(10, 10);
    if (SearchForAddedSPLs(buf, s, foundFiles))
    {
        ret = TRUE;
        // first uninstall plugins that no longer have a .spl file (are no longer supported)
        RemoveNoLongerExistingPlugins(!importFromOldConfig); // we must not delete the plugin key from the registry when importing from a previous Salamander version

        CWaitWindow analysing(parent, 0, FALSE, ooStatic, TRUE);
        char textProgress[1000];
        _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), LoadStr(IDS_AUTOINSTALLPLUGINS_INIT));
        analysing.SetText(textProgress);
        analysing.Create();

        // for progress compute the number of existing plugins that will be loaded later
        int toLoadCount = GetNumOfPluginsToLoad();

        // set the total progress
        analysing.SetProgressMax((foundFiles.IsGood() ? foundFiles.Count : 0) + toLoadCount);
        int progress = 0;

        if (foundFiles.IsGood())
        {
            *s = 0; // correct the path in buf
            char pluginName[MAX_PATH];
            for (int i = 0; i < foundFiles.Count; i++)
            {
                char* file = foundFiles[i];
                if (StrNICmp(file, buf, (int)strlen(buf)) == 0 && file[strlen(buf)] == '\\')
                {
                    memmove(pluginName, file + strlen(buf) + 1, strlen(file) - strlen(buf) + 1 - 1);
                }
                else
                    strcpy(pluginName, file);
                int index;
                if (!Plugins.FindDLL(pluginName, index) && !IsStrayExtensionRuntimeModule(pluginName))
                {
                    _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), pluginName);
                    analysing.SetText(textProgress);

                    Plugins.AddPlugin(parent, pluginName); // whatever we add will already be loaded (loading verifies it is a plugin)
                }
                analysing.SetProgressPos(++progress);
            }
        }
        else
            foundFiles.ResetState();

        // load all plugins so they can restore their data in Salamander...
        for (int i = 0; i < Data.Count; i++)
        {
            if (!Data[i]->GetLoaded()
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
                && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
            )
            {
                _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), Data[i]->DLLName);
                analysing.SetText(textProgress);

                Data[i]->InitDLL(parent, TRUE, FALSE); // suppress the excessive repeated blinking of the cursor

                UpdateWindow(MainWindow->HWindow); // let windows redraw after message boxes
                analysing.SetProgressPos(++progress);
            }
        }

        DestroyWindow(analysing.HWindow);
    }

    LoadInfoBase &= ~LOADINFO_NEWPLUGINSVER;

    return ret;
}

void CPlugins::ClearHistory(HWND parent)
{
    CALL_STACK_MESSAGE1("CPlugins::ClearHistory()");

    // load all plugins and call their ClearHistory method;
    // keep them loaded so that even with "save on exit" turned off the cleaning can be done
    // Save configuration -> cleanup in Registry; during loading we will report errors so the
    // user knows about potential problems while clearing plugin history
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        Data[i]->ClearHistory(parent);
    }
}

BOOL CPlugins::TestAll(HWND parent)
{
    CALL_STACK_MESSAGE1("CPlugins::TestAll()");

    BOOL ret = FALSE;
    BOOL err = FALSE;

    CWaitWindow analysing(parent, 0, FALSE, ooStatic, TRUE);
    char textProgress[1000];
    _snprintf_s(textProgress, _TRUNCATE, "%s\n", LoadStr(IDS_LOADINGPLUGINS));
    analysing.SetText(textProgress);
    analysing.Create();

    // for progress compute the number of plugins that will be loaded
    int toLoadCount = GetNumOfPluginsToLoad();
    analysing.SetProgressMax(toLoadCount);

    int progress = 0;
    for (int i = 0; i < Data.Count; i++)
    {
        BOOL wasLoaded = Data[i]->GetLoaded();
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
        if (IsPluginUnsupportedOnX64(Data[i]->DLLName))
            continue;
#endif // _WIN64
        if (!wasLoaded)
        {
            _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_LOADINGPLUGINS), Data[i]->DLLName);
            analysing.SetText(textProgress);
        }
        if (!Data[i]->InitDLL(parent, FALSE, FALSE))
            err = TRUE;
        else
        {
            if (!wasLoaded)
            {
                ret = TRUE;
                UpdateWindow(MainWindow->HWindow); // let windows redraw after message boxes
                analysing.SetProgressPos(++progress);
            }
        }
    }

    DestroyWindow(analysing.HWindow);

    if (!err)
    {
        SalMessageBox(parent, LoadStr(IDS_PLUGINTESTALLOK), LoadStr(IDS_INFOTITLE),
                      MB_OK | MB_ICONINFORMATION);
    }
    return ret;
}

void CPlugins::LoadAll(HWND parent)
{
    CALL_STACK_MESSAGE1("CPlugins::LoadAll()");

    // for progress compute the number of plugins that will be loaded
    int toLoadCount = GetNumOfPluginsToLoad();
    if (toLoadCount > 0)
    {
        CWaitWindow analysing(parent, 0, FALSE, ooStatic, TRUE);
        char textProgress[1000];
        _snprintf_s(textProgress, _TRUNCATE, "%s\n", LoadStr(IDS_LOADINGPLUGINS));
        analysing.SetText(textProgress);
        analysing.Create();

        analysing.SetProgressMax(toLoadCount);

        int progress = 0;
        for (int i = 0; i < Data.Count; i++)
        {
            if (!Data[i]->GetLoaded()
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
                && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
            )
            {
                _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_LOADINGPLUGINS), Data[i]->DLLName);
                analysing.SetText(textProgress);

                Data[i]->InitDLL(parent, TRUE);

                UpdateWindow(MainWindow->HWindow); // let windows redraw after message boxes
                analysing.SetProgressPos(++progress);
            }
        }

        DestroyWindow(analysing.HWindow);
    }
}

class CStartupProgressService : public CSalamanderStartupProgressAbstract
{
private:
    CWaitWindow* Window;
    DWORD Progress;
    DWORD LastVisualUpdate;
    int LastPhase;

    static int PhaseText(CSalamanderStartupProgressPhase phase)
    {
        switch (phase)
        {
        case ssppLoadingPlugins:
            return IDS_STARTUP_LOADINGPLUGINS;
        case ssppDiscoveringExtensions:
            return IDS_STARTUP_DISCOVERINGEXTENSIONS;
        case ssppRegisteringExtensions:
            return IDS_STARTUP_REGISTERINGEXTENSIONS;
        case ssppRegisteringFileSystems:
            return IDS_STARTUP_REGISTERINGFILESYSTEMS;
        case ssppRegisteringMenuCommands:
            return IDS_STARTUP_REGISTERINGMENUS;
        case ssppActivatingExtensions:
            return IDS_STARTUP_ACTIVATINGEXTENSIONS;
        case ssppRegisteringToolbarButtons:
            return IDS_STARTUP_REGISTERINGTOOLBARS;
        case ssppRegisteringViewers:
            return IDS_STARTUP_REGISTERINGVIEWERS;
        case ssppFinishingStartup:
            return IDS_STARTUP_FINISHING;
        }
        return IDS_STARTUP_LOADINGPLUGINS;
    }

    static void DetailToAnsi(const char* detail, char* buffer, int capacity)
    {
        if (capacity <= 0)
            return;
        buffer[0] = 0;
        if (detail == NULL || detail[0] == 0)
            return;

        int wideLength = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, detail, -1, NULL, 0);
        if (wideLength > 0)
        {
            std::vector<wchar_t> wide(wideLength);
            if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, detail, -1,
                                    &wide[0], wideLength) != 0 &&
                WideCharToMultiByte(CP_ACP, 0, &wide[0], -1, buffer, capacity,
                                    NULL, NULL) != 0)
                return;
        }

        // Core DLL paths are stored in the current Windows code page rather
        // than UTF-8.  Preserve them when the UTF-8 validation above fails.
        lstrcpyn(buffer, detail, capacity);
    }

    static DWORD PhaseProgress(CSalamanderStartupProgressPhase phase,
                               int current, int total)
    {
        DWORD first = 0;
        DWORD last = 100;
        switch (phase)
        {
        case ssppLoadingPlugins:
            first = 0;
            last = 12;
            break;
        case ssppDiscoveringExtensions:
            first = 12;
            last = 22;
            break;
        case ssppRegisteringExtensions:
            first = 22;
            last = 36;
            break;
        case ssppRegisteringFileSystems:
            first = 36;
            last = 46;
            break;
        case ssppRegisteringMenuCommands:
            first = 46;
            last = 56;
            break;
        case ssppActivatingExtensions:
            first = 56;
            last = 70;
            break;
        case ssppRegisteringToolbarButtons:
            first = 70;
            last = 82;
            break;
        case ssppRegisteringViewers:
            first = 82;
            last = 96;
            break;
        case ssppFinishingStartup:
            first = 96;
            last = 100;
            break;
        }
        if (total > 0)
        {
            if (current < 0)
                current = 0;
            if (current > total)
                current = total;
            return first + (last - first) * current / total;
        }
        return first;
    }

public:
    CStartupProgressService(CWaitWindow* window)
        : Window(window), Progress(0), LastVisualUpdate(0), LastPhase(-1)
    {
    }

    virtual void WINAPI ReportStartupProgress(
        CSalamanderStartupProgressPhase phase, const char* detail,
        int current, int total)
    {
        char detailAnsi[700];
        char text[1000];
        DetailToAnsi(detail, detailAnsi, _countof(detailAnsi));
        if (detailAnsi[0] != 0)
            _snprintf_s(text, _TRUNCATE, "%s\n%s",
                        LoadStr(PhaseText(phase)), detailAnsi);
        else
            _snprintf_s(text, _TRUNCATE, "%s\n",
                        LoadStr(PhaseText(phase)));
        DWORD progress = PhaseProgress(phase, current, total);
        if (progress > Progress)
            Progress = progress;

        // Salamatrix can report every discovered package and registration
        // item. CWaitWindow paints synchronously from SetText/SetProgressPos,
        // so repainting every report materially extends startup. Keep phase
        // changes and completion immediate, otherwise cap visual work at 20 Hz.
        DWORD now = GetTickCount();
        BOOL force = LastPhase != (int)phase ||
                     (total > 0 && current >= total) ||
                     now - LastVisualUpdate >= 50;
        if (force)
        {
            Window->SetText(text);
            Window->SetProgressPos(Progress);
            if (Window->HWindow != NULL)
                UpdateWindow(Window->HWindow);
            LastVisualUpdate = now;
            LastPhase = (int)phase;
        }
    }
};

void CPlugins::HandleLoadOnStartFlag(HWND parent)
{
    CALL_STACK_MESSAGE1("CPlugins::HandleLoadOnStartFlag()");

    LoadInfoBase |= LOADINFO_LOADONSTART;

    int toLoadCount = 0;
    for (int i = 0; i < Data.Count; ++i)
    {
        if (!Data[i]->GetLoaded() && Data[i]->LoadOnStart)
            ++toLoadCount;
    }

    CWaitWindow startupProgress(
        parent, IDS_STARTUP_LOADINGPLUGINS, FALSE, ooStatic, TRUE);
    CStartupProgressService progressService(&startupProgress);
    CSalamanderGeneral startupRegistry;
    BOOL serviceRegistered = FALSE;
    HWND progressParent = parent;
    HWND oldPluginMsgBoxParent = PluginMsgBoxParent;
    HCURSOR oldCursor = NULL;
    if (toLoadCount > 0)
    {
        const char* firstPlugin = NULL;
        for (int i = 0; i < Data.Count; ++i)
        {
            if (!Data[i]->GetLoaded() && Data[i]->LoadOnStart)
            {
                firstPlugin = Data[i]->DLLName;
                break;
            }
        }
        startupProgress.SetProgressMax(100);
        progressService.ReportStartupProgress(
            ssppLoadingPlugins, firstPlugin, 0, toLoadCount);
        if (startupProgress.Create() != NULL)
        {
            progressParent = startupProgress.HWindow;
            EnableWindow(parent, FALSE);
            PluginMsgBoxParent = progressParent;
            oldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
            serviceRegistered = startupRegistry.RegisterService(
                SALAMANDER_SERVICE_STARTUP_PROGRESS,
                SALAMANDER_STARTUP_PROGRESS_VERSION_1_0,
                &progressService, "Open Samandarin");
        }
    }

    // Salamatrix can already be loaded while panel paths are restored, before
    // the temporary startup-progress service exists. Explicitly start the
    // provider batch so every runtime registration below is coalesced even in
    // that case.
    Event(PLUGINEVENT_STARTUPBATCHBEGIN, 0);

    // load all plugins with the load-on-start flag...
    int loaded = 0;
    for (int i = 0; i < Data.Count; i++)
    {
        if (!Data[i]->GetLoaded() && Data[i]->LoadOnStart)
        {
            if (startupProgress.HWindow != NULL)
                progressService.ReportStartupProgress(
                    ssppLoadingPlugins, Data[i]->DLLName,
                    loaded + 1, toLoadCount);
            Data[i]->InitDLL(progressParent, TRUE);
            ++loaded;
            if (startupProgress.HWindow != NULL)
                UpdateWindow(MainWindow->HWindow);
        }
    }

    LoadInfoBase &= ~LOADINFO_LOADONSTART;

    // Some service providers can be initialized before their Salamatrix
    // broker. Give all already loaded plug-ins one deterministic retry point
    // after the complete load-on-start pass.
    Event(PLUGINEVENT_STARTUPCOMPLETE, 0);
    // Provider retry callbacks above may themselves request expensive broker
    // refreshes. Let brokers flush that coalesced work only after every plug-in
    // has observed STARTUPCOMPLETE, independent of plug-in enumeration order.
    Event(PLUGINEVENT_STARTUPBATCHCOMPLETE, 0);

    if (startupProgress.HWindow != NULL)
    {
        progressService.ReportStartupProgress(
            ssppFinishingStartup, NULL, 1, 1);
        if (serviceRegistered)
            startupRegistry.UnregisterService(
                SALAMANDER_SERVICE_STARTUP_PROGRESS, &progressService);
        PluginMsgBoxParent = oldPluginMsgBoxParent;
        EnableWindow(parent, TRUE);
        DestroyWindow(startupProgress.HWindow);
        SetCursor(oldCursor);
    }
}

void CPlugins::GetCmdAndUnloadMarkedPlugins(HWND parent, int* cmd, CPluginData** data)
{
    CALL_STACK_MESSAGE1("CPlugins::GetCmdAndUnloadMarkedPlugins(, ,)");

    // rebuild the menu and unload all plugins that requested it...
    BeginStopRefresh();
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->ShouldRebuildMenu)
        {
            p->ShouldRebuildMenu = FALSE;
            if (p->GetLoaded()) // if the user manually unloaded the plugin in the meantime, discard the rebuild request
            {
                if (p->SupportDynMenuExt)
                {
                    p->BuildMenu(parent, TRUE);
                    p->ReleasePluginDynMenuIcons(); // nobody needs this object (everything will be retrieved again when the menu shows next time)
                }
                else
                    TRACE_I("CSalamanderGeneral::GetCmdAndUnloadMarkedPlugins(): call ignored because plugin has not dynamic menu (see FUNCTION_DYNAMICMENUEXT)");
            }
        }
        if (p->ShouldUnload && (p->Commands.Count == 0 || p->Commands[0] == -1)) // no commands requested or an error occurred
        {
            p->ShouldUnload = FALSE;
            if (p->GetLoaded())
                p->Unload(parent, FALSE); // save-config without asking + unload
        }
    }
    EndStopRefresh();

    // find the first Salamander/menu command requested by plugins
    *cmd = -1;    // -1 == "not found"
    *data = NULL; // NULL == "not found"
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->Commands.Count > 0)
        {
            if (!p->Commands.IsGood())
                p->Commands.ResetState(); // ensure selection is possible (Add() isn't checked)
            *cmd = p->Commands[0];        // the first command in queue
            p->Commands.Delete(0);        // remove this command from the queue
            if (!p->Commands.IsGood())
            {
                p->Commands.ResetState();
                p->Commands[0] = -1; // prevent an infinite loop in case of an error when removing the command
            }
            *data = p;
            break; // let the command execute
        }
    }
}

void CPlugins::OpenPackOrUnpackDlgForMarkedPlugins(CPluginData** data, int* pluginIndex)
{
    CALL_STACK_MESSAGE1("CPlugins::OpenPackOrUnpackDlgForMarkedPlugins()");

    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->OpenPackDlg || p->OpenUnpackDlg)
        {
            *pluginIndex = i;
            *data = p;
            return;
        }
    }
    *pluginIndex = -1;
    *data = NULL; // not found
}

void CPlugins::RemoveNoLongerExistingPlugins(BOOL canDelPluginRegKey, BOOL loadAllPlugins,
                                             char* notLoadedPluginNames, int notLoadedPluginNamesSize,
                                             int maxNotLoadedPluginNames, int* numOfSkippedNotLoadedPluginNames,
                                             HWND parent)
{
    static char buf[SAL_MAX_PATH + 20];
    GetModuleFileName(HInstance, buf, SAL_MAX_PATH);
    char* s = strrchr(buf, '\\');
    if (s != NULL)
    {
        strcpy(s + 1, "plugins\\");
        s = s + strlen(s);
    }
    else
    {
        TRACE_E("Unexpected situation in CPlugins::RemoveNoLongerExistingPlugins().");
        return; // should not happen
    }

    if (notLoadedPluginNames != NULL && notLoadedPluginNamesSize > 0)
        *notLoadedPluginNames = 0;
    if (numOfSkippedNotLoadedPluginNames != NULL)
        *numOfSkippedNotLoadedPluginNames = 0;

    CWaitWindow analysing(parent, 0, FALSE, ooStatic, TRUE);
    char textProgress[1000];
    if (loadAllPlugins)
    {
        _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), LoadStr(IDS_AUTOINSTALLPLUGINS_INIT));
        analysing.SetText(textProgress);
        analysing.Create();
    }

    // uninstall plugins that no longer have a .spl file (they are no longer supported)
    int numOfNotLoaded = 0;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        if (!Data[i]->GetLoaded() // applies only to unloaded plugins
#ifdef _WIN64                     // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
            && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
        )
        {
            char* fullName = Data[i]->DLLName;
            if ((*fullName != '\\' || *(fullName + 1) != '\\') && // not UNC
                (*fullName == 0 || *(fullName + 1) != ':'))       // not "c:" -> path relative to the plugins subdirectory
            {
                strcpy(s, fullName);
                fullName = buf;
            }

            DWORD attr = SalGetFileAttributes(fullName);
            DWORD err = GetLastError();
            if (attr == INVALID_FILE_ATTRIBUTES &&
                (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND || err == ERROR_BAD_PATHNAME))
            {
                char pluginName[MAX_PATH];
                pluginName[0] = 0;
                if (notLoadedPluginNames != NULL && Data[i]->RegKeyName != NULL && Data[i]->RegKeyName[0] != 0 &&
                    _stricmp(Data[i]->DLLName, "fsearch\\fsearch.spl") != 0 && // we want to suppress FSearch (no need to alert that it’s missing)
                    _stricmp(Data[i]->DLLName, "eroiica\\eroiica.spl") != 0 && // we want to suppress Eroiica (no need to alert that it’s missing)
                    _stricmp(Data[i]->DLLName, "unace\\unace.spl") != 0 &&     // we want to suppress UnACE (no need to alert that it’s missing)
                    _stricmp(Data[i]->DLLName, "diskcopy\\diskcopy.spl") != 0) // we want to suppress DiskCopy (no need to alert that it’s missing)
                {
                    lstrcpyn(pluginName, Data[i]->Name, MAX_PATH); // if it has a registry key, store its name
                }
                if (Remove(parent, i, canDelPluginRegKey))
                {
                    i--;
                    if (pluginName[0] != 0)
                    {
                        numOfNotLoaded++;
                        if (numOfNotLoaded <= maxNotLoadedPluginNames &&
                            (int)strlen(notLoadedPluginNames) + 2 /*", "*/ + (int)strlen(pluginName) + 1 /*null*/ <= notLoadedPluginNamesSize)
                        {
                            if (*notLoadedPluginNames != 0)
                                strcat(notLoadedPluginNames, ", ");
                            strcat(notLoadedPluginNames, pluginName);
                        }
                        else
                        {
                            if (numOfSkippedNotLoadedPluginNames != NULL)
                                (*numOfSkippedNotLoadedPluginNames)++;
                        }
                    }
                }
            }
        }
    }

    if (loadAllPlugins) // load all plugins; we care which ones fail to load (their configuration won't transfer from the old version)
    {
        LoadInfoBase |= LOADINFO_NEWSALAMANDERVER;

        // for progress compute the number of plugins that will be loaded
        int toLoadCount = GetNumOfPluginsToLoad();
        analysing.SetProgressMax(toLoadCount);

        int progress = 0;
        for (i = 0; i < Data.Count; i++)
        {
            if (!Data[i]->GetLoaded()
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
                && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
            )
            {
                _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), Data[i]->DLLName);
                analysing.SetText(textProgress);

                if (!Data[i]->InitDLL(parent, TRUE, FALSE)) // suppress the excessive repeated blinking of the cursor
                {
                    if (notLoadedPluginNames != NULL && Data[i]->RegKeyName != NULL && Data[i]->RegKeyName[0] != 0)
                    { // if it has a registry key, store its name
                        numOfNotLoaded++;
                        if (numOfNotLoaded <= maxNotLoadedPluginNames &&
                            (int)strlen(notLoadedPluginNames) + 2 /*", "*/ + (int)strlen(Data[i]->Name) + 1 /*null*/ <= notLoadedPluginNamesSize)
                        {
                            if (*notLoadedPluginNames != 0)
                                strcat(notLoadedPluginNames, ", ");
                            strcat(notLoadedPluginNames, Data[i]->Name);
                        }
                        else
                        {
                            if (numOfSkippedNotLoadedPluginNames != NULL)
                                (*numOfSkippedNotLoadedPluginNames)++;
                        }
                    }
                }

                UpdateWindow(MainWindow->HWindow); // let windows redraw after message boxes
                analysing.SetProgressPos(++progress);
            }
        }

        LoadInfoBase &= ~LOADINFO_NEWSALAMANDERVER;

        DestroyWindow(analysing.HWindow);
    }
}

void CPlugins::AutoInstallStdPluginsDir(HWND parent)
{
    CALL_STACK_MESSAGE1("CPlugins::AutoInstallStdPluginsDir()");
    CollapseDuplicateExtensionRuntimes(parent);

    // obtain the "plugins" directory
    static char buf[SAL_MAX_PATH + 20];
    GetModuleFileName(HInstance, buf, SAL_MAX_PATH);
    char* s = strrchr(buf, '\\');
    if (s != NULL)
    {
        strcpy(s + 1, "plugins");
        s = s + strlen(s);
    }
    else
    {
        TRACE_E("Unexpected situation in CPlugins::AutoInstallStdPluginsDir().");
        return; // should not happen
    }

    CWaitWindow analysing(parent, 0, FALSE, ooStatic, TRUE);
    char textProgress[1000];
    _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), LoadStr(IDS_AUTOINSTALLPLUGINS_INIT));
    analysing.SetText(textProgress);
    analysing.Create();

    // first uninstall plugins that no longer have a .spl file (are no longer supported)
    RemoveNoLongerExistingPlugins(FALSE); // we must not delete the plugin key from the registry when importing from a previous Salamander version

    LoadInfoBase |= LOADINFO_NEWSALAMANDERVER;

    // search for *.spl in the "plugins" directory and its subdirectories
    TIndirectArray<char> foundFiles(10, 10);
    WIN32_FIND_DATA data;
    SearchForSPLs(buf, s, foundFiles, data);

    // for progress compute the number of existing plugins that will be loaded later
    int toLoadCount = GetNumOfPluginsToLoad();

    // set the total progress
    analysing.SetProgressMax((foundFiles.IsGood() ? foundFiles.Count : 0) + toLoadCount);
    int progress = 0;

    if (foundFiles.IsGood())
    {
        *s = 0; // correct the path in buf
        char pluginName[MAX_PATH];
        for (int i = 0; i < foundFiles.Count; i++)
        {
            char* file = foundFiles[i];
            if (StrNICmp(file, buf, (int)strlen(buf)) == 0 && file[strlen(buf)] == '\\')
            {
                memmove(pluginName, file + strlen(buf) + 1, strlen(file) - strlen(buf) + 1 - 1);
            }
            else
                strcpy(pluginName, file);
            int index;
            if (!Plugins.FindDLL(pluginName, index) && !IsStrayExtensionRuntimeModule(pluginName)
#ifdef _WIN64                                            // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
                && !IsPluginUnsupportedOnX64(pluginName) // only a problem in internal debug version (an incomplete plugin compiles even though it's not released to the public)
#endif                                                   // _WIN64
            )
            {
                _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), pluginName);
                analysing.SetText(textProgress);

                if (Plugins.AddPlugin(parent, pluginName)) // whatever we add, will already be loaded (loading verifies it is a plugin)
                {
                    CPluginData* p = Plugins.Get(Plugins.GetCount() - 1);
                    if (StrICmp(p->DLLName, "nethood\\nethood.spl") == 0)
                    {
                        int index2 = AddPluginToOrder(p->DLLName, TRUE);
                        Plugins.ChangePluginsOrder(index2, 0);
                    }
                }
            }
            analysing.SetProgressPos(++progress);
        }
    }
    else
        foundFiles.ResetState();

    // load all plugins so they can restore their data in Salamander...
    for (int i = 0; i < Data.Count; i++)
    {
        if (!Data[i]->GetLoaded()
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
            && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
        )
        {
            _snprintf_s(textProgress, _TRUNCATE, "%s\n%s", LoadStr(IDS_AUTOINSTALLPLUGINS), Data[i]->DLLName);
            analysing.SetText(textProgress);

            Data[i]->InitDLL(parent, TRUE, FALSE); // suppress the excessive repeated blinking of the cursor

            UpdateWindow(MainWindow->HWindow); // redraw windows after message boxes
            analysing.SetProgressPos(++progress);
        }
    }

    LoadInfoBase &= ~LOADINFO_NEWSALAMANDERVER;

    DestroyWindow(analysing.HWindow);
}

BOOL CPlugins::EnumInstalledModules(int* index, char* module, char* version)
{
    CALL_STACK_MESSAGE1("CPlugins::EnumInstalledModules()");
    if (*index == 0)
    {
        // obtain the full name of salamand.exe
        GetModuleFileName(HInstance, module, MAX_PATH);
        // obtain the version
        const char* s = SALAMANDER_TEXT_VERSION;
        while (*s != 0 && (*s < '0' || *s > '9'))
            s++;
        strcpy(version, s);
        (*index)++;
        return TRUE;
    }
    else
    {
        if (*index > 0 && *index - 1 < Data.Count)
        {
            CPluginData* data = Data[*index - 1];
            // obtain the full name of the DLL
            char* s = data->DLLName;
            if ((*s != '\\' || *(s + 1) != '\\') && // not UNC
                (*s == 0 || *(s + 1) != ':'))       // not "c:" -> relative path to packers
            {
                GetModuleFileName(HInstance, module, MAX_PATH);
                s = strrchr(module, '\\') + 1;
                strcpy(s, "plugins\\");
                strcat(s, data->DLLName);
            }
            else
                strcpy(module, s);
            // obtain the version
            strcpy(version, data->Version);
            (*index)++;
            return TRUE;
        }
    }
    return FALSE;
}

void CPlugins::Event(int event, DWORD param)
{
    CALL_STACK_MESSAGE2("CPlugins::Event(%d,)", event);
    int i;
    for (i = 0; i < Data.Count; i++)
        Data[i]->Event(event, param);
}

void CPlugins::AcceptChangeOnPathNotification(const char* path, BOOL includingSubdirs)
{
    CALL_STACK_MESSAGE3("CPlugins::AcceptChangeOnPathNotification(%s, %d)", path, includingSubdirs);
    int i;
    for (i = 0; i < Data.Count; i++)
        Data[i]->AcceptChangeOnPathNotification(path, includingSubdirs);
}

BOOL CPlugins::FindHotKey(WORD hotKey, BOOL ignoreSkillLevels, const CPluginData* ignorePlugin, int* pluginIndex, int* menuItemIndex)
{
    CALL_STACK_MESSAGE3("CPlugins::FindHotKey(%u, %d, , )", hotKey, ignoreSkillLevels);
    if (hotKey == 0)
        return FALSE;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p != ignorePlugin && p->MenuItems.Count > 0) // has some items
        {
            int j;
            for (j = 0; j < p->MenuItems.Count; j++)
            {
                // do we respect SkillLevel reduction?
                if (ignoreSkillLevels || (p->MenuItems[j]->SkillLevel & CfgSkillLevelToMenu(Configuration.SkillLevel)))
                {
                    if (HOTKEY_GET(p->MenuItems[j]->HotKey) == hotKey)
                    {
                        *pluginIndex = i;
                        *menuItemIndex = j;
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

void CPlugins::RemoveHotKey(WORD hotKey, const CPluginData* ignorePlugin)
{
    CALL_STACK_MESSAGE2("CPlugins::RemoveHotKey(%u, )", hotKey);
    if (hotKey == 0)
        return;
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p != ignorePlugin && p->MenuItems.Count > 0) // has some items
        {
            int j;
            for (j = 0; j < p->MenuItems.Count; j++)
            {
                if (HOTKEY_GET(p->MenuItems[j]->HotKey) == hotKey)
                {
                    p->MenuItems[j]->HotKey = (p->MenuItems[j]->HotKey & ~HOTKEY_MASK) | HOTKEY_DIRTY; // do not let Connect() override this change
                }
            }
        }
    }
}

// bit 24: Specifies whether the key is an extended key, such as the right-hand ALT and CTRL keys that
// appear on an enhanced 101- or 102-key keyboard. The value is 1 if it is an extended key; otherwise, it is 0.
#define F_EXT 0x01000000

BOOL CPlugins::QueryHotKey(WPARAM wParam, LPARAM lParam, int* pluginIndex, int* menuItemIndex)
{
    CALL_STACK_MESSAGE3("CPlugins::QueryHotKey(0x%IX, 0x%IX, , )", wParam, lParam);
    BYTE vk = UpperCase[(BYTE)wParam]; // we should be case-insensitive; the user might accidentally have caps lock on and the hotkey edit line always treats the key as uppercase
    if (vk == 0)
        return FALSE; // hotkeys with vk == 0 are disabled for plugins
    BOOL controlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    BOOL shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    BOOL altPressed = (GetKeyState(VK_MENU) & 0x8000) != 0;
    BYTE mods = 0;
    if (controlPressed)
        mods |= HOTKEYF_CONTROL;
    if (shiftPressed)
        mods |= HOTKEYF_SHIFT;
    if (altPressed)
        mods |= HOTKEYF_ALT;
    if (lParam & F_EXT)
        mods |= HOTKEYF_EXT;
    WORD hotKey = (WORD)((WORD)vk | (WORD)mods << 8);

    return FindHotKey(hotKey, FALSE, NULL, pluginIndex, menuItemIndex);
}

BOOL CPlugins::HandleKeyDown(WPARAM wParam, LPARAM lParam, CFilesWindow* activePanel, HWND hParent)
{
    CALL_STACK_MESSAGE3("CPlugins::HandleKeyDown(0x%IX, 0x%IX, , )", wParam, lParam);

    int pluginIndex;
    int menuItemIndex;
    if (QueryHotKey(wParam, lParam, &pluginIndex, &menuItemIndex))
    {
        // we found a command with our hotkey

        // we do not want WM_SYSCHAR to reach the menu opened for example by Automation on Alt+Shift+A
        // because it would trigger command bound to 'A' -- so I pump the message queue
        // note: originally I thought the solution would be to call HandleKeyDown() from WM_CHAR and WM_SYSCHAR,
        // but for combinations like Ctrl+Shift+Alt+letter neither WM_CHAR nor WM_SYSCHAR arrive,
        // therefore WM_KEYDOWN and WM_SYSKEYDOWN must be used, which then subsequently send WM_CHAR and WM_SYSCHAR
        MSG msg;
        PeekMessage(&msg, hParent, WM_SYSCHAR, WM_SYSCHAR, PM_REMOVE);
        PeekMessage(&msg, hParent, WM_CHAR, WM_CHAR, PM_REMOVE);

        // lower the thread priority to "normal" so the operation doesn't burden the machine too much
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

        if (ExecuteCommand(pluginIndex, menuItemIndex, activePanel, hParent))
        {
            activePanel->SetSel(FALSE, -1, TRUE);                        // explicit redraw
            PostMessage(activePanel->HWindow, WM_USER_SELCHANGED, 0, 0); // sel-change notify
        }

        // raise thread priority again, the operation has finished
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

        // refreshing the content of non-automatic panels is up to the plugins

        UpdateWindow(hParent);

        return TRUE;
    }
    return FALSE;
}

void CPlugins::SetLastPlgCmd(const char* dllName, int id)
{
    CALL_STACK_MESSAGE3("CPlugins::SetLastPlgCmd(%s, %d)", dllName, id);
    if (LastPlgCmdPlugin != NULL)
        free(LastPlgCmdPlugin);
    LastPlgCmdPlugin = DupStr(dllName); // if allocation fails, LastPlgCmdPlugin will be NULL and the menu will show the default item
    LastPlgCmdID = id;
}

int CPlugins::GetPluginSaveCount()
{
    CALL_STACK_MESSAGE1("CPlugins::GetPluginSaveCount()");
    int loadedCount = 0;
    if (::Configuration.AutoSave)
    {
        int i;
        for (i = 0; i < Data.Count; i++)
            if (Data[i]->GetLoaded() && Data[i]->SupportLoadSave)
                loadedCount++;
    }
    return loadedCount;
}

void CPlugins::ClearLastSLGNames()
{
    int i;
    for (i = 0; i < Data.Count; i++)
        if (Data[i]->LastSLGName != NULL)
        {
            free(Data[i]->LastSLGName);
            Data[i]->LastSLGName = NULL;
        }
}

BOOL CPlugins::GetFirstNethoodPluginFSName(char* fsName, CPluginData** nethoodPlugin)
{
    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->PluginIsNethood && p->SupportFS && p->FSNames.Count > 0)
        {
            if (fsName != NULL)
                lstrcpyn(fsName, p->FSNames[0], MAX_PATH);
            if (nethoodPlugin != NULL)
                *nethoodPlugin = p;
            return TRUE;
        }
    }
    return FALSE;
}

// *********************************************************************************************

void CPlugins::PasswordManagerEvent(HWND parent, int event)
{
    CALL_STACK_MESSAGE2("CPlugins::PasswordManagerEvent(, %d)", event);

    int i;
    for (i = 0; i < Data.Count; i++)
    {
        CPluginData* p = Data[i];
        if (p->PluginUsesPasswordManager &&
            p->InitDLL(parent, FALSE, TRUE, FALSE))
        {
            p->PasswordManagerEvent(parent, event);
        }
    }
}

int CPlugins::GetNumOfPluginsToLoad()
{
    int toLoadCount = 0;
    for (int i = 0; i < Data.Count; i++)
    {
        if (!Data[i]->GetLoaded()
#ifdef _WIN64 // FIXME_X64_WINSCP - this will likely need a different approach... (ignoring missing WinSCP in the 64-bit Salamander)
            && !IsPluginUnsupportedOnX64(Data[i]->DLLName)
#endif // _WIN64
        )
        {
            toLoadCount++;
        }
    }
    return toLoadCount;
}

void CPlugins::ReleasePluginDynMenuIcons()
{
    int i;
    for (i = 0; i < Data.Count; i++)
        Data[i]->ReleasePluginDynMenuIcons();
}

#ifdef _DEBUG
#undef memcpy
void* _sal_safe_memcpy(void* dest, const void* src, size_t count)
{
    if ((char*)dest + count > src && (char*)src + count > dest)
    {
        TRACE_E("_sal_safe_memcpy: source and destination of memcpy overlap!");
    }
    return memcpy(dest, src, count);
}
#endif // _DEBUG

// WARNING: _sal_safe_memcpy must be placed at the end of the module!!!
