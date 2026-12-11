// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-FileCopyrightText: 2026 Pavel Stupka
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-11 | Add a Tandem Commander host ABI adapter and interface-111 request queue. | Use the real plug-in entry services and run accepted UI requests on the idle thread. | | openrouter/openai/gpt-6-luna-pro |

#include "precomp.h"
#include "tandemproxy.h"

#include "../../common/widepath.h"
#include "../../editwnd.h"
#include "../../fileactionpath.h"
#include "../../fileswnd.h"
#include "../../mainwnd.h"
#include "../../plugins.h"

#ifdef new
#undef new
#define RESTORE_TANDEM_PROXY_NEW
#endif
#include <deque>
#include <string>
#include <vector>
#ifdef RESTORE_TANDEM_PROXY_NEW
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_TANDEM_PROXY_NEW
#endif

namespace
{
const size_t TandemCommanderMaxQueuedRequests = 64;

struct CTandemCommanderPluginRequest
{
    TandemCommanderPluginRequestKind Kind;
    std::wstring First;
    std::wstring Second;
};

class CTandemCommanderPluginRequestQueue
{
public:
    CTandemCommanderPluginRequestQueue() : Pending(0)
    {
        InitializeCriticalSection(&Lock);
    }

    ~CTandemCommanderPluginRequestQueue()
    {
        DeleteCriticalSection(&Lock);
    }

    CRITICAL_SECTION Lock;
    std::deque<CTandemCommanderPluginRequest> Requests;
    volatile LONG Pending;
};

static CTandemCommanderPluginRequestQueue TandemCommanderRequestQueue;

static BOOL IsAbsoluteWindowsPath(const WCHAR* path)
{
    if (path == NULL || path[0] == 0)
        return FALSE;

    const size_t length = wcslen(path);
    if (length < 3)
        return FALSE;

    const BOOL drivePath =
        ((path[0] >= L'A' && path[0] <= L'Z') || (path[0] >= L'a' && path[0] <= L'z')) &&
        path[1] == L':' && path[2] == L'\\';
    const BOOL uncPath = path[0] == L'\\' && path[1] == L'\\' &&
                         path[2] != 0 && path[2] != L'\\';
    return drivePath || uncPath;
}

static BOOL PathHasType(const std::wstring& path, BOOL directory)
{
    if (path.empty())
        return FALSE;
    const std::wstring ioPath = SalPathAddExtendedPrefixW(path.c_str());
    const DWORD attributes = GetFileAttributesW(ioPath.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           ((attributes & FILE_ATTRIBUTE_DIRECTORY) != 0) == (directory != FALSE);
}

static BOOL IsPluginRequestPath(const WCHAR* path, BOOL directory)
{
    return IsAbsoluteWindowsPath(path) && wcslen(path) < 32767 &&
           PathHasType(std::wstring(path), directory);
}

static void ShowPluginRequestError(DWORD error)
{
    if (MainWindow != NULL && MainWindow->HWindow != NULL)
        SalMessageBox(MainWindow->HWindow, GetErrorText(error), LoadStr(IDS_ERROREXECPROMPT),
                      MB_OK | MB_ICONEXCLAMATION);
}

static std::wstring GetModulePathW(HINSTANCE module)
{
    if (module == NULL)
        return std::wstring();

    size_t capacity = 512;
    while (capacity <= 32768)
    {
        std::vector<WCHAR> buffer(capacity);
        const DWORD length = GetModuleFileNameW(module, buffer.data(), (DWORD)buffer.size());
        if (length == 0)
            return std::wstring();
        if ((size_t)length < buffer.size())
            return std::wstring(buffer.data(), length);
        if (capacity == 32768)
            break;
        capacity = min(capacity * 2, (size_t)32768);
    }
    return std::wstring();
}

static void RunViewOrEdit(const CTandemCommanderPluginRequest& request)
{
    if (MainWindow == NULL)
        return;
    if (!IsPluginRequestPath(request.First.c_str(), FALSE))
    {
        ShowPluginRequestError(ERROR_FILE_NOT_FOUND);
        return;
    }

    CFilesWindow* panel = MainWindow->GetActivePanel();
    if (panel == NULL)
        return;

    const std::wstring path = SalPathRemoveExtendedPrefixW(request.First.c_str());
    std::string utf8Path = SalWideToMultiBytePath(path.c_str(), CP_UTF8);
    if (utf8Path.empty() || !IsValidPathUtf8Text(utf8Path.c_str()))
    {
        ShowPluginRequestError(ERROR_NO_UNICODE_TRANSLATION);
        return;
    }

    if (request.Kind == tcprViewFile)
        panel->ViewFile(&utf8Path[0], FALSE, 0xFFFFFFFF, -1, -1);
    else
        panel->EditFile(&utf8Path[0]);
}

static void RunCommandShell(const std::wstring& folder)
{
    if (MainWindow == NULL)
        return;
    if (!IsPluginRequestPath(folder.c_str(), TRUE))
    {
        ShowPluginRequestError(ERROR_PATH_NOT_FOUND);
        return;
    }

    const std::wstring plainFolder = SalPathRemoveExtendedPrefixW(folder.c_str());
    std::string utf8Folder = SalWideToMultiBytePath(plainFolder.c_str(), CP_UTF8);
    if (utf8Folder.empty() || !IsValidPathUtf8Text(utf8Folder.c_str()))
    {
        ShowPluginRequestError(ERROR_NO_UNICODE_TRANSLATION);
        return;
    }

    CCommandLineLaunchInfo* launchInfo =
        (CCommandLineLaunchInfo*)malloc(sizeof(CCommandLineLaunchInfo));
    if (launchInfo == NULL)
    {
        TRACE_E(LOW_MEMORY);
        return;
    }
    BuildCommandShellLine(launchInfo);

    if (SystemPolicies.GetNoRun() ||
        (launchInfo->TooLong == FALSE && SystemPolicies.GetMyRunRestricted() &&
         !SystemPolicies.GetMyCanRun(launchInfo->Application)))
    {
        SalMessageBox(MainWindow->HWindow, LoadStr(IDS_POLICIESRESTRICTION),
                      LoadStr(IDS_POLICIESRESTRICTION_TITLE), MB_OK | MB_ICONEXCLAMATION);
        free(launchInfo);
        return;
    }

    if (launchInfo->TooLong)
    {
        SalMessageBox(MainWindow->HWindow, LoadStr(IDS_TOOLONGPATH),
                      LoadStr(IDS_ERROREXECPROMPT), MB_OK | MB_ICONEXCLAMATION);
        free(launchInfo);
        return;
    }

    STARTUPINFOW startup;
    memset(&startup, 0, sizeof(startup));
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_SHOWNORMAL;

    PROCESS_INFORMATION process;
    memset(&process, 0, sizeof(process));
    const BOOL started = Salamander::FileActionPaths::LaunchProcess(
        launchInfo->CommandLine, utf8Folder.c_str(),
        CREATE_DEFAULT_ERROR_MODE | NORMAL_PRIORITY_CLASS, &startup, &process);
    const DWORD error = started ? ERROR_SUCCESS : GetLastError();
    free(launchInfo);

    if (!started)
        ShowPluginRequestError(error);
    else
    {
        HANDLES(CloseHandle(process.hProcess));
        HANDLES(CloseHandle(process.hThread));
    }
}

static void RunCompareFiles(const CTandemCommanderPluginRequest& request)
{
    if (MainWindow == NULL)
        return;
    if (!IsPluginRequestPath(request.First.c_str(), FALSE) ||
        !IsPluginRequestPath(request.Second.c_str(), FALSE))
    {
        ShowPluginRequestError(ERROR_FILE_NOT_FOUND);
        return;
    }

    int pluginIndex = -1;
    if (!Plugins.FindDLL("filecomp\\filecomp.spl", pluginIndex))
    {
        ShowPluginRequestError(ERROR_MOD_NOT_FOUND);
        return;
    }

    CPluginData* plugin = Plugins.Get(pluginIndex);
    if (plugin == NULL || (!plugin->GetLoaded() && !plugin->InitDLL(MainWindow->HWindow)))
        return;

    try
    {
        std::wstring modulePath = GetModulePathW(plugin->GetPluginDLL());
        const size_t separator = modulePath.find_last_of(L"\\/");
        if (separator == std::wstring::npos)
        {
            ShowPluginRequestError(ERROR_PATH_NOT_FOUND);
            return;
        }

        modulePath.resize(separator + 1);
        modulePath += L"fcremote.exe";
        const std::wstring executable = SalPathAddExtendedPrefixW(modulePath.c_str());
        const std::wstring commandLine = L"\"" + executable + L"\" \"" +
                                         request.First + L"\" \"" + request.Second + L"\"";
        if (commandLine.size() >= 32767)
        {
            ShowPluginRequestError(ERROR_FILENAME_EXCED_RANGE);
            return;
        }

        std::vector<WCHAR> mutableCommandLine(commandLine.begin(), commandLine.end());
        mutableCommandLine.push_back(0);

        STARTUPINFOW startup;
        memset(&startup, 0, sizeof(startup));
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION process;
        memset(&process, 0, sizeof(process));
        if (CreateProcessW(executable.c_str(), mutableCommandLine.data(), NULL, NULL, FALSE,
                           CREATE_DEFAULT_ERROR_MODE | NORMAL_PRIORITY_CLASS, NULL, NULL,
                           &startup, &process))
        {
            HANDLES(CloseHandle(process.hThread));
            HANDLES(CloseHandle(process.hProcess));
        }
        else
            ShowPluginRequestError(GetLastError());
    }
    catch (...)
    {
        TRACE_E(LOW_MEMORY);
    }
}
} // namespace

BOOL DetectTandemCommanderPlugin(HINSTANCE module, int pluginInterfaceVersion)
{
    if (module == NULL || pluginInterfaceVersion > TANDEMCOMMANDER_PLUGIN_INTERFACE_VERSION)
        return FALSE;

    // SDK version alone is not a discriminator: ordinary Open Samandarin 107
    // plug-ins may report SDK versions from 104 through 107. An effective
    // required/SDK interface version beyond the host's 107 boundary identifies
    // TC's appended ABI without misclassifying those plug-ins.
    return pluginInterfaceVersion > LAST_VERSION_OF_SALAMANDER;
}

BOOL TandemCommanderPluginRequestAdd(TandemCommanderPluginRequestKind kind,
                                     const WCHAR* first, const WCHAR* second)
{
    const BOOL validKind = kind == tcprViewFile || kind == tcprEditFile ||
                           kind == tcprOpenShell || kind == tcprCompareFiles;
    if (!validKind || !IsAbsoluteWindowsPath(first) || wcslen(first) >= 32767)
        return FALSE;
    if (kind == tcprCompareFiles)
    {
        if (!IsAbsoluteWindowsPath(second) || wcslen(second) >= 32767)
            return FALSE;
    }
    else if (second != NULL && second[0] != 0)
        return FALSE;

    try
    {
        if (!PathHasType(std::wstring(first), kind == tcprOpenShell))
            return FALSE;
        if (kind == tcprCompareFiles && !PathHasType(std::wstring(second), FALSE))
            return FALSE;
    }
    catch (...)
    {
        return FALSE;
    }

    BOOL accepted = FALSE;
    EnterCriticalSection(&TandemCommanderRequestQueue.Lock);
    if (TandemCommanderRequestQueue.Requests.size() < TandemCommanderMaxQueuedRequests)
    {
        try
        {
            CTandemCommanderPluginRequest request;
            request.Kind = kind;
            request.First.assign(first);
            if (kind == tcprCompareFiles)
                request.Second.assign(second);
            TandemCommanderRequestQueue.Requests.push_back(request);
            InterlockedIncrement(&TandemCommanderRequestQueue.Pending);
            accepted = TRUE;
        }
        catch (...)
        {
            TRACE_E(LOW_MEMORY);
        }
    }
    LeaveCriticalSection(&TandemCommanderRequestQueue.Lock);

    if (accepted && MainWindow != NULL && MainWindow->HWindow != NULL)
        PostMessage(MainWindow->HWindow, WM_USER_WAKEUP_FROM_IDLE, 0, 0);
    return accepted;
}

BOOL TandemCommanderPluginRequestPending()
{
    return InterlockedCompareExchange(&TandemCommanderRequestQueue.Pending, 0, 0) > 0;
}

void TandemCommanderPluginRequestRunOne()
{
    if (MainWindow == NULL)
        return;

    CTandemCommanderPluginRequest request;
    BOOL haveRequest = FALSE;
    EnterCriticalSection(&TandemCommanderRequestQueue.Lock);
    if (!TandemCommanderRequestQueue.Requests.empty())
    {
        CTandemCommanderPluginRequest& queued = TandemCommanderRequestQueue.Requests.front();
        request.Kind = queued.Kind;
        request.First.swap(queued.First);
        request.Second.swap(queued.Second);
        TandemCommanderRequestQueue.Requests.pop_front();
        InterlockedDecrement(&TandemCommanderRequestQueue.Pending);
        haveRequest = TRUE;
    }
    LeaveCriticalSection(&TandemCommanderRequestQueue.Lock);

    if (!haveRequest)
        return;

    try
    {
        switch (request.Kind)
        {
        case tcprViewFile:
        case tcprEditFile:
            RunViewOrEdit(request);
            break;

        case tcprOpenShell:
            RunCommandShell(request.First);
            break;

        case tcprCompareFiles:
            RunCompareFiles(request);
            break;
        }
    }
    catch (...)
    {
        TRACE_E(LOW_MEMORY);
    }
}
