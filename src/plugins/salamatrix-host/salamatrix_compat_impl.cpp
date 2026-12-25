// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Copy the cleared PluginData pointer back to the Sally bridge file. | ReleasePluginData deleted the item object on a temporary copy, and the host kept the dangling pointer until the panel closed. | | Grok 4.7 |
// | 2026-12-24 | Zero CFileData before converting a missing bridge file. | Plugin-FS SetupView passes a NULL upper directory, and releasing the uninitialized copy corrupted the Sally heap. | | Grok 4.7 |
// | 2026-12-24 | Flush only panel columns that SetupView actually loaded. | GetColumnsCount marked unread host columns dirty and the flush wrote NULL GetText callbacks, crashing Sally when the Salamatrix FS panel opened. | | Grok 4.7 |
// | 2026-12-24 | Rename the directory wrapper and pass viewer lock ownership by pointer. | The generated directory declaration collided with the implementation class, and ViewFile takes BOOL*. | | Grok 4.7 |
// | 2026-12-24 | Implement the Samandarin-shaped Sally compatibility facade. | Salamatrix plugin sources keep SDK 107 host calls while Sally supplies a wide SDK 109 host. | | Grok 4.7 |

#include "salamatrix_compat_precomp.h"

#include <bcrypt.h>
#include <gdiplus.h>
#include <map>
#include <string>
#include <vector>

#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "rstrtmgr.lib")

CSalamatrixCompatGeneral SalamatrixCompatGeneral;
CSalamatrixCompatGUI SalamatrixCompatGUI;
CSalamatrixCompatDebug SalamatrixCompatDebug;
CSalamatrixCompatEntry SalamatrixCompatEntry;
CSalamatrixCompatRegistry SalamatrixCompatRegistry;
CSalamatrixCompatConnect SalamatrixCompatConnect;

namespace
{
const UINT WM_SALAMATRIX_INVOKE = WM_APP + 0x51;
HWND g_invokeWindow = NULL;
ULONG_PTR g_gdiplusToken = 0;
std::map<int, std::string> g_toolbarTitles;
std::map<int, int> g_toolbarOrder;
int g_toolbarCount = 0;
thread_local CFileData g_panelFile;
thread_local void* g_panelSallyFile = NULL;
thread_local std::string g_loadStr;
thread_local std::wstring g_loadStrW;
thread_local CFileData g_transferFile;
thread_local std::string g_transferName;
thread_local const CFileData* g_transferFilePtr = NULL;
thread_local int g_transferIsDir = 0;
thread_local char g_transferBuffer[1024];
thread_local int g_transferLen = 0;
thread_local DWORD g_transferRowData = 0;
thread_local CPluginDataInterfaceAbstract* g_transferPluginData = NULL;
thread_local DWORD g_transferCustomData = 0;

void EnsureGdiplus()
{
    if (g_gdiplusToken != 0)
        return;
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, NULL);
}

std::wstring Utf8ToWideLocal(const char* text)
{
    std::wstring out;
    if (text == NULL)
        return out;
    out.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    int n = SalamatrixUtf8ToWide(text, &out[0], SALAMATRIX_HOST_PATH_CHARS);
    out.resize(n > 0 ? static_cast<size_t>(n) : 0);
    return out;
}

LRESULT CALLBACK InvokeWndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_SALAMATRIX_INVOKE)
    {
        SalamanderMainThreadCallback callback = reinterpret_cast<SalamanderMainThreadCallback>(wParam);
        return callback != NULL ? callback(reinterpret_cast<void*>(lParam)) : FALSE;
    }
    return DefWindowProc(window, message, wParam, lParam);
}

void FillPathResult(CSalamanderPathOperationResult* result, int code, int accepted, int rejected, BOOL started)
{
    if (result == NULL)
        return;
    result->Code = code;
    result->Accepted = accepted;
    result->Rejected = rejected;
    result->Started = started;
}

BOOL RecurseDelete(const std::wstring& path)
{
    DWORD attr = GetFileAttributesW(path.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES)
        return FALSE;
    if ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
        return DeleteFileW(path.c_str());
    std::wstring spec = path + L"\\*";
    WIN32_FIND_DATAW find;
    HANDLE handle = FindFirstFileW(spec.c_str(), &find);
    if (handle != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (wcscmp(find.cFileName, L".") == 0 || wcscmp(find.cFileName, L"..") == 0)
                continue;
            RecurseDelete(path + L"\\" + find.cFileName);
        } while (FindNextFileW(handle, &find));
        FindClose(handle);
    }
    return RemoveDirectoryW(path.c_str());
}

BOOL RecurseCopy(const std::wstring& source, const std::wstring& target, BOOL move)
{
    DWORD attr = GetFileAttributesW(source.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES)
        return FALSE;
    if ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
        return move ? MoveFileExW(source.c_str(), target.c_str(), MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING)
                    : CopyFileW(source.c_str(), target.c_str(), FALSE);
    if (!CreateDirectoryW(target.c_str(), NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        return FALSE;
    std::wstring spec = source + L"\\*";
    WIN32_FIND_DATAW find;
    HANDLE handle = FindFirstFileW(spec.c_str(), &find);
    BOOL ok = TRUE;
    if (handle != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (wcscmp(find.cFileName, L".") == 0 || wcscmp(find.cFileName, L"..") == 0)
                continue;
            if (!RecurseCopy(source + L"\\" + find.cFileName, target + L"\\" + find.cFileName, move))
                ok = FALSE;
        } while (FindNextFileW(handle, &find));
        FindClose(handle);
    }
    if (move && ok)
        RemoveDirectoryW(source.c_str());
    return ok;
}

int GetEncoderClsid(const WCHAR* format, CLSID* clsid)
{
    UINT count = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&count, &size);
    if (size == 0)
        return -1;
    std::vector<BYTE> buffer(size);
    Gdiplus::ImageCodecInfo* info = reinterpret_cast<Gdiplus::ImageCodecInfo*>(&buffer[0]);
    Gdiplus::GetImageEncoders(count, size, info);
    for (UINT i = 0; i < count; ++i)
    {
        if (wcscmp(info[i].MimeType, format) == 0)
        {
            *clsid = info[i].Clsid;
            return static_cast<int>(i);
        }
    }
    return -1;
}

class CompatProgressSession
{
public:
    HWND Window;
    HWND Bar;
    BOOL Cancelled;
    BOOL Paused;
    CompatProgressSession() : Window(NULL), Bar(NULL), Cancelled(FALSE), Paused(FALSE) {}
};

LRESULT CALLBACK ProgressWndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    CompatProgressSession* session = reinterpret_cast<CompatProgressSession*>(GetWindowLongPtr(window, GWLP_USERDATA));
    if (message == WM_COMMAND && LOWORD(wParam) == IDCANCEL && session != NULL)
    {
        session->Cancelled = TRUE;
        return 0;
    }
    if (message == WM_CLOSE && session != NULL)
    {
        session->Cancelled = TRUE;
        return 0;
    }
    return DefWindowProc(window, message, wParam, lParam);
}

CompatProgressSession* OpenProgressWindow(const char* title)
{
    CompatProgressSession* session = new CompatProgressSession();
    WNDCLASSW wc;
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = ProgressWndProc;
    wc.hInstance = SalamatrixSallyGetPluginModule();
    wc.lpszClassName = L"SalamatrixSallyProgress";
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassW(&wc);
    session->Window = CreateWindowExW(WS_EX_DLGMODALFRAME, wc.lpszClassName, Utf8ToWideLocal(title).c_str(),
                                      WS_CAPTION | WS_SYSMENU | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
                                      420, 120, SalamatrixSallyGetMainWindowHWND(), NULL, wc.hInstance, NULL);
    if (session->Window != NULL)
    {
        SetWindowLongPtr(session->Window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(session));
        session->Bar = CreateWindowExW(0, PROGRESS_CLASSW, L"", WS_CHILD | WS_VISIBLE, 16, 16, 370, 18,
                                       session->Window, NULL, wc.hInstance, NULL);
        CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE, 160, 48, 80, 24,
                        session->Window, reinterpret_cast<HMENU>(IDCANCEL), wc.hInstance, NULL);
        SendMessage(session->Bar, PBM_SETRANGE, 0, MAKELPARAM(0, 1000));
    }
    return session;
}

void PumpProgress(CompatProgressSession* session)
{
    if (session == NULL || session->Window == NULL)
        return;
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

class CSalamatrixCompatView : public CSalamanderViewAbstract
{
public:
    explicit CSalamatrixCompatView(void* sallyView) : SallyView(sallyView), ColumnCount(0)
    {
        memset(Columns, 0, sizeof(Columns));
        memset(Loaded, 0, sizeof(Loaded));
        Dirty = FALSE;
    }
    void* SallyView;
    CColumn Columns[64];
    BOOL Loaded[64];
    int ColumnCount;
    BOOL Dirty;

    virtual DWORD WINAPI GetViewMode() { return SalamatrixSallyViewGetViewMode(SallyView); }
    virtual void WINAPI SetViewMode(DWORD viewMode, DWORD validData)
    {
        SalamatrixSallyViewSetViewMode(SallyView, viewMode, validData);
    }
    virtual void WINAPI GetTransferVariables(const CFileData**& transferFileData, int*& transferIsDir,
                                             char*& transferBuffer, int*& transferLen, DWORD*& transferRowData,
                                             CPluginDataInterfaceAbstract**& transferPluginDataIface,
                                             DWORD*& transferActCustomData)
    {
        transferFileData = const_cast<const CFileData**>(&g_transferFilePtr);
        transferIsDir = &g_transferIsDir;
        transferBuffer = g_transferBuffer;
        transferLen = &g_transferLen;
        transferRowData = &g_transferRowData;
        transferPluginDataIface = &g_transferPluginData;
        transferActCustomData = &g_transferCustomData;
        SalamatrixSallyViewBindTransfer(SallyView, reinterpret_cast<const void**>(&g_transferFilePtr),
                                        &g_transferIsDir, g_transferBuffer, &g_transferLen,
                                        &g_transferRowData, &g_transferCustomData);
    }
    virtual void WINAPI SetPluginSimpleIconCallback(FGetPluginIconIndex callback)
    {
        SalamatrixSallyViewSetPluginSimpleIconCallback(SallyView, reinterpret_cast<void*>(callback));
    }
    virtual int WINAPI GetColumnsCount()
    {
        ColumnCount = SalamatrixSallyViewGetColumnsCount(SallyView);
        if (ColumnCount > 64)
            ColumnCount = 64;
        return ColumnCount;
    }
    virtual const CColumn* WINAPI GetColumn(int index)
    {
        SalamatrixBridgeColumn bridge;
        if (!SalamatrixSallyViewGetColumn(SallyView, index, &bridge))
            return NULL;
        if (index < 0 || index >= 64)
            return NULL;
        memset(&Columns[index], 0, sizeof(Columns[index]));
        strncpy_s(Columns[index].Name, bridge.Name, _TRUNCATE);
        strncpy_s(Columns[index].Description, bridge.Description, _TRUNCATE);
        Columns[index].GetText = reinterpret_cast<FColumnGetText>(bridge.GetText);
        Columns[index].CustomData = bridge.CustomData;
        Columns[index].SupportSorting = bridge.SupportSorting;
        Columns[index].LeftAlignment = bridge.LeftAlignment;
        Columns[index].ID = bridge.ID;
        Columns[index].Width = bridge.Width;
        Columns[index].FixedWidth = bridge.FixedWidth;
        Loaded[index] = TRUE;
        if (index + 1 > ColumnCount)
            ColumnCount = index + 1;
        Dirty = TRUE;
        return &Columns[index];
    }
    virtual BOOL WINAPI InsertColumn(int index, const CColumn* column)
    {
        if (column == NULL)
            return FALSE;
        SalamatrixBridgeColumn bridge;
        memset(&bridge, 0, sizeof(bridge));
        strncpy_s(bridge.Name, column->Name, _TRUNCATE);
        strncpy_s(bridge.Description, column->Description, _TRUNCATE);
        bridge.GetText = reinterpret_cast<void*>(column->GetText);
        bridge.CustomData = column->CustomData;
        bridge.SupportSorting = column->SupportSorting;
        bridge.LeftAlignment = column->LeftAlignment;
        bridge.ID = column->ID;
        bridge.Width = column->Width;
        bridge.FixedWidth = column->FixedWidth;
        return SalamatrixSallyViewInsertColumn(SallyView, index, &bridge);
    }
    virtual BOOL WINAPI InsertStandardColumn(int index, DWORD id)
    {
        return SalamatrixSallyViewInsertStandardColumn(SallyView, index, id);
    }
    virtual BOOL WINAPI SetColumnName(int index, const char* name, const char* description)
    {
        return SalamatrixSallyViewSetColumnName(SallyView, index, name, description);
    }
    virtual BOOL WINAPI DeleteColumn(int index) { return SalamatrixSallyViewDeleteColumn(SallyView, index); }

    void Flush()
    {
        if (!Dirty)
            return;
        for (int i = 0; i < 64; ++i)
        {
            if (!Loaded[i])
                continue;
            SalamatrixBridgeColumn bridge;
            memset(&bridge, 0, sizeof(bridge));
            strncpy_s(bridge.Name, Columns[i].Name, _TRUNCATE);
            strncpy_s(bridge.Description, Columns[i].Description, _TRUNCATE);
            bridge.GetText = reinterpret_cast<void*>(Columns[i].GetText);
            bridge.CustomData = Columns[i].CustomData;
            bridge.SupportSorting = Columns[i].SupportSorting;
            bridge.LeftAlignment = Columns[i].LeftAlignment;
            bridge.ID = Columns[i].ID;
            bridge.Width = Columns[i].Width;
            bridge.FixedWidth = Columns[i].FixedWidth;
            SalamatrixSallyViewSetColumn(SallyView, i, &bridge);
        }
        Dirty = FALSE;
    }
};

class CSalamatrixCompatDirectoryWrap : public CSalamanderDirectoryAbstract
{
public:
    explicit CSalamatrixCompatDirectoryWrap(void* sallyDirectory) : SallyDirectory(sallyDirectory) {}
    void* SallyDirectory;
    virtual void WINAPI Clear(CPluginDataInterfaceAbstract* pluginData)
    {
        SalamatrixSallyDirectoryClear(SallyDirectory, pluginData);
    }
    virtual void WINAPI SetValidData(DWORD validData) { SalamatrixSallyDirectorySetValidData(SallyDirectory, validData); }
    virtual void WINAPI SetFlags(DWORD flags) { SalamatrixSallyDirectorySetFlags(SallyDirectory, flags); }
    virtual BOOL WINAPI AddFile(const char* path, CFileData& file, CPluginDataInterfaceAbstract* pluginData)
    {
        SalamatrixBridgeFile bridge;
        SalamatrixCompatCaptureFileData(file, bridge);
        return SalamatrixSallyDirectoryAddFile(SallyDirectory, path, &bridge, pluginData);
    }
    virtual BOOL WINAPI AddDir(const char* path, CFileData& dir, CPluginDataInterfaceAbstract* pluginData)
    {
        SalamatrixBridgeFile bridge;
        SalamatrixCompatCaptureFileData(dir, bridge);
        return SalamatrixSallyDirectoryAddDir(SallyDirectory, path, &bridge, pluginData);
    }
    virtual int WINAPI GetFilesCount() const { return SalamatrixSallyDirectoryGetFilesCount(SallyDirectory); }
    virtual int WINAPI GetDirsCount() const { return SalamatrixSallyDirectoryGetDirsCount(SallyDirectory); }
    virtual CFileData const* WINAPI GetFile(int index) const
    {
        SalamatrixBridgeFile bridge;
        if (!SalamatrixSallyDirectoryGetFile(SallyDirectory, index, &bridge))
            return NULL;
        SalamatrixCompatReleaseFileData(g_panelFile);
        SalamatrixCompatFillFileData(g_panelFile, bridge);
        return &g_panelFile;
    }
    virtual CFileData const* WINAPI GetDir(int index) const
    {
        SalamatrixBridgeFile bridge;
        if (!SalamatrixSallyDirectoryGetDir(SallyDirectory, index, &bridge))
            return NULL;
        SalamatrixCompatReleaseFileData(g_panelFile);
        SalamatrixCompatFillFileData(g_panelFile, bridge);
        return &g_panelFile;
    }
    virtual CSalamanderDirectoryAbstract const* WINAPI GetSalDir(int) const { return NULL; }
    virtual void WINAPI SetApproximateCount(int files, int dirs)
    {
        SalamatrixSallyDirectorySetApproximateCount(SallyDirectory, files, dirs);
    }
};

class CSalamatrixCompatOperations : public CSalamanderForOperationsAbstract
{
public:
    explicit CSalamatrixCompatOperations(void* sallyOps) : SallyOps(sallyOps), Fallback(NULL) {}
    void* SallyOps;
    CompatProgressSession* Fallback;
    virtual void WINAPI OpenProgressDialog(const char* title, BOOL twoProgressBars, HWND parent, BOOL fileProgress)
    {
        if (SallyOps != NULL)
            SalamatrixSallyOperationsOpenProgress(SallyOps, title, twoProgressBars, parent, fileProgress);
        else
            Fallback = OpenProgressWindow(title);
    }
    virtual void WINAPI ProgressDialogAddText(const char*, BOOL) {}
    virtual void WINAPI ProgressSetTotalSize(const CQuadWord& totalSize1, const CQuadWord&)
    {
        if (SallyOps != NULL)
            SalamatrixSallyOperationsSetTotalSize(SallyOps, totalSize1.Value, 0, FALSE);
    }
    virtual BOOL WINAPI ProgressSetSize(const CQuadWord& size1, const CQuadWord&, BOOL delayedPaint)
    {
        if (SallyOps != NULL)
            return SalamatrixSallyOperationsSetSize(SallyOps, size1.Value, TRUE, 0, FALSE, delayedPaint);
        PumpProgress(Fallback);
        return Fallback == NULL || !Fallback->Cancelled;
    }
    virtual BOOL WINAPI ProgressAddSize(int size, BOOL delayedPaint)
    {
        if (SallyOps != NULL)
            return SalamatrixSallyOperationsAddSize(SallyOps, size, delayedPaint);
        PumpProgress(Fallback);
        return Fallback == NULL || !Fallback->Cancelled;
    }
    virtual void WINAPI ProgressEnableCancel(BOOL enable)
    {
        if (SallyOps != NULL)
            SalamatrixSallyOperationsEnableCancel(SallyOps, enable);
    }
    virtual HWND WINAPI ProgressGetHWND()
    {
        if (SallyOps != NULL)
            return SalamatrixSallyOperationsGetHWND(SallyOps);
        return Fallback != NULL ? Fallback->Window : NULL;
    }
    virtual void WINAPI CloseProgressDialog()
    {
        if (SallyOps != NULL)
            SalamatrixSallyOperationsCloseProgress(SallyOps);
        else if (Fallback != NULL)
        {
            if (Fallback->Window != NULL)
                DestroyWindow(Fallback->Window);
            delete Fallback;
            Fallback = NULL;
        }
    }
    virtual BOOL WINAPI MoveFiles(const char* source, const char* target, const char* remapNameFrom, const char* remapNameTo)
    {
        if (SallyOps != NULL)
            return SalamatrixSallyOperationsMoveFiles(SallyOps, source, target, remapNameFrom, remapNameTo);
        return RecurseCopy(Utf8ToWideLocal(source), Utf8ToWideLocal(target), TRUE);
    }
};

CSalamatrixCompatOperations g_fallbackOperations(NULL);

CFileData* FileFromBridge(const SalamatrixBridgeFile* bridge, CFileData& file)
{
    memset(&file, 0, sizeof(file));
    if (bridge == NULL)
        return NULL;
    SalamatrixCompatFillFileData(file, *bridge);
    return &file;
}
} // namespace

void SalamatrixCompatFillFileData(CFileData& file, const SalamatrixBridgeFile& bridge)
{
    memset(&file, 0, sizeof(file));
    const char* name = bridge.NameUtf8;
    std::string converted;
    if (name == NULL && bridge.NameW != NULL)
    {
        converted.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
        SalamatrixWideToUtf8(bridge.NameW, &converted[0], SALAMATRIX_HOST_PATH_CHARS);
        converted.resize(strlen(converted.c_str()));
        name = converted.c_str();
        file.Name = SalamatrixCompatGeneral.DupStr(name);
    }
    else
        file.Name = name != NULL ? SalamatrixCompatGeneral.DupStr(name) : NULL;
    file.NameLen = file.Name != NULL ? static_cast<unsigned>(strlen(file.Name) > 511 ? 511 : strlen(file.Name)) : 0;
    file.Ext = file.Name;
    if (file.Name != NULL)
    {
        char* dot = strrchr(file.Name, '.');
        file.Ext = dot != NULL ? dot : file.Name + strlen(file.Name);
    }
    if (bridge.DosNameUtf8 != NULL)
        file.DosName = SalamatrixCompatGeneral.DupStr(bridge.DosNameUtf8);
    file.NameW = bridge.NameW != NULL ? SalamatrixDupWideFromUtf8(file.Name) : NULL;
    if (file.NameW == NULL && bridge.NameW != NULL)
    {
        size_t chars = wcslen(bridge.NameW);
        file.NameW = static_cast<wchar_t*>(malloc((chars + 1) * sizeof(wchar_t)));
        if (file.NameW != NULL)
            memcpy(file.NameW, bridge.NameW, (chars + 1) * sizeof(wchar_t));
    }
    file.Attr = bridge.Attr;
    file.LastWrite = bridge.LastWrite;
    file.Size.Value = bridge.Size;
    file.PluginData = bridge.PluginData;
    file.Hidden = bridge.Hidden;
    file.IsLink = bridge.IsLink;
    file.IsOffline = bridge.IsOffline;
    file.IconOverlayIndex = bridge.IconOverlayIndex;
}

void SalamatrixCompatCaptureFileData(const CFileData& file, SalamatrixBridgeFile& bridge)
{
    memset(&bridge, 0, sizeof(bridge));
    bridge.NameUtf8 = file.Name;
    bridge.DosNameUtf8 = file.DosName;
    bridge.NameW = file.NameW;
    bridge.NameLen = file.NameLen;
    bridge.Hidden = file.Hidden;
    bridge.IsLink = file.IsLink;
    bridge.IsOffline = file.IsOffline;
    bridge.IconOverlayIndex = file.IconOverlayIndex;
    bridge.Attr = file.Attr;
    bridge.LastWrite = file.LastWrite;
    bridge.Size = file.Size.Value;
    bridge.PluginData = file.PluginData;
}

void SalamatrixCompatReleaseFileData(CFileData& file)
{
    if (file.Name != NULL)
        SalamatrixCompatGeneral.Free(file.Name);
    if (file.DosName != NULL)
        SalamatrixCompatGeneral.Free(file.DosName);
    if (file.NameW != NULL)
        free(file.NameW);
    memset(&file, 0, sizeof(file));
}

void SalamatrixCompatEnsureMainThreadWindow(void)
{
    if (g_invokeWindow != NULL)
        return;
    WNDCLASSW wc;
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = InvokeWndProc;
    wc.hInstance = SalamatrixSallyGetPluginModule();
    wc.lpszClassName = L"SalamatrixSallyInvoke";
    RegisterClassW(&wc);
    g_invokeWindow = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, wc.hInstance, NULL);
}

void SalamatrixCompatPrepareTransferFile(const wchar_t* nameW, DWORD_PTR pluginData, DWORD attr,
                                         unsigned __int64 size, const FILETIME* lastWrite)
{
    g_transferName.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    SalamatrixWideToUtf8(nameW, &g_transferName[0], SALAMATRIX_HOST_PATH_CHARS);
    memset(&g_transferFile, 0, sizeof(g_transferFile));
    g_transferFile.Name = &g_transferName[0];
    g_transferFile.NameW = const_cast<wchar_t*>(nameW);
    g_transferFile.PluginData = pluginData;
    g_transferFile.Attr = attr;
    g_transferFile.Size.Value = size;
    if (lastWrite != NULL)
        g_transferFile.LastWrite = *lastWrite;
    g_transferFile.NameLen = static_cast<unsigned>(strlen(g_transferFile.Name) > 511 ? 511 : strlen(g_transferFile.Name));
    g_transferFilePtr = &g_transferFile;
}

const void* SalamatrixCompatTransferFile(void)
{
    return &g_transferFile;
}

void* SalamatrixCompatWrapView(void* sallyView)
{
    return sallyView != NULL ? new CSalamatrixCompatView(sallyView) : NULL;
}

void SalamatrixCompatFlushView(void* compatView)
{
    if (compatView != NULL)
        static_cast<CSalamatrixCompatView*>(compatView)->Flush();
    delete static_cast<CSalamatrixCompatView*>(compatView);
}

void* SalamatrixCompatWrapOperations(void* sallyOperations)
{
    return sallyOperations != NULL ? new CSalamatrixCompatOperations(sallyOperations) : &g_fallbackOperations;
}

void* SalamatrixCompatWrapDirectory(void* sallyDirectory)
{
    return sallyDirectory != NULL ? new CSalamatrixCompatDirectoryWrap(sallyDirectory) : NULL;
}

void SalamatrixCompatReleaseDirectory(void* compatDirectory)
{
    delete static_cast<CSalamatrixCompatDirectoryWrap*>(compatDirectory);
}

void SalamatrixCompatReleaseOperations(void* compatOperations)
{
    if (compatOperations != NULL && compatOperations != &g_fallbackOperations)
        delete static_cast<CSalamatrixCompatOperations*>(compatOperations);
}

extern "C" void* SalamatrixGetCompatEntryObject(void)
{
    return &SalamatrixCompatEntry;
}

int WINAPI CSalamatrixCompatEntry::GetVersion() { return LAST_VERSION_OF_SALAMANDER; }
HWND WINAPI CSalamatrixCompatEntry::GetParentWindow() { return SalamatrixSallyGetParentWindow(); }
CSalamanderDebugAbstract* WINAPI CSalamatrixCompatEntry::GetSalamanderDebug() { return &SalamatrixCompatDebug; }
BOOL WINAPI CSalamatrixCompatEntry::SetBasicPluginData(const char* pluginName, DWORD functions, const char* version,
                                                       const char* copyright, const char* description, const char* regKeyName,
                                                       const char* extensions, const char* fsName)
{
    return SalamatrixSallySetBasicPluginData(pluginName, functions, version, copyright, description, regKeyName, extensions, fsName);
}
CSalamanderGeneralAbstract* WINAPI CSalamatrixCompatEntry::GetSalamanderGeneral() { return &SalamatrixCompatGeneral; }
DWORD WINAPI CSalamatrixCompatEntry::GetLoadInformation() { return SalamatrixSallyGetLoadInformation(); }
HINSTANCE WINAPI CSalamatrixCompatEntry::LoadLanguageModule(HWND, const char*) { return SalamatrixSallyGetPluginModule(); }
WORD WINAPI CSalamatrixCompatEntry::GetCurrentSalamanderLanguageID() { return SalamatrixSallyGetLanguageID(); }
CSalamanderGUIAbstract* WINAPI CSalamatrixCompatEntry::GetSalamanderGUI() { return &SalamatrixCompatGUI; }
CSalamanderSafeFileAbstract* WINAPI CSalamatrixCompatEntry::GetSalamanderSafeFile() { return NULL; }
void WINAPI CSalamatrixCompatEntry::SetPluginHomePageURL(const char* url) { SalamatrixSallySetPluginHomePageURL(url); }
BOOL WINAPI CSalamatrixCompatEntry::AddFSName(const char* fsName, int* newFSNameIndex)
{
    return SalamatrixSallyAddFSName(fsName, newFSNameIndex);
}
void WINAPI CSalamatrixCompatEntry::SetPluginSettingsImport(CPluginSettingsImportAbstract*) {}

void WINAPI CSalamatrixCompatDebug::TraceI(const char* file, int line, const char* str) { SalamatrixSallyDebugTrace(0, file, line, str); }
void WINAPI CSalamatrixCompatDebug::TraceIW(const WCHAR*, int, const WCHAR*) {}
void WINAPI CSalamatrixCompatDebug::TraceE(const char* file, int line, const char* str) { SalamatrixSallyDebugTrace(1, file, line, str); }
void WINAPI CSalamatrixCompatDebug::TraceEW(const WCHAR*, int, const WCHAR*) {}
void WINAPI CSalamatrixCompatDebug::TraceAttachThread(HANDLE, unsigned) {}
void WINAPI CSalamatrixCompatDebug::TraceSetThreadName(const char*) {}
void WINAPI CSalamatrixCompatDebug::TraceSetThreadNameW(const WCHAR*) {}
unsigned WINAPI CSalamatrixCompatDebug::CallWithCallStack(unsigned(WINAPI* threadBody)(void*), void* param)
{
    return threadBody != NULL ? threadBody(param) : 0;
}
void WINAPI CSalamatrixCompatDebug::Push(const char*, va_list, CCallStackMsgContext*, BOOL) {}
void WINAPI CSalamatrixCompatDebug::Pop(CCallStackMsgContext*) {}
void WINAPI CSalamatrixCompatDebug::SetThreadNameInVC(const char*) {}
void WINAPI CSalamatrixCompatDebug::SetThreadNameInVCAndTrace(const char*) {}
void WINAPI CSalamatrixCompatDebug::TraceConnectToServer() {}
void WINAPI CSalamatrixCompatDebug::AddModuleWithPossibleMemoryLeaks(const char*) {}

BOOL WINAPI CSalamatrixCompatRegistry::ClearKey(HKEY key) { return SalamatrixSallyRegistryClearKey(key); }
BOOL WINAPI CSalamatrixCompatRegistry::CreateKey(HKEY key, const char* name, HKEY& createdKey)
{
    return SalamatrixSallyRegistryCreateKey(key, name, &createdKey);
}
BOOL WINAPI CSalamatrixCompatRegistry::OpenKey(HKEY key, const char* name, HKEY& openedKey)
{
    return SalamatrixSallyRegistryOpenKey(key, name, &openedKey);
}
void WINAPI CSalamatrixCompatRegistry::CloseKey(HKEY key) { SalamatrixSallyRegistryCloseKey(key); }
BOOL WINAPI CSalamatrixCompatRegistry::DeleteKey(HKEY key, const char* name) { return SalamatrixSallyRegistryDeleteKey(key, name); }
BOOL WINAPI CSalamatrixCompatRegistry::GetValue(HKEY key, const char* name, DWORD type, void* buffer, DWORD bufferSize)
{
    return SalamatrixSallyRegistryGetValue(key, name, type, buffer, bufferSize);
}
BOOL WINAPI CSalamatrixCompatRegistry::SetValue(HKEY key, const char* name, DWORD type, const void* data, DWORD dataSize)
{
    return SalamatrixSallyRegistrySetValue(key, name, type, data, dataSize);
}
BOOL WINAPI CSalamatrixCompatRegistry::DeleteValue(HKEY key, const char* name) { return SalamatrixSallyRegistryDeleteValue(key, name); }
BOOL WINAPI CSalamatrixCompatRegistry::GetSize(HKEY key, const char* name, DWORD type, DWORD& bufferSize)
{
    return SalamatrixSallyRegistryGetSize(key, name, type, &bufferSize);
}

void WINAPI CSalamatrixCompatConnect::AddViewer(const char* masks, BOOL force) { SalamatrixSallyConnectAddViewer(masks, force); }
void WINAPI CSalamatrixCompatConnect::AddViewerWithLabel(const char* masks, BOOL force, const char* viewerLabel)
{
    SalamatrixSallyConnectAddViewerWithLabel(masks, force, viewerLabel);
}
void WINAPI CSalamatrixCompatConnect::AddMenuItem(int iconIndex, const char* name, DWORD hotKey, int id, BOOL callGetState,
                                                 DWORD state_or, DWORD state_and, DWORD skillLevel)
{
    SalamatrixSallyConnectAddMenuItem(iconIndex, name, hotKey, id, callGetState, state_or, state_and, skillLevel);
}
void WINAPI CSalamatrixCompatConnect::AddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState,
                                                     DWORD state_or, DWORD state_and, DWORD skillLevel)
{
    SalamatrixSallyConnectAddSubmenuStart(iconIndex, name, id, callGetState, state_or, state_and, skillLevel);
}
void WINAPI CSalamatrixCompatConnect::AddSubmenuEnd() { SalamatrixSallyConnectAddSubmenuEnd(); }
void WINAPI CSalamatrixCompatConnect::SetChangeDriveMenuItem(const char* title, int iconIndex)
{
    SalamatrixSallyConnectSetChangeDriveMenuItem(title, iconIndex);
}
void WINAPI CSalamatrixCompatConnect::SetPluginIcon(int iconIndex) { SalamatrixSallyConnectSetPluginIcon(iconIndex); }
void WINAPI CSalamatrixCompatConnect::SetPluginMenuAndToolbarIcon(int iconIndex)
{
    SalamatrixSallyConnectSetPluginMenuAndToolbarIcon(iconIndex);
}
void WINAPI CSalamatrixCompatConnect::SetIconListForGUI(CGUIIconListAbstract* iconList)
{
    SalamatrixSallyConnectSetIconListForGUI(SalamatrixCompatUnwrapIconList(iconList));
}

int WINAPI CSalamatrixCompatGeneral::ShowMessageBox(const char* text, const char* title, int type)
{
    return SalamatrixSallySalMessageBox(SalamatrixSallyGetMsgBoxParent(), text, title, type == 0 ? MB_OK : type);
}
int WINAPI CSalamatrixCompatGeneral::SalMessageBox(HWND hParent, LPCTSTR lpText, LPCTSTR lpCaption, UINT uType)
{
    return SalamatrixSallySalMessageBox(hParent, lpText, lpCaption, uType);
}
HWND WINAPI CSalamatrixCompatGeneral::GetMsgBoxParent() { return SalamatrixSallyGetMsgBoxParent(); }
HWND WINAPI CSalamatrixCompatGeneral::GetMainWindowHWND() { return SalamatrixSallyGetMainWindowHWND(); }
void* WINAPI CSalamatrixCompatGeneral::Alloc(int size) { return SalamatrixSallyAlloc(size); }
void WINAPI CSalamatrixCompatGeneral::Free(void* ptr) { SalamatrixSallyFree(ptr); }
char* WINAPI CSalamatrixCompatGeneral::DupStr(const char* str) { return SalamatrixSallyDupStr(str); }
void* WINAPI CSalamatrixCompatGeneral::Realloc(void* ptr, int size) { return SalamatrixSallyRealloc(ptr, size); }

BOOL WINAPI CSalamatrixCompatGeneral::GetPanelPath(int panel, char* buffer, int bufferSize, int* type, char** archiveOrFS,
                                                   BOOL convertFSPathToExternal)
{
    return SalamatrixSallyGetPanelPath(panel, buffer, bufferSize, type, archiveOrFS, convertFSPathToExternal);
}
void WINAPI CSalamatrixCompatGeneral::GetPluginFSName(char* buf, int fsNameIndex)
{
    SalamatrixSallyGetPluginFSName(buf, fsNameIndex);
}

static const CFileData* GetPanelItemCommon(int kind, int panel, int* index, BOOL* isDir)
{
    SalamatrixBridgeFile bridge;
    void* sallyFile = NULL;
    if (!SalamatrixSallyGetPanelItem(kind, panel, index, isDir, &bridge, &sallyFile))
        return NULL;
    SalamatrixCompatReleaseFileData(g_panelFile);
    SalamatrixCompatFillFileData(g_panelFile, bridge);
    g_panelSallyFile = sallyFile;
    return &g_panelFile;
}
const CFileData* WINAPI CSalamatrixCompatGeneral::GetPanelFocusedItem(int panel, BOOL* isDir)
{
    return GetPanelItemCommon(SALAMATRIX_PANEL_ITEM_FOCUSED, panel, NULL, isDir);
}
const CFileData* WINAPI CSalamatrixCompatGeneral::GetPanelItem(int panel, int* index, BOOL* isDir)
{
    return GetPanelItemCommon(SALAMATRIX_PANEL_ITEM_INDEXED, panel, index, isDir);
}
const CFileData* WINAPI CSalamatrixCompatGeneral::GetPanelSelectedItem(int panel, int* index, BOOL* isDir)
{
    return GetPanelItemCommon(SALAMATRIX_PANEL_ITEM_SELECTED, panel, index, isDir);
}
int WINAPI CSalamatrixCompatGeneral::GetSourcePanel() { return SalamatrixSallyGetSourcePanel(); }
DWORD WINAPI CSalamatrixCompatGeneral::GetIconLRFlags() { return SalamatrixSallyGetIconLRFlags(); }
char* WINAPI CSalamatrixCompatGeneral::LoadStr(HINSTANCE module, int resID)
{
    g_loadStr.assign(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
    if (!SalamatrixSallyLoadStr(module, resID, &g_loadStr[0], SALAMATRIX_HOST_PATH_CHARS))
        g_loadStr[0] = 0;
    return &g_loadStr[0];
}
WCHAR* WINAPI CSalamatrixCompatGeneral::LoadStrW(HINSTANCE module, int resID)
{
    g_loadStrW.assign(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
    if (!SalamatrixSallyLoadStrW(module, resID, &g_loadStrW[0], SALAMATRIX_HOST_PATH_CHARS))
        g_loadStrW[0] = 0;
    return &g_loadStrW[0];
}
BOOL WINAPI CSalamatrixCompatGeneral::GetConfigParameter(int paramID, void* buffer, int bufferSize, int* type)
{
    return SalamatrixSallyGetConfigParameter(paramID, buffer, bufferSize, type);
}
COLORREF WINAPI CSalamatrixCompatGeneral::GetCurrentColor(int color) { return SalamatrixSallyGetCurrentColor(color); }
BOOL WINAPI CSalamatrixCompatGeneral::SetFlagLoadOnSalamanderStart(BOOL start)
{
    return SalamatrixSallySetFlagLoadOnSalamanderStart(start);
}
BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPath(int panel, const char* path, int* failReason, int, const char*, BOOL)
{
    return SalamatrixSallyChangePanelPath(panel, path, failReason);
}
BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToDisk(int panel, const char* path, int* failReason, int, const char*)
{
    return SalamatrixSallyChangePanelPathToDisk(panel, path, failReason);
}
BOOL WINAPI CSalamatrixCompatGeneral::ChangePanelPathToPluginFS(int panel, const char* fsName, const char* fsUserPart,
                                                               int* failReason, int suggestedTopIndex,
                                                               const char* suggestedFocusName, BOOL forceUpdate,
                                                               BOOL convertPathToInternal)
{
    return SalamatrixSallyChangePanelPathToPluginFS(panel, fsName, fsUserPart, failReason, suggestedTopIndex,
                                                    suggestedFocusName, forceUpdate, convertPathToInternal);
}
BOOL WINAPI CSalamatrixCompatGeneral::CloseDetachedFS(HWND parent, CPluginFSInterfaceAbstract* detachedFS)
{
    return SalamatrixSallyCloseDetachedFS(parent, detachedFS);
}
void WINAPI CSalamatrixCompatGeneral::PostRefreshPanelFS(CPluginFSInterfaceAbstract* modifiedFS, BOOL focusFirstNewItem)
{
    SalamatrixSallyPostRefreshPanelFS(modifiedFS, focusFirstNewItem);
}
void WINAPI CSalamatrixCompatGeneral::PostPluginMenuChanged() { SalamatrixSallyPostPluginMenuChanged(); }
void WINAPI CSalamatrixCompatGeneral::RefreshPanelPath(int panel, BOOL forceRefresh, BOOL focusFirstNewItem)
{
    SalamatrixSallyRefreshPanelPath(panel, forceRefresh, focusFirstNewItem);
}
int WINAPI CSalamatrixCompatGeneral::StartThrobber(int panel, const char* tooltip, int delay)
{
    return SalamatrixSallyStartThrobber(panel, tooltip, delay);
}
BOOL WINAPI CSalamatrixCompatGeneral::StopThrobber(int id) { return SalamatrixSallyStopThrobber(id); }
BOOL WINAPI CSalamatrixCompatGeneral::AddPluginFSTimer(int timeout, CPluginFSInterfaceAbstract* timerOwner, DWORD timerParam)
{
    return SalamatrixSallyAddPluginFSTimer(timeout, timerOwner, timerParam);
}
BOOL WINAPI CSalamatrixCompatGeneral::DuplicateAmpersands(char* buffer, int bufferSize)
{
    return SalamatrixSallyDuplicateAmpersands(buffer, bufferSize);
}
char* WINAPI CSalamatrixCompatGeneral::PrintDiskSize(char* buf, const CQuadWord& size, int mode)
{
    return SalamatrixSallyPrintDiskSize(buf, size.Value, mode);
}
BOOL WINAPI CSalamatrixCompatGeneral::CopyTextToClipboard(const char* text, int textLen, BOOL showEcho, HWND echoParent)
{
    return SalamatrixSallyCopyTextToClipboard(text, textLen, showEcho, echoParent);
}
BOOL WINAPI CSalamatrixCompatGeneral::CopyTextToClipboardW(const wchar_t* text, int textLen, BOOL showEcho, HWND echoParent)
{
    return SalamatrixSallyCopyTextToClipboardW(text, textLen, showEcho, echoParent);
}
BOOL WINAPI CSalamatrixCompatGeneral::SafeGetOpenFileName(LPOPENFILENAME lpofn) { return SalamatrixSallySafeGetOpenFileName(lpofn); }
BOOL WINAPI CSalamatrixCompatGeneral::SafeGetSaveFileName(LPOPENFILENAME lpofn) { return SalamatrixSallySafeGetSaveFileName(lpofn); }
BOOL WINAPI CSalamatrixCompatGeneral::AgreeMask(const char* filename, const char* mask, BOOL hasExtension)
{
    return SalamatrixSallyAgreeMask(filename, mask, hasExtension);
}
BOOL WINAPI CSalamatrixCompatGeneral::GetPanelSelection(int panel, int* selectedFiles, int* selectedDirs)
{
    return SalamatrixSallyGetPanelSelection(panel, selectedFiles, selectedDirs);
}
void WINAPI CSalamatrixCompatGeneral::SelectPanelItem(int panel, const CFileData* file, BOOL select)
{
    SalamatrixSallySelectPanelItem(panel, file == &g_panelFile ? g_panelSallyFile : const_cast<CFileData*>(file), select);
}
void WINAPI CSalamatrixCompatGeneral::SelectAllPanelItems(int panel, BOOL select, BOOL repaint)
{
    SalamatrixSallySelectAllPanelItems(panel, select, repaint);
}
void WINAPI CSalamatrixCompatGeneral::SetPanelFocusedItem(int panel, const CFileData* file, BOOL partVis)
{
    SalamatrixSallySetPanelFocusedItem(panel, file == &g_panelFile ? g_panelSallyFile : const_cast<CFileData*>(file), partVis);
}
void WINAPI CSalamatrixCompatGeneral::RepaintChangedItems(int panel) { SalamatrixSallyRepaintChangedItems(panel); }
BOOL WINAPI CSalamatrixCompatGeneral::GetSalamanderCommand(int salCmd, char* nameBuf, int nameBufSize, BOOL* enabled, int* type)
{
    return SalamatrixSallyGetSalamanderCommand(salCmd, nameBuf, nameBufSize, enabled, type);
}
void WINAPI CSalamatrixCompatGeneral::PostSalamanderCommand(int salCmd) { SalamatrixSallyPostSalamanderCommand(salCmd); }
void WINAPI CSalamatrixCompatGeneral::PostChangeOnPathNotification(const char* path, BOOL includingSubdirs)
{
    SalamatrixSallyPostChangeOnPathNotification(path, includingSubdirs);
}
BOOL WINAPI CSalamatrixCompatGeneral::FileExists(const char* fileName) { return SalamatrixSallyFileExists(fileName); }
DWORD WINAPI CSalamatrixCompatGeneral::SalGetFileAttributes(const char* fileName)
{
    return SalamatrixSallySalGetFileAttributes(fileName);
}
BOOL WINAPI CSalamatrixCompatGeneral::SalPathAppend(char* path, const char* name, int pathSize)
{
    return SalamatrixSallySalPathAppend(path, name, pathSize);
}
const char* WINAPI CSalamatrixCompatGeneral::SalPathFindFileName(const char* path)
{
    return SalamatrixSallySalPathFindFileName(path);
}
char* WINAPI CSalamatrixCompatGeneral::GetErrorText(int err, char* buf, int bufSize)
{
    return SalamatrixSallyGetErrorText(err, buf, bufSize);
}
void WINAPI CSalamatrixCompatGeneral::MultiMonCenterWindow(HWND hWindow, HWND hByWnd, BOOL findTopWindow)
{
    SalamatrixSallyMultiMonCenterWindow(hWindow, hByWnd, findTopWindow);
}

BOOL WINAPI CSalamatrixCompatGeneral::RegisterService(const char* serviceId, DWORD version, void* serviceInterface, const char* providerName)
{
    return RegisterServiceOwned(serviceId, version, serviceInterface, providerName, NULL);
}
BOOL WINAPI CSalamatrixCompatGeneral::UnregisterService(const char* serviceId, void* serviceInterface)
{
    return UnregisterServiceOwned(serviceId, serviceInterface, NULL);
}
BOOL WINAPI CSalamatrixCompatGeneral::QueryService(const CSalamanderServiceQuery* query, CSalamanderServiceResult* result)
{
    if (result != NULL)
        memset(result, 0, sizeof(*result));
    if (query == NULL)
        return FALSE;
    void* iface = NULL;
    DWORD version = 0;
    const char* provider = NULL;
    if (!SalamatrixLookupLocalService(query->ServiceId, query->MinimumVersion, &iface, &version, &provider))
        return FALSE;
    if (result != NULL)
    {
        result->Interface = iface;
        result->Version = version;
        result->ProviderName = provider;
    }
    return TRUE;
}
BOOL WINAPI CSalamatrixCompatGeneral::RegisterServiceOwned(const char* serviceId, DWORD version, void* serviceInterface,
                                                          const char* providerName, void* providerOwner)
{
    return SalamatrixRegisterLocalService(serviceId, version, serviceInterface, providerName, providerOwner);
}
BOOL WINAPI CSalamatrixCompatGeneral::UnregisterServiceOwned(const char* serviceId, void* serviceInterface, void* providerOwner)
{
    return SalamatrixUnregisterLocalService(serviceId, serviceInterface, providerOwner);
}
BOOL WINAPI CSalamatrixCompatGeneral::AcquireService(const char* serviceId, void* serviceInterface, void* consumerOwner)
{
    return SalamatrixAcquireLocalService(serviceId, serviceInterface, consumerOwner);
}
BOOL WINAPI CSalamatrixCompatGeneral::ReleaseService(const char* serviceId, void* serviceInterface, void* consumerOwner)
{
    return SalamatrixReleaseLocalService(serviceId, serviceInterface, consumerOwner);
}

BOOL WINAPI CSalamatrixCompatGeneral::InvokeOnMainThread(SalamanderMainThreadCallback callback, void* context, DWORD timeoutMs)
{
    SalamatrixCompatEnsureMainThreadWindow();
    if (g_invokeWindow == NULL || callback == NULL)
        return FALSE;
    if (GetWindowThreadProcessId(g_invokeWindow, NULL) == GetCurrentThreadId())
        return callback(context);
    DWORD_PTR result = 0;
    if (timeoutMs == 0 || timeoutMs == INFINITE)
        return SendMessage(g_invokeWindow, WM_SALAMATRIX_INVOKE, reinterpret_cast<WPARAM>(callback),
                           reinterpret_cast<LPARAM>(context)) != 0;
    return SendMessageTimeout(g_invokeWindow, WM_SALAMATRIX_INVOKE, reinterpret_cast<WPARAM>(callback),
                              reinterpret_cast<LPARAM>(context), SMTO_ABORTIFHUNG, timeoutMs, &result) != 0 &&
           result != 0;
}

int WINAPI CSalamatrixCompatGeneral::GetPanelTabCount(int side)
{
    int type = 0;
    return SalamatrixSallyGetPanelPath(side, NULL, 0, &type, NULL, FALSE) ? 1 : 0;
}
BOOL WINAPI CSalamatrixCompatGeneral::GetPanelTabInfo(int side, int index, CSalamanderPanelTabInfo* info)
{
    if (info == NULL || index != 0 || GetPanelTabCount(side) == 0)
        return FALSE;
    info->TabId = static_cast<ULONGLONG>(side);
    info->Side = side;
    info->Index = 0;
    SalamatrixSallyGetPanelPath(side, NULL, 0, &info->PathType, NULL, FALSE);
    info->Flags = PANEL_TAB_FLAG_ACTIVE_ON_SIDE;
    if (SalamatrixSallyGetSourcePanel() == side)
        info->Flags |= PANEL_TAB_FLAG_SOURCE;
    return TRUE;
}
BOOL WINAPI CSalamatrixCompatGeneral::GetPanelTabPath(ULONGLONG tabId, char* buffer, int bufferSize, int* pathType)
{
    return GetPanelPath(static_cast<int>(tabId), buffer, bufferSize, pathType, NULL, FALSE);
}
BOOL WINAPI CSalamatrixCompatGeneral::ActivatePanelTab(ULONGLONG, BOOL) { return TRUE; }
BOOL WINAPI CSalamatrixCompatGeneral::CreatePanelTab(int, const char*, int, ULONGLONG*) { return FALSE; }
BOOL WINAPI CSalamatrixCompatGeneral::ClosePanelTabById(ULONGLONG) { return FALSE; }
BOOL WINAPI CSalamatrixCompatGeneral::ReorderPanelTab(ULONGLONG, int) { return FALSE; }
BOOL WINAPI CSalamatrixCompatGeneral::MovePanelTab(ULONGLONG, int, int) { return FALSE; }
BOOL WINAPI CSalamatrixCompatGeneral::SetPanelsDetached(BOOL) { return FALSE; }

BOOL WINAPI CSalamatrixCompatGeneral::RegisterToolbarButton(const CSalamanderToolbarButton* button)
{
    if (button == NULL)
        return FALSE;
    g_toolbarTitles[button->CommandId] = button->Title != NULL ? button->Title : "";
    g_toolbarOrder[g_toolbarCount++] = button->CommandId;
    if (button->MenuItems != NULL)
    {
        for (int i = 0; i < button->MenuItemCount; ++i)
        {
            g_toolbarTitles[button->MenuItems[i].CommandId] =
                button->MenuItems[i].Title != NULL ? button->MenuItems[i].Title : "";
            g_toolbarOrder[g_toolbarCount++] = button->MenuItems[i].CommandId;
        }
    }
    SalamatrixSallyPostPluginMenuChanged();
    return TRUE;
}
BOOL WINAPI CSalamatrixCompatGeneral::UnregisterToolbarButton(int commandId)
{
    g_toolbarTitles.erase(commandId);
    return TRUE;
}
int SalamatrixCompatToolbarCommandCount(void) { return g_toolbarCount; }
BOOL SalamatrixCompatToolbarCommand(int index, int* commandId, char* title, int titleSize)
{
    std::map<int, int>::iterator order = g_toolbarOrder.find(index);
    if (order == g_toolbarOrder.end())
        return FALSE;
    if (commandId != NULL)
        *commandId = order->second;
    if (title != NULL && titleSize > 0)
        strncpy_s(title, static_cast<size_t>(titleSize), g_toolbarTitles[order->second].c_str(), _TRUNCATE);
    return TRUE;
}

int WINAPI CSalamatrixCompatGeneral::RegisterPanelColumnDefinition(const char*, const char*, const char*, const char*, const char*)
{
    return -1;
}
CSalamanderForOperationsAbstract* WINAPI CSalamatrixCompatGeneral::GetSalamanderForOperations(HWND)
{
    return &g_fallbackOperations;
}
BOOL WINAPI CSalamatrixCompatGeneral::OpenFileInConfiguredViewer(HWND, const char* fileName)
{
    if (fileName == NULL)
        return FALSE;
    return reinterpret_cast<INT_PTR>(ShellExecuteW(NULL, L"open", Utf8ToWideLocal(fileName).c_str(), NULL, NULL, SW_SHOWNORMAL)) > 32;
}

BOOL WINAPI CSalamatrixCompatGeneral::LookupFileIconPng(const char* path, int sizePixels, BOOL fallbackToDefault, BOOL directoryHint,
                                                       BYTE** pngBytes, DWORD* pngSize, int* width, int* height, BOOL* usedFallback)
{
    if (pngBytes != NULL)
        *pngBytes = NULL;
    if (pngSize != NULL)
        *pngSize = 0;
    EnsureGdiplus();
    SHFILEINFOW info;
    memset(&info, 0, sizeof(info));
    UINT flags = SHGFI_ICON | (sizePixels > 16 ? SHGFI_LARGEICON : SHGFI_SMALLICON);
    if (directoryHint)
        flags |= SHGFI_USEFILEATTRIBUTES;
    if (SHGetFileInfoW(Utf8ToWideLocal(path).c_str(), directoryHint ? FILE_ATTRIBUTE_DIRECTORY : 0, &info, sizeof(info), flags) == 0 ||
        info.hIcon == NULL)
    {
        if (!fallbackToDefault)
            return FALSE;
        info.hIcon = LoadIcon(NULL, directoryHint ? IDI_APPLICATION : IDI_APPLICATION);
        if (usedFallback != NULL)
            *usedFallback = TRUE;
    }
    else if (usedFallback != NULL)
        *usedFallback = FALSE;
    Gdiplus::Bitmap bitmap(info.hIcon);
    DestroyIcon(info.hIcon);
    CLSID clsid;
    if (GetEncoderClsid(L"image/png", &clsid) < 0)
        return FALSE;
    IStream* stream = NULL;
    if (CreateStreamOnHGlobal(NULL, TRUE, &stream) != S_OK)
        return FALSE;
    if (bitmap.Save(stream, &clsid, NULL) != Gdiplus::Ok)
    {
        stream->Release();
        return FALSE;
    }
    HGLOBAL global = NULL;
    GetHGlobalFromStream(stream, &global);
    SIZE_T size = GlobalSize(global);
    void* data = GlobalLock(global);
    BYTE* copy = static_cast<BYTE*>(malloc(size));
    if (copy != NULL && data != NULL)
        memcpy(copy, data, size);
    GlobalUnlock(global);
    stream->Release();
    if (copy == NULL)
        return FALSE;
    if (pngBytes != NULL)
        *pngBytes = copy;
    else
        free(copy);
    if (pngSize != NULL)
        *pngSize = static_cast<DWORD>(size);
    if (width != NULL)
        *width = sizePixels;
    if (height != NULL)
        *height = sizePixels;
    return TRUE;
}

void WINAPI CSalamatrixCompatGeneral::CopyMovePaths(BOOL copy, const wchar_t* const* paths, int pathCount,
                                                   const wchar_t* destination, CSalamanderPathOperationResult* result)
{
    int accepted = 0, rejected = 0;
    for (int i = 0; i < pathCount; ++i)
    {
        if (paths == NULL || paths[i] == NULL || destination == NULL)
        {
            ++rejected;
            continue;
        }
        const wchar_t* name = wcsrchr(paths[i], L'\\');
        std::wstring target = std::wstring(destination) + L"\\" + (name != NULL ? name + 1 : paths[i]);
        if (RecurseCopy(paths[i], target, !copy))
            ++accepted;
        else
            ++rejected;
    }
    FillPathResult(result, rejected == 0 ? SAL_PATHOP_OK : SAL_PATHOP_ERROR, accepted, rejected, TRUE);
}
void WINAPI CSalamatrixCompatGeneral::DeletePaths(const wchar_t* const* paths, int pathCount, BOOL permanent,
                                                 CSalamanderPathOperationResult* result)
{
    int accepted = 0, rejected = 0;
    for (int i = 0; i < pathCount; ++i)
    {
        if (paths == NULL || paths[i] == NULL)
        {
            ++rejected;
            continue;
        }
        BOOL ok = FALSE;
        if (!permanent)
        {
            std::wstring from = paths[i];
            from.push_back(L'\0');
            SHFILEOPSTRUCTW op;
            memset(&op, 0, sizeof(op));
            op.wFunc = FO_DELETE;
            op.pFrom = from.c_str();
            op.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_SILENT;
            ok = SHFileOperationW(&op) == 0;
        }
        else
            ok = RecurseDelete(paths[i]);
        if (ok)
            ++accepted;
        else
            ++rejected;
    }
    FillPathResult(result, rejected == 0 ? SAL_PATHOP_OK : SAL_PATHOP_ERROR, accepted, rejected, TRUE);
}
void WINAPI CSalamatrixCompatGeneral::RenamePath(const wchar_t* path, const wchar_t* newName, CSalamanderPathOperationResult* result)
{
    if (path == NULL || newName == NULL)
    {
        FillPathResult(result, SAL_PATHOP_ERROR, 0, 1, TRUE);
        return;
    }
    std::wstring target(path);
    size_t slash = target.find_last_of(L"\\/");
    if (slash != std::wstring::npos)
        target.resize(slash + 1);
    else
        target.clear();
    target += newName;
    BOOL ok = MoveFileW(path, target.c_str());
    FillPathResult(result, ok ? SAL_PATHOP_OK : SAL_PATHOP_ERROR, ok ? 1 : 0, ok ? 0 : 1, TRUE);
}
void WINAPI CSalamatrixCompatGeneral::CreateDirectoryPath(const wchar_t* path, CSalamanderPathOperationResult* result)
{
    BOOL ok = path != NULL && (CreateDirectoryW(path, NULL) || GetLastError() == ERROR_ALREADY_EXISTS);
    FillPathResult(result, ok ? SAL_PATHOP_OK : SAL_PATHOP_ERROR, ok ? 1 : 0, ok ? 0 : 1, TRUE);
}
void WINAPI CSalamatrixCompatGeneral::DeletePathsWithPanelProgress(const wchar_t* const* paths, int pathCount, BOOL invertRecycleBin,
                                                                  CSalamanderPathOperationResult* result)
{
    DeletePaths(paths, pathCount, invertRecycleBin, result);
}
DWORD WINAPI CSalamatrixCompatGeneral::CopyDirectoryTreeElevated(HWND, const wchar_t* sourceDirectory, const wchar_t* targetDirectory)
{
    return RecurseCopy(sourceDirectory != NULL ? sourceDirectory : L"", targetDirectory != NULL ? targetDirectory : L"", FALSE)
               ? ERROR_SUCCESS
               : GetLastError();
}

int WINAPI CSalamatrixCompatGeneral::QueryFileLockingProcesses(const wchar_t*, CSalamanderLockingProcess*, int)
{
    return 0;
}
DWORD WINAPI CSalamatrixCompatGeneral::BeginElevatedRead(const wchar_t* const*, int, HWND) { return ERROR_SUCCESS; }
void WINAPI CSalamatrixCompatGeneral::EndElevatedRead() {}

DWORD WINAPI CSalamatrixCompatGeneral::ListDirectoryPage(const wchar_t* path, int offset, int limit, WIN32_FIND_DATAW* items,
                                                        int* returned, int* total)
{
    if (returned != NULL)
        *returned = 0;
    if (total != NULL)
        *total = 0;
    if (path == NULL)
        return ERROR_INVALID_PARAMETER;
    std::wstring spec = path;
    if (!spec.empty() && spec.back() != L'\\')
        spec += L'\\';
    spec += L'*';
    WIN32_FIND_DATAW find;
    HANDLE handle = FindFirstFileW(spec.c_str(), &find);
    if (handle == INVALID_HANDLE_VALUE)
        return GetLastError();
    int index = 0, stored = 0;
    do
    {
        if (wcscmp(find.cFileName, L".") == 0 || wcscmp(find.cFileName, L"..") == 0)
            continue;
        if (index >= offset && (limit <= 0 || stored < limit) && items != NULL)
            items[stored++] = find;
        ++index;
    } while (FindNextFileW(handle, &find));
    FindClose(handle);
    if (returned != NULL)
        *returned = stored;
    if (total != NULL)
        *total = index;
    return ERROR_SUCCESS;
}

DWORD WINAPI CSalamatrixCompatGeneral::HashFileSha256(const wchar_t* path, BYTE hash[32], ULONGLONG* size, BOOL* usedElevation)
{
    if (usedElevation != NULL)
        *usedElevation = FALSE;
    if (path == NULL || hash == NULL)
        return ERROR_INVALID_PARAMETER;
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();
    BCRYPT_ALG_HANDLE alg = NULL;
    BCRYPT_HASH_HANDLE hasher = NULL;
    DWORD objectSize = 0, dataSize = 0;
    DWORD status = ERROR_SUCCESS;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0) != 0 ||
        BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&objectSize), sizeof(objectSize), &dataSize, 0) != 0)
        status = GetLastError();
    std::vector<BYTE> object(objectSize);
    if (status == ERROR_SUCCESS && BCryptCreateHash(alg, &hasher, &object[0], objectSize, NULL, 0, 0) != 0)
        status = GetLastError();
    ULONGLONG total = 0;
    BYTE buffer[64 * 1024];
    DWORD read = 0;
    while (status == ERROR_SUCCESS && ReadFile(file, buffer, sizeof(buffer), &read, NULL) && read > 0)
    {
        if (BCryptHashData(hasher, buffer, read, 0) != 0)
            status = GetLastError();
        total += read;
    }
    if (status == ERROR_SUCCESS && BCryptFinishHash(hasher, hash, 32, 0) != 0)
        status = GetLastError();
    if (hasher != NULL)
        BCryptDestroyHash(hasher);
    if (alg != NULL)
        BCryptCloseAlgorithmProvider(alg, 0);
    CloseHandle(file);
    if (size != NULL)
        *size = total;
    return status;
}

void* WINAPI CSalamatrixCompatGeneral::OpenOperationProgress(const char* title) { return OpenProgressWindow(title); }
void* WINAPI CSalamatrixCompatGeneral::OpenOperationProgressEx(const char* title, BOOL) { return OpenProgressWindow(title); }
BOOL WINAPI CSalamatrixCompatGeneral::UpdateOperationProgress(void* session, const char*, const char*, const char*, const char*,
                                                             unsigned __int64 fileDone, unsigned __int64 fileTotal,
                                                             unsigned __int64 totalDone, unsigned __int64 totalSize)
{
    CompatProgressSession* progress = static_cast<CompatProgressSession*>(session);
    PumpProgress(progress);
    if (progress != NULL && progress->Bar != NULL && totalSize > 0)
        SendMessage(progress->Bar, PBM_SETPOS, static_cast<WPARAM>((totalDone * 1000) / totalSize), 0);
    UNREFERENCED_PARAMETER(fileDone);
    UNREFERENCED_PARAMETER(fileTotal);
    return progress == NULL || !progress->Cancelled;
}
BOOL WINAPI CSalamatrixCompatGeneral::UpdateOperationProgressStatus(void* session, const char* status)
{
    CompatProgressSession* progress = static_cast<CompatProgressSession*>(session);
    if (progress != NULL && progress->Window != NULL && status != NULL)
        SetWindowTextW(progress->Window, Utf8ToWideLocal(status).c_str());
    PumpProgress(progress);
    return progress == NULL || !progress->Cancelled;
}
BOOL WINAPI CSalamatrixCompatGeneral::OperationProgressPaused(void* session)
{
    CompatProgressSession* progress = static_cast<CompatProgressSession*>(session);
    PumpProgress(progress);
    return progress != NULL && progress->Paused;
}
BOOL WINAPI CSalamatrixCompatGeneral::OperationProgressCancelled(void* session)
{
    CompatProgressSession* progress = static_cast<CompatProgressSession*>(session);
    PumpProgress(progress);
    return progress != NULL && progress->Cancelled;
}
void WINAPI CSalamatrixCompatGeneral::CloseOperationProgress(void* session)
{
    CompatProgressSession* progress = static_cast<CompatProgressSession*>(session);
    if (progress == NULL)
        return;
    if (progress->Window != NULL)
        DestroyWindow(progress->Window);
    delete progress;
}

// Plugin forwarding ---------------------------------------------------------

static CPluginInterfaceAbstract* Plugin(void* compat) { return static_cast<CPluginInterfaceAbstract*>(compat); }
static CPluginDataInterfaceAbstract* PluginData(void* compat) { return static_cast<CPluginDataInterfaceAbstract*>(compat); }
static CPluginFSInterfaceAbstract* FileSystem(void* compat) { return static_cast<CPluginFSInterfaceAbstract*>(compat); }
static CPluginInterfaceForFSAbstract* FileSystemInterface(void* compat)
{
    return static_cast<CPluginInterfaceForFSAbstract*>(compat);
}

void SalamatrixCompatPluginAbout(void* compat, HWND parent) { Plugin(compat)->About(parent); }
BOOL SalamatrixCompatPluginRelease(void* compat, HWND parent, BOOL force) { return Plugin(compat)->Release(parent, force); }
void SalamatrixCompatPluginLoadConfiguration(void* compat, HWND parent, HKEY regKey)
{
    Plugin(compat)->LoadConfiguration(parent, regKey, &SalamatrixCompatRegistry);
}
void SalamatrixCompatPluginSaveConfiguration(void* compat, HWND parent, HKEY regKey)
{
    Plugin(compat)->SaveConfiguration(parent, regKey, &SalamatrixCompatRegistry);
}
void SalamatrixCompatPluginConfiguration(void* compat, HWND parent) { Plugin(compat)->Configuration(parent); }
void SalamatrixCompatPluginConnect(void* compat, HWND parent) { Plugin(compat)->Connect(parent, &SalamatrixCompatConnect); }
void SalamatrixCompatPluginReleasePluginDataInterface(void* compat, void* pluginData)
{
    Plugin(compat)->ReleasePluginDataInterface(static_cast<CPluginDataInterfaceAbstract*>(pluginData));
}
void* SalamatrixCompatPluginGetInterfaceForViewer(void* compat) { return Plugin(compat)->GetInterfaceForViewer(); }
void* SalamatrixCompatPluginGetInterfaceForMenuExt(void* compat) { return Plugin(compat)->GetInterfaceForMenuExt(); }
void* SalamatrixCompatPluginGetInterfaceForFS(void* compat) { return Plugin(compat)->GetInterfaceForFS(); }
void SalamatrixCompatPluginEvent(void* compat, int event, DWORD param) { Plugin(compat)->Event(event, param); }
void SalamatrixCompatPluginClearHistory(void* compat, HWND parent) { Plugin(compat)->ClearHistory(parent); }
void SalamatrixCompatPluginAcceptChangeOnPathNotification(void* compat, const char* path, BOOL includingSubdirs)
{
    Plugin(compat)->AcceptChangeOnPathNotification(path, includingSubdirs);
}
void SalamatrixCompatPluginPasswordManagerEvent(void* compat, HWND parent, int event)
{
    Plugin(compat)->PasswordManagerEvent(parent, event);
}

BOOL SalamatrixCompatPluginDataCallReleaseForFiles(void* compat) { return PluginData(compat)->CallReleaseForFiles(); }
BOOL SalamatrixCompatPluginDataCallReleaseForDirs(void* compat) { return PluginData(compat)->CallReleaseForDirs(); }
void SalamatrixCompatPluginDataRelease(void* compat, SalamatrixBridgeFile* file, BOOL isDir)
{
    CFileData data;
    if (FileFromBridge(file, data) != NULL)
    {
        PluginData(compat)->ReleasePluginData(data, isDir);
        if (file != NULL)
            file->PluginData = data.PluginData;
    }
    else if (file != NULL)
        file->PluginData = 0;
    SalamatrixCompatReleaseFileData(data);
}
void SalamatrixCompatPluginDataGetFileDataForUpDir(void* compat, const char* archivePath, SalamatrixBridgeFile* file)
{
    CFileData data;
    FileFromBridge(file, data);
    PluginData(compat)->GetFileDataForUpDir(archivePath, data);
    if (file != NULL)
        file->PluginData = data.PluginData;
    SalamatrixCompatReleaseFileData(data);
}
BOOL SalamatrixCompatPluginDataGetFileDataForNewDir(void* compat, const char* dirName, SalamatrixBridgeFile* file)
{
    CFileData data;
    FileFromBridge(file, data);
    BOOL ok = PluginData(compat)->GetFileDataForNewDir(dirName, data);
    if (file != NULL)
        file->PluginData = data.PluginData;
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
HIMAGELIST SalamatrixCompatPluginDataGetSimplePluginIcons(void* compat, int iconSize)
{
    return PluginData(compat)->GetSimplePluginIcons(iconSize);
}
BOOL SalamatrixCompatPluginDataHasSimplePluginIcon(void* compat, SalamatrixBridgeFile* file, BOOL isDir)
{
    CFileData data;
    FileFromBridge(file, data);
    BOOL ok = PluginData(compat)->HasSimplePluginIcon(data, isDir);
    if (file != NULL)
        file->PluginData = data.PluginData;
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
HICON SalamatrixCompatPluginDataGetPluginIcon(void* compat, const SalamatrixBridgeFile* file, int iconSize, BOOL* destroyIcon)
{
    CFileData data;
    BOOL destroy = FALSE;
    HICON icon = PluginData(compat)->GetPluginIcon(FileFromBridge(file, data), iconSize, destroy);
    if (destroyIcon != NULL)
        *destroyIcon = destroy;
    SalamatrixCompatReleaseFileData(data);
    return icon;
}
int SalamatrixCompatPluginDataCompareFilesFromFS(void* compat, const SalamatrixBridgeFile* file1, const SalamatrixBridgeFile* file2)
{
    CFileData a, b;
    int result = PluginData(compat)->CompareFilesFromFS(FileFromBridge(file1, a), FileFromBridge(file2, b));
    SalamatrixCompatReleaseFileData(a);
    SalamatrixCompatReleaseFileData(b);
    return result;
}
void SalamatrixCompatPluginDataSetupView(void* compat, BOOL leftPanel, void* sallyView, const char* archivePath,
                                         const SalamatrixBridgeFile* upperDir)
{
    CFileData upper;
    PluginData(compat)->SetupView(leftPanel, static_cast<CSalamanderViewAbstract*>(sallyView), archivePath,
                                  FileFromBridge(upperDir, upper));
    SalamatrixCompatReleaseFileData(upper);
}
void SalamatrixCompatPluginDataColumnFixedWidthShouldChange(void* compat, BOOL leftPanel, const SalamatrixBridgeColumn* column, int newFixedWidth)
{
    CColumn local = {};
    if (column != NULL)
    {
        strncpy_s(local.Name, column->Name, _TRUNCATE);
        local.CustomData = column->CustomData;
        local.Width = column->Width;
        local.FixedWidth = column->FixedWidth;
    }
    PluginData(compat)->ColumnFixedWidthShouldChange(leftPanel, column != NULL ? &local : NULL, newFixedWidth);
}
void SalamatrixCompatPluginDataColumnWidthWasChanged(void* compat, BOOL leftPanel, const SalamatrixBridgeColumn* column, int newWidth)
{
    CColumn local = {};
    if (column != NULL)
    {
        strncpy_s(local.Name, column->Name, _TRUNCATE);
        local.CustomData = column->CustomData;
        local.Width = column->Width;
    }
    PluginData(compat)->ColumnWidthWasChanged(leftPanel, column != NULL ? &local : NULL, newWidth);
}
BOOL SalamatrixCompatPluginDataGetInfoLineContent(void* compat, int panel, const SalamatrixBridgeFile* file, BOOL isDir,
                                                  int selectedFiles, int selectedDirs, BOOL displaySize,
                                                  unsigned __int64 selectedSize, char* buffer, DWORD* hotTexts, int* hotCount)
{
    CFileData data;
    CQuadWord size;
    size.Value = selectedSize;
    int count = hotCount != NULL ? *hotCount : 0;
    BOOL ok = PluginData(compat)->GetInfoLineContent(panel, FileFromBridge(file, data), isDir, selectedFiles, selectedDirs,
                                                     displaySize, size, buffer, hotTexts, count);
    if (hotCount != NULL)
        *hotCount = count;
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
BOOL SalamatrixCompatPluginDataCanBeCopiedToClipboard(void* compat) { return PluginData(compat)->CanBeCopiedToClipboard(); }
BOOL SalamatrixCompatPluginDataGetByteSize(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, unsigned __int64* size)
{
    CFileData data;
    CQuadWord value;
    BOOL ok = PluginData(compat)->GetByteSize(FileFromBridge(file, data), isDir, &value);
    if (size != NULL)
        *size = value.Value;
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
BOOL SalamatrixCompatPluginDataGetLastWriteDate(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, SYSTEMTIME* date)
{
    CFileData data;
    BOOL ok = PluginData(compat)->GetLastWriteDate(FileFromBridge(file, data), isDir, date);
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
BOOL SalamatrixCompatPluginDataGetLastWriteTime(void* compat, const SalamatrixBridgeFile* file, BOOL isDir, SYSTEMTIME* time)
{
    CFileData data;
    BOOL ok = PluginData(compat)->GetLastWriteTime(FileFromBridge(file, data), isDir, time);
    SalamatrixCompatReleaseFileData(data);
    return ok;
}

BOOL SalamatrixCompatFSGetCurrentPath(void* compat, char* path, int pathSize)
{
    UNREFERENCED_PARAMETER(pathSize);
    return FileSystem(compat)->GetCurrentPath(path);
}
BOOL SalamatrixCompatFSGetFullName(void* compat, const SalamatrixBridgeFile* file, int isDir, char* buf, int bufSize)
{
    CFileData data;
    BOOL ok = FileSystem(compat)->GetFullName(*FileFromBridge(file, data), isDir, buf, bufSize);
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
BOOL SalamatrixCompatFSGetFullFSPath(void* compat, HWND parent, const char* fsName, char* path, int pathSize, BOOL* success)
{
    BOOL local = FALSE;
    BOOL ok = FileSystem(compat)->GetFullFSPath(parent, fsName, path, pathSize, local);
    if (success != NULL)
        *success = local;
    return ok;
}
BOOL SalamatrixCompatFSGetRootPath(void* compat, char* path, int pathSize)
{
    UNREFERENCED_PARAMETER(pathSize);
    return FileSystem(compat)->GetRootPath(path);
}
BOOL SalamatrixCompatFSIsCurrentPath(void* compat, int currentFSNameIndex, int fsNameIndex, const char* userPart)
{
    return FileSystem(compat)->IsCurrentPath(currentFSNameIndex, fsNameIndex, userPart);
}
BOOL SalamatrixCompatFSIsOurPath(void* compat, int currentFSNameIndex, int fsNameIndex, const char* userPart)
{
    return FileSystem(compat)->IsOurPath(currentFSNameIndex, fsNameIndex, userPart);
}
BOOL SalamatrixCompatFSChangePath(void* compat, int currentFSNameIndex, char* fsName, int fsNameIndex, const char* userPart,
                                  char* cutFileName, BOOL* pathWasCut, BOOL forceRefresh, int mode)
{
    BOOL cut = FALSE;
    BOOL ok = FileSystem(compat)->ChangePath(currentFSNameIndex, fsName, fsNameIndex, userPart, cutFileName, &cut, forceRefresh, mode);
    if (pathWasCut != NULL)
        *pathWasCut = cut;
    return ok;
}
BOOL SalamatrixCompatFSListCurrentPath(void* compat, void* sallyDirectory, void** pluginData, int* iconsType, BOOL forceRefresh)
{
    CPluginDataInterfaceAbstract* data = NULL;
    int icons = 0;
    BOOL ok = FileSystem(compat)->ListCurrentPath(static_cast<CSalamanderDirectoryAbstract*>(sallyDirectory), data, icons, forceRefresh);
    if (pluginData != NULL)
        *pluginData = data;
    if (iconsType != NULL)
        *iconsType = icons;
    return ok;
}
BOOL SalamatrixCompatFSTryCloseOrDetach(void* compat, BOOL forceClose, BOOL canDetach, BOOL* detach, int reason)
{
    BOOL local = FALSE;
    BOOL ok = FileSystem(compat)->TryCloseOrDetach(forceClose, canDetach, local, reason);
    if (detach != NULL)
        *detach = local;
    return ok;
}
void SalamatrixCompatFSEvent(void* compat, int event, DWORD param) { FileSystem(compat)->Event(event, param); }
void SalamatrixCompatFSReleaseObject(void* compat, HWND parent) { FileSystem(compat)->ReleaseObject(parent); }
DWORD SalamatrixCompatFSGetSupportedServices(void* compat) { return FileSystem(compat)->GetSupportedServices(); }
BOOL SalamatrixCompatFSGetChangeDriveOrDisconnectItem(void* compat, const char* fsName, char** title, HICON* icon, BOOL* destroyIcon)
{
    char* localTitle = NULL;
    HICON localIcon = NULL;
    BOOL destroy = FALSE;
    BOOL ok = FileSystem(compat)->GetChangeDriveOrDisconnectItem(fsName, localTitle, localIcon, destroy);
    if (title != NULL)
        *title = localTitle;
    if (icon != NULL)
        *icon = localIcon;
    if (destroyIcon != NULL)
        *destroyIcon = destroy;
    return ok;
}
HICON SalamatrixCompatFSGetFSIcon(void* compat, BOOL* destroyIcon)
{
    BOOL destroy = FALSE;
    HICON icon = FileSystem(compat)->GetFSIcon(destroy);
    if (destroyIcon != NULL)
        *destroyIcon = destroy;
    return icon;
}
void SalamatrixCompatFSGetDropEffect(void* compat, const char* srcFSPath, const char* tgtFSPath, DWORD allowedEffects, DWORD keyState, DWORD* dropEffect)
{
    FileSystem(compat)->GetDropEffect(srcFSPath, tgtFSPath, allowedEffects, keyState, dropEffect);
}
void SalamatrixCompatFSGetFSFreeSpace(void* compat, unsigned __int64* value)
{
    CQuadWord size;
    FileSystem(compat)->GetFSFreeSpace(&size);
    if (value != NULL)
        *value = size.Value;
}
BOOL SalamatrixCompatFSGetNextDirectoryLineHotPath(void* compat, const char* text, int pathLen, int* offset)
{
    int local = offset != NULL ? *offset : 0;
    BOOL ok = FileSystem(compat)->GetNextDirectoryLineHotPath(text, pathLen, local);
    if (offset != NULL)
        *offset = local;
    return ok;
}
void SalamatrixCompatFSCompleteDirectoryLineHotPath(void* compat, char* path, int pathSize)
{
    FileSystem(compat)->CompleteDirectoryLineHotPath(path, pathSize);
}
BOOL SalamatrixCompatFSGetPathForMainWindowTitle(void* compat, const char* fsName, int mode, char* buf, int bufSize)
{
    return FileSystem(compat)->GetPathForMainWindowTitle(fsName, mode, buf, bufSize);
}
void SalamatrixCompatFSShowInfoDialog(void* compat, const char* fsName, HWND parent)
{
    FileSystem(compat)->ShowInfoDialog(fsName, parent);
}
BOOL SalamatrixCompatFSExecuteCommandLine(void* compat, HWND parent, char* command, int* selFrom, int* selTo)
{
    int from = selFrom != NULL ? *selFrom : 0;
    int to = selTo != NULL ? *selTo : 0;
    BOOL ok = FileSystem(compat)->ExecuteCommandLine(parent, command, from, to);
    if (selFrom != NULL)
        *selFrom = from;
    if (selTo != NULL)
        *selTo = to;
    return ok;
}
BOOL SalamatrixCompatFSQuickRename(void* compat, const char* fsName, int mode, HWND parent, SalamatrixBridgeFile* file, int isDir,
                                   char* newName, BOOL* cancel)
{
    CFileData data;
    BOOL local = FALSE;
    BOOL ok = FileSystem(compat)->QuickRename(fsName, mode, parent, *FileFromBridge(file, data), isDir != 0, newName, local);
    if (cancel != NULL)
        *cancel = local;
    SalamatrixCompatReleaseFileData(data);
    return ok;
}
void SalamatrixCompatFSAcceptChangeOnPathNotification(void* compat, const char* fsName, const char* path, BOOL includingSubdirs)
{
    FileSystem(compat)->AcceptChangeOnPathNotification(fsName, path, includingSubdirs);
}
BOOL SalamatrixCompatFSCreateDir(void* compat, const char* fsName, int mode, HWND parent, char* newName, BOOL* cancel)
{
    BOOL local = FALSE;
    BOOL ok = FileSystem(compat)->CreateDir(fsName, mode, parent, newName, local);
    if (cancel != NULL)
        *cancel = local;
    return ok;
}
void SalamatrixCompatFSViewFile(void* compat, const char* fsName, HWND parent, void*, const SalamatrixBridgeFile* file)
{
    CFileData data;
    FileSystem(compat)->ViewFile(fsName, parent, NULL, *FileFromBridge(file, data));
    SalamatrixCompatReleaseFileData(data);
}
BOOL SalamatrixCompatFSDelete(void* compat, const char* fsName, int mode, HWND parent, int panel, int selectedFiles, int selectedDirs, BOOL* cancelOrError)
{
    BOOL local = FALSE;
    BOOL ok = FileSystem(compat)->Delete(fsName, mode, parent, panel, selectedFiles, selectedDirs, local);
    if (cancelOrError != NULL)
        *cancelOrError = local;
    return ok;
}
BOOL SalamatrixCompatFSCopyOrMoveFromFS(void* compat, BOOL copy, int mode, const char* fsName, HWND parent, int panel,
                                        int selectedFiles, int selectedDirs, char* targetPath, BOOL* operationMask,
                                        BOOL* cancelOrHandlePath, HWND dropTarget)
{
    BOOL mask = FALSE, cancel = FALSE;
    BOOL ok = FileSystem(compat)->CopyOrMoveFromFS(copy, mode, fsName, parent, panel, selectedFiles, selectedDirs, targetPath,
                                                   mask, cancel, dropTarget);
    if (operationMask != NULL)
        *operationMask = mask;
    if (cancelOrHandlePath != NULL)
        *cancelOrHandlePath = cancel;
    return ok;
}
BOOL SalamatrixCompatFSCopyOrMoveFromDiskToFS(void* compat, BOOL copy, int mode, const char* fsName, HWND parent,
                                              const char* sourcePath, void*, void*, int sourceFiles,
                                              int sourceDirs, char* targetPath, BOOL* invalidPathOrCancel)
{
    BOOL invalid = FALSE;
    BOOL ok = FileSystem(compat)->CopyOrMoveFromDiskToFS(copy, mode, fsName, parent, sourcePath, NULL, NULL, sourceFiles,
                                                         sourceDirs, targetPath, &invalid);
    if (invalidPathOrCancel != NULL)
        *invalidPathOrCancel = invalid;
    return ok;
}
BOOL SalamatrixCompatFSChangeAttributes(void* compat, const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
{
    return FileSystem(compat)->ChangeAttributes(fsName, parent, panel, selectedFiles, selectedDirs);
}
void SalamatrixCompatFSShowProperties(void* compat, const char* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
{
    FileSystem(compat)->ShowProperties(fsName, parent, panel, selectedFiles, selectedDirs);
}
void SalamatrixCompatFSContextMenu(void* compat, const char* fsName, HWND parent, int menuX, int menuY, int type, int panel,
                                   int selectedFiles, int selectedDirs)
{
    FileSystem(compat)->ContextMenu(fsName, parent, menuX, menuY, type, panel, selectedFiles, selectedDirs);
}
BOOL SalamatrixCompatFSHandleMenuMsg(void* compat, UINT msg, WPARAM wParam, LPARAM lParam, LRESULT* result)
{
    LRESULT local = 0;
    BOOL ok = FileSystem(compat)->HandleMenuMsg(msg, wParam, lParam, &local);
    if (result != NULL)
        *result = local;
    return ok;
}
BOOL SalamatrixCompatFSOpenFindDialog(void* compat, const char* fsName, int panel)
{
    return FileSystem(compat)->OpenFindDialog(fsName, panel);
}
void SalamatrixCompatFSOpenActiveFolder(void* compat, const char* fsName, HWND parent)
{
    FileSystem(compat)->OpenActiveFolder(fsName, parent);
}
void SalamatrixCompatFSGetAllowedDropEffects(void* compat, int mode, const char* tgtFSPath, DWORD* allowedEffects)
{
    FileSystem(compat)->GetAllowedDropEffects(mode, tgtFSPath, allowedEffects);
}
BOOL SalamatrixCompatFSGetNoItemsInPanelText(void* compat, char* text, int textSize)
{
    return FileSystem(compat)->GetNoItemsInPanelText(text, textSize);
}
void SalamatrixCompatFSShowSecurityInfo(void* compat, HWND parent) { FileSystem(compat)->ShowSecurityInfo(parent); }

void* SalamatrixCompatFSInterfaceOpenFS(void* compat, const char* fsName, int fsNameIndex)
{
    return FileSystemInterface(compat)->OpenFS(fsName, fsNameIndex);
}
void SalamatrixCompatFSInterfaceCloseFS(void* compat, void* fs)
{
    FileSystemInterface(compat)->CloseFS(static_cast<CPluginFSInterfaceAbstract*>(fs));
}
void SalamatrixCompatFSInterfaceExecuteChangeDriveMenuItem(void* compat, int panel)
{
    FileSystemInterface(compat)->ExecuteChangeDriveMenuItem(panel);
}
BOOL SalamatrixCompatFSInterfaceChangeDriveMenuItemContextMenu(void* compat, HWND parent, int panel, int x, int y,
                                                              void* pluginFS, const char* pluginFSName, int pluginFSNameIndex,
                                                              BOOL isDetachedFS, BOOL* refreshMenu, BOOL* closeMenu,
                                                              int* postCmd, void** postCmdParam)
{
    BOOL refresh = FALSE, close = FALSE;
    int cmd = 0;
    void* param = NULL;
    BOOL ok = FileSystemInterface(compat)->ChangeDriveMenuItemContextMenu(
        parent, panel, x, y, static_cast<CPluginFSInterfaceAbstract*>(pluginFS), pluginFSName, pluginFSNameIndex,
        isDetachedFS, refresh, close, cmd, param);
    if (refreshMenu) *refreshMenu = refresh;
    if (closeMenu) *closeMenu = close;
    if (postCmd) *postCmd = cmd;
    if (postCmdParam) *postCmdParam = param;
    return ok;
}
void SalamatrixCompatFSInterfaceExecuteChangeDrivePostCommand(void* compat, int panel, int postCmd, void* postCmdParam)
{
    FileSystemInterface(compat)->ExecuteChangeDrivePostCommand(panel, postCmd, postCmdParam);
}
void SalamatrixCompatFSInterfaceExecuteOnFS(void* compat, int panel, void* pluginFS, const char* pluginFSName,
                                            int pluginFSNameIndex, SalamatrixBridgeFile* file, int isDir)
{
    CFileData data;
    FileSystemInterface(compat)->ExecuteOnFS(panel, static_cast<CPluginFSInterfaceAbstract*>(pluginFS), pluginFSName,
                                            pluginFSNameIndex, *FileFromBridge(file, data), isDir);
    SalamatrixCompatReleaseFileData(data);
}
BOOL SalamatrixCompatFSInterfaceDisconnectFS(void* compat, HWND parent, BOOL isInPanel, int panel, void* pluginFS,
                                             const char* pluginFSName, int pluginFSNameIndex)
{
    return FileSystemInterface(compat)->DisconnectFS(parent, isInPanel, panel, static_cast<CPluginFSInterfaceAbstract*>(pluginFS),
                                                    pluginFSName, pluginFSNameIndex);
}
void SalamatrixCompatFSInterfaceConvertPathToInternal(void* compat, const char* fsName, int fsNameIndex, char* path, int pathSize)
{
    UNREFERENCED_PARAMETER(pathSize);
    FileSystemInterface(compat)->ConvertPathToInternal(fsName, fsNameIndex, path);
}
void SalamatrixCompatFSInterfaceConvertPathToExternal(void* compat, const char* fsName, int fsNameIndex, char* path, int pathSize)
{
    UNREFERENCED_PARAMETER(pathSize);
    FileSystemInterface(compat)->ConvertPathToExternal(fsName, fsNameIndex, path);
}
void SalamatrixCompatFSInterfaceEnsureShareExistsOnServer(void* compat, int panel, const char* server, const char* share)
{
    FileSystemInterface(compat)->EnsureShareExistsOnServer(panel, server, share);
}

BOOL SalamatrixCompatViewerViewFile(void* compat, const char* name, int left, int top, int width, int height, UINT showCmd,
                                    BOOL alwaysOnTop, BOOL returnLock, HANDLE* lock, BOOL* lockOwner, void*,
                                    int enumFilesSourceUID, int enumFilesCurrentIndex)
{
    HANDLE localLock = NULL;
    BOOL owner = FALSE;
    BOOL ok = static_cast<CPluginInterfaceForViewerAbstract*>(compat)->ViewFile(
        name, left, top, width, height, showCmd, alwaysOnTop, returnLock, &localLock, &owner, NULL,
        enumFilesSourceUID, enumFilesCurrentIndex);
    if (lock) *lock = localLock;
    if (lockOwner) *lockOwner = owner;
    return ok;
}
BOOL SalamatrixCompatViewerCanViewFile(void* compat, const char* name)
{
    return static_cast<CPluginInterfaceForViewerAbstract*>(compat)->CanViewFile(name);
}
DWORD SalamatrixCompatMenuGetMenuItemState(void* compat, int id, DWORD eventMask)
{
    return static_cast<CPluginInterfaceForMenuExtAbstract*>(compat)->GetMenuItemState(id, eventMask);
}
BOOL SalamatrixCompatMenuExecuteMenuItem(void* compat, void* sallyOperations, HWND parent, int id, DWORD eventMask)
{
    return static_cast<CPluginInterfaceForMenuExtAbstract*>(compat)->ExecuteMenuItem(
        static_cast<CSalamanderForOperationsAbstract*>(sallyOperations), parent, id, eventMask);
}
BOOL SalamatrixCompatMenuHelpForMenuItem(void* compat, HWND parent, int id)
{
    return static_cast<CPluginInterfaceForMenuExtAbstract*>(compat)->HelpForMenuItem(parent, id);
}
void SalamatrixCompatMenuBuildMenu(void* compat, HWND parent)
{
    class CompatBuildMenu : public CSalamanderBuildMenuAbstract
    {
    public:
        virtual void WINAPI AddMenuItem(int iconIndex, const char* name, DWORD hotKey, int id, BOOL callGetState,
                                        DWORD state_or, DWORD state_and, DWORD skillLevel)
        {
            SalamatrixSallyBuildMenuAddItem(iconIndex, name, hotKey, id, callGetState, state_or, state_and, skillLevel);
        }
        virtual void WINAPI AddSubmenuStart(int iconIndex, const char* name, int id, BOOL callGetState, DWORD state_or,
                                            DWORD state_and, DWORD skillLevel)
        {
            SalamatrixSallyBuildMenuAddSubmenuStart(iconIndex, name, id, callGetState, state_or, state_and, skillLevel);
        }
        virtual void WINAPI AddSubmenuEnd() { SalamatrixSallyBuildMenuAddSubmenuEnd(); }
        virtual void WINAPI SetIconListForMenu(CGUIIconListAbstract*) {}
    } menu;
    static_cast<CPluginInterfaceForMenuExtAbstract*>(compat)->BuildMenu(parent, &menu);
}
