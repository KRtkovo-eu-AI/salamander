// SPDX-FileCopyrightText: 2023 Open Salamander Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-03 | Reuse one checksum session across Same Files candidates. | Repeated provider setup and buffer allocation dominated scans with many same-size files. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Normalize checksum service paths and reject files that change size. | Relative paths must work in both providers, and a partial hash must not be reported as a full-file digest. | | openrouter/openai/gpt-6-luna-pro |

#include "precomp.h"
#include "checksum.rh"
#include "checksum.rh2"
#include "lang\lang.rh"
#include "checksum.h"
#include "checksum_service.h"
#include "misc.h"
#include "dialogs.h"
#include "../../darkmode.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <new>
#include <string>
#include <vector>

// ****************************************************************************

HINSTANCE DLLInstance = NULL; // handle to the SPL - language-independent resources
HINSTANCE HLanguage = NULL;   // handle to the SLG - language-dependent resources

// plugin interface object, its methods are called from Salamander
CPluginInterface PluginInterface;
// the CPluginInterface part used for menu extensions
CPluginInterfaceForMenuExt InterfaceForMenuExt;
// Salamander general interface - valid from startup until the plugin shuts down
CSalamanderGeneralAbstract* SalamanderGeneral = NULL;
// SHA1 interface from Salamander
CSalamanderCryptAbstract* SalamanderCrypt = NULL;
// interface for convenient file work
CSalamanderSafeFileAbstract* SalamanderSafeFile = NULL;
// variable definition for "dbg.h"
CSalamanderDebugAbstract* SalamanderDebug = NULL;
// variable definition for "spl_com.h"
int SalamanderVersion = 0;
// Salamander GUI interface
CSalamanderGUIAbstract* SalamanderGUI;

SConfig Config = {
    HT_MD5,                                      // HashType - the default format for SaveAs
    {662, 301, 230, 80, 80, 229, 279, 430, 860}, // CalcDlgWidths
    {433, 301, 230, 80, 80},                     // VerDlgWidths
    {
        // Register all known algorthms here
        {HT_CRC, true, IDS_COLUMN_CRC, IDS_COPYTOCBOARD_CRC, IDS_SAVE_FILTER_CRC, IDS_VERIFY_CRC, _T(".sfv"), "CRC", CRCFactory},
        {HT_MD5, true, IDS_COLUMN_MD5, IDS_COPYTOCBOARD_MD5, IDS_SAVE_FILTER_MD5, IDS_VERIFY_MD5, _T(".md5"), "MD5", MD5Factory},
        {HT_SHA1, true, IDS_COLUMN_SHA1, IDS_COPYTOCBOARD_SHA1, IDS_SAVE_FILTER_SHA1, IDS_VERIFY_SHA1, _T(".sha1"), "SHA1", SHA1Factory},
        {HT_SHA256, true, IDS_COLUMN_SHA256, IDS_COPYTOCBOARD_SHA256, IDS_SAVE_FILTER_SHA256, IDS_VERIFY_SHA256, _T(".sha256"), "SHA256", SHA256Factory},
        {HT_SHA512, true, IDS_COLUMN_SHA512, IDS_COPYTOCBOARD_SHA512, IDS_SAVE_FILTER_SHA512, IDS_VERIFY_SHA512, _T(".sha512"), "SHA512", SHA512Factory}}};

// Current config version
#define CURRENT_CONFIG_VERSION 1 // AS 2.52b1 with CRC/MD5/SHA1/SHA256 columns

static const char* CONFIG_VERSION = "Version";
static const char* CONFIG_HASHTYPE = "Hash Type";
static const char* CONFIG_CALCDLGWIDTHS = "Dialog Size 1";
static const char* CONFIG_VERDLGWIDTHS = "Dialog Size 2";

// ****************************************************************************

namespace
{
HBRUSH ChecksumDarkModeDialogBrush = NULL;
COLORREF ChecksumDarkModeDialogBrushColor = CLR_INVALID;
BOOL ChecksumHostPolicyKnown = FALSE;
BOOL ChecksumHostUseWindowsDarkMode = FALSE;
COLORREF ChecksumHostSchemeText = CLR_INVALID;
COLORREF ChecksumHostSchemeBackground = CLR_INVALID;
DWORD ChecksumMainThreadId = 0;

HBRUSH ChecksumGetDarkModeDialogBrush(COLORREF background)
{
    if (ChecksumDarkModeDialogBrush == NULL || ChecksumDarkModeDialogBrushColor != background)
    {
        if (ChecksumDarkModeDialogBrush != NULL)
            DeleteObject(ChecksumDarkModeDialogBrush);
        ChecksumDarkModeDialogBrush = CreateSolidBrush(background);
        ChecksumDarkModeDialogBrushColor = background;
    }
    return ChecksumDarkModeDialogBrush;
}

void ReleaseChecksumDarkModeResources()
{
    if (ChecksumDarkModeDialogBrush != NULL)
    {
        DeleteObject(ChecksumDarkModeDialogBrush);
        ChecksumDarkModeDialogBrush = NULL;
        ChecksumDarkModeDialogBrushColor = CLR_INVALID;
    }
}
}

BOOL ChecksumCanQueryHostDarkMode()
{
    return SalamanderGeneral != NULL &&
           ChecksumMainThreadId != 0 &&
           GetCurrentThreadId() == ChecksumMainThreadId;
}

void RefreshChecksumDarkModeFromHost()
{
    // Checksum calculate/verify dialogs run on worker UI threads. Salamander host
    // configuration APIs are main-thread-only, so worker dialogs must use this
    // cached snapshot instead of querying the host directly.
    if (!ChecksumCanQueryHostDarkMode())
        return;

    BOOL useWindowsDarkMode = FALSE;
    if (SalamanderGeneral->GetConfigParameter(SALCFG_USEWINDOWSDARKMODE,
                                              &useWindowsDarkMode,
                                              sizeof(useWindowsDarkMode),
                                              NULL))
    {
        ChecksumHostPolicyKnown = TRUE;
        ChecksumHostUseWindowsDarkMode = useWindowsDarkMode;
    }

    if (ChecksumHostPolicyKnown && ChecksumHostUseWindowsDarkMode)
    {
        ChecksumHostSchemeText = SalamanderGeneral->GetCurrentColor(SALCOL_ITEM_FG_NORMAL);
        ChecksumHostSchemeBackground = SalamanderGeneral->GetCurrentColor(SALCOL_ITEM_BK_NORMAL);
    }
}

BOOL ChecksumShouldUseWindowsDarkMode()
{
    return ChecksumHostPolicyKnown && ChecksumHostUseWindowsDarkMode;
}

void ConfigureChecksumDarkModeFromHost()
{
    RefreshChecksumDarkModeFromHost();

    const BOOL useWindowsDarkMode = ChecksumShouldUseWindowsDarkMode();
    const COLORREF fallbackText = GetSysColor(COLOR_BTNTEXT);
    const COLORREF fallbackBackground = GetSysColor(COLOR_BTNFACE);
    COLORREF text = fallbackText;
    COLORREF background = fallbackBackground;

    if (useWindowsDarkMode && ChecksumHostSchemeText != CLR_INVALID && ChecksumHostSchemeBackground != CLR_INVALID)
    {
        text = ChecksumHostSchemeText;
        background = ChecksumHostSchemeBackground;
    }

    const COLORREF readableText = DarkModeEnsureReadableForeground(text, background);
    HBRUSH dialogBrush = ChecksumGetDarkModeDialogBrush(background);
    DarkModeSetConfiguredColors(text, background, fallbackText, fallbackBackground);
    DarkModeConfigureDialogColors(readableText, background, dialogBrush);
    DarkModeSetEnabled(useWindowsDarkMode != FALSE);
}

void ApplyChecksumDarkMode(HWND hwnd)
{
    ConfigureChecksumDarkModeFromHost();
    if (hwnd != NULL)
    {
        DarkModeApplyWindow(hwnd);
        DarkModeRefreshTitleBar(hwnd);
        DarkModeApplyTree(hwnd);
    }
}

BOOL ApplyChecksumDarkModeIfSelected(HWND hwnd)
{
    if (!ChecksumShouldUseWindowsDarkMode())
        return FALSE;

    ApplyChecksumDarkMode(hwnd);
    return TRUE;
}

BOOL HandleChecksumDarkCtlColor(UINT uMsg, WPARAM wParam, LPARAM lParam, INT_PTR* result)
{
    if (!ChecksumShouldUseWindowsDarkMode())
        return FALSE;

    ConfigureChecksumDarkModeFromHost();
    LRESULT brush = 0;
    if (DarkModeHandleCtlColor(uMsg, wParam, lParam, brush))
    {
        *result = (INT_PTR)brush;
        return TRUE;
    }
    return FALSE;
}

// ****************************************************************************

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        DLLInstance = hinstDLL;
        InitCommonControls();
    }
    return TRUE; // DLL can be loaded
}

char* LoadStr(int resID)
{
    return SalamanderGeneral->LoadStr(HLanguage, resID);
}

//****************************************************************************

int WINAPI SalamanderPluginGetReqVer()
{
    return LAST_VERSION_OF_SALAMANDER;
}

// ****************************************************************************

void WINAPI HTMLHelpCallback(HWND hWindow, UINT helpID)
{
    SalamanderGeneral->OpenHtmlHelp(hWindow, HHCDisplayContext, helpID, FALSE);
}

CPluginInterfaceAbstract* WINAPI SalamanderPluginEntry(CSalamanderPluginEntryAbstract* salamander)
{
    // configure SalamanderDebug for "dbg.h"
    SalamanderDebug = salamander->GetSalamanderDebug();
    // configure SalamanderVersion for "spl_com.h"
    SalamanderVersion = salamander->GetVersion();

    HANDLES_CAN_USE_TRACE();

    CALL_STACK_MESSAGE1("SalamanderPluginEntry()");

    // this plugin is designed for the current Salamander version and newer - verify that
    if (SalamanderVersion < LAST_VERSION_OF_SALAMANDER)
    { // reject older versions
        MessageBox(salamander->GetParentWindow(),
                   REQUIRE_LAST_VERSION_OF_SALAMANDER,
                   "Checksum" /* do not translate! */, MB_OK | MB_ICONERROR);
        return NULL;
    }

    // load the language module (.slg)
    HLanguage = salamander->LoadLanguageModule(salamander->GetParentWindow(), "Checksum" /* do not translate! */);
    if (HLanguage == NULL)
        return NULL;

    // obtain the general Salamander interface
    SalamanderGeneral = salamander->GetSalamanderGeneral();
    ChecksumMainThreadId = GetCurrentThreadId();
    SalamanderSafeFile = salamander->GetSalamanderSafeFile();
    SalamanderGUI = salamander->GetSalamanderGUI();
    SalamanderCrypt = SalamanderGeneral->GetSalamanderCrypt();
    RefreshChecksumDarkModeFromHost();

    // set the help file name
    SalamanderGeneral->SetHelpFileName("checksum.chm");

    InitializeWinLib("Checksum" /* do not translate! */, DLLInstance, SalamanderGeneral);

    SetupWinLibHelp(HTMLHelpCallback);

    // set the basic information about the plugin
    salamander->SetBasicPluginData(LoadStr(IDS_PLUGINNAME),
                                   FUNCTION_CONFIGURATION | FUNCTION_LOADSAVECONFIGURATION,
                                   VERSINFO_VERSION_NO_PLATFORM,
                                   VERSINFO_COPYRIGHT,
                                   LoadStr(IDS_PLUGIN_DESCRIPTION),
                                   "Checksum" /* do not translate! */);

    salamander->SetPluginHomePageURL("samandarin.net");

    return &PluginInterface;
}

namespace
{
const DWORD ChecksumServiceAlgorithmMasks[HT_COUNT] = {
    SalamanderChecksumCrc32,
    SalamanderChecksumMd5,
    SalamanderChecksumSha1,
    SalamanderChecksumSha256,
    SalamanderChecksumSha512};

const int ChecksumServiceDigestSizes[HT_COUNT] = {4, 16, 20, 32, 64};

const THashFactory ChecksumServiceFactories[HT_COUNT] = {
    CRCFactory,
    MD5Factory,
    SHA1Factory,
    SHA256Factory,
    SHA512Factory};

BYTE* ChecksumServiceDigest(SalamanderChecksumHashResultV1* result, int index)
{
    switch (index)
    {
    case HT_CRC: return result->Crc32;
    case HT_MD5: return result->Md5;
    case HT_SHA1: return result->Sha1;
    case HT_SHA256: return result->Sha256;
    case HT_SHA512: return result->Sha512;
    default: return NULL;
    }
}

std::wstring ChecksumServiceIoPath(const wchar_t* path)
{
    std::wstring value(path != NULL ? path : L"");
    for (size_t index = 0; index < value.size(); ++index)
    {
        if (value[index] == L'/')
            value[index] = L'\\';
    }
    if (value.compare(0, 4, L"\\\\?\\") == 0)
        return value;

    const BOOL uncPath = value.compare(0, 2, L"\\\\") == 0;
    const BOOL absoluteDrivePath = value.size() >= 3 && value[1] == L':' &&
                                   value[2] == L'\\';
    if (!uncPath && !absoluteDrivePath)
    {
        std::vector<wchar_t> fullPath(32768, L'\0');
        const DWORD count = GetFullPathNameW(
            value.c_str(), static_cast<DWORD>(fullPath.size()), &fullPath[0], NULL);
        if (count == 0 || count >= fullPath.size())
            return std::wstring();
        value.assign(&fullPath[0], count);
    }

    if (value.compare(0, 2, L"\\\\") == 0)
        return L"\\\\?\\UNC\\" + value.substr(2);
    return L"\\\\?\\" + value;
}

DWORD HashFileWithChecksumAlgorithms(
    const wchar_t* path,
    DWORD algorithms,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext)
{
    const DWORD supported = SalamanderChecksumCrc32 | SalamanderChecksumMd5 |
                            SalamanderChecksumSha1 | SalamanderChecksumSha256 |
                            SalamanderChecksumSha512;
    if (path == NULL || path[0] == L'\0' || result == NULL || algorithms == 0 ||
        (algorithms & ~supported) != 0 || result->StructSize < sizeof(*result))
        return ERROR_INVALID_PARAMETER;

    std::memset(result, 0, sizeof(*result));
    result->StructSize = sizeof(*result);

    const std::wstring ioPath = ChecksumServiceIoPath(path);
    if (ioPath.empty())
        return ERROR_INVALID_NAME;

    HANDLE file = CreateFileW(ioPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();

    DWORD error = ERROR_SUCCESS;
    std::unique_ptr<CHashAlgo> calculators[HT_COUNT];
    try
    {
        LARGE_INTEGER fileSize = {};
        if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 0)
        {
            error = GetLastError();
            if (error == ERROR_SUCCESS)
                error = ERROR_READ_FAULT;
        }
        else
        {
            result->FileSize = static_cast<ULONGLONG>(fileSize.QuadPart);
            for (int index = 0; index < HT_COUNT && error == ERROR_SUCCESS; ++index)
            {
                if ((algorithms & ChecksumServiceAlgorithmMasks[index]) == 0)
                    continue;
                calculators[index].reset(ChecksumServiceFactories[index]());
                if (calculators[index].get() == NULL)
                    error = ERROR_NOT_ENOUGH_MEMORY;
                else if (!calculators[index]->Init())
                    error = ERROR_GEN_FAILURE;
            }

            std::vector<char> buffer(1024 * 1024);
            ULONGLONG done = 0;
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, 0, result->FileSize))
                error = ERROR_CANCELLED;
            while (error == ERROR_SUCCESS && done < result->FileSize)
            {
                const DWORD ask = static_cast<DWORD>(std::min<ULONGLONG>(
                    buffer.size(), result->FileSize - done));
                DWORD read = 0;
                if (!ReadFile(file, &buffer[0], ask, &read, NULL))
                {
                    error = GetLastError();
                    if (error == ERROR_SUCCESS)
                        error = ERROR_READ_FAULT;
                    break;
                }
                if (read == 0)
                {
                    error = ERROR_READ_FAULT;
                    break;
                }
                for (int index = 0; index < HT_COUNT; ++index)
                {
                    if (calculators[index].get() != NULL &&
                        !calculators[index]->Update(&buffer[0], read))
                    {
                        error = ERROR_GEN_FAILURE;
                        break;
                    }
                }
                done += read;
                if (error == ERROR_SUCCESS && progress != NULL &&
                    !progress(progressContext, done, result->FileSize))
                    error = ERROR_CANCELLED;
            }

            if (error == ERROR_SUCCESS)
            {
                LARGE_INTEGER finalSize = {};
                if (!GetFileSizeEx(file, &finalSize))
                {
                    error = GetLastError();
                    if (error == ERROR_SUCCESS)
                        error = ERROR_READ_FAULT;
                }
                else if (finalSize.QuadPart != fileSize.QuadPart)
                    error = ERROR_FILE_INVALID;
            }

            if (error == ERROR_SUCCESS)
            {
                for (int index = 0; index < HT_COUNT; ++index)
                {
                    if (calculators[index].get() == NULL)
                        continue;
                    BYTE* digest = ChecksumServiceDigest(result, index);
                    if (!calculators[index]->Finalize() ||
                        calculators[index]->GetDigest(
                            reinterpret_cast<char*>(digest),
                            static_cast<DWORD>(ChecksumServiceDigestSizes[index])) !=
                            ChecksumServiceDigestSizes[index])
                    {
                        error = ERROR_GEN_FAILURE;
                        break;
                    }
                }
            }
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, result->FileSize, result->FileSize))
                error = ERROR_CANCELLED;
        }
    }
    catch (const std::bad_alloc&)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
    }
    catch (...)
    {
        error = ERROR_GEN_FAILURE;
    }
    CloseHandle(file);
    if (error != ERROR_SUCCESS)
        result->FileSize = 0;
    return error;
}
struct ChecksumHasherSession
{
    DWORD Algorithms;
    std::unique_ptr<CHashAlgo> Calculators[HT_COUNT];
    std::vector<char> Buffer;

    explicit ChecksumHasherSession(DWORD algorithms)
        : Algorithms(algorithms), Buffer(1024 * 1024)
    {
    }
};

DWORD HashFileWithChecksumHasher(
    ChecksumHasherSession* session,
    const wchar_t* path,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext)
{
    const DWORD supported = SalamanderChecksumCrc32 | SalamanderChecksumMd5 |
                            SalamanderChecksumSha1 | SalamanderChecksumSha256 |
                            SalamanderChecksumSha512;
    if (session == NULL || path == NULL || path[0] == L'\0' || result == NULL ||
        session->Algorithms == 0 ||
        (session->Algorithms & ~supported) != 0 ||
        result->StructSize < sizeof(*result))
        return ERROR_INVALID_PARAMETER;

    std::memset(result, 0, sizeof(*result));
    result->StructSize = sizeof(*result);

    const std::wstring ioPath = ChecksumServiceIoPath(path);
    if (ioPath.empty())
        return ERROR_INVALID_NAME;

    HANDLE file = CreateFileW(ioPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL,
                              OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();

    DWORD error = ERROR_SUCCESS;
    try
    {
        LARGE_INTEGER fileSize = {};
        if (!GetFileSizeEx(file, &fileSize) || fileSize.QuadPart < 0)
        {
            error = GetLastError();
            if (error == ERROR_SUCCESS)
                error = ERROR_READ_FAULT;
        }
        else
        {
            result->FileSize = static_cast<ULONGLONG>(fileSize.QuadPart);
            for (int index = 0; index < HT_COUNT && error == ERROR_SUCCESS; ++index)
            {
                if ((session->Algorithms & ChecksumServiceAlgorithmMasks[index]) == 0)
                    continue;
                session->Calculators[index].reset(ChecksumServiceFactories[index]());
                if (session->Calculators[index].get() == NULL)
                    error = ERROR_NOT_ENOUGH_MEMORY;
                else if (!session->Calculators[index]->Init())
                    error = ERROR_GEN_FAILURE;
            }

            ULONGLONG done = 0;
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, 0, result->FileSize))
                error = ERROR_CANCELLED;
            while (error == ERROR_SUCCESS && done < result->FileSize)
            {
                const DWORD ask = static_cast<DWORD>(std::min<ULONGLONG>(
                    session->Buffer.size(), result->FileSize - done));
                DWORD read = 0;
                if (!ReadFile(file, &session->Buffer[0], ask, &read, NULL))
                {
                    error = GetLastError();
                    if (error == ERROR_SUCCESS)
                        error = ERROR_READ_FAULT;
                    break;
                }
                if (read == 0)
                {
                    error = ERROR_READ_FAULT;
                    break;
                }
                for (int index = 0; index < HT_COUNT; ++index)
                {
                    if (session->Calculators[index].get() != NULL &&
                        !session->Calculators[index]->Update(&session->Buffer[0], read))
                    {
                        error = ERROR_GEN_FAILURE;
                        break;
                    }
                }
                done += read;
                if (error == ERROR_SUCCESS && progress != NULL &&
                    !progress(progressContext, done, result->FileSize))
                    error = ERROR_CANCELLED;
            }

            if (error == ERROR_SUCCESS)
            {
                LARGE_INTEGER finalSize = {};
                if (!GetFileSizeEx(file, &finalSize))
                {
                    error = GetLastError();
                    if (error == ERROR_SUCCESS)
                        error = ERROR_READ_FAULT;
                }
                else if (finalSize.QuadPart != fileSize.QuadPart)
                    error = ERROR_FILE_INVALID;
            }

            if (error == ERROR_SUCCESS)
            {
                for (int index = 0; index < HT_COUNT; ++index)
                {
                    if (session->Calculators[index].get() == NULL)
                        continue;
                    BYTE* digest = ChecksumServiceDigest(result, index);
                    if (!session->Calculators[index]->Finalize() ||
                        session->Calculators[index]->GetDigest(
                            reinterpret_cast<char*>(digest),
                            static_cast<DWORD>(ChecksumServiceDigestSizes[index])) !=
                            ChecksumServiceDigestSizes[index])
                    {
                        error = ERROR_GEN_FAILURE;
                        break;
                    }
                }
            }
            if (error == ERROR_SUCCESS && progress != NULL &&
                !progress(progressContext, result->FileSize, result->FileSize))
                error = ERROR_CANCELLED;
        }
    }
    catch (const std::bad_alloc&)
    {
        error = ERROR_NOT_ENOUGH_MEMORY;
    }
    catch (...)
    {
        error = ERROR_GEN_FAILURE;
    }
    CloseHandle(file);
    if (error != ERROR_SUCCESS)
        result->FileSize = 0;
    return error;
}
} // namespace

extern "C" void* WINAPI SalamanderChecksumCreateHasherV1(DWORD algorithms)
{
    const DWORD supported = SalamanderChecksumCrc32 | SalamanderChecksumMd5 |
                            SalamanderChecksumSha1 | SalamanderChecksumSha256 |
                            SalamanderChecksumSha512;
    if (algorithms == 0 || (algorithms & ~supported) != 0)
        return NULL;
#ifdef new
#undef new
#define RESTORE_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#endif
    ChecksumHasherSession* session = new (std::nothrow) ChecksumHasherSession(algorithms);
#ifdef RESTORE_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#define new new (_NORMAL_BLOCK, __FILE__, __LINE__)
#undef RESTORE_CHECKSUM_SESSION_DEBUG_NEW_MACRO
#endif
    return session;
}

extern "C" DWORD WINAPI SalamanderChecksumHashFileV2(
    void* session,
    const wchar_t* path,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext)
{
    return HashFileWithChecksumHasher(
        static_cast<ChecksumHasherSession*>(session), path, result, progress,
        progressContext);
}

extern "C" void WINAPI SalamanderChecksumDestroyHasherV1(void* session)
{
    delete static_cast<ChecksumHasherSession*>(session);
}

extern "C" DWORD WINAPI SalamanderChecksumHashFileV1(
    const wchar_t* path,
    DWORD algorithms,
    SalamanderChecksumHashResultV1* result,
    SalamanderChecksumProgressCallbackV1 progress,
    void* progressContext)
{
    return HashFileWithChecksumAlgorithms(
        path, algorithms, result, progress, progressContext);
}

// ****************************************************************************
//
//  CPluginInterface
//

void CPluginInterface::About(HWND parent)
{
    char buf[1000];
    _snprintf_s(buf, _TRUNCATE,
                "%s " VERSINFO_VERSION "\n\n" VERSINFO_COPYRIGHT "\n\n"
                "%s",
                LoadStr(IDS_PLUGINNAME),
                LoadStr(IDS_PLUGIN_DESCRIPTION));
    SalamanderGeneral->SalMessageBox(parent, buf, LoadStr(IDS_ABOUTTITLE), MB_OK | MB_ICONINFORMATION);
}

BOOL CPluginInterface::Release(HWND parent, BOOL force)
{
    CALL_STACK_MESSAGE2("CPluginInterface::Release(, %d)", force);
    BOOL ret = ModelessQueue.Empty();
    if (!ret)
    {
        ret = ModelessQueue.CloseAllWindows(force) || force;
    }
    if (ret)
    {
        if (!ThreadQueue.KillAll(force) && !force)
            ret = FALSE;
        else
        {
            ReleaseChecksumDarkModeResources();
            ReleaseWinLib(DLLInstance);
        }
    }
    return ret;
}

void CPluginInterface::LoadConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
{
    CALL_STACK_MESSAGE1("CPluginInterface::LoadConfiguration(, ,)");
    if (regKey != NULL)
    {
        DWORD v;

        v = HT_MD5;
        if (registry->GetValue(regKey, CONFIG_HASHTYPE, REG_DWORD, &v, sizeof(DWORD)))
        {
            Config.HashType = (eHASH_TYPE)v;
            if (Config.HashType >= HT_COUNT)
                Config.HashType = HT_MD5; // Sanity check
        }

        // Ignore old config from the non-SHA1 era
        if (registry->GetValue(regKey, CONFIG_VERSION, REG_DWORD, &v, sizeof(DWORD)))
        {
            registry->GetValue(regKey, CONFIG_CALCDLGWIDTHS, REG_BINARY, Config.CalcDlgWidths, sizeof(Config.CalcDlgWidths));
        }
        registry->GetValue(regKey, CONFIG_VERDLGWIDTHS, REG_BINARY, Config.VerDlgWidths, sizeof(Config.VerDlgWidths));

        int i;
        for (i = 0; i < HT_COUNT; i++)
            registry->GetValue(regKey, Config.HashInfo[i].sRegID, REG_DWORD, &Config.HashInfo[i].bCalculate, sizeof(DWORD));
    }
}

void CPluginInterface::SaveConfiguration(HWND parent, HKEY regKey, CSalamanderRegistryAbstract* registry)
{
    CALL_STACK_MESSAGE1("CPluginInterface::SaveConfiguration(, ,)");

    DWORD v = CURRENT_CONFIG_VERSION;
    registry->SetValue(regKey, CONFIG_VERSION, REG_DWORD, &v, sizeof(DWORD));
    v = Config.HashType;
    registry->SetValue(regKey, CONFIG_HASHTYPE, REG_DWORD, &v, sizeof(DWORD));
    registry->SetValue(regKey, CONFIG_CALCDLGWIDTHS, REG_BINARY, Config.CalcDlgWidths, sizeof(Config.CalcDlgWidths));
    registry->SetValue(regKey, CONFIG_VERDLGWIDTHS, REG_BINARY, Config.VerDlgWidths, sizeof(Config.VerDlgWidths));

    int i;
    for (i = 0; i < HT_COUNT; i++)
        registry->SetValue(regKey, Config.HashInfo[i].sRegID, REG_DWORD, &Config.HashInfo[i].bCalculate, sizeof(DWORD));
}

INT_PTR
OnConfiguration(HWND hParent)
{
    static bool bInConfiguration = false;

    if (bInConfiguration)
    {
        SalamanderGeneral->SalMessageBox(hParent, LoadStr(IDS_CONFIG_CONFLICT),
                                         LoadStr(IDS_PLUGINNAME), MB_ICONINFORMATION | MB_OK);
        return IDCANCEL;
    }

    RefreshChecksumDarkModeFromHost();
    ConfigureChecksumDarkModeFromHost();

    bInConfiguration = true;
    CConfigurationDialog dlg(hParent);
    INT_PTR ret = dlg.Execute();
    bInConfiguration = false;

    return ret;
}

void CPluginInterface::Configuration(HWND hParent)
{
    OnConfiguration(hParent);
}

void CPluginInterface::Connect(HWND parent, CSalamanderConnectAbstract* salamander)
{
    CALL_STACK_MESSAGE1("CPluginInterface::Connect(,)");

    /* used by the export_mnu.py script, which generates salmenu.mnu for Translator
   keep it in sync with the salamander->AddMenuItem() calls below...
MENU_TEMPLATE_ITEM PluginMenu[] =
{
        {MNTT_PB, 0
        {MNTT_IT, IDS_MENU_VERIFY
        {MNTT_IT, IDS_MENU_CALCULATE
        {MNTT_PE, 0
};
*/

    salamander->AddMenuItem(-1, LoadStr(IDS_MENU_VERIFY), SALHOTKEY('V', HOTKEYF_CONTROL | HOTKEYF_SHIFT), CMD_VERIFY, FALSE, MENU_EVENT_TRUE,
                            MENU_EVENT_FILE_FOCUSED | MENU_EVENT_DISK, MENU_SKILLLEVEL_ALL);
    salamander->AddMenuItem(-1, LoadStr(IDS_MENU_CALCULATE), 0, CMD_CALCULATE, FALSE, MENU_EVENT_FILE_FOCUSED | MENU_EVENT_FILES_SELECTED | MENU_EVENT_DIR_FOCUSED | MENU_EVENT_DIRS_SELECTED, MENU_EVENT_DISK, MENU_SKILLLEVEL_ALL);

    // set the plugin icon
    HBITMAP hBmp = (HBITMAP)LoadImage(DLLInstance, MAKEINTRESOURCE(IDB_CHECKSUM),
                                      IMAGE_BITMAP, 16, 16, SalamanderGeneral->GetIconLRFlags());
    salamander->SetBitmapWithIcons(hBmp);
    DeleteObject(hBmp);
    salamander->SetPluginIcon(0);
    salamander->SetPluginMenuAndToolbarIcon(0);
}

CPluginInterfaceForMenuExtAbstract*
CPluginInterface::GetInterfaceForMenuExt()
{
    return &InterfaceForMenuExt;
}

// ****************************************************************************
//
//  CPluginInterfaceForMenuExt
//

std::string Focus_Path;

BOOL CPluginInterfaceForMenuExt::ExecuteMenuItem(CSalamanderForOperationsAbstract* salamander,
                                                 HWND parent, int id, DWORD eventMask)
{
    CALL_STACK_MESSAGE3("CPluginInterfaceForMenuExt::ExecuteMenuItem( , , %ld, %X)", id, eventMask);

    SalamanderGeneral->SetUserWorkedOnPanelPath(PANEL_SOURCE); // treat all commands as path work (shows up in Alt+F12)

    switch (id)
    {
    case CMD_VERIFY:
    {
        OpenVerifyDialog(parent);
        return FALSE; // we manipulate the focus, so do not clear the panel selection
    }

    case CMD_CALCULATE:
    {
        OpenCalculateDialog(parent);
        return TRUE;
    }

    case CMD_FOCUSFILE:
    {
        if (!Focus_Path.empty()) // only if we were lucky enough not to hit the start of Salamander's BUSY mode
        {
            const std::wstring full = ChecksumPaths::Wide(Focus_Path.c_str());
            const std::string directory = ChecksumPaths::Utf8(ChecksumPaths::Parent(full).c_str());
            const std::string name = ChecksumPaths::Utf8(ChecksumPaths::Base(full).c_str());
            Focus_Path.clear();
            if (!directory.empty() && !name.empty())
            {
                SalamanderGeneral->SkipOneActivateRefresh(); // prevent refresh when switching from Verify
                SalamanderGeneral->FocusNameInPanel(PANEL_SOURCE, directory.c_str(), name.c_str());
            }
        }
        return TRUE;
    }
    }
    return FALSE;
}

BOOL WINAPI
CPluginInterfaceForMenuExt::HelpForMenuItem(HWND parent, int id)
{
    int helpID = 0;
    switch (id)
    {
    case 1:
        helpID = IDH_VERIFYCHKSUM;
        break;
    case 2:
        helpID = IDH_CALCCHKSUM;
        break;
    }
    if (helpID != 0)
        SalamanderGeneral->OpenHtmlHelp(parent, HHCDisplayContext, helpID, FALSE);
    return helpID != 0;
}
