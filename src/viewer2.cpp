// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
/*
| Date | Summary | Reason | Ticket | Model |
| 2026-12-03 | Reset the viewer status when opening a document. | File navigation left the previous selection count visible until the mouse moved. | | GPT-6 |
| 2026-12-03 | Fall back to the hex viewer if the wrap index exceeds available storage. | Keep the document open when a long line exhausts index memory. | https://github.com/KRtkovo-eu-AI/salamander/issues/894 | GPT-6 |
| 2026-12-03 | Index plain UTF-8 wrap rows in blocks and reuse their offsets for navigation. | Opening a long logical line repeatedly shaped overlapping text. | https://github.com/KRtkovo-eu-AI/salamander/issues/894 | GPT-6 |
| 2026-11-28 | Route viewer keys through its custom menu bar. | Alt mnemonics and F10 were missing from the viewer message loop. | https://github.com/KRtkovo-eu-AI/salamander/issues/862 | openrouter/openai/gpt-6-luna-pro |
| 2026-11-25 | Open a protected document and record its report source together. | Viewer startup keeps the approved bytes and the plug-in that produced the report. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
| 2026-11-20 | Initialize optional report source metadata before starting the viewer. | Preserve UnISO report navigation from its source list. | | gpt-6.2-sol |
| 2026-11-15 | Read verified handles with the existing block reader. | Preserve viewer navigation without a size limit. | #731 | GPT-6 |
| 2026-11-15 | Explain protected viewer snapshots. | Document ownership and the ordinary viewer read path. | #731 | GPT-6 |
| 2026-11-08 | Read protected viewer data from memory. | Keep parsing in the ordinary process and scope the bytes to one open document. | | GPT-6.1 Sol (Codex) |
| 2026-11-04 | Wrap FindPreviousDecodedEOL within one logical line; invalidate line-number checkpoints on reload. | Full-file wrap replay and line scans made EOF scrolling O(n) for large Unicode files (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
| 2026-11-05 | Chunk decoded backwards EOL scans and cache previous visual-row size. | Line-up scrolling was still slow because each step walked scalars one Prepare() at a time (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
| 2026-11-05 | Resolve ZeroLineSize from the logical-line index without FindSeekBefore. | Scroll-up stayed far slower than scroll-down on large files (#746). | https://github.com/KRtkovo-eu-AI/salamander/issues/746 | Composer |
*/

#include "precomp.h"
#include "viewerpath.h"

#include <algorithm>
#include <new>
#include <stdexcept>
#include <string>
#include <usp10.h>

#include "viewer.h"
#include "viewerhex.h"
#include "menu.h"
#include "common/widepath.h"
#include "codetbl.h"
#include "codetbl_utils.h"

#include "cfgdlg.h"
#include "dialogs.h"

// ****************************************************************************

struct CTVData
{
    int Left, Top, Width, Height;
    CViewerWindow* View;
    const char* Name;
    UINT ShowCmd;
    BOOL Success;
    const char* Caption;
    BOOL WholeCaption;
    std::unique_ptr<std::vector<BYTE>> Snapshot;
    ViewerReadHandle ReadHandle;
};

HANDLE ViewerContinue = NULL;

static std::wstring ViewerPathToWide(const char* path)
{
    return Salamander::ViewerPaths::Decode(path);
}

static HANDLE OpenViewerFileForRead(const std::wstring& fileNameW, const char* fileName)
{
    std::wstring ioName = fileNameW;
    if (ioName.empty() && fileName != NULL)
        ioName = ViewerPathToWide(fileName);
    if (ioName.empty())
    {
        SetLastError(ERROR_INVALID_NAME);
        return INVALID_HANDLE_VALUE;
    }
    if (ioName.length() >= MAX_PATH && !SalIsExtendedLengthPathW(ioName.c_str()))
        ioName = SalPathAddExtendedPrefixW(ioName.c_str());
    return HANDLES_Q(CreateFileW(ioName.c_str(), GENERIC_READ,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                 OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL));
}

BOOL CViewerWindow::IsMenuBarMessage(CONST MSG* lpMsg)
{
    return ViewerMenuBar != NULL ? ViewerMenuBar->IsMenuBarMessage(lpMsg) : FALSE;
}

void ThreadViewerMessageLoopBodyAux()
{
    __try
    {
        OleUninitialize();
        //    CoUninitialize();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        OCUExceptionHasOccured++;
    }
}

unsigned ThreadViewerMessageLoopBody(void* parameter)
{
    CALL_STACK_MESSAGE1("ThreadViewerMessageLoopBody(): (text/hex viewer)");
    SetThreadNameInVCAndTrace("Viewer");
    TRACE_I("Begin");
    //  TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 1");
    CTVData* data = (CTVData*)parameter;
    CViewerWindow* view = data->View;
    std::wstring name = Salamander::ViewerPaths::FullPath(ViewerPathToWide(data->Name).c_str());
    char captionBuf[SAL_MAX_PATH];
    const char* caption = NULL;
    BOOL wholeCaption = FALSE;
    if (data->Caption != NULL)
    {
        lstrcpyn(captionBuf, data->Caption, SAL_MAX_PATH);
        caption = captionBuf;
        wholeCaption = data->WholeCaption;
    }
    UINT showCmd = data->ShowCmd;
    // Transfer document ownership before the caller is released, including on thread failure.
    auto snapshot = std::move(data->Snapshot);
    auto readHandle = std::move(data->ReadHandle);

    //  TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 2");
    //  CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 2");
    data->Success = /*CoInitialize(NULL) == S_OK &&*/ OleInitialize(NULL) == S_OK;
    //  TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 3 succes="<<data->Success);
    //  CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 3");

#ifndef _UNICODE
    view->SetUnicodeWindow(TRUE);
#endif // _UNICODE
    std::wstring viewerTitle = ViewerTextToWide(LoadStr(IDS_VIEWERTITLE));
    if (data->Success &&
#ifndef _UNICODE
        view->CreateExW(Configuration.AlwaysOnTop ? WS_EX_TOPMOST : 0,
                        CVIEWERWINDOW_CLASSNAMEW,
                        viewerTitle.c_str(),
                        WS_OVERLAPPEDWINDOW | WS_VSCROLL | WS_CLIPCHILDREN,
                        data->Left,
                        data->Top,
                        data->Width,
                        data->Height,
                        NULL,
                        NULL,
                        HInstance,
                        view) != NULL
#else  // _UNICODE
        view->CreateEx(Configuration.AlwaysOnTop ? WS_EX_TOPMOST : 0,
                       CVIEWERWINDOW_CLASSNAMEW,
                       viewerTitle.c_str(),
                       WS_OVERLAPPEDWINDOW | WS_VSCROLL | WS_CLIPCHILDREN,
                       data->Left,
                       data->Top,
                       data->Width,
                       data->Height,
                       NULL,
                       NULL,
                       HInstance,
                       view) != NULL
#endif // _UNICODE
    )
    {
        //    TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 4");
        //    CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 4");
        view->SetObjectOrigin(ooAllocated); // switch from ooStatic because the window was created successfully
        data->Success = TRUE;
        // show the window immediately so it does not annoyingly "pop up" later
        //    TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 5");
        //    CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 5");
        ShowWindow(view->HWindow, showCmd);
        //    TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 6");
        //    CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 6");
        SetForegroundWindow(view->HWindow); // bug from 1.6 beta 1
                                            //    TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 7");
                                            //    CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 7");
        UpdateWindow(view->HWindow);
        //    TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 8");
        //    CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 8");
    }
    else
        data->Success = FALSE;

    //  TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 9");
    //  CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 9");
    BOOL ok = data->Success;
    data = NULL;              // no longer valid afterwards
    SetEvent(ViewerContinue); // let the main thread continue
                              //  TRACE_I("MoresStanislav: ThreadViewerMessageLoopBody 10");
                              //  CALL_STACK_MESSAGE1("MoresStanislav: ThreadViewerMessageLoopBody 10");

    if (ok) // if the window was created, run the application loop
    {
        CALL_STACK_MESSAGE1("ThreadViewerMessageLoopBody::message_loop");
        if (!name.empty())
            view->OpenFileW(name.c_str(), caption, wholeCaption, std::move(snapshot), std::move(readHandle));

        MSG msg;
        HWND viewHWindow = view->HWindow; // because WM_QUIT leaves the window object unallocated
        while (GetMessage(&msg, NULL, 0, 0))
        {
            if (!view->IsMenuBarMessage(&msg) &&
                !TranslateAccelerator(viewHWindow, ViewerTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
    }

    ThreadViewerMessageLoopBodyAux();

    TRACE_I("End");
    return ok ? 0 : 1;
}

unsigned ThreadViewerMessageLoopEH(void* param)
{
#ifndef CALLSTK_DISABLE
    __try
    {
#endif // CALLSTK_DISABLE
        return ThreadViewerMessageLoopBody(param);
#ifndef CALLSTK_DISABLE
    }
    __except (CCallStack::HandleException(GetExceptionInformation()))
    {
        TRACE_I("Thread ViewerMessageLoop: calling ExitProcess(1).");
        //    ExitProcess(1);
        TerminateProcess(GetCurrentProcess(), 1); // more forceful exit (this variant still executes some handlers)
        return 1;
    }
#endif // CALLSTK_DISABLE
}

DWORD WINAPI ThreadViewerMessageLoop(void* param)
{
    CCallStack stack;
    return ThreadViewerMessageLoopEH(param);
}

BOOL OpenViewer(const char* name, CViewType mode, int left, int top, int width, int height,
                UINT showCmd, BOOL returnLock, HANDLE* lock, BOOL* lockOwner,
                CSalamanderPluginViewerData* viewerData, int enumFileNamesSourceUID,
                int enumFileNamesLastFileIndex, std::unique_ptr<std::vector<BYTE>> snapshot,
                ViewerReadHandle readHandle, const char* reportPluginID)
{
    CALL_STACK_MESSAGE11("OpenViewer(%s, %d, %d, %d, %d, %d, %u, %d, , , , %d, %d)",
                         name, mode, left, top, width, height, showCmd, returnLock,
                         enumFileNamesSourceUID, enumFileNamesLastFileIndex);
    CSalamanderPluginInternalViewerData* intViewerData = NULL;
    CSalamanderPluginInternalViewerReportData* reportData = NULL;
    if (viewerData != NULL && viewerData->Size == sizeof(CSalamanderPluginInternalViewerReportData))
    {
        auto* candidate = static_cast<CSalamanderPluginInternalViewerReportData*>(viewerData);
        if (candidate->ReportMagic == SALAMANDER_INTERNAL_VIEWER_REPORT_MAGIC)
            reportData = candidate;
    }
    if (viewerData != NULL && viewerData->Size == sizeof(CSalamanderPluginInternalViewerData))
    {
        intViewerData = (CSalamanderPluginInternalViewerData*)viewerData;
    }
    else if (reportData != NULL)
        intViewerData = reportData;
    if (intViewerData != NULL)
        mode = (intViewerData->Mode == 0) ? vtText : vtHex;
    CViewerWindow* view = new CViewerWindow(NULL, mode, NULL, FALSE, ooStatic,
                                            enumFileNamesSourceUID, enumFileNamesLastFileIndex);
    if (view != NULL)
    {
        view->InitFindDialog(GlobalFindDialog);
        if (reportData != NULL && reportPluginID != NULL)
            view->SetReportSource(reportPluginID, reportData->SourceFileName, reportData->SourceUID, reportData->SourceIndex);
        if (returnLock)
        {
            *lock = view->GetLockObject();
            *lockOwner = TRUE;
        }
    }
    if (view != NULL && view->IsGood() && (!returnLock || *lock != NULL))
    {
        CTVData data;
        data.View = view;
        data.Left = left;
        data.Top = top;
        data.Width = width;
        data.Height = height;
        data.Name = name;
        data.ShowCmd = showCmd;
        data.Caption = intViewerData != NULL ? intViewerData->Caption : NULL;
        data.WholeCaption = intViewerData != NULL && intViewerData->WholeCaption;
        data.Snapshot = std::move(snapshot);
        data.ReadHandle = std::move(readHandle);

        DWORD ThreadID;
        HANDLE loop = HANDLES(CreateThread(NULL, 0, ThreadViewerMessageLoop, &data, 0, &ThreadID));
        if (loop == NULL)
        {
            TRACE_E("Unable to start ViewerMessageLoop thread.");
            goto ERROR_TV_CREATE;
        }
        else
        {
            //      SetThreadPriority(loop, THREAD_PRIORITY_HIGHEST);
        }
        AddAuxThread(loop);                            // register the thread among existing viewers (terminate it on exit)
        WaitForSingleObject(ViewerContinue, INFINITE); // wait until the thread finishes its startup
        if (!data.Success)
            goto ERROR_TV_CREATE;
        return TRUE;
    }
    else
    {
        TRACE_E("Insufficient memory for viewer or unable to get font for viewer.");

    ERROR_TV_CREATE:

        if (view != NULL && returnLock && *lock != NULL)
            view->CloseLockObject();
        if (view != NULL)
            delete view;
        return FALSE;
    }
}

//*****************************************************************************
//
// RegExpErrorText
//
// error messages from regexp.cpp
//

const char* RegExpErrorText(CRegExpErrors err)
{
    switch (err)
    {
    case reeNoError:
        return LoadStr(IDS_REGEXPERROR1);
    case reeLowMemory:
        return LoadStr(IDS_REGEXPERROR2);
    case reeEmpty:
        return LoadStr(IDS_REGEXPERROR3);
    case reeTooBig:
        return LoadStr(IDS_REGEXPERROR4);
    case reeTooManyParenthesises:
        return LoadStr(IDS_REGEXPERROR5);
    case reeUnmatchedParenthesis:
        return LoadStr(IDS_REGEXPERROR6);
    case reeOperandCouldBeEmpty:
        return LoadStr(IDS_REGEXPERROR7);
    case reeNested:
        return LoadStr(IDS_REGEXPERROR8);
    case reeInvalidRange:
        return LoadStr(IDS_REGEXPERROR9);
    case reeUnmatchedBracket:
        return LoadStr(IDS_REGEXPERROR10);
    case reeFollowsNothing:
        return LoadStr(IDS_REGEXPERROR11);
    case reeTrailingBackslash:
        return LoadStr(IDS_REGEXPERROR12);
    case reeInternalDisaster:
        return LoadStr(IDS_REGEXPERROR13);
    default:
        return "";
    }
}

//
//*****************************************************************************
// CViewerWindow
//

void CViewerWindow::ConfigHasChanged()
{
    CALL_STACK_MESSAGE1("CViewerWindow::ConfigHasChanged()");
    BOOL fatalErr = FALSE;
    FileChanged(NULL, FALSE, fatalErr, FALSE); // restart viewer
    if (fatalErr)
        FatalFileErrorOccured();
    if (fatalErr || ExitTextMode)
        return;
    InvalidateRect(HWindow, NULL, FALSE);
}

void CViewerWindow::SetLogViewMode(BOOL enable)
{
    if (ProtectedSnapshot || ProtectedReadHandle || LogViewMode == enable)
        return;

    LogViewMode = enable;
    if (LogViewMode)
    {
        StartLogViewWatcher();
        RefreshLogView();
    }
    else
    {
        CancelLogViewRetry();
        StopLogViewWatcher();
    }
}

void CViewerWindow::ScheduleLogViewRetry()
{
    if (!LogViewRetryScheduled && LogViewMode)
    {
        if (SetTimer(HWindow, IDT_LOGVIEWRETRY, 200, NULL) != 0)
            LogViewRetryScheduled = TRUE;
    }
}

void CViewerWindow::CancelLogViewRetry()
{
    if (LogViewRetryScheduled)
    {
        KillTimer(HWindow, IDT_LOGVIEWRETRY);
        LogViewRetryScheduled = FALSE;
    }
}

void CViewerWindow::StartLogViewWatcher()
{
    StopLogViewWatcher();
    if (!LogViewMode || FileName == NULL || FileNameW.empty())
        return;

    size_t separator = FileNameW.find_last_of(L"\\/");
    if (separator == std::wstring::npos)
        return;

    LogViewDirectoryW = FileNameW.substr(0, separator);
    if (LogViewDirectoryW.size() == 2 && LogViewDirectoryW[1] == L':')
        LogViewDirectoryW += L'\\';
    LogViewFileNameW = FileNameW.substr(separator + 1);
    if (LogViewDirectoryW.empty() || LogViewFileNameW.empty())
        return;

    LogViewStopEvent = HANDLES(CreateEvent(NULL, TRUE, FALSE, NULL));
    if (LogViewStopEvent == NULL)
        return;

    DWORD threadID = 0;
    LogViewWatcherThread = HANDLES(CreateThread(NULL, 0, LogViewWatcherThreadProc,
                                                this, 0, &threadID));
    if (LogViewWatcherThread == NULL)
    {
        HANDLES(CloseHandle(LogViewStopEvent));
        LogViewStopEvent = NULL;
    }
}

void CViewerWindow::StopLogViewWatcher()
{
    if (LogViewStopEvent != NULL)
        SetEvent(LogViewStopEvent);
    if (LogViewWatcherThread != NULL)
    {
        WaitForSingleObject(LogViewWatcherThread, INFINITE);
        HANDLES(CloseHandle(LogViewWatcherThread));
        LogViewWatcherThread = NULL;
    }
    if (LogViewStopEvent != NULL)
    {
        HANDLES(CloseHandle(LogViewStopEvent));
        LogViewStopEvent = NULL;
    }
    LogViewDirectoryW.clear();
    LogViewFileNameW.clear();
}

DWORD WINAPI CViewerWindow::LogViewWatcherThreadProc(LPVOID param)
{
    CViewerWindow* view = static_cast<CViewerWindow*>(param);
    const std::wstring directory = view->LogViewDirectoryW;
    const std::wstring fileName = view->LogViewFileNameW;
    HANDLE stopEvent = view->LogViewStopEvent;

    std::wstring ioDirectory = directory;
    if (ioDirectory.length() >= MAX_PATH && !SalIsExtendedLengthPathW(ioDirectory.c_str()))
        ioDirectory = SalPathAddExtendedPrefixW(ioDirectory.c_str());

    HANDLE directoryHandle = HANDLES_Q(CreateFileW(
        ioDirectory.c_str(), FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL));
    if (directoryHandle == INVALID_HANDLE_VALUE)
        return 0;

    HANDLE notificationEvent = HANDLES_Q(CreateEvent(NULL, TRUE, FALSE, NULL));
    if (notificationEvent == NULL)
    {
        HANDLES(CloseHandle(directoryHandle));
        return 0;
    }

    const DWORD watcherBufferSize = 64 * 1024;
    BYTE* buffer = (BYTE*)malloc(watcherBufferSize);
    if (buffer == NULL)
    {
        HANDLES(CloseHandle(notificationEvent));
        HANDLES(CloseHandle(directoryHandle));
        return 0;
    }
    OVERLAPPED overlapped = {};
    overlapped.hEvent = notificationEvent;
    const DWORD notifyFilter = FILE_NOTIFY_CHANGE_FILE_NAME |
                                FILE_NOTIFY_CHANGE_SIZE |
                                FILE_NOTIFY_CHANGE_LAST_WRITE |
                                FILE_NOTIFY_CHANGE_ATTRIBUTES;

    while (WaitForSingleObject(stopEvent, 0) != WAIT_OBJECT_0)
    {
        ResetEvent(notificationEvent);
        DWORD bytesReturned = 0;
        BOOL readStarted = ReadDirectoryChangesW(
            directoryHandle, buffer, watcherBufferSize, FALSE,
            notifyFilter, &bytesReturned, &overlapped, NULL);
        if (!readStarted && GetLastError() != ERROR_IO_PENDING)
            break;

        HANDLE waitHandles[2] = {stopEvent, notificationEvent};
        DWORD waitResult = WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE);
        if (waitResult == WAIT_OBJECT_0)
        {
            CancelIoEx(directoryHandle, &overlapped);
            WaitForSingleObject(notificationEvent, INFINITE);
            break;
        }
        if (waitResult != WAIT_OBJECT_0 + 1)
            break;

        DWORD transferred = 0;
        if (!GetOverlappedResult(directoryHandle, &overlapped, &transferred, FALSE))
            break;

        BOOL fileChanged = transferred == 0; // the buffer overflowed; refresh conservatively
        BYTE* cursor = buffer;
        BYTE* end = cursor + transferred;
        while (!fileChanged && cursor + sizeof(FILE_NOTIFY_INFORMATION) <= end)
        {
            FILE_NOTIFY_INFORMATION* info =
                reinterpret_cast<FILE_NOTIFY_INFORMATION*>(cursor);
            const size_t nameLength = info->FileNameLength / sizeof(WCHAR);
            const size_t remaining = static_cast<size_t>(end - cursor);
            if (info->FileNameLength <= remaining - FIELD_OFFSET(FILE_NOTIFY_INFORMATION, FileName) &&
                nameLength == fileName.length() &&
                _wcsnicmp(info->FileName, fileName.c_str(), nameLength) == 0)
            {
                fileChanged = TRUE;
            }
            if (info->NextEntryOffset == 0)
                break;
            if (info->NextEntryOffset > static_cast<DWORD>(remaining) ||
                info->NextEntryOffset < FIELD_OFFSET(FILE_NOTIFY_INFORMATION, FileName))
                break;
            cursor += info->NextEntryOffset;
        }

        if (fileChanged)
            PostMessage(view->HWindow, WM_USER_VIEWERLOGCHANGE, 0, 0);
    }

    CancelIoEx(directoryHandle, &overlapped);
    free(buffer);
    HANDLES(CloseHandle(notificationEvent));
    HANDLES(CloseHandle(directoryHandle));
    return 0;
}

void CViewerWindow::RefreshLogView()
{
    if (MouseDrag || FileName == NULL || ProtectedSnapshot || ProtectedReadHandle)
        return;

    HANDLE file = OpenViewerFileForRead(FileNameW, FileName);
    if (file == INVALID_HANDLE_VALUE)
    {
        DWORD err = GetLastError();
        if (err == ERROR_SHARING_VIOLATION || err == ERROR_LOCK_VIOLATION)
        {
            ScheduleLogViewRetry();
            return;
        }

        BOOL fatalErr = FALSE;
        SetLastError(err);
        FileChanged(file, FALSE, fatalErr, FALSE);
        if (fatalErr)
            FatalFileErrorOccured();
        return;
    }

    ExitTextMode = FALSE;
    ForceTextMode = FALSE;

    BOOL fatalErr = FALSE;
    FileChanged(file, FALSE, fatalErr, FALSE);
    HANDLES(CloseHandle(file));
    if (fatalErr)
        FatalFileErrorOccured();
    if (fatalErr || ExitTextMode)
        return;

    GoToEnd();
    if (Type == vtText)
    {
        SeekY = FindBegin(SeekY, fatalErr);
        if (fatalErr)
            FatalFileErrorOccured();
        if (fatalErr || ExitTextMode)
            return;
    }

    ResetFindOffsetOnNextPaint = TRUE;
    InvalidateRect(HWindow, NULL, FALSE);
    UpdateWindow(HWindow);
    CancelLogViewRetry();
}

__int64
CViewerWindow::Prepare(HANDLE* hFile, __int64 offset, __int64 bytes, BOOL& fatalErr)
{
    fatalErr = FALSE;
    if (Seek <= offset)
        if (Seek + Loaded >= offset + bytes)
            return bytes; // o.k.
        else
        {
            if (Seek + Loaded == FileSize) // data loaded up to the end of the file
                if (Seek + Loaded > offset)
                    return Seek + Loaded - offset;
                else
                    return 0; // end of file

            if (offset + bytes - (Seek + Loaded) < VIEW_BUFFER_SIZE / 2 &&
                (Loaded <= VIEW_BUFFER_SIZE / 2 ||
                 Seek + VIEW_BUFFER_SIZE / 2 <= offset))
            {
                if (!LoadBehind(hFile))
                    fatalErr = TRUE;
            }
            else
            {
                Seek = offset;
                Loaded = 0;
                if (!LoadBehind(hFile))
                    fatalErr = TRUE;
            }
        }
    else // offset < Seek
    {
        if (Seek - offset < VIEW_BUFFER_SIZE / 2)
        {
            if (!LoadBefore(hFile))
                fatalErr = TRUE;
        }
        else
        {
            Seek = offset;
            Loaded = 0;
            if (!LoadBehind(hFile))
                fatalErr = TRUE;
        }
    }
    if (Seek <= offset)
        if (Seek + Loaded >= offset + bytes)
            return bytes; // o.k.
        else
            return Seek + Loaded > offset ? Seek + Loaded - offset : 0; // shortened
    else
        return 0; // nothing is usable (because the beginning was not loaded)
}

void CViewerWindow::CodeCharacters(unsigned char* start, unsigned char* end)
{
    // Preserve the file bytes before applying the text conversion. Numeric hex
    // output and binary search must never depend on the selected Convert table.
    CaptureViewerBytes(RawBuffer + (start - Buffer), start, (size_t)(end - start),
                       UseCodeTable ? CodeTable : NULL);
}

// The verified read handle uses the ordinary block reader without reopening a privileged path.
BOOL CViewerWindow::GetViewerSize(HANDLE file, CQuadWord& size, DWORD& error) const
{
    if (!ProtectedSnapshot)
        return SalGetFileSize(ProtectedReadHandle ? ProtectedReadHandle.get() : file, size, error);
    size.Value = ProtectedSnapshot->size();
    error = ERROR_SUCCESS;
    return TRUE;
}

BOOL CViewerWindow::ReadViewerAt(HANDLE file, ULONGLONG offset, void* buffer, DWORD bytes, DWORD& read) const
{
    if (!ProtectedSnapshot)
    {
        if (ProtectedReadHandle)
            file = ProtectedReadHandle.get();
        LARGE_INTEGER position{};
        position.QuadPart = offset;
        return SetFilePointerEx(file, position, nullptr, FILE_BEGIN) &&
               ReadFile(file, buffer, bytes, &read, nullptr);
    }
    if (offset > ProtectedSnapshot->size())
    {
        SetLastError(ERROR_HANDLE_EOF);
        return FALSE;
    }
    const size_t start = static_cast<size_t>(offset);
    read = static_cast<DWORD>(min(static_cast<size_t>(bytes), ProtectedSnapshot->size() - start));
    if (read)
        memcpy(buffer, ProtectedSnapshot->data() + start, read);
    return TRUE;
}

BOOL CViewerWindow::LoadBefore(HANDLE* hFile)
{
    CALL_STACK_MESSAGE1("CViewerWindow::LoadBefore()");
    if (FileName == NULL)
        return FALSE;

    HANDLE file = nullptr;
    if (!ProtectedSnapshot && !ProtectedReadHandle && (hFile == NULL || *hFile == NULL))
    {
        file = OpenViewerFileForRead(FileNameW, FileName);
        if (hFile != NULL && file != INVALID_HANDLE_VALUE)
            *hFile = file;
    }
    else if (!ProtectedSnapshot && !ProtectedReadHandle)
        file = *hFile;

    if (file != INVALID_HANDLE_VALUE)
    {
        CQuadWord size;
        DWORD err;
        BOOL haveSize = GetViewerSize(file, size, err);
        if (!haveSize || size.Value != (unsigned __int64)FileSize) // error or file change
        {
            TRACE_I("The size of the viewed file has changed or some error occured.");
            // PostMessage(HWindow, WM_COMMAND, CM_REREADFILE, 0);  // legacy, unnecessary: it causes a "fatal error" and triggers a repaint
            Seek = Loaded = 0;
            if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
                HANDLES(CloseHandle(file));
            return FALSE;
        }
        int read;
        if (Seek >= VIEW_BUFFER_SIZE / 2)
            read = VIEW_BUFFER_SIZE / 2;
        else
            read = (int)Seek;
        if (read == 0)
        {
            TRACE_E("Incorrect call to LoadBefore.");
            if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
                HANDLES(CloseHandle(file));
            return FALSE;
        }
        if (Loaded > 0)
        {
            int space = VIEW_BUFFER_SIZE - read;
            if (space < Loaded)
                Loaded = space;
            MoveViewerBytes(RawBuffer, Buffer, read, 0, (size_t)Loaded);
            Seek -= read;
        }
        DWORD readed;
        BOOL ret;
        BOOL kill = FALSE; // TRUE means that FileName will be cleared on error
        if (ReadViewerAt(file, Seek, Buffer, read, readed))
        {
            if (readed != (DWORD)read)
            {
                InvalidateRect(HWindow, NULL, FALSE);
                Seek = Loaded = 0; // data in Buffer may be corrupted; invalidate them so nothing uses them while the message box is shown
                kill = SalMessageBoxViewerPaintBlocked(HWindow, LoadStr(IDS_VIEWER_UNKNOWNERR),
                                                       LoadStr(IDS_ERRORREADINGFILE),
                                                       MB_RETRYCANCEL | MB_ICONEXCLAMATION) == IDCANCEL;
                ret = FALSE;
                Seek = Loaded = 0; // some data might have been loaded while the message box was shown, so invalidate Buffer again
            }
            else
            {
                CodeCharacters(Buffer, Buffer + read);
                Loaded += readed;
                ret = TRUE;
            }
        }
        else
        {
            const DWORD readError = GetLastError();
            InvalidateRect(HWindow, NULL, FALSE);
            Seek = Loaded = 0; // data in Buffer may be corrupted; invalidate them so nothing uses them while the message box is shown
            kill = SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(readError), LoadStr(IDS_ERRORREADINGFILE),
                                                   MB_RETRYCANCEL | MB_ICONEXCLAMATION) == IDCANCEL;
            ret = FALSE;
            Seek = Loaded = 0; // some data might have been loaded while the message box was shown, so invalidate Buffer again
        }
        if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
            HANDLES(CloseHandle(file));

        if (!ret && kill) // possibly end working with this file
        {
            free(FileName);
            FileName = NULL;
            if (Caption != NULL)
            {
                free(Caption);
                Caption = NULL;
            }
            if (Lock != NULL)
            {
                SetEvent(Lock);
                Lock = NULL; // from now on it is up to the disk cache
            }
            SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
            InvalidateRect(HWindow, NULL, FALSE);
        }

        return ret;
    }
    else
    {
        DWORD err = GetLastError();
        Seek = Loaded = 0;
        free(FileName);
        FileName = NULL;
        if (Caption != NULL)
        {
            free(Caption);
            Caption = NULL;
        }
        if (Lock != NULL)
        {
            SetEvent(Lock);
            Lock = NULL; // from now on it is up to the disk cache
        }
        SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
        InvalidateRect(HWindow, NULL, FALSE);
        SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(err), LoadStr(IDS_ERRORREADINGFILE), MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }
}

BOOL CViewerWindow::LoadBehind(HANDLE* hFile)
{
    CALL_STACK_MESSAGE1("CViewerWindow::LoadBehind()");
    if (FileName == NULL)
        return FALSE;

    HANDLE file = nullptr;
    if (!ProtectedSnapshot && !ProtectedReadHandle && (hFile == NULL || *hFile == NULL))
    {
        file = OpenViewerFileForRead(FileNameW, FileName);
        if (hFile != NULL && file != INVALID_HANDLE_VALUE)
            *hFile = file;
    }
    else if (!ProtectedSnapshot && !ProtectedReadHandle)
        file = *hFile;

    if (file != INVALID_HANDLE_VALUE)
    {
        CQuadWord size;
        DWORD err;
        BOOL haveSize = GetViewerSize(file, size, err);
        if (!haveSize || size.Value != (unsigned __int64)FileSize) // error or file change
        {
            TRACE_I("The size of the viewed file has changed or some error occured.");
            // PostMessage(HWindow, WM_COMMAND, CM_REREADFILE, 0);  // legacy, unnecessary: it causes a "fatal error" and triggers a repaint
            Seek = Loaded = 0;
            if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
                HANDLES(CloseHandle(file));
            return FALSE;
        }
        int read;
        if (FileSize - (Seek + Loaded) >= VIEW_BUFFER_SIZE / 2)
            read = VIEW_BUFFER_SIZE / 2;
        else
            read = (int)(FileSize - (Seek + Loaded));
        if (read == 0)
        {
            if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
                HANDLES(CloseHandle(file));
            return FALSE;
        }
        DWORD readed; // first the offset into Buffer, then the number of bytes read
        __int64 seekEnd = Seek + Loaded;
        if (Loaded > 0)
        {
            int space = VIEW_BUFFER_SIZE - read;
            if (space < Loaded)
            {
                MoveViewerBytes(RawBuffer, Buffer, 0, (size_t)(Loaded - space), space);
                Loaded = (readed = space);
                Seek = seekEnd - Loaded;
            }
            else
                readed = (int)Loaded;
        }
        else
            readed = 0;
        BOOL ret;
        BOOL kill = FALSE; // TRUE means that FileName will be set to NULL on error

        if (ReadViewerAt(file, seekEnd, Buffer + readed, read, readed))
        {
            if (readed != (DWORD)read)
            {
                TRACE_I("CViewerWindow::LoadBehind(): ReadFile returned " << (DWORD)readed << " instead of " << (DWORD)read);
                InvalidateRect(HWindow, NULL, FALSE);
                Seek = Loaded = 0; // data in Buffer may be corrupted; invalidate them so nothing uses them while the message box is shown
                kill = SalMessageBoxViewerPaintBlocked(HWindow, LoadStr(IDS_VIEWER_UNKNOWNERR), LoadStr(IDS_ERRORREADINGFILE),
                                                       MB_RETRYCANCEL | MB_ICONEXCLAMATION) == IDCANCEL;
                ret = FALSE;
                Seek = Loaded = 0; // some data might have been loaded while the message box was shown, so invalidate Buffer again
            }
            else
            {
                CodeCharacters(Buffer + Loaded, Buffer + Loaded + read);
                Loaded += readed;
                ret = TRUE;
            }
        }
        else
        {
            DWORD err2 = GetLastError();
            InvalidateRect(HWindow, NULL, FALSE);
            Seek = Loaded = 0; // data in Buffer may be corrupted; invalidate them so nothing uses them while the message box is shown
            kill = SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(err2), LoadStr(IDS_ERRORREADINGFILE),
                                                   MB_RETRYCANCEL | MB_ICONEXCLAMATION) == IDCANCEL;
            ret = FALSE;
            Seek = Loaded = 0; // some data might have been loaded while the message box was shown, so invalidate Buffer again
        }
        if (hFile == NULL && file != nullptr) // if the caller does not close the handle, it is up to us
            HANDLES(CloseHandle(file));

        if (!ret && kill) // possibly end working with this file
        {
            free(FileName);
            FileName = NULL;
            if (Caption != NULL)
            {
                free(Caption);
                Caption = NULL;
            }
            if (Lock != NULL)
            {
                SetEvent(Lock);
                Lock = NULL; // from now on it is up to the disk cache
            }
            SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
            InvalidateRect(HWindow, NULL, FALSE);
        }

        return ret;
    }
    else
    {
        DWORD err = GetLastError();
        Seek = Loaded = 0;
        free(FileName);
        FileName = NULL;
        if (Caption != NULL)
        {
            free(Caption);
            Caption = NULL;
        }
        if (Lock != NULL)
        {
            SetEvent(Lock);
            Lock = NULL; // from now on it is up to the disk cache
        }
        SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
        InvalidateRect(HWindow, NULL, FALSE);
        SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(err), LoadStr(IDS_ERRORREADINGFILE), MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }
}

void CViewerWindow::HeightChanged(BOOL& fatalErr)
{
    CALL_STACK_MESSAGE1("CViewerWindow::HeightChanged()");
    fatalErr = FALSE;
    CachedTotalLines = CachedVerticalPageSize = -1; // invalidate viewport metrics (line checkpoints stay valid)
    PrevLineSizeCacheSeekY = -1;                    // wrap columns / row sizes may have changed
    DecodedWrapCacheLineBegin = -1;
    DecodedWrapRowStarts.clear();
    switch (Type)
    {
    case vtHex:
    {
        MaxSeekY = max(0, max(0, FileSize - 1) / 16 + 1 - max(1, Height / CharHeight)) * 16;
        break;
    }

    case vtText:
    {
        MaxSeekY = FindSeekBefore(FileSize, max(Height / CharHeight, 1), fatalErr);
        break;
    }
    }
}

void CViewerWindow::OpenFile(const char* file, const char* caption, BOOL wholeCaption,
                             std::unique_ptr<std::vector<BYTE>> snapshot, ViewerReadHandle readHandle)
{
    CALL_STACK_MESSAGE3("CViewerWindow::OpenFile(%s, %s)", file, caption);
    CancelLogViewRetry();
    StopLogViewWatcher();
    StartSelection = EndSelection = -1;
    StatusOffset = -1;
    UpdateStatusBar();
    // Close the preceding document's handle when switching and never watch a protected path.
    ProtectedSnapshot = std::move(snapshot);
    ProtectedReadHandle = std::move(readHandle);
    if (ProtectedSnapshot || ProtectedReadHandle)
        LogViewMode = FALSE;
    std::string fileNameCopy = file != NULL ? file : "";
    const char* fileName = fileNameCopy.c_str();

    if (Caption != NULL)
    {
        free(Caption);
        Caption = NULL;
    }
    if (caption != NULL)
    {
        Caption = DupStr(caption);
        WholeCaption = wholeCaption;
    }
    else
        WholeCaption = FALSE;
    if (FileName != NULL)
        free(FileName);
    FileName = (char*)malloc(strlen(fileName) + 1);
    if (FileName != NULL)
        strcpy(FileName, fileName);
    FileNameW = ViewerPathToWide(fileName);
    TooBigSelAction = 0;
    CanSwitchToHex = TRUE;
    CanSwitchQuietlyToHex = TRUE;
    OriginX = 0;
    SeekY = 0;
    CachedMaxLineLen = 0;
    ExitTextMode = FALSE;
    ForceTextMode = FALSE;
    CodeType = 0;
    UseCodeTable = FALSE;
    TextEncoding = Salamander::Unicode::BomEncoding::LegacyBytes;
    TextContentOffset = 0;
    BOOL fatalErr = FALSE;
    FileChanged(NULL, FALSE, fatalErr, TRUE);
    if (fatalErr)
        FatalFileErrorOccured();
    if (fatalErr || ExitTextMode)
    {
        CanSwitchQuietlyToHex = FALSE;
        return;
    }
    if (FileName == NULL)
        SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
    else
        SetViewerCaption();
    InvalidateRect(HWindow, NULL, FALSE);
    UpdateWindow(HWindow);
    if (LogViewMode)
        StartLogViewWatcher();
    CanSwitchQuietlyToHex = FALSE;
}

void CViewerWindow::OpenFileW(const wchar_t* file, const char* caption, BOOL wholeCaption,
                              std::unique_ptr<std::vector<BYTE>> snapshot, ViewerReadHandle readHandle)
{
    std::string fileA = SalWideToMultiBytePath(file, CP_UTF8);
    OpenFile(fileA.c_str(), caption, wholeCaption, std::move(snapshot), std::move(readHandle));
    FileNameW = file != NULL ? file : L"";
    if (LogViewMode)
    {
        StopLogViewWatcher();
        StartLogViewWatcher();
    }
}

void CViewerWindow::ReleaseMouseDrag()
{
    if (MouseDrag)
    {
        ReleaseCapture();
        KillTimer(HWindow, IDT_AUTOSCROLL);
        MouseDrag = FALSE;
        EndSelectionPrefX = -1;
    }
}

int CViewerWindow::SalMessageBoxViewerPaintBlocked(HWND hParent, LPCTSTR lpText, LPCTSTR lpCaption, UINT uType)
{
    BOOL oldEnablePaint = EnablePaint;
    // showing a message box triggers Paint = reading the file = more errors,
    // therefore disable Paint = only the viewer background will be cleared (e.g., parts of the file already displayed)
    EnablePaint = FALSE;
    int res = SalMessageBox(hParent, lpText, lpCaption, uType);
    EnablePaint = oldEnablePaint;
    return res;
}

void CViewerWindow::FileChanged(HANDLE file, BOOL testOnlyFileSize, BOOL& fatalErr,
                                BOOL detectFileType, BOOL* calledHeightChanged)
{
    CALL_STACK_MESSAGE3("CViewerWindow::FileChanged(, %d, , %d,)", testOnlyFileSize, detectFileType);
    fatalErr = FALSE;
    if (calledHeightChanged != NULL)
        *calledHeightChanged = FALSE;
    if (FileName == NULL)
        return;

    char* s = strrchr(FileName, '\\');
    char* namePart = FileName;
    if (s != NULL)
    {
        namePart = s + 1;
        size_t currentDirLen = (s - FileName) + 1;
        if (currentDirLen < SAL_MAX_PATH)
        {
            memcpy(CurrentDir, FileName, currentDirLen);
            CurrentDir[currentDirLen] = 0;
        }
        else
            CurrentDir[0] = 0;
    }
    else
        CurrentDir[0] = 0;

    BOOL close;
    if (file == NULL)
    {
        if (!ProtectedSnapshot && !ProtectedReadHandle)
            file = OpenViewerFileForRead(FileNameW, FileName);
        close = file != nullptr;
    }
    else
        close = FALSE;

    if (file != INVALID_HANDLE_VALUE)
    {
        __int64 oldFS = FileSize;
        CQuadWord size;
        DWORD err;
        BOOL haveSize = GetViewerSize(file, size, err);
        FileSize = size.Value;
        if (!haveSize ||                               // error while determining the file size
            size >= CQuadWord(0xFFFFFFFF, 0x7FFFFFFF)) // file too large (> 8 EB)
        {
            Seek = 0;
            Loaded = 0;
            FileSize = 0;
            FindOffset = 0;
            StartSelection = EndSelection = -1;
            CachedSelectionStart = CachedSelectionEnd = -1;
            LogicalLineStarts.DestroyMembers();
            LogicalLineIndexComplete = FALSE;
            LineNumberCacheOffset = LineNumberCacheLine = LineNumberCacheLineStart = -1;
            ReleaseMouseDrag();
            FirstLineSize = LastLineSize = ViewSize = 0;
            PrevLineSizeCache = PrevLineSizeCacheSeekY = -1;
            ReleaseDecodedWrapRowStarts();
            LastFindSeekY = -1;
            free(FileName);
            FileName = NULL;
            if (Caption != NULL)
            {
                free(Caption);
                Caption = NULL;
            }
            if (Lock != NULL)
            {
                SetEvent(Lock);
                Lock = NULL; // from now on it is up to the disk cache
            }
            SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
            InvalidateRect(HWindow, NULL, FALSE);
            SalMessageBoxViewerPaintBlocked(HWindow, err == NO_ERROR ? LoadStr(IDS_UNABLETOVIEWFILENT) : GetErrorText(err),
                                            LoadStr(IDS_ERRORREADINGFILE), MB_OK | MB_ICONEXCLAMATION);
            fatalErr = TRUE;
        }
        else
        {
            if (!testOnlyFileSize || FileSize != oldFS)
            {
                CachedMaxLineLen = 0;
                LogicalLineStarts.DestroyMembers();
                LogicalLineIndexComplete = FALSE;
                LineNumberCacheOffset = LineNumberCacheLine = LineNumberCacheLineStart = -1;
                PrevLineSizeCache = PrevLineSizeCacheSeekY = -1;
                ReleaseDecodedWrapRowStarts();
                Seek = 0;
                Loaded = 0;
                FindOffset = 0;
                StartSelection = EndSelection = -1;
                CachedSelectionStart = CachedSelectionEnd = -1;
                ResetFindOffsetOnNextPaint = TRUE;
                ReleaseMouseDrag();
                FirstLineSize = LastLineSize = ViewSize = 0;
                LastFindSeekY = -1;
                TextEncoding = Salamander::Unicode::BomEncoding::LegacyBytes;
                TextContentOffset = 0;

                if (FileSize > 0)
                {
                    BYTE sample[RECOGNIZE_FILE_TYPE_BUFFER_LEN] = {0};
                    DWORD read = 0;
                    if (ReadViewerAt(file, 0, sample, static_cast<DWORD>(min((__int64)sizeof(sample), FileSize)), read))
                    {
                        Salamander::Unicode::BomInfo textInfo = Salamander::Unicode::DetectTextEncoding(sample, read);
                        TextEncoding = textInfo.Encoding;
                        TextContentOffset = textInfo.TextOffset;
                    }
                }

                if (detectFileType)
                {
                    int defViewMode = DefViewMode; // (0=Auto-Select)
                    if (defViewMode == 0)
                    {
                        // the exceptions apply only when Auto-Select is active
                        if (Configuration.TextModeMasks.AgreeMasks(namePart, NULL))
                        {
                            defViewMode = 1;               // Text
                            CanSwitchQuietlyToHex = FALSE; // if we force Text mode, prompt before switching to Hex
                        }
                        else if (Configuration.HexModeMasks.AgreeMasks(namePart, NULL))
                            defViewMode = 2; // Hex
                    }
                    else
                    {
                        if (defViewMode == 1)
                            CanSwitchQuietlyToHex = FALSE; // if we force Text mode, prompt before switching to Hex
                    }

                    BOOL bomTextMode = HasDecodedTextEncoding() && defViewMode != 2;
                    if (bomTextMode)
                    {
                        Type = vtText;
                        CodeType = 0;
                        UseCodeTable = FALSE;
                        SeekY = TextContentOffset;
                        FindOffset = TextContentOffset;
                    }

                    int len;
                    BOOL fatalErr2 = FALSE;
                    if (!bomTextMode && (CodePageAutoSelect || defViewMode == 0))
                        len = (int)Prepare(NULL, 0, RECOGNIZE_FILE_TYPE_BUFFER_LEN, fatalErr2);
                    else
                        len = 0;
                    if (CodePageAutoSelect && fatalErr2)
                        fatalErr = TRUE;
                    else // when Auto-Select picks the view mode (defViewMode == 0) we ignore a Prepare error here; a bit odd, no idea why ;-) Petr
                    {
                        // with Auto-Select enabled and enough data for the heuristics,
                        // try to find a suitable conversion table
                        if (len > 0 && (defViewMode == 0 || CodePageAutoSelect))
                        {
                            BOOL isText;
                            char codePage[101];
                            char recBuf[RECOGNIZE_FILE_TYPE_BUFFER_LEN]; // to be safe, copy the data from Buffer into recBuf
                            int recLen = min(len, RECOGNIZE_FILE_TYPE_BUFFER_LEN);
                            memcpy(recBuf, (char*)Buffer, recLen);
                            BOOL oldEnablePaint = EnablePaint;
                            // displaying a message box triggers Paint = reads the file = produces more errors,
                            // so disable Paint, which only clears the viewer background (e.g., the parts already displayed)
                            EnablePaint = FALSE;
                            RecognizeFileType(HWindow, recBuf, recLen, FALSE, &isText, codePage);
                            if (isText && ShouldPreferWindowsCodePageText(
                                              recBuf, recLen,
                                              GetEffectiveConversionCodePage(), codePage))
                            {
                                CodeTables.GetWinCodePage(codePage);
                            }
                            EnablePaint = oldEnablePaint;
                            if (defViewMode == 0)
                            {
                                if (isText)
                                    Type = vtText;
                                else
                                    Type = vtHex;
                            }
                            if (CodePageAutoSelect)
                            {
                                if (isText && defViewMode != 2)
                                {
                                    int c = CodeTables.GetConversionToWinCodePage(codePage);
                                    if (CodeTables.Valid(c))
                                        SetCodeType(c);
                                    else // conversion "none"
                                    {
                                        CodeType = 0;
                                        UseCodeTable = FALSE;
                                    }
                                }
                            }
                        }
                        if (bomTextMode)
                        {
                            Type = vtText;
                        }
                        else if (defViewMode == 1)
                            Type = vtText;
                        else if (defViewMode == 2)
                            Type = vtHex;
                        // if auto-select is off, fall back to the default conversion
                        if (!bomTextMode && !CodePageAutoSelect)
                        {
                            int defCodeType;
                            if (!CodeTables.GetCodeType(DefaultConvert, defCodeType))
                                defCodeType = 0;
                            if (CodeTables.Valid(defCodeType))
                                SetCodeType(defCodeType);
                            else // conversion "none"
                            {
                                CodeType = 0;
                                UseCodeTable = FALSE;
                            }
                        }
                    }
                }

                if (HasDecodedTextMode())
                {
                    CodeType = 0;
                    UseCodeTable = FALSE;
                    SeekY = max(SeekY, TextContentOffset);
                    FindOffset = max(FindOffset, TextContentOffset);
                }

                if (!fatalErr)
                {
                    HeightChanged(fatalErr);
                    if (calledHeightChanged != NULL)
                        *calledHeightChanged = TRUE;
                    if (!fatalErr && !ExitTextMode)
                        FindNewSeekY(SeekY, fatalErr);
                }
            }
        }
        if (close)
            HANDLES(CloseHandle(file));
    }
    else
    {
        DWORD err = GetLastError();
        Seek = 0;
        Loaded = 0;
        FileSize = 0;
        FindOffset = 0;
        StartSelection = EndSelection = -1;
        CachedSelectionStart = CachedSelectionEnd = -1;
        LogicalLineStarts.DestroyMembers();
        LogicalLineIndexComplete = FALSE;
        LineNumberCacheOffset = LineNumberCacheLine = LineNumberCacheLineStart = -1;
        ReleaseMouseDrag();
        FirstLineSize = LastLineSize = ViewSize = 0;
        PrevLineSizeCache = PrevLineSizeCacheSeekY = -1;
        ReleaseDecodedWrapRowStarts();
        LastFindSeekY = -1;
        free(FileName);
        FileName = NULL;
        if (Caption != NULL)
        {
            free(Caption);
            Caption = NULL;
        }
        if (Lock != NULL)
        {
            SetEvent(Lock);
            Lock = NULL; // from now on it is up to the disk cache
        }
        SetViewerWindowText(HWindow, LoadStr(IDS_VIEWERTITLE));
        InvalidateRect(HWindow, NULL, FALSE);
        if (IsWindowVisible(HWindow)) // safeguard against a message box when closing the viewer while the viewed file is being overwritten
            SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(err), LoadStr(IDS_ERRORREADINGFILE), MB_OK | MB_ICONEXCLAMATION);
        fatalErr = TRUE;
    }
}

void CViewerWindow::FatalFileErrorOccured(DWORD repeatCmd)
{
    // try to set the internal viewer state so no further error occurs before
    // WM_USER_VIEWERREFRESH arrives
    WaitForViewerRefresh = TRUE;
    LastSeekY = SeekY;
    LastOriginX = OriginX;
    RepeatCmdAfterRefresh = repeatCmd;

    Seek = 0;
    Loaded = 0;
    OriginX = 0;
    SeekY = 0;
    MaxSeekY = 0;
    FileSize = 0;
    ViewSize = 0;
    FirstLineSize = 0;
    LastLineSize = 0;
    PrevLineSizeCache = PrevLineSizeCacheSeekY = -1;
    ReleaseDecodedWrapRowStarts();
    LogicalLineStarts.DestroyMembers();
    LogicalLineIndexComplete = FALSE;
    StartSelection = -1;
    EndSelection = -1;
    ReleaseMouseDrag();
    FindOffset = 0;
    LastFindSeekY = -1;
    LastFindOffset = 0;
    ScrollToSelection = FALSE;
    TextEncoding = Salamander::Unicode::BomEncoding::LegacyBytes;
    TextContentOffset = 0;
    LineOffset.DestroyMembers();
    EnableSetScroll = TRUE;
    PostMessage(HWindow, WM_USER_VIEWERREFRESH, 0, 0);
}

BOOL CViewerWindow::FindNextEOL(HANDLE* hFile, __int64 seek, __int64 maxSeek, __int64& lineEnd, __int64& nextLineBegin, BOOL& fatalErr)
{
    CALL_STACK_MESSAGE_NONE
    // CALL_STACK_MESSAGE3("CViewerWindow::FindNextEOL(%g, %g, , ,)", (double)seek, (double)maxSeek);
    unsigned char *s, *end;
    __int64 cr = -2; // offset of the last '\r'
    __int64 len;
    fatalErr = FALSE;
    if (HasDecodedTextMode())
    {
        seek = max(seek, TextContentOffset);
        maxSeek = min(maxSeek, FileSize);
        Salamander::Unicode::DecodedRun decoded;
        __int64 decodeEnd = min(FileSize, maxSeek + 8);
        if (!DecodeTextRange(hFile, seek, decodeEnd, decoded, fatalErr, decodeEnd >= FileSize))
            return FALSE;
        if (fatalErr)
            return FALSE;
        for (std::size_t i = 0; i < decoded.CellCount(); ++i)
        {
            if (decoded.RawStart[i] > maxSeek)
                break;
            std::uint32_t scalar = decoded.Scalars[i];
            if (scalar == L'\r')
            {
                if (Configuration.EOL_CRLF)
                {
                    Salamander::Unicode::DecodedRun nextScalar;
                    bool haveNext = false;
                    if (i + 1 < decoded.CellCount())
                    {
                        nextScalar.AppendCell(decoded.Scalars[i + 1], decoded.RawStart[i + 1], decoded.RawEnd[i + 1]);
                        haveNext = true;
                    }
                    else if (ReadDecodedScalar(hFile, decoded.RawEnd[i], nextScalar, fatalErr) && !fatalErr &&
                             nextScalar.CellCount() > 0)
                        haveNext = true;
                    if (fatalErr)
                        return FALSE;
                    if (haveNext && nextScalar.Scalars[0] == L'\n')
                    {
                        lineEnd = decoded.RawStart[i];
                        nextLineBegin = nextScalar.RawEnd[0];
                        return TRUE;
                    }
                }
                if (Configuration.EOL_CR)
                {
                    lineEnd = decoded.RawStart[i];
                    nextLineBegin = decoded.RawEnd[i];
                    return TRUE;
                }
            }
            else if (scalar == L'\n')
            {
                if (Configuration.EOL_LF)
                {
                    lineEnd = decoded.RawStart[i];
                    nextLineBegin = decoded.RawEnd[i];
                    return TRUE;
                }
            }
            else if (scalar == 0 && Configuration.EOL_NULL)
            {
                lineEnd = decoded.RawStart[i];
                nextLineBegin = decoded.RawEnd[i];
                return TRUE;
            }
        }
        if (maxSeek >= FileSize)
        {
            lineEnd = FileSize;
            nextLineBegin = FileSize;
            return TRUE;
        }
        nextLineBegin = -1;
        return FALSE;
    }
    if (seek > 0) // not the start of the file
    {
        len = Prepare(hFile, seek - 1, 1, fatalErr);
        if (fatalErr)
            return FALSE;
        if (len == 1 && *(Buffer + (seek - Seek - 1)) == '\r')
            cr = seek - 1;
    }
    lineEnd = seek;
    nextLineBegin = -1;
    while (lineEnd <= maxSeek)
    {
        len = Prepare(hFile, lineEnd, APROX_LINE_LEN, fatalErr);
        if (fatalErr)
            break;
        if (len == 0)
        {
            nextLineBegin = lineEnd; // end of file
            break;
        }
        s = Buffer + (lineEnd - Seek);
        end = s + len;
        while (s < end)
        {
            if (*s <= '\r')
            {
                if (*s == '\r')
                {
                    if (Configuration.EOL_CR)
                        break;
                    cr = (s - Buffer) + Seek;
                }
                else
                {
                    if (*s == '\n')
                    {
                        if (cr + 1 == (s - Buffer) + Seek &&
                            Configuration.EOL_CRLF)
                        {
                            s--; // because of this, the '\r\n' condition below (*s might not be valid)
                            break;
                        }
                        if (Configuration.EOL_LF)
                            break;
                    }
                    else
                    {
                        if (*s == 0 && Configuration.EOL_NULL)
                            break;
                    }
                }
            }
            s++;
        }
        if (s < end) // EOL found
        {
            if (cr == (s - Buffer) + Seek) // '\r\n' already detected
            {
                lineEnd = (s - Buffer) + Seek;
                if (lineEnd > maxSeek)
                    break;
                nextLineBegin = lineEnd + 2;
            }
            else
            {
                lineEnd = (s - Buffer) + Seek;
                if (lineEnd > maxSeek)
                    break;
                nextLineBegin = lineEnd + 1;
                if (*s == '\r' && Configuration.EOL_CRLF) // test for '\r\n'
                {
                    len = Prepare(hFile, lineEnd, 2, fatalErr);
                    if (fatalErr)
                        break;
                    if (len == 2 && *(Buffer + (lineEnd - Seek + 1)) == '\n')
                        nextLineBegin++;
                }
            }
            break; // end of search
        }
        lineEnd += len;
    }
    return !fatalErr && nextLineBegin != -1;
}

BOOL CViewerWindow::FindPreviousEOL(HANDLE* hFile, __int64 seek, __int64 minSeek, __int64& lineBegin,
                                    __int64& previousLineEnd, BOOL allowWrap, BOOL takeLineBegin,
                                    BOOL& fatalErr, int* lines, __int64* firstLineEndOff,
                                    __int64* firstLineCharLen, BOOL addLineIfSeekIsWrap)
{
    SLOW_CALL_STACK_MESSAGE6("CViewerWindow::FindPreviousEOL(%g, %g, , , %d, %d, , , , , %d)",
                             (double)seek, (double)minSeek, allowWrap, takeLineBegin, addLineIfSeekIsWrap);

    if (firstLineEndOff != NULL)
        *firstLineEndOff = -1;
    if (firstLineCharLen != NULL)
        *firstLineCharLen = -1;
    if (HasDecodedTextMode())
    {
        return FindPreviousDecodedEOL(hFile, seek, minSeek, lineBegin, previousLineEnd, allowWrap,
                                      takeLineBegin, fatalErr, lines, firstLineEndOff,
                                      firstLineCharLen, addLineIfSeekIsWrap);
    }
    BOOL collectTabs = allowWrap && WrapText || firstLineCharLen != NULL;
    unsigned char *s, *end;
    fatalErr = FALSE;
    __int64 lf = -2; // offset of the last '\n'
    __int64 len;
    if (seek < FileSize) // not the end of the file
    {
        len = Prepare(NULL, seek, 1, fatalErr);
        if (fatalErr)
            return FALSE;
        if (len == 1 && *(Buffer + (seek - Seek)) == '\n')
            lf = seek;
    }

    TDirectArray<__int64> tabs(1000, 500); // positions of tabs in the line (assumption: there will not be many ...)
    lineBegin = seek;
    previousLineEnd = -1;
    while (lineBegin >= minSeek)
    {
        if (!FindingSoDonotSwitchToHex && CanSwitchToHex && minSeek == 0 && !ForceTextMode &&
            seek - lineBegin > TEXT_MAX_LINE_LEN)
        {
            if (!CanSwitchQuietlyToHex)
                CanSwitchToHex = FALSE;
            if (CanSwitchQuietlyToHex ||
                SalMessageBoxViewerPaintBlocked(HWindow, LoadStr(IDS_VIEWER_BINFILE), LoadStr(IDS_VIEWERTITLE),
                                                MB_YESNO | MB_ICONQUESTION) == IDYES)
            {
                CanSwitchQuietlyToHex = FALSE;
                ExitTextMode = TRUE;
                PostMessage(HWindow, WM_COMMAND, CM_TO_HEX, 0);
                return FALSE;
            }
            else
                ForceTextMode = TRUE;
        }

        len = min(APROX_LINE_LEN, lineBegin);
        len = Prepare(NULL, lineBegin - len, len, fatalErr);
        if (fatalErr)
            break;
        if (len == 0)
        {
            previousLineEnd = lineBegin = 0; // start of the file
            break;
        }
        s = Buffer + (lineBegin - Seek - 1);
        end = s - len;
        while (s > end)
        {
            if (*s <= '\r')
            {
                if (*s == '\n')
                {
                    if (Configuration.EOL_LF)
                        break;
                    lf = (s - Buffer) + Seek;
                }
                else
                {
                    if (*s == '\r')
                    {
                        if (lf - 1 == (s - Buffer) + Seek &&
                            Configuration.EOL_CRLF)
                        {
                            s++; // because of this, the '\r\n' condition below (*s might not be valid)
                            break;
                        }
                        if (Configuration.EOL_CR)
                            break;
                    }
                    else
                    {
                        if (*s == 0 && Configuration.EOL_NULL)
                            break;
                        else
                        {
                            if (collectTabs && *s == '\t')
                                tabs.Add((s - Buffer) + Seek);
                        }
                    }
                }
            }
            s--;
        }
        if (s > end) // EOL found
        {
            if (lf == (s - Buffer) + Seek) // '\r\n' already detected
            {
                lineBegin = (s - Buffer) + Seek + 1;
                if (lineBegin < minSeek)
                    break;
                previousLineEnd = lineBegin - 2;
            }
            else
            {
                lineBegin = (s - Buffer) + Seek + 1;
                if (lineBegin < minSeek)
                    break;
                previousLineEnd = lineBegin - 1;
                if (*s == '\n' && Configuration.EOL_CRLF) // test for '\r\n'
                {
                    len = min(lineBegin, 2);
                    len = Prepare(NULL, lineBegin - len, len, fatalErr);
                    if (fatalErr)
                        break;
                    if (len == 2 && *(Buffer + (lineBegin - len - Seek)) == '\r')
                        previousLineEnd--;
                }
            }
            break; // end of search
        }
        lineBegin -= len;
    }

    // do not treat the start of the file as the end of the previous line (which is a bit nonsensical,
    // yet previousLineEnd pretends it is); NOTE: any line wrapping is handled later in the code
    if (lineBegin > 0 && firstLineEndOff != NULL)
        *firstLineEndOff = previousLineEnd;

    if (!fatalErr && allowWrap && WrapText && Width > 0 && Height > 0) // wrap mode
    {
        int columns = (Width - BORDER_WIDTH) / CharWidth; // window width in characters
        __int64 lineLen = seek - lineBegin;               // line length in bytes
        int tabsCount = tabs.Count;
        __int64 originalLineBegin = lineBegin;
        while (1)
        {
            __int64 tabAdd = 0; // how many spaces the tabs add
            while (tabsCount > 0 && tabs[tabsCount - 1] + tabAdd < lineBegin + columns)
            {
                int tab = (int)(Configuration.TabSize - ((tabs[tabsCount - 1] + tabAdd - lineBegin) % Configuration.TabSize));
                if (tabs[tabsCount - 1] + tabAdd + tab > lineBegin + columns)
                {
                    tab = (int)(lineBegin + columns - tabs[tabsCount - 1] - tabAdd);
                }
                tabAdd += tab - 1;
                tabsCount--;
            }
            if ((takeLineBegin && lineBegin + columns - tabAdd > seek) || // treat "seek" as the offset of the character in the line (at line boundaries it acts as the start of the line)
                (!takeLineBegin && lineBegin + columns - tabAdd >= seek)) // treat "seek" as the offset of the end of the line (at line boundaries it acts as the end of the line)
            {
                if (takeLineBegin && addLineIfSeekIsWrap && originalLineBegin < lineBegin && lineBegin == seek)
                {
                    // the start of this wrapped line is also the end of the previous wrapped line, 'addLineIfSeekIsWrap' is
                    // TRUE if 'seek' should be considered the end of the previous one (means skipping one additional "EOL")
                    if (lines != NULL)
                        (*lines)++;
                    addLineIfSeekIsWrap = FALSE; // we can do it only once
                }
                if (!takeLineBegin && firstLineCharLen != NULL) // "seek" is the end of the line, calculate its length
                {
                    *firstLineCharLen = seek - lineBegin + tabAdd;
                    firstLineCharLen = NULL; // we have what we wanted, no further adjustments (that would involve lengths of previous lines)
                }
                if (firstLineEndOff != NULL)
                {
                    if (originalLineBegin < lineBegin) // wrapped line
                        *firstLineEndOff = lineBegin;  // the start of this wrapped line is also the end of the previous wrapped line
                    firstLineEndOff = NULL;            // we have what we wanted, no further adjustments (could potentially concern ends of previous lines up to the count of "lines")
                }

                if (originalLineBegin < lineBegin) // wrapped line
                {
                    if (lines != NULL && *lines > 0)
                    { // if we need to look for the start of more lines, do it while we are here (so the loaded data is used)
                        (*lines)--;
                        takeLineBegin = FALSE; // from now on treat "seek" as the offset of the end of the line
                        seek = lineBegin;
                        lineBegin = originalLineBegin;
                        tabsCount = tabs.Count;
                        continue;
                    }
                    previousLineEnd = lineBegin;
                }
                break;
            }
            lineBegin += columns - tabAdd; // adjust the offset
        }
    }
    else
    {
        if (!fatalErr && !takeLineBegin && firstLineCharLen != NULL)
        {
            __int64 tabAdd = 0; // how many spaces the tabs add
            int tabsCount = tabs.Count;
            while (tabsCount-- > 0)
            {
                int tab = (int)(Configuration.TabSize - ((tabs[tabsCount] + tabAdd - lineBegin) % Configuration.TabSize));
                tabAdd += tab - 1;
            }
            *firstLineCharLen = seek - lineBegin + tabAdd; // line length in bytes + the extra from tabs
        }
    }
    return !fatalErr && previousLineEnd != -1;
}

BOOL CViewerWindow::FindPreviousDecodedEOL(HANDLE* hFile, __int64 seek, __int64 minSeek, __int64& lineBegin,
                                           __int64& previousLineEnd, BOOL allowWrap, BOOL takeLineBegin,
                                           BOOL& fatalErr, int* lines, __int64* firstLineEndOff,
                                           __int64* firstLineCharLen, BOOL addLineIfSeekIsWrap)
{
    // Find the logical line by scanning backwards from seek in APROX_LINE_LEN
    // chunks (not one Prepare() per scalar — that made every line-up at EOF
    // crawl on large UTF-8 files).  Then, only when wrap is on, correct the
    // start within that one logical line.  Never replay wraps from
    // TextContentOffset (#746).
    fatalErr = FALSE;
    if (firstLineEndOff != NULL)
        *firstLineEndOff = -1;
    if (firstLineCharLen != NULL)
        *firstLineCharLen = -1;

    minSeek = max(minSeek, TextContentOffset);
    seek = max(min(seek, FileSize), minSeek);
    lineBegin = minSeek;
    previousLineEnd = minSeek;
    if (seek <= minSeek)
    {
        if (firstLineCharLen != NULL)
            *firstLineCharLen = 0;
        return TRUE;
    }

    struct DecodedEol
    {
        __int64 LineEnd;
        __int64 NextLineBegin;
    };

    auto alignChunkStart = [&](__int64 chunkStart) -> __int64
    {
        chunkStart = max(chunkStart, minSeek);
        chunkStart = Salamander::Unicode::AlignToCodeUnit(TextEncoding, chunkStart, TextContentOffset);
        if (TextEncoding == Salamander::Unicode::BomEncoding::Utf8 && chunkStart > minSeek)
        {
            // Back up to a UTF-8 lead byte so DecodeBytes does not see a torn sequence.
            while (chunkStart > minSeek)
            {
                __int64 len = Prepare(hFile, chunkStart, 1, fatalErr);
                if (fatalErr || len != 1)
                    return chunkStart;
                if ((*(Buffer + (chunkStart - Seek)) & 0xC0) != 0x80)
                    break;
                chunkStart--;
            }
        }
        return chunkStart;
    };

    auto findPreviousEol = [&](__int64 limit, DecodedEol& eol) -> BOOL
    {
        __int64 cursor = limit;
        while (cursor > minSeek)
        {
            __int64 want = min((__int64)APROX_LINE_LEN, cursor - minSeek);
            __int64 chunkStart = alignChunkStart(cursor - want);
            if (fatalErr)
                return FALSE;
            if (chunkStart >= cursor)
            {
                if (cursor <= minSeek + 1)
                    break;
                chunkStart = alignChunkStart(cursor - 1);
                if (fatalErr || chunkStart >= cursor)
                    break;
            }

            // UTF-8 represents every supported EOL with its ASCII byte. Skip
            // stretches without one before allocating decoded runs and offsets.
            if (TextEncoding == Salamander::Unicode::BomEncoding::Utf8)
            {
                __int64 len = Prepare(hFile, chunkStart, cursor - chunkStart, fatalErr);
                if (fatalErr)
                    return FALSE;
                if (len == cursor - chunkStart)
                {
                    const BYTE* bytes = Buffer + (chunkStart - Seek);
                    if (std::none_of(bytes, bytes + len, [](BYTE ch) { return ch == '\r' || ch == '\n' || ch == 0; }))
                    {
                        cursor = chunkStart;
                        continue;
                    }
                }
            }

            Salamander::Unicode::DecodedRun decoded;
            if (!DecodeTextRange(hFile, chunkStart, cursor, decoded, fatalErr, TRUE))
                return FALSE;
            if (fatalErr)
                return FALSE;

            for (std::size_t i = decoded.CellCount(); i-- > 0;)
            {
                if (decoded.RawStart[i] >= limit)
                    continue;

                std::uint32_t ch = decoded.Scalars[i];
                if (ch == L'\n')
                {
                    if (Configuration.EOL_CRLF)
                    {
                        if (i > 0 && decoded.Scalars[i - 1] == L'\r' &&
                            decoded.RawEnd[i - 1] == decoded.RawStart[i])
                        {
                            eol.LineEnd = decoded.RawStart[i - 1];
                            eol.NextLineBegin = decoded.RawEnd[i];
                            return TRUE;
                        }
                        // CR may sit in the previous chunk; check one scalar before.
                        if (i == 0 && decoded.RawStart[i] > minSeek)
                        {
                            Salamander::Unicode::DecodedRun prevScalar;
                            __int64 prevPos = alignChunkStart(decoded.RawStart[i] - 1);
                            if (fatalErr)
                                return FALSE;
                            if (prevPos >= minSeek &&
                                ReadDecodedScalar(hFile, prevPos, prevScalar, fatalErr) && !fatalErr &&
                                prevScalar.CellCount() > 0 && prevScalar.Scalars[0] == L'\r' &&
                                prevScalar.RawEnd[0] == decoded.RawStart[i])
                            {
                                eol.LineEnd = prevScalar.RawStart[0];
                                eol.NextLineBegin = decoded.RawEnd[i];
                                return TRUE;
                            }
                            if (fatalErr)
                                return FALSE;
                        }
                    }
                    if (Configuration.EOL_LF)
                    {
                        eol.LineEnd = decoded.RawStart[i];
                        eol.NextLineBegin = decoded.RawEnd[i];
                        return TRUE;
                    }
                }
                else if (ch == L'\r')
                {
                    if (Configuration.EOL_CRLF)
                    {
                        if (i + 1 < decoded.CellCount() && decoded.Scalars[i + 1] == L'\n' &&
                            decoded.RawStart[i + 1] == decoded.RawEnd[i] &&
                            decoded.RawEnd[i + 1] <= limit)
                        {
                            eol.LineEnd = decoded.RawStart[i];
                            eol.NextLineBegin = decoded.RawEnd[i + 1];
                            return TRUE;
                        }
                        if (i + 1 >= decoded.CellCount() && decoded.RawEnd[i] < limit)
                        {
                            Salamander::Unicode::DecodedRun nextScalar;
                            if (ReadDecodedScalar(hFile, decoded.RawEnd[i], nextScalar, fatalErr) && !fatalErr &&
                                nextScalar.CellCount() > 0 && nextScalar.Scalars[0] == L'\n' &&
                                nextScalar.RawStart[0] == decoded.RawEnd[i] &&
                                nextScalar.RawEnd[0] <= limit)
                            {
                                eol.LineEnd = decoded.RawStart[i];
                                eol.NextLineBegin = nextScalar.RawEnd[0];
                                return TRUE;
                            }
                            if (fatalErr)
                                return FALSE;
                        }
                    }
                    if (Configuration.EOL_CR)
                    {
                        eol.LineEnd = decoded.RawStart[i];
                        eol.NextLineBegin = decoded.RawEnd[i];
                        return TRUE;
                    }
                }
                else if (ch == 0 && Configuration.EOL_NULL)
                {
                    eol.LineEnd = decoded.RawStart[i];
                    eol.NextLineBegin = decoded.RawEnd[i];
                    return TRUE;
                }
            }

            if (chunkStart <= minSeek)
                break;
            cursor = chunkStart;
        }
        return FALSE;
    };

    DecodedEol currentEol = {minSeek, minSeek};
    if (findPreviousEol(seek, currentEol))
    {
        lineBegin = currentEol.NextLineBegin;
        previousLineEnd = currentEol.LineEnd;
    }
    else if (fatalErr)
        return FALSE;
    else
    {
        lineBegin = minSeek;
        previousLineEnd = minSeek;
    }

    // Wrap adjustment below may still refine firstLineEndOff for wrapped rows.
    if (firstLineEndOff != NULL)
        *firstLineEndOff = lineBegin > minSeek ? previousLineEnd : lineBegin;

    __int64 originalLineBegin = lineBegin;
    if (allowWrap && WrapText && Width > 0 && Height > 0)
    {
        // Build (or reuse) visual-row starts for this logical line once.  Line-up
        // through a long wrapped row used to re-walk from originalLineBegin on
        // every ZeroLineSize() call, which was O(wraps^2) while scrolling up.
        if (!BuildDecodedWrapRowStarts(hFile, originalLineBegin, fatalErr))
            return FALSE;
        const auto& visualStarts = DecodedWrapRowStarts;

        // Index of the visual row that contains / ends at seek.
        auto following = takeLineBegin ? std::upper_bound(visualStarts.begin(), visualStarts.end(), seek) :
                                         std::lower_bound(visualStarts.begin(), visualStarts.end(), seek);
        size_t rowAtSeek = following == visualStarts.begin() ? 0 : (size_t)(following - visualStarts.begin() - 1);

        // firstLineEndOff for the row at the original seek: when that row is a
        // wrap continuation, its start is the end of the previous visual row
        // (the row FindSeekBefore returns after stepping back once).
        if (firstLineEndOff != NULL && rowAtSeek > 0)
            *firstLineEndOff = visualStarts[rowAtSeek];

        if (takeLineBegin && addLineIfSeekIsWrap && rowAtSeek > 0 && visualStarts[rowAtSeek] == seek)
        {
            if (lines != NULL)
                (*lines)++;
            addLineIfSeekIsWrap = FALSE;
        }

        size_t index = rowAtSeek;
        while (lines != NULL && *lines > 0 && index > 0)
        {
            (*lines)--;
            index--;
            takeLineBegin = FALSE;
        }

        lineBegin = visualStarts[index];
        if (originalLineBegin < lineBegin)
            previousLineEnd = lineBegin;

        if (!takeLineBegin && firstLineCharLen != NULL)
        {
            __int64 countEnd = (index + 1 < visualStarts.size()) ? visualStarts[index + 1] : max(lineBegin, min(seek, FileSize));
            Salamander::Unicode::DecodedRun visual;
            if (countEnd > lineBegin)
            {
                if (!DecodeTextRange(hFile, lineBegin, countEnd, visual, fatalErr))
                    return FALSE;
                if (fatalErr)
                    return FALSE;
            }
            *firstLineCharLen = (__int64)Salamander::Unicode::BuildTextElementMap(visual).Count();
            firstLineCharLen = NULL;
        }
    }

    if (firstLineCharLen != NULL)
    {
        __int64 countEnd = max(lineBegin, min(seek, currentEol.LineEnd >= lineBegin ? currentEol.LineEnd : seek));
        Salamander::Unicode::DecodedRun visual;
        if (countEnd > lineBegin)
        {
            if (!DecodeTextRange(hFile, lineBegin, countEnd, visual, fatalErr))
                return FALSE;
            if (fatalErr)
                return FALSE;
        }
        *firstLineCharLen = (__int64)Salamander::Unicode::BuildTextElementMap(visual).Count();
    }
    return TRUE;
}

__int64
CViewerWindow::FindSeekBefore(__int64 seek, int lines, BOOL& fatalErr, __int64* firstLineEndOff,
                              __int64* firstLineCharLen, BOOL addLineIfSeekIsWrap) // text display
{
    CALL_STACK_MESSAGE3("CViewerWindow::FindSeekBefore(%g, %d, , ,)", (double)seek, lines);
    fatalErr = FALSE;
    if (firstLineEndOff != NULL)
        *firstLineEndOff = -1;
    if (firstLineCharLen != NULL)
        *firstLineCharLen = -1;
    __int64 beg = seek, prevEnd;
    __int64 minSeek = TextStartOffset();
    if (seek < minSeek)
        seek = minSeek;
    BOOL first = TRUE; // the positions at the start and end of the line coincide; at a wrapped line end
                       // the first seek must take the position at the start, the others at the end
    while (lines--)
    {
        FindPreviousEOL(NULL, seek, minSeek, beg, prevEnd, TRUE, first, fatalErr, &lines, first ? firstLineEndOff : NULL,
                        firstLineCharLen != NULL && *firstLineCharLen == -1 ? firstLineCharLen : NULL,
                        first ? addLineIfSeekIsWrap : FALSE);
        if (fatalErr || ExitTextMode)
            return 0;
        seek = prevEnd;
        first = FALSE;
    }
    return beg;
}

void CViewerWindow::ReleaseDecodedWrapRowStarts()
{
    DecodedWrapCacheLineBegin = -1;
    DecodedWrapRowStarts.clear();
    DecodedWrapRowStarts.shrink_to_fit();
}

BOOL CViewerWindow::BuildDecodedWrapRowStarts(HANDLE* hFile, __int64 logicalBegin, BOOL& fatalErr)
{
    fatalErr = FALSE;
    if (ExitTextMode)
        return FALSE;
    if (DecodedWrapCacheLineBegin == logicalBegin)
        return TRUE;

    DecodedWrapCacheLineBegin = -1;
    DecodedWrapRowStarts.clear();
    try
    {
        DecodedWrapRowStarts.push_back(logicalBegin);
        int columns = max(1, (Width - GetTextLeft()) / CharWidth);
        __int64 rowStart = logicalBegin;
        while (rowStart < FileSize)
        {
            if (TextEncoding == Salamander::Unicode::BomEncoding::Utf8)
            {
                if (Prepare(hFile, rowStart, 1, fatalErr) <= 0 || fatalErr)
                    return FALSE;
                const BYTE* bytes = Buffer + (rowStart - Seek);
                Salamander::Unicode::AppendPlainUtf8WrapRows(bytes, (size_t)((Buffer + Loaded) - bytes),
                                                            columns, DecodedWrapRowStarts);
                rowStart = DecodedWrapRowStarts.back();
            }

            Salamander::Unicode::DecodedRun row;
            __int64 rowEnd = rowStart;
            __int64 nextRow = rowStart;
            BOOL eol = FALSE;
            BOOL wrapped = FALSE;
            int eolBytes = 0;
            if (!ReadDecodedTextLine(hFile, rowStart, columns, row, rowEnd, nextRow, eol, wrapped, eolBytes, fatalErr) ||
                fatalErr || ExitTextMode)
                return FALSE;
            if (!wrapped || nextRow <= rowStart || nextRow >= FileSize)
                break;
            rowStart = nextRow;
            DecodedWrapRowStarts.push_back(rowStart);
        }
        DecodedWrapCacheLineBegin = logicalBegin;
        return TRUE;
    }
    catch (const std::bad_alloc&)
    {
        // Continue in hex when the next block of rows cannot be allocated.
    }
    catch (const std::length_error&)
    {
        // The container can also reach max_size() before the allocator runs.
    }
    ReleaseDecodedWrapRowStarts();
    CanSwitchQuietlyToHex = FALSE;
    ExitTextMode = TRUE;
    ReleaseMouseDrag();
    PostMessage(HWindow, WM_COMMAND, CM_TO_HEX, 0);
    return FALSE;
}

__int64
CViewerWindow::ZeroLineSize(BOOL& fatalErr, __int64* firstLineEndOff, __int64* firstLineCharLen)
{
    CALL_STACK_MESSAGE1("CViewerWindow::ZeroLineSize()");
    fatalErr = FALSE;
    if (firstLineEndOff != NULL)
        *firstLineEndOff = -1;
    if (firstLineCharLen != NULL)
        *firstLineCharLen = -1;
    switch (Type)
    {
    case vtHex:
        return 16; // NOTE: 'firstLineEndOff' and 'firstLineCharLen' are not computed for Hex mode because it is not used yet
    case vtText:
    {
        // Scroll-down leaves PrevLineSizeCache so the matching line-up is O(1),
        // the same way FirstLineSize makes scroll-down free after Paint().
        const BOOL needExtras = firstLineEndOff != NULL || firstLineCharLen != NULL;
        if (!needExtras && PrevLineSizeCacheSeekY == SeekY && PrevLineSizeCache > 0)
            return PrevLineSizeCache;

        // After one sequential scan, further line-ups are a binary search (and
        // a wrap-row cache hit).  FindSeekBefore stays the fallback for legacy
        // wrap, selection extras, or an unavailable index.
        if (!needExtras && SeekY > TextStartOffset() &&
            !(WrapText && !HasDecodedTextMode()) &&
            EnsureLogicalLineIndex(fatalErr))
        {
            if (fatalErr || ExitTextMode)
                return 0;

            int idx = FindLogicalLineIndexForOffset(SeekY);
            if (idx >= 0 && LogicalLineStarts[idx] >= 0)
            {
                __int64 logicalBegin = LogicalLineStarts[idx];
                __int64 prevSeek = -1;

                if (WrapText && Width > 0 && Height > 0 && HasDecodedTextMode())
                {
                    if (!BuildDecodedWrapRowStarts(NULL, logicalBegin, fatalErr))
                    {
                        if (fatalErr || ExitTextMode)
                            return 0;
                    }
                    else
                    {
                        auto row = std::lower_bound(DecodedWrapRowStarts.begin(), DecodedWrapRowStarts.end(), SeekY);
                        if (row != DecodedWrapRowStarts.end() && *row == SeekY && row != DecodedWrapRowStarts.begin())
                            prevSeek = *(row - 1);
                        else if (SeekY == logicalBegin && idx > 0)
                        {
                            __int64 prevLogical = LogicalLineStarts[idx - 1];
                            if (!BuildDecodedWrapRowStarts(NULL, prevLogical, fatalErr))
                            {
                                if (fatalErr || ExitTextMode)
                                    return 0;
                                prevSeek = prevLogical;
                            }
                            else
                                prevSeek = DecodedWrapRowStarts.back();
                        }
                    }
                }
                else if (idx > 0 && logicalBegin == SeekY)
                    prevSeek = LogicalLineStarts[idx - 1];

                if (prevSeek >= 0 && prevSeek < SeekY)
                {
                    __int64 size = SeekY - prevSeek;
                    PrevLineSizeCache = size;
                    PrevLineSizeCacheSeekY = SeekY;
                    return size;
                }
            }
        }
        if (fatalErr || ExitTextMode)
            return 0;

        __int64 offset = FindSeekBefore(SeekY, 2, fatalErr, firstLineEndOff, firstLineCharLen);
        if (fatalErr || ExitTextMode)
            return 0;
        __int64 size = SeekY - offset;
        if (size > 0)
        {
            PrevLineSizeCache = size;
            PrevLineSizeCacheSeekY = SeekY;
        }
        return size;
    }
    }
    return 0;
}

__int64
CViewerWindow::FindBegin(__int64 seek, BOOL& fatalErr)
{
    CALL_STACK_MESSAGE2("CViewerWindow::FindBegin(%g,)", (double)seek);
    fatalErr = FALSE;
    switch (Type)
    {
    case vtHex:
        return seek - (seek % 16);
    case vtText:
        if (seek < TextStartOffset())
            return TextStartOffset();
        return FindSeekBefore(seek, 1, fatalErr);
    }
    return 0;
}

void CViewerWindow::ChangeType(CViewType type)
{
    CALL_STACK_MESSAGE2("CViewerWindow::ChangeType(%d)", type);
    __int64 startSel = StartSelection;
    __int64 endSel = EndSelection;
    SetToolTipOffset(-1);
    Type = type;
    __int64 oldSeekY = SeekY;
    BOOL fatalErr;
    FileChanged(NULL, FALSE, fatalErr, FALSE);
    if (!fatalErr && !ExitTextMode)
        FindNewSeekY(oldSeekY, fatalErr);
    if (fatalErr)
        FatalFileErrorOccured();
    if (fatalErr || ExitTextMode)
        return;
    if (startSel >= 0 && startSel < FileSize && // there was a valid selection
        endSel >= 0 && endSel < FileSize)
    {
        StartSelection = startSel; // restore the selection (helpful for orientation when switching modes)
        EndSelection = endSel;
    }
    InvalidateRect(HWindow, NULL, FALSE);
    UpdateWindow(HWindow); // so ViewSize is calculated for the next PageDown
}

BOOL CViewerWindow::GetOffsetOrXAbs(__int64 x, __int64* offset, __int64* offsetX, __int64 lineBegOff,
                                    __int64 lineCharLen, __int64 lineEndOff, BOOL& fatalErr, BOOL* onHexNum,
                                    BOOL getXFromOffset, __int64 findOffset, __int64* foundX)
{
    if (offset != NULL)
        *offset = -1;
    if (offsetX != NULL)
        *offsetX = x;
    fatalErr = FALSE;
    if (onHexNum != NULL)
        *onHexNum = FALSE;
    if (foundX != NULL)
        *foundX = -1;
    switch (Type)
    {
    case vtText:
    {
        if (lineBegOff > lineEndOff ||
            getXFromOffset && (findOffset < lineBegOff || findOffset > lineEndOff))
        {
            TRACE_C("Unexpected in CViewerWindow::GetOffsetOrXAbs().");
        }
        if (HasDecodedTextMode())
        {
            Salamander::Unicode::DecodedRun visual;
            if (!DecodeTextRange(NULL, lineBegOff, lineEndOff, visual, fatalErr))
                return FALSE;
            if (fatalErr)
                return FALSE;

            Salamander::Unicode::DecodedRun expanded;
            for (std::size_t i = 0; i < visual.CellCount(); ++i)
            {
                if (visual.Scalars[i] == L'\t')
                {
                    std::size_t column = Salamander::Unicode::BuildTextElementMap(expanded).Count();
                    int tab = (int)(Configuration.TabSize - (column % Configuration.TabSize));
                    if (tab <= 0)
                        tab = 1;
                    while (tab-- > 0)
                        expanded.AppendCell(L' ', visual.RawStart[i], visual.RawEnd[i]);
                }
                else
                    expanded.AppendCell(visual.Scalars[i], visual.RawStart[i], visual.RawEnd[i]);
            }

            Salamander::Unicode::TextElementMap elements = Salamander::Unicode::BuildTextElementMap(expanded);
            lineCharLen = (__int64)elements.Count();
            if (getXFromOffset ? findOffset == lineEndOff : x >= lineCharLen)
            {
                if (foundX != NULL)
                    *foundX = lineCharLen;
                if (offset != NULL)
                    *offset = lineEndOff;
                if (offsetX != NULL)
                    *offsetX = lineCharLen;
                return TRUE;
            }
            if (getXFromOffset ? findOffset == lineBegOff : x <= 0)
            {
                if (foundX != NULL)
                    *foundX = 0;
                if (offset != NULL)
                    *offset = lineBegOff;
                if (offsetX != NULL)
                    *offsetX = 0;
                return TRUE;
            }

            for (std::size_t i = 0; i < elements.Count(); ++i)
            {
                std::size_t first = elements.CellStart(i);
                std::size_t last = elements.CellEnd(i) - 1;
                if (getXFromOffset)
                {
                    if (findOffset <= expanded.RawStart[first])
                    {
                        if (foundX != NULL)
                            *foundX = (__int64)i;
                        return TRUE;
                    }
                    if (findOffset <= expanded.RawEnd[last])
                    {
                        if (foundX != NULL)
                            *foundX = (__int64)i + 1;
                        return TRUE;
                    }
                }
                else if (x <= (__int64)i + 1)
                {
                    if (offset != NULL)
                    {
                        if (expanded.RawEnd[last] - expanded.RawStart[first] > 1)
                            *offset = x > (__int64)i ? expanded.RawEnd[last] : expanded.RawStart[first];
                        else
                            *offset = expanded.RawEnd[last];
                    }
                    if (offsetX != NULL)
                        *offsetX = (__int64)i + 1;
                    return TRUE;
                }
            }
            if (foundX != NULL)
                *foundX = lineCharLen;
            if (offset != NULL)
                *offset = lineEndOff;
            if (offsetX != NULL)
                *offsetX = lineCharLen;
            return TRUE;
        }
        if (getXFromOffset ? findOffset == lineEndOff : x >= lineCharLen)
        {
            if (foundX != NULL)
                *foundX = lineCharLen;
            if (offset != NULL)
                *offset = lineEndOff;
            if (offsetX != NULL)
                *offsetX = lineCharLen;
            return TRUE;
        }
        if (getXFromOffset ? findOffset == lineBegOff : x <= 0)
        {
            if (foundX != NULL)
                *foundX = 0;
            if (offset != NULL)
                *offset = lineBegOff;
            if (offsetX != NULL)
                *offsetX = 0;
            return TRUE;
        }
        __int64 off = lineBegOff, lineLen = 0;
        while (1)
        {
            __int64 readLen = APROX_LINE_LEN;
            if (off + readLen > lineEndOff)
                readLen = lineEndOff - off;
            __int64 len = Prepare(NULL, off, readLen, fatalErr);
            if (fatalErr)
                return FALSE;
            if (len > 0)
            {
                char* s = (char*)(Buffer + (off - Seek));
                while (len--)
                {
                    if (*s == '\t')
                    {
                        int tab = (int)(Configuration.TabSize - (lineLen % Configuration.TabSize));
                        if (!getXFromOffset && x >= lineLen && x <= lineLen + tab)
                        {
                            if (offset != NULL)
                                *offset = off + (x > lineLen + tab / 2 ? 1 : 0);
                            if (offsetX != NULL)
                                *offsetX = lineLen + (x > lineLen + tab / 2 ? tab : 0);
                            return TRUE;
                        }
                        lineLen += tab;
                    }
                    else
                        lineLen++;
                    s++;
                    off++;
                    if (getXFromOffset ? findOffset == off : x == lineLen)
                    {
                        if (foundX != NULL)
                            *foundX = lineLen;
                        if (offset != NULL)
                            *offset = off;
                        if (offsetX != NULL)
                            *offsetX = lineLen;
                        return TRUE;
                    }
                }
            }
            else // the last line is empty; nothing was read
            {
                if (offset != NULL)
                    *offset = lineBegOff;
                if (offsetX != NULL)
                    *offsetX = 0;
                if (foundX != NULL)
                    *foundX = 0;
                return TRUE;
            }
        }
        break; // execution never reaches here
    }

    case vtHex:
    {
        if (getXFromOffset)
            TRACE_C("CViewerWindow::GetOffsetOrXAbs(): Unsupported function!"); // we only support text mode
        __int64 foundOff = -1;
        if (x < 62 - 8 + HexOffsetLength)
        {
            if (onHexNum != NULL)
            {
                *onHexNum = (x > 9 - 8 + HexOffsetLength && x < 61 - 8 + HexOffsetLength) &&
                            ((((x - (9 - 8 + HexOffsetLength)) % 13) % 3) >= 1);
            }
            if (x > 10 - 8 + HexOffsetLength)
            {
                x = ((x - (9 - 8 + HexOffsetLength)) - (x - (9 - 8 + HexOffsetLength)) / 13) / 3;
            }
            else
                x = 0;
            foundOff = lineBegOff + x;
            if (foundOff > FileSize)
                foundOff = FileSize;
        }
        else
        {
            if (onHexNum != NULL)
                *onHexNum = TRUE; // even though it is in the text column, it is directly on the character...
            if (x > 62 + 16 - 8 + HexOffsetLength)
                x = 62 + 16 - 8 + HexOffsetLength;
            foundOff = lineBegOff + (x - (62 - 8 + HexOffsetLength));
            if (foundOff > FileSize)
                foundOff = FileSize;
        }
        if (offset != NULL)
            *offset = foundOff;
        return TRUE;
    }
    }
    return FALSE;
}

BOOL CViewerWindow::GetDecodedDoubleClickSelection(__int64 offset, BOOL wholeLine,
                                                    __int64& selectionStart, __int64& selectionEnd,
                                                    BOOL& fatalErr)
{
    fatalErr = FALSE;
    selectionStart = selectionEnd = offset;

    __int64 lineStart = TextStartOffset();
    GetDocumentLineNumber(offset, &lineStart);
    Salamander::Unicode::DecodedRun line;
    __int64 lineEnd = lineStart;
    __int64 nextLineBegin = lineStart;
    BOOL eol = FALSE;
    BOOL wrapped = FALSE;
    int eolBytes = 0;
    BOOL savedWrapText = WrapText;
    WrapText = FALSE;
    BOOL read = ReadDecodedTextLine(NULL, lineStart, TEXT_MAX_LINE_LEN + 1, line, lineEnd,
                                    nextLineBegin, eol, wrapped, eolBytes, fatalErr);
    WrapText = savedWrapText;
    if (!read || fatalErr)
        return FALSE;

    if (wholeLine)
    {
        selectionStart = lineStart;
        selectionEnd = nextLineBegin;
        return TRUE;
    }

    Salamander::Unicode::TextElementMap elements = Salamander::Unicode::BuildTextElementMap(line);
    std::size_t clicked = elements.Count();
    for (std::size_t element = 0; element < elements.Count(); ++element)
    {
        std::size_t first = elements.CellStart(element);
        std::size_t last = elements.CellEnd(element) - 1;
        if (offset >= line.RawStart[first] && offset < line.RawEnd[last] ||
            offset == line.RawStart[first])
        {
            clicked = element;
            break;
        }
    }
    if (clicked == elements.Count())
        return TRUE;

    auto isWordElement = [&](std::size_t element)
    {
        for (std::size_t cell = elements.CellStart(element); cell < elements.CellEnd(element); ++cell)
        {
            std::uint32_t scalar = line.Scalars[cell];
            if (scalar == L'_' || scalar > 0xFFFF || iswalnum((wchar_t)scalar) != 0)
                return true;
        }
        return false;
    };
    if (!isWordElement(clicked))
        return TRUE;

    std::size_t firstElement = clicked;
    while (firstElement > 0 && isWordElement(firstElement - 1))
        --firstElement;
    std::size_t endElement = clicked + 1;
    while (endElement < elements.Count() && isWordElement(endElement))
        ++endElement;

    selectionStart = line.RawStart[elements.CellStart(firstElement)];
    selectionEnd = line.RawEnd[elements.CellEnd(endElement - 1) - 1];
    return TRUE;
}
BOOL CViewerWindow::GetDecodedOffsetFromPixel(__int64 pixelX, __int64 originCell, __int64* offset, __int64 lineBegOff,
                                              __int64 lineEndOff, BOOL& fatalErr)
{
    if (offset != NULL)
        *offset = lineBegOff;
    fatalErr = FALSE;

    Salamander::Unicode::DecodedRun visual;
    if (!DecodeTextRange(NULL, lineBegOff, lineEndOff, visual, fatalErr))
        return FALSE;
    if (fatalErr)
        return FALSE;
    if (visual.CellCount() == 0)
        return TRUE;

    Salamander::Unicode::DecodedRun expanded;
    for (std::size_t i = 0; i < visual.CellCount(); ++i)
    {
        if (visual.Scalars[i] == L'\t')
        {
            std::size_t column = Salamander::Unicode::BuildTextElementMap(expanded).Count();
            int tab = (int)(Configuration.TabSize - (column % Configuration.TabSize));
            if (tab <= 0)
                tab = 1;
            while (tab-- > 0)
                expanded.AppendCell(L' ', visual.RawStart[i], visual.RawEnd[i]);
        }
        else
            expanded.AppendCell(visual.Scalars[i], visual.RawStart[i], visual.RawEnd[i]);
    }

    Salamander::Unicode::TextElementMap allElements = Salamander::Unicode::BuildTextElementMap(expanded);
    std::size_t firstElement = (std::size_t)min(max((__int64)0, originCell), (__int64)allElements.Count());
    if (firstElement >= allElements.Count())
    {
        if (offset != NULL)
            *offset = lineEndOff;
        return TRUE;
    }

    Salamander::Unicode::DecodedRun shown;
    for (std::size_t cell = allElements.CellStart(firstElement); cell < expanded.CellCount(); ++cell)
        shown.AppendCell(expanded.Scalars[cell], expanded.RawStart[cell], expanded.RawEnd[cell]);
    Salamander::Unicode::TextElementMap shownElements = Salamander::Unicode::BuildTextElementMap(shown);

    HDC dc = HANDLES(GetDC(HWindow));
    if (dc == NULL)
        return FALSE;
    HFONT oldFont = (HFONT)SelectObject(dc, ViewerFont);

    SCRIPT_STRING_ANALYSIS analysis = nullptr;
    int textLength = (int)shown.Text.size();
    int glyphCapacity = textLength + textLength / 2 + 16;
    if (textLength > 0 &&
        SUCCEEDED(ScriptStringAnalyse(dc, shown.Text.data(), textLength, glyphCapacity, -1,
                                      SSA_GLYPHS | SSA_FALLBACK | SSA_LINK | SSA_BREAK, 0, nullptr, nullptr,
                                      nullptr, nullptr, nullptr, &analysis)))
    {
        int character = 0;
        int trailing = 0;
        if (SUCCEEDED(ScriptStringXtoCP(analysis, (int)pixelX, &character, &trailing)))
        {
            if (character < 0)
            {
                if (offset != NULL)
                    *offset = shown.RawStart[0];
            }
            else if (character >= textLength)
            {
                if (offset != NULL)
                    *offset = lineEndOff;
            }
            else
            {
                std::size_t element = 0;
                while (element + 1 < shownElements.Count() &&
                       shown.TextIndexForCellEnd(shownElements.CellEnd(element)) <= (std::size_t)character)
                    element++;
                if (offset != NULL)
                {
                    if (trailing > 0)
                        *offset = shown.RawEnd[shownElements.CellEnd(element) - 1];
                    else
                        *offset = shown.RawStart[shownElements.CellStart(element)];
                }
            }
            ScriptStringFree(&analysis);
            SelectObject(dc, oldFont);
            HANDLES(ReleaseDC(HWindow, dc));
            return TRUE;
        }
        ScriptStringFree(&analysis);
    }

    int previousRight = 0;
    for (std::size_t i = 0; i < shownElements.Count(); ++i)
    {
        std::size_t textEnd = shown.TextIndexForCellEnd(shownElements.CellEnd(i));
        SIZE size = {0, 0};
        int currentRight = previousRight + CharWidth;
        if (textEnd > 0 && GetTextExtentPoint32W(dc, shown.Text.c_str(), (int)textEnd, &size))
            currentRight = size.cx;
        if (pixelX < (__int64)((previousRight + currentRight) / 2))
        {
            if (offset != NULL)
                *offset = shown.RawStart[shownElements.CellStart(i)];
            SelectObject(dc, oldFont);
            HANDLES(ReleaseDC(HWindow, dc));
            return TRUE;
        }
        if (pixelX <= currentRight)
        {
            if (offset != NULL)
                *offset = shown.RawEnd[shownElements.CellEnd(i) - 1];
            SelectObject(dc, oldFont);
            HANDLES(ReleaseDC(HWindow, dc));
            return TRUE;
        }
        previousRight = currentRight;
    }

    if (offset != NULL)
        *offset = lineEndOff;
    SelectObject(dc, oldFont);
    HANDLES(ReleaseDC(HWindow, dc));
    return TRUE;
}

BOOL CViewerWindow::GetOffset(__int64 x, __int64 y, __int64& offset, BOOL& fatalErr,
                              BOOL leftMost, BOOL* onHexNum)
{
    CALL_STACK_MESSAGE4("CViewerWindow::GetOffset(%d, %d, , , %d)", (int)x, (int)y, leftMost);
    fatalErr = FALSE;
    if (onHexNum != NULL)
        *onHexNum = FALSE;
    y -= GetDocumentTop();
    if (x >= 0 && y >= 0 && x < Width && y < Height)
    {
        // The line-number gutter is chrome, not document text.  Coordinates
        // in the gutter must map to the first text column.
        __int64 rawX = x;
        __int64 textPixelX = max((__int64)0, rawX - GetTextLeft());
        if (!leftMost)
            x = (x - GetTextLeft() + CharWidth / 2) / CharWidth;
        else
            x = (x - GetTextLeft()) / CharWidth;
        y = y / CharHeight;
        switch (Type)
        {
        case vtText:
        {
            if (3 * y + 2 < LineOffset.Count)
            {
                if (HasDecodedTextMode())
                {
                    return GetDecodedOffsetFromPixel(textPixelX, OriginX, &offset, LineOffset[(int)(3 * y)],
                                                     LineOffset[(int)(3 * y + 1)], fatalErr);
                }
                return GetOffsetOrXAbs(x + OriginX, &offset, NULL, LineOffset[(int)(3 * y)], LineOffset[(int)(3 * y + 2)],
                                       LineOffset[(int)(3 * y + 1)], fatalErr, onHexNum);
            }
            break;
        }

        case vtHex:
            return GetOffsetOrXAbs(x + OriginX, &offset, NULL, SeekY + y * 16, 0, 0, fatalErr, onHexNum);
        }
    }
    return FALSE;
}

void CViewerWindow::SetScrollBar()
{
    CALL_STACK_MESSAGE1("CViewerWindow::SetScrollBar()");
    if (EnableSetScroll)
    { // vertical scrollbar
        SCROLLINFO si;
        si.cbSize = sizeof(si);
        si.fMask = SIF_ALL;
        GetScrollInfo(VScrollBar, SB_CTL, &si);

        if (CachedVerticalPageSize < 0)
        {
            // HeightChanged() recalculates MaxSeekY from the current viewport
            // height/font metrics before the window is repainted.  ViewSize is
            // refreshed later during Paint(), so using it here after resize or
            // zoom would reuse the previous viewport's page extent and make the
            // scrollbar range too short.  The last valid origin is MaxSeekY, so
            // the missing trailing extent is the byte span from MaxSeekY to EOF.
            CachedVerticalPageSize = max((__int64)1, FileSize - MaxSeekY);
        }
        __int64 max = MaxSeekY + CachedVerticalPageSize;
        ScrollScaleY = ((double)max) / 20000.0;
        if (ScrollScaleY < 0.00001)
            ScrollScaleY = 0.00001; // against "divide by zero"
        int page = (int)(CachedVerticalPageSize / ScrollScaleY + 0.5 + 1);
        if (VScrollWParam == -1 &&
            (max == 0 || si.nMin != 0 || si.nMax != max / ScrollScaleY + 0.5 + 1 ||
            si.nPage != (DWORD)page ||
            si.nPos != SeekY / ScrollScaleY + 0.5)) // if it needs to be set ...
        {
            si.cbSize = sizeof(si);
            si.fMask = SIF_ALL | SIF_DISABLENOSCROLL;
            si.nMin = 0;
            if (max != 0 && MaxSeekY != 0)
            {
                si.nMax = (int)(max / ScrollScaleY + 0.5 + 1);
                si.nPage = page;
                si.nPos = (int)(SeekY / ScrollScaleY + 0.5);
            }
            else
            {
                si.nMax = 0;
                si.nPage = 0;
                si.nPos = 0;
            }
            SetScrollInfo(VScrollBar, SB_CTL, &si, TRUE);
        }

        // horizontal scrollbar
        si.cbSize = sizeof(si);
        si.fMask = SIF_ALL;
        GetScrollInfo(HScrollBar, SB_CTL, &si);

        const int visibleColumns = (Width - GetTextLeft()) / CharWidth;
        if (WrapText)
        {
            OriginX = 0;
            ScrollScaleX = 1.0;
            si.cbSize = sizeof(si);
            si.fMask = SIF_ALL | SIF_DISABLENOSCROLL;
            si.nMin = si.nMax = si.nPage = si.nPos = 0;
            SetScrollInfo(HScrollBar, SB_CTL, &si, TRUE);
            return;
        }
        max = OriginX + visibleColumns;
        // Measuring every line would synchronously read the whole document
        // during the first paint.  Retain the widest rendered line so the
        // range does not shrink after leaving a long line, while the current
        // viewport continues to supply display-cell measurements.
        CachedMaxLineLen = max(CachedMaxLineLen, GetMaxVisibleLineLen());
        __int64 maxLL = CachedMaxLineLen;
        if (max < maxLL)
            max = maxLL;

        ScrollScaleX = ((double)max) / 20000.0;
        if (ScrollScaleX < 0.00001)
            ScrollScaleX = 0.00001; // against "divide by zero"
        page = (int)(visibleColumns / ScrollScaleX + 0.5 + 2);
        if (max == 0 || si.nMin != 0 || si.nMax != max / ScrollScaleX + 0.5 + 1 ||
            si.nPage != (DWORD)page ||
            si.nPos != OriginX / ScrollScaleX + 0.5) // if it needs to be set ...
        {
            si.cbSize = sizeof(si);
            si.fMask = SIF_ALL | SIF_DISABLENOSCROLL;
            si.nMin = 0;
            if (max != 0)
            {
                si.nMax = (int)(max / ScrollScaleX + 0.5 + 1);
                si.nPage = page;
                si.nPos = (int)(OriginX / ScrollScaleX + 0.5);
            }
            else
            {
                si.nMax = 0;
                si.nPage = 0;
                si.nPos = 0;
            }
            SetScrollInfo(HScrollBar, SB_CTL, &si, TRUE);
        }
    }
}

BOOL CViewerWindow::GetFindText(char* buf, int& len, BOOL hexMode)
{
    CALL_STACK_MESSAGE1("CViewerWindow::GetFindText()");
    len = 0;
    if (StartSelection == EndSelection)
        return FALSE;

    __int64 startSel = min(StartSelection, EndSelection);
    // if (startSel == -1) startSel = 0; // cannot occur (both can be -1 only together, and we never reach this)
    __int64 endSel = max(StartSelection, EndSelection);
    // if (endSel == -1) endSel = 0; // cannot occur (both can be -1 only together, and we never reach this)
    BOOL fatalErr = FALSE;

    if (HasDecodedTextMode() && !hexMode)
    {
        startSel = max(startSel, TextStartOffset());
        endSel = max(endSel, startSel);
        Salamander::Unicode::DecodedRun run;
        if (!DecodeTextRange(NULL, startSel, endSel, run, fatalErr) || fatalErr)
        {
            if (fatalErr)
                FatalFileErrorOccured();
            return FALSE;
        }
        int written = WideCharToMultiByte(CP_ACP, 0, run.Text.c_str(), (int)run.Text.size(),
                                          buf, FIND_TEXT_LEN - 1, NULL, NULL);
        if (written <= 0)
            return FALSE;
        buf[written] = 0;
        len = written;
        return TRUE;
    }

    if (endSel - startSel > FIND_TEXT_LEN - 1)
        endSel = startSel + FIND_TEXT_LEN - 1;

    char* s = buf;
    __int64 off = startSel;
    while (off < endSel)
    {
        int l = (int)Prepare(NULL, off, min(1000, endSel - off), fatalErr);
        if (fatalErr)
            break;
        if (l == 0)
            return FALSE;
        memcpy(s, (hexMode ? RawBuffer : Buffer) + (off - Seek), l);
        s += l;
        off += l;
    }
    *s = 0;

    if (fatalErr)
    {
        FatalFileErrorOccured();
        return FALSE;
    }
    len = (int)(endSel - startSel);

    UINT legacyCodePage = hexMode ? 0 : GetLegacyFindCodePage();
    if (legacyCodePage != 0 && len > 0)
    {
        // The Find combo box expects process-code-page (UTF-8) text, not regional bytes.
        std::string legacy(buf, (size_t)len);
        int written = ConvertLegacyViewerTextToProcessText(legacy.c_str(), len, legacyCodePage, GetACP(),
                                                           buf, FIND_TEXT_LEN);
        if (written <= 0)
            return FALSE;
        len = written;
    }
    return TRUE;
}

BOOL CViewerWindow::CheckSelectionIsNotTooBig(HWND parent, BOOL* msgBoxDisplayed)
{
    if (msgBoxDisplayed != NULL)
        *msgBoxDisplayed = FALSE;
    __int64 startSel = min(StartSelection, EndSelection);
    if (startSel == -1)
        startSel = 0;
    __int64 endSel = max(StartSelection, EndSelection);
    if (endSel == -1)
        endSel = 0;
    if (endSel - startSel > 100 * 1024 * 1024)
    {
        if (TooBigSelAction != 0 /* ask */)
            return TooBigSelAction == 1 /* YES */;

        if (msgBoxDisplayed != NULL)
            *msgBoxDisplayed = TRUE;
        int res = SalMessageBox(parent, LoadStr(IDS_VIEWER_BLOCKTOOBIG), LoadStr(IDS_VIEWERTITLE),
                                MB_YESNOCANCEL | MB_ICONQUESTION);
        if (res == IDYES)
            TooBigSelAction = 2 /* NO */; // is the question skipped? YES = do not copy/do not drag
        if (res == IDNO)
            TooBigSelAction = 1 /* YES */;
        return res == IDNO;
    }
    return TRUE; // less than 100MB = YES
}

HGLOBAL
CViewerWindow::GetSelectedText(BOOL& fatalErr)
{
    fatalErr = FALSE;
    CALL_STACK_MESSAGE1("CViewerWindow::GetSelectedText()");
    __int64 startSel = min(StartSelection, EndSelection);
    if (startSel == -1)
        startSel = 0;
    __int64 endSel = max(StartSelection, EndSelection);
    if (endSel == -1)
        endSel = 0;
    if (startSel == endSel)
        startSel = endSel = 0;
    BOOL lowMem = FALSE;
#ifndef _WIN64
    if (endSel - startSel < (unsigned __int64)0xFFFFFFFF) // we can at least try (the 32-bit version really cannot handle more than 4GB)
#endif                                                    // _WIN64
    {
        HGLOBAL h = NOHANDLES(GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, (DWORD)(endSel - startSel + 1)));
        if (h != NULL)
        {
            char* s = (char*)HANDLES(GlobalLock(h));
            if (s != NULL)
            {
                __int64 off = startSel, len;
                while (off < endSel)
                {
                    len = Prepare(NULL, off, min(1000, endSel - off), fatalErr);
                    if (fatalErr)
                        break;
                    if (len == 0)
                    {
                        HANDLES(GlobalUnlock(h));
                        NOHANDLES(GlobalFree(h));
                        return NULL;
                    }
                    memcpy(s, Buffer + (off - Seek), (int)len);
                    s += len;
                    off += len;
                }
                *s = 0;
                HANDLES(GlobalUnlock(h));
                if (!fatalErr)
                    return h;
            }
            else
                lowMem = TRUE;
            NOHANDLES(GlobalFree(h));
        }
        else
            lowMem = TRUE;
    }
#ifndef _WIN64
    else
        lowMem = TRUE;
#endif // _WIN64
    if (lowMem)
    {
        SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(ERROR_NOT_ENOUGH_MEMORY), LoadStr(IDS_ERRORTITLE),
                                        MB_OK | MB_ICONEXCLAMATION);
    }
    return NULL;
}

HGLOBAL
CViewerWindow::GetSelectedTextW(BOOL& fatalErr, int* textLen)
{
    fatalErr = FALSE;
    if (textLen != NULL)
        *textLen = 0;
    __int64 startSel = min(StartSelection, EndSelection);
    if (startSel == -1)
        startSel = TextStartOffset();
    __int64 endSel = max(StartSelection, EndSelection);
    if (endSel == -1)
        endSel = TextStartOffset();
    startSel = max(startSel, TextStartOffset());
    endSel = max(endSel, startSel);
    endSel = min(endSel, FileSize);

    Salamander::Unicode::DecodedRun run;
    if (!DecodeTextRange(NULL, startSel, endSel, run, fatalErr))
        return NULL;
    if (fatalErr)
        return NULL;

    SIZE_T bytes = (run.Text.size() + 1) * sizeof(wchar_t);
    HGLOBAL h = NOHANDLES(GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, bytes));
    if (h == NULL)
    {
        SalMessageBoxViewerPaintBlocked(HWindow, GetErrorText(ERROR_NOT_ENOUGH_MEMORY), LoadStr(IDS_ERRORTITLE),
                                        MB_OK | MB_ICONEXCLAMATION);
        return NULL;
    }
    wchar_t* s = (wchar_t*)HANDLES(GlobalLock(h));
    if (s == NULL)
    {
        NOHANDLES(GlobalFree(h));
        return NULL;
    }
    if (!run.Text.empty())
        memcpy(s, run.Text.data(), run.Text.size() * sizeof(wchar_t));
    s[run.Text.size()] = 0;
    HANDLES(GlobalUnlock(h));
    if (textLen != NULL)
        *textLen = (int)run.Text.size();
    return h;
}

UINT CViewerWindow::GetLegacyFindCodePage() const
{
    // Decoded encodings keep their own bytes (UTF-8/UTF-16); on a non-UTF-8
    // process code page the legacy rows already use the process code page.
    if (HasDecodedTextEncoding() || GetACP() != CP_UTF8)
        return 0;
    UINT codePage = GetEffectiveConversionCodePage();
    return codePage != CP_UTF8 && IsValidCodePage(codePage) ? codePage : 0;
}

void CViewerWindow::PrepareFindPattern()
{
    UINT legacyCodePage = FindDialog.HexMode ? 0 : GetLegacyFindCodePage();
    // Case-insensitive search must fold regional letters (e.g. CP1250 0xC8 -> 0xE8),
    // which the global LowerCase cannot do under the UTF-8 process code page.
    const BYTE* lowerTable = NULL;
    if (legacyCodePage != 0)
    {
        if (FindLowerTableCodePage != legacyCodePage)
        {
            BuildLegacyLowerCaseTable(legacyCodePage, FindLowerTable);
            FindLowerTableCodePage = legacyCodePage;
        }
        lowerTable = FindLowerTable;
    }
    SearchData.SetLowerCaseTable(lowerTable);
    RegExp.SetLowerCaseTable(lowerTable);
    BOOL decodedRegExp = UseDecodedRegExp();
    RegExp.SetUtf8(decodedRegExp);

    if (FindDialog.Text[0] == 0 || FindDialog.HexMode)
        return; // hex patterns are raw bytes already (set by InitFindDialog)

    const char* pattern = FindDialog.Text;
    std::string utf8;
    if (decodedRegExp && GetACP() != CP_UTF8)
    { // decoded lines are searched as UTF-8, the typed text is in the process code page
        int wideLen = MultiByteToWideChar(CP_ACP, 0, FindDialog.Text, -1, NULL, 0);
        if (wideLen > 1)
        {
            std::wstring wide((std::size_t)wideLen, L'\0');
            MultiByteToWideChar(CP_ACP, 0, FindDialog.Text, -1, wide.data(), wideLen);
            int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, NULL, 0, NULL, NULL);
            if (utf8Len > 1)
            {
                utf8.resize((std::size_t)utf8Len);
                WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, utf8.data(), utf8Len, NULL, NULL);
                utf8.resize((std::size_t)utf8Len - 1);
                pattern = utf8.c_str();
            }
        }
    }
    std::string legacy;
    // An unrepresentable character keeps the original text, which then cannot
    // match legacy bytes; a lossy '?' substitute would match the wrong text.
    if (legacyCodePage != 0 &&
        ConvertProcessTextToLegacyViewerText(FindDialog.Text, GetACP(), legacyCodePage, &legacy))
    {
        pattern = legacy.c_str();
    }
    if (FindDialog.Regular)
        RegExp.Set(pattern, 0);
    else
        SearchData.Set(pattern, 0);
}

BOOL CViewerWindow::IsFindWordChar(char c) const
{
    UINT legacyCodePage = GetLegacyFindCodePage();
    if (legacyCodePage != 0 && (BYTE)c >= 0x80)
    {
        // IsCharAlphaA cannot classify regional bytes under a UTF-8 process code page.
        WCHAR wc;
        if (MultiByteToWideChar(legacyCodePage, 0, &c, 1, &wc, 1) == 1)
            return IsCharAlphaNumericW(wc);
        return FALSE;
    }
    return c == '_' || IsCharAlpha(c) || IsCharAlphaNumeric(c);
}

BOOL ViewerActive(HWND hwnd); // viewer3.cpp

BOOL CViewerWindow::FindDecodedRegExp(HANDLE* hFile, BOOL forward, BOOL& noNotFound, BOOL& escPressed, BOOL& fatalErr)
{
    noNotFound = FALSE;
    escPressed = FALSE;
    fatalErr = FALSE;
    if (!HasDecodedTextEncoding())
        return FALSE;

    using Salamander::Unicode::IsLineBreakScalar;
    using Salamander::Unicode::IsWordScalar;
    const __int64 textStart = TextStartOffset();
    Salamander::Unicode::DecodedRun run;
    std::string line;
    std::vector<std::size_t> cellByte; // byte offset of each cell of 'line'
    std::vector<std::size_t> byteCell; // cell of each byte of 'line'

    // Searches the line made of the cells [first, end) of 'run'; 1 = found (selection set),
    // 0 = not found, -1 = stop (message shown).
    auto searchLine = [&](std::size_t first, std::size_t end) -> int
    {
        if (first >= end)
            return 0;
        Salamander::Unicode::EncodeCellsUtf8(run, first, end, line, cellByte, byteCell);
        if (!RegExp.SetLine(line.data(), line.data() + line.size()))
        {
            SalMessageBox(HWindow, RegExp.GetLastErrorText(), LoadStr(IDS_FINDTITLE), MB_OK | MB_ICONEXCLAMATION);
            noNotFound = TRUE;
            return -1;
        }
        // the match must start (forward) / end (backward) on this side of FindOffset
        std::size_t limitCell = first;
        if (forward)
        {
            while (limitCell < end && run.RawStart[limitCell] < FindOffset)
                limitCell++;
        }
        else
        {
            while (limitCell < end && run.RawEnd[limitCell] <= FindOffset)
                limitCell++;
        }
        int limit = (int)cellByte[limitCell - first];
        if (forward ? limit >= (int)line.size() : limit <= 0)
            return 0;
        while (TRUE)
        {
            int foundLen = 0;
            int found = forward ? RegExp.SearchForward(limit, foundLen) : RegExp.SearchBackward(limit, foundLen);
            if (found == -1)
                return 0;
            std::size_t c0 = first + byteCell[(std::size_t)found];
            std::size_t c1 = first + byteCell[(std::size_t)(found + foundLen)];
            if (FindDialog.WholeWords &&
                ((c0 > first && IsWordScalar(run.Scalars[c0 - 1])) || (c1 < end && IsWordScalar(run.Scalars[c1]))))
            {
                if (forward)
                { // try again one character further
                    limit = (int)cellByte[c0 + 1 - first];
                    if (limit >= (int)line.size())
                        return 0;
                }
                else
                { // try again without the last character of this match
                    if (foundLen == 0)
                        return 0;
                    limit = (int)cellByte[byteCell[(std::size_t)(found + foundLen - 1)]];
                    if (limit <= 0)
                        return 0;
                }
                continue;
            }
            if (foundLen == 0)
            {
                SalMessageBox(HWindow, LoadStr(IDS_EMPTYMATCH), LoadStr(IDS_FINDTITLE), MB_OK | MB_ICONINFORMATION);
                noNotFound = TRUE;
                return -1;
            }
            StartSelection = run.RawStart[c0];
            EndSelection = run.RawEnd[c1 - 1];
            FindOffset = forward ? EndSelection : StartSelection;
            SelectionIsFindResult = TRUE;
            return 1;
        }
    };
    auto escape = [&]() -> BOOL
    {
        if ((GetAsyncKeyState(VK_ESCAPE) & 0x8001) && ViewerActive(HWindow) || GetSafeWaitWindowClosePressed())
            escPressed = TRUE;
        return escPressed;
    };

    if (forward)
    {
        // start of the line holding FindOffset
        __int64 lineBegin = textStart;
        if (FindOffset > textStart)
        {
            __int64 from = max(textStart, FindOffset - FIND_LINE_LEN);
            if (!DecodeTextRange(hFile, from, FindOffset, run, fatalErr, FALSE) || fatalErr)
                return FALSE;
            lineBegin = from;
            for (std::size_t c = run.CellCount(); c-- > 0;)
            {
                if (IsLineBreakScalar(run.Scalars[c]))
                {
                    lineBegin = run.RawEnd[c];
                    break;
                }
            }
        }
        while (lineBegin < FileSize)
        {
            __int64 windowEnd = min(FileSize, lineBegin + FIND_LINE_LEN);
            BOOL atEof = windowEnd >= FileSize;
            if (!DecodeTextRange(hFile, lineBegin, windowEnd, run, fatalErr, atEof != FALSE) || fatalErr)
                return FALSE;
            std::size_t n = run.CellCount();
            if (n == 0)
                break;
            std::size_t first = 0;
            for (std::size_t c = 0; c < n; c++)
            {
                if (IsLineBreakScalar(run.Scalars[c]))
                {
                    int r = searchLine(first, c);
                    if (r != 0)
                        return r > 0;
                    first = c + 1;
                }
            }
            __int64 nextBegin;
            if (first < n && (atEof || first == 0))
            { // the last line ends at the end of the file, or the line is longer than FIND_LINE_LEN
                int r = searchLine(first, n);
                if (r != 0)
                    return r > 0;
                nextBegin = run.RawEnd[n - 1];
            }
            else // the incomplete last line is searched with the next window
                nextBegin = first < n ? run.RawStart[first] : run.RawEnd[n - 1];
            if (nextBegin <= lineBegin)
                break; // no progress (cannot happen with n > 0)
            lineBegin = nextBegin;
            if (escape())
                return FALSE;
        }
    }
    else
    {
        // end of the line holding FindOffset
        __int64 lineEnd = FindOffset;
        if (FindOffset < FileSize)
        {
            __int64 to = min(FileSize, FindOffset + FIND_LINE_LEN);
            if (!DecodeTextRange(hFile, FindOffset, to, run, fatalErr, to >= FileSize) || fatalErr)
                return FALSE;
            if (to >= FileSize)
                lineEnd = FileSize;
            for (std::size_t c = 0; c < run.CellCount(); c++)
            {
                if (IsLineBreakScalar(run.Scalars[c]))
                {
                    lineEnd = run.RawStart[c];
                    break;
                }
            }
        }
        while (lineEnd > textStart)
        {
            __int64 windowStart = max(textStart, lineEnd - FIND_LINE_LEN);
            if (!DecodeTextRange(hFile, windowStart, lineEnd, run, fatalErr, lineEnd >= FileSize) || fatalErr)
                return FALSE;
            std::size_t n = run.CellCount();
            if (n == 0)
                break;
            std::size_t end = n;
            for (std::size_t c = n; c-- > 0;)
            {
                if (IsLineBreakScalar(run.Scalars[c]))
                {
                    int r = searchLine(c + 1, end);
                    if (r != 0)
                        return r > 0;
                    end = c;
                }
            }
            __int64 nextEnd;
            if (end > 0 && (windowStart == textStart || end == n))
            { // the first line starts at the beginning of the text, or the line is longer than FIND_LINE_LEN
                int r = searchLine(0, end);
                if (r != 0)
                    return r > 0;
                nextEnd = run.RawStart[0];
            }
            else // the incomplete first line is searched with the previous window
                nextEnd = end < n ? run.RawStart[end] : run.RawStart[0];
            if (windowStart == textStart && nextEnd <= run.RawStart[0])
                break;
            if (nextEnd >= lineEnd)
                break; // no progress (cannot happen with n > 0)
            lineEnd = nextEnd;
            if (escape())
                return FALSE;
        }
    }
    return FALSE;
}

BOOL CViewerWindow::FindDecodedLiteral(HANDLE* hFile, BOOL forward, WORD flags, BOOL& foundMatch, BOOL& fatalErr)
{
    foundMatch = FALSE;
    fatalErr = FALSE;
    if (!HasDecodedTextEncoding() || FindDialog.Text[0] == 0)
        return FALSE;

    int wideLen = MultiByteToWideChar(CP_ACP, 0, FindDialog.Text, -1, NULL, 0);
    if (wideLen <= 1)
        return FALSE;
    std::wstring pattern((std::size_t)wideLen, L'\0');
    MultiByteToWideChar(CP_ACP, 0, FindDialog.Text, -1, pattern.data(), wideLen);
    pattern.resize((std::size_t)wideLen - 1);
    std::size_t patternCells = Salamander::Unicode::CountPatternCells(pattern);
    if (patternCells == 0)
        return TRUE;

    bool caseSensitive = (flags & sfCaseSensitive) != 0;
    __int64 textStart = TextStartOffset();
    if (forward)
    {
        __int64 off = max(FindOffset, textStart);
        while (off < FileSize)
        {
            __int64 end = min(FileSize, off + FIND_LINE_LEN);
            Salamander::Unicode::DecodedRun run;
            if (!DecodeTextRange(hFile, off, end, run, fatalErr, end >= FileSize))
                return FALSE;
            if (fatalErr)
                return FALSE;
            if (run.CellCount() == 0)
                break;

            std::size_t startCell = 0;
            while (startCell < run.CellCount() && run.RawEnd[startCell] <= FindOffset)
                startCell++;

            Salamander::Unicode::LiteralMatch match;
            if (Salamander::Unicode::FindLiteralForward(run, pattern, caseSensitive, FindDialog.WholeWords != FALSE,
                                                   startCell, match))
            {
                StartSelection = match.RawStart;
                EndSelection = match.RawEnd;
                FindOffset = EndSelection;
                SelectionIsFindResult = TRUE;
                foundMatch = TRUE;
                return TRUE;
            }

            if (run.CellCount() > patternCells)
                off = run.RawStart[run.CellCount() - patternCells + 1];
            else
                off = run.RawEnd[0];
            if (off <= FindOffset)
                off = FindOffset + 1;
            FindOffset = off;
        }
    }
    else
    {
        __int64 off = min(FindOffset, FileSize);
        while (off > textStart)
        {
            __int64 start = max(textStart, off - FIND_LINE_LEN);
            Salamander::Unicode::DecodedRun run;
            if (!DecodeTextRange(hFile, start, off, run, fatalErr, off >= FileSize))
                return FALSE;
            if (fatalErr)
                return FALSE;
            if (run.CellCount() == 0)
                break;

            std::size_t limitCell = run.CellCount();
            while (limitCell > 0 && run.RawStart[limitCell - 1] >= FindOffset)
                limitCell--;

            Salamander::Unicode::LiteralMatch match;
            if (Salamander::Unicode::FindLiteralBackward(run, pattern, caseSensitive, FindDialog.WholeWords != FALSE,
                                                    limitCell, match))
            {
                StartSelection = match.RawStart;
                EndSelection = match.RawEnd;
                FindOffset = StartSelection;
                SelectionIsFindResult = TRUE;
                foundMatch = TRUE;
                return TRUE;
            }

            if (start == textStart)
                break;
            if (run.CellCount() > patternCells)
                off = run.RawEnd[patternCells - 1];
            else
                off = run.RawStart[0];
            if (off >= FindOffset)
                off = FindOffset - 1;
            FindOffset = off;
        }
    }
    return TRUE;
}

void CViewerWindow::SetToolTipOffset(__int64 offset)
{
    if (HToolTip != NULL)
    {
        if (ToolTipOffset != offset)
        {
            SendMessage(HToolTip, TTM_ACTIVATE, FALSE, 0);
        }
        if (offset != -1)
        {
            SendMessage(HToolTip, TTM_ACTIVATE, TRUE, 0);
        }
    }
    ToolTipOffset = offset;
}
