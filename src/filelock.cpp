// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-10 | Release a protected file lock through UAC. | Ending the holder stays on the confirmed process and asks before elevation. | | Grok 4.7 |
// | 2026-11-09 | Detect and terminate processes holding operation targets. | Offer recovery directly from file operation errors without requiring an extension. | https://github.com/KRtkovo-eu-AI/salamander/issues/836 | GPT-6 (Codex) |

#include "precomp.h"
#include "filelock.h"
#include "uacbroker/uacoperations.h"

#include <RestartManager.h>
#pragma comment(lib, "Rstrtmgr.lib")

BOOL GetFileLockingProcesses(const std::wstring& path, std::vector<CFileLockingProcess>& processes)
{
    processes.clear();
    if (path.empty()) return FALSE;

    DWORD session = 0;
    WCHAR sessionKey[CCH_RM_SESSION_KEY + 1] = {};
    if (RmStartSession(&session, 0, sessionKey) != ERROR_SUCCESS) return FALSE;

    BOOL result = FALSE;
    LPCWSTR paths[] = { path.c_str() };
    if (RmRegisterResources(session, 1, paths, 0, NULL, 0, NULL) == ERROR_SUCCESS)
    {
        UINT needed = 0;
        UINT count = 0;
        DWORD rebootReasons = 0;
        DWORD status = RmGetList(session, &needed, &count, NULL, &rebootReasons);
        if (status == ERROR_MORE_DATA && needed != 0)
        {
            std::vector<RM_PROCESS_INFO> infos(needed);
            count = needed;
            status = RmGetList(session, &needed, &count, &infos[0], &rebootReasons);
            if (status == ERROR_SUCCESS)
            {
                DWORD currentPid = GetCurrentProcessId();
                for (UINT i = 0; i < count; ++i)
                {
                    const RM_PROCESS_INFO& info = infos[i];
                    if (info.Process.dwProcessId == 0 || info.Process.dwProcessId == currentPid)
                        continue;
                    CFileLockingProcess process;
                    process.ProcessId = info.Process.dwProcessId;
                    process.ProcessStartTime = info.Process.ProcessStartTime;
                    process.Name = info.strAppName;
                    process.IsService = info.ApplicationType == RmService || info.ApplicationType == RmCritical;
                    processes.push_back(process);
                }
                result = !processes.empty();
            }
        }
        else if (status == ERROR_SUCCESS)
            result = TRUE;
    }

    RmEndSession(session);
    return result;
}

BOOL TerminateFileLockingProcesses(HWND owner, const wchar_t* path, const std::vector<CFileLockingProcess>& processes,
                                   DWORD* elevationError)
{
    if (elevationError)
        *elevationError = ERROR_SUCCESS;
    BOOL terminatedAny = FALSE;
    std::vector<Uac::FileLockHolder> denied;
    for (size_t i = 0; i < processes.size(); ++i)
    {
        const CFileLockingProcess& process = processes[i];
        if (process.IsService) continue;

        HANDLE handle = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                                    FALSE, process.ProcessId);
        if (handle == NULL)
        {
            if (GetLastError() == ERROR_ACCESS_DENIED && denied.size() < Uac::maxFileLockHolders)
            {
                Uac::FileLockHolder holder{};
                holder.processId = process.ProcessId;
                holder.started = process.ProcessStartTime;
                denied.push_back(holder);
            }
            continue;
        }

        FILETIME creation, exit, kernel, user;
        BOOL sameProcess = GetProcessTimes(handle, &creation, &exit, &kernel, &user) &&
                           CompareFileTime(&creation, &process.ProcessStartTime) == 0;
        if (sameProcess && TerminateProcess(handle, ERROR_CANCELLED))
        {
            WaitForSingleObject(handle, 5000);
            terminatedAny = TRUE;
        }
        CloseHandle(handle);
    }
    if (denied.empty() || !owner || !path || !path[0] || !Uac::CanOfferElevation())
        return terminatedAny;
    const Uac::Result elevated = Uac::ReleaseFileLocks(owner, path, denied.data(), static_cast<DWORD>(denied.size()));
    if (elevationError)
        *elevationError = elevated.unknown ? ERROR_GEN_FAILURE : elevated.error;
    if (elevated.error == ERROR_CANCELLED || elevated.unknown)
        return FALSE;
    if (elevated.error == ERROR_SUCCESS)
        return TRUE;
    return terminatedAny;
}
