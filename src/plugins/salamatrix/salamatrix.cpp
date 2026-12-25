// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Keep the Sally extension list selection after a row click. | Listbox LBN_SELCHANGE was treated as a button command and the list was refilled immediately. | | Grok 4.7 |
// | 2026-12-24 | Show the Sally extension configuration dialog. | Stock Sally has no Plugin Manager extension catalog, so Configuration lists, enables and configures packages. | | Grok 4.7 |
// | 2026-11-09 | Publish host startup after loading extension storage. | Prevent startup handlers from writing against an uninitialized per-configuration storage snapshot. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 (Codex) |
// | 2026-11-09 | Refresh Salamatrix packages before viewer-mask registration. | Avoid an empty first-start package catalog when deferred startup refresh has not set a pending flag. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | OpenAI GPT-5.6 Luna Pro |
// | 2026-11-04 | Export late extension-install integration. | Plugin Manager has to see a package whose files landed after the startup scan. | | Grok 4.7 |

/*
    Salamatrix Framework plugin for Open Salamander

    This plugin is the first concrete provider of the Salamatrix service set. It
    owns the native RuntimeServices aggregate and registers versioned services in
    Salamander's process-local service registry so DemoPlug, future native
    plugins, and Automation runtimes can query them instead of creating their own
    ad-hoc runtime instances.
*/

#include "precomp.h"
#include "../shared/webviewviewer/native_viewer.h"

CPluginInterface PluginInterface;

const char* PluginNameEN = "Salamatrix Framework";
const char* PluginNameShort = "SALAMATRIX";

HINSTANCE DLLInstance = NULL;
HINSTANCE HLanguage = NULL;
CSalamanderGeneralAbstract* SalamanderGeneral = NULL;
CSalamanderGUIAbstract* SalamanderGUI = NULL;
WORD SalamanderLanguageID =
    MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
char SalamatrixFSName[MAX_PATH] = "";
CSalamanderDebugAbstract* SalamanderDebug = NULL;
int SalamanderVersion = 0;

static Salamatrix::Runtime::RuntimeServices* SalamatrixRuntime = NULL;
static Salamatrix::Packages::PackageManager* SalamatrixPackages = NULL;
static BOOL SalamatrixHostStartupPublished = FALSE;

static void PublishHostStartupOnce()
{
    if (SalamatrixRuntime != NULL && !SalamatrixHostStartupPublished)
    {
        SalamatrixRuntime->Events()->PublishLifecycle(
            Salamatrix::Events::EventKindHostStartup);
        SalamatrixHostStartupPublished = TRUE;
    }
}

static BOOL IsLoadOnStartBatchActive()
{
    if (SalamanderGeneral == NULL)
        return FALSE;
    CSalamanderServiceQuery query;
    CSalamanderServiceResult result;
    memset(&query, 0, sizeof(query));
    memset(&result, 0, sizeof(result));
    query.ServiceId = SALAMANDER_SERVICE_STARTUP_PROGRESS;
    query.MinimumVersion = SALAMANDER_STARTUP_PROGRESS_VERSION_1_0;
    return SalamanderGeneral->QueryService(&query, &result);
}

static void DestroyRuntimeServices()
{
    delete SalamatrixRuntime;
    SalamatrixRuntime = NULL;
    SalamatrixHostStartupPublished = FALSE;
}

static BOOL CreateRuntimeServices()
{
    DestroyRuntimeServices();
    SalamatrixRuntime = new Salamatrix::Runtime::RuntimeServices(SalamanderGeneral, TRUE);
    if (SalamatrixRuntime == NULL || !SalamatrixRuntime->IsRegistered() || !SalamatrixRuntime->IsHostRegistered())
    {
        DestroyRuntimeServices();
        return FALSE;
    }
    SalamatrixPackages = new Salamatrix::Packages::PackageManager();
    if (SalamatrixPackages == NULL ||
        !SalamatrixPackages->Initialize(
             SalamanderGeneral,
             SalamatrixRuntime->Runtimes(),
             SalamatrixRuntime->Extensions(),
             SalamatrixRuntime->Commands(),
             SalamatrixRuntime->FileOperations(),
             SalamatrixRuntime->Events(),
             SalamatrixRuntime->Sides(),
             SalamatrixRuntime->Storage(),
             SalamatrixRuntime->UI()))
    {
        delete SalamatrixPackages;
        SalamatrixPackages = NULL;
        DestroyRuntimeServices();
        return FALSE;
    }
    SalamatrixPackages->SetRefreshDeferred(IsLoadOnStartBatchActive());
    return TRUE;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
    {
        DLLInstance = hinstDLL;

        INITCOMMONCONTROLSEX initCtrls;
        initCtrls.dwSize = sizeof(INITCOMMONCONTROLSEX);
        initCtrls.dwICC = ICC_BAR_CLASSES | ICC_PROGRESS_CLASS | ICC_LISTVIEW_CLASSES;
        if (!InitCommonControlsEx(&initCtrls))
        {
            MessageBox(NULL, "InitCommonControlsEx failed!", PluginNameEN, MB_OK | MB_ICONERROR);
            return FALSE;
        }
    }
    return TRUE;
}

#ifdef __BORLANDC__
extern "C"
{
    int WINAPI SalamanderPluginGetReqVer();
    CPluginInterfaceAbstract* WINAPI SalamanderPluginEntry(CSalamanderPluginEntryAbstract* salamander);
};
#endif

extern "C" void WINAPI SalamatrixIntegrateInstalledExtensions()
{
    if (SalamatrixPackages != NULL)
        SalamatrixPackages->IntegrateNewlyInstalledExtensions();
}

int WINAPI SalamanderPluginGetReqVer()
{
    return LAST_VERSION_OF_SALAMANDER;
}

CPluginInterfaceAbstract* WINAPI SalamanderPluginEntry(CSalamanderPluginEntryAbstract* salamander)
{
    SalamanderDebug = salamander->GetSalamanderDebug();
    SalamanderVersion = salamander->GetVersion();
    HANDLES_CAN_USE_TRACE();
    CALL_STACK_MESSAGE1("SalamanderPluginEntry() - Salamatrix Framework");

    if (SalamanderVersion < LAST_VERSION_OF_SALAMANDER)
    {
        MessageBox(salamander->GetParentWindow(), REQUIRE_LAST_VERSION_OF_SALAMANDER, PluginNameEN, MB_OK | MB_ICONERROR);
        return NULL;
    }

    SalamanderGeneral = salamander->GetSalamanderGeneral();
    SalamanderGUI = salamander->GetSalamanderGUI();
    SalamanderLanguageID = salamander->GetCurrentSalamanderLanguageID();
    Salamatrix::Runtime::ApplyHostDarkModePolicy(SalamanderGeneral, NULL);
    salamander->SetBasicPluginData(PluginNameEN,
                                   FUNCTION_AUTOMATIONFRAMEWORK |
                                       FUNCTION_DYNAMICMENUEXT |
                                       FUNCTION_VIEWER |
                                       FUNCTION_FILESYSTEM |
                                       FUNCTION_LOADSAVECONFIGURATION,
                                   VERSINFO_VERSION_NO_PLATFORM, VERSINFO_COPYRIGHT,
                                   VERSINFO_DESCRIPTION,
                                   PluginNameShort, NULL, "salamatrix");
    SalamanderGeneral->GetPluginFSName(SalamatrixFSName, 0);
    salamander->SetPluginHomePageURL("https://samandarin.net/");

    SalamanderGeneral->SetFlagLoadOnSalamanderStart(TRUE);

    if (!CreateRuntimeServices())
    {
        SalamanderGeneral->SalMessageBox(salamander->GetParentWindow(),
                                         "Salamatrix Framework could not register its services. Another provider may already be active.",
                                         PluginNameEN, MB_OK | MB_ICONERROR);
        return NULL;
    }

    return &PluginInterface;
}

void WINAPI CPluginInterface::About(HWND parent)
{
    char buf[1000];
    _snprintf_s(buf, _TRUNCATE,
                "Salamatrix Framework " VERSINFO_VERSION_NO_PLATFORM "\n\n"
                "Registered services: %s\n"
                "Service count: %d\n"
                "Runtime adapters: %d\n\n"
                "Provides Salamatrix.UI, Salamatrix.Commands, Salamatrix.FileOperations, Salamatrix.Runtime, Salamatrix.Sides, Salamatrix.Events, Salamatrix.Extensions, Salamatrix.Storage and the Automation adapter.",
                SalamatrixRuntime != NULL && SalamatrixRuntime->IsHostRegistered() ? "yes" : "no",
                SalamatrixRuntime != NULL ? SalamatrixRuntime->Services()->GetCount() : 0,
                SalamatrixRuntime != NULL ? SalamatrixRuntime->Runtimes()->GetAdapterCount() : 0);
    SalamanderGeneral->SalMessageBox(parent, buf, PluginNameEN, MB_OK | MB_ICONINFORMATION);
}

void WINAPI CPluginInterface::Connect(HWND parent, CSalamanderConnectAbstract* salamander)
{
    CALL_STACK_MESSAGE1("CPluginInterface::Connect(,) - Salamatrix Framework");
    const BOOL waitForStartupBatch = IsLoadOnStartBatchActive();

    if (SalamatrixPackages != NULL)
    {
        // Viewer masks can only be registered through this short-lived Connect
        // interface, so materialize the configured catalog once here. Resume
        // batching afterwards; runtime providers loaded later in the same
        // startup pass are folded into the final batch refresh.
        SalamatrixPackages->SetRefreshDeferred(FALSE);
        SalamatrixPackages->Refresh();
        SalamatrixPackages->RegisterViewerMasks(salamander);
        if (waitForStartupBatch)
            SalamatrixPackages->SetRefreshDeferred(TRUE);
    }
    salamander->SetChangeDriveMenuItem(
        SalamanderGeneral->LoadStr(DLLInstance, IDS_FS_CHANGE_DRIVE), 0);

    if (SalamanderGUI != NULL)
    {
        CGUIIconListAbstract* iconList = SalamanderGUI->CreateIconList();
        if (iconList != NULL)
        {
            if (iconList->Create(16, 16, 1))
            {
                UINT loadFlags = SalamanderGeneral != NULL ? SalamanderGeneral->GetIconLRFlags() : LR_DEFAULTCOLOR;
                HICON hIcon = (HICON)LoadImage(DLLInstance, MAKEINTRESOURCE(IDI_PLUGINICON), IMAGE_ICON, 16, 16, loadFlags);
                if (hIcon != NULL)
                {
                    iconList->ReplaceIcon(0, hIcon);
                    DestroyIcon(hIcon);
                    salamander->SetIconListForGUI(iconList);
                    salamander->SetPluginIcon(0);
                    salamander->SetPluginMenuAndToolbarIcon(0);
                    iconList = NULL;
                }
            }

            if (iconList != NULL)
                SalamanderGUI->DestroyIconList(iconList);
        }
    }

    // Salamander calls LoadConfiguration before Connect. If startup batching
    // is inactive, the selected extension storage is ready now; otherwise the
    // batch-complete event publishes startup after all plugins are loaded.
    if (!waitForStartupBatch)
        PublishHostStartupOnce();
}

#ifdef SALAMATRIX_HOST_SALLY
static void FillSallyExtensionList(HWND dialog, int selectedExtIndex)
{
    HWND list = GetDlgItem(dialog, IDC_SALLY_EXT_LIST);
    SendMessage(list, LB_RESETCONTENT, 0, 0);
    if (SalamatrixRuntime == NULL)
        return;
    Salamatrix::Extensions::IExtensionsService* extensions = SalamatrixRuntime->Extensions();
    const int count = extensions->GetExtensionCount();
    int selectedListIndex = -1;
    for (int i = 0; i < count; ++i)
    {
        Salamatrix::Extensions::ExtensionInfo info;
        if (!extensions->GetExtensionInfo(i, &info))
            continue;
        const BOOL disabled =
            (info.Descriptor.Flags & Salamatrix::Extensions::ExtensionFlagDisabled) != 0 ||
            info.State == Salamatrix::Extensions::ExtensionStateDisabled;
        char line[512];
        _snprintf_s(line, _TRUNCATE, "%s (%s)",
                    info.Descriptor.Name[0] != 0 ? info.Descriptor.Name : info.Descriptor.Id,
                    SalamanderGeneral->LoadStr(DLLInstance, disabled ? IDS_SALLY_EXT_DISABLED : IDS_SALLY_EXT_ENABLED));
        int index = static_cast<int>(SendMessageA(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(line)));
        SendMessageA(list, LB_SETITEMDATA, index, i);
        if (i == selectedExtIndex)
            selectedListIndex = index;
    }
    if (selectedListIndex >= 0)
        SendMessage(list, LB_SETCURSEL, selectedListIndex, 0);
}

static INT_PTR CALLBACK SallyExtensionsDlgProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        SetWindowTextA(dialog, SalamanderGeneral->LoadStr(DLLInstance, IDS_SALLY_EXT_TITLE));
        SetDlgItemTextA(dialog, IDC_SALLY_EXT_ENABLE, SalamanderGeneral->LoadStr(DLLInstance, IDS_SALLY_EXT_ENABLE));
        SetDlgItemTextA(dialog, IDC_SALLY_EXT_DISABLE, SalamanderGeneral->LoadStr(DLLInstance, IDS_SALLY_EXT_DISABLE));
        SetDlgItemTextA(dialog, IDC_SALLY_EXT_CONFIGURE, SalamanderGeneral->LoadStr(DLLInstance, IDS_SALLY_EXT_CONFIGURE));
        SetDlgItemTextA(dialog, IDOK, SalamanderGeneral->LoadStr(DLLInstance, IDS_SALLY_EXT_CLOSE));
        FillSallyExtensionList(dialog, -1);
        if (DarkModeShouldUseDarkColors())
        {
            DarkModeApplyTree(dialog);
            DarkModeRefreshTitleBar(dialog);
        }
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(dialog, LOWORD(wParam));
            return TRUE;
        }
        // LISTBOX with LBS_NOTIFY sends LBN_SELCHANGE as WM_COMMAND. Refilling
        // the list on that notification clears the row the user just selected.
        if (HIWORD(wParam) != BN_CLICKED)
            return TRUE;
        if (LOWORD(wParam) != IDC_SALLY_EXT_ENABLE &&
            LOWORD(wParam) != IDC_SALLY_EXT_DISABLE &&
            LOWORD(wParam) != IDC_SALLY_EXT_CONFIGURE)
            return TRUE;
        if (SalamatrixRuntime == NULL)
            return TRUE;
        {
            HWND list = GetDlgItem(dialog, IDC_SALLY_EXT_LIST);
            int selected = static_cast<int>(SendMessage(list, LB_GETCURSEL, 0, 0));
            if (selected < 0)
                return TRUE;
            int extIndex = static_cast<int>(SendMessage(list, LB_GETITEMDATA, selected, 0));
            Salamatrix::Extensions::ExtensionInfo info;
            if (!SalamatrixRuntime->Extensions()->GetExtensionInfo(extIndex, &info))
                return TRUE;
            Salamatrix::Extensions::IExtensionsService* service = SalamatrixRuntime->Extensions();
            Salamatrix::Storage::IStorageService* storage = SalamatrixRuntime->Storage();
            if (LOWORD(wParam) == IDC_SALLY_EXT_DISABLE)
            {
                if (info.State == Salamatrix::Extensions::ExtensionStateActive)
                    service->DeactivateExtension(info.Descriptor.Id);
                if (storage != NULL)
                    storage->SetBoolean(info.Descriptor.Id, "salamatrix.enabled", FALSE);
                service->SetExtensionDisabled(info.Descriptor.Id, TRUE);
            }
            else if (LOWORD(wParam) == IDC_SALLY_EXT_ENABLE)
            {
                if (storage != NULL)
                    storage->SetBoolean(info.Descriptor.Id, "salamatrix.enabled", TRUE);
                service->SetExtensionDisabled(info.Descriptor.Id, FALSE);
                service->ActivateExtension(info.Descriptor.Id);
            }
            else
                service->ConfigureExtension(info.Descriptor.Id);
            FillSallyExtensionList(dialog, extIndex);
        }
        return TRUE;
    }
    return FALSE;
}
#endif

void WINAPI CPluginInterface::Configuration(HWND parent)
{
#ifdef SALAMATRIX_HOST_SALLY
    DialogBox(DLLInstance, MAKEINTRESOURCE(IDD_SALLY_EXTENSIONS), parent, SallyExtensionsDlgProc);
#else
    UNREFERENCED_PARAMETER(parent);
#endif
}

void WINAPI CPluginInterface::LoadConfiguration(
    HWND parent,
    HKEY regKey,
    CSalamanderRegistryAbstract* registry)
{
    UNREFERENCED_PARAMETER(parent);
    if (SalamatrixRuntime != NULL)
        SalamatrixRuntime->Storage()->LoadConfiguration(regKey, registry);
    if (SalamatrixPackages != NULL)
    {
        SalamatrixPackages->LoadConfiguration(regKey, registry);
        SalamatrixPackages->Refresh();
    }
}

void WINAPI CPluginInterface::SaveConfiguration(
    HWND parent,
    HKEY regKey,
    CSalamanderRegistryAbstract* registry)
{
    UNREFERENCED_PARAMETER(parent);
    if (SalamatrixRuntime != NULL)
        SalamatrixRuntime->Storage()->SaveConfiguration(regKey, registry);
    if (SalamatrixPackages != NULL)
        SalamatrixPackages->SaveConfiguration(regKey, registry);
}

void WINAPI CPluginInterface::Event(int event, DWORD param)
{
    if (SalamatrixRuntime != NULL)
        SalamatrixRuntime->Events()->PublishHostEvent(event, param);
    if (SalamatrixPackages != NULL)
    {
        if (event == PLUGINEVENT_STARTUPBATCHBEGIN)
            SalamatrixPackages->SetRefreshDeferred(TRUE);
        else if (event == PLUGINEVENT_STARTUPBATCHCOMPLETE)
        {
            SalamatrixPackages->CompleteStartupRefreshBatch();
            PublishHostStartupOnce();
        }
    }
    else if (event == PLUGINEVENT_STARTUPBATCHCOMPLETE)
        PublishHostStartupOnce();
}

void WINAPI CPluginInterface::AcceptChangeOnPathNotification(
    const char* path,
    BOOL includingSubdirs)
{
    if (SalamatrixRuntime != NULL)
        Salamatrix::Events::PublishFileSystemChange(
            SalamatrixRuntime->Events(), path, includingSubdirs);
}

static void ReportShutdownProgress(CSalamanderShutdownProgressPhase phase)
{
    CSalamanderServiceQuery progressQuery;
    CSalamanderServiceResult progressResult;
    memset(&progressQuery, 0, sizeof(progressQuery));
    memset(&progressResult, 0, sizeof(progressResult));
    progressQuery.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS;
    progressQuery.MinimumVersion = SALAMANDER_SHUTDOWN_PROGRESS_VERSION_1_0;
    if (SalamanderGeneral != NULL &&
        SalamanderGeneral->QueryService(&progressQuery, &progressResult) &&
        progressResult.Interface != NULL)
    {
        CSalamanderShutdownProgressAbstract* shutdownProgress =
            static_cast<CSalamanderShutdownProgressAbstract*>(
                progressResult.Interface);
        shutdownProgress->ReportShutdownProgress(
            phase, NULL, 0, 0);
    }
}

BOOL WINAPI CPluginInterface::Release(HWND parent, BOOL force)
{
    ReportShutdownProgress(ssdpNotifyingExtensions);
    if (SalamatrixRuntime != NULL)
        SalamatrixRuntime->Events()->PublishLifecycle(
            Salamatrix::Events::EventKindHostShutdown);
    ReportShutdownProgress(ssdpClosingExtensionWindows);
    if (!NativeViewer_RequestShutdown(force != FALSE))
        return FALSE;
    Salamatrix::UI::CloseAllNativeDialogs();
    delete SalamatrixPackages;
    SalamatrixPackages = NULL;
    ReportShutdownProgress(ssdpStoppingExtensionServices);
    DestroyRuntimeServices();
    NativeViewer_Shutdown();
    SalamanderGeneral = NULL;
    SalamanderGUI = NULL;
    SalamatrixFSName[0] = 0;
    return TRUE;
}

void WINAPI CPluginInterface::ReleasePluginDataInterface(
    CPluginDataInterfaceAbstract* pluginData)
{
    Salamatrix::Packages::ReleaseSalamatrixFileSystemPluginData(pluginData);
}

CPluginInterfaceForMenuExtAbstract* WINAPI CPluginInterface::GetInterfaceForMenuExt()
{
    return SalamatrixPackages != NULL ? SalamatrixPackages->GetMenuExtension() : NULL;
}

CPluginInterfaceForViewerAbstract* WINAPI CPluginInterface::GetInterfaceForViewer()
{
    return SalamatrixPackages != NULL
               ? SalamatrixPackages->GetViewerExtension()
               : NULL;
}

CPluginInterfaceForFSAbstract* WINAPI CPluginInterface::GetInterfaceForFS()
{
    return SalamatrixPackages != NULL
               ? SalamatrixPackages->GetFileSystemExtension()
               : NULL;
}
