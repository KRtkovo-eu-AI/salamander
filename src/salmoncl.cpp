// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-05 | Pass the active profile to the crash reporter. | Keep crash-recovery restarts in the profile that was running. | https://github.com/KRtkovo-eu-AI/salamander/issues/876 | openai/gpt-6-luna-pro |
// | 2026-11-12 | Isolate acceptance-test crash reports. | Prevent the test reporter from touching existing user reports. | #731 | GPT-6 |
// | 2026-11-04 | Rename the product to Open Samandarin. | Distinguish this community fork from upstream Open Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/776 | Grok 4.7 |

#include "precomp.h"

#include "salmoncl.h"
#include "darkmode.h"

CSalmonSharedMemory* SalmonSharedMemory = NULL;
HANDLE SalmonFileMapping = NULL;
HANDLE HSalmonProcess = NULL;

//****************************************************************************

// WARNING: we are running from the entry point, before RTL, global objects, etc. are initialized.
// Do not call TRACE, HANDLES, RTL, ...

HANDLE GetBugReporterRegistryMutex()
{
    // permissions are fully open for all processes
    SECURITY_ATTRIBUTES secAttr;
    char secDesc[SECURITY_DESCRIPTOR_MIN_LENGTH];
    secAttr.nLength = sizeof(secAttr);
    secAttr.bInheritHandle = FALSE;
    secAttr.lpSecurityDescriptor = &secDesc;
    InitializeSecurityDescriptor(secAttr.lpSecurityDescriptor, SECURITY_DESCRIPTOR_REVISION);
    SetSecurityDescriptorDacl(secAttr.lpSecurityDescriptor, TRUE, 0, FALSE);
    // it would be useful to add the SID to the mutex name because processes with a different SID use a different HKCU tree
    // but for simplicity we ignore that and keep the mutex truly global
    const char* MUTEX_NAME = "Global\\AltapSalamanderBugReporterRegistryMutex";
    HANDLE hMutex = NOHANDLES(CreateMutex(&secAttr, FALSE, MUTEX_NAME));
    if (hMutex == NULL) // CreateMutex can open an existing mutex, but it may fail, so try OpenMutex afterwards
        hMutex = NOHANDLES(OpenMutex(SYNCHRONIZE, FALSE, MUTEX_NAME));
    return hMutex;
}

BOOL SalmonGetBugReportUID(DWORD64* uid)
{
    const char* BUG_REPORTER_KEY = "Software\\Open Samandarin\\Bug Reporter";
    const char* LEGACY_BUG_REPORTER_KEY = "Software\\Open Salamander Samandarin\\Bug Reporter";
    const char* BUG_REPORTER_UID = "ID";

    // this section runs during Salamander start-up and theoretically concurrent registry reads/writes may occur
    // so we guard access with a global mutex
    HANDLE hMutex = GetBugReporterRegistryMutex();
    if (hMutex != NULL)
        WaitForSingleObject(hMutex, INFINITE);
    *uid = 0;
    HKEY hKey;
    BOOL fromLegacy = FALSE;
    LONG res = NOHANDLES(RegOpenKeyEx(HKEY_CURRENT_USER, BUG_REPORTER_KEY, 0, KEY_READ, &hKey));
    if (res != ERROR_SUCCESS)
    {
        res = NOHANDLES(RegOpenKeyEx(HKEY_CURRENT_USER, LEGACY_BUG_REPORTER_KEY, 0, KEY_READ, &hKey));
        fromLegacy = res == ERROR_SUCCESS;
    }
    if (res == ERROR_SUCCESS)
    {
        // try to load the previous record if it exists
        DWORD gettedType;
        DWORD bufferSize = sizeof(*uid);
        res = RegQueryValueEx(hKey, BUG_REPORTER_UID, 0, &gettedType, (BYTE*)uid, &bufferSize);
        if (res != ERROR_SUCCESS || gettedType != REG_QWORD)
            *uid = 0;
        NOHANDLES(RegCloseKey(hKey));
    }
    if (*uid != 0 && fromLegacy)
    {
        DWORD createType;
        LONG res2 = NOHANDLES(RegCreateKeyEx(HKEY_CURRENT_USER, BUG_REPORTER_KEY, 0, NULL, REG_OPTION_NON_VOLATILE,
                                             KEY_READ | KEY_WRITE, NULL, &hKey, &createType));
        if (res2 == ERROR_SUCCESS)
        {
            RegSetValueEx(hKey, BUG_REPORTER_UID, 0, REG_QWORD, (BYTE*)uid, sizeof(*uid));
            NOHANDLES(RegCloseKey(hKey));
        }
    }
    // if the UID does not exist yet, create and store it
    if (*uid == 0)
    {
        GUID guid;
        if (CoCreateGuid(&guid) == S_OK)
        {
            // we do not need to store or send the entire GUID; it is sufficient to take one half and XOR it with the other half
            DWORD64* dw64 = (DWORD64*)&guid;
            *uid = dw64[0] ^ dw64[1];

            // try to store it
            DWORD createType;
            LONG res2 = NOHANDLES(RegCreateKeyEx(HKEY_CURRENT_USER, BUG_REPORTER_KEY, 0, NULL, REG_OPTION_NON_VOLATILE,
                                                 KEY_READ | KEY_WRITE, NULL, &hKey, &createType));
            if (res2 == ERROR_SUCCESS)
            {
                res2 = RegSetValueEx(hKey, BUG_REPORTER_UID, 0, REG_QWORD, (BYTE*)uid, sizeof(*uid));
                if (res2 != ERROR_SUCCESS)
                    *uid = 0; // on failure, return zero
                NOHANDLES(RegCloseKey(hKey));
            }
        }
    }
    if (hMutex != NULL)
    {
        ReleaseMutex(hMutex);
        NOHANDLES(CloseHandle(hMutex));
    }

    return TRUE;
}

BOOL SalmonSharedMemInit(CSalmonSharedMemory* mem)
{
    SECURITY_ATTRIBUTES sa; // enable handle inheritance to the child process (so they can work directly with our events)
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = TRUE;

    RtlFillMemory(mem, sizeof(CSalmonSharedMemory), 0);

    mem->Version = SALMON_SHARED_MEMORY_VERSION;
    // Salmon runs as a child process with bInheritHandles == TRUE, so it can access these handles directly
    mem->ProcessId = GetCurrentProcessId();
    mem->Process = NOHANDLES(OpenProcess(SYNCHRONIZE | PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, TRUE, mem->ProcessId));
    mem->Fire = NOHANDLES(CreateEvent(&sa, TRUE, FALSE, NULL));      // "nonsignaled" state, manual
    mem->Done = NOHANDLES(CreateEvent(&sa, TRUE, FALSE, NULL));      // "nonsignaled" state, manual
    mem->SetSLG = NOHANDLES(CreateEvent(&sa, TRUE, FALSE, NULL));    // "nonsignaled" state, manual
    mem->CheckBugs = NOHANDLES(CreateEvent(&sa, TRUE, FALSE, NULL)); // "nonsignaled" state, manual

#ifdef SAM_UAC_THIN_COPY_TEST
    // The test reporter may enumerate, remove or write reports. Confine its
    // entire report directory to the same disposable test executable folder.
    DWORD testLen = GetModuleFileNameA(NULL, mem->BugPath, sizeof(mem->BugPath));
    if (!testLen || testLen >= sizeof(mem->BugPath)) return FALSE;
    while (testLen && mem->BugPath[testLen - 1] != '\\') --testLen;
    if (!testLen) return FALSE;
    static const char suffix[] = "uac-test-reports";
    if (testLen + sizeof(suffix) > sizeof(mem->BugPath)) return FALSE;
    for (DWORD i = 0; i < sizeof(suffix); ++i) mem->BugPath[testLen + i] = suffix[i];
#else
    // the path for bug reports is now set to LOCAL_APPDATA, where Windows WER normally stores minidumps
    // we do not create the path immediately; we will create it only when a crash occurs
    if (SHGetFolderPath(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, mem->BugPath) == S_OK)
    {
        int len = lstrlen(mem->BugPath);
        if (len > 0 && mem->BugPath[len - 1] == '\\') // better check for a trailing backslash at the end of the path
            mem->BugPath[len - 1] = 0;
        int baseLen = lstrlen(mem->BugPath);
        if (baseLen + 18 < MAX_PATH)
        {
            lstrcpy(mem->BugPath + baseLen, "\\Open Samandarin");
            DWORD attr = GetFileAttributes(mem->BugPath);
            if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
            {
                lstrcpy(mem->BugPath + baseLen, "\\Open Salamander");
                attr = GetFileAttributes(mem->BugPath);
                if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0)
                    lstrcpy(mem->BugPath + baseLen, "\\Open Samandarin");
            }
        }
    }
#endif

    // base name for bug report files
    strcpy(mem->BugName, "AS" VERSINFO_SAL_SHORT_VERSION);
    mem->UseWindowsDarkMode = FALSE;
    mem->DarkModeText = GetSysColor(COLOR_BTNTEXT);
    mem->DarkModeBk = GetSysColor(COLOR_BTNFACE);

    return (mem->Process != NULL && mem->Fire != NULL && mem->Done != NULL && mem->SetSLG != NULL &&
            mem->CheckBugs != NULL && mem->BugPath[0] != 0);
}

void SalmonUpdateDarkModeConfig(CSalmonSharedMemory* mem)
{
    if (mem != NULL)
    {
        const DarkModeColors& colors = DarkModeGetColors();
        mem->UseWindowsDarkMode = DarkModeShouldUseDarkColors();
        mem->DarkModeText = colors.readableText;
        mem->DarkModeBk = colors.background;
    }
}

void SalmonUpdateDarkModeConfig()
{
    SalmonUpdateDarkModeConfig(SalmonSharedMemory);
}

void GetStartupSLGName(char* slgName, DWORD slgNameMax)
{
    // read the SLG name from the registry that is most likely to be used
    // in addition, while Salamander is running, a different option may be selected and subsequently changed
    // this only provides the default; if no record is found, return an empty string
    slgName[0] = 0;

    char keyName[MAX_PATH];
    sprintf(keyName, "%s\\%s", SalamanderConfigurationRoots[0], SALAMANDER_CONFIG_REG);
    HKEY hKey;
    LONG res = NOHANDLES(RegOpenKeyEx(HKEY_CURRENT_USER, keyName, 0, KEY_READ, &hKey));
    if (res == ERROR_SUCCESS)
    {
        DWORD gettedType;
        res = SalRegQueryValueEx(hKey, CONFIG_LANGUAGE_REG, 0, &gettedType, (BYTE*)slgName, &slgNameMax);
        if (res != ERROR_SUCCESS || gettedType != REG_SZ)
            slgName[0] = 0;
        RegCloseKey(hKey);
    }
}

BOOL SalmonStartProcess(const char* fileMappingName) //Configuration.LoadedSLGName
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    static char cmd[2 * SAL_MAX_PATH];
    static char rtlDir[SAL_MAX_PATH];
    static char oldCurDir[SAL_MAX_PATH];
    char slgName[MAX_PATH];
#define MAX_ENV_PATH 32766
    char envPATH[MAX_ENV_PATH];
    BOOL ret;

    HSalmonProcess = NULL;

    ret = FALSE;
    GetModuleFileName(NULL, cmd, SAL_MAX_PATH);
    *(strrchr(cmd, '\\') + 1) = 0;
    lstrcat(cmd, "utils\\salmon.exe");
    AddDoubleQuotesIfNeeded(cmd, 2 * SAL_MAX_PATH); // CreateProcess requires names with spaces to be enclosed in quotes; otherwise it tries different variants (see help)
    GetStartupSLGName(slgName, sizeof(slgName));
    wsprintf(cmd + strlen(cmd), " \"%s\" \"%s\"", fileMappingName, slgName); // slgName may be an empty string if the configuration does not exist
    memset(&si, 0, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);
    si.wShowWindow = SW_SHOWNORMAL;
    GetModuleFileName(NULL, rtlDir, SAL_MAX_PATH);
    *(strrchr(rtlDir, '\\') + 1) = 0;
    GetCurrentDirectory(SAL_MAX_PATH, oldCurDir);

    // another attempt to solve the problem before we split SALMON.EXE into EXE + DLL
    // extend the PATH environment variable for the child process (SALMON.EXE) by adding the RTL path.
    if (GetEnvironmentVariable("PATH", envPATH, MAX_ENV_PATH) != 0)
    {
        if (lstrlen(envPATH) + 2 + lstrlen(rtlDir) < MAX_ENV_PATH)
        {
            char newPATH[MAX_ENV_PATH];
            lstrcpy(newPATH, envPATH);
            lstrcat(newPATH, ";");
            lstrcat(newPATH, rtlDir);
            SetEnvironmentVariable("PATH", newPATH);
        }
        else
            envPATH[0] = 0;
    }
    else
        envPATH[0] = 0;

    // originally we only passed rtlDir into CreateProcess, but in some combinations with UAC, salmon.exe could not be started
    // because it could not see the RTL: https://forum.altap.cz/viewtopic.php?f=2&t=6957&p=26548#p26548
    // also try setting the current directory
    // if that does not help, we can try passing NULL to CreateProcess instead of rtlDir; according to MSDN, the current directory should then be inherited from the launching process
    SetCurrentDirectory(rtlDir);
    // EDIT 4/2014: I ran several tests with Support@bluesware.ch and chr.mue@gmail.com; see the emails
    // I can see two possible solutions: extend the PATH environment variable for the child process so it includes SALRTL.
    // The second option is to split SALMON.EXE into an EXE without RTL and a DLL with the implicitly linked RTL. Before loading SALMON.DLL
    // the running SALMON.EXE could set the current directory and load SALMON.DLL at runtime, which should hopefully work.
    // ----
    // On my computer each of the three path-setting strategies works independently (ENV PATH, SetCurrentDirectory, and the rtlDir parameter in the CreateProcess call)
    if (NOHANDLES(CreateProcess(NULL, cmd, NULL, NULL, TRUE, // bInheritHandles == TRUE, the event handles must be passed on!
                                CREATE_DEFAULT_ERROR_MODE | HIGH_PRIORITY_CLASS, NULL,
                                rtlDir, &si, &pi)))
    {
        HSalmonProcess = pi.hProcess;                           // store the Salmon process handle so we can tell that it is still alive
        AllowSetForegroundWindow(SalGetProcessId(pi.hProcess)); // allow Salmon to bring itself to the foreground above us
        //NOHANDLES(CloseHandle(pi.hProcess)); // let them leak; they would be the last handles released before the process ends anyway
        //NOHANDLES(CloseHandle(pi.hThread));
        ret = TRUE;
    }
    SetCurrentDirectory(oldCurDir);
    if (envPATH[0] != 0)
        SetEnvironmentVariable("PATH", envPATH);
    return ret;
}

//BOOL IsSalmonRunning()
//{
//  if (HSalmonProcess != NULL)
//  {
//    DWORD waitRet = WaitForSingleObject(HSalmonProcess, 0);
//    return waitRet == WAIT_TIMEOUT;
//  }
//  return FALSE;
//}

// We want to be notified about SEH exceptions even on x64 Windows 7 SP1 and newer
// http://blog.paulbetts.org/index.php/2010/07/20/the-case-of-the-disappearing-onload-exception-user-mode-callback-exceptions-in-x64/
// http://connect.microsoft.com/VisualStudio/feedback/details/550944/hardware-exceptions-on-x64-machines-are-silently-caught-in-wndproc-messages
// http://support.microsoft.com/kb/976038
void EnableExceptionsOn64()
{
    typedef BOOL(WINAPI * FSetProcessUserModeExceptionPolicy)(DWORD dwFlags);
    typedef BOOL(WINAPI * FGetProcessUserModeExceptionPolicy)(LPDWORD dwFlags);
    typedef BOOL(WINAPI * FIsWow64Process)(HANDLE, PBOOL);
#define PROCESS_CALLBACK_FILTER_ENABLED 0x1

    HINSTANCE hDLL = LoadLibrary("KERNEL32.DLL");
    if (hDLL != NULL)
    {
        FIsWow64Process isWow64 = (FIsWow64Process)GetProcAddress(hDLL, "IsWow64Process");                                                      // Min: XP SP2
        FSetProcessUserModeExceptionPolicy set = (FSetProcessUserModeExceptionPolicy)GetProcAddress(hDLL, "SetProcessUserModeExceptionPolicy"); // Min: Vista with hotfix
        FGetProcessUserModeExceptionPolicy get = (FGetProcessUserModeExceptionPolicy)GetProcAddress(hDLL, "GetProcessUserModeExceptionPolicy"); // Min: Vista with hotfix
        if (isWow64 != NULL && set != NULL && get != NULL)
        {
            BOOL bIsWow64;
            if (isWow64(GetCurrentProcess(), &bIsWow64) && bIsWow64)
            {
                DWORD dwFlags;
                if (get(&dwFlags))
                    set(dwFlags & ~PROCESS_CALLBACK_FILTER_ENABLED);
            }
        }
        FreeLibrary(hDLL);
    }
}

BOOL SalmonInit()
{
    EnableExceptionsOn64();

    SalmonSharedMemory = NULL;
    char salmonFileMappingName[SALMON_FILEMAPPIN_NAME_SIZE];
    // allocation of shared space in pagefile.sys
    DWORD ti = (GetTickCount() >> 3) & 0xFFF;
    while (TRUE) // search for a unique name for the file mapping
    {
        wsprintf(salmonFileMappingName, "Salmon%X", ti++);
        SalmonFileMapping = NOHANDLES(CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, // FIXME_X64 are we passing incompatible x86/x64 data?
                                                        sizeof(CSalmonSharedMemory), salmonFileMappingName));
        if (SalmonFileMapping == NULL || GetLastError() != ERROR_ALREADY_EXISTS)
            break;
        NOHANDLES(CloseHandle(SalmonFileMapping));
    }
    if (SalmonFileMapping != NULL)
    {
        SalmonSharedMemory = (CSalmonSharedMemory*)NOHANDLES(MapViewOfFile(SalmonFileMapping, FILE_MAP_WRITE, 0, 0, 0)); // FIXME_X64 are we passing incompatible x86/x64 data?
        if (SalmonSharedMemory != NULL)
        {
            ZeroMemory(SalmonSharedMemory, sizeof(CSalmonSharedMemory));
            if (SalmonSharedMemInit(SalmonSharedMemory))
            {
                SalmonGetBugReportUID(&SalmonSharedMemory->UID);

                // if Salmon cannot be started, still return TRUE — the problem will be reported later after the SLG is loaded
                SalmonStartProcess(salmonFileMappingName);
                return TRUE;
            }
        }
    }
    // a critical (and unexpected) error occurred; block Salamander start-up and show the message in English (the SLG is not loaded)
    return FALSE;
}

// the notification that Salmon is not running only needs to be shown once
static BOOL SalmonNotRunningReported = FALSE;

void SalmonSetSLG(const char* slgName)
{
    ResetEvent(SalmonSharedMemory->Done);

    SalmonUpdateDarkModeConfig();
    strcpy(SalmonSharedMemory->SLGName, slgName);
    SetEvent(SalmonSharedMemory->SetSLG);

    // wait for Salmon to signal that it has processed the task (event Done) or in case Salmon was terminated
    HANDLE arr[2];
    arr[0] = HSalmonProcess;
    arr[1] = SalmonSharedMemory->Done;
    DWORD waitRet = WaitForMultipleObjects(2, arr, FALSE, INFINITE);
    if (waitRet != WAIT_OBJECT_0 + 1) // Salmon exited or something went wrong in the communication
    {
        if (!SalmonNotRunningReported && HLanguage != NULL)
        {
            MessageBox(NULL, LoadStr(IDS_SALMON_NOT_RUNNING), SALAMANDER_TEXT_VERSION, MB_OK | MB_ICONERROR);
            SalmonNotRunningReported = TRUE;
        }
    }
    ResetEvent(SalmonSharedMemory->Done);
}

void SalmonSetProfileId(const wchar_t* profileId)
{
    if (SalmonSharedMemory == NULL)
        return;
    if (profileId == NULL)
        SalmonSharedMemory->ProfileId[0] = 0;
    else
        wcsncpy_s(SalmonSharedMemory->ProfileId, profileId, _TRUNCATE);
}

void SalmonCheckBugs()
{
    ResetEvent(SalmonSharedMemory->Done);
    SalmonUpdateDarkModeConfig();
    SetEvent(SalmonSharedMemory->CheckBugs);

    // wait for Salmon to signal that it has processed the task (event Done) or in case Salmon was terminated
    HANDLE arr[2];
    arr[0] = HSalmonProcess;
    arr[1] = SalmonSharedMemory->Done;
    DWORD waitRet = WaitForMultipleObjects(2, arr, FALSE, INFINITE);
    if (waitRet != WAIT_OBJECT_0 + 1) // Salmon exited or something went wrong in the communication
    {
        if (!SalmonNotRunningReported && HLanguage != NULL)
        {
            MessageBox(NULL, LoadStr(IDS_SALMON_NOT_RUNNING), SALAMANDER_TEXT_VERSION, MB_OK | MB_ICONERROR);
            SalmonNotRunningReported = TRUE;
        }
    }
    ResetEvent(SalmonSharedMemory->Done);
}

BOOL SalmonFireAndWait(const EXCEPTION_POINTERS* e, char* bugReportPath)
{
    // The drive free-space helper process starts without salmon (see MyEntryPoint).
    if (SalmonSharedMemory == NULL)
        return FALSE;
    SalmonUpdateDarkModeConfig();
    SalmonSharedMemory->ThreadId = GetCurrentThreadId();
    SalmonSharedMemory->ExceptionRecord = *e->ExceptionRecord;
    SalmonSharedMemory->ContextRecord = *e->ContextRecord;
    SetEvent(SalmonSharedMemory->Fire);

    // wait for Salmon to signal that it has processed the task (event Done) or in case Salmon was terminated
    HANDLE arr[2];
    arr[0] = HSalmonProcess;
    arr[1] = SalmonSharedMemory->Done;
    WaitForMultipleObjects(2, arr, FALSE, INFINITE);
    ResetEvent(SalmonSharedMemory->Done);

    strcpy(bugReportPath, SalmonSharedMemory->BugPath);
    SalPathAppend(bugReportPath, SalmonSharedMemory->BaseName, MAX_PATH);
    strcat(bugReportPath, ".TXT");

    return TRUE;
}
