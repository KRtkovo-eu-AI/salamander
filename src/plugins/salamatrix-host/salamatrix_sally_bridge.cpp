// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Keep unread host columns and terminate plugin column text. | Opening the Salamatrix FS panel flushed empty GetText callbacks and converted unterminated UTF-8 transfer text. | | Grok 4.7 |
// | 2026-12-24 | Cache Sally host interfaces during PluginEntry. | The host entry object lives only for that call, so later GetMainWindowHWND must not dereference it. | | Grok 4.7 |
// | 2026-12-24 | Implement the Sally host bridge. | Compat sources call a C API that converts Samandarin char* requests into Sally wide SDK calls. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

#include <string>
#include <vector>

namespace
{
void* g_sallyEntry = NULL;
CSalamanderGeneralAbstract* g_sallyGeneral = NULL;
CSalamanderGUIAbstract* g_sallyGUI = NULL;
HWND g_sallyParentWindow = NULL;
int g_sallyVersion = 0;
DWORD g_sallyLoadInformation = 0;
WORD g_sallyLanguageID = 0x409;
void* g_compatPlugin = NULL;
void* g_currentRegistry = NULL;
void* g_currentConnect = NULL;
void* g_currentBuildMenu = NULL;
void* g_boundView = NULL;
const void** g_transferFile = NULL;
int* g_transferIsDir = NULL;
char* g_transferBuffer = NULL;
int* g_transferLen = NULL;
DWORD* g_transferRowData = NULL;
DWORD* g_transferCustomData = NULL;
const CFileData** g_sallyTransferFile = NULL;
int* g_sallyTransferIsDir = NULL;
wchar_t* g_sallyTransferBuffer = NULL;
int* g_sallyTransferLen = NULL;
DWORD* g_sallyTransferRowData = NULL;
CPluginDataInterfaceAbstract** g_sallyTransferPluginData = NULL;
DWORD* g_sallyTransferCustomData = NULL;
thread_local std::wstring g_wideScratch;
thread_local std::string g_utf8Scratch;
enum { SALAMATRIX_MAX_COLUMN_CALLBACKS = 64 };
FColumnGetText g_pluginColumnText[SALAMATRIX_MAX_COLUMN_CALLBACKS];
FGetPluginIconIndex g_pluginIconCallback = NULL;
int g_activeColumnCallback = -1;

CSalamanderPluginEntryAbstract* Entry()
{
    return static_cast<CSalamanderPluginEntryAbstract*>(g_sallyEntry);
}

CSalamanderGeneralAbstract* General()
{
    return g_sallyGeneral;
}

CSalamanderGUIAbstract* GUI()
{
    return g_sallyGUI;
}

CSalamanderRegistryAbstract* Registry()
{
    return static_cast<CSalamanderRegistryAbstract*>(g_currentRegistry);
}

CSalamanderConnectAbstract* Connect()
{
    return static_cast<CSalamanderConnectAbstract*>(g_currentConnect);
}

const wchar_t* Wide(const char* utf8)
{
    if (utf8 == NULL)
        return NULL;
    g_wideScratch.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    SalamatrixUtf8ToWide(utf8, &g_wideScratch[0], SALAMATRIX_HOST_PATH_CHARS);
    return g_wideScratch.c_str();
}

std::wstring WideCopy(const char* utf8)
{
    std::wstring out;
    if (utf8 == NULL)
        return out;
    out.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    int n = SalamatrixUtf8ToWide(utf8, &out[0], SALAMATRIX_HOST_PATH_CHARS);
    out.resize(n > 0 ? static_cast<size_t>(n) : 0);
    return out;
}

void FillBridge(const CFileData* file, SalamatrixBridgeFile* bridge)
{
    memset(bridge, 0, sizeof(*bridge));
    if (file == NULL)
        return;
    bridge->NameW = file->Name;
    bridge->NameUtf8 = NULL;
    bridge->DosNameUtf8 = NULL;
    bridge->NameLen = file->NameLen;
    bridge->Hidden = file->Hidden;
    bridge->IsLink = file->IsLink;
    bridge->IsOffline = file->IsOffline;
    bridge->IconOverlayIndex = file->IconOverlayIndex;
    bridge->Attr = file->Attr;
    bridge->LastWrite = file->LastWrite;
    bridge->Size = file->Size.Value;
    bridge->PluginData = file->PluginData;
}

wchar_t* DupWide(const wchar_t* text)
{
    CSalamanderGeneralAbstract* general = General();
    return general != NULL ? general->DupStr(text != NULL ? text : L"") : NULL;
}

void FillSallyFile(CFileData& file, const SalamatrixBridgeFile& bridge)
{
    memset(&file, 0, sizeof(file));
    std::wstring name = bridge.NameW != NULL ? std::wstring(bridge.NameW) : WideCopy(bridge.NameUtf8);
    file.Name = DupWide(name.c_str());
    file.NameLen = file.Name != NULL ? static_cast<DWORD>(wcslen(file.Name)) : 0;
    file.Ext = file.Name;
    if (file.Name != NULL)
    {
        wchar_t* dot = wcsrchr(file.Name, L'.');
        file.Ext = dot != NULL ? dot : file.Name + file.NameLen;
    }
    if (bridge.DosNameUtf8 != NULL)
        file.DosName = DupWide(WideCopy(bridge.DosNameUtf8).c_str());
    file.Attr = bridge.Attr;
    file.LastWrite = bridge.LastWrite;
    file.Size.Value = bridge.Size;
    file.PluginData = bridge.PluginData;
    file.Hidden = bridge.Hidden;
    file.IsLink = bridge.IsLink;
    file.IsOffline = bridge.IsOffline;
    file.IconOverlayIndex = bridge.IconOverlayIndex;
}

void FreeSallyFile(CFileData& file)
{
    CSalamanderGeneralAbstract* general = General();
    if (general == NULL)
        return;
    if (file.Name != NULL)
        general->Free(file.Name);
    if (file.DosName != NULL)
        general->Free(file.DosName);
}

BOOL AssignBuffer(CSalamanderStringBuffer* buffer, const wchar_t* text)
{
    if (buffer == NULL)
        return FALSE;
    const wchar_t* value = text != NULL ? text : L"";
    DWORD length = static_cast<DWORD>(wcslen(value));
    if (buffer->Reserve != NULL && !buffer->Reserve(buffer, length + 1))
        return FALSE;
    if (buffer->Data == NULL || buffer->Capacity <= length)
        return FALSE;
    memcpy(buffer->Data, value, (length + 1) * sizeof(wchar_t));
    buffer->Length = length;
    return TRUE;
}

class LocalStringBuffer
{
public:
    LocalStringBuffer()
    {
        memset(&Buffer, 0, sizeof(Buffer));
        Storage.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
        Buffer.Data = &Storage[0];
        Buffer.Capacity = SALAMATRIX_HOST_PATH_CHARS;
        Buffer.Length = 0;
        Buffer.Data[0] = 0;
        Buffer.Reserve = Reserve;
        Buffer.OwnerContext = this;
    }
    CSalamanderStringBuffer* Get() { return &Buffer; }
    const wchar_t* Text() const { return Buffer.Data != NULL ? Buffer.Data : L""; }

private:
    static BOOL WINAPI Reserve(CSalamanderStringBuffer* buffer, DWORD minimumCapacity)
    {
        LocalStringBuffer* self = static_cast<LocalStringBuffer*>(buffer->OwnerContext);
        if (self == NULL)
            return FALSE;
        if (minimumCapacity <= self->Buffer.Capacity)
            return TRUE;
        self->Storage.resize(minimumCapacity);
        self->Buffer.Data = &self->Storage[0];
        self->Buffer.Capacity = minimumCapacity;
        return TRUE;
    }
    CSalamanderStringBuffer Buffer;
    std::vector<wchar_t> Storage;
};
}

void SalamatrixHostSetSallyEntry(void* sallyEntry)
{
    // Sally constructs CSalamanderPluginEntry on the stack for SalamanderPluginEntry only.
    // Cache the interfaces that remain valid for the plugin lifetime, then drop the entry object.
    g_sallyEntry = sallyEntry;
    g_sallyGeneral = NULL;
    g_sallyGUI = NULL;
    g_sallyParentWindow = NULL;
    g_sallyVersion = 0;
    g_sallyLoadInformation = 0;
    g_sallyLanguageID = 0x409;
    CSalamanderPluginEntryAbstract* entry = Entry();
    if (entry == NULL)
        return;
    g_sallyGeneral = entry->GetSalamanderGeneral();
    g_sallyGUI = entry->GetSalamanderGUI();
    g_sallyParentWindow = entry->GetParentWindow();
    g_sallyVersion = entry->GetVersion();
    g_sallyLoadInformation = entry->GetLoadInformation();
    g_sallyLanguageID = entry->GetCurrentSalamanderLanguageID();
}
void SalamatrixHostDropSallyEntryObject(void) { g_sallyEntry = NULL; }
void* SalamatrixHostGetSallyEntry(void) { return g_sallyEntry; }
void* SalamatrixSallyGetGeneral(void) { return g_sallyGeneral; }
void SalamatrixHostSetCompatPlugin(void* plugin) { g_compatPlugin = plugin; }
void* SalamatrixHostGetCompatPlugin(void) { return g_compatPlugin; }

HINSTANCE SalamatrixSallyGetPluginModule(void)
{
    HMODULE module = NULL;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&SalamatrixSallyGetPluginModule), &module);
    return module;
}

int SalamatrixSallyGetVersion(void) { return g_sallyVersion; }
HWND SalamatrixSallyGetParentWindow(void) { return g_sallyParentWindow; }
DWORD SalamatrixSallyGetLoadInformation(void) { return g_sallyLoadInformation; }
WORD SalamatrixSallyGetLanguageID(void) { return g_sallyLanguageID; }

BOOL SalamatrixSallySetBasicPluginData(const char* pluginName, DWORD functions,
                                       const char* version, const char* copyright,
                                       const char* description, const char* regKeyName,
                                       const char* extensions, const char* fsName)
{
    if (Entry() == NULL)
        return FALSE;
    functions &= ~0x0200;
    functions |= 0x0010;
    return Entry()->SetBasicPluginData(WideCopy(pluginName).c_str(), functions,
                                       WideCopy(version).c_str(), WideCopy(copyright).c_str(),
                                       WideCopy(description).c_str(),
                                       regKeyName != NULL ? WideCopy(regKeyName).c_str() : NULL,
                                       extensions != NULL ? WideCopy(extensions).c_str() : NULL,
                                       fsName != NULL ? WideCopy(fsName).c_str() : NULL);
}

void SalamatrixSallySetPluginHomePageURL(const char* url)
{
    if (Entry() != NULL)
        Entry()->SetPluginHomePageURL(WideCopy(url).c_str());
}

BOOL SalamatrixSallyAddFSName(const char* fsName, int* newFSNameIndex)
{
    return Entry() != NULL ? Entry()->AddFSName(WideCopy(fsName).c_str(), newFSNameIndex) : FALSE;
}

HWND SalamatrixSallyGetMainWindowHWND(void) { return General() != NULL ? General()->GetMainWindowHWND() : NULL; }
HWND SalamatrixSallyGetMsgBoxParent(void) { return General() != NULL ? General()->GetMsgBoxParent() : NULL; }

int SalamatrixSallySalMessageBox(HWND parent, const char* text, const char* caption, UINT type)
{
    return General() != NULL ? General()->SalMessageBox(parent, WideCopy(text).c_str(), WideCopy(caption).c_str(), type) : 0;
}

void* SalamatrixSallyAlloc(int size) { return General() != NULL ? General()->Alloc(size) : NULL; }
void SalamatrixSallyFree(void* ptr) { if (General() != NULL) General()->Free(ptr); }
void* SalamatrixSallyRealloc(void* ptr, int size) { return General() != NULL ? General()->Realloc(ptr, size) : NULL; }

char* SalamatrixSallyDupStr(const char* str)
{
    if (str == NULL)
        return NULL;
    size_t len = strlen(str);
    char* copy = static_cast<char*>(SalamatrixSallyAlloc(static_cast<int>(len + 1)));
    if (copy == NULL)
        return NULL;
    memcpy(copy, str, len + 1);
    return copy;
}

BOOL SalamatrixSallyGetPanelPath(int panel, char* buffer, int bufferSize, int* type,
                                 char** archiveOrFS, BOOL convertFSPathToExternal)
{
    if (General() == NULL)
        return FALSE;
    LocalStringBuffer path;
    DWORD offset = 0;
    if (!General()->GetPanelPath(panel, path.Get(), type, &offset, convertFSPathToExternal))
        return FALSE;
    if (buffer != NULL && bufferSize > 0)
        SalamatrixWideToUtf8(path.Text(), buffer, bufferSize);
    if (archiveOrFS != NULL)
    {
        *archiveOrFS = NULL;
        if (buffer != NULL && offset > 0)
        {
            std::string utf8;
            utf8.resize(static_cast<size_t>(bufferSize > 0 ? bufferSize : SALAMATRIX_HOST_PATH_CHARS));
            SalamatrixWideToUtf8(path.Text(), &utf8[0], static_cast<int>(utf8.size()));
            if (offset < path.Get()->Length)
            {
                std::wstring tail = path.Text() + offset;
                static thread_local std::string archiveUtf8;
                archiveUtf8.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
                SalamatrixWideToUtf8(tail.c_str(), &archiveUtf8[0], SALAMATRIX_HOST_PATH_CHARS);
                *archiveOrFS = &archiveUtf8[0];
            }
        }
    }
    return TRUE;
}

void SalamatrixSallyGetPluginFSName(char* buf, int fsNameIndex)
{
    if (buf == NULL)
        return;
    buf[0] = 0;
    if (General() == NULL)
        return;
    LocalStringBuffer name;
    if (General()->GetPluginFSName(name.Get(), fsNameIndex))
        SalamatrixWideToUtf8(name.Text(), buf, MAX_PATH);
}

BOOL SalamatrixSallyGetPanelItem(int kind, int panel, int* index, BOOL* isDir,
                                 SalamatrixBridgeFile* file, void** sallyFile)
{
    if (General() == NULL || file == NULL)
        return FALSE;
    const CFileData* item = NULL;
    if (kind == SALAMATRIX_PANEL_ITEM_FOCUSED)
        item = General()->GetPanelFocusedItem(panel, isDir);
    else if (kind == SALAMATRIX_PANEL_ITEM_SELECTED)
        item = General()->GetPanelSelectedItem(panel, index, isDir);
    else
        item = General()->GetPanelItem(panel, index, isDir);
    if (item == NULL)
        return FALSE;
    FillBridge(item, file);
    if (sallyFile != NULL)
        *sallyFile = const_cast<CFileData*>(item);
    return TRUE;
}

int SalamatrixSallyGetSourcePanel(void) { return General() != NULL ? General()->GetSourcePanel() : 0; }
DWORD SalamatrixSallyGetIconLRFlags(void) { return General() != NULL ? General()->GetIconLRFlags() : LR_DEFAULTCOLOR; }

BOOL SalamatrixSallyLoadStr(HINSTANCE module, int resID, char* buffer, int bufferSize)
{
    if (General() == NULL || buffer == NULL || bufferSize <= 0)
        return FALSE;
    LocalStringBuffer text;
    if (!General()->LoadStr(module, resID, text.Get()))
        return FALSE;
    SalamatrixWideToUtf8(text.Text(), buffer, bufferSize);
    return TRUE;
}

BOOL SalamatrixSallyLoadStrW(HINSTANCE module, int resID, wchar_t* buffer, int bufferChars)
{
    if (General() == NULL || buffer == NULL || bufferChars <= 0)
        return FALSE;
    LocalStringBuffer text;
    if (!General()->LoadStr(module, resID, text.Get()))
        return FALSE;
    wcsncpy_s(buffer, static_cast<size_t>(bufferChars), text.Text(), _TRUNCATE);
    return TRUE;
}

BOOL SalamatrixSallyGetConfigParameter(int paramID, void* buffer, int bufferSize, int* type)
{
    if (paramID == 22)
    {
        if (buffer == NULL || bufferSize < static_cast<int>(sizeof(BOOL)))
            return FALSE;
        CSalamanderThemeInfo info;
        memset(&info, 0, sizeof(info));
        info.Size = sizeof(info);
        BOOL dark = FALSE;
        if (General() != NULL && General()->GetThemeInfo(&info))
            dark = info.UseDarkColors;
        *static_cast<BOOL*>(buffer) = dark;
        if (type != NULL)
            *type = 1;
        return TRUE;
    }
    return General() != NULL ? General()->GetConfigParameter(paramID, buffer, bufferSize, type) : FALSE;
}

COLORREF SalamatrixSallyGetCurrentColor(int color)
{
    return General() != NULL ? General()->GetCurrentColor(color) : GetSysColor(COLOR_WINDOWTEXT);
}

BOOL SalamatrixSallyGetSalamanderCommand(int salCmd, char* nameBuf, int nameBufSize, BOOL* enabled, int* type)
{
    if (General() == NULL)
        return FALSE;
    LocalStringBuffer name;
    if (!General()->GetSalamanderCommand(salCmd, nameBuf != NULL ? name.Get() : NULL, enabled, type))
        return FALSE;
    if (nameBuf != NULL && nameBufSize > 0)
        SalamatrixWideToUtf8(name.Text(), nameBuf, nameBufSize);
    return TRUE;
}

BOOL SalamatrixSallySetFlagLoadOnSalamanderStart(BOOL loadOnStart)
{
    return General() != NULL ? General()->SetFlagLoadOnSalamanderStart(loadOnStart) : FALSE;
}

BOOL SalamatrixSallyChangePanelPath(int panel, const char* path, int* failReason)
{
    return General() != NULL ? General()->ChangePanelPathToDisk(panel, WideCopy(path).c_str(), failReason) : FALSE;
}

BOOL SalamatrixSallyChangePanelPathToDisk(int panel, const char* path, int* failReason)
{
    return General() != NULL ? General()->ChangePanelPathToDisk(panel, WideCopy(path).c_str(), failReason) : FALSE;
}

BOOL SalamatrixSallyChangePanelPathToPluginFS(int panel, const char* fsName,
                                              const char* fsUserPart, int* failReason,
                                              int suggestedTopIndex, const char* suggestedFocusName,
                                              BOOL forceUpdate, BOOL convertPathToInternal)
{
    return General() != NULL ? General()->ChangePanelPathToPluginFS(
                                   panel, WideCopy(fsName).c_str(), WideCopy(fsUserPart).c_str(),
                                   failReason, suggestedTopIndex,
                                   suggestedFocusName != NULL ? WideCopy(suggestedFocusName).c_str() : NULL,
                                   forceUpdate, convertPathToInternal)
                             : FALSE;
}

BOOL SalamatrixSallyCloseDetachedFS(HWND parent, void* pluginFS)
{
    void* sallyFS = SalamatrixSallyLookupFS(pluginFS);
    return General() != NULL && sallyFS != NULL
               ? General()->CloseDetachedFS(parent, static_cast<CPluginFSInterfaceAbstract*>(sallyFS))
               : FALSE;
}

void SalamatrixSallyPostRefreshPanelFS(void* pluginFS, BOOL focusFirstNewItem)
{
    void* sallyFS = SalamatrixSallyLookupFS(pluginFS);
    if (General() != NULL && sallyFS != NULL)
        General()->PostRefreshPanelFS(static_cast<CPluginFSInterfaceAbstract*>(sallyFS), focusFirstNewItem);
}

void SalamatrixSallyPostPluginMenuChanged(void)
{
    if (General() != NULL)
        General()->PostPluginMenuChanged();
}

void SalamatrixSallyRefreshPanelPath(int panel, BOOL forceRefresh, BOOL focusFirstNewItem)
{
    if (General() != NULL)
        General()->RefreshPanelPath(panel, forceRefresh, focusFirstNewItem);
}

int SalamatrixSallyStartThrobber(int panel, const char* tooltip, int delay)
{
    return General() != NULL ? General()->StartThrobber(panel, tooltip != NULL ? WideCopy(tooltip).c_str() : NULL, delay) : 0;
}

BOOL SalamatrixSallyStopThrobber(int id)
{
    return General() != NULL ? General()->StopThrobber(id) : FALSE;
}

BOOL SalamatrixSallyAddPluginFSTimer(int timeout, void* pluginFS, DWORD param)
{
    void* sallyFS = SalamatrixSallyLookupFS(pluginFS);
    return General() != NULL && sallyFS != NULL
               ? General()->AddPluginFSTimer(timeout, static_cast<CPluginFSInterfaceAbstract*>(sallyFS), param)
               : FALSE;
}

BOOL SalamatrixSallyDuplicateAmpersands(char* buffer, int bufferSize)
{
    if (General() == NULL || buffer == NULL)
        return FALSE;
    LocalStringBuffer text;
    AssignBuffer(text.Get(), WideCopy(buffer).c_str());
    if (!General()->DuplicateAmpersands(text.Get()))
        return FALSE;
    SalamatrixWideToUtf8(text.Text(), buffer, bufferSize);
    return TRUE;
}

char* SalamatrixSallyPrintDiskSize(char* buffer, unsigned __int64 size, int printMode)
{
    if (buffer == NULL)
        return NULL;
    buffer[0] = 0;
    if (General() == NULL)
        return buffer;
    LocalStringBuffer text;
    CQuadWord value;
    value.Value = size;
    General()->PrintDiskSize(value, printMode, text.Get());
    SalamatrixWideToUtf8(text.Text(), buffer, 64);
    return buffer;
}

BOOL SalamatrixSallyCopyTextToClipboard(const char* text, int textLen, BOOL showEcho, HWND echoParent)
{
    UNREFERENCED_PARAMETER(textLen);
    return General() != NULL ? General()->CopyTextToClipboard(WideCopy(text).c_str(), -1, showEcho, echoParent) : FALSE;
}

BOOL SalamatrixSallyCopyTextToClipboardW(const wchar_t* text, int textLen, BOOL showEcho, HWND echoParent)
{
    return General() != NULL ? General()->CopyTextToClipboard(text, textLen, showEcho, echoParent) : FALSE;
}

BOOL SalamatrixSallySafeGetOpenFileName(void* params)
{
    return GetOpenFileNameA(static_cast<LPOPENFILENAMEA>(params));
}

BOOL SalamatrixSallySafeGetSaveFileName(void* params)
{
    return GetSaveFileNameA(static_cast<LPOPENFILENAMEA>(params));
}

BOOL SalamatrixSallyAgreeMask(const char* fileName, const char* mask, BOOL hasExtension)
{
    return General() != NULL ? General()->AgreeMask(WideCopy(fileName).c_str(), WideCopy(mask).c_str(), hasExtension) : FALSE;
}

BOOL SalamatrixSallyGetPanelSelection(int panel, int* selectedFiles, int* selectedDirs)
{
    return General() != NULL ? General()->GetPanelSelection(panel, selectedFiles, selectedDirs) : FALSE;
}

void SalamatrixSallySelectPanelItem(int panel, void* sallyFile, BOOL select)
{
    if (General() != NULL)
        General()->SelectPanelItem(panel, static_cast<const CFileData*>(sallyFile), select);
}

void SalamatrixSallySelectAllPanelItems(int panel, BOOL select, BOOL repaint)
{
    if (General() != NULL)
        General()->SelectAllPanelItems(panel, select, repaint);
}

void SalamatrixSallySetPanelFocusedItem(int panel, void* sallyFile, BOOL partVis)
{
    if (General() != NULL)
        General()->SetPanelFocusedItem(panel, static_cast<const CFileData*>(sallyFile), partVis);
}

void SalamatrixSallyRepaintChangedItems(int panel)
{
    if (General() != NULL)
        General()->RepaintChangedItems(panel);
}

void SalamatrixSallyPostSalamanderCommand(int command)
{
    if (General() != NULL)
        General()->PostSalamanderCommand(command);
}

void SalamatrixSallyPostChangeOnPathNotification(const char* path, BOOL includingSubdirs)
{
    if (General() != NULL)
        General()->PostChangeOnPathNotification(WideCopy(path).c_str(), includingSubdirs);
}

BOOL SalamatrixSallyFileExists(const char* fileName)
{
    return GetFileAttributesW(WideCopy(fileName).c_str()) != INVALID_FILE_ATTRIBUTES;
}

DWORD SalamatrixSallySalGetFileAttributes(const char* fileName)
{
    return GetFileAttributesW(WideCopy(fileName).c_str());
}

void SalamatrixSallyToLowerCase(char* str)
{
    if (str != NULL)
        CharLowerA(str);
}

void SalamatrixSallyToUpperCase(char* str)
{
    if (str != NULL)
        CharUpperA(str);
}

BOOL SalamatrixSallySalPathAppend(char* path, const char* name, int pathSize)
{
    if (path == NULL || name == NULL)
        return FALSE;
    size_t len = strlen(path);
    if (len > 0 && path[len - 1] != '\\' && path[len - 1] != '/')
    {
        if (static_cast<int>(len + 1) >= pathSize)
            return FALSE;
        path[len++] = '\\';
        path[len] = 0;
    }
    return strcat_s(path, static_cast<size_t>(pathSize), name) == 0;
}

const char* SalamatrixSallySalPathFindFileName(const char* path)
{
    if (path == NULL)
        return NULL;
    const char* slash = strrchr(path, '\\');
    const char* slash2 = strrchr(path, '/');
    if (slash2 != NULL && (slash == NULL || slash2 > slash))
        slash = slash2;
    return slash != NULL ? slash + 1 : path;
}

char* SalamatrixSallyGetErrorText(int err, char* buf, int bufSize)
{
    if (buf == NULL || bufSize <= 0)
        return buf;
    wchar_t wide[512];
    wide[0] = 0;
    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL,
                   static_cast<DWORD>(err), 0, wide, 512, NULL);
    SalamatrixWideToUtf8(wide, buf, bufSize);
    return buf;
}

void SalamatrixSallyMultiMonCenterWindow(HWND window, HWND byWnd, BOOL findTopWindow)
{
    UNREFERENCED_PARAMETER(findTopWindow);
    if (window == NULL)
        return;
    RECT wr, br;
    GetWindowRect(window, &wr);
    HWND base = byWnd != NULL ? byWnd : GetDesktopWindow();
    GetWindowRect(base, &br);
    int x = br.left + ((br.right - br.left) - (wr.right - wr.left)) / 2;
    int y = br.top + ((br.bottom - br.top) - (wr.bottom - wr.top)) / 2;
    SetWindowPos(window, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

void* SalamatrixSallyGetPanelPluginFS(int panel)
{
    return General() != NULL ? General()->GetPanelPluginFS(panel) : NULL;
}

void* SalamatrixSallyGetPanelPluginData(int panel)
{
    return General() != NULL ? General()->GetPanelPluginData(panel) : NULL;
}

BOOL SalamatrixSallyRefreshPanelPathQuery(int panel)
{
    if (General() == NULL)
        return FALSE;
    General()->RefreshPanelPath(panel, TRUE, FALSE);
    return TRUE;
}

void SalamatrixSallySetCurrentRegistry(void* sallyRegistry) { g_currentRegistry = sallyRegistry; }

BOOL SalamatrixSallyRegistryClearKey(HKEY key) { return Registry() != NULL ? Registry()->ClearKey(key) : FALSE; }
BOOL SalamatrixSallyRegistryCreateKey(HKEY key, const char* name, HKEY* createdKey)
{
    HKEY created = NULL;
    BOOL ok = Registry() != NULL ? Registry()->CreateKey(key, WideCopy(name).c_str(), created) : FALSE;
    if (createdKey != NULL)
        *createdKey = created;
    return ok;
}
BOOL SalamatrixSallyRegistryOpenKey(HKEY key, const char* name, HKEY* openedKey)
{
    HKEY opened = NULL;
    BOOL ok = Registry() != NULL ? Registry()->OpenKey(key, WideCopy(name).c_str(), opened) : FALSE;
    if (openedKey != NULL)
        *openedKey = opened;
    return ok;
}
void SalamatrixSallyRegistryCloseKey(HKEY key) { if (Registry() != NULL) Registry()->CloseKey(key); }
BOOL SalamatrixSallyRegistryDeleteKey(HKEY key, const char* name)
{
    return Registry() != NULL ? Registry()->DeleteKey(key, WideCopy(name).c_str()) : FALSE;
}
BOOL SalamatrixSallyRegistryGetValue(HKEY key, const char* name, DWORD type, void* buffer, DWORD bufferSize)
{
    if (Registry() == NULL)
        return FALSE;
    if (type == REG_SZ && buffer != NULL && bufferSize > 0)
    {
        std::vector<wchar_t> wide(bufferSize, 0);
        if (!Registry()->GetValue(key, WideCopy(name).c_str(), type, &wide[0],
                                  static_cast<DWORD>(wide.size() * sizeof(wchar_t))))
            return FALSE;
        SalamatrixWideToUtf8(&wide[0], static_cast<char*>(buffer), static_cast<int>(bufferSize));
        return TRUE;
    }
    return Registry()->GetValue(key, WideCopy(name).c_str(), type, buffer, bufferSize);
}
BOOL SalamatrixSallyRegistrySetValue(HKEY key, const char* name, DWORD type, const void* data, DWORD dataSize)
{
    if (Registry() == NULL)
        return FALSE;
    if (type == REG_SZ && data != NULL)
    {
        std::wstring wide = WideCopy(static_cast<const char*>(data));
        return Registry()->SetValue(key, WideCopy(name).c_str(), type, wide.c_str(),
                                    static_cast<DWORD>((wide.size() + 1) * sizeof(wchar_t)));
    }
    return Registry()->SetValue(key, WideCopy(name).c_str(), type, data, dataSize);
}
BOOL SalamatrixSallyRegistryDeleteValue(HKEY key, const char* name)
{
    return Registry() != NULL ? Registry()->DeleteValue(key, WideCopy(name).c_str()) : FALSE;
}
BOOL SalamatrixSallyRegistryGetSize(HKEY key, const char* name, DWORD type, DWORD* bufferSize)
{
    DWORD size = 0;
    BOOL ok = Registry() != NULL ? Registry()->GetSize(key, WideCopy(name).c_str(), type, size) : FALSE;
    if (bufferSize != NULL)
        *bufferSize = size;
    return ok;
}

void SalamatrixSallySetCurrentConnect(void* sallyConnect) { g_currentConnect = sallyConnect; }
void SalamatrixSallyConnectAddViewer(const char* masks, BOOL force)
{
    if (Connect() != NULL)
        Connect()->AddViewer(WideCopy(masks).c_str(), force);
}
void SalamatrixSallyConnectAddViewerWithLabel(const char* masks, BOOL force, const char* viewerLabel)
{
    if (Connect() != NULL)
        Connect()->AddViewer(WideCopy(masks).c_str(), force);
    UNREFERENCED_PARAMETER(viewerLabel);
}
void SalamatrixSallyConnectAddMenuItem(int iconIndex, const char* name, DWORD hotKey, int id,
                                       BOOL callGetState, DWORD stateOr, DWORD stateAnd, DWORD skillLevel)
{
    if (Connect() != NULL)
        Connect()->AddMenuItem(iconIndex, WideCopy(name).c_str(), hotKey, id, callGetState, stateOr, stateAnd, skillLevel);
}
void SalamatrixSallyConnectAddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState,
                                           DWORD stateOr, DWORD stateAnd, DWORD skillLevel)
{
    if (Connect() != NULL)
        Connect()->AddSubmenuStart(iconIndex, WideCopy(name).c_str(), id, callGetState, stateOr, stateAnd, skillLevel);
}
void SalamatrixSallyConnectAddSubmenuEnd(void) { if (Connect() != NULL) Connect()->AddSubmenuEnd(); }
void SalamatrixSallyConnectSetChangeDriveMenuItem(const char* title, int iconIndex)
{
    if (Connect() != NULL)
        Connect()->SetChangeDriveMenuItem(WideCopy(title).c_str(), iconIndex);
}
void SalamatrixSallyConnectSetPluginIcon(int iconIndex) { if (Connect() != NULL) Connect()->SetPluginIcon(iconIndex); }
void SalamatrixSallyConnectSetPluginMenuAndToolbarIcon(int iconIndex)
{
    if (Connect() != NULL)
        Connect()->SetPluginMenuAndToolbarIcon(iconIndex);
}
void SalamatrixSallyConnectSetIconListForGUI(void* iconList)
{
    if (Connect() != NULL)
        Connect()->SetIconListForGUI(static_cast<CGUIIconListAbstract*>(iconList));
}

void SalamatrixSallyDirectoryClear(void* sallyDirectory, void* pluginData)
{
    if (sallyDirectory != NULL)
        static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->Clear(
            static_cast<CPluginDataInterfaceAbstract*>(SalamatrixSallyWrapPluginData(pluginData)));
}
void SalamatrixSallyDirectorySetValidData(void* sallyDirectory, DWORD validData)
{
    if (sallyDirectory != NULL)
        static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->SetValidData(validData);
}
void SalamatrixSallyDirectorySetFlags(void* sallyDirectory, DWORD flags)
{
    if (sallyDirectory != NULL)
        static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->SetFlags(flags);
}
BOOL SalamatrixSallyDirectoryAddFile(void* sallyDirectory, const char* path,
                                     const SalamatrixBridgeFile* file, void* pluginData)
{
    if (sallyDirectory == NULL || file == NULL)
        return FALSE;
    CFileData sallyFile;
    FillSallyFile(sallyFile, *file);
    BOOL ok = static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->AddFile(
        path != NULL ? WideCopy(path).c_str() : NULL, sallyFile,
        static_cast<CPluginDataInterfaceAbstract*>(SalamatrixSallyWrapPluginData(pluginData)));
    if (!ok)
        FreeSallyFile(sallyFile);
    return ok;
}
BOOL SalamatrixSallyDirectoryAddDir(void* sallyDirectory, const char* path,
                                    const SalamatrixBridgeFile* file, void* pluginData)
{
    if (sallyDirectory == NULL || file == NULL)
        return FALSE;
    CFileData sallyFile;
    FillSallyFile(sallyFile, *file);
    BOOL ok = static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->AddDir(
        path != NULL ? WideCopy(path).c_str() : NULL, sallyFile,
        static_cast<CPluginDataInterfaceAbstract*>(SalamatrixSallyWrapPluginData(pluginData)));
    if (!ok)
        FreeSallyFile(sallyFile);
    return ok;
}
int SalamatrixSallyDirectoryGetFilesCount(void* sallyDirectory)
{
    return sallyDirectory != NULL ? static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->GetFilesCount() : 0;
}
int SalamatrixSallyDirectoryGetDirsCount(void* sallyDirectory)
{
    return sallyDirectory != NULL ? static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->GetDirsCount() : 0;
}
BOOL SalamatrixSallyDirectoryGetFile(void* sallyDirectory, int index, SalamatrixBridgeFile* file)
{
    if (sallyDirectory == NULL || file == NULL)
        return FALSE;
    const CFileData* item = static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->GetFile(index);
    if (item == NULL)
        return FALSE;
    FillBridge(item, file);
    return TRUE;
}
BOOL SalamatrixSallyDirectoryGetDir(void* sallyDirectory, int index, SalamatrixBridgeFile* file)
{
    if (sallyDirectory == NULL || file == NULL)
        return FALSE;
    const CFileData* item = static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->GetDir(index);
    if (item == NULL)
        return FALSE;
    FillBridge(item, file);
    return TRUE;
}
void SalamatrixSallyDirectorySetApproximateCount(void* sallyDirectory, int files, int dirs)
{
    if (sallyDirectory != NULL)
        static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory)->SetApproximateCount(files, dirs);
}

static void ConvertColumnToBridge(const CColumn& sally, SalamatrixBridgeColumn* column)
{
    memset(column, 0, sizeof(*column));
    SalamatrixWideToUtf8(sally.Name, column->Name, 30);
    SalamatrixWideToUtf8(sally.Description, column->Description, 100);
    column->GetText = reinterpret_cast<void*>(sally.GetText);
    column->CustomData = sally.CustomData;
    column->SupportSorting = sally.SupportSorting;
    column->LeftAlignment = sally.LeftAlignment;
    column->ID = sally.ID;
    column->Width = sally.Width;
    column->FixedWidth = sally.FixedWidth;
}

static void SyncTransferIn()
{
    if (g_sallyTransferFile != NULL && *g_sallyTransferFile != NULL)
    {
        SalamatrixCompatPrepareTransferFile((*g_sallyTransferFile)->Name,
                                            (*g_sallyTransferFile)->PluginData,
                                            (*g_sallyTransferFile)->Attr,
                                            (*g_sallyTransferFile)->Size.Value,
                                            &(*g_sallyTransferFile)->LastWrite);
        if (g_transferFile != NULL)
            *g_transferFile = SalamatrixCompatTransferFile();
    }
    if (g_transferIsDir != NULL && g_sallyTransferIsDir != NULL)
        *g_transferIsDir = *g_sallyTransferIsDir;
    if (g_transferCustomData != NULL && g_sallyTransferCustomData != NULL)
        *g_transferCustomData = *g_sallyTransferCustomData;
    if (g_transferRowData != NULL && g_sallyTransferRowData != NULL)
        *g_transferRowData = *g_sallyTransferRowData;
}

static void TerminateCompatTransferBuffer();

static void DispatchColumnText(int index)
{
    SyncTransferIn();
    if (g_transferLen != NULL)
        *g_transferLen = 0;
    if (index >= 0 && index < SALAMATRIX_MAX_COLUMN_CALLBACKS && g_pluginColumnText[index] != NULL)
        g_pluginColumnText[index]();
    TerminateCompatTransferBuffer();
    SalamatrixSallyViewSyncTransferOut();
}

#define SALAMATRIX_COLUMN_TRAMPOLINE(n) \
    static void WINAPI ColumnTextTrampoline##n() { DispatchColumnText(n); }
SALAMATRIX_COLUMN_TRAMPOLINE(0) SALAMATRIX_COLUMN_TRAMPOLINE(1) SALAMATRIX_COLUMN_TRAMPOLINE(2)
SALAMATRIX_COLUMN_TRAMPOLINE(3) SALAMATRIX_COLUMN_TRAMPOLINE(4) SALAMATRIX_COLUMN_TRAMPOLINE(5)
SALAMATRIX_COLUMN_TRAMPOLINE(6) SALAMATRIX_COLUMN_TRAMPOLINE(7) SALAMATRIX_COLUMN_TRAMPOLINE(8)
SALAMATRIX_COLUMN_TRAMPOLINE(9) SALAMATRIX_COLUMN_TRAMPOLINE(10) SALAMATRIX_COLUMN_TRAMPOLINE(11)
SALAMATRIX_COLUMN_TRAMPOLINE(12) SALAMATRIX_COLUMN_TRAMPOLINE(13) SALAMATRIX_COLUMN_TRAMPOLINE(14)
SALAMATRIX_COLUMN_TRAMPOLINE(15) SALAMATRIX_COLUMN_TRAMPOLINE(16) SALAMATRIX_COLUMN_TRAMPOLINE(17)
SALAMATRIX_COLUMN_TRAMPOLINE(18) SALAMATRIX_COLUMN_TRAMPOLINE(19) SALAMATRIX_COLUMN_TRAMPOLINE(20)
SALAMATRIX_COLUMN_TRAMPOLINE(21) SALAMATRIX_COLUMN_TRAMPOLINE(22) SALAMATRIX_COLUMN_TRAMPOLINE(23)
SALAMATRIX_COLUMN_TRAMPOLINE(24) SALAMATRIX_COLUMN_TRAMPOLINE(25) SALAMATRIX_COLUMN_TRAMPOLINE(26)
SALAMATRIX_COLUMN_TRAMPOLINE(27) SALAMATRIX_COLUMN_TRAMPOLINE(28) SALAMATRIX_COLUMN_TRAMPOLINE(29)
SALAMATRIX_COLUMN_TRAMPOLINE(30) SALAMATRIX_COLUMN_TRAMPOLINE(31) SALAMATRIX_COLUMN_TRAMPOLINE(32)
SALAMATRIX_COLUMN_TRAMPOLINE(33) SALAMATRIX_COLUMN_TRAMPOLINE(34) SALAMATRIX_COLUMN_TRAMPOLINE(35)
SALAMATRIX_COLUMN_TRAMPOLINE(36) SALAMATRIX_COLUMN_TRAMPOLINE(37) SALAMATRIX_COLUMN_TRAMPOLINE(38)
SALAMATRIX_COLUMN_TRAMPOLINE(39) SALAMATRIX_COLUMN_TRAMPOLINE(40) SALAMATRIX_COLUMN_TRAMPOLINE(41)
SALAMATRIX_COLUMN_TRAMPOLINE(42) SALAMATRIX_COLUMN_TRAMPOLINE(43) SALAMATRIX_COLUMN_TRAMPOLINE(44)
SALAMATRIX_COLUMN_TRAMPOLINE(45) SALAMATRIX_COLUMN_TRAMPOLINE(46) SALAMATRIX_COLUMN_TRAMPOLINE(47)
SALAMATRIX_COLUMN_TRAMPOLINE(48) SALAMATRIX_COLUMN_TRAMPOLINE(49) SALAMATRIX_COLUMN_TRAMPOLINE(50)
SALAMATRIX_COLUMN_TRAMPOLINE(51) SALAMATRIX_COLUMN_TRAMPOLINE(52) SALAMATRIX_COLUMN_TRAMPOLINE(53)
SALAMATRIX_COLUMN_TRAMPOLINE(54) SALAMATRIX_COLUMN_TRAMPOLINE(55) SALAMATRIX_COLUMN_TRAMPOLINE(56)
SALAMATRIX_COLUMN_TRAMPOLINE(57) SALAMATRIX_COLUMN_TRAMPOLINE(58) SALAMATRIX_COLUMN_TRAMPOLINE(59)
SALAMATRIX_COLUMN_TRAMPOLINE(60) SALAMATRIX_COLUMN_TRAMPOLINE(61) SALAMATRIX_COLUMN_TRAMPOLINE(62)
SALAMATRIX_COLUMN_TRAMPOLINE(63)

static FColumnGetText ColumnTrampoline(int index)
{
    static FColumnGetText trampolines[SALAMATRIX_MAX_COLUMN_CALLBACKS] = {
        ColumnTextTrampoline0, ColumnTextTrampoline1, ColumnTextTrampoline2, ColumnTextTrampoline3,
        ColumnTextTrampoline4, ColumnTextTrampoline5, ColumnTextTrampoline6, ColumnTextTrampoline7,
        ColumnTextTrampoline8, ColumnTextTrampoline9, ColumnTextTrampoline10, ColumnTextTrampoline11,
        ColumnTextTrampoline12, ColumnTextTrampoline13, ColumnTextTrampoline14, ColumnTextTrampoline15,
        ColumnTextTrampoline16, ColumnTextTrampoline17, ColumnTextTrampoline18, ColumnTextTrampoline19,
        ColumnTextTrampoline20, ColumnTextTrampoline21, ColumnTextTrampoline22, ColumnTextTrampoline23,
        ColumnTextTrampoline24, ColumnTextTrampoline25, ColumnTextTrampoline26, ColumnTextTrampoline27,
        ColumnTextTrampoline28, ColumnTextTrampoline29, ColumnTextTrampoline30, ColumnTextTrampoline31,
        ColumnTextTrampoline32, ColumnTextTrampoline33, ColumnTextTrampoline34, ColumnTextTrampoline35,
        ColumnTextTrampoline36, ColumnTextTrampoline37, ColumnTextTrampoline38, ColumnTextTrampoline39,
        ColumnTextTrampoline40, ColumnTextTrampoline41, ColumnTextTrampoline42, ColumnTextTrampoline43,
        ColumnTextTrampoline44, ColumnTextTrampoline45, ColumnTextTrampoline46, ColumnTextTrampoline47,
        ColumnTextTrampoline48, ColumnTextTrampoline49, ColumnTextTrampoline50, ColumnTextTrampoline51,
        ColumnTextTrampoline52, ColumnTextTrampoline53, ColumnTextTrampoline54, ColumnTextTrampoline55,
        ColumnTextTrampoline56, ColumnTextTrampoline57, ColumnTextTrampoline58, ColumnTextTrampoline59,
        ColumnTextTrampoline60, ColumnTextTrampoline61, ColumnTextTrampoline62, ColumnTextTrampoline63};
    if (index < 0 || index >= SALAMATRIX_MAX_COLUMN_CALLBACKS)
        return NULL;
    return trampolines[index];
}

static int RememberColumnCallback(FColumnGetText callback)
{
    if (callback == NULL)
        return -1;
    for (int i = 0; i < SALAMATRIX_MAX_COLUMN_CALLBACKS; ++i)
    {
        if (g_pluginColumnText[i] == callback)
            return i;
        if (g_pluginColumnText[i] == NULL)
        {
            g_pluginColumnText[i] = callback;
            return i;
        }
    }
    return -1;
}

static void ConvertColumnToSally(const SalamatrixBridgeColumn& column, CColumn& sally, BOOL replaceGetText)
{
    SalamatrixUtf8ToWide(column.Name, sally.Name, 30);
    SalamatrixUtf8ToWide(column.Description, sally.Description, 100);
    if (replaceGetText)
    {
        int slot = RememberColumnCallback(reinterpret_cast<FColumnGetText>(column.GetText));
        sally.GetText = slot >= 0 ? ColumnTrampoline(slot) : NULL;
    }
    sally.CustomData = column.CustomData;
    sally.SupportSorting = column.SupportSorting;
    sally.LeftAlignment = column.LeftAlignment;
    sally.ID = column.ID;
    sally.Width = column.Width;
    sally.FixedWidth = column.FixedWidth;
}

static void TerminateCompatTransferBuffer()
{
    if (g_transferBuffer == NULL)
        return;
    int length = g_transferLen != NULL ? *g_transferLen : 0;
    if (length < 0)
        length = 0;
    if (length > 1023)
        length = 1023;
    g_transferBuffer[length] = 0;
    if (g_transferLen != NULL)
        *g_transferLen = length;
}

DWORD SalamatrixSallyViewGetViewMode(void* sallyView)
{
    return sallyView != NULL ? static_cast<CSalamanderViewAbstract*>(sallyView)->GetViewMode() : 0;
}
void SalamatrixSallyViewSetViewMode(void* sallyView, DWORD viewMode, DWORD validData)
{
    if (sallyView != NULL)
        static_cast<CSalamanderViewAbstract*>(sallyView)->SetViewMode(viewMode, validData);
}
void SalamatrixSallyViewGetTransferVariables(void* sallyView)
{
    g_boundView = sallyView;
    if (sallyView == NULL)
        return;
    static_cast<CSalamanderViewAbstract*>(sallyView)->GetTransferVariables(
        g_sallyTransferFile, g_sallyTransferIsDir, g_sallyTransferBuffer, g_sallyTransferLen,
        g_sallyTransferRowData, g_sallyTransferPluginData, g_sallyTransferCustomData);
}
int SalamatrixSallyViewGetColumnsCount(void* sallyView)
{
    return sallyView != NULL ? static_cast<CSalamanderViewAbstract*>(sallyView)->GetColumnsCount() : 0;
}
BOOL SalamatrixSallyViewGetColumn(void* sallyView, int index, SalamatrixBridgeColumn* column)
{
    if (sallyView == NULL || column == NULL)
        return FALSE;
    const CColumn* sally = static_cast<CSalamanderViewAbstract*>(sallyView)->GetColumn(index);
    if (sally == NULL)
        return FALSE;
    ConvertColumnToBridge(*sally, column);
    return TRUE;
}
BOOL SalamatrixSallyViewInsertColumn(void* sallyView, int index, const SalamatrixBridgeColumn* column)
{
    if (sallyView == NULL || column == NULL)
        return FALSE;
    CColumn sally;
    memset(&sally, 0, sizeof(sally));
    ConvertColumnToSally(*column, sally, TRUE);
    return static_cast<CSalamanderViewAbstract*>(sallyView)->InsertColumn(index, &sally);
}
BOOL SalamatrixSallyViewInsertStandardColumn(void* sallyView, int index, DWORD id)
{
    return sallyView != NULL ? static_cast<CSalamanderViewAbstract*>(sallyView)->InsertStandardColumn(index, id) : FALSE;
}
BOOL SalamatrixSallyViewSetColumnName(void* sallyView, int index, const char* name, const char* description)
{
    return sallyView != NULL ? static_cast<CSalamanderViewAbstract*>(sallyView)->SetColumnName(
                                   index, WideCopy(name).c_str(), WideCopy(description).c_str())
                             : FALSE;
}
BOOL SalamatrixSallyViewDeleteColumn(void* sallyView, int index)
{
    return sallyView != NULL ? static_cast<CSalamanderViewAbstract*>(sallyView)->DeleteColumn(index) : FALSE;
}

BOOL SalamatrixSallyViewSetColumn(void* sallyView, int index, const SalamatrixBridgeColumn* column)
{
    if (sallyView == NULL || column == NULL)
        return FALSE;
    CColumn* sally = const_cast<CColumn*>(static_cast<CSalamanderViewAbstract*>(sallyView)->GetColumn(index));
    if (sally == NULL)
        return FALSE;
    FColumnGetText previousGetText = sally->GetText;
    ConvertColumnToSally(*column, *sally, FALSE);
    FColumnGetText incomingGetText = reinterpret_cast<FColumnGetText>(column->GetText);
    if (incomingGetText != previousGetText)
    {
        int slot = RememberColumnCallback(incomingGetText);
        sally->GetText = slot >= 0 ? ColumnTrampoline(slot) : NULL;
    }
    return TRUE;
}

static int WINAPI SallyIconTrampoline()
{
    SyncTransferIn();
    return g_pluginIconCallback != NULL ? g_pluginIconCallback() : 0;
}

void SalamatrixSallyViewSetPluginSimpleIconCallback(void* sallyView, void* callback)
{
    g_pluginIconCallback = reinterpret_cast<FGetPluginIconIndex>(callback);
    if (sallyView != NULL)
        static_cast<CSalamanderViewAbstract*>(sallyView)->SetPluginSimpleIconCallback(
            callback != NULL ? SallyIconTrampoline : NULL);
}

void SalamatrixSallyViewBindTransfer(void* sallyView, const void** file, int* isDir,
                                     char* buffer, int* len, DWORD* rowData, DWORD* customData)
{
    g_boundView = sallyView;
    g_transferFile = file;
    g_transferIsDir = isDir;
    g_transferBuffer = buffer;
    g_transferLen = len;
    g_transferRowData = rowData;
    g_transferCustomData = customData;
    SalamatrixSallyViewGetTransferVariables(sallyView);
}

void SalamatrixSallyViewResetColumnCallbacks(void)
{
    memset(g_pluginColumnText, 0, sizeof(g_pluginColumnText));
    g_pluginIconCallback = NULL;
}

void SalamatrixSallyOperationsOpenProgress(void* sallyOps, const char* title, BOOL twoProgressBars,
                                           HWND parent, BOOL fileProgress)
{
    if (sallyOps != NULL)
        static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->OpenProgressDialog(
            WideCopy(title).c_str(), twoProgressBars, parent, fileProgress);
}
void SalamatrixSallyOperationsAddText(void* sallyOps, const char* text, BOOL delayedPaint)
{
    if (sallyOps != NULL)
        static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressDialogAddText(
            WideCopy(text).c_str(), delayedPaint);
}
void SalamatrixSallyOperationsSetTotalSize(void* sallyOps, unsigned __int64 size1, unsigned __int64 size2,
                                           BOOL size2Valid)
{
    if (sallyOps == NULL)
        return;
    CQuadWord a, b;
    a.Value = size1;
    b.Value = size2Valid ? size2 : static_cast<unsigned __int64>(-1);
    static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressSetTotalSize(a, b);
}
BOOL SalamatrixSallyOperationsSetSize(void* sallyOps, unsigned __int64 size1, BOOL size1Valid,
                                      unsigned __int64 size2, BOOL size2Valid, BOOL delayedPaint)
{
    if (sallyOps == NULL)
        return FALSE;
    CQuadWord a, b;
    a.Value = size1Valid ? size1 : static_cast<unsigned __int64>(-1);
    b.Value = size2Valid ? size2 : static_cast<unsigned __int64>(-1);
    return static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressSetSize(a, b, delayedPaint);
}
BOOL SalamatrixSallyOperationsAddSize(void* sallyOps, int size, BOOL delayedPaint)
{
    return sallyOps != NULL
               ? static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressAddSize(size, delayedPaint)
               : FALSE;
}
void SalamatrixSallyOperationsEnableCancel(void* sallyOps, BOOL enable)
{
    if (sallyOps != NULL)
        static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressEnableCancel(enable);
}
HWND SalamatrixSallyOperationsGetHWND(void* sallyOps)
{
    return sallyOps != NULL ? static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->ProgressGetHWND() : NULL;
}
void SalamatrixSallyOperationsCloseProgress(void* sallyOps)
{
    if (sallyOps != NULL)
        static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->CloseProgressDialog();
}
BOOL SalamatrixSallyOperationsMoveFiles(void* sallyOps, const char* source, const char* target,
                                        const char* remapFrom, const char* remapTo)
{
    return sallyOps != NULL
               ? static_cast<CSalamanderForOperationsAbstract*>(sallyOps)->MoveFiles(
                     WideCopy(source).c_str(), WideCopy(target).c_str(),
                     remapFrom != NULL ? WideCopy(remapFrom).c_str() : NULL,
                     remapTo != NULL ? WideCopy(remapTo).c_str() : NULL)
               : FALSE;
}

void SalamatrixSallyViewSyncTransferOut(void)
{
    if (g_sallyTransferBuffer != NULL && g_transferBuffer != NULL)
    {
        TerminateCompatTransferBuffer();
        std::wstring wide = WideCopy(g_transferBuffer);
        int count = static_cast<int>(wide.size());
        if (count > 1023)
            count = 1023;
        memcpy(g_sallyTransferBuffer, wide.c_str(), static_cast<size_t>(count) * sizeof(wchar_t));
        if (g_sallyTransferLen != NULL)
            *g_sallyTransferLen = count;
    }
}

void* SalamatrixSallyAttachStaticText(HWND parent, int ctrlID, DWORD flags)
{
    return GUI() != NULL ? GUI()->AttachStaticText(parent, ctrlID, flags) : NULL;
}
void* SalamatrixSallyAttachHyperLink(HWND parent, int ctrlID, DWORD flags)
{
    return GUI() != NULL ? GUI()->AttachHyperLink(parent, ctrlID, flags) : NULL;
}
void* SalamatrixSallyAttachProgressBar(HWND parent, int ctrlID)
{
    return GUI() != NULL ? GUI()->AttachProgressBar(parent, ctrlID) : NULL;
}
BOOL SalamatrixSallyChangeToArrowButton(HWND parent, int ctrlID)
{
    return GUI() != NULL ? GUI()->ChangeToArrowButton(parent, ctrlID) : FALSE;
}
void* SalamatrixSallyAttachButton(HWND parent, int ctrlID, DWORD flags)
{
    return GUI() != NULL ? GUI()->AttachButton(parent, ctrlID, flags) : NULL;
}
void* SalamatrixSallyAttachColorArrowButton(HWND parent, int ctrlID, BOOL showArrow)
{
    return GUI() != NULL ? GUI()->AttachColorArrowButton(parent, ctrlID, showArrow) : NULL;
}
void* SalamatrixSallyAttachToolbarHeader(HWND parent, int ctrlID, HWND alignWindow, DWORD buttonMask)
{
    return GUI() != NULL ? GUI()->AttachToolbarHeader(parent, ctrlID, alignWindow, buttonMask) : NULL;
}

BOOL SalamatrixSallyStaticTextSetText(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIStaticTextAbstract*>(obj)->SetText(WideCopy(text).c_str()) : FALSE;
}
const char* SalamatrixSallyStaticTextGetText(void* obj)
{
    if (obj == NULL)
        return NULL;
    const wchar_t* text = static_cast<CGUIStaticTextAbstract*>(obj)->GetText();
    static thread_local std::string utf8;
    utf8.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    SalamatrixWideToUtf8(text, &utf8[0], SALAMATRIX_HOST_PATH_CHARS);
    return utf8.c_str();
}
void SalamatrixSallyStaticTextSetPathSeparator(void* obj, char separator)
{
    if (obj != NULL)
        static_cast<CGUIStaticTextAbstract*>(obj)->SetPathSeparator(static_cast<wchar_t>(separator));
}
BOOL SalamatrixSallyStaticTextSetToolTipText(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIStaticTextAbstract*>(obj)->SetToolTipText(WideCopy(text).c_str()) : FALSE;
}
void SalamatrixSallyStaticTextSetToolTip(void* obj, HWND notify, DWORD id)
{
    if (obj != NULL)
        static_cast<CGUIStaticTextAbstract*>(obj)->SetToolTip(notify, id);
}
BOOL SalamatrixSallyHyperLinkSetText(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIHyperLinkAbstract*>(obj)->SetText(WideCopy(text).c_str()) : FALSE;
}
const char* SalamatrixSallyHyperLinkGetText(void* obj)
{
    if (obj == NULL)
        return NULL;
    const wchar_t* text = static_cast<CGUIHyperLinkAbstract*>(obj)->GetText();
    static thread_local std::string utf8;
    utf8.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    SalamatrixWideToUtf8(text, &utf8[0], SALAMATRIX_HOST_PATH_CHARS);
    return utf8.c_str();
}
void SalamatrixSallyHyperLinkSetActionOpen(void* obj, const char* file)
{
    if (obj != NULL)
        static_cast<CGUIHyperLinkAbstract*>(obj)->SetActionOpen(WideCopy(file).c_str());
}
void SalamatrixSallyHyperLinkSetActionPostCommand(void* obj, WORD command)
{
    if (obj != NULL)
        static_cast<CGUIHyperLinkAbstract*>(obj)->SetActionPostCommand(command);
}
BOOL SalamatrixSallyHyperLinkSetActionShowHint(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIHyperLinkAbstract*>(obj)->SetActionShowHint(text != NULL ? WideCopy(text).c_str() : NULL) : FALSE;
}
BOOL SalamatrixSallyHyperLinkSetToolTipText(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIHyperLinkAbstract*>(obj)->SetToolTipText(WideCopy(text).c_str()) : FALSE;
}
void SalamatrixSallyHyperLinkSetToolTip(void* obj, HWND notify, DWORD id)
{
    if (obj != NULL)
        static_cast<CGUIHyperLinkAbstract*>(obj)->SetToolTip(notify, id);
}
void SalamatrixSallyProgressSetProgress(void* obj, DWORD progress, const char* text)
{
    if (obj != NULL)
        static_cast<CGUIProgressBarAbstract*>(obj)->SetProgress(progress, text != NULL ? WideCopy(text).c_str() : NULL);
}
void SalamatrixSallyProgressSetSelfMoveTime(void* obj, DWORD time)
{
    if (obj != NULL)
        static_cast<CGUIProgressBarAbstract*>(obj)->SetSelfMoveTime(time);
}
void SalamatrixSallyProgressSetSelfMoveSpeed(void* obj, DWORD moveTime)
{
    if (obj != NULL)
        static_cast<CGUIProgressBarAbstract*>(obj)->SetSelfMoveSpeed(moveTime);
}
void SalamatrixSallyProgressStop(void* obj)
{
    if (obj != NULL)
        static_cast<CGUIProgressBarAbstract*>(obj)->Stop();
}
void SalamatrixSallyProgressSetProgress2(void* obj, unsigned __int64 current, unsigned __int64 total, const char* text)
{
    if (obj == NULL)
        return;
    CQuadWord cur, tot;
    cur.Value = current;
    tot.Value = total;
    static_cast<CGUIProgressBarAbstract*>(obj)->SetProgress2(cur, tot, text != NULL ? WideCopy(text).c_str() : NULL);
}
BOOL SalamatrixSallyButtonSetToolTipText(void* obj, const char* text)
{
    return obj != NULL ? static_cast<CGUIButtonAbstract*>(obj)->SetToolTipText(WideCopy(text).c_str()) : FALSE;
}
void SalamatrixSallyButtonSetToolTip(void* obj, HWND notify, DWORD id)
{
    if (obj != NULL)
        static_cast<CGUIButtonAbstract*>(obj)->SetToolTip(notify, id);
}
void SalamatrixSallyColorArrowSetColor(void* obj, COLORREF text, COLORREF background)
{
    if (obj != NULL)
        static_cast<CGUIColorArrowButtonAbstract*>(obj)->SetColor(text, background);
}
void SalamatrixSallyColorArrowSetTextColor(void* obj, COLORREF text)
{
    if (obj != NULL)
        static_cast<CGUIColorArrowButtonAbstract*>(obj)->SetTextColor(text);
}
void SalamatrixSallyColorArrowSetBkgndColor(void* obj, COLORREF background)
{
    if (obj != NULL)
        static_cast<CGUIColorArrowButtonAbstract*>(obj)->SetBkgndColor(background);
}
COLORREF SalamatrixSallyColorArrowGetTextColor(void* obj)
{
    return obj != NULL ? static_cast<CGUIColorArrowButtonAbstract*>(obj)->GetTextColor() : 0;
}
COLORREF SalamatrixSallyColorArrowGetBkgndColor(void* obj)
{
    return obj != NULL ? static_cast<CGUIColorArrowButtonAbstract*>(obj)->GetBkgndColor() : 0;
}
void SalamatrixSallyToolbarHeaderEnable(void* obj, DWORD mask)
{
    if (obj != NULL)
        static_cast<CGUIToolbarHeaderAbstract*>(obj)->EnableToolbar(mask);
}
void SalamatrixSallyToolbarHeaderCheck(void* obj, DWORD mask)
{
    if (obj != NULL)
        static_cast<CGUIToolbarHeaderAbstract*>(obj)->CheckToolbar(mask);
}
void SalamatrixSallyToolbarHeaderSetNotifyWindow(void* obj, HWND window)
{
    if (obj != NULL)
        static_cast<CGUIToolbarHeaderAbstract*>(obj)->SetNotifyWindow(window);
}

void* SalamatrixSallyCreateIconList(void) { return GUI() != NULL ? GUI()->CreateIconList() : NULL; }
BOOL SalamatrixSallyDestroyIconList(void* iconList)
{
    return GUI() != NULL ? GUI()->DestroyIconList(static_cast<CGUIIconListAbstract*>(iconList)) : FALSE;
}
BOOL SalamatrixSallyIconListCreate(void* iconList, int width, int height, int count)
{
    return iconList != NULL ? static_cast<CGUIIconListAbstract*>(iconList)->Create(width, height, count) : FALSE;
}
BOOL SalamatrixSallyIconListReplaceIcon(void* iconList, int index, HICON icon)
{
    return iconList != NULL ? static_cast<CGUIIconListAbstract*>(iconList)->ReplaceIcon(index, icon) : FALSE;
}
HICON SalamatrixSallyIconListGetIcon(void* iconList, int index)
{
    return iconList != NULL ? static_cast<CGUIIconListAbstract*>(iconList)->GetIcon(index) : NULL;
}
HIMAGELIST SalamatrixSallyIconListGetImageList(void* iconList)
{
    return iconList != NULL ? static_cast<CGUIIconListAbstract*>(iconList)->GetImageList() : NULL;
}

void* SalamatrixSallyCreateMenuPopup(void) { return GUI() != NULL ? GUI()->CreateMenuPopup() : NULL; }
BOOL SalamatrixSallyDestroyMenuPopup(void* popup)
{
    return GUI() != NULL ? GUI()->DestroyMenuPopup(static_cast<CGUIMenuPopupAbstract*>(popup)) : FALSE;
}
BOOL SalamatrixSallyMenuInsertItem(void* popup, DWORD position, BOOL byPosition,
                                   const SalamatrixBridgeMenuItem* item)
{
    if (popup == NULL || item == NULL)
        return FALSE;
    MENU_ITEM_INFO mii;
    memset(&mii, 0, sizeof(mii));
    mii.Mask = item->Mask;
    mii.Type = item->Type;
    mii.State = item->State;
    mii.ID = item->ID;
    mii.SubMenu = static_cast<CGUIMenuPopupAbstract*>(item->SubMenu);
    mii.HBmpChecked = item->HBmpChecked;
    mii.HBmpUnchecked = item->HBmpUnchecked;
    mii.HBmpItem = item->HBmpItem;
    std::wstring text = WideCopy(item->StringUtf8);
    mii.String = item->StringUtf8 != NULL ? const_cast<wchar_t*>(text.c_str()) : NULL;
    mii.StringLen = item->StringLen;
    mii.ImageIndex = item->ImageIndex;
    mii.HIcon = item->HIcon;
    mii.HOverlay = item->HOverlay;
    mii.CustomData = item->CustomData;
    mii.SkillLevel = item->SkillLevel;
    mii.Enabler = item->Enabler;
    mii.Flags = item->Flags;
    return static_cast<CGUIMenuPopupAbstract*>(popup)->InsertItem(position, byPosition, &mii);
}
DWORD SalamatrixSallyMenuTrack(void* popup, DWORD flags, int x, int y, HWND window)
{
    return popup != NULL ? static_cast<CGUIMenuPopupAbstract*>(popup)->Track(flags, x, y, window, NULL) : 0;
}
void SalamatrixSallyMenuSetImageList(void* popup, HIMAGELIST imageList, BOOL hot)
{
    if (popup == NULL)
        return;
    if (hot)
        static_cast<CGUIMenuPopupAbstract*>(popup)->SetHotImageList(imageList, FALSE);
    else
        static_cast<CGUIMenuPopupAbstract*>(popup)->SetImageList(imageList, FALSE);
}
void SalamatrixSallyMenuSetPopupID(void* popup, DWORD id)
{
    if (popup != NULL)
        static_cast<CGUIMenuPopupAbstract*>(popup)->SetPopupID(id);
}
BOOL SalamatrixSallyIconListCreateAsCopy(void* dest, void* source, BOOL grayscale)
{
    if (dest == NULL || source == NULL)
        return FALSE;
    return static_cast<CGUIIconListAbstract*>(dest)->CreateAsCopy(
        static_cast<CGUIIconListAbstract*>(source), grayscale);
}

void SalamatrixSallyDebugTrace(int error, const char* file, int line, const char* text)
{
    UNREFERENCED_PARAMETER(error);
    UNREFERENCED_PARAMETER(file);
    UNREFERENCED_PARAMETER(line);
    UNREFERENCED_PARAMETER(text);
}

void SalamatrixSallySetCurrentBuildMenu(void* sallyBuildMenu) { g_currentBuildMenu = sallyBuildMenu; }
void SalamatrixSallyBuildMenuAddItem(int iconIndex, const char* name, DWORD hotKey, int id,
                                     BOOL callGetState, DWORD stateOr, DWORD stateAnd, DWORD skillLevel)
{
    if (g_currentBuildMenu != NULL)
        static_cast<CSalamanderBuildMenuAbstract*>(g_currentBuildMenu)->AddMenuItem(
            iconIndex, WideCopy(name).c_str(), hotKey, id, callGetState, stateOr, stateAnd, skillLevel);
}
void SalamatrixSallyBuildMenuAddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState,
                                             DWORD stateOr, DWORD stateAnd, DWORD skillLevel)
{
    if (g_currentBuildMenu != NULL)
        static_cast<CSalamanderBuildMenuAbstract*>(g_currentBuildMenu)->AddSubmenuStart(
            iconIndex, WideCopy(name).c_str(), id, callGetState, stateOr, stateAnd, skillLevel);
}
void SalamatrixSallyBuildMenuAddSubmenuEnd(void)
{
    if (g_currentBuildMenu != NULL)
        static_cast<CSalamanderBuildMenuAbstract*>(g_currentBuildMenu)->AddSubmenuEnd();
}

BOOL SalamatrixLookupLocalService(const char* serviceId, DWORD minimumVersion,
                                  void** iface, DWORD* version, const char** providerName)
{
    HMODULE framework = GetModuleHandleW(L"salamatrix.dll");
    if (framework == NULL)
        framework = GetModuleHandleW(L"salamatrix.spl");
    if (framework == NULL)
        return FALSE;
    typedef BOOL (*QueryFn)(const char*, DWORD, void**, DWORD*, const char**);
    QueryFn query = reinterpret_cast<QueryFn>(GetProcAddress(framework, "SalamatrixQueryService"));
    return query != NULL ? query(serviceId, minimumVersion, iface, version, providerName) : FALSE;
}

BOOL SalamatrixRegisterLocalService(const char* serviceId, DWORD version, void* iface,
                                    const char* providerName, void* owner)
{
    HMODULE framework = GetModuleHandleW(L"salamatrix.dll");
    if (framework == NULL)
        framework = GetModuleHandleW(L"salamatrix.spl");
    if (framework == NULL)
        return FALSE;
    typedef BOOL (*RegisterFn)(const char*, DWORD, void*, const char*, void*);
    RegisterFn fn = reinterpret_cast<RegisterFn>(GetProcAddress(framework, "SalamatrixRegisterServiceOwned"));
    return fn != NULL ? fn(serviceId, version, iface, providerName, owner) : FALSE;
}

BOOL SalamatrixUnregisterLocalService(const char* serviceId, void* iface, void* owner)
{
    HMODULE framework = GetModuleHandleW(L"salamatrix.dll");
    if (framework == NULL)
        return FALSE;
    typedef BOOL (*Fn)(const char*, void*, void*);
    Fn fn = reinterpret_cast<Fn>(GetProcAddress(framework, "SalamatrixUnregisterServiceOwned"));
    return fn != NULL ? fn(serviceId, iface, owner) : FALSE;
}

BOOL SalamatrixAcquireLocalService(const char* serviceId, void* iface, void* owner)
{
    HMODULE framework = GetModuleHandleW(L"salamatrix.dll");
    if (framework == NULL)
        return FALSE;
    typedef BOOL (*Fn)(const char*, void*, void*);
    Fn fn = reinterpret_cast<Fn>(GetProcAddress(framework, "SalamatrixAcquireService"));
    return fn != NULL ? fn(serviceId, iface, owner) : FALSE;
}

BOOL SalamatrixReleaseLocalService(const char* serviceId, void* iface, void* owner)
{
    HMODULE framework = GetModuleHandleW(L"salamatrix.dll");
    if (framework == NULL)
        return FALSE;
    typedef BOOL (*Fn)(const char*, void*, void*);
    Fn fn = reinterpret_cast<Fn>(GetProcAddress(framework, "SalamatrixReleaseService"));
    return fn != NULL ? fn(serviceId, iface, owner) : FALSE;
}
