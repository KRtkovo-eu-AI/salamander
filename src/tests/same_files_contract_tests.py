# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-08 | Require the panel file-operation delete and Shift+Delete. | Same Files must wait for the native progress dialog, pass the recycle flip, and leave posted input queued. | | Grok 4.7 |
# | 2026-12-07 | Exercise reusable Checksum session file-path dispatch. | A skipped path parse made scans fail without reading content or finding duplicates. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-07 | Exercise native checkbox selection limits. | Configuration must keep OK and the remaining choices consistent with the 1-2 algorithm bound. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-07 | Cover configurable scan hashes and Plugin Manager configuration. | Selected digests must reach the scanner while recovery keeps its SHA-256 key. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-05 | Require scan refresh after the queued action returns. | The immediate refresh completed before final scan results were readable. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-05 | Cover Same Files auto-refresh, conditional cancellation, and reset. | Results should load without re-entering the FS, and panel actions must follow search state. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-05 | Match Release staging to the PowerShell runtime. | Same Files uses the PowerShell extension runtime, not the Automation plugin path. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-04 | Require storage-only scan data and shutdown-aware cancellation. | Temp workspace races broke scans, and a long hash kept shutdown waiting. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Exercise scan startup and progress-dialog cancellation. | The scan entry path and native progress bridge were not covered by scanner-only tests. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Exercise the scanner's own Salamatrix storage writer. | Parent-scope callbacks failed after scan startup and were masked by the test mock. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Refresh Same Files after a scan instead of during it. | Concurrent refresh workers closed the scan progress and raced package operation state. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Keep long-running scan actions off the panel callback thread. | Refreshing actions run their runtime pump synchronously and freeze the UI during hashing. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-03 | Require one reusable checksum session for all candidates. | Reinitializing providers and buffers for each same-size file slowed scans down. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Verify streamed listing and unknown-total scan progress. | Large directories must update the user during a single-pass enumeration. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Match contracts to the checksum provider facade and null-progress behavior. | The scanner receives the host API through a closure and can run without a native progress session. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require full-file dual hashing in one pass. | Avoid edge sampling and repeated reads while rejecting same-size non-matches. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require per-extension hidden operation status and PNG row icons. | Same Files hides transfer-only text and publishes Salamatrix native icons. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require a flat duplicate list and a sampled hash. | The panel must show every copy, and a shared prefix must not count as the same file. | | Grok 4.7 |
# | 2026-12-03 | Require the copy progress dialog for a duplicate search. | The scan must show the current file, both bars, and pause. | | Grok 4.7 |
# | 2026-12-03 | Require Salamatrix storage for the saved search. | The result must not stay in a private AppData folder. | | Grok 4.7 |
# | 2026-12-03 | Require the Salamatrix file operation and file icon. | Delete and panel icons must use the framework features other extensions already use. | | Grok 4.7 |
# | 2026-12-03 | Guard file progress and protected reads. | A scan must stay visible while reading protected files. | | Grok 4.7 |
# | 2026-12-03 | Guard the Same Files folder dialog and two-folder compare. | A prompt row opened Explorer, and the other panel was reported as not a disk folder. | | Grok 4.7 |
"""Same Files asks for folders in a Salamatrix dialog and compares two trees."""
import hashlib
import json
import subprocess
import tempfile
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXTENSION = ROOT / "src" / "extensions" / "same-files"
LOCALES = EXTENSION / "locales"
STRINGS = (
    "folderHint", "firstFolder", "secondFolder", "browse",
    "ok", "cancel", "needFolder", "sameFolder",
    "protectedRead", "protectedSkipped", "lockedFiles",
    "listingOperation", "hashOperation", "matchingOperation",
    "hashConfigHint", "hashEngine", "checksumEngine", "scriptEngine",
    "hashConfigSaveFailed",
)


def fail(message):
    print("FAIL:", message)
    raise SystemExit(1)


def require(text, pattern, message):
    if pattern not in text:
        fail(message)


def function_source(text, name):
    marker = f"function {name}"
    start = text.find(marker)
    if start < 0:
        fail(f"{name} is missing")
    next_function = text.find("\nfunction ", start + len(marker))
    if next_function < 0:
        next_function = len(text)
    return text[start:next_function]


def require_storage_only_scan(main_script, scan_script):
    forbidden = (
        "GetTempPath", "LOCALAPPDATA", "same-files-", "DataDir", "DataDirectory",
        "request.json", "status.json", "groups.json", "omitted.json", "hashes.txt",
        "singles.txt", "pause.flag", "cancel.flag", "Write-AtomicText",
        "Read-SharedText",
    )
    for marker in forbidden:
        if marker in main_script or marker in scan_script:
            fail(f"Same Files scan state must not use a temp-file artifact: {marker}")
    if "[IO.File]::WriteAllText" in scan_script or "[IO.Directory]::CreateDirectory" in scan_script:
        fail("the scanner must not write its working state to the filesystem")
    require(main_script, "function Write-StoredText",
            "scan results must use chunked Salamatrix storage")
    require(main_script, "function Remove-StoredText",
            "stale scan chunks must be reclaimed from Salamatrix storage")
    require(main_script, "$maxChunks = 200",
            "chunked scan data must leave room under Salamatrix's 1024-key limit")
    for key in ("scan.request", "scan.status", "scan.cancel", "scan.pause"):
        require(main_script, key, f"{key} must be stored by Salamatrix")
    require(scan_script, "$script:Storage.Get('scan.request'",
            "the scan request must be read from Salamatrix storage")
    require(scan_script, "$script:Storage.Set('scan.status'",
            "live scan status must be written to Salamatrix storage")
    require(scan_script, "$script:Storage.Get('scan.cancel'",
            "the scanner must poll its storage cancellation flag")
    require(scan_script, "$script:Storage.Get('scan.pause'",
            "the scanner must poll its storage pause flag")
    require(scan_script, "function Write-ScanStoredText",
            "the scanner must write results directly to Salamatrix storage")
    require(scan_script, "function Remove-ScanStoredText",
            "the scanner must reclaim stale storage chunks itself")
    if "StorageWriteText" in main_script or "StorageRemoveText" in main_script:
        fail("the scanner must not depend on callbacks to functions in the parent script scope")
    start_search = function_source(main_script, "Start-DuplicateSearch")
    if "Write-StoredText" in start_search or "Write-GroupsFile" in start_search:
        fail("scan startup must leave chunked result writes to the scanner's own script scope")
    require(scan_script, "Write-OmittedDocument\n    $firstSizes",
            "the scanner must initialize omitted-file results after reading its request")


def main():
    manifest = json.loads((EXTENSION / "extension.json").read_text(encoding="utf-8"))
    capabilities = manifest["capabilities"]
    if manifest.get("configurationHandler") != "configureHashes":
        fail("Plugin Manager must invoke the Same Files hash configuration handler")
    if "ui.dialogs" not in capabilities:
        fail("hash configuration must use the Salamatrix dialog capability")
    if "panels.read" not in capabilities:
        fail("Same Files cannot read the other panel without panels.read")
    file_system = manifest["fileSystems"][0]
    actions = file_system["actions"]
    show = next(item for item in actions if item.get("id") == "showLocation")
    if (show.get("default") is not True or show.get("refresh") is not False or
            show.get("refreshAfterAction") is not True):
        fail("the default prompt action must run asynchronously and refresh after its scan returns")
    scan = next(item for item in actions if item.get("id") == "scanFolder")
    if scan.get("panelMenu") is not True or scan.get("handler") != "scanFolder":
        fail("Choose folders must stay on the panel menu")
    scan_other = next(item for item in actions if item.get("id") == "scanOther")
    for long_running_action in (scan, scan_other):
        if (long_running_action.get("refresh") is not False or
                long_running_action.get("refreshAfterAction") is not True):
            fail("folder scans must refresh only after their asynchronous action returns")
    stop = next(item for item in actions if item.get("id") == "stopScan")
    if stop.get("cancelStorageKey") != "scan.cancel":
        fail("Stop search must signal the active scan directly through Salamatrix storage")
    erase = next(item for item in actions if item.get("id") == "eraseResults")
    if (erase.get("handler") != "eraseResults" or erase.get("panelMenu") is not True or
            erase.get("refresh") is not False):
        fail("Erase results must run asynchronously from the panel context menu")
    if int(file_system.get("refreshIntervalMs", 0)) != 0:
        fail("Same Files must not start background list workers while its scan owns progress")

    main_script = (EXTENSION / "main.ps1").read_text(encoding="utf-8")
    require(main_script, "folderpicker", "the folder dialog must use the Salamatrix folder picker")
    require(main_script, "function Get-OtherDiskFolder", "Scan other panel must resolve a disk folder")
    require(main_script, "StartsWith('note~')", "the prompt row must not open Explorer")
    require(main_script, "function Read-SearchFolders", "one dialog collects one or two folders")
    require(main_script, "function Show-HashConfiguration",
            "the Plugin Manager handler must show hash settings in Salamatrix UI")
    require(main_script, "$Salamander.ui.Dialog(",
            "hash settings must use a Salamatrix dialog")
    configuration_dialog = function_source(main_script, "Show-HashConfiguration")
    require(configuration_dialog,
            "$dialog.SetCheckboxSelection($controlIds.ToArray(), 'ok', 1, 2)",
            "the native dialog must enforce the minimum and maximum before it is shown")
    require(configuration_dialog,
            "if ($chosen.Count -lt 1 -or $chosen.Count -gt 2)",
            "the handler must retain a defensive selection check before saving")
    if "while ($true)" in configuration_dialog:
        fail("the configuration dialog must not rely on a retry after invalid selection")
    worker_script = (ROOT / "src" / "plugins" / "powershellruntime" / "runtime" /
                     "salamatrix_worker.ps1").read_text(encoding="utf-8")
    require(worker_script, "salamander.ui.dialog.checkboxSelection",
            "the PowerShell dialog facade must expose native checkbox selection groups")
    package_host = (ROOT / "src" / "plugins" / "salamatrix" /
                    "salamatrix_packages.cpp").read_text(encoding="utf-8")
    require(package_host, 'method == "salamander.ui.dialog.checkboxSelection"',
            "the host must configure selection groups before opening the native dialog")
    require(package_host, "RuntimeDialogApplyCheckboxSelections(binding)",
            "native checkbox changes must update the group without a nested worker RPC")
    require(package_host, "std::vector<int> ChecksumHasherAlgorithms;",
            "the checksum session must retain its complete requested algorithm list")
    require(package_host, "package->ChecksumHasherAlgorithms = algorithms;",
            "CreateHasher must remember the algorithms used to initialize the session")
    require(package_host, "algorithms = package->ChecksumHasherAlgorithms;",
            "HashFileWithSession must serialize every digest configured for its session")
    if ('if (method == "salamander.checksum.hashFileWithSession")' not in package_host or
            '}\n        if (!Runtime::Protocol::Json::FindStringMember(\n'
            '                payloadJson, "path", &pathUtf8)' not in package_host):
        fail("Checksum session dispatch must parse and pass the requested file path")
    require(main_script, "hash.algorithms",
            "selected hash algorithms must be persisted in Salamatrix storage")
    require(main_script, "function Get-SameFilesHashEngine",
            "configuration must detect whether the Checksum plugin is active")
    require(main_script, "if ($handler -eq 'configureHashes')",
            "the manifest configuration handler must dispatch to the dialog")
    if "System.Windows.Forms" in main_script or "PickFolder(" in main_script:
        fail("Same Files must use the Salamatrix dialog instead of a private or single-folder picker")
    require(main_script, "OperationProgress",
            "the search must open the file-operation progress dialog")
    require(main_script,
            "OperationProgress([string]$Text.searchTitle, $true)",
            "Same Files must show its operation-specific status in the native dialog")
    wait_for_scan = function_source(main_script, "Wait-ForDuplicateSearch")
    require(wait_for_scan, "The host did not create the operation progress dialog.",
            "a missing progress bridge must fail instead of starting an uninterruptible scan")
    if "Request-SameFilesRefresh" in wait_for_scan:
        fail("scan result refresh must happen after the queued action returns")
    require(main_script, "$checksumApi.CreateHasher",
            "Same Files must create one Checksum session for its selected algorithms")
    require(main_script, "$checksumApi.HashFileWithSession",
            "candidate hashes must use the reusable Checksum session")
    require(main_script, "$checksumApi.DestroyHasher",
            "the Checksum session must be released after the scan")
    require(main_script, "$hashProvider = {",
            "Same Files must pass the checksum provider into its scanner")
    require(main_script, "Storage = Get-ExtensionStorage",
            "the scanner must receive the Salamatrix storage object directly")
    require(main_script, "& $scanPath @scanArguments",
            "the panel action must invoke the storage-backed scanner")
    require(main_script, "function Request-SameFilesRefresh",
            "result erasure must refresh the panel")
    refresh_panel = function_source(main_script, "Request-SameFilesRefresh")
    require(refresh_panel, "panelSide", "result erasure must target its originating panel")
    require(refresh_panel, "$Salamander.left_side", "result erasure supports the left panel")
    require(refresh_panel, "$Salamander.right_side", "result erasure supports the right panel")
    require(refresh_panel, "Get-ObjectProperty $activeTab 'tab'",
            "result erasure checks the active tab before refreshing")
    require(refresh_panel, "$side.Refresh($true, $false)",
            "result erasure must force the virtual filesystem panel to reload")
    require(refresh_panel, "salamatrix:SameFiles!duplicates",
            "result erasure must not refresh a panel that navigated away from Same Files")
    if "$fileOperations.Refresh()" in refresh_panel:
        fail("Same Files must refresh its virtual panel through Salamatrix.Sides")
    erase_results = function_source(main_script, "Erase-DuplicateResults")
    require(erase_results, "Test-ScanRunning", "result erasure must not race an active scan")
    require(erase_results, "Clear-ScanTransientData", "result erasure clears scan controls")
    require(erase_results, "Clear-ScanResultData", "result erasure removes saved result chunks")
    require(erase_results, "Remove-StorageValue 'scan.status'",
            "result erasure returns the panel to its initial no-search state")
    require(erase_results, "Request-SameFilesRefresh",
            "result erasure refreshes the originating panel")
    require(main_script, "if ($handler -eq 'eraseResults')",
            "the Erase results manifest action is dispatched")

    salamatrix_packages = (ROOT / "src" / "plugins" / "salamatrix" /
                           "salamatrix_packages.cpp").read_text(encoding="utf-8-sig")
    manifest_parser = (ROOT / "src" / "plugins" / "salamatrix" /
                       "salamatrix_manifest.cpp").read_text(encoding="utf-8-sig")
    extensions_api = (ROOT / "src" / "plugins" / "salamatrix" /
                      "salamatrix_extensions.h").read_text(encoding="utf-8-sig")
    plugin_manager = (ROOT / "src" / "dialogs5.cpp").read_text(encoding="utf-8-sig")
    require(manifest_parser, "configurationHandler",
            "the manifest parser must validate a custom configuration handler")
    require(extensions_api, "ExtensionManagementConfigure",
            "the extension service must expose configuration management")
    require(extensions_api, "SALAMATRIX_EXTENSIONS_VERSION_1_5",
            "custom configuration must be appended to the extension service ABI")
    require(plugin_manager, "ExtensionFlagConfiguration",
            "Plugin Manager must enable Configuration for custom handlers")
    require(plugin_manager, "extensions->ConfigureExtension",
            "the Configuration button must invoke the registered handler")
    require(salamatrix_packages, "salamatrix.configuration",
            "the package runtime must dispatch a one-shot configuration command")
    require(salamatrix_packages, "QueueExtensionConfiguration",
            "custom modal configuration must be queued off the UI thread")
    require(manifest_parser, '"refreshAfterAction"',
            "the manifest parser must accept deferred action refreshes")
    execute_action_start = salamatrix_packages.find(
        "BOOL PackageManager::ExecuteFileSystemAction(")
    execute_action_end = salamatrix_packages.find(
        "struct ActionOperationsRequest", execute_action_start)
    if execute_action_start < 0 or execute_action_end < 0:
        fail("file-system action dispatch is missing")
    execute_action = salamatrix_packages[execute_action_start:execute_action_end]
    require(execute_action, "action.RefreshAfterAction",
            "the manifest refresh setting must be carried into the queued task")
    require(salamatrix_packages, "task->RefreshAfterAction = refreshAfterAction",
            "queued file-system tasks must retain the post-action refresh setting")
    action_thread_start = salamatrix_packages.find(
        "DWORD WINAPI PackageManager::FileSystemActionThreadProc(")
    action_thread_end = salamatrix_packages.find(
        "void PackageManager::RefreshFileSystemActionPanel(", action_thread_start)
    if action_thread_start < 0 or action_thread_end < 0:
        fail("queued file-system action completion refresh is missing")
    action_thread = salamatrix_packages[action_thread_start:action_thread_end]
    require(action_thread, "task->RefreshAfterAction",
            "queued actions must retain their manifest post-action refresh setting")
    action_return = action_thread.find("ExecuteFileSystemActionNow(")
    action_refresh = action_thread.find("RefreshFileSystemActionPanel(task)")
    if action_return < 0 or action_refresh < action_return:
        fail("the originating panel must refresh after its action handler returns")
    refresh_request_start = salamatrix_packages.find(
        "void PackageManager::RefreshFileSystemActionPanel(")
    refresh_callback_start = salamatrix_packages.find(
        "BOOL WINAPI PackageManager::FileSystemActionRefreshOnMainThread(")
    if refresh_request_start < 0 or refresh_callback_start < 0:
        fail("queued file-system refresh request is missing")
    refresh_request = salamatrix_packages[refresh_request_start:refresh_callback_start]
    require(refresh_request, "InvokeOnMainThread",
            "queued panel refresh must use Salamander's UI-thread dispatcher")
    refresh_callback_end = salamatrix_packages.find(
        "BOOL WINAPI PackageManager::ManagementCallback(", refresh_callback_start)
    if refresh_callback_start < 0 or refresh_callback_end < 0:
        fail("queued action refresh must run through Salamander's main-thread dispatcher")
    refresh_callback = salamatrix_packages[refresh_callback_start:refresh_callback_end]
    require(refresh_callback, "ExpectedPath",
            "queued refresh must leave a panel that navigated away untouched")
    require(refresh_callback, "Sides->Refresh",
            "queued refresh must reload the originating physical panel")
    invocation_start = salamatrix_packages.find("static std::string Invocation(")
    invocation_end = salamatrix_packages.find("static void AppendPanelNavigation(", invocation_start)
    if invocation_start < 0 or invocation_end < 0:
        fail("file-system action invocation builder is missing")
    invocation_builder = salamatrix_packages[invocation_start:invocation_end]
    require(invocation_builder, "panelSide", "file-system actions retain their physical panel")
    context_start = salamatrix_packages.find("virtual void WINAPI ContextMenu(")
    context_end = salamatrix_packages.find("virtual BOOL WINAPI HandleMenuMsg(", context_start)
    if context_start < 0 or context_end < 0:
        fail("file-system context-menu implementation is missing")
    context_menu = salamatrix_packages[context_start:context_end]
    require(context_menu, "fileSystemActionPending",
            "context actions observe the package's queued file-system work")
    require(context_menu, "Storage::StorageValueBoolean",
            "Stop search requires the active Boolean cancellation key")
    require(context_menu, "action.CancelStorageKey.empty()",
            "only a live cancellation action remains visible while work is pending")
    require(context_menu, "else if (!action.Separator && !action.CancelStorageKey.empty())",
            "cancel actions are hidden when no file-system action is pending")
    runtime_worker = (ROOT / "src" / "plugins" / "powershellruntime" / "runtime" /
                      "salamatrix_worker.ps1").read_text(encoding="utf-8")
    for marker in (
        "Add-Member ScriptMethod OperationProgress",
        "salamander.ui.operationProgress.update",
        "salamander.ui.operationProgress.cancelled",
        "salamander.ui.operationProgress.paused",
        "salamander.ui.operationProgress.close",
    ):
        require(runtime_worker, marker,
                "PowerShell scan progress must update, cancel, pause, and close through Salamatrix")
    release_root = ROOT / "build" / "salamander" / "Release_x64"
    for source_path, release_path in (
        (EXTENSION / "extension.json", release_root / "extensions" / "same-files" / "extension.json"),
        (EXTENSION / "main.ps1", release_root / "extensions" / "same-files" / "main.ps1"),
        (EXTENSION / "scan.ps1", release_root / "extensions" / "same-files" / "scan.ps1"),
        (ROOT / "src" / "plugins" / "powershellruntime" / "runtime" / "salamatrix_worker.ps1",
         release_root / "plugins" / "extension-runtimes" / "powershellruntime" / "runtime" /
         "salamatrix_worker.ps1"),
    ):
        if release_path.is_file() and source_path.read_text(encoding="utf-8") != \
                release_path.read_text(encoding="utf-8"):
            fail(f"Release x64 payload is stale: {release_path.relative_to(ROOT)}")
    release_locales = release_root / "extensions" / "same-files" / "locales"
    if release_locales.is_dir():
        source_locales = {path.name: path for path in LOCALES.glob("*.json")}
        staged_locales = {path.name: path for path in release_locales.glob("*.json")}
        if source_locales.keys() != staged_locales.keys():
            fail("Release x64 Same Files locale inventory is stale")
        for name, source_path in source_locales.items():
            staged_path = staged_locales[name]
            if source_path.read_text(encoding="utf-8") != staged_path.read_text(encoding="utf-8"):
                fail(f"Release x64 locale payload is stale: {staged_path.relative_to(ROOT)}")
    require(main_script, "@('SHA256', 'SHA512')",
            "the default hash selection must remain SHA-256 and SHA-512")
    require(main_script, "cancelStorageKey = 'scan.cancel'",
            "the native hash worker must observe the Salamatrix stop flag")
    require(main_script, "scan.pause",
            "pause in the progress dialog must reach the scanner through storage")
    require(main_script, "if ($null -eq $Progress) { return $true }",
            "a missing progress dialog must not block the panel")
    require(main_script, "BeginElevatedRead",
            "protected files must use one elevated read")
    if "files.read" not in capabilities:
        fail("Same Files cannot read protected files without files.read")
    if "file-operations" not in capabilities:
        fail("Same Files must delete through the Salamatrix file operation")
    if "icons" not in capabilities:
        fail("Same Files must use the Salamatrix file icon feature")
    if "storage" not in capabilities:
        fail("Same Files must keep its result in Salamatrix storage")
    require(main_script, "function Write-StoredText",
            "the saved search must use Salamatrix storage")
    require_storage_only_scan(main_script, (EXTENSION / "scan.ps1").read_text(encoding="utf-8"))
    require(main_script, "file_operations",
            "delete must use the Salamatrix file operation")
    require(main_script, "DeletePaths",
            "delete must use the explicit-path file operation")
    delete_copies = function_source(main_script, "Remove-FrameworkCopies")
    require(delete_copies, "DeletePaths($batch, $false, $true",
            "delete must use the panel file-operation progress dialog")
    require(delete_copies, "$InvertRecycleBin",
            "Shift+Delete must invert the recycle setting for that delete")
    require(main_script, "shiftDelete",
            "the file-system delete invocation must carry Shift")
    pathops = (ROOT / "src" / "pathops.cpp").read_text(encoding="utf-8")
    require(pathops, "DeleteValidatedPathsWithPanelProgress",
            "explicit panel delete must use the file-operation worker")
    require(pathops, "StartProgressDialog",
            "panel delete must open the file progress dialog")
    require(pathops, "IFileOperation",
            "the default explicit delete must keep the shell operation")
    require(pathops, "script->InvertRecycleBin = invertRecycleBin",
            "Shift+Delete must invert recycle use inside the worker script")
    dialogs = (ROOT / "src" / "dialogs.cpp").read_text(encoding="utf-8")
    wait_start = dialogs.find("void WaitForProgressDialogThread(")
    wait_end = dialogs.find("\nBOOL StartProgressDialog(", wait_start)
    if wait_start < 0 or wait_end < 0:
        fail("the file progress wait is missing")
    progress_wait = dialogs[wait_start:wait_end]
    require(progress_wait, "QS_SENDMESSAGE",
            "the file progress wait must deliver cross-thread prompts")
    if "QS_ALLINPUT" in progress_wait or "QS_PAINT" in progress_wait:
        fail("the file progress wait must leave posted input queued while the extension worker is blocked")
    packages = (ROOT / "src" / "plugins" / "salamatrix" / "salamatrix_packages.cpp").read_text(encoding="utf-8")
    require(packages, "AppendJsonBool(&invocation, \"shiftDelete\"",
            "the virtual file system must record Shift when Delete is pressed")
    require(packages, "DeletePathsWithPanelProgress",
            "panel delete must call the appended host method")
    require(packages, "\"panelDelete\"",
            "the host must recognize the panel delete request")
    for worker in (
        ROOT / "src" / "plugins" / "powershellruntime" / "runtime" / "salamatrix_worker.ps1",
        ROOT / "src" / "plugins" / "javascriptruntime" / "runtime" / "salamatrix_worker.mjs",
        ROOT / "src" / "plugins" / "pythonruntime" / "runtime" / "salamatrix_worker.py",
        ROOT / "src" / "plugins" / "phpruntime" / "runtime" / "salamatrix_worker.php",
        ROOT / "src" / "plugins" / "luaruntime" / "runtime" / "salamatrix_worker.lua",
        ROOT / "src" / "plugins" / "automation" / "runtime" / "salamatrix_worker.ps1",
        ROOT / "src" / "plugins" / "automation" / "runtime" / "salamatrix_worker.py",
        ROOT / "src" / "plugins" / "automation" / "runtime" / "salamatrix_worker.php",
    ):
        worker_text = worker.read_text(encoding="utf-8")
        require(worker_text, "panelDelete", f"{worker.name} must expose panel delete")
        require(worker_text, "invertRecycleBin", f"{worker.name} must expose Shift+Delete")
    require(main_script, "fileIcon",
            "panel rows must use the Salamatrix file icon")
    require(main_script, "function Get-DuplicateIconPngMap",
            "duplicate rows must request native Salamatrix PNG icons")
    manifest_hash = next(
        column for column in manifest["fileSystems"][0].get("columns", [])
        if column.get("id") == "hash")
    require(manifest_hash.get("description", ""), "Selected hash algorithms",
            "the hash column must describe the configurable digest selection")
    icons = function_source(main_script, "Get-DuplicateIconPngMap")
    require(icons, "$iconsApi.Lookup($batch.ToArray(), 48, $true)",
            "duplicate rows must use the batched Salamatrix icon lookup result")
    require(icons, "Get-ObjectProperty $response 'icons'",
            "duplicate rows must consume the native lookup's icon records")
    require(main_script, "-IconPng $iconPng",
            "duplicate rows must pass lookup PNGs through the filesystem item field")
    require(main_script, "maxBatchBytes = 700 * 1024",
            "PNG-bearing duplicate rows must keep host frames below the protocol limit")
    scan_script = (EXTENSION / "scan.ps1").read_text(encoding="utf-8")
    require(scan_script, "$secondSizes", "two folders are compared separately from one folder")
    require(scan_script, "secondHashes", "a compare keeps only content that exists in both folders")
    require(scan_script, ',"sha256":',
            "recovery rows must keep the SHA-256 lookup key alongside the dual-hash key")
    require(scan_script, "Write-ScanStoredText 'groups'",
            "groups, omitted files, and recovery catalogs must use Salamatrix storage")
    require(scan_script, "scan.pause",
            "the scanner must wait while the progress dialog is paused")
    require(scan_script, "scan.cancel",
            "the scanner must stop when the storage cancellation flag is set")
    pause_wait = function_source(scan_script, "Wait-IfScanPaused")
    require(pause_wait, "Update-ScanControl $false",
            "the scanner must use cached pause and cancel state between control polls")
    require(pause_wait, "Update-ScanControl $true",
            "a paused scan must keep polling controls while it waits")
    require(scan_script, "fileDone",
            "the scanner must report progress inside the current file")
    require(scan_script, "$script:HashProvider",
            "the scanner must accept the Salamatrix checksum provider")
    require(scan_script, "Get-ScanOperationText",
            "the storage status and operation dialog must identify the active scan phase")
    require(scan_script, "$script:HashBuffer",
            "the scanner must reuse one hash buffer")
    require(scan_script, "function Get-ScanHashAlgorithms",
            "the scanner must read and validate the Salamatrix hash selection")
    require(scan_script, "hash.algorithms",
            "the scanner must use the configured Salamatrix storage value")
    require(scan_script, "$script:HashAlgorithms",
            "the scanner must hash with the selected algorithms")
    require(scan_script, "SameFilesCrc32",
            "the script hashing path must support CRC32")
    require(scan_script, "$script:Hashers[$algorithm].TransformBlock",
            "script hashing must stream selected cryptographic algorithms")
    require(scan_script, "$script:HashingAlgorithms",
            "the script must include SHA-256 as the recovery index")
    for obsolete in ("$script:PartialBytes", "Add-SampledHashes", "Add-FullHashes",
                     "Get-SampleKey", "function Get-ContentHash {"):
        if obsolete in scan_script:
            fail(f"the scanner must not retain sample or second-pass hashing: {obsolete}")
    require(scan_script, "FindFirstFileExW",
            "directory listing must read each file name and size once")
    require(scan_script, "SameFilesDirectoryBatchCallback",
            "native listing must stream entries back in bounded batches")
    require(scan_script, "'SameFilesFinder' -as [type]",
            "repeated scans in the same PowerShell host must reuse the native enumerator")
    require(scan_script, "bufferedEntries >= 128 || elapsed >= 200",
            "native listing must flush batches by size or time")
    require(scan_script, "Add-TreeDirectoryBatch",
            "the scanner must process directory entries as they are enumerated")
    require(scan_script, "Get-ScanProgressStatus $Phase",
            "the native progress status must include localized phase counts")
    sized_file = function_source(scan_script, "Add-SizedFile")
    if "Update-ScanProgress" in sized_file:
        fail("file enumeration must not perform a UI update for every file")
    worker = (ROOT / "src" / "worker.cpp").read_text(encoding="utf-8-sig")
    require(worker, "fileTotal == 0 ? -1 : CaclProg(fileCurrent, fileSize)",
            "an unknown current-file total must animate instead of displaying 0 percent")
    require(worker, "totalSize == 0 ? -1 : CaclProg(done, total)",
            "an unknown whole-operation total must animate instead of displaying 0 percent")
    dialogs = (ROOT / "src" / "dialogs.cpp").read_text(encoding="utf-8-sig")
    require(dialogs, "SummaryProgress < 0 ? TBPF_INDETERMINATE : TBPF_NORMAL",
            "the taskbar must indicate unknown progress without showing a false percentage")
    require(dialogs, "if (SummaryProgressCache >= 0)",
            "unknown taskbar progress must not be converted to a completed value")
    hasher = function_source(scan_script, "Get-ContentHashes")
    require(hasher, "[IO.FileShare]::Read",
            "hash reads must prevent concurrent writers from changing bytes mid-hash")
    require(hasher, "$script:Hashers[$algorithm].TransformBlock",
            "selected algorithms must process every streamed file block")
    require(hasher, "$hasher.TransformFinalBlock",
            "selected cryptographic hashes must finalize after the full read")
    require(hasher, "$script:Crc32Algorithm.Append",
            "CRC32 must process the same full-file stream")
    require(hasher, "while ($remaining -gt 0)",
            "hashing must read the full file rather than sample its edges")
    if ".Seek(" in hasher or "SeekOrigin" in hasher:
        fail("full-file hashing must not seek to a sample region")
    if "New-Object byte[] 1048576" in hasher or "$hasher.Dispose()" in hasher:
        fail("each file must not allocate or destroy its own hash")
    if "Initialize-ContentHash" not in hasher:
        fail("shared hash state must be reset for each candidate")
    content_hashes = function_source(scan_script, "Add-ContentHashes")
    require(content_hashes, "Get-ContentHashes ([string]$path) $size",
            "each same-size candidate must be fully hashed once")
    require(main_script, "function Get-ContentSha256",
            "protected-file recovery must keep using the host SHA-256 lookup")
    repair = function_source(main_script, "Repair-ProtectedDuplicates")
    require(repair, "Get-ContentSha256 $group",
            "recovery must look up existing dual-hash groups by their SHA-256 digest")
    require(repair, "Get-ContentSha256 $row",
            "recovery catalogs must expose the primary SHA-256 lookup digest")
    listing = function_source(main_script, "Show-DuplicateListing")
    rows = function_source(main_script, "Add-ListedDuplicateFiles")
    if "-Directory $true" in listing:
        fail("duplicate copies must be separate files, not one folder per set")
    if "'f~' +" not in rows:
        fail("every copy needs its own panel id")
    running = listing.find("$state -eq 'running'")
    listed = listing.find("$listed = ConvertTo-ItemArray")
    early = listing.find("\n        return", running)
    if running < 0 or listed < 0 or early < 0 or early > listed:
        fail("a running search must keep the status row until every copy can be listed")

    for locale in sorted(LOCALES.glob("*.json")):
        document = json.loads(locale.read_text(encoding="utf-8-sig"))
        strings = document["strings"]
        missing = [name for name in STRINGS if not strings.get(name)]
        if missing:
            fail(f"{locale.name} is missing {', '.join(missing)}")
        if "{0}" not in strings["hashOperation"]:
            fail(f"{locale.name} must format the selected hash algorithms")
        localized_actions = document["fileSystems"]["duplicates"]["actions"]
        if not localized_actions.get("eraseResults"):
            fail(f"{locale.name} is missing the Erase results action title")
        title = document["fileSystems"]["duplicates"]["actions"]["scanFolder"]
        if title.endswith("...") is False or not title.strip():
            fail(f"{locale.name} has no folder action title")

    listing = function_source(main_script, "Show-DuplicateListing")
    require(listing, "$Text.noScan",
            "an erased search must return the panel to its initial prompt row")

    with tempfile.TemporaryDirectory(prefix="same-files-") as temp:
        folder = Path(temp)
        left = folder / "left"
        right = folder / "right"
        data = folder / "data"
        left.mkdir()
        right.mkdir()
        data.mkdir()
        run_configuration(data, [{
            "actions": [
                {"type": "assert", "okEnabled": True,
                 "checked": ["algorithm3", "algorithm4"],
                 "enabled": ["algorithm3", "algorithm4"],
                 "disabled": ["algorithm0", "algorithm1", "algorithm2"]},
                {"type": "toggle", "id": "algorithm1", "checked": True,
                 "accepted": False},
                {"type": "toggle", "id": "algorithm4", "checked": False,
                 "accepted": True},
                {"type": "assert", "okEnabled": True,
                 "checked": ["algorithm3"],
                 "enabled": ["algorithm0", "algorithm1", "algorithm2", "algorithm3", "algorithm4"],
                 "disabled": []},
                {"type": "toggle", "id": "algorithm1", "checked": True,
                 "accepted": True},
                {"type": "assert", "okEnabled": True,
                 "checked": ["algorithm1", "algorithm3"],
                 "enabled": ["algorithm1", "algorithm3"],
                 "disabled": ["algorithm0", "algorithm2", "algorithm4"]},
                {"type": "toggle", "id": "algorithm0", "checked": True,
                 "accepted": False},
            ],
            "result": "ok",
        }], "MD5,SHA256")
        run_configuration(data, [{
            "actions": [
                {"type": "toggle", "id": "algorithm3", "checked": False,
                 "accepted": True},
                {"type": "toggle", "id": "algorithm4", "checked": False,
                 "accepted": True},
                {"type": "assert", "okEnabled": False, "checked": [],
                 "enabled": ["algorithm0", "algorithm1", "algorithm2", "algorithm3", "algorithm4"],
                 "disabled": []},
            ],
            "result": "cancel",
        }], "", expect_saved=False)
        run_configuration(data, [{
            "actions": [
                {"type": "toggle", "id": "algorithm3", "checked": False,
                 "accepted": True},
                {"type": "toggle", "id": "algorithm4", "checked": False,
                 "accepted": True},
                {"type": "toggle", "id": "algorithm0", "checked": True,
                 "accepted": True},
                {"type": "assert", "okEnabled": True,
                 "checked": ["algorithm0"],
                 "enabled": ["algorithm0", "algorithm1", "algorithm2", "algorithm3", "algorithm4"],
                 "disabled": []},
            ],
            "result": "ok",
        }], "CRC32")
        (left / "same.txt").write_bytes(b"hello")
        (left / "pair.txt").write_bytes(b"hello")
        (left / "only-left.txt").write_bytes(b"aaa")
        (right / "same-right.txt").write_bytes(b"hello")
        (right / "only-right.txt").write_bytes(b"bbb")
        run_scan(data, [str(left)])
        single = read_groups(data)
        if len(single) != 1 or set(names(single[0])) != {"same.txt", "pair.txt"}:
            fail(f"one folder should list only its own duplicate, got {single}")
        expected_hash = (
            hashlib.sha256(b"hello").hexdigest().upper() + ":" +
            hashlib.sha512(b"hello").hexdigest().upper())
        if single[0].get("hash") != expected_hash:
            fail("duplicate groups must store both complete content hashes")
        if single[0].get("sha256") != hashlib.sha256(b"hello").hexdigest().upper():
            fail("duplicate groups must retain the SHA-256 recovery index")
        checksum_provider_data = folder / "checksum-provider-data"
        checksum_provider_data.mkdir()
        run_scan(checksum_provider_data, [str(left)], checksum_provider=True)
        checksum_provider_groups = read_groups(checksum_provider_data)
        if (len(checksum_provider_groups) != 1 or
                set(names(checksum_provider_groups[0])) != {"same.txt", "pair.txt"} or
                checksum_provider_groups[0].get("hash") != expected_hash or
                checksum_provider_groups[0].get("sha256") !=
                hashlib.sha256(b"hello").hexdigest().upper()):
            fail(f"Checksum-provider results must find the same full-file duplicates: {checksum_provider_groups}")
        checksum_error_data = folder / "checksum-error-data"
        checksum_error_data.mkdir()
        run_scan(checksum_error_data, [str(left)], checksum_provider=True,
                 checksum_error_code=123)
        checksum_error_status = json.loads(
            (checksum_error_data / "status.json").read_text(encoding="utf-8-sig"))
        if (checksum_error_status.get("state") != "failed" or
                "checksum provider returned error code 123" not in
                checksum_error_status.get("message", "").lower()):
            fail(f"Checksum provider errors must fail the scan, got {checksum_error_status}")
        run_scan(data, [str(left), str(right)])
        compared = read_groups(data)
        if len(compared) != 1 or set(names(compared[0])) != {"same.txt", "pair.txt", "same-right.txt"}:
            fail(f"two folders should list the shared content, got {compared}")
        shared = folder / "shared"
        shared.mkdir()
        (shared / "same.txt").write_bytes(b"hello")
        (shared / "pair.txt").write_bytes(b"hello")
        run_scan(data, [str(shared)])
        stored = read_groups(data)
        if len(stored) != 1 or set(names(stored[0])) != {"same.txt", "pair.txt"}:
            fail(f"the Salamatrix storage scan should keep duplicate results, got {stored}")
        run_scan(data, [str(shared)], algorithms="MD5")
        md5_groups = read_groups(data)
        if (len(md5_groups) != 1 or
                md5_groups[0].get("hash") != hashlib.md5(b"hello").hexdigest().upper() or
                md5_groups[0].get("sha256") != hashlib.sha256(b"hello").hexdigest().upper()):
            fail(f"one selected algorithm must drive the group hash and keep the recovery key: {md5_groups}")
        stored_algorithms = json.loads(
            (data / "storage.json").read_text(encoding="utf-8-sig"))
        if stored_algorithms.get("hash.algorithms") != "MD5":
            fail("the scanner must consume the selected Salamatrix Storage value")
        run_scan(data, [str(shared)], algorithms="CRC32,SHA1")
        combined_groups = read_groups(data)
        expected_combined = (
            f"{zlib.crc32(b'hello') & 0xffffffff:08X}:" +
            hashlib.sha1(b"hello").hexdigest().upper())
        if (len(combined_groups) != 1 or
                combined_groups[0].get("hash") != expected_combined or
                combined_groups[0].get("sha256") != hashlib.sha256(b"hello").hexdigest().upper()):
            fail(f"two selected algorithms must be used in canonical order: {combined_groups}")
        run_scan(data, [str(shared)], algorithms="CRC32,MD5,SHA1")
        invalid_selection_groups = read_groups(data)
        if (len(invalid_selection_groups) != 1 or
                invalid_selection_groups[0].get("hash") != expected_hash):
            fail("an invalid stored selection must safely fall back to SHA-256 and SHA-512")
        snapshot = json.loads((data / "storage.json").read_text(encoding="utf-8-sig"))
        if "scan.request" not in snapshot or "scan.status" not in snapshot:
            fail("the scan request and status must be present in Salamatrix storage")
        if "request.json" in snapshot or not any(key.startswith("groups.") for key in snapshot):
            fail("scan requests and groups must use Salamatrix storage keys, not scratch files")
        prefix = b"P" * 65536
        wide = folder / "wide"
        other = folder / "wide-right"
        wide.mkdir()
        other.mkdir()
        (wide / "same-a.bin").write_bytes(prefix + b"SAME")
        (wide / "same-b.bin").write_bytes(prefix + b"SAME")
        (wide / "full-a.bin").write_bytes(prefix + b"AAA")
        (wide / "full-b.bin").write_bytes(prefix + b"BBB")
        (wide / "only.bin").write_bytes(prefix + b"ONLY")
        edge_prefix = b"E" * 32768
        edge_suffix = b"Z" * 32768
        (wide / "middle-a.bin").write_bytes(edge_prefix + b"A" * 1024 + edge_suffix)
        (wide / "middle-b.bin").write_bytes(edge_prefix + b"B" * 1024 + edge_suffix)
        run_scan(data, [str(wide)])
        full_hashed = read_groups(data)
        if len(full_hashed) != 1 or set(names(full_hashed[0])) != {"same-a.bin", "same-b.bin"}:
            fail(f"full-file hashes must reject same-size files with different contents, got {full_hashed}")
        large = folder / "large"
        large.mkdir()
        large_content = bytes(index & 0xff for index in range(2 * 1024 * 1024 + 4096))
        changed_content = bytearray(large_content)
        changed_content[1024 * 1024 + 17] ^= 0xff
        (large / "large-a.bin").write_bytes(large_content)
        (large / "large-b.bin").write_bytes(large_content)
        (large / "large-middle-diff.bin").write_bytes(changed_content)
        run_scan(data, [str(large)])
        streamed = read_groups(data)
        if len(streamed) != 1 or set(names(streamed[0])) != {"large-a.bin", "large-b.bin"}:
            fail(f"dual hashes must cover every streamed block, got {streamed}")
        (other / "same-c.bin").write_bytes(prefix + b"SAME")
        (other / "tail.bin").write_bytes(prefix + b"AAA")
        run_scan(data, [str(wide), str(other)])
        compared_wide = read_groups(data)
        found = {frozenset(names(group)) for group in compared_wide}
        expected = {
            frozenset({"same-a.bin", "same-b.bin", "same-c.bin"}),
            frozenset({"full-a.bin", "tail.bin"}),
        }
        if found != expected:
            fail(f"two folders must compare complete file contents, got {compared_wide}")
        progressed = folder / "progressed"
        progress_data = folder / "progress-data"
        progress_log = folder / "progress.jsonl"
        progressed.mkdir()
        progress_data.mkdir()
        for index in range(384):
            (progressed / f"item-{index:04}.bin").write_bytes(
                bytes([index & 0xff]) * (index + 1))
        duplicate_content = bytes(range(256)) * 2
        (progressed / "duplicate-a.bin").write_bytes(duplicate_content)
        (progressed / "duplicate-b.bin").write_bytes(duplicate_content)
        run_scan(progress_data, [str(progressed)], progress_log)
        progress_events = [
            json.loads(line) for line in progress_log.read_text(encoding="utf-8-sig").splitlines()
            if line.strip()
        ]
        listing_events = [
            event for event in progress_events
            if event.get("status", "").startswith("Listing files:")
        ]
        if len(listing_events) < 2 or not any(
                event["fileDone"] == 0 and event["fileTotal"] == 0 and
                event["totalDone"] == 0 and event["totalSize"] == 0 and
                int(event["status"].rsplit(":", 1)[1].strip()) > 0
                for event in listing_events):
            fail(f"listing must report discovered files while totals are unknown, got {listing_events}")
        if not any(event["status"].startswith("Hashing SHA-256 + SHA-512 (")
                   for event in progress_events):
            fail("hashing progress must identify the phase and report candidates")
        if not any(event["status"].startswith("Comparing hashes (")
                   for event in progress_events):
            fail("matching progress must identify the phase and report groups")
        final_status = json.loads(
            (progress_data / "status.json").read_text(encoding="utf-8-sig"))
        if (final_status.get("state") != "complete" or
                final_status.get("scanned") != len(list(progressed.iterdir())) or
                final_status.get("total") != final_status.get("scanned")):
            fail(f"matching counters must not replace the final scan totals, got {final_status}")
        cancel_folder = folder / "cancelled"
        cancel_data = folder / "cancel-data"
        cancel_log = folder / "cancel.jsonl"
        cancel_folder.mkdir()
        cancel_data.mkdir()
        for index in range(128):
            (cancel_folder / f"item-{index:04}.bin").write_bytes(b"cancel test")
        run_scan(cancel_data, [str(cancel_folder)], cancel_log, cancel_after_update=1)
        cancel_status = json.loads(
            (cancel_data / "status.json").read_text(encoding="utf-8-sig"))
        if cancel_status.get("state") != "cancelled":
            fail(f"the operation-progress cancel signal must stop an active scan, got {cancel_status}")
    print("PASS: Same Files folder dialog and compare")
    return 0


def names(group):
    return [Path(path).name for path in group["paths"]]


def read_groups(data):
    document = json.loads((data / "groups.json").read_text(encoding="utf-8-sig"))
    omitted = json.loads((data / "omitted.json").read_text(encoding="utf-8-sig"))
    for name in ("deniedDirectories", "deniedFiles", "lockedFiles"):
        if not isinstance(omitted.get(name), list):
            fail(f"omitted.json has no {name} list")
    return document["groups"]


def run_scan(data, roots, progress_log=None, cancel_after_update=0, algorithms=None,
             checksum_provider=False, checksum_error_code=0):
    request = {"root": roots[0], "roots": roots}
    algorithm_text = algorithms if isinstance(algorithms, str) else (
        ",".join(algorithms) if algorithms is not None else "")
    runner = data / "run-with-storage.ps1"
    runner.write_text(r"""
param([string]$ScanPath, [string]$DataDir, [string]$RequestJson, [string]$LogPath,
    [int]$CancelAfterUpdate, [string]$Algorithms, [int]$UseChecksumProvider,
    [int]$ChecksumErrorCode)
$storage = [pscustomobject]@{ Values = @{} }
$storage | Add-Member ScriptMethod Get {
    param([string]$Key, [object]$Default = $null)
    if ($this.Values.ContainsKey($Key)) { return $this.Values[$Key] }
    return $Default
}
$storage | Add-Member ScriptMethod Set {
    param([string]$Key, [object]$Value)
    [void]($this.Values[$Key] = $Value)
}
$storage | Add-Member ScriptMethod Remove {
    param([string]$Key)
    [void]$this.Values.Remove($Key)
    return $true
}
$storage | Add-Member ScriptMethod Keys {
    $keys = New-Object System.Collections.Generic.List[object]
    foreach ($key in $this.Values.Keys) {
        $keys.Add([pscustomobject]@{ key = [string]$key; type = 'string' })
    }
    return $keys.ToArray()
}
$storage.Set('scan.request', $RequestJson)
$storage.Set('scan.cancel', $false)
$storage.Set('scan.pause', $false)
if (-not [string]::IsNullOrWhiteSpace($Algorithms)) {
    $storage.Set('hash.algorithms', $Algorithms)
}
$hashProvider = $null
if ($UseChecksumProvider -ne 0) {
    $selectedAlgorithms = if ([string]::IsNullOrWhiteSpace($Algorithms)) {
        @('SHA256', 'SHA512')
    } else { @($Algorithms.Split(',')) }
    $sessionAlgorithms = New-Object System.Collections.Generic.List[string]
    foreach ($algorithm in $selectedAlgorithms) {
        if (-not $sessionAlgorithms.Contains([string]$algorithm)) {
            $sessionAlgorithms.Add([string]$algorithm)
        }
    }
    if (-not $sessionAlgorithms.Contains('SHA256')) {
        $sessionAlgorithms.Add('SHA256')
    }
    $hashProvider = {
        param([string]$Path, [int64]$Length, [int64]$TotalDone,
              [int64]$TotalSize, [string]$Root)
        if ($ChecksumErrorCode -ne 0) {
            return [pscustomobject]@{
                provider = 'checksum'; error = $ChecksumErrorCode
                size = '0'; hashes = [pscustomobject]@{}
            }
        }
        $hashes = [ordered]@{}
        $stream = $null
        try {
            $stream = [IO.File]::OpenRead($Path)
            foreach ($algorithm in $sessionAlgorithms) {
                $hasher = switch ([string]$algorithm) {
                    'MD5' { [Security.Cryptography.MD5]::Create() }
                    'SHA1' { [Security.Cryptography.SHA1]::Create() }
                    'SHA256' { [Security.Cryptography.SHA256]::Create() }
                    'SHA512' { [Security.Cryptography.SHA512]::Create() }
                    default { $null }
                }
                if ($null -eq $hasher) { throw ('Unsupported mock hash: ' + $algorithm) }
                try {
                    $stream.Position = 0
                    $hashes[[string]$algorithm] = ([BitConverter]::ToString(
                        $hasher.ComputeHash($stream))).Replace('-', '')
                } finally { $hasher.Dispose() }
            }
        } finally {
            if ($null -ne $stream) { $stream.Dispose() }
        }
        $response = [ordered]@{
            provider = 'checksum'
            error = 0
            size = [string]$Length
            hashes = [pscustomobject]$hashes
        }
        if ($sessionAlgorithms.Contains('SHA256')) {
            $response['sha256'] = [string]$hashes['SHA256']
        }
        if ($sessionAlgorithms.Contains('SHA512')) {
            $response['sha512'] = [string]$hashes['SHA512']
        }
        return [pscustomobject]$response
    }.GetNewClosure()
}
$progress = $null
if (-not [string]::IsNullOrWhiteSpace($LogPath)) {
    $progress = [pscustomobject]@{
        LogPath = $LogPath
        CancelAfterUpdate = $CancelAfterUpdate
        UpdateCount = 0
    }
    $progress | Add-Member ScriptMethod IsCancelled {
        return ($this.CancelAfterUpdate -gt 0 -and
            $this.UpdateCount -ge $this.CancelAfterUpdate)
    }
    $progress | Add-Member ScriptMethod IsPaused { return $false }
    $progress | Add-Member ScriptMethod Update {
        param([string]$Source = '', [long]$FileDone = 0, [long]$FileTotal = 0,
            [long]$TotalDone = 0, [long]$TotalSize = 0, [string]$Operation = '',
            [string]$Preposition = '', [string]$Target = '', [string]$Status = '')
        $this.UpdateCount++
        $record = [pscustomobject]@{
            source = $Source; fileDone = $FileDone; fileTotal = $FileTotal
            totalDone = $TotalDone; totalSize = $TotalSize; operation = $Operation
            status = $Status
        }
        $encoding = New-Object Text.UTF8Encoding $false
        [IO.File]::AppendAllText($this.LogPath,
            ($record | ConvertTo-Json -Compress) + "`n", $encoding)
        if ($this.CancelAfterUpdate -gt 0 -and
            $this.UpdateCount -ge $this.CancelAfterUpdate) { return $false }
        return $true
    }
}
$scanFailure = ''
try {
    & $ScanPath -Storage $storage -Progress $progress -HashProvider $hashProvider
} catch {
    $scanFailure = [string]$_.Exception.Message
}
function Read-StoredText([string]$Name) {
    $count = [int]$storage.Get($Name + '.count', 0)
    $parts = New-Object System.Collections.Generic.List[string]
    for ($index = 0; $index -lt $count; $index++) {
        $parts.Add([string]$storage.Get($Name + '.' + $index.ToString(
            [Globalization.CultureInfo]::InvariantCulture), ''))
    }
    return [string]::Join('', $parts.ToArray())
}
$encoding = New-Object Text.UTF8Encoding $false
[IO.File]::WriteAllText((Join-Path $DataDir 'groups.json'),
    (Read-StoredText 'groups'), $encoding)
[IO.File]::WriteAllText((Join-Path $DataDir 'omitted.json'),
    (Read-StoredText 'omitted'), $encoding)
[IO.File]::WriteAllText((Join-Path $DataDir 'status.json'),
    [string]$storage.Get('scan.status', '{}'), $encoding)
[IO.File]::WriteAllText((Join-Path $DataDir 'storage.json'),
    ($storage.Values | ConvertTo-Json -Depth 8 -Compress), $encoding)
""", encoding="utf-8")
    command = ["powershell.exe", "-NoProfile", "-File", str(runner),
               str(EXTENSION / "scan.ps1"), str(data), json.dumps(request),
               str(progress_log) if progress_log is not None else "",
               str(cancel_after_update), algorithm_text,
               str(int(checksum_provider)), str(checksum_error_code)]
    completed = subprocess.run(
        command,
        cwd=str(EXTENSION),
        timeout=60,
        check=False,
        capture_output=True,
        text=True,
    )
    if completed.returncode != 0:
        fail(completed.stdout + completed.stderr)


def run_configuration(data, scenarios, expected, expect_saved=True):
    runner = data / "run-hash-configuration.ps1"
    runner.write_text(r"""
param([string]$MainPath, [string]$ScenarioJson, [string]$Expected,
    [int]$ExpectedDialogCount, [int]$ExpectSaved)
$ErrorActionPreference = 'Stop'
$storage = [pscustomobject]@{ Values = @{ 'scan.status' = '{"state":"complete"}' } }
$storage | Add-Member ScriptMethod Get {
    param([string]$Key, [object]$Default = $null)
    if ($this.Values.ContainsKey($Key)) { return $this.Values[$Key] }
    return $Default
}
$storage | Add-Member ScriptMethod Set {
    param([string]$Key, [object]$Value)
    $this.Values[$Key] = $Value
}
$storage | Add-Member ScriptMethod Remove {
    param([string]$Key)
    [void]$this.Values.Remove($Key)
    return $true
}
$checksum = [pscustomobject]@{}
$checksum | Add-Member ScriptMethod Algorithms {
    return [pscustomobject]@{ provider = 'native'; algorithms = @('SHA256', 'SHA512') }
}
$application = [pscustomobject]@{}
$application | Add-Member ScriptMethod Language {
    return [pscustomobject]@{ locale = 'en' }
}
$ui = [pscustomobject]@{
    DialogIndex = 0
    Scenarios = @($ScenarioJson | ConvertFrom-Json)
    LastDialog = $null
    MessageCount = 0
}
$ui | Add-Member ScriptMethod Dialog {
    param([string]$Title, [int]$Width, [int]$Height, [bool]$Resizable = $false)
    $dialog = [pscustomobject]@{
        Parent = $this
        Title = $Title
        Width = $Width
        Height = $Height
        Controls = @{}
        SelectionGroup = $null
        Result = 0
    }
    $dialog | Add-Member ScriptMethod AddControl {
        param($Kind, $Id, $Text, $ReadOnly = $false, $Checked = $false,
            $Result = 0, $Layout = $null, $KeepOpen = $false,
            $Multiline = $false, $Options = $null)
        $this.Controls[[string]$Id] = [pscustomobject]@{
            kind = [string]$Kind
            text = [string]$Text
            checked = [bool]$Checked
            enabled = $true
            result = [int]$Result
            layout = $Layout
        }
    }
    $dialog | Add-Member ScriptMethod ApplyCheckboxSelection {
        $group = $this.SelectionGroup
        if ($null -eq $group) { throw 'Checkbox selection group was not configured.' }
        $selectedCount = 0
        foreach ($id in $group.ControlIds) {
            if ([bool]$this.Controls[$id].checked) { $selectedCount++ }
        }
        $this.Controls[$group.OkControlId].enabled =
            $selectedCount -ge $group.Minimum -and $selectedCount -le $group.Maximum
        $canSelectMore = $selectedCount -lt $group.Maximum
        foreach ($id in $group.ControlIds) {
            $control = $this.Controls[$id]
            $control.enabled = [bool]$control.checked -or $canSelectMore
        }
    }
    $dialog | Add-Member ScriptMethod SetCheckboxSelection {
        param([string[]]$ControlIds, [string]$OkControlId,
            [int]$Minimum = 1, [int]$Maximum = 1)
        if ($null -ne $this.SelectionGroup -or $ControlIds.Count -lt 1 -or
            $Minimum -lt 0 -or $Maximum -lt 1 -or $Minimum -gt $Maximum -or
            $Maximum -gt $ControlIds.Count -or
            $this.Controls[$OkControlId].kind -ne 'button') {
            throw 'Invalid checkbox selection group.'
        }
        foreach ($id in $ControlIds) {
            if ($this.Controls[$id].kind -ne 'checkbox') {
                throw ('Selection control is not a checkbox: ' + $id)
            }
        }
        $this.SelectionGroup = [pscustomobject]@{
            ControlIds = @($ControlIds)
            OkControlId = $OkControlId
            Minimum = $Minimum
            Maximum = $Maximum
        }
        $this.ApplyCheckboxSelection()
    }
    $dialog | Add-Member ScriptMethod ToggleCheckbox {
        param([string]$Id, [bool]$Checked)
        $control = $this.Controls[$Id]
        if ($null -eq $control -or $control.kind -ne 'checkbox') {
            throw ('Unknown checkbox: ' + $Id)
        }
        if (-not $control.enabled) { return $false }
        $control.checked = $Checked
        $this.ApplyCheckboxSelection()
        return $true
    }
    $dialog | Add-Member ScriptMethod AssertSelectionState {
        param($Expectation)
        if ($null -ne $Expectation.PSObject.Properties['okEnabled'] -and
            [bool]$this.Controls['ok'].enabled -ne [bool]$Expectation.okEnabled) {
            throw ('Unexpected OK enabled state: ' + [string]$this.Controls['ok'].enabled)
        }
        $checked = $Expectation.PSObject.Properties['checked']
        if ($null -ne $checked) {
            foreach ($id in $checked.Value) {
                if (-not [bool]$this.Controls[[string]$id].checked) {
                    throw ('Expected checked checkbox: ' + [string]$id)
                }
            }
        }
        $enabled = $Expectation.PSObject.Properties['enabled']
        if ($null -ne $enabled) {
            foreach ($id in $enabled.Value) {
                if (-not [bool]$this.Controls[[string]$id].enabled) {
                    throw ('Expected enabled checkbox: ' + [string]$id)
                }
            }
        }
        $disabled = $Expectation.PSObject.Properties['disabled']
        if ($null -ne $disabled) {
            foreach ($id in $disabled.Value) {
                if ([bool]$this.Controls[[string]$id].enabled) {
                    throw ('Expected disabled checkbox: ' + [string]$id)
                }
            }
        }
    }
    $dialog | Add-Member ScriptMethod Show {
        $scenario = $this.Parent.Scenarios[$this.Parent.DialogIndex]
        if ($null -eq $scenario) { throw 'Missing dialog interaction scenario.' }
        $this.Parent.DialogIndex++
        foreach ($action in $scenario.actions) {
            if ([string]$action.type -eq 'assert') {
                $this.AssertSelectionState($action)
                continue
            }
            if ([string]$action.type -ne 'toggle') {
                throw ('Unknown dialog action: ' + [string]$action.type)
            }
            $accepted = $this.ToggleCheckbox(
                [string]$action.id, [bool]$action.checked)
            if ([bool]$action.accepted -ne [bool]$accepted) {
                throw ('Unexpected checkbox toggle result for ' + [string]$action.id)
            }
        }
        if ([string]$scenario.result -eq 'ok') {
            if (-not [bool]$this.Controls['ok'].enabled) {
                throw 'The dialog returned OK while its button was disabled.'
            }
            $this.Result = [int]$this.Controls['ok'].result
        } elseif ([string]$scenario.result -eq 'cancel') {
            $this.Result = [int]$this.Controls['cancel'].result
        } else {
            throw ('Unknown dialog result: ' + [string]$scenario.result)
        }
        return $this.Result
    }
    $dialog | Add-Member ScriptMethod Get {
        param([string]$Id)
        return $this.Controls[$Id]
    }
    $dialog | Add-Member ScriptMethod Close {}
    $this.LastDialog = $dialog
    return $dialog
}
$ui | Add-Member ScriptMethod MessageBox {
    param($Message, $Title, $Buttons, $Icon)
    $this.MessageCount++
    return 1
}
$Salamander = [pscustomobject]@{
    command_handler = 'configureHashes'
    storage = $storage
    checksum = $checksum
    application = $application
    ui = $ui
}
& $MainPath
if ($ExpectSaved) {
    if (-not $storage.Values.ContainsKey('hash.algorithms') -or
        [string]$storage.Values['hash.algorithms'] -ne $Expected) {
        throw ('Unexpected stored hash selection: ' + [string]$storage.Values['hash.algorithms'])
    }
} elseif ($storage.Values.ContainsKey('hash.algorithms')) {
    throw 'Cancelling the configuration dialog must not change hash storage.'
}
if ($ui.DialogIndex -ne $ExpectedDialogCount) {
    throw ('Unexpected dialog count: ' + [string]$ui.DialogIndex)
}
if ($ui.MessageCount -ne 0) {
    throw 'Valid selection-state changes must not display validation messages.'
}
if ($ui.LastDialog.Width -ne 360 -or $ui.LastDialog.Height -ne 158) {
    throw 'The hash settings dialog must retain its compact dimensions.'
}
if ($ui.LastDialog.Controls['engine'].text -notmatch 'PowerShell script') {
    throw 'The dialog must identify the script hashing engine.'
}
"PASS: Same Files configuration dialog"
""", encoding="utf-8")
    completed = subprocess.run(
        ["powershell.exe", "-NoProfile", "-File", str(runner),
         str(EXTENSION / "main.ps1"), json.dumps(scenarios), expected,
         str(len(scenarios)), str(int(expect_saved))],
        cwd=str(EXTENSION),
        timeout=30,
        check=False,
        capture_output=True,
        text=True,
    )
    if completed.returncode != 0:
        fail(completed.stdout + completed.stderr)


if __name__ == "__main__":
    raise SystemExit(main())
