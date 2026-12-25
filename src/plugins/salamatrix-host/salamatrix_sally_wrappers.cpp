// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Remember the live Sally directory after a successful listing. | Incremental FS updates must change the directory the panel is already showing. | | Grok 4.7 |
// | 2026-12-24 | Use the cached Sally general interface after PluginEntry. | The host entry object is gone once SalamanderPluginEntry returns. | | Grok 4.7 |
// | 2026-12-24 | Keep Sally wrapper class names in the global namespace. | Anonymous-namespace forward declarations hid the real wrapper types. | | Grok 4.7 |
// | 2026-12-24 | Wrap Samandarin plugin interfaces for the Sally host. | Sally calls SDK 109 wide methods while Salamatrix keeps SDK 107 char* implementations. | | Grok 4.7 |

#include "salamatrix_sally_precomp.h"

#include <map>
#include <string>
#include <vector>

class CSalamatrixSallyPluginData;
class CSalamatrixSallyFS;

namespace
{
std::wstring Utf8ToWide(const char* text)
{
    std::wstring out;
    if (text == NULL)
        return out;
    out.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    int n = SalamatrixUtf8ToWide(text, &out[0], SALAMATRIX_HOST_PATH_CHARS);
    out.resize(n > 0 ? static_cast<size_t>(n) : 0);
    return out;
}

std::string WideToUtf8(const wchar_t* text)
{
    std::string out;
    if (text == NULL)
        return out;
    out.resize(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS));
    int n = SalamatrixWideToUtf8(text, &out[0], SALAMATRIX_HOST_PATH_CHARS);
    out.resize(n > 0 ? static_cast<size_t>(n) : 0);
    return out;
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

BOOL AssignBufferUtf8(CSalamanderStringBuffer* buffer, const char* text)
{
    return AssignBuffer(buffer, Utf8ToWide(text).c_str());
}

void FillBridge(const CFileData* file, SalamatrixBridgeFile* bridge)
{
    memset(bridge, 0, sizeof(*bridge));
    if (file == NULL)
        return;
    bridge->NameW = file->Name;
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

void FillBridgeColumn(const CColumn* column, SalamatrixBridgeColumn* bridge)
{
    memset(bridge, 0, sizeof(*bridge));
    if (column == NULL)
        return;
    SalamatrixWideToUtf8(column->Name, bridge->Name, 30);
    SalamatrixWideToUtf8(column->Description, bridge->Description, 100);
    bridge->GetText = reinterpret_cast<void*>(column->GetText);
    bridge->CustomData = column->CustomData;
    bridge->SupportSorting = column->SupportSorting;
    bridge->LeftAlignment = column->LeftAlignment;
    bridge->ID = column->ID;
    bridge->Width = column->Width;
    bridge->FixedWidth = column->FixedWidth;
}

std::map<void*, CSalamatrixSallyPluginData*> g_pluginData;
std::map<void*, CSalamatrixSallyFS*> g_fileSystems;
std::map<void*, void*> g_compatToSallyFS;

CSalamatrixSallyPluginData* WrapPluginData(void* compat);

class CSalamatrixSallyViewFile : public CSalamanderForViewFileOnFSAbstract
{
public:
    explicit CSalamatrixSallyViewFile(CSalamanderForViewFileOnFSAbstract* host) : Host(host) {}
    CSalamanderForViewFileOnFSAbstract* Host;
};

} // namespace

class CSalamatrixSallyPluginData : public CPluginDataInterfaceAbstract
{
public:
    explicit CSalamatrixSallyPluginData(void* compat) : Compat(compat) {}

    virtual BOOL WINAPI CallReleaseForFiles() { return SalamatrixCompatPluginDataCallReleaseForFiles(Compat); }
    virtual BOOL WINAPI CallReleaseForDirs() { return SalamatrixCompatPluginDataCallReleaseForDirs(Compat); }
    virtual void WINAPI ReleasePluginData(CFileData& file, BOOL isDir)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        SalamatrixCompatPluginDataRelease(Compat, &bridge, isDir);
        file.PluginData = bridge.PluginData;
    }
    virtual void WINAPI GetFileDataForUpDir(const wchar_t* archivePath, CFileData& upDir)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&upDir, &bridge);
        std::string path = WideToUtf8(archivePath);
        SalamatrixCompatPluginDataGetFileDataForUpDir(Compat, archivePath != NULL ? path.c_str() : NULL, &bridge);
        upDir.PluginData = bridge.PluginData;
    }
    virtual BOOL WINAPI GetFileDataForNewDir(const wchar_t* dirName, CFileData& dir)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&dir, &bridge);
        std::string path = WideToUtf8(dirName);
        BOOL ok = SalamatrixCompatPluginDataGetFileDataForNewDir(Compat, dirName != NULL ? path.c_str() : NULL, &bridge);
        dir.PluginData = bridge.PluginData;
        return ok;
    }
    virtual HIMAGELIST WINAPI GetSimplePluginIcons(int iconSize)
    {
        return SalamatrixCompatPluginDataGetSimplePluginIcons(Compat, iconSize);
    }
    virtual BOOL WINAPI HasSimplePluginIcon(CFileData& file, BOOL isDir)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        BOOL result = SalamatrixCompatPluginDataHasSimplePluginIcon(Compat, &bridge, isDir);
        file.PluginData = bridge.PluginData;
        return result;
    }
    virtual HICON WINAPI GetPluginIcon(const CFileData* file, int iconSize, BOOL& destroyIcon)
    {
        SalamatrixBridgeFile bridge;
        if (file != NULL)
            FillBridge(file, &bridge);
        return SalamatrixCompatPluginDataGetPluginIcon(Compat, file != NULL ? &bridge : NULL, iconSize, &destroyIcon);
    }
    virtual int WINAPI CompareFilesFromFS(const CFileData* file1, const CFileData* file2)
    {
        SalamatrixBridgeFile a, b;
        if (file1) FillBridge(file1, &a);
        if (file2) FillBridge(file2, &b);
        return SalamatrixCompatPluginDataCompareFilesFromFS(Compat, file1 ? &a : NULL, file2 ? &b : NULL);
    }
    virtual void WINAPI SetupView(BOOL leftPanel, CSalamanderViewAbstract* view, const wchar_t* archivePath,
                                  const CFileData* upperDir)
    {
        SalamatrixBridgeFile upper;
        if (upperDir != NULL)
            FillBridge(upperDir, &upper);
        std::string path = WideToUtf8(archivePath);
        void* compatView = SalamatrixCompatWrapView(view);
        SalamatrixCompatPluginDataSetupView(Compat, leftPanel, compatView, archivePath != NULL ? path.c_str() : NULL,
                                            upperDir != NULL ? &upper : NULL);
        SalamatrixCompatFlushView(compatView);
    }
    virtual void WINAPI ColumnFixedWidthShouldChange(BOOL leftPanel, const CColumn* column, int newFixedWidth)
    {
        SalamatrixBridgeColumn bridge;
        FillBridgeColumn(column, &bridge);
        SalamatrixCompatPluginDataColumnFixedWidthShouldChange(Compat, leftPanel, column != NULL ? &bridge : NULL, newFixedWidth);
    }
    virtual void WINAPI ColumnWidthWasChanged(BOOL leftPanel, const CColumn* column, int newWidth)
    {
        SalamatrixBridgeColumn bridge;
        FillBridgeColumn(column, &bridge);
        SalamatrixCompatPluginDataColumnWidthWasChanged(Compat, leftPanel, column != NULL ? &bridge : NULL, newWidth);
    }
    virtual BOOL WINAPI GetInfoLineContent(int panel, const CFileData* file, BOOL isDir, int selectedFiles,
                                           int selectedDirs, BOOL displaySize, const CQuadWord& selectedSize,
                                           CSalamanderStringBuffer* buffer, CSalamanderTextRangeBuffer* hotTexts)
    {
        SalamatrixBridgeFile bridge;
        if (file != NULL)
            FillBridge(file, &bridge);
        char text[1000];
        DWORD hot[100];
        int hotCount = 100;
        text[0] = 0;
        if (!SalamatrixCompatPluginDataGetInfoLineContent(Compat, panel, file != NULL ? &bridge : NULL, isDir,
                                                          selectedFiles, selectedDirs, displaySize, selectedSize.Value,
                                                          text, hot, &hotCount))
            return FALSE;
        if (!AssignBufferUtf8(buffer, text))
            return FALSE;
        if (hotTexts != NULL && hotTexts->Reserve != NULL)
        {
            if (!hotTexts->Reserve(hotTexts, static_cast<DWORD>(hotCount)))
                return FALSE;
            for (int i = 0; i < hotCount; ++i)
            {
                hotTexts->Data[i].Offset = LOWORD(hot[i]);
                hotTexts->Data[i].Length = HIWORD(hot[i]);
            }
            hotTexts->Count = static_cast<DWORD>(hotCount);
        }
        return TRUE;
    }
    virtual BOOL WINAPI CanBeCopiedToClipboard() { return SalamatrixCompatPluginDataCanBeCopiedToClipboard(Compat); }
    virtual BOOL WINAPI GetByteSize(const CFileData* file, BOOL isDir, CQuadWord* size)
    {
        SalamatrixBridgeFile bridge;
        if (file) FillBridge(file, &bridge);
        unsigned __int64 value = 0;
        BOOL ok = SalamatrixCompatPluginDataGetByteSize(Compat, file ? &bridge : NULL, isDir, &value);
        if (size) size->Value = value;
        return ok;
    }
    virtual BOOL WINAPI GetLastWriteDate(const CFileData* file, BOOL isDir, SYSTEMTIME* date)
    {
        SalamatrixBridgeFile bridge;
        if (file) FillBridge(file, &bridge);
        return SalamatrixCompatPluginDataGetLastWriteDate(Compat, file ? &bridge : NULL, isDir, date);
    }
    virtual BOOL WINAPI GetLastWriteTime(const CFileData* file, BOOL isDir, SYSTEMTIME* time)
    {
        SalamatrixBridgeFile bridge;
        if (file) FillBridge(file, &bridge);
        return SalamatrixCompatPluginDataGetLastWriteTime(Compat, file ? &bridge : NULL, isDir, time);
    }

    void* Compat;
};

namespace
{
CSalamatrixSallyPluginData* WrapPluginData(void* compat)
{
    if (compat == NULL)
        return NULL;
    std::map<void*, CSalamatrixSallyPluginData*>::iterator it = g_pluginData.find(compat);
    if (it != g_pluginData.end())
        return it->second;
    CSalamatrixSallyPluginData* wrapped = new CSalamatrixSallyPluginData(compat);
    g_pluginData[compat] = wrapped;
    return wrapped;
}
}

class CSalamatrixSallyFS : public CPluginFSInterfaceAbstract
{
public:
    explicit CSalamatrixSallyFS(void* compat) : Compat(compat) {}

    virtual BOOL WINAPI GetCurrentPath(CSalamanderStringBuffer* userPart)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (!SalamatrixCompatFSGetCurrentPath(Compat, &path[0], SALAMATRIX_HOST_PATH_CHARS))
            return FALSE;
        return AssignBufferUtf8(userPart, &path[0]);
    }
    virtual BOOL WINAPI GetFullName(CFileData& file, int isDir, CSalamanderStringBuffer* fullName)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        std::vector<char> buf(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (!SalamatrixCompatFSGetFullName(Compat, &bridge, isDir, &buf[0], SALAMATRIX_HOST_PATH_CHARS))
            return FALSE;
        return AssignBufferUtf8(fullName, &buf[0]);
    }
    virtual BOOL WINAPI GetFullFSPath(HWND parent, const wchar_t* fsName, CSalamanderStringBuffer* path, BOOL& success)
    {
        std::string name = WideToUtf8(fsName);
        std::vector<char> buf(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (path != NULL && path->Data != NULL)
            SalamatrixWideToUtf8(path->Data, &buf[0], SALAMATRIX_HOST_PATH_CHARS);
        BOOL ok = SalamatrixCompatFSGetFullFSPath(Compat, parent, name.c_str(), &buf[0], SALAMATRIX_HOST_PATH_CHARS, &success);
        if (ok)
            AssignBufferUtf8(path, &buf[0]);
        return ok;
    }
    virtual BOOL WINAPI GetRootPath(CSalamanderStringBuffer* userPart)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (!SalamatrixCompatFSGetRootPath(Compat, &path[0], SALAMATRIX_HOST_PATH_CHARS))
            return FALSE;
        return AssignBufferUtf8(userPart, &path[0]);
    }
    virtual BOOL WINAPI IsCurrentPath(int currentFSNameIndex, int fsNameIndex, const wchar_t* userPart)
    {
        return SalamatrixCompatFSIsCurrentPath(Compat, currentFSNameIndex, fsNameIndex, WideToUtf8(userPart).c_str());
    }
    virtual BOOL WINAPI IsOurPath(int currentFSNameIndex, int fsNameIndex, const wchar_t* userPart)
    {
        return SalamatrixCompatFSIsOurPath(Compat, currentFSNameIndex, fsNameIndex, WideToUtf8(userPart).c_str());
    }
    virtual BOOL WINAPI ChangePath(int currentFSNameIndex, CSalamanderStringBuffer* fsName, int fsNameIndex,
                                   const wchar_t* userPart, CSalamanderStringBuffer* cutFileName, BOOL* pathWasCut,
                                   BOOL forceRefresh, int mode)
    {
        std::vector<char> nameBuf(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (fsName != NULL && fsName->Data != NULL)
            SalamatrixWideToUtf8(fsName->Data, &nameBuf[0], SALAMATRIX_HOST_PATH_CHARS);
        std::vector<char> cut(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        BOOL ok = SalamatrixCompatFSChangePath(Compat, currentFSNameIndex, &nameBuf[0], fsNameIndex,
                                               WideToUtf8(userPart).c_str(), cutFileName != NULL ? &cut[0] : NULL,
                                               pathWasCut, forceRefresh, mode);
        AssignBufferUtf8(fsName, &nameBuf[0]);
        if (cutFileName != NULL)
            AssignBufferUtf8(cutFileName, &cut[0]);
        return ok;
    }
    virtual BOOL WINAPI ListCurrentPath(CSalamanderDirectoryAbstract* dir, CPluginDataInterfaceAbstract*& pluginData,
                                        int& iconsType, BOOL forceRefresh)
    {
        void* compatData = NULL;
        void* compatDir = SalamatrixCompatWrapDirectory(dir);
        BOOL ok = SalamatrixCompatFSListCurrentPath(Compat, compatDir, &compatData, &iconsType, forceRefresh);
        SalamatrixCompatReleaseDirectory(compatDir);
        pluginData = WrapPluginData(compatData);
        if (ok)
            SalamatrixSallyRememberListedDirectory(Compat, dir, pluginData);
        return ok;
    }
    virtual BOOL WINAPI TryCloseOrDetach(BOOL forceClose, BOOL canDetach, BOOL& detach, int reason)
    {
        return SalamatrixCompatFSTryCloseOrDetach(Compat, forceClose, canDetach, &detach, reason);
    }
    virtual void WINAPI Event(int event, DWORD param) { SalamatrixCompatFSEvent(Compat, event, param); }
    virtual void WINAPI ReleaseObject(HWND parent) { SalamatrixCompatFSReleaseObject(Compat, parent); }
    virtual DWORD WINAPI GetSupportedServices() { return SalamatrixCompatFSGetSupportedServices(Compat); }
    virtual BOOL WINAPI GetChangeDriveOrDisconnectItem(const wchar_t* fsName, wchar_t*& title, HICON& icon, BOOL& destroyIcon)
    {
        char* compatTitle = NULL;
        if (!SalamatrixCompatFSGetChangeDriveOrDisconnectItem(Compat, WideToUtf8(fsName).c_str(), &compatTitle, &icon, &destroyIcon))
            return FALSE;
        CSalamanderGeneralAbstract* general =
            static_cast<CSalamanderGeneralAbstract*>(SalamatrixSallyGetGeneral());
        title = general != NULL ? general->DupStr(Utf8ToWide(compatTitle).c_str()) : NULL;
        return title != NULL;
    }
    virtual HICON WINAPI GetFSIcon(BOOL& destroyIcon) { return SalamatrixCompatFSGetFSIcon(Compat, &destroyIcon); }
    virtual void WINAPI GetDropEffect(const wchar_t* srcFSPath, const wchar_t* tgtFSPath, DWORD allowedEffects,
                                      DWORD keyState, DWORD* dropEffect)
    {
        SalamatrixCompatFSGetDropEffect(Compat, WideToUtf8(srcFSPath).c_str(), WideToUtf8(tgtFSPath).c_str(),
                                        allowedEffects, keyState, dropEffect);
    }
    virtual void WINAPI GetFSFreeSpace(CQuadWord* retValue)
    {
        unsigned __int64 value = 0;
        SalamatrixCompatFSGetFSFreeSpace(Compat, &value);
        if (retValue) retValue->Value = value;
    }
    virtual BOOL WINAPI GetNextDirectoryLineHotPath(const wchar_t* text, int pathLen, int& offset)
    {
        std::string utf8 = WideToUtf8(text);
        return SalamatrixCompatFSGetNextDirectoryLineHotPath(Compat, utf8.c_str(), static_cast<int>(utf8.size()), &offset);
    }
    virtual BOOL WINAPI CompleteDirectoryLineHotPath(CSalamanderStringBuffer* path)
    {
        std::vector<char> buf(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (path != NULL && path->Data != NULL)
            SalamatrixWideToUtf8(path->Data, &buf[0], SALAMATRIX_HOST_PATH_CHARS);
        SalamatrixCompatFSCompleteDirectoryLineHotPath(Compat, &buf[0], SALAMATRIX_HOST_PATH_CHARS);
        return AssignBufferUtf8(path, &buf[0]);
    }
    virtual BOOL WINAPI GetPathForMainWindowTitle(const wchar_t* fsName, int mode, CSalamanderStringBuffer* buf)
    {
        std::vector<char> text(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (!SalamatrixCompatFSGetPathForMainWindowTitle(Compat, WideToUtf8(fsName).c_str(), mode, &text[0], SALAMATRIX_HOST_PATH_CHARS))
            return FALSE;
        return AssignBufferUtf8(buf, &text[0]);
    }
    virtual void WINAPI ShowInfoDialog(const wchar_t* fsName, HWND parent)
    {
        SalamatrixCompatFSShowInfoDialog(Compat, WideToUtf8(fsName).c_str(), parent);
    }
    virtual BOOL WINAPI ExecuteCommandLine(HWND parent, CSalamanderStringBuffer* command, int& selFrom, int& selTo)
    {
        std::vector<char> buf(SALCMDLINE_MAXLEN + 1, 0);
        if (command != NULL && command->Data != NULL)
            SalamatrixWideToUtf8(command->Data, &buf[0], SALCMDLINE_MAXLEN + 1);
        BOOL ok = SalamatrixCompatFSExecuteCommandLine(Compat, parent, &buf[0], &selFrom, &selTo);
        AssignBufferUtf8(command, &buf[0]);
        return ok;
    }
    virtual BOOL WINAPI QuickRename(const wchar_t* fsName, int mode, HWND parent, CFileData& file, BOOL isDir,
                                    CSalamanderStringBuffer* newName, BOOL& cancel)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        std::vector<char> name(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (newName != NULL && newName->Data != NULL)
            SalamatrixWideToUtf8(newName->Data, &name[0], SALAMATRIX_HOST_PATH_CHARS);
        BOOL ok = SalamatrixCompatFSQuickRename(Compat, WideToUtf8(fsName).c_str(), mode, parent, &bridge, isDir, &name[0], &cancel);
        AssignBufferUtf8(newName, &name[0]);
        return ok;
    }
    virtual void WINAPI AcceptChangeOnPathNotification(const wchar_t* fsName, const wchar_t* path, BOOL includingSubdirs)
    {
        SalamatrixCompatFSAcceptChangeOnPathNotification(Compat, WideToUtf8(fsName).c_str(), WideToUtf8(path).c_str(), includingSubdirs);
    }
    virtual BOOL WINAPI CreateDir(const wchar_t* fsName, int mode, HWND parent, CSalamanderStringBuffer* newName, BOOL& cancel)
    {
        std::vector<char> name(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (newName != NULL && newName->Data != NULL)
            SalamatrixWideToUtf8(newName->Data, &name[0], SALAMATRIX_HOST_PATH_CHARS);
        BOOL ok = SalamatrixCompatFSCreateDir(Compat, WideToUtf8(fsName).c_str(), mode, parent, &name[0], &cancel);
        AssignBufferUtf8(newName, &name[0]);
        return ok;
    }
    virtual void WINAPI ViewFile(const wchar_t* fsName, HWND parent, CSalamanderForViewFileOnFSAbstract* salamander, CFileData& file)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        SalamatrixCompatFSViewFile(Compat, WideToUtf8(fsName).c_str(), parent, salamander, &bridge);
    }
    virtual BOOL WINAPI Delete(const wchar_t* fsName, int mode, HWND parent, int panel, int selectedFiles, int selectedDirs, BOOL& cancelOrError)
    {
        return SalamatrixCompatFSDelete(Compat, WideToUtf8(fsName).c_str(), mode, parent, panel, selectedFiles, selectedDirs, &cancelOrError);
    }
    virtual BOOL WINAPI CopyOrMoveFromFS(BOOL copy, int mode, const wchar_t* fsName, HWND parent, int panel,
                                         int selectedFiles, int selectedDirs, CSalamanderStringBuffer* targetPath,
                                         BOOL& operationMask, BOOL& cancelOrHandlePath, HWND dropTarget)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (targetPath != NULL && targetPath->Data != NULL)
            SalamatrixWideToUtf8(targetPath->Data, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        BOOL ok = SalamatrixCompatFSCopyOrMoveFromFS(Compat, copy, mode, WideToUtf8(fsName).c_str(), parent, panel,
                                                     selectedFiles, selectedDirs, &path[0], &operationMask, &cancelOrHandlePath, dropTarget);
        AssignBufferUtf8(targetPath, &path[0]);
        return ok;
    }
    virtual BOOL WINAPI CopyOrMoveFromDiskToFS(BOOL copy, int mode, const wchar_t* fsName, HWND parent,
                                               const wchar_t* sourcePath, SalEnumSelection2 next, void* nextParam,
                                               int sourceFiles, int sourceDirs, CSalamanderStringBuffer* targetPath,
                                               BOOL* invalidPathOrCancel)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (targetPath != NULL && targetPath->Data != NULL)
            SalamatrixWideToUtf8(targetPath->Data, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        BOOL ok = SalamatrixCompatFSCopyOrMoveFromDiskToFS(Compat, copy, mode, WideToUtf8(fsName).c_str(), parent,
                                                           WideToUtf8(sourcePath).c_str(), reinterpret_cast<void*>(next),
                                                           nextParam, sourceFiles, sourceDirs, &path[0], invalidPathOrCancel);
        AssignBufferUtf8(targetPath, &path[0]);
        return ok;
    }
    virtual BOOL WINAPI ChangeAttributes(const wchar_t* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    {
        return SalamatrixCompatFSChangeAttributes(Compat, WideToUtf8(fsName).c_str(), parent, panel, selectedFiles, selectedDirs);
    }
    virtual void WINAPI ShowProperties(const wchar_t* fsName, HWND parent, int panel, int selectedFiles, int selectedDirs)
    {
        SalamatrixCompatFSShowProperties(Compat, WideToUtf8(fsName).c_str(), parent, panel, selectedFiles, selectedDirs);
    }
    virtual void WINAPI ContextMenu(const wchar_t* fsName, HWND parent, int menuX, int menuY, int type, int panel,
                                    int selectedFiles, int selectedDirs)
    {
        SalamatrixCompatFSContextMenu(Compat, WideToUtf8(fsName).c_str(), parent, menuX, menuY, type, panel, selectedFiles, selectedDirs);
    }
    virtual BOOL WINAPI HandleMenuMsg(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult)
    {
        return SalamatrixCompatFSHandleMenuMsg(Compat, uMsg, wParam, lParam, plResult);
    }
    virtual BOOL WINAPI OpenFindDialog(const wchar_t* fsName, int panel)
    {
        return SalamatrixCompatFSOpenFindDialog(Compat, WideToUtf8(fsName).c_str(), panel);
    }
    virtual void WINAPI OpenActiveFolder(const wchar_t* fsName, HWND parent)
    {
        SalamatrixCompatFSOpenActiveFolder(Compat, WideToUtf8(fsName).c_str(), parent);
    }
    virtual void WINAPI GetAllowedDropEffects(int mode, const wchar_t* tgtFSPath, DWORD* allowedEffects)
    {
        SalamatrixCompatFSGetAllowedDropEffects(Compat, mode, WideToUtf8(tgtFSPath).c_str(), allowedEffects);
    }
    virtual BOOL WINAPI GetNoItemsInPanelText(CSalamanderStringBuffer* textBuf)
    {
        char text[1024];
        text[0] = 0;
        if (!SalamatrixCompatFSGetNoItemsInPanelText(Compat, text, 1024))
            return FALSE;
        return AssignBufferUtf8(textBuf, text);
    }
    virtual void WINAPI ShowSecurityInfo(HWND parent) { SalamatrixCompatFSShowSecurityInfo(Compat, parent); }

    void* Compat;
};

namespace
{
CSalamatrixSallyFS* WrapFS(void* compat)
{
    if (compat == NULL)
        return NULL;
    std::map<void*, CSalamatrixSallyFS*>::iterator it = g_fileSystems.find(compat);
    if (it != g_fileSystems.end())
        return it->second;
    CSalamatrixSallyFS* wrapped = new CSalamatrixSallyFS(compat);
    g_fileSystems[compat] = wrapped;
    g_compatToSallyFS[compat] = wrapped;
    return wrapped;
}

void* UnwrapFS(CPluginFSInterfaceAbstract* sallyFS)
{
    CSalamatrixSallyFS* wrapped = static_cast<CSalamatrixSallyFS*>(sallyFS);
    return wrapped != NULL ? wrapped->Compat : NULL;
}
}

class CSalamatrixSallyFSInterface : public CPluginInterfaceForFSAbstract
{
public:
    explicit CSalamatrixSallyFSInterface(void* compat) : Compat(compat) {}
    virtual CPluginFSInterfaceAbstract* WINAPI OpenFS(const wchar_t* fsName, int fsNameIndex)
    {
        return WrapFS(SalamatrixCompatFSInterfaceOpenFS(Compat, WideToUtf8(fsName).c_str(), fsNameIndex));
    }
    virtual void WINAPI CloseFS(CPluginFSInterfaceAbstract* fs)
    {
        SalamatrixCompatFSInterfaceCloseFS(Compat, UnwrapFS(fs));
        CSalamatrixSallyFS* wrapped = static_cast<CSalamatrixSallyFS*>(fs);
        if (wrapped != NULL)
        {
            SalamatrixSallyForgetListedDirectory(wrapped->Compat);
            g_fileSystems.erase(wrapped->Compat);
            g_compatToSallyFS.erase(wrapped->Compat);
            delete wrapped;
        }
    }
    virtual void WINAPI ExecuteChangeDriveMenuItem(int panel)
    {
        SalamatrixCompatFSInterfaceExecuteChangeDriveMenuItem(Compat, panel);
    }
    virtual BOOL WINAPI ChangeDriveMenuItemContextMenu(HWND parent, int panel, int x, int y,
                                                       CPluginFSInterfaceAbstract* pluginFS, const wchar_t* pluginFSName,
                                                       int pluginFSNameIndex, BOOL isDetachedFS, BOOL& refreshMenu,
                                                       BOOL& closeMenu, int& postCmd, void*& postCmdParam)
    {
        return SalamatrixCompatFSInterfaceChangeDriveMenuItemContextMenu(
            Compat, parent, panel, x, y, UnwrapFS(pluginFS), WideToUtf8(pluginFSName).c_str(), pluginFSNameIndex,
            isDetachedFS, &refreshMenu, &closeMenu, &postCmd, &postCmdParam);
    }
    virtual void WINAPI ExecuteChangeDrivePostCommand(int panel, int postCmd, void* postCmdParam)
    {
        SalamatrixCompatFSInterfaceExecuteChangeDrivePostCommand(Compat, panel, postCmd, postCmdParam);
    }
    virtual void WINAPI ExecuteOnFS(int panel, CPluginFSInterfaceAbstract* pluginFS, const wchar_t* pluginFSName,
                                    int pluginFSNameIndex, CFileData& file, int isDir)
    {
        SalamatrixBridgeFile bridge;
        FillBridge(&file, &bridge);
        SalamatrixCompatFSInterfaceExecuteOnFS(Compat, panel, UnwrapFS(pluginFS), WideToUtf8(pluginFSName).c_str(),
                                              pluginFSNameIndex, &bridge, isDir);
    }
    virtual BOOL WINAPI DisconnectFS(HWND parent, BOOL isInPanel, int panel, CPluginFSInterfaceAbstract* pluginFS,
                                     const wchar_t* pluginFSName, int pluginFSNameIndex)
    {
        return SalamatrixCompatFSInterfaceDisconnectFS(Compat, parent, isInPanel, panel, UnwrapFS(pluginFS),
                                                       WideToUtf8(pluginFSName).c_str(), pluginFSNameIndex);
    }
    virtual BOOL WINAPI ConvertPathToInternal(const wchar_t* fsName, int fsNameIndex, CSalamanderStringBuffer* fsUserPart)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (fsUserPart != NULL && fsUserPart->Data != NULL)
            SalamatrixWideToUtf8(fsUserPart->Data, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        SalamatrixCompatFSInterfaceConvertPathToInternal(Compat, WideToUtf8(fsName).c_str(), fsNameIndex, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        return AssignBufferUtf8(fsUserPart, &path[0]);
    }
    virtual BOOL WINAPI ConvertPathToExternal(const wchar_t* fsName, int fsNameIndex, CSalamanderStringBuffer* fsUserPart)
    {
        std::vector<char> path(static_cast<size_t>(SALAMATRIX_HOST_PATH_CHARS), 0);
        if (fsUserPart != NULL && fsUserPart->Data != NULL)
            SalamatrixWideToUtf8(fsUserPart->Data, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        SalamatrixCompatFSInterfaceConvertPathToExternal(Compat, WideToUtf8(fsName).c_str(), fsNameIndex, &path[0], SALAMATRIX_HOST_PATH_CHARS);
        return AssignBufferUtf8(fsUserPart, &path[0]);
    }
    virtual void WINAPI EnsureShareExistsOnServer(int panel, const wchar_t* server, const wchar_t* share)
    {
        SalamatrixCompatFSInterfaceEnsureShareExistsOnServer(Compat, panel, WideToUtf8(server).c_str(), WideToUtf8(share).c_str());
    }
    void* Compat;
};

class CSalamatrixSallyViewer : public CPluginInterfaceForViewerAbstract
{
public:
    explicit CSalamatrixSallyViewer(void* compat) : Compat(compat) {}
    virtual BOOL WINAPI ViewFile(const wchar_t* name, int left, int top, int width, int height, UINT showCmd,
                                 BOOL alwaysOnTop, BOOL returnLock, HANDLE* lock, BOOL* lockOwner,
                                 CSalamanderPluginViewerData* viewerData, int enumFilesSourceUID, int enumFilesCurrentIndex)
    {
        return SalamatrixCompatViewerViewFile(Compat, WideToUtf8(name).c_str(), left, top, width, height, showCmd,
                                              alwaysOnTop, returnLock, lock, lockOwner, viewerData,
                                              enumFilesSourceUID, enumFilesCurrentIndex);
    }
    virtual BOOL WINAPI CanViewFile(const wchar_t* name)
    {
        return SalamatrixCompatViewerCanViewFile(Compat, WideToUtf8(name).c_str());
    }
    void* Compat;
};

class CSalamatrixSallyMenu : public CPluginInterfaceForMenuExtAbstract
{
public:
    explicit CSalamatrixSallyMenu(void* compat) : Compat(compat) {}
    virtual DWORD WINAPI GetMenuItemState(int id, DWORD eventMask)
    {
        return SalamatrixCompatMenuGetMenuItemState(Compat, id, eventMask);
    }
    virtual BOOL WINAPI ExecuteMenuItem(CSalamanderForOperationsAbstract* salamander, HWND parent, int id, DWORD eventMask)
    {
        void* operations = SalamatrixCompatWrapOperations(salamander);
        BOOL ok = SalamatrixCompatMenuExecuteMenuItem(Compat, operations, parent, id, eventMask);
        SalamatrixCompatReleaseOperations(operations);
        return ok;
    }
    virtual BOOL WINAPI HelpForMenuItem(HWND parent, int id)
    {
        return SalamatrixCompatMenuHelpForMenuItem(Compat, parent, id);
    }
    virtual void WINAPI BuildMenu(HWND parent, CSalamanderBuildMenuAbstract* salamander)
    {
        SalamatrixSallySetCurrentBuildMenu(salamander);
        SalamatrixCompatMenuBuildMenu(Compat, parent);
        int count = SalamatrixCompatToolbarCommandCount();
        for (int i = 0; i < count; ++i)
        {
            int commandId = 0;
            char title[256];
            title[0] = 0;
            if (SalamatrixCompatToolbarCommand(i, &commandId, title, 256) && title[0] != 0)
                SalamatrixSallyBuildMenuAddItem(-1, title, 0, commandId, FALSE, 0, 0, 0);
        }
        SalamatrixSallySetCurrentBuildMenu(NULL);
    }
    void* Compat;
};

class CSalamatrixSallyPlugin : public CPluginInterfaceAbstract
{
public:
    explicit CSalamatrixSallyPlugin(void* compat) : Compat(compat), FS(NULL), Viewer(NULL), Menu(NULL) {}
    ~CSalamatrixSallyPlugin()
    {
        delete FS;
        delete Viewer;
        delete Menu;
    }
    virtual void WINAPI About(HWND parent) { SalamatrixCompatPluginAbout(Compat, parent); }
    virtual BOOL WINAPI Release(HWND parent, BOOL force) { return SalamatrixCompatPluginRelease(Compat, parent, force); }
    virtual void WINAPI LoadConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
    {
        SalamatrixSallySetCurrentRegistry(registry);
        SalamatrixCompatPluginLoadConfiguration(Compat, parent, regKey);
        SalamatrixSallySetCurrentRegistry(NULL);
    }
    virtual void WINAPI SaveConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
    {
        SalamatrixSallySetCurrentRegistry(registry);
        SalamatrixCompatPluginSaveConfiguration(Compat, parent, regKey);
        SalamatrixSallySetCurrentRegistry(NULL);
    }
    virtual void WINAPI Configuration(HWND parent) { SalamatrixCompatPluginConfiguration(Compat, parent); }
    virtual void WINAPI Connect(HWND parent, CSalamanderConnectAbstract* salamander)
    {
        SalamatrixSallySetCurrentConnect(salamander);
        SalamatrixCompatPluginConnect(Compat, parent);
        SalamatrixSallySetCurrentConnect(NULL);
    }
    virtual void WINAPI ReleasePluginDataInterface(CPluginDataInterfaceAbstract* pluginData)
    {
        CSalamatrixSallyPluginData* wrapped = static_cast<CSalamatrixSallyPluginData*>(pluginData);
        void* compat = wrapped != NULL ? wrapped->Compat : NULL;
        SalamatrixCompatPluginReleasePluginDataInterface(Compat, compat);
        if (wrapped != NULL)
        {
            g_pluginData.erase(compat);
            delete wrapped;
        }
    }
    virtual CPluginInterfaceForArchiverAbstract* WINAPI GetInterfaceForArchiver() { return NULL; }
    virtual CPluginInterfaceForViewerAbstract* WINAPI GetInterfaceForViewer()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForViewer(Compat);
        if (compat == NULL)
            return NULL;
        if (Viewer == NULL)
            Viewer = new CSalamatrixSallyViewer(compat);
        return Viewer;
    }
    virtual CPluginInterfaceForMenuExtAbstract* WINAPI GetInterfaceForMenuExt()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForMenuExt(Compat);
        if (compat == NULL)
            return NULL;
        if (Menu == NULL)
            Menu = new CSalamatrixSallyMenu(compat);
        return Menu;
    }
    virtual CPluginInterfaceForFSAbstract* WINAPI GetInterfaceForFS()
    {
        void* compat = SalamatrixCompatPluginGetInterfaceForFS(Compat);
        if (compat == NULL)
            return NULL;
        if (FS == NULL)
            FS = new CSalamatrixSallyFSInterface(compat);
        return FS;
    }
    virtual CPluginInterfaceForThumbLoaderAbstract* WINAPI GetInterfaceForThumbLoader() { return NULL; }
    virtual void WINAPI Event(int event, DWORD param) { SalamatrixCompatPluginEvent(Compat, event, param); }
    virtual void WINAPI ClearHistory(HWND parent) { SalamatrixCompatPluginClearHistory(Compat, parent); }
    virtual void WINAPI AcceptChangeOnPathNotification(const wchar_t* path, BOOL includingSubdirs)
    {
        SalamatrixCompatPluginAcceptChangeOnPathNotification(Compat, WideToUtf8(path).c_str(), includingSubdirs);
    }
    virtual void WINAPI PasswordManagerEvent(HWND parent, int event)
    {
        SalamatrixCompatPluginPasswordManagerEvent(Compat, parent, event);
    }

    void* Compat;
    CSalamatrixSallyFSInterface* FS;
    CSalamatrixSallyViewer* Viewer;
    CSalamatrixSallyMenu* Menu;
};

extern "C" void* SalamatrixSallyWrapPluginData(void* compat)
{
    return WrapPluginData(compat);
}

extern "C" void* SalamatrixSallyWrapPlugin(void* compatPlugin)
{
    if (compatPlugin == NULL)
        return NULL;
    return new CSalamatrixSallyPlugin(compatPlugin);
}

extern "C" void* SalamatrixSallyLookupFS(void* compatFS)
{
    std::map<void*, void*>::iterator it = g_compatToSallyFS.find(compatFS);
    return it != g_compatToSallyFS.end() ? it->second : NULL;
}
