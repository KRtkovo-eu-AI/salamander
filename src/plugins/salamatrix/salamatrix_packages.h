// SPDX-FileCopyrightText: 2026 Open Salamander Authors
// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Re-evaluate runtime usability without tearing down a live file system. | Sally can unload a runtime while the Salamatrix FS panel is still open, and a full catalog rebuild then crashes shutdown. | | Grok 4.7 |
// | 2026-12-09 | Persist alphabetical extension order. | The manager sort button must reorder extensions and keep that order across refresh. | https://github.com/KRtkovo-eu-AI/salamander/issues/979 | Grok 4.7 |
// | 2026-12-07 | Queue custom extension configuration dialogs. | Runtime UI dispatch must remain responsive while the Plugin Manager handler waits for a dialog. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-05 | Refresh queued filesystem actions after completion. | The originating panel must list persisted results after the worker returns. | | OpenAI GPT-6 Luna Pro |
// | 2026-12-03 | Own a reusable checksum hasher per extension package. | Same Files can keep native hashing resources warm across candidates. | | openai/gpt-6-luna-pro |
// | 2026-12-03 | Accept PNG data on file-system rows. | Extensions can display icons returned by Salamatrix.icons.lookup. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-12-03 | Publish file-system rows while the listing handler is still running. | A large folder stayed blank until the worker returned every item at once. | | Grok 4.7 |
// | 2026-11-27 | Declare the Salamatrix Change Drive submenu builder. | Expose the manifest-backed union to the real Change Drive cascade. | | openrouter/openai/gpt-6-luna-pro |
// | 2026-11-06 | Remember ViewFile placement for ui.viewer.open. | JSON Viewer chrome must not depend on the script round-tripping geometry. |  | Composer |
// | 2026-11-04 | Pick up extension installs that finish after startup. | The install helper copies files only after Samandarin exits, so a restart that overlaps that copy never saw the new package. | | Grok 4.7 |
// | 2026-11-04 | Accept extension installs recorded in extensions.ver. | A package copied into the extensions directory stayed removed or undiscovered until its manifest was added by hand. | | Grok 4.7 |

#pragma once

#include <string>
#include <vector>

#include "salamatrix_manifest.h"
#include "salamatrix_script_runner.h"
#include "salamatrix_runtime_api.h"
#include "salamatrix_extensions.h"
#include "salamatrix_commands.h"
#include "salamatrix_events.h"
#include "salamatrix_sides.h"
#include "salamatrix_storage.h"
#include "salamatrix_ui.h"

namespace Salamatrix
{
namespace Packages
{

class PackageManager;

void ReleaseSalamatrixFileSystemPluginData(
    CPluginDataInterfaceAbstract* pluginData);

class PackageManager
{
private:
    struct Package;
    class MenuExtension;
    class ViewerExtension;
    class FileSystemExtension;
    class OpenFileSystem;
    class ExecutionGuard;
    struct FileSystemActionTask;
    struct FileSystemActionRefreshRequest;

    CSalamanderGeneralAbstract* General;
    Runtime::IRuntimeService* Runtimes;
    Extensions::IExtensionsService* Extensions;
    Commands::ICommandService* Commands;
    FileOperations::IFileOperationsService* FileOperations;
    Events::IEventsService* Events;
    Sides::ISidesService* Sides;
    Storage::IStorageService* Storage;
    UI::IUIService* UI;
    std::vector<std::wstring> Roots;
    std::vector<std::wstring> CustomPackages;
    std::vector<std::string> ExtensionOrder;
    std::vector<std::string> RemovedExtensions;
    // Highest extensions.ver counter already applied. A later user removal
    // must not be undone by replaying older install records.
    int LastExtensionVer;
    // Keys of viewer mask groups that have already been offered to the host.
    // This permits a one-time force registration for newly installed extension
    // viewers without restoring associations later removed by the user.
    std::vector<std::string> RegisteredViewerKeys;
    std::vector<Package*> Packages;
    MenuExtension* Menu;
    ViewerExtension* Viewer;
    FileSystemExtension* FileSystem;
    BOOL RefreshDeferred;
    BOOL RefreshInProgress;
    BOOL RefreshPending;
    LONG ActiveHostDispatches;
    LONG ActiveExecutions;
    volatile LONG ShuttingDown;
    HANDLE ExecutionsIdleEvent;
    UINT_PTR ExtensionInstallTimer;
    int ExtensionInstallTicks;
    BOOL IntegratingExtensions;
    CRITICAL_SECTION FileSystemActionThreadsLock;
    std::vector<HANDLE> FileSystemActionThreads;
    // Placement supplied by Salamander's ViewFile call. Applied by the next
    // salamander.ui.viewer.open from that viewer session when the script omits
    // (or an older worker strips) left/top/width/height.
    bool HasPendingViewerPlacement;
    int PendingViewerLeft;
    int PendingViewerTop;
    int PendingViewerWidth;
    int PendingViewerHeight;
    UINT PendingViewerShowCmd;
    BOOL PendingViewerAlwaysOnTop;
    std::string PendingViewerDocumentName;

    PackageManager(const PackageManager&);
    PackageManager& operator=(const PackageManager&);

public:
    struct FileSystemItem
    {
        std::string Id;
        std::string Name;
        std::string Icon;
        std::string IconDark;
        std::string IconPng;
        std::string FileIcon;
        std::string CompactName;
        std::vector<std::string> ColumnValues;
        bool Directory;
        bool Enabled;

        FileSystemItem() : Directory(false), Enabled(true) {}
    };

    PackageManager();
    ~PackageManager();

    BOOL Initialize(
        CSalamanderGeneralAbstract* general,
        Runtime::IRuntimeService* runtimes,
        Extensions::IExtensionsService* extensions,
        Commands::ICommandService* commands,
        FileOperations::IFileOperationsService* fileOperations,
        Events::IEventsService* events,
        Sides::ISidesService* sides,
        Storage::IStorageService* storage,
        UI::IUIService* ui);
    void Shutdown();
    void LoadConfiguration(HKEY key, CSalamanderRegistryAbstract* registry);
    void SaveConfiguration(HKEY key, CSalamanderRegistryAbstract* registry);
    void SetRefreshDeferred(BOOL deferred);
    void CompleteStartupRefreshBatch();
    void Refresh();
    // Load extension packages copied into a discovery root after the startup
    // scan. The install helper runs only once this process has exited, so the
    // next process can start while that copy is still in progress.
    void IntegrateNewlyInstalledExtensions();

    CPluginInterfaceForMenuExtAbstract* GetMenuExtension();
    CPluginInterfaceForViewerAbstract* GetViewerExtension();
    CPluginInterfaceForFSAbstract* GetFileSystemExtension();
    void RegisterViewerMasks(CSalamanderConnectAbstract* salamander);

private:
    static BOOL WINAPI LifecycleCallback(
        void* context,
        Extensions::ExtensionAction action,
        const Extensions::ExtensionInfo* info);
    static BOOL WINAPI RefreshCallback(void* context);
    static BOOL WINAPI ManagementCallback(
        void* context,
        Extensions::ExtensionManagementAction action,
        const char* extensionId,
        const wchar_t* manifestPath,
        int moveDelta);
    static DWORD WINAPI PumpThreadProc(void* context);
    static DWORD WINAPI FileSystemActionThreadProc(void* context);
    static BOOL WINAPI FileSystemActionRefreshOnMainThread(void* context);
    static BOOL WINAPI HostDispatch(
        void* context,
        Runtime::Protocol::MessageType type,
        ULONGLONG requestId,
        const char* payloadJson,
        char* resultJson,
        DWORD resultCapacity,
        DWORD* resultLength);
    static BOOL WINAPI HostDispatchOnMainThread(void* context);
    static BOOL WINAPI RuntimeDialogEventCallback(
        void* context, const UI::DialogEvent* event);
    static BOOL RuntimeDialogApplyCheckboxSelections(void* context);
    static BOOL RuntimeDialogUpdateEventCallback(void* context);
    static BOOL WINAPI RuntimeEventCallback(
        void* context, const Events::EventPayload* event);

    void DiscoverRoot(const std::wstring& root);
    void DiscoverDirectory(
        const std::wstring& directory,
        const std::wstring* onlyPackage = NULL);
    void ResolveDependenciesAndActivate();
    void RemovePackages();
    BOOL InstallManifest(const wchar_t* manifestPath);
    BOOL RemoveExtension(const char* extensionId);
    BOOL MoveExtension(const char* extensionId, int delta);
    BOOL SortExtensionsByName();
    BOOL QueueExtensionConfiguration(const char* extensionId);
    void ApplyUserOrder();
    bool IsRemoved(const std::string& extensionId) const;
    void StartExtensionInstallWatch();
    void StopExtensionInstallWatch();
    static VOID CALLBACK ExtensionInstallTimerProc(HWND hwnd, UINT message, UINT_PTR timerId, DWORD time);
    void DiscoverMissingPackages(const std::wstring& directory);
    bool HasPackageDirectory(const std::wstring& directory) const;
    // The install helper writes extensions.ver only after the package tree
    // has been copied. A directory under the extensions root is ready once
    // that record exists.
    bool IsInstallCommitted(const std::wstring& directory) const;
    void ApplyPendingExtensionInstalls();
    // Returns FALSE and sets notReady when the manifest file is not readable
    // yet. The extensions.ver counter must stay put so the same record is
    // tried again after the install helper finishes writing it.
    BOOL AcceptInstalledExtensionManifest(const std::string& relativePath, bool* notReady);
    void NotifyRuntimeUnavailable(const Package* package);
    BOOL ReevaluateRuntimeUsability();
    BOOL Activate(Package* package);
    BOOL Deactivate(Package* package);
    void RefreshContributionFlags(Package* package);
    void CancelFileSystemListingForShutdown(const std::string& packageId);
    void StopSession(Package* package);
    void ReleaseProgress(Package* package);
    void ReleaseChecksumHasher(Package* package);
    void ReleaseDialogs(Package* package);
    void ReleaseEventSubscriptions(Package* package);
    BOOL ExecuteCommand(
        Package* package,
        CSalamanderForOperationsAbstract* operations,
        const char* commandId,
        const char* handler,
        const char* invocationJson = NULL);
    BOOL RunViewer(const char* fileName, const char* invocationJson,
                   const char* viewerLabel = NULL);
    BOOL ListFileSystem(
        const std::string& packageId,
        const std::string& fileSystemId,
        const char* invocationJson,
        std::vector<FileSystemItem>* items,
        unsigned int* refreshIntervalMs,
        void (*publishPartial)(void*) = NULL,
        void* publishContext = NULL);
    BOOL ExecuteFileSystemAction(
        const std::string& packageId,
        const std::string& fileSystemId,
        const std::string& actionId,
        const char* invocationJson);
    BOOL ExecuteFileSystemActionNow(
        const std::string& packageId,
        const std::string& fileSystemId,
        const std::string& actionId,
        const char* invocationJson);
    BOOL QueueFileSystemAction(
        const std::string& packageId,
        const std::string& fileSystemId,
        const std::string& actionId,
        BOOL refreshAfterAction,
        const char* invocationJson);
    void RefreshFileSystemActionPanel(const FileSystemActionTask* task);
    void RegisterToolbarButtons();
    void UnregisterToolbarButtons();
    BOOL BuildChangeDriveMenu(CGUIMenuPopupAbstract* menu, DWORD eventMask,
                              int iconSize, HIMAGELIST* imageList,
                              HIMAGELIST* hotImageList);
    void FinishHostDispatch();
    void BeginExecution();
    void FinishExecution();
    void ReportStartupProgress(
        CSalamanderStartupProgressPhase phase, const char* detail,
        int current, int total) const;
    void ReportShutdownProgress(
        CSalamanderShutdownProgressPhase phase, const char* detail,
        int current, int total) const;

    static std::wstring ExpandRoot(const std::wstring& root);
    static BOOL MakeDisplayEntryPoint(
        const std::wstring& entryPoint,
        std::string* display);
    static BOOL ReadUtf8File(const std::wstring& path, std::string* text);
    static BOOL ToUtf8(const std::wstring& value, std::string* result);
    static BOOL ToWide(const std::string& value, std::wstring* result);
    static BOOL CopyResult(const std::string& value, char* result, DWORD capacity, DWORD* length);
};

} // namespace Packages
} // namespace Salamatrix
