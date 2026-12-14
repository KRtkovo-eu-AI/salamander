// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | 2026-12-13 | Clear inherited project settings when tab group membership changes. | A tab outside its original group should regain ordinary root navigation. | https://github.com/KRtkovo-eu-AI/salamander/issues/999 | GPT-6 (Codex) |
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Use non-throwing allocation for native clipboard paste. | Preserve cleanup of clipboard data when allocation fails. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-10 | Defer consuming native cut data until a disk move starts. | Bind the queued move to the clipboard read by paste. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
// | 2026-12-04 | Keep full names when copying panel text | Avoid truncating long archive names and paths | https://github.com/KRtkovo-eu-AI/salamander/issues/930 | GPT-6 |
// | 2026-12-03 | Guard thumbnail data before creating a tooltip bitmap. | Avoid dereferencing an absent payload after a cache lookup. | https://github.com/KRtkovo-eu-AI/salamander/pull/916 | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Return cached supported thumbnails for panel tooltips. | Use the same cache entry and dimensions as the panel's thumbnail loader. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-28 | Implement project-workspace state and physical path-boundary checks. | Preserve fixed roots, titles, and restriction state independently of generic tab locking. | https://github.com/KRtkovo-eu-AI/salamander/issues/853 | openai/gpt-6-luna-pro |
// | 2026-11-08 | Keep clipboard transfer disabled for the protected ZIP pilot. | Preserve the listing-only boundary. | | GPT-6.1 Sol (Codex) |
// | 2026-11-15 | Explain the protected ZIP clipboard boundary. | Keep clipboard operations within the supported archive paths. | #731 | GPT-6 |
// | 2026-11-10 | Retain staged clipboard files until archive/FS paste completes. | Clipboard lifetime can end before queued archive or plugin FS uploads read their sources. | https://github.com/KRtkovo-eu-AI/salamander/issues/741 | GPT-6 |
// | 2026-11-10 | Recognize this instance's archive clipboard data through OLE proxies. | Private marker formats can be hidden, which sent Ctrl+V through the fake directory path. | https://github.com/KRtkovo-eu-AI/salamander/issues/741 | GPT-6 |
// | 2026-11-05 | Survive faulty shell extension SEH in SafeInvokeCommand. | Shell InvokeCommand failures must degrade instead of terminating. | https://github.com/KRtkovo-eu-AI/salamander/issues/773 | Composer |

#include "precomp.h"
#include "branchdroptarget.h"
#include "project_workspace_paths.h"
#include "common/widepath.h"
#include "branch_view.h"
#include "branchclipboard.h"
#include "audio_metadata_legacy.h"

#include <new>
#include <shlwapi.h>
#include <propsys.h>
#include <propkey.h>
#include <propvarutil.h>
#undef PathIsPrefix // otherwise collision with CSalamanderGeneral::PathIsPrefix

#include "cfgdlg.h"
#include "mainwnd.h"
#include "plugins.h"
#include "fileswnd.h"
#include "stswnd.h"
#include "filesbox.h"
#include "dialogs.h"
#include "snooper.h"
#include "pack.h"
#include "shellib.h"
#include "cache.h"
extern "C"
{
#include "shexreg.h"
}
#include "salshlib.h"

// !!! do not use StdColumnsPrivate directly, use GetStdColumn()
CColumDataItem StdColumnsPrivate[STANDARD_COLUMNS_COUNT] =
    {
        // Flag,                  Name,                    Description,             GetText function,   Sort, Left, ID
        /*0*/ {0, IDS_COLUMN_NAME_NAME, IDS_COLUMN_DESC_NAME, NULL, 1, 1, COLUMN_ID_NAME},
        /*1*/ {VIEW_SHOW_EXTENSION, IDS_COLUMN_NAME_EXT, IDS_COLUMN_DESC_EXT, NULL, 1, 1, COLUMN_ID_EXTENSION},
        /*2*/ {VIEW_SHOW_DOSNAME, IDS_COLUMN_NAME_DOSNAME, IDS_COLUMN_DESC_DOSNAME, InternalGetDosName, 0, 1, COLUMN_ID_DOSNAME},
        /*3*/ {VIEW_SHOW_SIZE, IDS_COLUMN_NAME_SIZE, IDS_COLUMN_DESC_SIZE, InternalGetSize, 1, 0, COLUMN_ID_SIZE},
        /*4*/ {VIEW_SHOW_TYPE, IDS_COLUMN_NAME_TYPE, IDS_COLUMN_DESC_TYPE, InternalGetType, 0, 1, COLUMN_ID_TYPE},
        /*5*/ {VIEW_SHOW_DATE, IDS_COLUMN_NAME_DATE, IDS_COLUMN_DESC_DATE, NULL /* see below */, 1, 0, COLUMN_ID_DATE},
        /*6*/ {VIEW_SHOW_TIME, IDS_COLUMN_NAME_TIME, IDS_COLUMN_DESC_TIME, NULL /* see below */, 1, 0, COLUMN_ID_TIME},
        /*7*/ {VIEW_SHOW_ATTRIBUTES, IDS_COLUMN_NAME_ATTR, IDS_COLUMN_DESC_ATTR, InternalGetAttr, 1, 0, COLUMN_ID_ATTRIBUTES},
        /*8*/ {VIEW_SHOW_DESCRIPTION, IDS_COLUMN_NAME_DESC, IDS_COLUMN_DESC_DESC, InternalGetDescr, 0, 1, COLUMN_ID_DESCRIPTION},
};

CColumDataItem* GetStdColumn(int i, BOOL isDisk)
{
    if (i == 5 /* date */)
        StdColumnsPrivate[5].GetText = isDisk ? InternalGetDateOnlyForDisk : InternalGetDate; // on disk we use 1.1.1602 0:00:00.000 as an empty value (blank spot in the panel column)
    else
    {
        if (i == 6 /* time */)
            StdColumnsPrivate[6].GetText = isDisk ? InternalGetTimeOnlyForDisk : InternalGetTime; // on disk we use 1.1.1602 0:00:00.000 as an empty value (blank spot in the panel column)
    }
    return &StdColumnsPrivate[i];
}

BOOL CFilesWindow::ParsePath(char* path, int& type, BOOL& isDir, char*& secondPart,
                             const char* errorTitle, char* nextFocus, int* error, int pathBufSize)
{
    CALL_STACK_MESSAGE4("CFilesWindow::ParsePath(%.*s, , , , %s, ,)",
                        path != NULL && pathBufSize > 0 ? pathBufSize : 0, path != NULL ? path : "", errorTitle);

    CPathBuffer currentPath(SAL_MAX_PATH);
    const char* curArchivePath = NULL;
    int failure = 0;
    if (Is(ptDisk))
    {
        const std::wstring wide = GetPathW();
        const std::string encoded = SalWideToMultiBytePath(wide.c_str(), CP_UTF8);
        if (wide.empty() || SalMultiByteToWidePath(encoded.c_str(), CP_UTF8) != wide)
            failure = IDS_PATHISINVALID;
        else if (encoded.size() >= (size_t)currentPath.Capacity())
            failure = IDS_TOOLONGPATH;
        else
            memcpy(currentPath.Data(), encoded.c_str(), encoded.size() + 1);
    }
    else if (!GetGeneralPath(currentPath.Data(), currentPath.Capacity()))
        failure = IDS_TOOLONGPATH; // do not reinterpret the shortened prefix as a valid context
    if (failure == 0 && Is(ptZIPArchive))
    {
        if (!SalPathAddBackslash(currentPath.Data(), currentPath.Capacity()))
            failure = IDS_TOOLONGPATH;
        curArchivePath = GetZIPArchive();
    }
    if (failure != 0)
    {
        type = -1;
        isDir = FALSE;
        secondPart = NULL;
        if (nextFocus != NULL) nextFocus[0] = 0;
        if (error != NULL) *error = SPP_WINDOWSPATHERROR;
        SalMessageBox(HWindow, LoadStr(failure), errorTitle, MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    return SalParsePath(HWindow, path, type, isDir, secondPart, errorTitle, nextFocus,
                        Is(ptDisk) || Is(ptZIPArchive), currentPath.Data(), curArchivePath, error, pathBufSize);
}

void CFilesWindow::SetPanelSide(CPanelSide side)
{
    CALL_STACK_MESSAGE_NONE
    PanelSide = side;
    if (StatusLine != NULL)
        StatusLine->SetLeftPanel(IsLeftPanel());
    if (DirectoryLine != NULL)
        DirectoryLine->SetLeftPanel(IsLeftPanel());
}

void CFilesWindow::SetCustomTabColor(COLORREF color)
{
    CALL_STACK_MESSAGE_NONE
    CustomTabColor = color;
    CustomTabColorValid = true;
}

void CFilesWindow::ClearCustomTabColor()
{
    CALL_STACK_MESSAGE_NONE
    CustomTabColorValid = false;
}

void CFilesWindow::SetCustomTabPrefix(const wchar_t* prefix)
{
    CALL_STACK_MESSAGE_NONE
    if (prefix == NULL)
    {
        ClearCustomTabPrefix();
        return;
    }

    CustomTabPrefix.assign(prefix);
    CustomTabPrefixValid = !CustomTabPrefix.empty();
}

void CFilesWindow::ClearCustomTabPrefix()
{
    CALL_STACK_MESSAGE_NONE
    CustomTabPrefix.clear();
    CustomTabPrefixValid = false;
}

void CFilesWindow::SetTabGroupId(const GUID& id)
{
    if (ProjectWorkspaceInheritedFromGroup && !IsEqualGUID(TabGroupId, id))
    {
        ProjectWorkspaceRoot.clear();
        ProjectWorkspaceRestricted = false;
        ProjectWorkspaceInheritedFromGroup = false;
    }
    TabGroupId = id;
}

void CFilesWindow::SetProjectWorkspace(const wchar_t* root, bool restrictNavigation, bool inheritedFromGroup)
{
    CALL_STACK_MESSAGE_NONE
    std::wstring normalizedRoot;
    if (root == NULL || (inheritedFromGroup && IsEqualGUID(TabGroupId, GUID{})) ||
        !Salamander::ProjectWorkspacePaths::Normalize(root, normalizedRoot))
    {
        ProjectWorkspaceRoot.clear();
        ProjectWorkspaceRestricted = false;
    }
    else
    {
        ProjectWorkspaceRoot.swap(normalizedRoot);
        ProjectWorkspaceRestricted = restrictNavigation;
    }
    ProjectWorkspaceInheritedFromGroup = inheritedFromGroup && HasProjectWorkspace();

    if (MainWindow != NULL)
        MainWindow->UpdatePanelTabTitle(this);
}

bool CFilesWindow::SetProjectWorkspaceFromCurrentPath()
{
    if (!Is(ptDisk) || GetPathW() == NULL || GetPathW()[0] == 0)
        return false;

    SetProjectWorkspace(GetPathW(), true);
    if (!HasProjectWorkspace())
        return false;

    if (!HasCustomTabPrefix())
    {
        std::wstring title = ProjectWorkspaceRoot;
        if (title.size() > 3 || title.size() <= 2 || title[1] != L':')
            while (title.size() > 1 && title.back() == L'\\')
                title.pop_back();

        const size_t separator = title.find_last_of(L'\\');
        std::wstring leaf = separator == std::wstring::npos ? title : title.substr(separator + 1);
        if (leaf.empty() && title.size() >= 2 && title[1] == L':')
            leaf = title.substr(0, 2);
        if (!leaf.empty())
            SetCustomTabPrefix(leaf.c_str());
    }

    if (MainWindow != NULL)
        MainWindow->UpdatePanelTabTitle(this);
    return true;
}

void CFilesWindow::ClearProjectWorkspace()
{
    CALL_STACK_MESSAGE_NONE
    SetProjectWorkspace(NULL, false);
}

void CFilesWindow::SetProjectWorkspaceRestricted(bool restricted)
{
    CALL_STACK_MESSAGE_NONE
    ProjectWorkspaceRestricted = HasProjectWorkspace() && restricted;
    if (MainWindow != NULL)
        MainWindow->UpdatePanelTabTitle(this);
}

BOOL CFilesWindow::IsProjectWorkspacePath(const wchar_t* path) const
{
    return HasProjectWorkspace() &&
           Salamander::ProjectWorkspacePaths::IsWithinProjectRoot(ProjectWorkspaceRoot.c_str(), path);
}

BOOL CFilesWindow::IsProjectWorkspacePathLexicallyInside(const wchar_t* path) const
{
    return HasProjectWorkspace() &&
           Salamander::ProjectWorkspacePaths::IsWithinLexically(ProjectWorkspaceRoot.c_str(), path);
}

BOOL CFilesWindow::IsCurrentPathInProjectWorkspace()
{
    if (!HasProjectWorkspace())
        return FALSE;
    if (Is(ptDisk))
        return IsProjectWorkspacePath(GetPathW());
    if (Is(ptZIPArchive) && GetZIPArchive() != NULL && GetZIPArchive()[0] != 0)
    {
        const char* archive = GetZIPArchive();
        const std::wstring wideArchive = SalMultiByteToWidePath(
            archive, IsValidPathUtf8Text(archive) ? CP_UTF8 : CP_ACP);
        return !wideArchive.empty() && IsProjectWorkspacePath(wideArchive.c_str());
    }
    return FALSE;
}

BOOL CFilesWindow::IsAtProjectWorkspaceRoot()
{
    return HasProjectWorkspace() && Is(ptDisk) && GetPathW() != NULL &&
           Salamander::ProjectWorkspacePaths::IsSameLexically(ProjectWorkspaceRoot.c_str(), GetPathW());
}

BOOL CFilesWindow::IsProjectWorkspaceRootPath(const wchar_t* path) const
{
    return HasProjectWorkspace() && path != NULL &&
           Salamander::ProjectWorkspacePaths::IsSameLexically(ProjectWorkspaceRoot.c_str(), path);
}

int CFilesWindow::GetPanelCode()
{
    CALL_STACK_MESSAGE_NONE
    return IsLeftPanel() ? PANEL_LEFT : PANEL_RIGHT;
}

void CFilesWindow::ClearPluginFSFromHistory(CPluginFSInterfaceAbstract* fs)
{
    CALL_STACK_MESSAGE_NONE
    PathHistory->ClearPluginFSFromHistory(fs);
}

BOOL SafeInvokeCommand(IContextMenu2* menu, CMINVOKECOMMANDINFO& ici)
{
    CALL_STACK_MESSAGE_NONE

    // temporarily lower thread's priority to prevent a confused shell extension from hogging the CPU
    HANDLE hThread = GetCurrentThread(); // pseudo-handle, no need to release
    int oldThreadPriority = GetThreadPriority(hThread);
    SetThreadPriority(hThread, THREAD_PRIORITY_NORMAL);

    BOOL ret = FALSE;
    __try
    {
        ret = menu->InvokeCommand(&ici) == S_OK;
    }
    __except (SHELL_EXTENSION_EXCEPTION_FILTER)
    {
        TRACE_E("Faulty shell extension threw an exception in SafeInvokeCommand.");
        ICExceptionHasOccured++;
    }

    SetThreadPriority(hThread, oldThreadPriority);
    return ret;
}

BOOL CFilesWindow::ClipboardPaste(BOOL onlyLinks, BOOL onlyTest, const char* pastePath)
{
    const std::string branchRoot = IsBranchView() ? SalWideToMultiBytePath(GetPathW(), CP_UTF8) : std::string();
    if (IsBranchView() && (branchRoot.empty() || branchRoot.size() >= sizeof(DropPath) ||
        onlyLinks || (pastePath != NULL && !Salamander::BranchView::IsRootDropTarget(GetPathW(), pastePath))))
        return FALSE; // S27d5b: only real-root copy/move, never focused row or arbitrary target.

    CALL_STACK_MESSAGE4("CFilesWindow::ClipboardPaste(%d, %d, %s)", onlyLinks, onlyTest, pastePath);
    IDataObject* dataObj;
    BOOL files = FALSE;       // check whether the clipboard data are files at all
    BOOL filesOnClip = FALSE; // check if there is our data on the clipboard for pasting files/directories
                              //  TRACE_I("CFilesWindow::ClipboardPaste() called: " << (onlyLinks ? "links " : "") <<
                              //          (onlyTest ? "test " : "") << (pastePath != NULL ? pastePath : "(null)"));
    const DWORD clipboardSequence = !onlyLinks && !onlyTest ? GetClipboardSequenceNumber() : 0;
    const HWND clipboardOwner = clipboardSequence ? GetClipboardOwner() : NULL;
    if (OleGetClipboard(&dataObj) == S_OK && dataObj != NULL)
    {
        if (IsBranchView() && IsFakeDataObject(dataObj, NULL, NULL, 0))
        {
            dataObj->Release();
            return FALSE;
        }
        const BOOL ourArchiveClipboard = !onlyLinks && !onlyTest && OurDataOnClipboard;
        if (!onlyLinks && !onlyTest && (IsFakeDataObject(dataObj, NULL, NULL, 0) || ourArchiveClipboard))
        { // Salamander "fake" data object on the clipboard -> paste files/directories from the archive
            BOOL pasteFromOurData = FALSE;
            if (SalShExtSharedMemView != NULL)
            {
                WaitForSingleObject(SalShExtSharedMemMutex, INFINITE);
                if (SalShExtSharedMemView->DoPasteFromSalamander &&
                    SalShExtSharedMemView->SalamanderMainWndPID == GetCurrentProcessId() &&
                    SalShExtSharedMemView->SalamanderMainWndTID == GetCurrentThreadId() &&
                    SalShExtSharedMemView->PastedDataID == SalShExtPastedData.GetDataID())
                {
                    pasteFromOurData = TRUE;
                    SalShExtSharedMemView->ClipDataObjLastGetDataTime = GetTickCount() - 60000; // probably no longer needed on W2K+: set last GetData() call one minute back to ensure smooth Release of the data object
                }
                ReleaseMutex(SalShExtSharedMemMutex);
            }

            if (pasteFromOurData)
            {
                // Archive clipboard actions are copy-only. Do not depend on Win32
                // clipboard rendering of PreferredDropEffect; OLE proxies may keep
                // the data object while OpenClipboard cannot expose that format.
                SalShExtPastedData.SetLock(TRUE);
                dataObj->Release(); // one instance still remains on the clipboard
                SalShExtPastedData.DoPasteOperation(TRUE, pastePath != NULL ? pastePath : GetPath());
                FocusFirstNewItem = TRUE; // if it will be a single new file, let the focus find it

                SalShExtPastedData.SetLock(FALSE);
                PostMessage(MainWindow->HWindow, WM_USER_SALSHEXT_TRYRELDATA, 0, 0); // after unlocking, perform data release if needed
                return TRUE;
            }
            if (ourArchiveClipboard)
            {
                // The clipboard still belongs to this archive copy, but the shared
                // hand-off state is unavailable. Never fall through and copy CLIPFAKE.
                dataObj->Release();
                return TRUE;
            }
        }

        BOOL ownRutine = FALSE; // are we able to do it ourselves?
        IEnumFORMATETC* enumFormat;
        UINT cfIdList = RegisterClipboardFormat(CFSTR_SHELLIDLIST);
        UINT cfFileContent = RegisterClipboardFormat(CFSTR_FILECONTENTS);
        if (SafeIDataObjectEnumFormatEtc(dataObj, DATADIR_GET, &enumFormat) == S_OK)
        {
            FORMATETC formatEtc;
            enumFormat->Reset();
            while (enumFormat->Next(1, &formatEtc, NULL) == S_OK)
            {
                if (formatEtc.cfFormat == cfIdList ||
                    formatEtc.cfFormat == cfFileContent && !onlyLinks) // file content (stored when copying from Windows Mobile (WinCE)) - cannot create shortcuts (not suitable for file content)
                {
                    files = TRUE;
                }
                if (formatEtc.cfFormat == CF_HDROP)
                    ownRutine = files = TRUE;
            }
            enumFormat->Release();
        }

        if (IsBranchView() && !ownRutine)
        {
            dataObj->Release();
            return FALSE; // Require native HDROP ingestion; no arbitrary Shell paste verb.
        }
        BOOL ourClipDataObject = FALSE;
        DWORD effect = 0;
        DWORD cutClipboardSequence = 0;
        if (ownRutine) // if there's a chance for our own handling, check if it's copy or move
        {
            DWORD dropEffect = 0;
            UINT cfPrefDrop = RegisterClipboardFormat(CFSTR_PREFERREDDROPEFFECT);
            UINT cfSalDataObject = RegisterClipboardFormat(SALCF_IDATAOBJECT);
            if (onlyLinks || onlyTest)
                ownRutine = FALSE; // we cannot handle links and testing is unnecessary

            if (OpenClipboard(HWindow))
            {
                const bool stillCurrent = clipboardSequence != 0 &&
                    GetClipboardSequenceNumber() == clipboardSequence && GetClipboardOwner() == clipboardOwner;
                if (!onlyLinks && !onlyTest)
                {
                    HANDLE handle = GetClipboardData(cfPrefDrop);
                    if (handle != NULL)
                    {
                        DWORD* effectPtr = (DWORD*)HANDLES(GlobalLock(handle));
                        if (effectPtr != NULL)
                        {
                            dropEffect = *effectPtr;
                            HANDLES(GlobalUnlock(handle));
                        }
                    }
                }
                if (GetClipboardData(cfSalDataObject) != NULL)
                    ourClipDataObject = TRUE;
                // Reading the preferred effect may render a delayed format.
                // Keep the resulting sequence while the same clipboard is locked.
                if (stillCurrent && (dropEffect & (DROPEFFECT_COPY | DROPEFFECT_MOVE)) == DROPEFFECT_MOVE)
                    cutClipboardSequence = GetClipboardSequenceNumber();
                CloseClipboard();
            }
            else
                TRACE_E("OpenClipboard() has failed!");

            if (!onlyLinks && !onlyTest && ownRutine)
            {
                effect = (dropEffect & (DROPEFFECT_COPY | DROPEFFECT_MOVE));
                if (effect == 0)
                    effect = DROPEFFECT_COPY; // Explorer usually provides this, but Copy is the safe fallback
            }
        }
        filesOnClip = files && ourClipDataObject;

        if (ownRutine) // execute our own routine - copy or move
        {
            if (IsBranchView())
                memcpy(DropPath, branchRoot.c_str(), branchRoot.size() + 1);
            else if (pastePath != NULL)
                lstrcpyn(DropPath, pastePath, SAL_MAX_PATH);
            else
                lstrcpyn(DropPath, GetPath(), SAL_MAX_PATH);
            struct ClipboardDropContext
            {
                CFilesWindow* Panel;
                DWORD CutSequence;
                HWND CutOwner;
            } context{this, cutClipboardSequence, clipboardOwner};
            const auto queueClipboardDrop = [](BOOL copy, char* target, CCopyMoveData* data, void* param) {
                const auto& paste = *static_cast<const ClipboardDropContext*>(param);
                if (!copy && data != NULL)
                {
                    data->CutClipboardSequence = paste.CutSequence;
                    data->CutClipboardOwner = paste.CutOwner;
                }
                return DoCopyMove(copy, target, data, paste.Panel);
            };
#ifdef new
#undef new
#define RESTORE_NEW_CLIPBOARD_DROP_TARGET
#endif
            CImpDropTarget* dropTarget = new (std::nothrow) CImpDropTarget(
                MainWindow->HWindow, queueClipboardDrop, &context, GetCurrentDirClipboard, this,
                DropEnd, this, NULL, NULL, NULL, NULL, UseOwnRutine, DoDragDropOper, this, NULL, NULL);
#ifdef RESTORE_NEW_CLIPBOARD_DROP_TARGET
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_NEW_CLIPBOARD_DROP_TARGET
#endif
            if (dropTarget != NULL)
            {
                OurClipDataObject = TRUE;
                POINTL pt;
                pt.x = pt.y = 0;
                DWORD eff = effect;
                dropTarget->DragEnter(dataObj, 0, pt, &effect);
                effect = eff;
                dropTarget->DragOver(0, pt, &effect);
                effect = eff;
                IDataObject* previousClipboardPasteDataObject = ClipboardPasteDataObject;
                ClipboardPasteDataObject = dataObj;
                dropTarget->Drop(dataObj, 0, pt, &eff);
                ClipboardPasteDataObject = previousClipboardPasteDataObject;

                FocusFirstNewItem = TRUE; // if it will be a single new file, let the focus find it

                dropTarget->Release();
                OurClipDataObject = FALSE;

                if (effect != DROPEFFECT_COPY)
                {
                    IdleRefreshStates = TRUE;  // force state variable check on next Idle
                    IdleCheckClipboard = TRUE; // also enable clipboard checking
                }

                // panel refresh is performed in DropCopyMove
            }
        }
        else
        {
            if (files && !onlyTest) // perform paste/pastelink
            {
                //        MainWindow->ReleaseMenuNew();  // Windows are not designed for multiple context menus

                IContextMenu2* menu = CreateIContextMenu2(MainWindow->HWindow, GetPath());
                if (menu != NULL)
                {
                    OurClipDataObject = ourClipDataObject;
                    CShellExecuteWnd shellExecuteWnd;
                    CMINVOKECOMMANDINFO ici;
                    ici.cbSize = sizeof(CMINVOKECOMMANDINFO);
                    ici.fMask = 0;
                    ici.hwnd = shellExecuteWnd.Create(MainWindow->HWindow, "SEW: CFilesWindow::ClipboardPaste onlyLinks=%d", onlyLinks);
                    if (onlyLinks)
                        ici.lpVerb = "pastelink";
                    else
                        ici.lpVerb = "paste";
                    ici.lpParameters = NULL;
                    ici.lpDirectory = GetPath();
                    ici.nShow = SW_SHOWNORMAL;
                    ici.dwHotKey = 0;
                    ici.hIcon = 0;

                    if (onlyLinks)
                        PasteLinkIsRunning++; // better to handle possible concurrency with multiple threads

                    SafeInvokeCommand(menu, ici);

                    if (onlyLinks && PasteLinkIsRunning > 0)
                        PasteLinkIsRunning--;

                    IdleRefreshStates = TRUE;  // force state variable check on next Idle
                    IdleCheckClipboard = TRUE; // also enable clipboard checking

                    FocusFirstNewItem = TRUE; // if it will be a single new file, let the focus find it

                    menu->Release();
                    OurClipDataObject = FALSE;
                }

                //--- refresh directories that are not auto-refreshed
                // we do not know the source directory (important for "move"), we will rely on
                // refresh when the main window is activated (it works for "copy" and "move", not for "pastelink");
                // because the operation runs in another thread there's no chance to ensure proper refresh,
                // so we post at least one, maybe it will help...;
                // 1/10 of a second to execute the operation or at least part of it
                Sleep(100);
                // announce a change in the target directory and its subdirectories
                MainWindow->PostChangeOnPathNotification(GetPath(), TRUE);
                // post refreshes to both panels (unless they auto-refresh - it won't reach FS panels)
                if (!MainWindow->LeftPanel->AutomaticRefresh || !MainWindow->RightPanel->AutomaticRefresh)
                {
                    // another 1/3 second for the operation or at least part of it; at least one panel
                    // is not refreshed - "worth" spending user's time
                    Sleep(300);

                    HANDLES(EnterCriticalSection(&TimeCounterSection));
                    int t1 = MyTimeCounter++;
                    int t2 = MyTimeCounter++;
                    HANDLES(LeaveCriticalSection(&TimeCounterSection));
                    if (!MainWindow->LeftPanel->AutomaticRefresh)
                    {
                        PostMessage(MainWindow->LeftPanel->HWindow, WM_USER_REFRESH_DIR, 0, t1);
                    }
                    if (!MainWindow->RightPanel->AutomaticRefresh)
                    {
                        PostMessage(MainWindow->RightPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2);
                    }
                }
            }
        }
        if (onlyTest && onlyLinks && files)
        {
            UINT cfPrefDrop = RegisterClipboardFormat(CFSTR_PREFERREDDROPEFFECT);
            if (OpenClipboard(MainWindow->HWindow))
            {
                HANDLE h = GetClipboardData(cfPrefDrop);
                if (h != NULL)
                {
                    void* ptr = HANDLES(GlobalLock(h));
                    if (ptr != NULL)
                    {
                        files = (*((DWORD*)ptr) & DROPEFFECT_LINK) != 0;
                        HANDLES(GlobalUnlock(h));
                    }
                }
                CloseClipboard();
            }
            else
                TRACE_E("OpenClipboard() has failed!");
        }

        dataObj->Release();
    }

    if (!filesOnClip)
    {
        if (MainWindow->LeftPanel->CutToClipChanged)
            MainWindow->LeftPanel->ClearCutToClipFlag(TRUE);
        if (MainWindow->RightPanel->CutToClipChanged)
            MainWindow->RightPanel->ClearCutToClipFlag(TRUE);
    }

    return files;
}

BOOL CFilesWindow::ClipboardPasteToArcOrFS(BOOL onlyTest, DWORD* pasteDefEffect)
{
    // Protected ZIP clipboard transfers cannot preserve the approved archive session here.
    if (IsProtectedZip())
        return FALSE;
    CALL_STACK_MESSAGE2("CFilesWindow::ClipboardPasteToArcOrFS(%d,)", onlyTest);
    if (pasteDefEffect != NULL)
        *pasteDefEffect = 0;
    BOOL ret = FALSE;
    IDataObject* dataObj;
    if (OleGetClipboard(&dataObj) == S_OK && dataObj != NULL)
    {
        CDragDropOperData* namesList = NULL;
        if (!onlyTest)
        {
            namesList = new CDragDropOperData;
            if (namesList == NULL)
                TRACE_E(LOW_MEMORY);
        }
        if (IsSimpleSelection(dataObj, namesList)) // check if these are files/directories from disk and if they come from the same path
        {
            ret = TRUE;
            // check if it's copy or move
            DWORD dropEffect = DROPEFFECT_COPY | DROPEFFECT_MOVE; // if we can't determine the effect, assume both (Copy takes priority)
            UINT cfPrefDrop = RegisterClipboardFormat(CFSTR_PREFERREDDROPEFFECT);
            if (OpenClipboard(HWindow))
            {
                HANDLE handle = GetClipboardData(cfPrefDrop);
                if (handle != NULL)
                {
                    DWORD* effect = (DWORD*)HANDLES(GlobalLock(handle));
                    if (effect != NULL)
                    {
                        dropEffect = *effect;
                        HANDLES(GlobalUnlock(handle));
                    }
                }
                CloseClipboard();
            }
            else
                TRACE_E("OpenClipboard() has failed!");
            dropEffect &= (DROPEFFECT_COPY | DROPEFFECT_MOVE);
            if (pasteDefEffect != NULL)
                *pasteDefEffect = dropEffect;

            if (!onlyTest && namesList != NULL) // if this is not just a test, perform the requested operation
            {
                BOOL moveOper = FALSE;
                if (Is(ptZIPArchive)) // Paste into archive
                {
                    int format = PackerFormatConfig.PackIsArchive(GetZIPArchive());
                    if (format != 0 &&                               // found a supported archive
                        PackerFormatConfig.GetUsePacker(format - 1)) // edit available?
                    {
                        if (dropEffect == (DROPEFFECT_COPY | DROPEFFECT_MOVE))
                            dropEffect = DROPEFFECT_COPY; // Copy has priority (it is safer to use)
                        if (dropEffect != 0)
                        {
                            namesList->HoldClipboardLease(dataObj);
                            DoDragDropOper(dropEffect == DROPEFFECT_COPY, TRUE, GetZIPArchive(),
                                           GetZIPPath(), namesList, this);
                            namesList = NULL;         // DoDragDropOper will deallocate it, so no need to do it here
                            FocusFirstNewItem = TRUE; // if it will be a single new file, let the focus find it
                            moveOper = dropEffect == DROPEFFECT_MOVE;
                        }
                        else
                            TRACE_E("CFilesWindow::ClipboardPasteToArcOrFS(): unexpected paste-effect!");
                    }
                }
                else
                {
                    if (Is(ptPluginFS) && GetPluginFS()->NotEmpty()) // Paste to FS
                    {
                        if ((dropEffect & DROPEFFECT_COPY) &&
                            GetPluginFS()->IsServiceSupported(FS_SERVICE_COPYFROMDISKTOFS))
                        {
                            dropEffect = DROPEFFECT_COPY;
                        }
                        else
                        {
                            if ((dropEffect & DROPEFFECT_MOVE) &&
                                GetPluginFS()->IsServiceSupported(FS_SERVICE_MOVEFROMDISKTOFS))
                            {
                                dropEffect = DROPEFFECT_MOVE;
                            }
                            else
                                dropEffect = 0;
                        }
                        if (dropEffect != 0)
                        {
                            char userPart[MAX_PATH];
                            if (GetPluginFS()->GetCurrentPath(userPart))
                            {
                                namesList->HoldClipboardLease(dataObj);
                                DoDragDropOper(dropEffect == DROPEFFECT_COPY, FALSE, GetPluginFS()->GetPluginFSName(),
                                               userPart, namesList, this);
                                namesList = NULL;         // DoDragDropOper will deallocate it, so no need to do it here
                                FocusFirstNewItem = TRUE; // if it will be a single new file, let the focus find it
                                moveOper = dropEffect == DROPEFFECT_MOVE;
                            }
                            else
                                TRACE_E("CFilesWindow::ClipboardPasteToArcOrFS(): unable to get current path from FS!");
                        }
                        else
                            TRACE_E("CFilesWindow::ClipboardPasteToArcOrFS(): unexpected paste-effect!");
                    }
                }
                if (moveOper) // Cut & Paste: we must clear the clipboard
                {
                    if (OpenClipboard(HWindow))
                    {
                        EmptyClipboard();
                        CloseClipboard();
                    }
                    else
                        TRACE_E("OpenClipboard() has failed!");
                    IdleRefreshStates = TRUE;  // force state variable check on next Idle
                    IdleCheckClipboard = TRUE; // also enable clipboard checking
                }
            }
        }
        if (namesList != NULL)
            delete namesList;
        dataObj->Release();
    }
    return ret;
}

void CFilesWindow::ClipboardCopy()
{
    // Archive entries use the explicit protected extraction path, not a clipboard file source.
    if (IsProtectedZip())
        return;
    CALL_STACK_MESSAGE1("CFilesWindow::ClipboardCopy()");
    ShellAction(this, saCopyToClipboard);
}

void CFilesWindow::ClipboardCut()
{
    // A protected archive session cannot be transferred to the clipboard's deferred cut operation.
    if (IsProtectedZip())
        return;
    CALL_STACK_MESSAGE1("CFilesWindow::ClipboardCut()");
    ShellAction(this, saCutToClipboard);
}

BOOL CFilesWindow::ClipboardPasteLinks(BOOL onlyTest)
{
    CALL_STACK_MESSAGE2("CFilesWindow::ClipboardPasteLinks(%d)", onlyTest);
    return ClipboardPaste(TRUE, onlyTest);
}

BOOL CFilesWindow::IsTextOnClipboard()
{
    CALL_STACK_MESSAGE1("CFilesWindow::IsTextOnClipboard()");
    BOOL text = FALSE;

    int attempt = 1;
    while (1)
    {
        if (OpenClipboard(HWindow))
        {
            HANDLE handle = GetClipboardData(CF_TEXT);
            if (handle != NULL)
            {
                char* path = (char*)HANDLES(GlobalLock(handle));
                if (path != NULL)
                {
                    text = TRUE;
                    HANDLES(GlobalUnlock(handle));
                }
            }
            CloseClipboard();
            break;
        }
        else
        {
            if (attempt++ <= 10)
                Sleep(10); // wait to see if the clipboard gets released (max. 100 ms)
            else
            {
                TRACE_E("OpenClipboard() has failed!");
                break;
            }
        }
    }
    return text;
}

BOOL CFilesWindow::PostProcessPathFromUser(HWND parent, char (&buff)[SAL_MAX_PATH])
{
    if (!IsFileURLPath(buff) && IsPluginFSPath(buff))
        return TRUE; // let the FS plugin handle the processing

    // trim spaces at the beginning and the end
    CutSpacesFromBothSides(buff);

    // trim quotes, see https://forum.altap.cz/viewtopic.php?t=4160
    CutDoubleQuotesFromBothSides(buff);

    if (IsFileURLPath(buff)) // it is a URL: convert URL (file://) to a Windows path
    {
        char path[MAX_PATH];
        DWORD pathLen = _countof(path);
        if (PathCreateFromUrl(buff, path, &pathLen, 0) == S_OK)
            strcpy_s(buff, path);
        else
        {
            SalMessageBox(parent, LoadStr(IDS_THEPATHISINVALID), LoadStr(IDS_ERRORCHANGINGDIR),
                          MB_OK | MB_ICONEXCLAMATION);
            return FALSE;
        }
        return TRUE;
    }
    else
    {
        if (IsPluginFSPath(buff))
            return TRUE; // let the FS plugin handle the processing
    }

    // expand ENV variables (as frequently requested on the forum and for internal use)
    // if an ENV variable does not exist, a directory with the same name gets a chance to be expanded
    char expandedBuff[_countof(buff) + 1];
    DWORD auxRes = ExpandEnvironmentStrings(buff, expandedBuff, _countof(expandedBuff));
    if (auxRes == 0 || auxRes > _countof(buff))
    {
        TRACE_E("ExpandEnvironmentStrings failed.");
        return FALSE;
    }
    else
    {
        strcpy(buff, expandedBuff);
    }

    return TRUE;
}

void CFilesWindow::ClipboardPastePath()
{
    CALL_STACK_MESSAGE1("CFilesWindow::ClipboardPastePath()");
    char buff[SAL_MAX_PATH];
    buff[0] = 0;
    BOOL changePath = FALSE;

    if (OpenClipboard(HWindow))
    {
        HANDLE handle = GetClipboardData(CF_UNICODETEXT);
        if (handle != NULL)
        {
            WCHAR* pathW = (WCHAR*)HANDLES(GlobalLock(handle));
            if (pathW != NULL)
            {
                while (*pathW != 0 && *pathW <= L' ')
                    pathW++; // trim spaces+CR+LF before the path
                if (ConvertU2A(pathW, -1, buff, _countof(buff)))
                    changePath = TRUE;
                else
                {
                    if (buff[0] != 0 && GetLastError() == ERROR_INSUFFICIENT_BUFFER)
                        changePath = TRUE; // if the buffer is small, ignore it (same as ANSI version)
                }
                HANDLES(GlobalUnlock(handle));
            }
        }
        if (!changePath) // probably not Unicode, try ANSI (when Unicode is present ANSI is usually broken - without diacritics)
        {
            handle = GetClipboardData(CF_TEXT);
            char* path = (char*)HANDLES(GlobalLock(handle));
            if (path != NULL)
            {
                while (*path != 0 && *path <= ' ')
                    path++; // trim spaces+CR+LF before the path
                lstrcpyn(buff, path, _countof(buff));

                changePath = TRUE;
                HANDLES(GlobalUnlock(handle));
            }
        }
        CloseClipboard();
    }
    else
        TRACE_E("OpenClipboard() has failed!");
    if (changePath && PostProcessPathFromUser(HWindow, buff))
        ChangeDir(buff); // change path
}

void CFilesWindow::ChangeFilter(BOOL disable)
{
    CALL_STACK_MESSAGE1("CFilesWindow::ChangeFilter()");
    BeginStopRefresh(); // we do not need any refreshes
    if (disable || CFilterDialog(HWindow, &Filter, Configuration.FilterHistory, &FilterEnabled /*, &FilterInverse*/).Execute() == IDOK)
    {
        if (disable)
        {
            FilterEnabled = FALSE;
        }
        HANDLES(EnterCriticalSection(&TimeCounterSection));
        int t1 = MyTimeCounter++;
        HANDLES(LeaveCriticalSection(&TimeCounterSection));
        PostMessage(HWindow, WM_USER_REFRESH_DIR, 0, t1);
        UpdateFilterSymbol();
        DirectoryLineSetText();
        DirectoryLine->InvalidateIfNeeded();
    }
    UpdateWindow(MainWindow->HWindow);
    EndStopRefresh();
}

BOOL CFilesWindow::OnLButtonDown(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    KillQuickRenameTimer(); // prevent possible opening of QuickRenameWindow
    LButtonDown.x = LOWORD(lParam);
    LButtonDown.y = HIWORD(lParam);
    LButtonDownTime = GetTickCount();
    DragBoxLeft = 1;
    FocusedSinceClick = FALSE;

    BOOL noBeginDrag = FALSE; // user drags with the left button and then adds the right button
    if (BeginDragDrop)
    {
        noBeginDrag = TRUE;
        ReleaseCapture();
        BeginDragDrop = 0;
    }
    if (DragBox)
    {
        EndDragBox();
        noBeginDrag = TRUE;
    }

    // compatibility with Windows Explorer: clicking outside (in either the active or inactive panel)
    // means confirming the rename; other actions (Alt+Tab), unlike Explorer, are considered
    // as canceling the rename
    if (!MainWindow->DoQuickRename())
    {
        *lResult = 0;
        return TRUE;
    }

    MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit
    if (Dirs->Count + Files->Count == 0)
    {
        if (GetFocus() != GetListBoxHWND())
            MainWindow->FocusPanel(this);
        if (Is(ptDisk))
            RefreshDirectory();
    }
    else
    {
        BOOL dontSetSince = FALSE;
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        const int index = GetIndex(x, y);
        if (index >= 0 && index < Dirs->Count + Files->Count)
        {
            if ((GetKeyState(VK_CONTROL) & 0x8000) != 0 &&
                    (GetKeyState(VK_MENU) & 0x8000) == 0 &&
                    (GetKeyState(VK_SHIFT) & 0x8000) == 0 ||
                (GetKeyState(VK_SHIFT) & 0x8000) != 0 &&
                    (GetKeyState(VK_MENU) & 0x8000) == 0 &&
                    (GetKeyState(VK_CONTROL) & 0x8000) == 0)
            {
                if (GetFocus() != GetListBoxHWND())
                    MainWindow->FocusPanel(this);
                if (GetKeyState(VK_SHIFT) & 0x8000) // shift + lButton -> extended selection
                {
                    int first = GetCaretIndex();
                    int last = index;
                    if (first != last)
                    {
                        // group deselect / select based on the item captured when Shift was pressed
                        SetSelRange(SelectItems, first, last);
                    }
                    FocusedSinceClick = (index == FocusedIndex);
                    dontSetSince = TRUE;
                    SetCaretIndex(index, TRUE);
                    if (first != last)
                        RepaintListBox(DRAWFLAG_DIRTY_ONLY | DRAWFLAG_SKIP_VISTEST);
                }
                else // ctrl+lbutton -> normal selection
                {
                    BOOL select = GetSel(index);
                    SetSel(!select, index);
                    FocusedSinceClick = (index == FocusedIndex);
                    dontSetSince = TRUE;
                    SetCaretIndex(index, TRUE, TRUE);
                }
                PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
            }
            if (index == 0 && index < Dirs->Count && strcmp(Dirs->At(0).Name, "..") == 0)
            {
                // hack for UpDir where we want to allow box dragging (d&d does not make sense here anyway)
                if (GetFocus() != GetListBoxHWND())
                    MainWindow->FocusPanel(this);
                if (!noBeginDrag)
                    BeginBoxSelect = 1;
            }
            else
            {
                int oldPT = PersistentTracking;
                PersistentTracking = TRUE;
                SetCapture(GetListBoxHWND());
                PersistentTracking = oldPT;
                BeginDragDrop = 1;
                DragDropLeftMouseBtn = TRUE;
            }
            if (TrackingSingleClick)
                SingleClickAnchorIndex = index;
            if (!dontSetSince)
                FocusedSinceClick = (index == FocusedIndex) && GetFocus() == GetListBoxHWND();
            SetCaretIndex(index, TRUE);
        }
        else
        {
            if (GetFocus() != GetListBoxHWND())
                MainWindow->FocusPanel(this);
            //      if (!Configuration.FullRowSelect) BeginBoxSelect = 1;
            if (!noBeginDrag)
                BeginBoxSelect = 1;
        }
    }
    *lResult = 0;
    return TRUE;
}

BOOL CFilesWindow::OnLButtonUp(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    if (BeginDragDrop)
    {
        int oldPT = PersistentTracking;
        PersistentTracking = TRUE;
        ReleaseCapture();
        PersistentTracking = oldPT;
        KillTimer(GetListBoxHWND(), IDT_DRAGDROPTESTAGAIN);
    }

    if (BeginDragDrop && GetFocus() != GetListBoxHWND())
    {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        int index = GetIndex(x, y);
        MainWindow->FocusPanel(this);
        if (index >= 0 && index < Dirs->Count + Files->Count)
            SetCaretIndex(index, TRUE);
    }
    if (DragBox)
        EndDragBox();

    if (BeginDragDrop && FocusedSinceClick &&
        Configuration.ClickQuickRename && !Configuration.SingleClick)
    {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        RECT labelRect;
        int index = GetIndex(x, y, FALSE, &labelRect);
        if (index >= 0 && index < Dirs->Count + Files->Count && index == FocusedIndex &&
            x >= labelRect.left && x < labelRect.right &&
            y >= labelRect.top && y < labelRect.bottom)
        {
            QuickRenameIndex = index;
            QuickRenameRect = labelRect;
            QuickRenameTimer = SetTimer(GetListBoxHWND(), IDT_QUICKRENAMEBEGIN,
                                        GetDoubleClickTime() + 10, NULL);
        }
    }

    if (TrackingSingleClick)
    {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        int index = GetIndex(x, y);
        MainWindow->FocusPanel(this);
        if (TrackingSingleClick && SingleClickAnchorIndex != -1 &&
            index >= 0 && index < Dirs->Count + Files->Count &&
            SingleClickAnchorIndex == index)
        {
            TrackingSingleClick = 0;
            SetSingleClickIndex(-1);
            PostMessage(GetListBoxHWND(), WM_LBUTTONDBLCLK, wParam, lParam);
        }
    }

    BeginDragDrop = 0;
    BeginBoxSelect = 0;

    return FALSE;
}

BOOL CFilesWindow::OnLButtonDblclk(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    KillQuickRenameTimer(); // prevent possible opening of QuickRenameWindow
    FocusedSinceClick = FALSE;
    MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit
    if (GetFocus() != GetListBoxHWND())
        MainWindow->FocusPanel(this);
    int x = LOWORD(lParam);
    int y = HIWORD(lParam);
    int index = GetIndex(x, y);
    if (index >= 0 && index < Dirs->Count + Files->Count)
    {
        SetCaretIndex(index, TRUE);
        if ((GetKeyState(VK_MENU) & 0x8000) != 0 &&
            (GetKeyState(VK_SHIFT) & 0x8000) == 0 &&
            (GetKeyState(VK_CONTROL) & 0x8000) == 0)
        {
            CtrlPageDnOrEnter(VK_RETURN);
        }
        else
        {
            Execute(index);
        }
    }
    *lResult = 0;
    return TRUE;
}

BOOL CFilesWindow::OnRButtonDown(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    MainWindow->ResetPanelTabMouseWheelContextMenuSuppression();
    KillQuickRenameTimer(); // prevent possible opening of QuickRenameWindow
    BOOL selecting = ((GetKeyState(VK_CONTROL) & 0x8000) != 0) ^
                     (Configuration.PrimaryContextMenu == FALSE);

    BOOL noBeginDrag = FALSE; // user drags with the left button and then adds the right one
    if (BeginDragDrop)
    {
        noBeginDrag = TRUE;
        ReleaseCapture();
        BeginDragDrop = 0;
    }
    if (DragBox)
    {
        EndDragBox();
        noBeginDrag = TRUE;
    }

    LButtonDown.x = LOWORD(lParam);
    LButtonDown.y = HIWORD(lParam);
    LButtonDownTime = GetTickCount();
    DragBoxLeft = 0;
    MainWindow->CancelPanelsUI(); // cancel QuickSearch and QuickEdit
    if (Dirs->Count + Files->Count == 0)
    {
        if (GetFocus() != GetListBoxHWND())
            MainWindow->FocusPanel(this);
    }
    else
    {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);
        int index = GetIndex(x, y);
        if (index >= 0 && index < Dirs->Count + Files->Count)
        {
            if (selecting)
            {
                if (GetFocus() != GetListBoxHWND())
                    MainWindow->FocusPanel(this);

                if (GetKeyState(VK_SHIFT) & 0x8000) // shift + rButton -> extended selection
                {
                    int first = GetCaretIndex();
                    int last = index;
                    if (first != last)
                    {
                        // group deselect/select based on the first item
                        SetSelRange(!GetSel(first), first, last);
                    }
                    SetCaretIndex(last, TRUE, TRUE);
                    if (first != last)
                        RepaintListBox(DRAWFLAG_DIRTY_ONLY | DRAWFLAG_SKIP_VISTEST);
                }
                else
                {
                    DragSelect = TRUE;
                    SetCapture(GetListBoxHWND());
                    BOOL select = GetSel(index);
                    SelectItems = !select;
                    SetSel(!select, index);
                    SetCaretIndex(index, TRUE, TRUE);
                    ScrollObject.BeginScroll();
                }
                PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
            }
            else
            {
                if (index == 0 && index < Dirs->Count && strcmp(Dirs->At(0).Name, "..") == 0)
                {
                    // hack for UpDir where we want to allow box dragging (drag&drop does not make sense here anyway)
                    if (GetFocus() != GetListBoxHWND())
                        MainWindow->FocusPanel(this);
                    if (!noBeginDrag)
                        BeginBoxSelect = 1;
                }
                else
                {
                    int oldPT = PersistentTracking;
                    PersistentTracking = TRUE;
                    SetCapture(GetListBoxHWND());
                    PersistentTracking = oldPT;
                    BeginDragDrop = 1;
                    DragDropLeftMouseBtn = FALSE;
                }
                SetCaretIndex(index, TRUE);
            }
        }
        else
        {
            if (GetFocus() != GetListBoxHWND())
                MainWindow->FocusPanel(this);
            if (!noBeginDrag /*&& !Configuration.FullRowSelect*/)
                BeginBoxSelect = 1;
        }
    }
    *lResult = 0;
    return TRUE;
}

BOOL CFilesWindow::OnRButtonUp(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    KillQuickRenameTimer(); // prevent possible opening of QuickRenameWindow
    int x = LOWORD(lParam);
    int y = HIWORD(lParam);
    int index = GetIndex(x, y);

    if (BeginDragDrop)
    {
        int oldPT = PersistentTracking;
        PersistentTracking = TRUE;
        ReleaseCapture();
        PersistentTracking = oldPT;
        KillTimer(GetListBoxHWND(), IDT_DRAGDROPTESTAGAIN);
    }

    int mx = abs(LButtonDown.x - x);
    int my = abs(LButtonDown.y - y);

    BOOL contextMenu = (mx <= GetSystemMetrics(SM_CXDRAG) || my < GetSystemMetrics(SM_CYDRAG)) && !DragSelect || DragBox;

    if (DragSelect)
    {
        ScrollObject.EndScroll();
        ReleaseCapture();
        KillTimer(GetListBoxHWND(), IDT_SCROLL); // it might still be running
        DragSelect = FALSE;
    }
    if (DragBox)
        EndDragBox();
    if (BeginDragDrop && GetFocus() != GetListBoxHWND())
    {
        if (GetFocus() != GetListBoxHWND())
            MainWindow->FocusPanel(this);
        if (index >= 0 && index < Dirs->Count + Files->Count)
            SetCaretIndex(index, TRUE);
    }
    BeginDragDrop = 0;
    BeginBoxSelect = 0;
    if (contextMenu)
    {
        POINT screenPt = {x, y};
        ClientToScreen(GetListBoxHWND(), &screenPt);
        if (MainWindow->ShouldSuppressPanelTabMouseWheelContextMenu(screenPt))
        {
            *lResult = 0;
            return TRUE;
        }

        if (GetFocus() != GetListBoxHWND())
            MainWindow->FocusPanel(this);
        if (index >= 0 && index < Dirs->Count + Files->Count)
        {
            SetCaretIndex(index, TRUE);

            if (GetSelCount() > 0) // is there a selection?
            {
                if (index < Dirs->Count && !Dirs->At(index).Selected ||
                    index >= Dirs->Count && !Files->At(index - Dirs->Count).Selected)
                {                                                   // check if it click was on a selected item (otherwise selection must be cleared)
                    SetSel(FALSE, -1, TRUE);                        // explicit redraw
                    PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0); // sel-change notify
                    UpdateWindow(MainWindow->HWindow);
                }
            }

            UserWorkedOnThisPath = TRUE;
            ShellAction(this, saContextMenu);
        }
        else
        {
            if (GetSelCount() > 0) // we must clear the selection (this menu is for the panel - click was outside the items)
            {
                SetSel(FALSE, -1, TRUE);                        // explicit redraw
                PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0); // sel-change notify
                UpdateWindow(MainWindow->HWindow);
            }

            UserWorkedOnThisPath = TRUE;
            ShellAction(this, saContextMenu, FALSE, TRUE, TRUE); // menu only for the panel (click was outside any listed items)
        }
        *lResult = 0;
        return TRUE; // we do not want WM_CONTEXTMENU to be generated
    }
    return FALSE;
}

BOOL CFilesWindow::IsDragDropSafe(int x, int y)
{
    // user does not want our safer drag-and-drop
    if (!Configuration.UseDragDropMinTime)
        return TRUE;

    // allow dragging outside the main window for a quick file drop
    POINT pt;
    pt.x = x;
    pt.y = y;
    ClientToScreen(HWindow, &pt);
    HWND hWndHit = WindowFromPoint(pt);
    HWND hTopHit = GetTopLevelParent(hWndHit);
    if (hWndHit != NULL && hTopHit != NULL && hTopHit != MainWindow->HWindow)
        return TRUE;

    // enough time has passed since the start of dragging
    if ((int)(GetTickCount() - LButtonDownTime) > Configuration.DragDropMinTime)
        return TRUE;

    return FALSE;
}

void CFilesWindow::OfferArchiveUpdateIfNeededAux(HWND parent, int textID, BOOL* archMaybeUpdated)
{
    *archMaybeUpdated = FALSE;
    if (AssocUsed) // if the user edited files from the archive we must update them before archive operations, otherwise we would be working with outdated versions of the edited files stored directly inside the archive
    {
        // show info about the need to update the archive that contains edited files
        char text[MAX_PATH + 500];
        sprintf(text, LoadStr(textID), GetZIPArchive());
        SalMessageBox(parent, text, LoadStr(IDS_INFOTITLE),
                      MSGBOXEX_OK | MSGBOXEX_ICONINFORMATION | MSGBOXEX_SILENT);
        // package the changed files, prepare them for further use
        BOOL someFilesChanged;
        UnpackedAssocFiles.CheckAndPackAndClear(parent, &someFilesChanged, archMaybeUpdated);
        SetEvent(ExecuteAssocEvent); // trigger file cleanup
        DiskCache.WaitForIdle();
        ResetEvent(ExecuteAssocEvent); // end file cleanup

        // if edited files might be in the disk cache, drop them to ensure they are re-extracted when accessed again
        if (someFilesChanged)
        {
            char buf[MAX_PATH];
            StrICpy(buf, GetZIPArchive()); // in the disk cache the archive name is in lowercase (allows case-insensitive comparison with Windows file system name)
            DiskCache.FlushCache(buf);
        }
        AssocUsed = FALSE;
    }
}

void CFilesWindow::OfferArchiveUpdateIfNeeded(HWND parent, int textID, BOOL* archMaybeUpdated)
{
    BeginStopRefresh(); // no refreshes needed

    OfferArchiveUpdateIfNeededAux(parent, textID, archMaybeUpdated);

    CFilesWindow* otherPanel = MainWindow->GetOtherPanel(this);
    BOOL otherPanelArchMaybeUpdated = FALSE;
    if (otherPanel->Is(ptZIPArchive) && StrICmp(GetZIPArchive(), otherPanel->GetZIPArchive()) == 0)
    { // the same archive is in the other panel, we must update it as well
        otherPanel->OfferArchiveUpdateIfNeededAux(parent, textID, &otherPanelArchMaybeUpdated);
        if (otherPanelArchMaybeUpdated)
            *archMaybeUpdated = TRUE;
    }
    if (*archMaybeUpdated)
    {
        // a bit of a hack: the user pressed F5 but instead we force an archive update and panel
        // refresh ... so they have to press F5 again (this could be handled via PostMessage(uMsg,
        // wParam, lParam), but it's better if the user checks the selection in the panel first and then presses F5 again)
        // this is a very marginal case, so this should be sufficient
        HANDLES(EnterCriticalSection(&TimeCounterSection));
        int t1 = MyTimeCounter++;
        int t2 = MyTimeCounter++;
        HANDLES(LeaveCriticalSection(&TimeCounterSection));

        PostMessage(HWindow, WM_USER_REFRESH_DIR, 0, t1);
        if (otherPanelArchMaybeUpdated)
            PostMessage(otherPanel->HWindow, WM_USER_REFRESH_DIR, 0, t2);
    }

    EndStopRefresh();
}


static void AppendTipText(char* text, int textSize, const char* line)
{
    if (line == NULL || line[0] == 0 || text == NULL || textSize <= 0)
        return;
    int len = (int)strlen(text);
    if (len > 0 && len < textSize - 1)
    {
        text[len++] = '\n';
        text[len] = 0;
    }
    CopyStringTruncateUtf8(text + len, textSize - len, line);
}

static void AppendTipLine(char* text, int textSize, int resID, const char* value)
{
    if (value == NULL || value[0] == 0 || text == NULL || textSize <= 0)
        return;
    std::string line(LoadStr(resID));
    line.append(value);
    AppendTipText(text, textSize, line.c_str());
}

static void FormatTipFileTime(const FILETIME* ft, char* buf, int bufSize)
{
    buf[0] = 0;
    FILETIME localFT;
    SYSTEMTIME st;
    char date[80];
    char time[80];
    date[0] = 0;
    time[0] = 0;
    if (FileTimeToLocalFileTime(ft, &localFT) && FileTimeToSystemTime(&localFT, &st))
    {
        GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, date, _countof(date));
        GetTimeFormat(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &st, NULL, time, _countof(time));
        _snprintf_s(buf, bufSize, _TRUNCATE, "%s %s", date, time);
    }
}


static BOOL IsKnownExt(const CFileData* f, const char* const* exts, int count)
{
    if (f == NULL || f->Ext == NULL || f->Ext[0] == 0)
        return FALSE;
    for (int i = 0; i < count; i++)
    {
        // Historically CFileData::Ext can be either ".ext" or "ext" depending on source.
        if (StrICmp(f->Ext, exts[i]) == 0 ||
            exts[i][0] == '.' && StrICmp(f->Ext, exts[i] + 1) == 0)
        {
            return TRUE;
        }
    }
    return FALSE;
}



static BOOL AppendMultiBytePathToWide(std::wstring& target, const char* text)
{
    if (text == NULL || text[0] == 0)
        return FALSE;
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, -1, NULL, 0);
    UINT codePage = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (len == 0)
    {
        codePage = CP_ACP;
        flags = 0;
        len = MultiByteToWideChar(codePage, flags, text, -1, NULL, 0);
    }
    if (len <= 1)
        return FALSE;
    std::vector<wchar_t> converted(len);
    if (MultiByteToWideChar(codePage, flags, text, -1, &converted[0], len) <= 0)
        return FALSE;
    target.append(&converted[0]);
    return TRUE;
}


static BOOL FormatPanelTipName(const CFileData* f, char* name, int nameSize)
{
    if (name == NULL || nameSize <= 0)
        return FALSE;
    name[0] = 0;
    if (f == NULL)
        return FALSE;

    const int maxNameChars = 96;
    std::wstring nameW;
    if (f->UseWideName())
        nameW.assign((const wchar_t*)f->NameW);
    else
        AppendMultiBytePathToWide(nameW, f->Name);
    if (!nameW.empty())
    {
        if ((int)nameW.length() > maxNameChars)
        {
            int cut = maxNameChars - 3;
            if (cut > 0 && cut < (int)nameW.length() && nameW[cut - 1] >= 0xD800 && nameW[cut - 1] <= 0xDBFF)
                cut--;
            nameW.resize(cut);
            nameW.append(L"...");
        }
        if (WideCharToMultiByte(CP_UTF8, 0, nameW.c_str(), -1, name, nameSize, NULL, NULL) > 0)
            return TRUE;
    }

    lstrcpyn(name, f->Name, nameSize);
    return name[0] != 0;
}

static BOOL BuildPanelFilePathW(const wchar_t* panelPathW, const char* panelPath, const CFileData* f, std::wstring& pathW)
{
    pathW.clear();
    if (f == NULL)
        return FALSE;
    if (panelPathW != NULL && panelPathW[0] != 0)
        pathW.assign((const wchar_t*)panelPathW);
    else if (panelPath != NULL && panelPath[0] != 0)
        AppendMultiBytePathToWide(pathW, panelPath);
    if (pathW.empty())
        return FALSE;
    if (pathW[pathW.length() - 1] != L'\\')
        pathW.append(1, L'\\');
    if (f->UseWideName())
        pathW.append((const wchar_t*)f->NameW);
    else if (!AppendMultiBytePathToWide(pathW, f->Name))
        return FALSE;
    return TRUE;
}

static BOOL WideTextToUtf8(const wchar_t* text, std::string& utf8)
{
    utf8.clear();
    if (text == NULL || text[0] == L'\0')
        return FALSE;
    const int required = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, -1, NULL, 0, NULL, NULL);
    if (required <= 1)
        return FALSE;
    utf8.resize(required);
    if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, -1, &utf8[0], required, NULL, NULL) <= 0)
    {
        utf8.clear();
        return FALSE;
    }
    utf8.resize(required - 1);
    return TRUE;
}

static BOOL WideTextContainsReplacementCharacter(const wchar_t* text)
{
    return text != NULL && wcschr(text, 0xfffd) != NULL;
}

static BOOL AppendShellPropertyLine(char* text, int textSize, IPropertyStore* store, REFPROPERTYKEY key)
{
    if (store == NULL)
        return FALSE;
    PROPVARIANT value;
    PropVariantInit(&value);
    BOOL ret = FALSE;
    if (SUCCEEDED(store->GetValue(key, &value)) && value.vt != VT_EMPTY && value.vt != VT_NULL)
    {
        PWSTR display = NULL;
        if (SUCCEEDED(PSFormatForDisplayAlloc(key, value, PDFF_DEFAULT, &display)) && display != NULL && display[0] != 0 &&
            !WideTextContainsReplacementCharacter(display))
        {
            std::string valueText;
            if (WideTextToUtf8(display, valueText))
            {
                std::string nameText;
                IPropertyDescription* desc = NULL;
                if (SUCCEEDED(PSGetPropertyDescription(key, IID_IPropertyDescription, (void**)&desc)) && desc != NULL)
                {
                    LPWSTR name = NULL;
                    if (SUCCEEDED(desc->GetDisplayName(&name)) && name != NULL)
                    {
                        WideTextToUtf8(name, nameText);
                        CoTaskMemFree(name);
                    }
                    desc->Release();
                }
                if (!nameText.empty())
                {
                    std::string line(nameText);
                    line.append(": ");
                    line.append(valueText);
                    AppendTipText(text, textSize, line.c_str());
                    ret = TRUE;
                }
            }
            CoTaskMemFree(display);
        }
    }
    PropVariantClear(&value);
    return ret;
}

static CPanelTipCategory GetPanelTipCategory(const CFileData* f)
{
    static const char* const executableExts[] = {".exe", ".dll", ".ocx", ".cpl", ".sys", ".scr"};
    static const char* const imageExts[] = {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".tif", ".tiff", ".webp", ".heic", ".ico"};
    static const char* const audioExts[] = {".mp3", ".wav", ".wma", ".flac", ".m4a", ".aac", ".ogg"};
    static const char* const videoExts[] = {".mp4", ".mkv", ".avi", ".mov", ".wmv", ".webm", ".m4v"};
    static const char* const documentExts[] = {".pdf", ".doc", ".docx", ".xls", ".xlsx", ".ppt", ".pptx", ".odt", ".ods", ".txt", ".rtf"};
    static const char* const archiveExts[] = {".zip", ".7z", ".rar", ".cab", ".tar", ".gz", ".bz2", ".xz", ".iso"};

    if (IsKnownExt(f, executableExts, _countof(executableExts)))
        return ptcExecutable;
    if (IsKnownExt(f, imageExts, _countof(imageExts)))
        return ptcImage;
    if (IsKnownExt(f, audioExts, _countof(audioExts)))
        return ptcAudio;
    if (IsKnownExt(f, videoExts, _countof(videoExts)))
        return ptcVideo;
    if (IsKnownExt(f, documentExts, _countof(documentExts)))
        return ptcDocument;
    if (IsKnownExt(f, archiveExts, _countof(archiveExts)))
        return ptcArchive;
    return ptcUnknown;
}

static BOOL AppendLegacyOggProperties(char* text, int textSize, const wchar_t* pathW)
{
    SalLegacyAudioMetadata::CTextProperties properties;
    if (!SalLegacyAudioMetadata::ReadOggTextProperties(pathW, properties))
        return FALSE;

    BOOL appended = FALSE;
    struct CProperty
    {
        const char* Key;
        const PROPERTYKEY* PropertyKey;
    };
    static const CProperty knownProperties[] = {
        {"TITLE", &PKEY_Title},
        {"ARTIST", &PKEY_Music_Artist},
        {"ALBUM", &PKEY_Music_AlbumTitle},
    };
    for (size_t i = 0; i < _countof(knownProperties); ++i)
    {
        const std::string* value = SalLegacyAudioMetadata::FindProperty(properties, knownProperties[i].Key);
        if (value == NULL)
            continue;

        IPropertyDescription* description = NULL;
        if (SUCCEEDED(PSGetPropertyDescription(*knownProperties[i].PropertyKey, IID_IPropertyDescription,
                                               reinterpret_cast<void**>(&description))) && description != NULL)
        {
            LPWSTR displayName = NULL;
            if (SUCCEEDED(description->GetDisplayName(&displayName)) && displayName != NULL)
            {
                std::string name;
                if (WideTextToUtf8(displayName, name))
                {
                    std::string line(name);
                    line.append(": ");
                    line.append(*value);
                    AppendTipText(text, textSize, line.c_str());
                    appended = TRUE;
                }
                CoTaskMemFree(displayName);
            }
            description->Release();
        }
    }
    return appended;
}

static BOOL IsLegacyOggFile(const CFileData* file)
{
    static const char* const extensions[] = {".ogg", ".oga", ".opus"};
    return IsKnownExt(file, extensions, _countof(extensions));
}

static BOOL AppendCategoryProperties(char* text, int textSize, const wchar_t* pathW, CPanelTipCategory category, BOOL legacyOgg)
{
    BOOL appended = legacyOgg ? AppendLegacyOggProperties(text, textSize, pathW) : FALSE;
    PROPERTYKEY keys[10];
    int count = GetPanelTipPropertyKeys(category, keys, _countof(keys));
    if (count == 0)
        return appended;

    IPropertyStore* store = NULL;
    if (FAILED(SHGetPropertyStoreFromParsingName(pathW, NULL, GPS_DEFAULT, IID_IPropertyStore, (void**)&store)) || store == NULL)
        return appended;
    for (int i = 0; i < count; i++)
    {
        if (legacyOgg && (IsEqualPropertyKey(keys[i], PKEY_Title) ||
                          IsEqualPropertyKey(keys[i], PKEY_Music_Artist) ||
                          IsEqualPropertyKey(keys[i], PKEY_Music_AlbumTitle)))
            continue;
        appended |= AppendShellPropertyLine(text, textSize, store, keys[i]);
    }
    store->Release();
    return appended;
}

void CFilesWindow::GetPanelItemToolTip(DWORD id, char* text, int textSize)
{
    CALL_STACK_MESSAGE2("CFilesWindow::GetPanelItemToolTip(0x%X, , )", id);
    if (text == NULL || textSize <= 0)
        return;
    text[0] = 0;
    int index = (int)id - 1;
    if (index < 0 || index >= Dirs->Count + Files->Count)
        return;

    BOOL isDir = index < Dirs->Count;
    const CFileData* f = isDir ? &Dirs->At(index) : &Files->At(index - Dirs->Count);
    if (f->Name != NULL && strcmp(f->Name, "..") == 0)
        return;

    char displayName[256];
    FormatPanelTipName(f, displayName, _countof(displayName));
    AppendTipLine(text, textSize, IDS_PANELTIP_NAME, displayName);
    if (IsBranchView())
    {
        const std::string parent = SalWideToMultiBytePath(GetItemDirectoryW(*f).c_str(), CP_UTF8);
        AppendTipLine(text, textSize, IDS_BRANCH_PATH_LABEL, parent.c_str());
    }

    // File-system plug-ins already provide the most useful item summary for
    // the information line.  Reuse it in the panel tooltip as well, so the
    // values remain available in Brief and other views which hide plug-in
    // columns.  Keep the standard tooltip as a fallback for older plug-ins.
    if (Is(ptPluginFS) && PluginData.NotEmpty())
    {
        char info[1000];
        DWORD hotTexts[100];
        int hotTextsCount = _countof(hotTexts);
        info[0] = 0;
        if (PluginData.GetInfoLineContent(
                IsLeftPanel() ? PANEL_LEFT : PANEL_RIGHT,
                f, isDir, 0, 0, TRUE, CQuadWord(0, 0), info,
                hotTexts, hotTextsCount) && info[0] != 0)
        {
            AppendTipText(text, textSize, info);
            return;
        }
    }

    CPanelTipCategory category = isDir ? ptcUnknown : GetPanelTipCategory(f);
    BOOL categoryAppended = FALSE;
    if (!isDir && Is(ptDisk) && category != ptcUnknown)
    {
        std::wstring pathW = GetItemFullPathW(*f);
        if (!pathW.empty())
            categoryAppended = AppendCategoryProperties(text, textSize, pathW.c_str(), category,
                                                       IsLegacyOggFile(f));
    }

    if (!categoryAppended)
    {
        const char* type = isDir ? LoadStr(IDS_PANELTIP_KIND_DIRECTORY) : (f->Ext != NULL && f->Ext[0] != 0 ? (f->Ext[0] == '.' ? f->Ext + 1 : f->Ext) : LoadStr(IDS_PANELTIP_KIND_FILE));
        AppendTipLine(text, textSize, IDS_PANELTIP_TYPE, type);

        if ((ValidFileData & (VALID_DATA_DATE | VALID_DATA_TIME)) ==
            (VALID_DATA_DATE | VALID_DATA_TIME))
        {
            char timeBuf[160];
            FormatTipFileTime(&f->LastWrite, timeBuf, _countof(timeBuf));
            AppendTipLine(text, textSize, IDS_PANELTIP_MODIFIED, timeBuf);
        }

        if ((ValidFileData & VALID_DATA_SIZE) != 0 && (!isDir || f->SizeValid))
        {
            char sizeBuf[100];
            PrintDiskSize(sizeBuf, f->Size, 1);
            AppendTipLine(text, textSize, IDS_PANELTIP_SIZE, sizeBuf);
        }
    }
}

HBITMAP CFilesWindow::GetPanelItemToolTipThumbnail(DWORD id)
{
    if (!Configuration.PanelTooltips || !Configuration.PanelTooltipThumbnails ||
        !Is(ptDisk) || IconCache == NULL)
        return NULL;

    int index = (int)id - 1;
    if (index < 0 || index >= Dirs->Count + Files->Count)
        return NULL;

    const CFileData* file = index < Dirs->Count ? &Dirs->At(index) : &Files->At(index - Dirs->Count);
    if (file->Name == NULL || strcmp(file->Name, "..") == 0)
        return NULL;

    std::string cacheKey = GetItemCacheKey(*file);
    if (GetViewMode() != vmThumbnails)
        cacheKey.append(PANEL_TOOLTIP_THUMBNAIL_CACHE_SUFFIX);
    cacheKey.append(4, '\0'); // icon-cache comparisons read aligned DWORD chunks

    HBITMAP bitmap = NULL;
    HANDLES(EnterCriticalSection(&ICSectionUsingThumb));
    int cacheIndex;
    if (IconCache->GetIndex(cacheKey.c_str(), cacheIndex, NULL, NULL))
    {
        CIconData& thumbnail = IconCache->At(cacheIndex);
        DWORD flag = thumbnail.GetFlag();
        CThumbnailData* thumbnailData = NULL;
        if ((flag == 5 || flag == 6) &&
            IconCache->GetThumbnail(thumbnail.GetIndex(), &thumbnailData) &&
            thumbnailData != NULL &&
            thumbnailData->Bits != NULL && thumbnailData->Width > 0 && thumbnailData->Height > 0)
        {
            bitmap = HANDLES(CreateBitmap(thumbnailData->Width, thumbnailData->Height,
                                          thumbnailData->Planes, thumbnailData->BitsPerPixel,
                                          thumbnailData->Bits));
        }
    }
    HANDLES(LeaveCriticalSection(&ICSectionUsingThumb));
    return bitmap;
}

BOOL CFilesWindow::OnMouseMove(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    *lResult = 0;
    if (BeginDragDrop && (wParam & (MK_LBUTTON | MK_RBUTTON))) // "dragging" for drag&drop
    {
        int x = abs(LButtonDown.x - (short)LOWORD(lParam));
        int y = abs(LButtonDown.y - (short)HIWORD(lParam));
        if (x > GetSystemMetrics(SM_CXDRAG) || y > GetSystemMetrics(SM_CYDRAG)) // move
        {
            // the condition "!PerformingDragDrop" was added after AS 2.52 due to a bug report from ehter:
            // in the directory there must be two files (one EXE downloaded via IE, which contains a security ADS) and another file
            // dragging the other file onto the EXE triggers a security dialog, which triggers a security dialog that is NONMODAL and has its own message loop
            // thus Salamander's main thread gets stuck in ShellAction(); then a second drag&drop leads to a crash
            // this patch disables new drag&drop, just like Windows Explorer does
            // the solution isn't perfect because Salamander only appears to be running (the main thread isn't in our app loop)
            if (!PerformingDragDrop)
            {
                if (Is(ptZIPArchive) && AssocUsed) // if the user edited files from the archive we must update them before operating on it, otherwise we'd work with old versions of the edited files stored directly in the archive
                {
                    BOOL archMaybeUpdated;
                    OfferArchiveUpdateIfNeeded(MainWindow->HWindow, IDS_ARCHIVECLOSEEDIT3, &archMaybeUpdated);
                }
                else
                {
                    if (IsDragDropSafe((short)LOWORD(lParam), (short)HIWORD(lParam))) // minimum time
                    {
                        if (TrackingSingleClick)
                        {
                            TrackingSingleClick = 0;
                            SetSingleClickIndex(-1);
                        }
                        BeginDragDrop = 0;
                        ReleaseCapture();
                        KillTimer(GetListBoxHWND(), IDT_DRAGDROPTESTAGAIN);

                        // if certain items are selected and we start dragging an unselected one,
                        // clear the selection
                        if (!GetSel(GetCaretIndex()) && GetSelCount() > 0)
                        {
                            SetSel(FALSE, -1, TRUE);
                            PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
                        }

                        PerformingDragDrop = TRUE;
                        HIMAGELIST hDragIL = NULL;
                        int dxHotspot, dyHotspot;
                        int imgWidth, imgHeight;
                        hDragIL = CreateDragImage(LButtonDown.x, LButtonDown.y, dxHotspot, dyHotspot, imgWidth, imgHeight);
                        if (hDragIL != NULL)
                        {
                            ImageList_BeginDrag(hDragIL, 0, dxHotspot, dyHotspot);
                            ImageDragBegin(imgWidth, imgHeight, dxHotspot, dyHotspot);
                        }

                        UserWorkedOnThisPath = TRUE;
                        ShellAction(this, DragDropLeftMouseBtn ? saLeftDragFiles : saRightDragFiles);

                        if (hDragIL != NULL)
                        {
                            ImageDragEnd();
                            ImageList_EndDrag();
                            ImageList_Destroy(hDragIL);
                        }
                        PerformingDragDrop = FALSE;

                        IdleRefreshStates = TRUE; // force checking status variables on the next Idle
                    }
                    else
                    {
                        if (Configuration.UseDragDropMinTime)
                        {
                            SetTimer(GetListBoxHWND(), IDT_DRAGDROPTESTAGAIN, Configuration.DragDropMinTime - (GetTickCount() - LButtonDownTime) + 10, NULL);
                        }
                    }
                }
            }
        }
        return TRUE;
    }

    if (BeginBoxSelect && (wParam & (MK_LBUTTON | MK_RBUTTON))) // "opening" selection box
    {
        short xPos = (short)LOWORD(lParam);
        short yPos = (short)HIWORD(lParam);
        int x = abs(LButtonDown.x - xPos);
        int y = abs(LButtonDown.y - yPos);
        if (x > GetSystemMetrics(SM_CXDRAG) || y > GetSystemMetrics(SM_CYDRAG))
        {
            BeginBoxSelect = 0;
            if (FilesMap.CreateMap())
            {
                if (TrackingSingleClick)
                {
                    TrackingSingleClick = 0;
                    SetSingleClickIndex(-1);
                }
                SetCapture(GetListBoxHWND());
                OldBoxPoint.x = xPos;
                OldBoxPoint.y = yPos;
                FilesMap.SetAnchor(LButtonDown.x, LButtonDown.y);
                DrawDragBox(OldBoxPoint);
                DragBox = 1;
                FilesMap.SetPoint(xPos, yPos);
                ScrollObject.BeginScroll();
            }
        }
        return TRUE;
    }

    if (DragBox && (wParam & (MK_LBUTTON | MK_RBUTTON)))
    {
        DrawDragBox(OldBoxPoint);
        short xPos = (short)LOWORD(lParam);
        short yPos = (short)HIWORD(lParam);
        OldBoxPoint.x = xPos;
        OldBoxPoint.y = yPos;
        DrawDragBox(OldBoxPoint);
        FilesMap.SetPoint(xPos, yPos);
        return TRUE;
    }

    if (DragSelect && (wParam & MK_RBUTTON))
    {
        int x = (short)LOWORD(lParam), y = (short)HIWORD(lParam);
        int count = Dirs->Count + Files->Count;
        if (count == 0)
            return TRUE;
        int index = GetIndex(x, y, TRUE);
        if (index >= 0 && index < count)
        {
            int caret = GetCaretIndex();
            BOOL select = GetSel(index);
            if (index != caret || select != (int)SelectItems)
            {
                SetSelRange(SelectItems, caret, index);
                RepaintListBox(DRAWFLAG_DIRTY_ONLY | DRAWFLAG_SKIP_VISTEST);
                PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
                SetCaretIndex(index, TRUE);
            }
        }
        return TRUE;
    }

    if ((wParam & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON)) == 0)
    {
        int x = (short)LOWORD(lParam);
        int y = (short)HIWORD(lParam);
        int index = -1;
        if (Configuration.PanelTooltips &&
            x >= ListBox->FilesRect.left && x < ListBox->FilesRect.right &&
            y >= ListBox->FilesRect.top && y < ListBox->FilesRect.bottom)
        {
            index = GetIndex(x, y);
            if (index < 0 || index >= Dirs->Count + Files->Count)
                index = -1;
            else
            {
                CFileData* f = index < Dirs->Count ? &Dirs->At(index) : &Files->At(index - Dirs->Count);
                if (f->Name != NULL && strcmp(f->Name, "..") == 0)
                    index = -1;
            }
        }
        SetCurrentPanelToolTip(index >= 0 ? GetListBoxHWND() : NULL, index >= 0 ? (DWORD)index + 1 : 0);
    }

    if (Configuration.SingleClick)
    {
        if (!TrackingSingleClick)
        {
            SingleClickAnchorIndex = -1;
        }
        int x = (short)LOWORD(lParam);
        int y = (short)HIWORD(lParam);
        int index = -1;
        if (x >= ListBox->FilesRect.left && x < ListBox->FilesRect.right &&
            y >= ListBox->FilesRect.top && y < ListBox->FilesRect.bottom)
        {
            if (TrackingSingleClick == 0)
            {
                TRACKMOUSEEVENT tme;
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = GetListBoxHWND();
                TrackMouseEvent(&tme);
                TrackingSingleClick = 1;
            }
            index = GetIndex(x, y);
            if (index < 0 || index >= Dirs->Count + Files->Count)
                index = -1;
        }
        else
        {
            SendMessage(GetListBoxHWND(), WM_MOUSELEAVE, 0, 0);
            TrackingSingleClick = 0;
        }
        SetSingleClickIndex(index);
    }
    return FALSE;
}

BOOL CFilesWindow::CanBeFocused()
{
    CALL_STACK_MESSAGE_NONE
    RECT r = ListBox->FilesRect;
    return (r.right - r.left >= MIN_PANELWIDTH);
}

BOOL CFilesWindow::OnTimer(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    if (wParam == IDT_SINGLECLICKSELECT)
    {
        POINT p;
        GetCursorPos(&p);
        if (TrackingSingleClick && !SnooperSuspended && WindowFromPoint(p) == GetListBoxHWND())
        {
            ScreenToClient(GetListBoxHWND(), &p);
            const int index = GetIndex(p.x, p.y);
            if (index >= 0 && index < Dirs->Count + Files->Count)
            {
                if (MainWindow->EditMode)
                {
                    CFilesWindow* activePanel = MainWindow->GetActivePanel();

                    if (CanBeFocused())
                    {
                        SetCaretIndex(index, TRUE);
                        if (activePanel != this)
                            MainWindow->ChangePanel();
                    }
                }
                else
                {
                    // intercept selection
                    if ((GetKeyState(VK_CONTROL) & 0x8000) != 0 &&
                            (GetKeyState(VK_MENU) & 0x8000) == 0 &&
                            (GetKeyState(VK_SHIFT) & 0x8000) == 0 ||
                        (GetKeyState(VK_SHIFT) & 0x8000) != 0 &&
                            (GetKeyState(VK_MENU) & 0x8000) == 0 &&
                            (GetKeyState(VK_CONTROL) & 0x8000) == 0)
                    {
                        if (GetKeyState(VK_SHIFT) & 0x8000) // shift + lButton -> extended selection
                        {
                            int first = GetCaretIndex();
                            int last = index;
                            if (first != last)
                            {
                                // group deselect/select based on the item captured when Shift was pressed
                                SetSelRange(SelectItems, first, last);
                                PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
                            }
                            SetCaretIndex(last, TRUE);
                            if (first != last)
                                RepaintListBox(DRAWFLAG_DIRTY_ONLY | DRAWFLAG_SKIP_VISTEST);
                        }
                        else // ctrl+lbutton -> normal selection
                        {
                            BOOL select = GetSel(index);
                            SetSel(!select, index);
                            SetCaretIndex(index, TRUE, TRUE);
                            PostMessage(HWindow, WM_USER_SELCHANGED, 0, 0);
                        }
                    }
                    else
                    {
                        SetCaretIndex(index, TRUE);
                    }
                    if (GetFocus() != GetListBoxHWND())
                        MainWindow->FocusPanel(this);
                }
            }
        }
        KillTimer(GetListBoxHWND(), IDT_SINGLECLICKSELECT);
        return FALSE;
    }
    if (wParam == IDT_QUICKRENAMEBEGIN)
    {
        KillQuickRenameTimer(); // prevent possible opening of QuickRenameWindow
        if (GetForegroundWindow() == MainWindow->HWindow &&
            MainWindow->GetActivePanel() == this)
        {
            QuickRenameBegin(QuickRenameIndex, &QuickRenameRect);
        }
        return FALSE;
    }
    if (wParam == IDT_PANELSCROLL)
    {
        ScrollObject.OnWMTimer();
        return FALSE;
    }
    if (wParam == IDT_DRAGDROPTESTAGAIN)
    {
        KillTimer(GetListBoxHWND(), IDT_DRAGDROPTESTAGAIN);
    }
    else
    {
        if (wParam != IDT_SCROLL)
            return FALSE;
    }
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(GetListBoxHWND(), &p);
    lParam = MAKELONG(p.x, p.y);
    wParam = MK_RBUTTON;
    return OnMouseMove(wParam, lParam, lResult);
}

BOOL CFilesWindow::OnCaptureChanged(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    if (!PersistentTracking && TrackingSingleClick)
    {
        TrackingSingleClick = 0;
        SetSingleClickIndex(-1);
    }
    return FALSE;
}

BOOL CFilesWindow::OnCancelMode(WPARAM wParam, LPARAM lParam, LRESULT* lResult)
{
    CALL_STACK_MESSAGE_NONE
    SetCurrentToolTip(NULL, 0);
    if (GetCapture() == GetListBoxHWND())
        ReleaseCapture();
    if (BeginDragDrop)
        BeginDragDrop = 0;
    if (TrackingSingleClick)
    {
        TrackingSingleClick = 0;
        SetSingleClickIndex(-1);
    }
    EndDragBox();
    return FALSE;
}

// returns TRUE if the DIB contains any alpha byte other than 0
BOOL ContainsAlpha(void* lpBits, int width, int height)
{
    int row;
    for (row = 0; row < height; row++)
    {
        DWORD* imagePtr = (DWORD*)lpBits + row * width;
        int col;
        for (col = 0; col < width; col++)
        {
            DWORD argb = *imagePtr;
            BYTE alpha = (BYTE)((argb & 0xFF000000) >> 24);

            if (alpha != 0)
            {
                return TRUE;
            }

            imagePtr++;
        }
    }
    return FALSE;
}

// copies the mask into the DIB to identify transparent/opaque areas and sets the alpha channel accordingly
BOOL SetAlphaByMask(void* lpBits, int width, int height, HDC hMaskDC)
{
    HDC hMemMaskDC = HANDLES(CreateCompatibleDC(NULL));
    BITMAPINFOHEADER bmhdr;
    memset(&bmhdr, 0, sizeof(bmhdr));
    bmhdr.biSize = sizeof(bmhdr);
    bmhdr.biWidth = width;
    bmhdr.biHeight = -height; // top-down
    bmhdr.biPlanes = 1;
    bmhdr.biBitCount = 32;
    bmhdr.biCompression = BI_RGB;
    void* lpMemMaskBits = NULL;
    HBITMAP hMemMaskBmp = HANDLES(CreateDIBSection(hMemMaskDC, (CONST BITMAPINFO*)&bmhdr,
                                                   DIB_RGB_COLORS, &lpMemMaskBits, NULL, 0));
    if (hMemMaskBmp == NULL || hMemMaskBmp == NULL)
    {
        HANDLES(DeleteDC(hMemMaskDC));
        return FALSE;
    }
    HBITMAP hOldMemMaskBmp = (HBITMAP)SelectObject(hMemMaskDC, hMemMaskBmp);
    BitBlt(hMemMaskDC, 0, 0, width, height, hMaskDC, 0, 0, SRCCOPY);
    SelectObject(hMemMaskDC, hOldMemMaskBmp);

    int row;
    for (row = 0; row < height; row++)
    {
        DWORD* imagePtr = (DWORD*)lpBits + row * width;
        DWORD* maskPtr = (DWORD*)lpMemMaskBits + row * width;
        int col;
        for (col = 0; col < width; col++)
        {
            if (*maskPtr == 0)
                *imagePtr |= 0xFF000000;
            imagePtr++;
            maskPtr++;
        }
    }

    HANDLES(DeleteDC(hMemMaskDC));
    HANDLES(DeleteObject(hMemMaskBmp));
    return TRUE;
}

HIMAGELIST
CFilesWindow::CreateDragImage(int cursorX, int cursorY, int& dxHotspot, int& dyHotspot, int& imgWidth, int& imgHeight)
{
    CALL_STACK_MESSAGE3("CFilesWindow::CreateDragImage(%d, %d, , , )", cursorX, cursorY);
    char buff[TRANSFER_BUFFER_MAX];
    int selCount = GetSelCount();
    int iconWidth = 0;
    int itemIndex = 0;
    int totalCount = Dirs->Count + Files->Count;
    BOOL trimWidth = FALSE;
    if (selCount != 0)
    {
        int files = 0;
        int dirs = 0;
        int i;
        for (i = 0; i < totalCount; i++)
        {
            BOOL isDir = i < Dirs->Count;
            CFileData* f = isDir ? &Dirs->At(i) : &Files->At(i - Dirs->Count);
            if (i == 0 && isDir && strcmp(Dirs->At(0).Name, "..") == 0)
                continue;
            if (f->Selected == 1)
            {
                if (isDir)
                    dirs++;
                else
                    files++;
            }
        }
        ExpandPluralFilesDirs(buff, 2 * MAX_PATH, files, dirs, epfdmSelected, FALSE);
    }
    else
    {
        itemIndex = GetIndex(cursorX, cursorY);
        if (itemIndex < 0 || itemIndex >= totalCount)
        {
            TRACE_E("Invalid itemIndex= " << itemIndex);
            return NULL;
        }
        if (GetViewMode() == vmBrief || GetViewMode() == vmDetailed)
        {
            iconWidth = 1 + GetIconSize(ICONSIZE_16) + 1 + 2;
            CFileData* f = (itemIndex < Dirs->Count) ? &Dirs->At(itemIndex) : &Files->At(itemIndex - Dirs->Count);
            AlterFileName(buff, f->Name, -1, Configuration.FileNameFormat, 0, itemIndex < Dirs->Count);
            trimWidth = TRUE;
        }
        else
        {
            // Icons || Thumbnails
            iconWidth = ListBox->ItemWidth;
            buff[0] = 0;
        }
    }
    int buffLen = lstrlen(buff);

    int width;
    int height = ListBox->ItemHeight;
    HDC hDC = HANDLES(CreateCompatibleDC(NULL));
    ;
    HFONT hOldFont = (HFONT)SelectObject(hDC, GetPanelFont());
    SIZE sz;
    GetTextExtentPoint32(hDC, buff, buffLen, &sz);
    width = iconWidth + sz.cx;
    if (GetViewMode() == vmDetailed && trimWidth)
        width = Columns[0].Width; // if the column is shortened, we do not want other columns to bleed into the dragged image

    BITMAPINFOHEADER bmhdr;
    memset(&bmhdr, 0, sizeof(bmhdr));
    bmhdr.biSize = sizeof(bmhdr);
    bmhdr.biWidth = width;
    bmhdr.biHeight = -height; // top-down
    bmhdr.biPlanes = 1;
    bmhdr.biBitCount = 32;
    bmhdr.biCompression = BI_RGB;
    void* lpBits = NULL;
    HBITMAP hBmp = HANDLES(CreateDIBSection(hDC, (CONST BITMAPINFO*)&bmhdr,
                                            DIB_RGB_COLORS, &lpBits, NULL, 0));
    if (hBmp == NULL || lpBits == NULL)
    {
        HANDLES(DeleteDC(hDC));
        return FALSE;
    }

    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);

    // create a bitmap with a mask
    HBITMAP hMaskBmp = HANDLES(CreateBitmap(width, height, 1, 1, NULL));

    HDC hMaskDC = HANDLES(CreateCompatibleDC(NULL));
    HBITMAP hOldMaskBitmap = (HBITMAP)SelectObject(hMaskDC, hMaskBmp);

    // fill the background
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = width;
    r.bottom = height;
    FillRect(hDC, &r, HNormalBkBrush);
    PatBlt(hMaskDC, r.left, r.top, r.right, r.bottom, WHITENESS);

    if (selCount > 0)
    {
        int oldBkMode = SetBkMode(hDC, OPAQUE);
        int oldTextColor = SetTextColor(hDC, GetCOLORREF(CurrentColors[ITEM_FG_FOCUSED]));
        int oldBkColor = SetBkColor(hDC, GetCOLORREF(CurrentColors[ITEM_BK_FOCUSED]));
        r.left = iconWidth;
        DrawText(hDC, buff, buffLen, &r, DT_LEFT | DT_SINGLELINE | DT_TOP | DT_NOPREFIX);
        SetTextColor(hDC, oldTextColor);
        SelectObject(hDC, hOldFont);
        hOldFont = (HFONT)SelectObject(hMaskDC, GetPanelFont());
        SetTextColor(hMaskDC, RGB(0, 0, 0));
        SetBkColor(hMaskDC, RGB(0, 0, 0));
        DrawText(hMaskDC, buff, buffLen, &r, DT_LEFT | DT_SINGLELINE | DT_TOP | DT_NOPREFIX);
        SelectObject(hMaskDC, hOldFont);
        SetTextColor(hDC, oldTextColor);
        SetBkColor(hDC, oldBkColor);
        SetBkMode(hDC, oldBkMode);
    }
    else
        SelectObject(hDC, hOldFont);

    if (selCount == 0)
    {
        r.left = 0;
        int oldXOffset = ListBox->XOffset;
        if (GetViewMode() == vmBrief || GetViewMode() == vmDetailed)
        {
            ListBox->XOffset = 0; // affects item offset in the detailed mode
            DrawBriefDetailedItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP);
            DrawBriefDetailedItem(hMaskDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_MASK | DRAWFLAG_SKIP_VISTEST);
            if (ContainsAlpha(lpBits, width, height))
            {
                // if the icon has an alpha channel, make the whole image opaque and then redraw only the icon
                SetAlphaByMask(lpBits, width, height, hMaskDC);
                //        unresolved yet, alpha-channel pixels will have white fringes
                //        the problem is that some data (e.g. old icons or thumbnails) come without an alpha channel
                //        and will appear completely transparent
                //        DrawBriefDetailedItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP | DRAWFLAG_ICON_ONLY);
            }
            ListBox->XOffset = oldXOffset;
            if (GetViewMode() == vmBrief) // not sure what is in XOffset in brief mode, so ensure dxHotspot is correct
                oldXOffset = 0;
        }
        else if (GetViewMode() == vmIcons || GetViewMode() == vmThumbnails)
        {
            // Icons || Thumbnails
            CIconSizeEnum iconSize = (GetViewMode() == vmIcons) ? ICONSIZE_32 : ICONSIZE_48;
            DrawIconThumbnailItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP, iconSize);
            DrawIconThumbnailItem(hMaskDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_MASK | DRAWFLAG_SKIP_VISTEST, iconSize);
            if (ContainsAlpha(lpBits, width, height))
            {
                // if the icon has an alpha channel, make the whole image opaque and then redraw only the icon
                SetAlphaByMask(lpBits, width, height, hMaskDC);
                //        DrawIconThumbnailItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP | DRAWFLAG_ICON_ONLY | DRAWFLAG_SKIP_FRAME, iconSize);
            }
        }
        else if (GetViewMode() == vmTiles)
        {
            // Tiles
            CIconSizeEnum iconSize = ICONSIZE_48;
            DrawTileItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP, iconSize);
            DrawTileItem(hMaskDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_MASK | DRAWFLAG_SKIP_VISTEST, iconSize);
            if (ContainsAlpha(lpBits, width, height))
            {
                // if the icon has an alpha channel, make the whole image opaque and then redraw only the icon
                SetAlphaByMask(lpBits, width, height, hMaskDC);
                //        DrawTileItem(hDC, itemIndex, &r, DRAWFLAG_NO_FRAME | DRAWFLAG_NO_STATE | DRAWFLAG_SKIP_VISTEST | DRAWFLAG_DRAGDROP | DRAWFLAG_ICON_ONLY, iconSize);
            }
        }
        RECT itemRect;
        ListBox->GetItemRect(itemIndex, &itemRect);
        dxHotspot = cursorX - itemRect.left + oldXOffset;
        dyHotspot = cursorY - itemRect.top;
    }
    else
    {
        dxHotspot = -15;
        dyHotspot = 0;
    }

    int bitsPerPixel = GetCurrentBPP(hMaskDC);
    if (bitsPerPixel <= 8)
    {
        // custom dither
        // it would be better to dither only the icon/thumbnail area (without disturbing the text)
        // for now, the entire image is dithered
        SelectObject(hMaskDC, HDitherBrush);
        SetBkColor(hMaskDC, RGB(0, 0, 0));
        SetTextColor(hMaskDC, RGB(255, 255, 255));
        PatBlt(hMaskDC, 0, 0, width, height, 0x00AF0229); // Ternary Raster Operations 'ROP_DPno'
    }

    imgWidth = width;
    imgHeight = height;
    HIMAGELIST himl = ImageList_Create(width, height, GetImageListColorFlags() | ILC_MASK, 1, 0);

    /*
  // debug display of the image and mask in the main window
  HDC hWndDC = GetWindowDC(MainWindow->HWindow);
  BitBlt(hWndDC, 0, 0, r.right, r.bottom, hDC, 0, 0, SRCCOPY);
  BitBlt(hWndDC, 0, r.bottom, r.right, r.bottom, hMaskDC, 0, 0, SRCCOPY);
  ReleaseDC(MainWindow->HWindow, hWndDC);
*/

    SelectObject(hMaskDC, hOldMaskBitmap);
    SelectObject(hDC, hOldBmp); // release bitmap before adding it to the imagelist
    ImageList_Add(himl, hBmp, hMaskBmp);

    HANDLES(DeleteDC(hDC));
    HANDLES(DeleteObject(hBmp));
    HANDLES(DeleteDC(hMaskDC));
    HANDLES(DeleteObject(hMaskBmp));
    return himl;
}

BOOL CopyUNCPathToClipboard(const char* path, const char* name, BOOL isDir, HWND hMessageParent, int nestingLevel)
{
    char buff[2 * MAX_PATH];
    char uncPath[2 * MAX_PATH];

    nestingLevel++; // note: also controls error messaging, we must increment it here

    strcpy(buff, path);
    SalPathAddBackslash(buff, 2 * MAX_PATH);

    if (buff[0] == '\\' && buff[1] == '\\')
    {
        // path is already in UNC form
        strcat(buff, name); // append the focused item's name
        return CopyTextToClipboard(buff);
    }

    // if it is a directory, append it to the path
    if (isDir)
        strcat(buff, name);

    // try to convert the local path to UNC

    // look for shared directories to see if any of them is part of the path
    if (Shares.GetUNCPath(buff, uncPath, 2 * MAX_PATH))
    {
        if (!isDir)
        {
            // append the file name
            SalPathAddBackslash(uncPath, 2 * MAX_PATH); // we want a backslash at the end
            strcat(uncPath, name);
        }
        return CopyTextToClipboard(uncPath);
    }

    // it might be a mapped drive
    char localRoot[3];
    localRoot[0] = buff[0];
    localRoot[1] = ':';
    localRoot[2] = 0;
    DWORD uncPathSize = sizeof(uncPath);
    if (WNetGetConnection(localRoot, uncPath, &uncPathSize) == NO_ERROR)
    {
        SalPathAddBackslash(uncPath, 2 * MAX_PATH);
        if (strlen(buff) > 3)
        {
            strcat(uncPath, buff + 3);
            SalPathAddBackslash(uncPath, 2 * MAX_PATH);
        }
        if (!isDir)
            strcat(uncPath, name);
        if (SalGetFullName(uncPath)) // root "c:\\", others without '\\' at the end
            return CopyTextToClipboard(uncPath);
    }

    // if the path is not UNC, it might be a SUBST drive
    // 10 levels of nesting must be enough even for extreme cases
    if (nestingLevel < 10 && buff[0] != '\\' && buff[1] == ':')
    {
        char target[MAX_PATH];
        if (GetSubstInformation(toupper(buff[0]) - 'A', target, MAX_PATH))
        {
            SalPathAddBackslash(target, MAX_PATH);
            strcat(target, path + 3);
            if (CopyUNCPathToClipboard(target, name, isDir, hMessageParent, nestingLevel))
                return TRUE;
        }
    }

    // only on the top level an error message is shown
    if (nestingLevel == 1)
    {
        // look for hidden shares to see if any of them is part of the path
        CShares allShares(FALSE);
        allShares.Refresh();
        if (allShares.GetUNCPath(buff, uncPath, 2 * MAX_PATH))
        {
            if (!isDir)
            {
                // append the file's name
                SalPathAddBackslash(uncPath, 2 * MAX_PATH); // we want a backslash at the end
                strcat(uncPath, name);
            }
            return CopyTextToClipboard(uncPath);
        }

        // all attempts failed -- give up and show an error message
        // the path cannot be converted to UNC; it's neither shared nor mapped drive
        strcpy(buff, path);
        SalPathAddBackslash(buff, 2 * MAX_PATH);
        strcat(buff, name);

        wsprintf(uncPath, LoadStr(IDS_CANNOT_CREATE_UNC_NAME), buff);
        SalMessageBox(hMessageParent, uncPath, LoadStr(IDS_INFOTITLE),
                      MB_OK | MB_ICONINFORMATION);
    }
    return FALSE;
}

BOOL CFilesWindow::CopyFocusedNameToClipboard(CCopyFocusedNameModeEnum mode)
{
    CALL_STACK_MESSAGE2("CFilesWindow::CopyFocusedNameToClipboard(%d)", mode);

    if (FocusedIndex == 0 && FocusedIndex < Dirs->Count &&
        strcmp(Dirs->At(0).Name, "..") == 0)
        return FALSE; // do not accept up-directory entries
    if (FocusedIndex < 0 || FocusedIndex >= Files->Count + Dirs->Count)
        return FALSE; // ignore an invalid index

    if (Is(ptDisk))
    {
        const CFileData& file = FocusedIndex < Dirs->Count ? Dirs->At(FocusedIndex) : Files->At(FocusedIndex - Dirs->Count);
        const std::wstring fullPath = GetItemFullPathW(file);
        if (fullPath.empty()) return FALSE;
        if (mode == cfnmShort)
            return CopyTextToClipboardW(SalPathFindFileNameW(fullPath.c_str()));
        if (mode == cfnmFull)
            return CopyTextToClipboardW(fullPath.c_str());
        if (mode == cfnmUNC)
        {
            std::wstring unc;
            if (BranchClipboardUNCPath(fullPath, unc))
                return CopyTextToClipboardW(unc.c_str());
            std::wstring message = SalMultiByteToWidePath(LoadStr(IDS_CANNOT_CREATE_UNC_NAME), CP_ACP);
            const size_t marker = message.find(L"%s");
            if (marker != std::wstring::npos) message.replace(marker, 2, fullPath);
            const std::string text = SalWideToMultiBytePath(message.c_str(), CP_UTF8);
            SalMessageBox(HWindow, text.c_str(), LoadStr(IDS_INFOTITLE), MB_OK | MB_ICONINFORMATION);
            return FALSE;
        }
        return FALSE;
    }

    char buff[SAL_MAX_PATH];
    buff[0] = 0;

    if (mode == cfnmUNC)
    {
        // full UNC name
        // try to convert the ordinary name to UNC form
        if (Is(ptDisk) || Is(ptZIPArchive))
        {
            // obtain the current path in the panel
            GetGeneralPath(buff, _countof(buff));
            SalPathAddBackslash(buff, _countof(buff));

            CFileData* item = (FocusedIndex < Dirs->Count) ? &Dirs->At(FocusedIndex) : &Files->At(FocusedIndex - Dirs->Count);
            char itemName[TRANSFER_BUFFER_MAX];
            AlterFileName(itemName, item->Name, -1, Configuration.FileNameFormat, 0, FocusedIndex < Dirs->Count);

            if (CopyUNCPathToClipboard(buff, itemName, FocusedIndex < Dirs->Count, MainWindow->HWindow))
                return TRUE;
        }
        return FALSE;
    }

    if (mode == cfnmFull)
    {
        // full name
        if (Is(ptDisk) || Is(ptZIPArchive))
        {
            GetGeneralPath(buff, _countof(buff));
            SalPathAddBackslash(buff, _countof(buff));
        }
    }

    CFileData* file = (FocusedIndex < Dirs->Count) ? &Dirs->At(FocusedIndex) : &Files->At(FocusedIndex - Dirs->Count);
    if (Is(ptDisk) || Is(ptZIPArchive) || Is(ptPluginFS) && mode == cfnmShort)
    {
        if (file->UseWideName() && (mode == cfnmShort || mode == cfnmFull && (Is(ptDisk) || Is(ptZIPArchive))))
        {
            std::wstring text;
            if (mode == cfnmFull)
            {
                text = GetPathW();
                if (!text.empty() && text[text.size() - 1] != L'\\')
                    text += L'\\';
            }
            text += file->NameW;
            return CopyTextToClipboardW(text.c_str());
        }

        char fileName[TRANSFER_BUFFER_MAX];
        AlterFileName(fileName, file->Name, -1, Configuration.FileNameFormat, 0, FocusedIndex < Dirs->Count);
        int l = (int)strlen(buff);
        lstrcpyn(buff + l, fileName, _countof(buff) - l);
        return CopyTextToClipboard(buff);
    }
    else
    {
        if (mode == cfnmFull && Is(ptPluginFS) && GetPluginFS()->NotEmpty())
        {
            strcpy(buff, GetPluginFS()->GetPluginFSName());
            strcat(buff, ":");
            int l = (int)strlen(buff);
            if (GetPluginFS()->GetFullName(*file, FocusedIndex < Dirs->Count ? 1 : 0, buff + l, _countof(buff) - l))
            {
                GetPluginFS()->GetPluginInterfaceForFS()->ConvertPathToExternal(GetPluginFS()->GetPluginFSName(),
                                                                                GetPluginFS()->GetPluginFSNameIndex(),
                                                                                buff + l);
                return CopyTextToClipboard(buff);
            }
        }
    }
    return FALSE;
}

BOOL CFilesWindow::CopyCurrentPathToClipboard()
{
    CALL_STACK_MESSAGE1("CFilesWindow::CopyCurrentPathToClipboard()");

    char buff[2 * MAX_PATH];
    buff[0] = 0;
    GetGeneralPath(buff, 2 * MAX_PATH, TRUE);
    if (GetACP() == CP_UTF8 && (Is(ptDisk) || Is(ptZIPArchive)) && GetPathW()[0] != L'\0')
        return CopyTextToClipboardW(GetPathW());
    return CopyTextToClipboard(buff);
}

void AddStrToStr(char* dstStr, int dstBufSize, const char* srcStr)
{
    int l = (int)strlen(srcStr);
    int dstStrLen = (int)strlen(dstStr);
    if (dstStrLen + 1 + l + 1 > dstBufSize)
    {
        int half = dstBufSize / 2 - 1;
        if (l <= half)
            dstStrLen = dstBufSize - 2 - l;
        else
        {
            if (dstStrLen <= half)
                l = dstBufSize - 2 - dstStrLen;
            else
            {
                l = half;
                dstStrLen = half;
            }
        }
    }
    dstStr[dstStrLen] = 0;
    lstrcpyn(dstStr + dstStrLen + 1, srcStr, l + 1);
}

// prepare a template for the 'Columns' variable

static void WINAPI InternalGetBranchPath()
{
    TransferLen = 0;
    if (TransferPanelWindow == NULL || TransferFileData == NULL || TransferIsDir == 2)
        return;
    const std::string path = SalWideToMultiBytePath(
        TransferPanelWindow->GetBranchViewDisplayDirectoryW(*TransferFileData).c_str(), CP_UTF8);
    size_t length = (std::min)(path.size(), (size_t)TRANSFER_BUFFER_MAX - 1);
    while (length < path.size() && length > 0 && ((unsigned char)path[length] & 0xc0) == 0x80)
        --length;
    memcpy(TransferBuffer, path.data(), length);
    TransferBuffer[length] = 0;
    TransferLen = (int)length;
}

BOOL CFilesWindow::BuildColumnsTemplate()
{
    CALL_STACK_MESSAGE1("CFilesWindow::BuildColumnsTemplate()");
    // clear existing template
    ColumnsTemplate.DetachMembers();

    ColumnsTemplateIsForDisk = Is(ptDisk);

    if (ViewTemplate->Mode == VIEW_MODE_BRIEF)
    {
        // in brief mode the headerline is not shown, but we ensure the Name column is added
        // so that tests like CFilesWindow::IsExtensionInSeparateColumn work correctly
        CColumn column;
        column.CustomData = 0;
        lstrcpy(column.Name, LoadStr(IDS_COLUMN_NAME_NAME));
        column.Name[strlen(column.Name) + 1] = 0; // two nulls at the end (the text "Ext" is after the name, avoid trouble if searched there)
        lstrcpy(column.Description, LoadStr(IDS_COLUMN_DESC_NAME));
        column.Description[strlen(column.Description) + 1] = 0; // two nulls at the end (the description "Ext" is after the name, avoid trouble if searched there)
        column.GetText = NULL;
        column.SupportSorting = 1;
        column.LeftAlignment = 1;
        column.ID = COLUMN_ID_NAME;
        column.Width = 100;    // dummy
        column.FixedWidth = 0; // dummy
        column.MinWidth = 0;   // dummy

        ColumnsTemplate.Add(column);
        if (!ColumnsTemplate.IsGood())
        {
            ColumnsTemplate.ResetState();
            return FALSE;
        }
        return TRUE;
    }

    CColumn column;
    column.CustomData = 0;
    CColumDataItem* item;

    BOOL leftPanel = IsLeftPanel();

    // select from the template the views corresponding to the configuration array
    CColumnConfig* colCfg = ViewTemplate->Columns;

    // Add standard and Windows-property columns in their common per-view
    // order. Name is normalized to token zero and remains permanently first.
    NormalizeViewColumnOrder(ViewTemplate);
    int explorerCount = GetExplorerColumnCount();
    for (int orderIndex = 0; orderIndex < VIEW_COLUMNS_COUNT; orderIndex++)
    {
        int token = ViewTemplate->AllColumnOrder[orderIndex];
        if (token < STANDARD_COLUMNS_COUNT)
        {
            int columnIndex = token;
            item = GetStdColumn(columnIndex, Is(ptDisk));
            if (columnIndex != 0 && (ViewTemplate->Flags & item->Flag) == 0)
                continue;
            lstrcpy(column.Name, LoadStr(item->NameResID));
            lstrcpy(column.Description, LoadStr(item->DescResID));
            if (columnIndex == 0) // column "Name"
            {
                if ((ViewTemplate->Flags & VIEW_SHOW_EXTENSION) == 0) // "Ext" is part of the "Name" column, the name and description of the "Ext" column are after the terminating null of the name and description
                {
                    AddStrToStr(column.Name, COLUMN_NAME_MAX, ColExtStr);
                    AddStrToStr(column.Description, COLUMN_DESCRIPTION_MAX, LoadStr(IDS_COLUMN_DESC_EXT));
                }
                else // to be safe, create double-null-terminated strings
                {
                    column.Name[strlen(column.Name) + 1] = 0;
                    column.Description[strlen(column.Description) + 1] = 0;
                }
            }
            column.GetText = item->GetText;
            column.SupportSorting = item->SupportSorting;
            column.LeftAlignment = item->LeftAlignment;
            column.ID = item->ID;
            column.Width = leftPanel ? colCfg[columnIndex].LeftWidth : colCfg[columnIndex].RightWidth;
            column.FixedWidth = leftPanel ? colCfg[columnIndex].LeftFixedWidth : colCfg[columnIndex].RightFixedWidth;
            column.MinWidth = 0; // dummy - will be overwritten when sizing HeaderLine

            ColumnsTemplate.Add(column);
            if (!ColumnsTemplate.IsGood())
            {
                ColumnsTemplate.ResetState();
                return FALSE;
            }
        }
        else if (token < STANDARD_COLUMNS_COUNT + EXPLORER_COLUMNS_COUNT)
        {
            int explorerIndex = token - STANDARD_COLUMNS_COUNT;
            if (explorerIndex < 0 || explorerIndex >= explorerCount ||
                !Parent->ViewTemplates.IsExplorerColumnAvailable(explorerIndex) ||
                !ViewTemplate->ExplorerColumnVisible[explorerIndex])
                continue;
            lstrcpyn(column.Name, GetExplorerColumnName(explorerIndex), COLUMN_NAME_MAX);
            lstrcpyn(column.Description, GetExplorerColumnName(explorerIndex), COLUMN_DESCRIPTION_MAX);
            column.GetText = InternalGetExplorerColumn;
            column.SupportSorting = 1;
            column.LeftAlignment = 1;
            column.ID = COLUMN_ID_CUSTOM;
            column.CustomData = explorerIndex;
            column.Width = leftPanel ? ViewTemplate->ExplorerColumns[explorerIndex].LeftWidth : ViewTemplate->ExplorerColumns[explorerIndex].RightWidth;
            if (column.Width == 0)
                column.Width = 120;
            column.FixedWidth = leftPanel ? ViewTemplate->ExplorerColumns[explorerIndex].LeftFixedWidth : ViewTemplate->ExplorerColumns[explorerIndex].RightFixedWidth;
            column.MinWidth = 0;

            ColumnsTemplate.Add(column);
            if (!ColumnsTemplate.IsGood())
            {
                ColumnsTemplate.ResetState();
                return FALSE;
            }
        }
    }

    if (IsBranchView())
    {
        CColumn pathColumn = {};
        lstrcpyn(pathColumn.Name, LoadStr(IDS_BRANCH_PATH), COLUMN_NAME_MAX);
        lstrcpyn(pathColumn.Description, LoadStr(IDS_BRANCH_PATH_DESC), COLUMN_DESCRIPTION_MAX);
        pathColumn.ID = COLUMN_ID_CUSTOM;
        pathColumn.CustomData = BRANCH_VIEW_PATH_COLUMN;
        pathColumn.GetText = InternalGetBranchPath;
        pathColumn.SupportSorting = 1;
        pathColumn.LeftAlignment = 1;
        pathColumn.FixedWidth = 1;
        pathColumn.Width = GetBranchViewPathColumnWidth();
        // Keep the real parent visible beside Name, including duplicate names.
        const int pathIndex = ColumnsTemplate.Count > 1 && ColumnsTemplate[1].ID == COLUMN_ID_EXTENSION ? 2 : 1;
        ColumnsTemplate.Insert(pathIndex, pathColumn);
        if (!ColumnsTemplate.IsGood())
        {
            ColumnsTemplate.ResetState();
            return FALSE;
        }
    }
    return TRUE;
}

BOOL CFilesWindow::CopyColumnsTemplateToColumns()
{
    CALL_STACK_MESSAGE1("CFilesWindow::CopyColumnsTemplateToColumns()");
    Columns.DetachMembers();
    int count = ColumnsTemplate.Count;
    if (count > 0)
    {
        Columns.Add(&ColumnsTemplate.At(0), count);
        if (!Columns.IsGood())
        {
            Columns.ResetState();
            return FALSE;
        }
    }
    return TRUE;
}

void CFilesWindow::DeleteColumnsWithoutData(DWORD columnValidMask)
{
    columnValidMask &= ValidFileData;
    int i;
    for (i = Columns.Count - 1; i >= 0; i--)
    {
        CColumn* c = &Columns[i];
        BOOL delColumn = FALSE;
        switch (c->ID)
        {
        case COLUMN_ID_NAME:
            break; // name is mandatory (cannot be deleted)
        case COLUMN_ID_EXTENSION:
            delColumn = (columnValidMask & VALID_DATA_EXTENSION) == 0;
            break;
        case COLUMN_ID_DOSNAME:
            delColumn = (columnValidMask & VALID_DATA_DOSNAME) == 0;
            break;
        case COLUMN_ID_SIZE:
            delColumn = (columnValidMask & VALID_DATA_SIZE) == 0;
            break;
        case COLUMN_ID_TYPE:
            delColumn = (columnValidMask & VALID_DATA_TYPE) == 0;
            break;
        case COLUMN_ID_DATE:
            delColumn = (columnValidMask & VALID_DATA_DATE) == 0;
            break;
        case COLUMN_ID_TIME:
            delColumn = (columnValidMask & VALID_DATA_TIME) == 0;
            break;
        case COLUMN_ID_ATTRIBUTES:
            delColumn = (columnValidMask & VALID_DATA_ATTRIBUTES) == 0;
            break;
        case COLUMN_ID_DESCRIPTION:
            delColumn = FALSE;
            break;
        }
        if (delColumn)
        {
            Columns.Delete(i);
            if (!Columns.IsGood())
                Columns.ResetState(); // cannot fail, the array just wasn't reduced
        }
    }
}

void CFilesWindow::OnHeaderLineColWidthChanged()
{
    CALL_STACK_MESSAGE1("CFilesWindow::OnHeaderLineColWidthChanged()");
    // transfer data from the panel to the template
    BOOL pluginColMaybeChanged = FALSE;
    BOOL leftPanel = IsLeftPanel();
    int i;
    for (i = 0; i < Columns.Count; i++)
    {
        CColumn* column = &Columns[i];
        int colIndex = -1;
        switch (column->ID)
        {
        case COLUMN_ID_NAME:
            colIndex = 0;
            break;
        case COLUMN_ID_EXTENSION:
            colIndex = 1;
            break;
        case COLUMN_ID_DOSNAME:
            colIndex = 2;
            break;
        case COLUMN_ID_SIZE:
            colIndex = 3;
            break;
        case COLUMN_ID_TYPE:
            colIndex = 4;
            break;
        case COLUMN_ID_DATE:
            colIndex = 5;
            break;
        case COLUMN_ID_TIME:
            colIndex = 6;
            break;
        case COLUMN_ID_ATTRIBUTES:
            colIndex = 7;
            break;
        case COLUMN_ID_DESCRIPTION:
            colIndex = 8;
            break;
        }
        if (column->ID == COLUMN_ID_CUSTOM && column->CustomData == BRANCH_VIEW_PATH_COLUMN)
        {
            SetBranchViewPathColumnWidth(column->Width);
        }
        else if (column->ID == COLUMN_ID_CUSTOM &&
            column->GetText == InternalGetExplorerColumn &&
            column->CustomData < EXPLORER_COLUMNS_COUNT)
        {
            CColumnConfig* colCfg = &ViewTemplate->ExplorerColumns[column->CustomData];
            if (leftPanel)
                colCfg->LeftWidth = column->Width;
            else
                colCfg->RightWidth = column->Width;
        }
        else if (column->ID == COLUMN_ID_CUSTOM) // it is a column added by a plugin
        {
            const char* dllName = PluginData.GetDLLName();
            CPluginData* plugin = dllName != NULL ? Plugins.GetPluginData(dllName) : NULL;
            const char* ownerKey = plugin != NULL && plugin->RegKeyName != NULL && plugin->RegKeyName[0] != 0
                                       ? plugin->RegKeyName
                                       : (dllName != NULL ? dllName : "Plugin");
            DWORD encodedIndex = (column->CustomData & COLUMN_CONFIG_INDEX_MASK) >>
                                 COLUMN_CONFIG_INDEX_SHIFT;
            int pluginColumnIndex = (column->CustomData & COLUMN_CONFIG_INDEX_FLAG) != 0 && encodedIndex > 0
                                        ? (int)encodedIndex - 1
                                        : -1;
            if (pluginColumnIndex < 0 ||
                pluginColumnIndex >= MainWindow->ViewTemplates.PluginColumnCount)
            {
                char stableId[256];
                _snprintf_s(stableId, _countof(stableId), _TRUNCATE, "%08X:%s",
                            (unsigned)column->CustomData, column->Name);
                pluginColumnIndex = MainWindow->ViewTemplates.FindPluginColumn(ownerKey, stableId);
            }
            if (pluginColumnIndex >= 0)
            {
                CColumnConfig* colCfg = &ViewTemplate->PluginColumns[pluginColumnIndex];
                if (leftPanel)
                {
                    colCfg->LeftWidth = column->Width;
                    colCfg->LeftFixedWidth = column->FixedWidth;
                }
                else
                {
                    colCfg->RightWidth = column->Width;
                    colCfg->RightFixedWidth = column->FixedWidth;
                }
            }
            if (column->FixedWidth && PluginData.NotEmpty()) // only non-elastic columns + "always true"
            {
                PluginData.ColumnWidthWasChanged(leftPanel, column, column->Width);
                pluginColMaybeChanged = TRUE;
            }
        }
        else
        {
            if (colIndex != -1) // "always true"
            {
                if (leftPanel)
                    ViewTemplate->Columns[colIndex].LeftWidth = column->Width;
                else
                    ViewTemplate->Columns[colIndex].RightWidth = column->Width;
            }
            else
                TRACE_E("CFilesWindow::OnHeaderLineColWidthChanged(): unexpected column-ID!");
        }
    }
    // create a new template (columns are already modified)
    BuildColumnsTemplate();
}

CHeaderLine*
CFilesWindow::GetHeaderLine()
{
    if (ListBox == NULL)
        return NULL;
    else
        return ListBox->GetHeaderLine();
}
