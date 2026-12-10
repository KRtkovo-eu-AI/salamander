#!/usr/bin/env python3
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-10 | Require Network Scanner 1.1.0 device details and bare-address text. | A double-click must not walk back to the subnet list, and ping-only rows need an explanation. | | Grok 4.7 |
# | 2026-12-09 | Require alphabetical ordering for extensions. | The manager sort button must order extension rows and persist that order. | https://github.com/KRtkovo-eu-AI/salamander/issues/979 | Grok 4.7 |
# | 2026-12-09 | Accept the indexed runtime walk before the proxy skip. | One runtime row still drops unresolved Total Commander wrappers. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |
# | 2026-12-09 | Check the Inno installer for the shipped runtime DLL. | The legacy setup manifest is gone, and the contract still opened it. | | Grok 4.7 |
# | 2026-12-09 | Require uacbroker.exe in the application payload. | The host launches the broker from the application directory, and setup must install that image. | | Grok 4.7 |
# | 2026-12-09 | Require the published Network Scanner package hash. | The stable catalog now records the released archive, and the old absence check failed the build. |  | Grok 4.7 |
# | 2026-12-08 | Require interrupted operations to use Salamatrix storage. | A log file must not outlive the active configuration and profile. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-12-07 | Require Extensions 1.5 contribution metadata. | Preserve the existing contribution flags alongside custom configuration support. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-06 | Verify AI service lookup and leasing on host events. | Detect stale Framework interfaces after unloading or reloading the provider. | | GPT-6 |
# | 2026-12-04 | Stop active one-shot workers and hashes during shutdown. | A long extension action kept Salamander waiting for the package execution to finish. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Run synchronous provider callbacks dispatched through SendMessage. | InSendMessage() rejects the synchronous bridge before its callback runs. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Require a private, non-reentrant provider main-thread dispatch. | The shared WM_APP+421 id crashed Same Files hashing. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Require safe Salamatrix FS plugin-data teardown. | A released panel plugin-data object must not be dereferenced after refresh. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Require reusable checksum sessions across runtime facades. | Same Files must keep one native hasher warm for every same-size candidate. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Require checksum facade parity and worker-thread host dispatch. | All runtime providers must expose identical hash options through the non-blocking service. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require per-call operation-progress defaults across runtimes. | Generated scripts and demos must hide transfer-only text only when requested. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require PNG icons to flow from SMX lookup into filesystem rows. | Extensions need a supported transport-safe item icon field. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Require protected-read methods on every runtime worker. | Same Files and the other languages share one file-access contract. | | Grok 4.7 |
# | 2026-12-03 | Require an empty adapter list to survive a function return. | PowerShell unrolled it to null and adding a panel row threw. | | Grok 4.7 |
# | 2026-12-03 | Require the panel list to stay on the TCP/IP registry. | Interface and WMI queries left the panel loading with no rows. | | Grok 4.7 |
# | 2026-12-03 | Require adapter lists that Windows PowerShell can enumerate. | New-Object List[object] threw before any subnet reached the panel. | | Grok 4.7 |
# | 2026-12-03 | Require the IPv4 table, the KillerScan launch, and the empty-panel menu. | The panel still hid every subnet and Open KillerScan did not start. | | Grok 4.7 |
# | 2026-12-03 | Require every adapter, the KillerScan window, and font install. | The empty network row and the font panel still lacked the Windows actions. | | Grok 4.7 |
# | 2026-12-03 | Require in-place file-system row refresh. | A progressive listing must not clear every panel row on refresh. | | Grok 4.7 |
# | 2026-12-03 | Require paged panel rows and a live IPv4 list. | Bulk listings stayed blank, and the scanner still reported no network. | | Grok 4.7 |
# | 2026-12-03 | Require third-party savers, live IPv4 recovery, and progressive font rows. | The screensaver dialog, the empty network list, and the blocked font panel were each short of the Windows view. | | Grok 4.7 |
# | 2026-12-03 | Require direct screensaver launch and multi-adapter reports. | Preview followed the file association, and the scanner showed one subnet. | | Grok 4.7 |
# | 2026-12-03 | Require Fonts-folder names and Change Screen Saver titles. | An empty font panel and filename titles did not match the Windows dialogs. | | Grok 4.7 |
# | 2026-12-03 | Require the screensaver and font packages in the Salamatrix build copy. | A local build staged Network Scanner and left the other two panels out of the extensions folder. | | Grok 4.7 |
# | 2026-12-02 | Require the WSL order row to follow its checkbox. | The order list hides that block while the option is off and keeps its place. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
# | 2026-12-02 | Require the Extensions menu and the Backspace shortcut move. | The menu mirrors Salamatrix commands, and Go To follows the Keyboard setting. | | Grok 4.7 |
# | 2026-12-02 | Require a journal header and an operation recorded before the first file. | A clean configuration must not offer an old failure, and killing a copy must leave a resumable row. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-12-02 | Require opt-in recovery, Discard, and a stripped directory path. | The journal stays off until File Operations enables it, and a trailing separator is not opened as a file. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-12-02 | Require a visible Yes/No recovery prompt that can resume. | A new configuration drops the old journal, and Yes starts the interrupted copy. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-12-02 | Require compact extension dialogs and a typed multiline editor. | The three packages place controls explicitly, and Enter inserts a line. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 https://github.com/KRtkovo-eu-AI/salamander/issues/879 https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |
# | 2026-12-02 | Keep the recovery prompt off a runtime format string. | Localized counts are substituted directly, and sprintf formats only a literal number. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-12-02 | Accept a rewind helper after a failed ReFS clone. | The failure path still returns both handles to offset zero. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 | Grok 4.7 |
# | 2026-12-02 | Guard ReFS cloning, the operation journal, and the three extensions. | Same-volume cloning, crash recovery, and localized packages stay tied to their tickets. | https://github.com/KRtkovo-eu-AI/salamander/issues/860 https://github.com/KRtkovo-eu-AI/salamander/issues/880 https://github.com/KRtkovo-eu-AI/salamander/issues/878 https://github.com/KRtkovo-eu-AI/salamander/issues/879 https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |
# | 2026-12-02 | Guard the optional WSL block and its menu order. | The checkbox covers the menu and the bar, and an empty block does not add a separator. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
# | 2026-12-02 | Guard WSL enumeration and explicit path operations. | Distro listing stays in the registry, and every runtime exposes the same path and icon methods. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
# | 2026-12-02 | Guard the Network Scanner package, host license, and catalog entry. | Keep the KillerScan.Engine panel on the MPL library and off the GPLv3 application. | | Grok 4.7 |
# | 2026-12-02 | Require screensaver/font locale aliases for packed Windows locales. | Samandarin reports cs-CZ-style tags from language-pack LANGIDs. | | Cursor Grok 4.6 |
# | 2026-12-02 | Guard leading-space TC proxy registration labels. | Match and display the two proxy registrations in the supplied test installation. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard proxy matching from contaminating regular catalog rows. | Reproduce the reported list-wide duplicate proxy regression. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard against generic proxy-wrapper rows without TC module names. | Enforce the requested name format for every installed proxy entry. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard installed TC module names and row-bound detail selection. | Catch proxy catalog-label mismatches and stale detail values. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard formatted TC proxy labels and owner-drawn blue links. | Cover the exact display name and dark-mode link-color failures from user screenshots. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard host-ID proxy matching and native updater rendering paths. | Catch regressions in the reported catalog, icon visibility, and link-color failures. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard UI-thread installed-plugin snapshots and updater icon/link rendering. | Prevent missing TC proxy instances and preserve the requested updates-dialog presentation. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Guard main-thread configuration persistence, package kind resolution, source checks, and PMv2 dialog creation. | Cover the updater failures reported after the native rewrite and issue #859. | https://github.com/KRtkovo-eu-AI/salamander/issues/859 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-01 | Guard configuration refresh, legacy catalog grouping and themed updater links. | Catch regressions in Check now state, bundled extensions, proxy rows and link interaction. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Protect native updater icon, link, and layout parity. | Prevent the replacement dialog from losing the original plugin artwork or row actions. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Verify nested extension commands and Change Drive click behavior. | Prevent no-op actions, missing package dropdowns, and loss of the original drive-row command. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Verify accessible Change Drive menu-state refresh. | Prevent CPluginData from calling CPlugins' protected state-cache method. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Verify the real Change Drive cascade and command union. | Prevent a regression to the separate right-click context menu or to an incomplete extension-command list. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-27 | Allow independent viewer z-order while preserving close activation. | Issue #866 requires switchable viewers; #757 still returns focus to the requesting window. | https://github.com/KRtkovo-eu-AI/salamander/issues/866 | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-26 | Reject a policy override switch in Extension Menu Builder. | The shipped script was flagged as a dropper for embedding that command line. | | Grok 4.7 |
# | 2026-11-13 | Accept later plug-in versions in safety guards. | Keep refresh and service-cache version floors valid after subsequent releases. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-12 | Derive extension locale coverage from shipped locale resources. | Translation expansion must not stale fixed locale lists. | | openai/gpt-6-luna-pro |
# | 2026-11-07 | Check foreground ownership for dialogs and viewer activation. | Dialogs remain owned; viewers return activation to the active extension window on close. | https://github.com/KRtkovo-eu-AI/salamander/issues/757 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-06 | Check deferred plug-in references through refusal and reload. | The production vector owns one LoadLibrary reference per successful deferred unload. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
# | 2026-11-06 | Expect short Salamatrix extension/command IDs. | Packages dropped the OpenSalamander. prefix; old IDs failed CI. | | Composer |
# | 2026-11-05 | Require Salamatrix FS SVG icons at 16/32/48. | Thumbnail view asked for 48px icons but SVG items stayed at 16px. | | Composer |
# | 2026-11-04 | Require PR test reports to stay on the job summary. | Separate check runs were attached to the Source Code Growth workflow. | | Grok 4.7 |
# | 2026-11-04 | Require Install to follow the selected package. | One scheduled extension disabled Install for every other row. | | Grok 4.7 |
# | 2026-11-04 | Require late extension installs to be integrated after startup. | A restart that overlaps the install helper left the package out of Plugin Manager. | | Grok 4.7 |
# | 2026-11-04 | Require plug-in DLLs to stay mapped until every Release returns. | Exit crash in an unloaded runtime plug-in. | https://github.com/KRtkovo-eu-AI/salamander/issues/770 https://github.com/KRtkovo-eu-AI/salamander/issues/750 | Grok 4.7 |
"""Fast source-level regression checks for Salamatrix integration contracts."""

from pathlib import Path
import hashlib
import importlib.util
import json
import re
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[4]


def read(relative: str) -> str:
    path = ROOT / relative
    try:
        return path.read_text(encoding="utf-8")
    except OSError as exc:
        raise AssertionError(f"cannot read {relative}: {exc}") from exc


def require(text: str, pattern: str, message: str) -> None:
    if not re.search(pattern, text, re.MULTILINE | re.DOTALL):
        raise AssertionError(message)


def require_absent(text: str, pattern: str, message: str) -> None:
    if re.search(pattern, text, re.MULTILINE | re.DOTALL):
        raise AssertionError(message)


def cpp_function(text: str, signature: str) -> str:
    # Top-level definitions close at column zero; nested scopes are indented.
    start = text.index(signature)
    return text[start:text.index("\n}", start) + 2]


def cpp_scope(text: str, signature: str) -> str:
    start = text.index(signature)
    opening = text.index("{", start)
    depth = 0
    for index in range(opening, len(text)):
        if text[index] == "{":
            depth += 1
        elif text[index] == "}":
            depth -= 1
            if depth == 0:
                return text[start:index + 1]
    raise AssertionError(f"unterminated C++ scope: {signature}")


def main() -> int:
    dialogs = read("src/dialogs5.cpp")
    dialog_resources = read("src/lang/lang.rc")
    configuration_header = read("src/cfgdlg.h")
    configuration_defaults = read("src/dialogs4.cpp")
    texts = read("src/lang/texts.rc2")
    ai_header = read("src/plugins/salamatrixai/salamatrixai.h")
    ai_contract = read("src/plugins/salamatrix/salamatrix_ai.h")
    ui_contract = read("src/salamatrix-sdk/native-ui-runtime/salamatrix_ui.h")
    ui_implementation = read("src/salamatrix-sdk/native-ui-runtime/salamatrix_ui.cpp")
    ui_controls = read("src/salamatrix-sdk/native-ui-runtime/salamatrix_ui_controls.cpp")
    ui_salamander_host = read(
        "src/plugins/salamatrix/salamatrix_ui_salamander_host.cpp")
    salamatrix_project = read("src/plugins/salamatrix/vcxproj/salamatrix.vcxproj")
    studio_host_project = read(
        "src/tools/salamatrix-studio/preview-host/SalamatrixStudio.Host.vcxproj")
    studio_host_build = read("src/tools/salamatrix-studio/build-host.mjs")
    studio_host = read("src/tools/salamatrix-studio/preview-host/main.cpp")
    studio_package = json.loads(read("src/tools/salamatrix-studio/package.json"))
    studio_package_lock = json.loads(
        read("src/tools/salamatrix-studio/package-lock.json"))
    studio_extension = read("src/tools/salamatrix-studio/src/extension.ts")
    studio_explorer = read("src/tools/salamatrix-studio/src/projectExplorer.ts")
    studio_manifest_editor = read(
        "src/tools/salamatrix-studio/src/manifestEditor.ts")
    studio_menu_model = read("src/tools/salamatrix-studio/src/menuModel.ts")
    studio_scaffold = read("src/tools/salamatrix-studio/src/extensionScaffold.ts")
    populate_build_dir = read("src/vcxproj/!populate_build_dir.cmd")
    inno_setup_x64 = read(
        "doc/runbook-setup/inno_setup_salamander_x64.iss")
    uacbroker_project = read("src/uacbroker/uacbroker.vcxproj")
    codesign = read("tools/codesign/codesign_certum.ps1")
    ai = read("src/plugins/salamatrixai/salamatrixai.cpp")
    bundled = read("src/plugins/salamatrixai/bundledprovider.cpp")
    local_llama = read("src/plugins/salamatrixailocalllama/local_llama.cpp")
    local_llama_header = read("src/plugins/salamatrixailocalllama/local_llama.h")
    local_llama_project = read("src/plugins/salamatrixailocalllama/vcxproj/local_llama.vcxproj")
    local_llama_installer = read("src/plugins/salamatrixailocalllama/runtime/install_llama.ps1")
    local_llama_rc2 = read("src/plugins/salamatrixailocalllama/local_llama.rc2")
    native_test_runner = read("tools/run_native_tests.ps1")
    pr_tests_workflow = read(".github/workflows/pr-tests.yml")
    pr_test_report_workflow = read(".github/workflows/pr-test-report.yml")
    pr_msbuild_workflow = read(".github/workflows/pr-msbuild.yml")
    salmon = read("src/salmon/salmon.cpp")
    salamdr1 = read("src/salamdr1.cpp")
    viewer = read("src/viewer.cpp")
    viewer3 = read("src/viewer3.cpp")
    regedt_fs5 = read("src/plugins/regedt/fs5.cpp")
    regedt_finddlg = read("src/plugins/regedt/finddlg.cpp")
    csvlib = read("src/plugins/dbviewer/csvlib/csvlib.cpp")
    bzip2_decoder = read("src/plugins/7zip/7za/cpp/7zip/Compress/BZip2Decoder.cpp")
    codeql_workflow = read(".github/workflows/codeql.yml")
    hardware_wrapper_project = read(
        "src/extensions/hardware-monitor/hardview-lib/HardwareWrapper/HardwareWrapper.vcxproj")
    runtime_protocol = read("src/plugins/salamatrix/salamatrix_runtime_protocol.h")
    ai_rc2 = read("src/plugins/salamatrixai/salamatrixai.rc2")
    automation_header = read("src/plugins/automation/automationplug.h")
    automation = read("src/plugins/automation/automationplug.cpp")
    automation_bridge = read("src/plugins/automation/salamatrixbridge.cpp")
    automation_salamatrix = read("src/plugins/automation/salamatrixaut.cpp")
    automation_version = read("src/plugins/automation/versinfo.rh2")
    automation_entry = read("src/plugins/automation/entry.cpp")
    automation_scriptlist = read("src/plugins/automation/scriptlist.cpp")
    plugins_header = read("src/plugins.h")
    plugins1 = read("src/plugins1.cpp")
    plugins2 = read("src/plugins2.cpp")
    drivelst = read("src/drivelst.cpp")
    drivelst_header = read("src/drivelst.h")
    menu2 = read("src/menu2.cpp")
    menu_header = read("src/menu.h")
    menu_items = read("src/menu1.cpp")
    sdk_versions = read("src/plugins/shared/spl_vers.h")
    filesbx2 = read("src/filesbx2.cpp")
    filesmap = read("src/filesmap.cpp")
    fileswn3 = read("src/fileswn3.cpp")
    fileswn4 = read("src/fileswn4.cpp")
    fileswn5 = read("src/fileswn5.cpp")
    fileswn0 = read("src/fileswn0.cpp")
    fileswn2 = read("src/fileswn2.cpp")
    fileswnb = read("src/fileswnb.cpp")
    fs_contract = read("src/plugins/shared/spl_fs.h")
    viewer_configuration = read("src/salamdr2.cpp")
    mainwnd1 = read("src/mainwnd1.cpp")
    mainwnd2 = read("src/mainwnd2.cpp")
    mainwnd3 = read("src/mainwnd3.cpp")
    shutdown_translations = "\n".join(
        read(f"translations/{language}/salamand.slt")
        for language in (
            "chinesesimplified", "czech", "dutch", "french", "german",
            "hungarian", "romanian", "russian", "slovak", "spanish"))
    toolbar4 = read("src/toolbar4.cpp")
    toolbar8 = read("src/toolbar8.cpp")
    main_menu = read("src/menu4.cpp")
    samandarin_shell = read("src/plugins/samandarin/samandarin.cpp")
    samandarin_updater = read("src/plugins/samandarin/native_updater.cpp")
    samandarin_catalog = read("src/plugins/samandarin/native_catalog.cpp")
    samandarin_catalog_policy = read("src/plugins/samandarin/native_catalog_policy.h")
    samandarin_ui = read("src/plugins/samandarin/native_ui.cpp")
    samandarin_icons = read("src/plugins/samandarin/native_icons.cpp")
    samandarin_resources = read("src/plugins/samandarin/samandarin.rc2")
    samandarin_resource_ids = read("src/plugins/samandarin/samandarin.rh2")
    samandarin_installer = read("src/plugins/samandarin/native_installer.cpp")
    samandarin_archive = read("src/plugins/samandarin/native_archive.cpp")
    samandarin_project = read("src/plugins/samandarin/vcxproj/samandarin.vcxproj")
    samandarin_solution = read("src/plugins/samandarin/vcxproj/samandarin.sln")
    salamander_solution = read("src/vcxproj/salamand.sln")
    stable_extensions_catalog = json.loads(read("doc/catalogs-base/extensions-stable.json"))
    javascriptruntime = read("src/plugins/javascriptruntime/javascriptruntime.cpp")
    pythonruntime = read("src/plugins/pythonruntime/pythonruntime.cpp")
    python_discovery = read(
        "src/plugins/pythonruntime/python_executable_discovery.h")
    powershellruntime = read("src/plugins/powershellruntime/powershellruntime.cpp")
    phpruntime = read("src/plugins/phpruntime/phpruntime.cpp")
    luaruntime = read("src/plugins/luaruntime/luaruntime.cpp")
    javascriptruntime_rc = read("src/plugins/javascriptruntime/javascriptruntime.rc")
    pythonruntime_rc = read("src/plugins/pythonruntime/pythonruntime.rc")
    powershellruntime_rc = read("src/plugins/powershellruntime/powershellruntime.rc")
    phpruntime_rc = read("src/plugins/phpruntime/phpruntime.rc")
    luaruntime_rc = read("src/plugins/luaruntime/luaruntime.rc")
    runtime_configuration = read(
        "src/plugins/shared/runtime_configuration.h")
    runtime_provider_sources = (
        pythonruntime,
        powershellruntime,
        javascriptruntime,
        phpruntime,
        luaruntime,
    )
    salamatrix = read("src/plugins/salamatrix/salamatrix.cpp")
    native_viewer = read("src/plugins/shared/webviewviewer/native_viewer.cpp")
    plugin_darkmode_header = read("src/plugins/shared/plugindarkmode.h")
    plugin_darkmode = read("src/plugins/shared/plugindarkmode.cpp")
    webview2_targets = read(
        "src/plugins/shared/webviewviewer/WebView2.Native.targets")
    webview2_viewer_project = read(
        "src/plugins/webview2renderviewer/vcxproj/webview2renderviewer.vcxproj")
    text_viewer_project = read(
        "src/plugins/textviewer/vcxproj/textviewer.vcxproj")
    salamatrix_runtime = read("src/plugins/salamatrix/salamatrix_runtime.h")
    extensions_contract = read(
        "src/plugins/salamatrix/salamatrix_extensions.h")
    salamatrix_ui = ui_implementation
    salamatrix_props = read("src/plugins/salamatrix/vcxproj/salamatrix.props")
    viewer_darkmode_props = (
        salamatrix_props,
        read("src/plugins/textviewer/vcxproj/textviewer.props"),
        read("src/plugins/webview2renderviewer/vcxproj/webview2renderviewer.props"),
    )
    salamatrix_project = read(
        "src/plugins/salamatrix/vcxproj/salamatrix.vcxproj")
    salamatrix_version = read("src/plugins/salamatrix/versinfo.rh2")
    manifest = read("src/plugins/salamatrix/salamatrix_manifest.cpp")
    packages = read("src/plugins/salamatrix/salamatrix_packages.cpp")
    panel_tooltips = read("src/fileswn9.cpp")
    manifest = read("src/plugins/salamatrix/salamatrix_manifest.cpp")
    api_docs = read("src/plugins/salamatrix/salamatrix_api_docs.h")
    general_contract = read("src/plugins/shared/spl_gen.h")
    base_contract = read("src/plugins/shared/spl_base.h")
    general_impl = read("src/zip.cpp")
    setup = read("doc/runbook-setup/inno_setup_salamander_x64.iss")
    runtime_package_verifier = read("tools/verify_runtime_packages.ps1")
    javascript_demo = read("src/extensions/demos/javascript-node/main.mjs")
    javascript_demo_manifest = json.loads(
        read("src/extensions/demos/javascript-node/extension.json"))
    require(
        plugin_darkmode_header,
        r"PluginDarkMode_ApplyMenuBar\(HWND hwnd\).*?"
        r"PluginDarkMode_ApplyStatusBar\(HWND hwnd\)",
        "Plugin dark-mode facade does not expose menu/status bar theming")
    require(
        plugin_darkmode,
        r"setWindowMenuBarSubclass\(hwnd\).*?setStatusBarCtrlSubclass\(hwnd\)",
        "Plugin dark-mode facade does not use win32-darkmodelib for menu/status bars")
    require(
        native_viewer,
        r"PluginDarkMode_ApplyMenuBar\(window_\).*?"
        r"PluginDarkMode_ApplyStatusBar\(status_\).*?"
        r"PluginDarkMode_ApplyListTreeThemeRecursive\(window_\)",
        "Shared viewer frame does not theme its menu and status bars")
    require(
        native_viewer,
        r"PluginDarkMode_HandleCtlColor\(message, wParam, lParam, &colorResult\)",
        "Shared viewer frame does not dark-theme its status chrome controls")
    require(
        native_viewer,
        r"WM_NV_APPLY_ZOOM.*?case WM_NV_APPLY_ZOOM:\s*"
        r"ApplyZoomEdit\(\).*?"
        r"message\.wParam == VK_RETURN.*?"
        r"GetDlgCtrlID\(message\.hwnd\) == IDC_NV_ZOOM_EDIT.*?"
        r"SendMessageW\(viewerWindow, WM_NV_APPLY_ZOOM",
        "Enter does not apply a manually entered viewer zoom value")
    for viewer_props in viewer_darkmode_props:
        require(
            viewer_props,
            r"USE_DARKMODELIB=1;_DARKMODELIB_NO_INI_CONFIG",
            "A shared viewer-frame consumer compiles darkmodelib menu/status support as a no-op")
    for viewer_project in (salamatrix_project, text_viewer_project,
                           webview2_viewer_project):
        require(
            viewer_project,
            r"darkmode_backend_darkmodelib\.cpp.*?"
            r"third_party\\darkmodelib\\src\\Darkmodelib\.cpp.*?"
            r"third_party\\darkmodelib\\src\\DmlibSubclassControl\.cpp.*?"
            r"third_party\\darkmodelib\\src\\DmlibSubclassWindow\.cpp",
            "A shared viewer-frame consumer does not link the darkmodelib backend")
    require(
        native_viewer,
        r"LoadLibraryExW\(modulePath\.data\(\).*?"
        r"GetProcAddress\(loader, \"CreateCoreWebView2EnvironmentWithOptions\"\).*?"
        r"HRESULT_FROM_WIN32\(ERROR_MOD_NOT_FOUND\)",
        "The shared native viewer still makes WebView2Loader.dll a mandatory plugin import")
    require_absent(
        native_viewer,
        r"HRESULT hr = CreateCoreWebView2EnvironmentWithOptions\(",
        "The shared native viewer directly imports WebView2Loader.dll")
    require(
        native_viewer,
        r"GetModuleFileNameW\(nullptr, modulePath\.data\(\).*?"
        r'L"utils\\\\WebView2Loader\.dll"',
        "The shared native viewer does not resolve WebView2Loader under utils")
    require(
        webview2_targets,
        r"DestinationFolder=\"\$\(OutDir\)\.\.\\\.\.\\utils\".*?"
        r"Delete Files=\"\$\(OutDir\)WebView2Loader\.dll(?:;|\")",
        "WebView2Loader is not staged once under utils")
    require(
        inno_setup_x64,
        r'Source: "\{#PayloadDir\}\\utils\\WebView2Loader\.dll"; '
        r'DestDir: "\{app\}\\utils"; Flags: ignoreversion',
        "Setup does not install the shared WebView2Loader under utils")
    if len(re.findall(r'^Source: .*WebView2Loader\.dll', inno_setup_x64,
                      re.MULTILINE)) != 1:
        raise AssertionError(
            "Setup installs duplicate per-plugin WebView2Loader copies")
    require(
        native_viewer,
        r'ModuleDirectory\(nullptr\) \+ L"utils\\\\MarkdigRenderer\.exe"',
        "The native viewer does not resolve shared MarkdigRenderer under utils")
    require(
        salamatrix_project,
        r'--output &quot;\$\(IntDir\)MarkdigRenderer&quot;.*?'
        r'DestinationFolder="\$\(OutDir\)\.\.\\\.\.\\utils".*?'
        r'Delete Files="\$\(OutDir\)MarkdigRenderer\.exe',
        "Salamatrix does not stage the shared MarkdigRenderer under utils")
    require_absent(
        webview2_viewer_project,
        r'dotnet publish.*?MarkdigRenderer|MarkdigRenderer\.csproj',
        "webview2renderviewer still produces a private MarkdigRenderer copy")
    if len(re.findall(r'^Source: .*MarkdigRenderer\.exe', inno_setup_x64,
                      re.MULTILINE)) != 1:
        raise AssertionError(
            "Setup installs duplicate per-plugin MarkdigRenderer copies")
    require(
        fs_contract,
        r"#define FS_SERVICE_NO_REFRESH_WAIT_CURSOR 0x04000000",
        "Plugin FS contract does not expose opt-in refresh wait-cursor suppression")
    require(
        fileswn2,
        r"ChangePathToPluginFS.*?ShouldShowWaitCursorForRefresh\(\).*?IDC_WAIT",
        "Plugin FS path changes still force a redundant wait cursor")
    require(
        manifest,
        r"refreshIntervalMs\", 3000, 0, 60000",
        "Manifest validation still rejects refreshIntervalMs=0")
    require(
        packages,
        r"GetSupportedServices\(\).*?FS_SERVICE_NO_REFRESH_WAIT_CURSOR",
        "Salamatrix FS does not suppress the redundant refresh wait cursor")
    require(
        fs_contract,
        r"#define FS_SERVICE_INCREMENTAL_REFRESH 0x08000000",
        "Plugin FS contract does not expose incremental refresh")
    require(
        packages,
        r"GetSupportedServices\(\).*?FS_SERVICE_INCREMENTAL_REFRESH",
        "Salamatrix FS does not opt into incremental refresh")
    require(
        fileswn2,
        r"ListCurrentPath\(workDir.*?ApplyIncrementalPluginFSRefresh.*?SetItemsCount\(0",
        "Plugin FS refresh still clears the panel before an incremental listing is applied")
    require(
        fileswn0,
        r"noChange && IncrementalPluginFSRefresh.*?FinishIncrementalPluginFSRefresh",
        "An incremental plugin refresh still rebuilds the panel listing")
    require(
        packages,
        r"if \(succeeded\).*?CacheReady = TRUE.*?"
        r"if \(succeeded\)\s*ListingSnapshotComplete = TRUE.*?"
        r"else if \(LastPartialPublishCount == 0\)\s*"
        r"ListingSnapshotComplete = previousComplete",
        "A failed partial file-system listing is treated as a complete snapshot")
    require(
        packages,
        r"needsPersistentWorker.*?!package->Manifest.EventsDeclared.*?"
        r"!package->Manifest.Events.empty\(\).*?ActivateExtension",
        "Salamatrix still starts every extension runtime during splash startup")
    if (sum(source.count("ShouldShowWaitCursorForRefresh()")
           for source in (fileswn0, fileswnb)) < 3):
        raise AssertionError(
            "Panel refresh wait cursor is not guarded in both refresh paths")
    runtime_process_sources = (
        automation_bridge,
        read("src/plugins/javascriptruntime/javascriptruntime.cpp"),
        read("src/plugins/pythonruntime/pythonruntime.cpp"),
        read("src/plugins/powershellruntime/powershellruntime.cpp"),
        read("src/plugins/phpruntime/phpruntime.cpp"),
        read("src/plugins/luaruntime/luaruntime.cpp"))
    if not all("STARTF_USESTDHANDLES | STARTF_FORCEOFFFEEDBACK" in source
               for source in runtime_process_sources):
        raise AssertionError(
            "A Salamatrix runtime can still trigger the system startup cursor")
    python_demo = read("src/extensions/demos/python/main.py")
    python_demo_manifest = json.loads(
        read("src/extensions/demos/python/extension.json"))
    lua_demo = read("src/extensions/demos/lua/main.lua")
    lua_demo_manifest = json.loads(
        read("src/extensions/demos/lua/extension.json"))
    powershell_demo = read("src/extensions/demos/powershell/main.ps1")
    powershell_demo_manifest = json.loads(
        read("src/extensions/demos/powershell/extension.json"))
    php_demo = read("src/extensions/demos/php/main.php")
    php_demo_manifest = json.loads(
        read("src/extensions/demos/php/extension.json"))
    javascript_worker = read(
        "src/plugins/javascriptruntime/runtime/salamatrix_worker.mjs")
    python_worker = read(
        "src/plugins/pythonruntime/runtime/salamatrix_worker.py")
    powershell_worker = read(
        "src/plugins/powershellruntime/runtime/salamatrix_worker.ps1")
    php_worker = read(
        "src/plugins/phpruntime/runtime/salamatrix_worker.php")
    lua_runtime = read("src/plugins/luaruntime/luaruntime.cpp")
    lua_worker = read(
        "src/plugins/luaruntime/runtime/salamatrix_worker.lua")
    navigator = read("src/extensions/git-worktree-navigator/main.ps1")
    navigator_manifest = json.loads(
        read("src/extensions/git-worktree-navigator/extension.json"))
    lock_inspector = read("src/extensions/file-lock-inspector/main.ps1")
    lock_inspector_manifest = json.loads(
        read("src/extensions/file-lock-inspector/extension.json"))
    process_explorer = read("src/extensions/process-explorer/main.ps1")
    process_explorer_manifest = json.loads(
        read("src/extensions/process-explorer/extension.json"))
    hardware_monitor = read("src/extensions/hardware-monitor/main.ps1")
    hardware_monitor_manifest = json.loads(
        read("src/extensions/hardware-monitor/extension.json"))
    event_viewer = read("src/extensions/event-viewer/main.ps1")
    event_viewer_manifest = json.loads(
        read("src/extensions/event-viewer/extension.json"))
    windows_screensavers = read("src/extensions/windows-screensavers/main.ps1")
    windows_screensavers_manifest = json.loads(
        read("src/extensions/windows-screensavers/extension.json"))
    windows_fonts = read("src/extensions/windows-fonts/main.ps1")
    windows_fonts_manifest = json.loads(
        read("src/extensions/windows-fonts/extension.json"))
    network_scanner = read("src/extensions/network-scanner/main.ps1")
    network_scanner_manifest = json.loads(
        read("src/extensions/network-scanner/extension.json"))
    network_scanner_host = read("src/extensions/network-scanner/host/Program.cs")
    network_scanner_project = read(
        "src/extensions/network-scanner/host/ScannerHost.csproj")
    network_scanner_notice = read(
        "src/extensions/network-scanner/host/THIRD-PARTY-NOTICES.txt")
    network_scanner_license = read(
        "src/extensions/network-scanner/host/KillerScan.Engine.LICENSE")
    menu_builder = read("src/extensions/extension-menu-builder/main.ps1")
    menu_builder_manifest = json.loads(
        read("src/extensions/extension-menu-builder/extension.json"))
    bundled_one_shot_manifests = (
        javascript_demo_manifest, python_demo_manifest, lua_demo_manifest,
        powershell_demo_manifest, php_demo_manifest, navigator_manifest,
        lock_inspector_manifest, process_explorer_manifest,
        hardware_monitor_manifest, event_viewer_manifest,
        windows_screensavers_manifest, windows_fonts_manifest,
        network_scanner_manifest, menu_builder_manifest)
    if any(item.get("events") != []
           for item in bundled_one_shot_manifests):
        raise AssertionError(
            "A bundled one-shot extension still starts a worker at startup")

    require(
        samandarin_shell,
        r"NativeUpdater_CheckNow\(parent, TRUE\).*?NativeUpdater_ShowPluginUpdates\(parent\).*?"
        r"NativeUpdater_Initialize\(parent\)",
        "Samandarin menu and startup entry points do not route through the native updater")
    require(
        samandarin_ui,
        r"case IDC_CONFIG_CHECK_NOW:.*?NativeUpdater_CheckNow\(dialog, FALSE\).*?"
        r"WM_SAMANDARIN_CONFIG_REFRESH.*?UpdateConfigurationLabels",
        "The configuration Check now action must refresh release labels without an up-to-date dialog")
    require(
        samandarin_updater,
        r"ProcessCheck\(const WorkItem& work\).*?HttpGet\(kReleaseUrl.*?"
        r"FetchPluginCatalog\(work\.CatalogSources, work\.InstalledPackages,\s*&rows.*?"
        r"completion->Settings = settings.*?NativeUi_PostCheckCompletion",
        "Samandarin release/catalog checks must use UI-captured settings and catalog sources")
    process_check = cpp_function(samandarin_updater, "void ProcessCheck(const WorkItem& work)")
    require_absent(
        process_check,
        r"Samandarin_LoadSettings|Samandarin_SaveSettings|ScheduleNextAutomaticCheck",
        "the native worker must not call main-thread-only Salamander configuration APIs")
    require_absent(
        process_check,
        r"CaptureInstalledPackages|ScanInstalledPlugins|ScanInstalledExtensions|Samandarin_ExportInstalled",
        "the native worker must not enumerate live host plugins or extensions")
    process_catalog = cpp_function(samandarin_updater, "void ProcessCatalog(const WorkItem& work)")
    require(
        process_catalog,
        r"FetchPluginCatalog\(work\.CatalogSources, work\.InstalledPackages",
        "background catalog refreshes must use the caller's installed-package snapshot")
    require(
        samandarin_updater,
        r"std::vector<InstalledPackage> InstalledPackages;.*?"
        r"bool QueueCheck\(HWND parent, bool userInitiated, bool showIfCurrent, bool showResultDialogs\).*?"
        r"CaptureInstalledPackages\(\).*?QueueWork",
        "manual and automatic checks must capture live plugin instances before queuing worker work")
    worker_thread = cpp_function(samandarin_updater, "DWORD WINAPI WorkerThreadProc(")
    require(
        worker_thread,
        r"gAutomaticCheckPending = true.*?NativeUi_PostAutomaticCheckRequest",
        "scheduled checks must request a fresh installed-package snapshot from the UI thread")
    require_absent(
        worker_thread,
        r"CaptureInstalledPackages|ScanInstalledPlugins|ScanInstalledExtensions",
        "the worker must not capture host package state for a scheduled check")
    message_window = cpp_function(samandarin_ui, "LRESULT CALLBACK MessageWindowProc(")
    require(
        message_window,
        r"WM_SAMANDARIN_AUTO_CHECK_REQUEST.*?NativeUpdater_QueueAutomaticCheck",
        "scheduled checks must be queued from the hidden UI message window")
    require(
        samandarin_updater,
        r"if \(pending\).*?QueueCheck\(nullptr, false, false, true\)",
        "scheduled checks must still notify about newly published releases without showing an up-to-date modal")
    for entry_point, description in (
        ("void NativeUpdater_Initialize(", "startup checks"),
        ("void NativeUpdater_RequestCatalogRefresh(", "catalog refreshes"),
    ):
        entry_body = cpp_function(samandarin_updater, entry_point)
        require(
            entry_body,
            r"CaptureInstalledPackages\(\).*?QueueWork",
            f"{description} must capture every live installed plugin before queuing")
    require(
        samandarin_updater,
        r"bool QueueCheck\(HWND parent, bool userInitiated, bool showIfCurrent, bool showResultDialogs\).*?"
        r"item\.Settings = settings.*?item\.CatalogSources = std::move\(sources\).*?"
        r"item\.InstalledPackages = CaptureInstalledPackages\(\)",
        "each scheduled check must capture current settings, sources, and installed plugins on the UI thread")
    require(
        samandarin_ui,
        r"void HandleCheckCompletion\(CheckCompletion\* completion\).*?"
        r"Samandarin_LoadSettings\(&settings\).*?Samandarin_SaveSettings\(&settings\).*?"
        r"NativeUpdater_UpdateSettingsSnapshot\(settings\)",
        "check results must be merged and persisted from the host UI thread")
    require(
        samandarin_updater,
        r"bool QueueCheck\(HWND parent, bool userInitiated, bool showIfCurrent, bool showResultDialogs\).*?"
        r"item.ShowIfCurrent = showIfCurrent.*?item.ShowResultDialogs = showResultDialogs",
        "The native updater does not preserve the caller's result-dialog policy in queued work")
    require(
        samandarin_updater,
        r"BOOL NativeUpdater_CheckNow\(HWND parent, BOOL showResultDialogs\).*?"
        r"QueueCheck\(parent, true, showResultDialogs != FALSE,\s*showResultDialogs != FALSE\)",
        "the user-initiated Check now command does not route through the UI-thread snapshot path")
    require(
        samandarin_ui,
        r"if \(completion->ShowResultDialogs && completion->NotifyRelease\).*?"
        r"completion->ShowResultDialogs && completion->UserInitiated && !completion->Error.empty\(\).*?"
        r"completion->ShowResultDialogs && completion->UserInitiated && completion->ShowIfCurrent.*?"
        r"if \(completion->ShowResultDialogs && !updates.empty\(\)\).*?"
        r"completion->ShowResultDialogs && completion->UserInitiated &&.*?"
        r"!completion->CatalogError.empty\(\)",
        "A silent settings check must not open release, catalog-success, or error message dialogs")
    require(
        samandarin_ui,
        r"WM_SAMANDARIN_CONFIG_REFRESH.*?wParam != 0 \? String\(IDS_CHECK_ERROR\) : String\(IDS_STATUS_COMPLETED\)",
        "silent settings checks must report failures in the configuration window instead of a modal dialog")
    require(
        samandarin_updater,
        r"CreateThread\(nullptr, 0, WorkerThreadProc",
        "Samandarin native updater does not own a dedicated worker")
    require(
        samandarin_updater,
        r"kCatalogIconWorkerCount = 6.*?HttpGet\(reference.*?"
        r"ProcessCatalogIcons\(const WorkItem& work\).*?NativeUi_PostCatalogIcons",
        "Samandarin catalog icons are not deduplicated and loaded asynchronously with bounded concurrency")
    require(
        samandarin_updater,
        r"void NativeUpdater_CancelCatalogIcons\(HWND target\).*?gCatalogIconCancelRequested",
        "A catalog refresh cannot cancel stale icon downloads")
    require(
        samandarin_catalog,
        r"row\.IconPath = package == nullptr \? std::wstring\(\) : package->IconPath.*?"
        r"row\.CatalogIconReference = entry\.Icon.*?ResolveCatalogIconReference",
        "Native catalog rows do not retain and resolve installed/catalog image sources")
    require(
        samandarin_ui,
        r"const int widths\[\] = \{24, 120, 180, 90, 90, 120, 110\}.*?"
        r"constexpr int logicalMinimums\[columnCount\] = \{24, 120, 180, 90, 90, 120, 110\}",
        "the dedicated icon column must leave enough native image padding to center its icon")
    require(
        samandarin_ui,
        r"item\.mask = LVIF_TEXT \| LVIF_PARAM \| LVIF_IMAGE.*?"
        r"const int imageIndex = PluginImageIndex\(state, row\);.*?"
        r"item\.iImage = imageIndex >= 0 \? imageIndex : I_IMAGENONE",
        "the update list must pass the resolved icon through the native list-view image list")
    require_absent(
        samandarin_ui,
        r"NM_CUSTOMDRAW|DrawUpdatesListIcon|item\.iImage = I_IMAGENONE",
        "the update list must not suppress native icons for a custom-draw path")
    require(
        samandarin_ui,
        r"void RefreshCatalogImages.*?item\.mask = LVIF_IMAGE.*?"
        r"item\.iImage = imageIndex >= 0 \? imageIndex : I_IMAGENONE.*?"
        r"ListView_SetItem\(list, &item\).*?InvalidateRect",
        "asynchronously downloaded catalog icons must replace the initial list-view images")
    require(
        samandarin_icons,
        r"GUID_WICPixelFormat32bppPBGRA.*?ImageList_Add.*?IDR_SAMANDARIN_DEFAULT_PLUGIN_IMAGE.*?"
        r"ExtractIconExW.*?ImageList_AddIcon",
        "Native updater icons are missing the bundled fallback, installed-package icons, or WIC decoding")
    require(
        samandarin_ui,
        r"LayoutUpdatesDialog.*?available \* 42.*?AdjustListViewColumns.*?"
        r"OpenSelectedDetailLink.*?STN_CLICKED",
        "The native updates window is missing its responsive layout or clickable detail links")
    link_subclass = cpp_function(samandarin_ui, "LRESULT CALLBACK UpdatesLinkSubclassProc(")
    require_absent(
        link_subclass,
        r"WM_PAINT|DrawTextW|BeginPaint",
        "link controls must leave painting to the dialog's explicit owner-draw path")
    require(
        samandarin_ui,
        r"COLORREF UpdatesLinkTextColor\(\).*?dmlib::getLinkTextColor\(\).*?"
        r"DarkModeEnsureReadableForeground\(linkColor, gConfiguredBackground\).*?"
        r"visiblyBlue.*?GetBValue\(linkColor\) > GetGValue\(linkColor\).*?"
        r"RGB\(96, 205, 255\) : GetSysColor\(COLOR_HOTLIGHT\).*?"
        r"message == WM_SETCURSOR.*?LoadCursorW\(nullptr, MAKEINTRESOURCEW\(32649\)\).*?"
        r"void DrawUpdatesLinkLabel\(const DRAWITEMSTRUCT& draw\).*?"
        r"SetTextColor\(draw\.hDC, UpdatesLinkTextColor\(\)\).*?DrawTextW\(draw\.hDC.*?"
        r"DT_END_ELLIPSIS.*?SetWindowSubclass\(link, UpdatesLinkSubclassProc.*?"
        r"message == WM_DRAWITEM.*?draw->CtlType == ODT_STATIC.*?"
        r"DrawUpdatesLinkLabel\(\*draw\).*?return TRUE",
        "Detail links must be owner-drawn in a distinct blue theme color and retain their hand cursor")
    require(
        samandarin_ui,
        r"bool GetSelectedUpdatesRowIndex\(HWND dialog, const UpdatesDialogState& state, size_t\* rowIndex\).*?"
        r"item\.mask = LVIF_PARAM.*?ListView_GetItem\(list, &item\).*?"
        r"item\.lParam.*?selectedRow >= state\.Rows\.size\(\).*?"
        r"void UpdateSelectedDetails\(HWND dialog, UpdatesDialogState\* state\).*?"
        r"GetSelectedUpdatesRowIndex\(dialog, \*state, &selectedRow\).*?"
        r"SetText\(dialog, IDC_UPDATES_DETAIL_NAME, row\.Name\).*?"
        r"item\.lParam = static_cast<LPARAM>\(rowIndex\)",
        "the selected details must resolve the exact row item shown in the list by its stored row index")
    require(
        samandarin_ui,
        r"CanInstallPluginRow\(row\).*?row\.InstallDirectory\.empty\(\).*?"
        r"IDS_PLUGIN_UPDATES_OPEN_PAGE",
        "The selected-row action does not switch between Install, Update, and Open page")
    require_absent(
        samandarin_ui,
        r"IDC_UPDATES_OPEN_PAGE",
        "The native dialog still exposes Open page as a separate action button")
    require(
        samandarin_resources,
        r"IDD_SAMANDARIN_UPDATES DIALOGEX.*?WS_THICKFRAME.*?"
        r"IDC_UPDATES_DETAIL_HOMEPAGE.*?SS_NOTIFY.*?IDC_UPDATES_DETAIL_DOWNLOAD.*?SS_NOTIFY",
        "The native updates dialog is not resizable or its detail links are not clickable")
    require(
        samandarin_resources,
        r"IDC_UPDATES_DETAIL_HOMEPAGE.*?SS_OWNERDRAW.*?"
        r"IDC_UPDATES_DETAIL_DOWNLOAD.*?SS_OWNERDRAW",
        "detail link labels must opt into the dialog's explicit owner-draw color path")
    require(
        samandarin_resource_ids,
        r"IDR_SAMANDARIN_DEFAULT_PLUGIN_IMAGE.*?IDC_UPDATES_DETAIL_GROUP",
        "The native updates dialog is missing resource identifiers for its icon and responsive details group")
    require(
        samandarin_catalog,
        r"plugins-stable\.json.*?extensions-stable\.json.*?plugins-unofficial\.json.*?"
        r"extension-runtimes\.json.*?ResolveLocalizedText.*?CanInstallPluginRow",
        "Native Samandarin catalog loading is missing its sources, localization, or host scanner")
    require(
        samandarin_catalog,
        r"bool CanInstallPluginRow\(const PluginUpdateRow& row\).*?"
        r"ResolveInstallPackageKind\(row\.CatalogKind, row\.InstalledKind, file\)",
        "automatic install eligibility must resolve package type from trusted catalog metadata")
    require(
        samandarin_catalog_policy,
        r"const PackageKind resolvedKind = catalogKind == PackageKind::Unknown \? archiveKind : catalogKind",
        "catalog packageType must override the legacy plugin-prefixed extension archive name")
    extension_archives = [
        item.get("downloadPageUrl", "").rsplit("/", 1)[-1]
        for item in stable_extensions_catalog.get("plugins", [])
        if item.get("packageType", "").casefold() == "extension"
        and len(item.get("packageSha256", "")) == 64
    ]
    if not any(name.casefold().startswith("plugin") and name.casefold().endswith(".7z")
               for name in extension_archives):
        raise AssertionError(
            "The extension fixture no longer covers repository packages whose archive names start with plugin")
    require(
        samandarin_catalog,
        r"Samandarin_ExportInstalledPlugins.*?Samandarin_ExportInstalledExtensions",
        "Native Samandarin catalog loading does not use the host's installed-package exports")
    require(
        samandarin_catalog,
        r"registeredPath = AnsiOrUtf8ToWide\(fields\[0\]\).*?"
        r"item\.Name = AnsiOrUtf8ToWide\(fields\[1\]\).*?"
        r"item\.Id = GetFileNameWithoutExtension\(registeredPath\)",
        "installed plugin matching must use the host-exported DLL identity and display name")
    require(
        samandarin_catalog,
        r"PluginUpdateRow BuildNotInCatalogRow.*?"
        r"FormatTotalCommanderProxyDisplayName\(package\.Id, package\.Name\).*?"
        r"PluginUpdateRow BuildCatalogRow.*?"
        r"FormatTotalCommanderProxyDisplayName\(entry\.Id, package->Name\)",
        "TC proxy labels must retain the full proxy prefix in installed and not-in-catalog rows")
    require(
        samandarin_catalog,
        r"if \(IsProxyCatalogEntry\(entry\)\).*?"
        r"FormatTotalCommanderProxyDisplayName\(entry.Id, package->Name\).*?"
        r"IsTotalCommanderProxyDisplayName\(installedName\)\) row\.Name = installedName",
        "only proxy catalog rows may replace their label with the installed TC module name")
    require(
        samandarin_catalog,
        r"const bool isDemoExtension = IsDemoExtensionId\(manifestId\);.*?"
        r"if \(isDemoExtension\).*?result.Id = L\"salamatrixdemos\".*?"
        r"else if \(packageDirectory.empty\(\)\)",
        "Every Salamatrix demo extension must share the original salamatrixdemos catalog ID")
    require(
        samandarin_catalog,
        r"for \(InstalledPackage& item : raw\) grouped\[item.Id\].push_back.*?"
        r"const std::wstring initialVersion = item.Version;.*?"
        r"!EqualsIgnoreCase\(initialVersion, other.Version\).*?"
        r"Trim\(item.InstallDirectory\).empty\(\)",
        "Extension rows must collapse by catalog ID with the original version and first-path rules")
    require(
        samandarin_catalog,
        r"bool IsProxyCatalogEntry\(const CatalogEntry& entry\).*?"
        r"EqualsIgnoreCase\(entry\.Id, L\"x-tc-proxy\"\).*?"
        r"EqualsIgnoreCase\(entry\.Id, L\"tcproxy\"\).*?"
        r"bool IsCatalogMatch\(const CatalogEntry& entry, const InstalledPackage& plugin\).*?"
        r"return IsCatalogEntryMatchPolicy\(EqualsIgnoreCase\(entry\.Id, plugin\.Id\),.*?"
        r"IsProxyCatalogEntry\(entry\), entry\.Kind, plugin\.Kind,.*?"
        r"ForEachMatchingPackage\(\s*installed.*?IsCatalogMatch\(entry, package\).*?"
        r"rows->push_back\(BuildCatalogRow\(entry, &package\)\).*?"
        r"installedMatches == 0\) rows->push_back\(BuildCatalogRow\(entry, nullptr\)\)",
        "The x-tc-proxy catalog entry must produce one row per matching instance and one catalog-only row if none are installed")
    require(
        samandarin_catalog_policy,
        r"IsTotalCommanderPluginModuleName.*?file\.find_first_of\(L\"\(\)\"\).*?"
        r"extension == std::wstring\(base\) \+ L\"6\".*?"
        r"extension == std::wstring\(base\) \+ L\"64\".*?"
        r"IsTotalCommanderProxyDisplayName.*?IsTotalCommanderPluginModuleName\(file\)",
        "The native proxy matcher must preserve the C# module-name and architecture suffix rules")
    require(
        samandarin_catalog_policy,
        r"TrimAsciiWhitespace\(const std::wstring& value\).*?"
        r"IsTotalCommanderProxyInstance.*?TrimAsciiWhitespace\(displayName\).*?"
        r"IsTotalCommanderProxyDisplayName\(normalizedName\).*?"
        r"IsTotalCommanderProxyModuleId\(moduleId\).*?"
        r"IsTotalCommanderPluginModuleDisplayName\(normalizedName\).*?"
        r"if \(isProxyCatalogEntry\).*?"
        r"return IsTotalCommanderProxyInstance\(installedId, installedName\).*?"
        r"if \(IsTotalCommanderProxyInstance\(installedId, installedName\) \|\|.*?"
        r"IsUnresolvedTotalCommanderProxy\(installedId, installedName\)\).*?return false;.*?return idsMatch",
        "proxy IDs must stay inside proxy catalog matching, and generic wrappers must not match regular rows")
    catalog_fetch = cpp_function(samandarin_catalog, "bool FetchPluginCatalog(")
    require(
        catalog_fetch,
        r"for \(size_t index = 0; index < installed\.size\(\); \+\+index\).*?"
        r"const InstalledPackage& package = installed\[index\];.*?"
        r"IsUnresolvedTotalCommanderProxy\(package\.Id, package\.Name\)\) continue;.*?"
        r"BuildNotInCatalogRow\(package\)",
        "generic TC proxy wrapper registrations must not create malformed installed-name rows")
    require(
        samandarin_ui,
        r"item\.stateMask = LVIS_STATEIMAGEMASK.*?source\.Enabled \? 2 : 1.*?"
        r"ListView_GetCheckState\(list, static_cast<int>\(index\)\).*?SaveCatalogSources\(state->Sources\)",
        "catalog source checkboxes must initialize from and save the user's visible selections")
    require(
        samandarin_catalog,
        r"DefaultSources\(\).*?kStablePluginSource, true.*?kStableExtensionSource, true.*?"
        r"kUnofficialPluginSource, true.*?kExtensionRuntimeSource, true.*?"
        r"if \(Trim\(saved\).empty\(\)\).*?\*sources = DefaultSources\(\)",
        "new catalog settings must default to all four enabled sources while retaining saved choices")
    require(
        samandarin_ui,
        r"#include \"\.\./\.\./common/winlibdpi\.h\".*?"
        r"ScaleFixedDialogForDpi.*?WM_DPICHANGED",
        "the updater's fixed dialogs must use the shared per-monitor DPI contract")
    for dialog_function in ("BOOL NativeUi_ShowConfiguration(", "BOOL NativeUi_ShowPluginUpdates("):
        body = cpp_function(samandarin_ui, dialog_function)
        require(
            body,
            r"CWinLibDPIContext dpiContext;.*?DialogBoxParamW",
            f"{dialog_function} must create its dialog under PMv2 awareness")
    require(
        samandarin_ui,
        r"IDD_SAMANDARIN_SOURCES\).*?CWinLibDPIContext dpiContext;.*?DialogBoxParamW",
        "the nested catalog-source dialog must also be created under PMv2 awareness")
    config_template = re.search(
        r"IDD_SAMANDARIN_CONFIG DIALOGEX 0, 0, (\d+), (\d+).*?BEGIN(.*?)\nEND",
        samandarin_resources,
        re.MULTILINE | re.DOTALL)
    if config_template is None:
        raise AssertionError("The native configuration dialog template is missing")
    config_width, config_height = int(config_template.group(1)), int(config_template.group(2))
    for control in config_template.group(3).splitlines():
        bounds = re.search(r",\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+)(?:,|$)", control)
        if bounds is None:
            continue
        x, y, width, height = map(int, bounds.groups())
        if x + width > config_width or y + height > config_height:
            raise AssertionError(f"Configuration dialog control exceeds its template bounds: {control.strip()}")
    require(
        samandarin_archive,
        r"kMaximumExpandedBytes.*?ValidateArchivePath.*?kpidSymLink.*?kpidHardLink.*?"
        r"ExtractAndValidatePackage",
        "Native package extraction does not validate archive links, sizes, and paths")
    require(
        samandarin_installer,
        r"HttpDownloadToFile.*?ComputeSha256.*?ExtractAndValidatePackage.*?"
        r"VerifyExtractedPackage.*?Samandarin_InstallAfterExit",
        "Native package installation is missing download/hash/extract/verify/post-exit stages")
    require_absent(
        samandarin_project,
        r"managed_bridge\.cpp|Samandarin\.Managed\.csproj|OpenSalamander\.ManagedBootstrap\.csproj",
        "Samandarin native project still compiles or references managed updater components")
    for solution_text, solution_name in ((salamander_solution, "main"), (samandarin_solution, "standalone Samandarin")):
        require_absent(
            solution_text,
            r"Project\([^\n]*Samandarin\.Managed|\{(?:B2CAEA75-EAA8-4B2F-AF57-E187CDDFD710|E9F70914-3011-4D4F-9E79-3A9540A5E0F3)\}",
            f"{solution_name} solution still contains the managed Samandarin project")
    require(
        salamander_solution,
        r"Project\([^\n]*OpenSalamander\.ManagedBootstrap",
        "The main solution no longer builds the shared bootstrap required by other managed plugins")
    require_absent(
        samandarin_solution,
        r"OpenSalamander\.ManagedBootstrap",
        "The standalone Samandarin solution still references ManagedBootstrap")
    require_absent(
        samandarin_updater + samandarin_installer,
        r"ICLRRuntimeHost|ExecuteInDefaultAppDomain|System\.Net\.Http|"
        r'FileName\s*=\s*"powershell\.exe"|install\.ps1|SharpCompress::',
        "The native Samandarin updater still contains a CLR, PowerShell, or SharpCompress dependency")
    if any((ROOT / path).exists() for path in (
            "src/plugins/samandarin/managed/EntryPoint.cs",
            "src/plugins/samandarin/managed/PluginInstaller.cs",
            "src/plugins/samandarin/managed/Samandarin.Managed.csproj",
            "src/plugins/samandarin/managed_bridge.cpp",
            "src/plugins/samandarin/managed_bridge.h")):
        raise AssertionError("Tracked Samandarin C# source or CLR bridge remains in the plugin tree")

    require(dialogs, r"HasStablePluginKey\(p->RegKeyName, \"SALAMATRIX\"\).*?IsPluginName\(p->Name, \"Salamatrix Framework\"\)",
            "Salamatrix Framework key/name fallback is missing")
    require(
        salamatrix,
        r"SetBasicPluginData\(PluginNameEN,.*?"
        r"FUNCTION_AUTOMATIONFRAMEWORK\s*\|.*?"
        r"FUNCTION_DYNAMICMENUEXT\s*\|.*?"
        r"FUNCTION_LOADSAVECONFIGURATION",
        "Salamatrix does not advertise package configuration persistence")
    require(
        salamatrix,
        r"FUNCTION_FILESYSTEM.*?PluginNameShort,\s*NULL,\s*\"salamatrix\"\).*?"
        r"GetPluginFSName\(SalamatrixFSName,\s*0\)",
        "Salamatrix advertises a file system without the mandatory FS name")
    require(
        packages,
        r"ChangePanelPathToPluginFS\(panel,\s*SalamatrixFSName,",
        "Salamatrix file system does not use its host-assigned FS name")
    require(
        plugins1,
        r"supportFS\s*&&\s*fsName\s*==\s*NULL.*?Error\s*=\s*TRUE",
        "host no longer treats a missing advertised FS name as a fatal load error")
    require(
        salamatrix,
        r"CPluginInterface::LoadConfiguration.*?"
        r"SalamatrixPackages->LoadConfiguration\(regKey, registry\).*?"
        r"CPluginInterface::SaveConfiguration.*?"
        r"SalamatrixPackages->SaveConfiguration\(regKey, registry\)",
        "Salamatrix does not forward host configuration callbacks to packages")
    require(
        packages,
        r'StringListLoader::Load\(\s*key, "ExtensionOrder".*?'
        r'StringListLoader::Load\(\s*key, "RemovedExtensions".*?'
        r'StringListLoader::Load\(\s*key, "ExtensionManifests".*?'
        r'StringListSaver::Save\(\s*key, "ExtensionOrder".*?'
        r'StringListSaver::Save\(\s*key, "RemovedExtensions".*?'
        r'StringListSaver::Save\(\s*key, "ExtensionManifests"',
        "Salamatrix does not persist extension order, removals and custom manifests")
    for key, name in (
        ("JAVASCRIPT.RUNTIME", "JavaScript Runtime"),
        ("LUA.RUNTIME", "Lua Runtime"),
        ("PHP.RUNTIME", "PHP Runtime"),
        ("POWERSHELL.RUNTIME", "PowerShell Runtime"),
        ("PYTHON.RUNTIME", "Python Runtime"),
    ):
        require(dialogs, rf"HasStablePluginKey\(p->RegKeyName, \"{re.escape(key)}\"\)",
                f"runtime key fallback is missing: {key}")
        require(dialogs, rf"IsPluginName\(p->Name, \"{re.escape(name)}\"\)",
                f"runtime display-name fallback is missing: {name}")
    require(dialogs, r"HasStablePluginKey\(p->RegKeyName, \"SALAMATRIX\.AI\"\).*?IsPluginName\(p->Name, \"Salamatrix AI\"\)",
            "Salamatrix AI key/name fallback is missing")
    require(dialogs, r"if \(supportAutomationFramework\).*?isExtensionHelper.*?IDS_PLUGINFUNCEXTENSIONHELPER",
            "Functions mapping does not include the helper label")
    require(dialogs, r"if \(p->MenuItems\.Count > 0 \|\| p->SupportDynMenuExt\)",
            "AI Menu Extension is still hidden in Functions")
    require(texts, r'IDS_PLUGINFUNCEXTENSIONHELPER\s*,\s*"Extension Helper Tool"',
            "helper label is not exactly Extension Helper Tool")

    require(ai_header, r"enum\s*\{\s*CmdOpenAssistant\s*=\s*1\s*\}",
            "AI command id 1 is missing")
    require(ai, r"\bCmdOpenAssistant\b", "AI command symbol is missing")
    require(ai, r"ExecuteMenuItem.*?id == CmdOpenAssistant.*?ShowChat", "AI menu command does not open chat")
    require(ai_rc2, r'IDS_AI_ASSISTANT_MENU\s+1000', "AI menu resource id is missing")
    require(ai_header, r'#define IDI_PLUGINICON\s+1030', "AI plugin icon resource id is missing")
    require(ai_rc2, r'#define IDI_PLUGINICON\s+1030', "AI resource icon id is missing")
    require(ai_rc2, r'IDI_PLUGINICON\s+ICON\s+"[.][.]\\\\[.][.]\\\\res\\\\sal_r\.ico"', "AI menu icon is not sal_r.ico")
    require(ai_rc2, r'IDS_AI_ASSISTANT_MENU\s+"Ask Salamatrix AI\.\.\."', "AI menu resource text is not exact")
    require(ai, r'#include\s+"versinfo\.rh2"', "AI implementation does not include versinfo.rh2")
    require(ai_rc2, r'#include\s+"versinfo\.rh2"', "AI rc2 does not include versinfo.rh2")
    require(ai_rc2, r'#include\s+"versinfo\.rc2"', "AI rc2 does not include versinfo.rc2")
    require(ai, r'SetBasicPluginData\(\s*"Salamatrix AI",\s*FUNCTION_AUTOMATIONFRAMEWORK \| FUNCTION_DYNAMICMENUEXT,\s*VERSINFO_VERSION_NO_PLATFORM,\s*VERSINFO_COPYRIGHT,\s*VERSINFO_DESCRIPTION,\s*VERSINFO_INTERNAL,\s*NULL,\s*NULL\)',
            "AI SetBasicPluginData does not use versinfo macros")
    require(ai, r'SetPluginHomePageURL\("https://samandarin\.net/"\)', "AI homepage URL is not set")
    require(ai, r"SalamanderGeneral->LoadStr\(DLLInstance, IDS_AI_ASSISTANT_MENU", "AI menu caption does not use Salamander localization")
    require(ai, r'SalamanderPluginEntry\(.*?SalamanderGUI\s*=\s*salamander->GetSalamanderGUI\(\)', "AI plugin entry does not initialize SalamanderGUI")
    require(ai, r'caption\s*==\s*NULL.*\?\s*"Ask Salamatrix AI\.\.\."\s*:\s*caption',
            "AI menu caption fallback to Ask Salamatrix AI... is missing or unstable")
    require(ai, r'BuildMenu.*?salamander->AddMenuItem\(-1,\s*GetAssistantMenuCaption\(\),\s*0,\s*CmdOpenAssistant',
            "AI BuildMenu does not add fully specified assistant command")
    require(ai, r"BuildMenu.*?GetAssistantMenuCaption\(\).*?CmdOpenAssistant", "AI BuildMenu does not add the resource-backed command")
    require(ai, r"BuildMenu.*?MENU_SKILLLEVEL_ALL", "AI BuildMenu does not use MENU_SKILLLEVEL_ALL")
    require(ai, r"CPluginInterface::Connect.*?CreateIconList\(\).*?ReplaceIcon\(0.*?SetIconListForGUI.*?SetPluginIcon\(0\).*?SetPluginMenuAndToolbarIcon\(0\)", "AI plugin does not register sal_r.ico in the Plugin Manager icon list")
    require(ai, r"GetMenuItemState\(int id,\s*DWORD eventMask\).*?return .*?CmdOpenAssistant.*MENU_ITEM_STATE_ENABLED",
            "AI menu command is not always exposed as enabled")
    ensure_ai_services = re.search(r"static void EnsureServices\(\).*?\n\}", ai, re.DOTALL)
    if ensure_ai_services is None:
        raise AssertionError("AI service refresh is missing")
    for pointer, service in (
        ("g_ai", "AI"), ("g_ui", "UI"), ("g_runtime", "RUNTIME"),
        ("g_runner", "SCRIPT_RUNNER"), ("g_sides", "SIDES"),
    ):
        require(ensure_ai_services.group(0), rf"{pointer}\s*=.*?Query\(\s*SALAMATRIX_SERVICE_{service}\b",
                f"AI must refresh {pointer} from the live service registry")
        require_absent(ensure_ai_services.group(0), rf"if\s*\(\s*{pointer}\s*==\s*(NULL|nullptr)\s*\)",
                       f"AI must drop {pointer} when its Framework service disappears")
    require(ensure_ai_services.group(0),
            r"CAssistantServiceLease lease\(g_ai\);.*?g_ai = lease\.Get\(\);.*?RegisterProvider",
            "AI may register providers through an unleased service")
    require(ai, r"IsCurrentService\(SALAMATRIX_SERVICE_AI.*?g_ai\).*?UnregisterProvider",
            "AI Release lacks current-service pointer validation")
    require(ai, r"IsInterfaceModuleLoaded.*?VirtualQuery.*?"
                r"GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS",
            "AI Release cannot detect an interface whose provider DLL was unloaded")
    require(ai, r"g_chat != NULL && IsInterfaceModuleLoaded\(g_chat->Dialog\).*?"
                r"g_chat->Dialog->Close",
            "AI Release can close a dialog through an unloaded UI service")
    require_absent(ai_header, r"class CLocalBundledAssistantProvider",
                   "bundled local provider must not be part of the mandatory AI helper")
    require(ai_contract, r"BuildRelevantApiDescription",
            "AI prompt API slicing helper is missing")
    require(ai_contract, r"AssistantCanImplement",
            "AI unsupported-capability response helper is missing")
    require(ai_contract, r"missingCapabilities",
            "AI contract does not describe missing capabilities")
    require(ai_contract, r'contextCall.*?selectedItems.*?javascriptNodeExample',
            "panel API slice does not explain how generated scripts obtain selected item paths")
    require(ai_contract, r'CopyValidationMessage\(response,\s*validation\)',
            "assistant service discards the concrete static-validation error")
    require(ai_contract, r'this\.selectedItems does not exist.*?'
                         r'MD5 processing of selected file paths is implementable',
            "assistant validator does not reject grounded-selection and MD5 semantic hallucinations")
    require(bundled, r'm_descriptor\.ProviderId\s*=\s*"local\.bundled"',
            "bundled local AI provider id is missing")
    require(bundled, r'SALAMATRIX_AI_BUNDLED_COMMAND.*?llama-cli\.exe',
            "bundled provider does not support the colocated llama.cpp executable")
    require(bundled, r'SALAMATRIX_AI_BUNDLED_MODEL.*?salamatrix\.gguf',
            "bundled provider does not support the colocated GGUF model")
    require(bundled, r'IsRegularFile\(m_command\).*?IsRegularFile\(m_model\)',
            "bundled provider availability does not require both runtime assets")
    require(bundled, r'CreateProcessW\(NULL, commandLine\.data\(\).*?TerminateProcess\(process\.hProcess, 1\)',
            "bundled provider does not isolate and bound the llama.cpp process")
    require(bundled, r'PeekNamedPipe\(parentOut, NULL, 0, NULL, &available, NULL\)',
            "bundled provider uses the complete PeekNamedPipe signature")
    require(bundled, r'ResolveBundledAsset.*?legacyRoots.*?salamatrixai',
            "bundled provider does not support the legacy companion asset layout")
    require(bundled, r'120000', "bundled provider timeout is not capped at two minutes")
    require(bundled, r'CreateUtf8PromptFile', "bundled provider does not pass the prompt through a UTF-8 file")
    require(bundled, r'EscapeQwenChatControlTokens.*?'
                     r'<\|im_start\|>system.*?<\|im_start\|>user.*?'
                     r'<\|im_start\|>assistant',
            "bundled provider does not safely render the Qwen chat template")
    require(bundled, r'-f.*--json-schema-file.*'
                     r'--no-conversation.*--no-jinja.*--single-turn',
            "bundled provider can apply the JSON grammar to a Qwen chat control token")
    require_absent(bundled, r'L" -sysf |L" --conversation|L" --jinja',
                   "bundled provider still delegates Qwen chat rendering to llama.cpp")
    require(bundled, r'\\"capabilities\\":.*?\\"maxItems\\":10.*?'
                     r'\\"missingCapabilities\\":.*?\\"maxItems\\":16',
            "bundled output schema permits unbounded repeated capability generation")
    require_absent(bundled, r'\\"maxLength\\":',
                   "bundled output schema uses string repetition bounds rejected by llama.cpp grammar")
    require(bundled, r'--repeat-penalty 1\.20.*?--repeat-last-n 512.*?-n 4096',
            "bundled output generation is not bounded against repetition")
    require(bundled, r'test, hello, or similarly vague input.*?'
                     r'minimal side-effect-free script',
            "bundled model turns vague test requests into unrelated API demonstrations")
    require(bundled, r'md5NodeScript.*?createHash.*?writeFile',
            "bundled JavaScript prompt lacks a verified MD5 recipe")
    require(bundled, r'BuildStrictInputContract.*?'
                     r'SalamatrixAssistantInput/1\.0.*?'
                     r'contextJson.*?existingScript.*?repairFeedback',
            "bundled model input is not described by a typed strict contract")
    require(bundled, r'RuntimeInterfaceContract.*?JavaScript\.Node.*?'
                     r'Python\.CPython.*?PowerShell.*?PHP\.CLI.*?Lua',
            "bundled model lacks strict contracts for all five runtime facades")
    require(bundled, r'Lua chunk.*?Salamander is an injected global table',
            "bundled model does not receive the Lua facade conventions")
    require(ai_contract,
            r'fullFrameworkTerms.*?extensions.*?clipboard.*?application.*?ai',
            "full-framework AI requests do not receive every public API slice")
    require(ai_contract,
            r'extensionManifest.*?schema.*?schemaVersionAlias.*?capabilityValues.*?generatedPackage',
            "AI extension slice does not describe manifest packaging and capabilities")
    require(ai_contract,
            r'fileSystemActionFields.*?refreshAfterAction.*?fileSystemActionRefreshAfterSemantics',
            "AI extension slice does not describe the queued-action refresh contract")
    require(ai_contract,
            r'statictext.*?toolbarheader.*?styleFlags.*?buttonMask',
            "AI UI contract omits framework-native controls or extended options")
    require(bundled, r'this\.selectedItems does not exist',
            "bundled JavaScript contract permits an invented selection property")
    require(bundled, r'BuildStrictOutputSchema.*?'
                     r'draft/2020-12/schema.*?additionalProperties',
            "bundled model output does not have a strict JSON Schema contract")
    require(bundled, r'const std::string outputSchema = BuildStrictOutputSchema.*?'
                     r'\[OUTPUT CONTRACT.*?outputSchema.*?'
                     r'CreateUtf8PromptFile\(outputSchema',
            "prompt and llama.cpp grammar do not share one output schema instance")
    require(bundled, r'Contract priority: OUTPUT > RUNTIME > INSTALLED API > TASK',
            "strict interface contract does not define instruction priority")
    require(bundled, r'IsAssistantJsonObject.*?ExtractJsonObject',
            "bundled provider does not distinguish assistant JSON from echoed contract objects")
    require(bundled, r'found = true.*?return found',
            "bundled provider does not select the final assistant JSON object")
    require(bundled, r'parseableOutput = output.*?parseableOutput \+= diagnostics.*?'
                     r'ExtractJsonObject\(parseableOutput',
            "bundled provider does not parse generated JSON from both llama-cli streams")
    require_absent(bundled, r'exitCode\s*!=\s*0\s*\|\|',
                   "bundled provider rejects a complete JSON response because llama-cli saw stdin EOF")
    require(bundled, r'ReadAvailablePipe\(parentOut, output, outputCallback, outputContext\).*?'
                     r'ReadAvailablePipe\(parentErr, diagnostics, outputCallback, outputContext\)',
            "bundled llama stdout/stderr are no longer streamed to the visible console")
    require(bundled, r'failureOutput \+= diagnostics',
            "bundled llama failures hide the process diagnostics needed to diagnose invalid output")
    require(bundled, r'additionalProperties.*?false.*?'
                     r'estimatedEffects.*?additionalProperties.*?false',
            "bundled output schema does not close the response and effect objects")
    require(local_llama_header, r'class CLocalBundledAssistantProvider',
            "optional local llama provider declaration is missing")
    require(local_llama, r'g_ai->RegisterProvider\(&g_provider\)',
            "optional local llama provider is not registered with Salamatrix.AI")
    require(local_llama, r'g_ai->UnregisterProvider\(&g_provider\)',
            "optional local llama provider is not unregistered during release")
    require(local_llama, r'IsInterfaceModuleLoaded.*?VirtualQuery.*?'
                         r'GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS.*?'
                         r'IsInterfaceModuleLoaded\(g_ai\).*?'
                         r'g_ai->UnregisterProvider',
            "local llama Release can call an AI service from an unloaded provider DLL")
    require(local_llama, r'FUNCTION_CONFIGURATION',
            "optional local llama provider does not expose configuration")
    require(local_llama, r'install_llama\.ps1|LaunchInstaller',
            "optional local llama provider has no downloader integration")
    require(local_llama, r'CONFIG_SELECTED_MODEL.*?'
                         r'regKey != NULL.*?'
                         r'GetValue\(regKey, CONFIG_SELECTED_MODEL.*?'
                         r'SetValue\(regKey, CONFIG_SELECTED_MODEL',
            "local llama model selection is not persistent")
    require(local_llama, r'if \(registry != NULL && regKey != NULL\).*?'
                         r'SetValue\(regKey, CONFIG_SELECTED_MODEL',
            "local llama model selection writes through a null registry key")
    require(local_llama, r'qwen2\.5-coder-1\.5b-instruct-q4_k_m\.gguf.*?'
                         r'qwen2\.5-coder-0\.5b-instruct-q4_k_m\.gguf',
            "provider does not resolve both selectable model files")
    require(local_llama_rc2, r'1\.5B.*?Recommended.*?'
                             r'0\.5B.*?English prompts only',
            "localized model choices do not communicate recommendation and language limit")
    require(local_llama_installer, r"ValidateSet\('0\.5B', '1\.5B'\).*?"
                                   r'CC324AF070C2ECBFD324A30884D2F951A7FF756ABA85CB811A6EC436933BB046',
            "downloader does not expose and verify both Qwen model profiles")
    require(local_llama_installer, r'\$modelDownloadPath\s*=.*?'
                                   r'Download-VerifiedFile.*?-Path \$modelDownloadPath.*?'
                                   r'Move-Item -LiteralPath \$modelDownloadPath',
            "model download path is not kept separate from the validated Model parameter")
    require_absent(local_llama_installer, r'(?im)^\s*\$model\s*=',
                   "case-insensitive PowerShell variable collides with the Model parameter")
    require(local_llama_installer, r'Start-BitsTransfer',
            "large model downloader does not use Windows BITS")
    require_absent(local_llama_installer, r'wget(?:\.exe)?',
                   "large model downloader still depends on wget")
    require(native_test_runner, r'Get-Command \$Name -CommandType Application.*?'
                                r'Select-Object -First 1.*?'
                                r'return \[string\]\$command\.Source',
            "native CI runner does not resolve one deterministic application path")
    require(native_test_runner, r"catch \{.*?'test-infrastructure'.*?"
                                r"'native-test-runner'.*?CreateElement\('testsuite'\)",
            "native CI runner does not report infrastructure failures as JUnit")
    require(pr_tests_workflow, r'checks:\s*write.*?'
                               r'Report native and source-contract tests.*?'
                               r'dorny/test-reporter@v3.*?'
                               r'reporter:\s*java-junit.*?'
                               r'use-actions-summary:\s*true.*?'
                               r'Report Python tests.*?'
                               r'dorny/test-reporter@v3.*?'
                               r'reporter:\s*python-xunit.*?'
                               r'use-actions-summary:\s*true',
            "same-repository PR tests do not publish both reports on this job summary")
    require_absent(pr_tests_workflow, r'use-actions-summary:\s*false',
                   "PR tests create check runs that GitHub can attach to Source Code Growth")
    require(pr_tests_workflow, r'head\.repo\.full_name == github\.repository',
            "direct Test Reporter checks are not limited to writable PR tokens")
    require(pr_tests_workflow,
            r'Show test counts on the PR workflow check.*?'
            r'steps\.native_report\.outputs\.passed !=.*?'
            r'steps\.python_report\.outputs\.passed !=.*?'
            r'CHECK_RUN_ID:\s*\$\{\{\s*job\.check_run_id\s*\}\}.*?'
            r'steps\.native_report\.outputs\.passed.*?'
            r'steps\.python_report\.outputs\.passed.*?'
            r'output\s*=\s*@\{.*?title\s*=\s*\$title.*?'
            r'check-runs/\$env:CHECK_RUN_ID',
            "PR workflow check does not display aggregate Test Reporter counts")
    require(pr_tests_workflow,
            r'Finish test checks left in progress.*?'
            r'steps\.native_report\.outcome == .failure.*?'
            r'steps\.python_report\.outcome == .failure.*?'
            r'check-runs/\$Id.*?'
            r'REPORT_RECOVER_OUTCOME',
            "a rejected Test Reporter update must not leave the check in progress")
    require(pr_tests_workflow,
            r'repository:\s*\$\{\{\s*github\.event\.pull_request\.head\.repo\.full_name\s*\|\|\s*github\.repository\s*\}\}.*?'
            r'ref:\s*\$\{\{\s*github\.event\.pull_request\.head\.sha\s*\|\|\s*github\.sha\s*\}\}',
            "PR tests do not explicitly check out the selected source branch commit")
    require(pr_test_report_workflow,
            r'pull_requests\[0\] != null.*?'
            r'Same-repository reports already published.*?'
            r'head_repository\.full_name == github\.repository.*?'
            r'head_repository\.full_name != github\.repository.*?'
            r'dorny/test-reporter@v3.*?'
            r'use-actions-summary:\s*true.*?'
            r'head_repository\.full_name != github\.repository.*?'
            r'dorny/test-reporter@v3.*?'
            r'use-actions-summary:\s*true',
            "workflow_run Test Reporter fallback is not limited to fork PRs")
    require_absent(pr_test_report_workflow, r'use-actions-summary:\s*false',
                   "fork test reports create check runs that GitHub can attach to Source Code Growth")
    require(runtime_protocol, r'valueEnd = position.*?'
                              r"json\[valueEnd - 1\] == '\\n'.*?"
                              r'value->assign\(json, valueStart, valueEnd - valueStart\)',
            "raw JSON member parsing does not trim insignificant trailing whitespace")
    require(local_llama_project, r'CopySalamatrixAILocalLlamaInstaller',
            "optional local llama project does not stage the downloader script")
    require_absent(local_llama_project, r'SalamatrixAIAssetRoot|SalamatrixAIBundledAsset',
                   "optional local llama project still packages model assets")
    require(ai, r'Ask is deliberately preview-only',
            "AI Ask action still performs implicit Run/Save/Export actions")
    require(ai, r'No executable automation was generated',
            "AI preview does not explain unsupported requests")
    require(ai, r'LastRuntimeId.*?RunAssistantScript\(runtimeId',
            "AI dialog does not retain the generated response runtime for explicit Run")
    for symbol in (
        "EscapeAssistantContext",
        "LoadAssistantString",
        "BuildAssistantPanelContext",
        "AssistantTemporaryScript",
        "CreateAssistantTemporaryScript",
        "AssistantUtf8ToWide",
        "GetAssistantRuntimeExtension",
        "MakeAssistantExtensionId",
        "SaveAssistantExtensionPackage",
        "SaveAssistantScript",
        "RunAssistantScript",
        "AskForRefinement",
    ):
        require(ai, rf"\b{re.escape(symbol)}\b", f"SalamatrixAI migration is missing {symbol}")
    require(ai, r"g_sides\s*=\s*static_cast<Salamatrix::Sides::ISidesService.*?Query\(\s*SALAMATRIX_SERVICE_SIDES",
            "AI panel context does not query Salamatrix.Sides")
    require(ai, r"GenerateWithRepair", "AI chat lost the bounded repair/refinement generation path")
    require(ai, r"options\.Modeless\s*=\s*TRUE.*?options\.Resizable\s*=\s*TRUE.*?options\.Taskbar\s*=\s*TRUE",
            "AI chat is not configured as a modeless taskbar-resizable window")
    require(ai, r"SetResizeCallback\(ChatResize.*?SetCloseCallback\(ChatClosed",
            "AI chat does not install modeless resize and lifetime callbacks")
    require(ai, r'providerChoice->AddItem\("auto"\).*?SetSelectedIndex\(configuredIndex\)',
            "AI chat does not keep auto as the default provider")
    require(ai, r'CONFIG_LAST_PROVIDER.*?g_lastProvider.*?"auto".*?'
                r'LoadConfiguration.*?GetValue\(regKey, CONFIG_LAST_PROVIDER.*?'
                r'SaveConfiguration.*?SetValue\(regKey, CONFIG_LAST_PROVIDER',
            "AI chat does not persist the selected provider")
    require(ai, r'CONFIG_LAST_RUNTIME.*?g_lastRuntime.*?'
                r'LoadConfiguration.*?CONFIG_LAST_RUNTIME.*?'
                r'SaveConfiguration.*?CONFIG_LAST_RUNTIME',
            "AI chat does not persist the selected runtime")
    require(ai, r'ControlId, "provider".*?RememberChoice\(chat->ProviderChoice.*?'
                r'ControlId, "runtime".*?RememberChoice\(chat->RuntimeChoice',
            "AI chat does not remember provider/runtime selection changes")
    require(ai, r'providerStatus \+= "\\r\\n"',
            "AI provider status does not render one provider per line")
    require(ai, r'std::string providerStatus;.*?!provider->IsAvailable\(\).*?'
                r'providerStatus \+= " \(ready\)"',
            "AI provider status still exposes unavailable providers")
    require(ai, r'AddControlEx\(Salamatrix::UI::ControlKindButton, runOptions, runLayout\).*?'
                r'AddControlEx\(Salamatrix::UI::ControlKindButton, exportOptions, exportLayout\)',
            "AI Run button text can be invalidated by the later Export button allocation")
    require_absent(ai, r'Provider \(auto selects the best available\)',
                   "AI provider label still contains explanatory auto-selection text")
    require(ai, r"static ChatContext\* g_chat",
            "AI chat does not retain modeless window lifetime state")
    require(ui_contract, r"virtual BOOL WINAPI SetResizeCallback.*?virtual BOOL WINAPI SetCloseCallback",
            "UI dialog contract does not expose modeless lifecycle callbacks")
    require(ui_contract, r"virtual BOOL WINAPI SetBounds\(",
            "UI control contract does not expose resizeable bounds")
    require(ui_contract, r"ControlKindSplitter\s*=\s*11",
            "UI control contract does not expose draggable splitters")
    require(ui_implementation, r"GetNativeDialogHost\(\).*?AttachStaticText.*?"
                r"AttachHyperLink.*?AttachProgressBar.*?AttachToolbarHeader",
            "NativeDialog does not route Salamatrix-specific controls through the SDK host boundary")
    require(ui_controls, r"AttachNativeStaticText.*?AttachNativeHyperLink.*?"
                r"AttachNativeProgressBar.*?AttachNativeColorArrowButton.*?"
                r"AttachNativeToolbarHeader",
            "shared SDK control implementations are incomplete")
    for project, consumer in ((salamatrix_project, "Salamatrix.SPL"),
                              (studio_host_project, "Studio preview host")):
        require(project, r"salamatrix_ui\.cpp.*?salamatrix_ui_controls\.cpp",
                f"{consumer} does not compile the shared NativeDialog and control sources")
    require(studio_host_project,
            r"<RuntimeLibrary>MultiThreaded</RuntimeLibrary>",
            "Studio preview host does not statically link the release C/C++ runtime")
    require(studio_host_build,
            r"dumpbin\.exe.*?forbiddenRuntime.*?api-ms-win-crt-.*?forbiddenImports",
            "Studio preview host build does not reject dynamic MSVC/UCRT imports")
    require_absent(studio_host, r"CreateWindowExW\(.*?PreviewProc",
                   "Studio preview host still contains its old independent Win32 renderer")
    studio_version = studio_package.get("version", "0.0.0")
    try:
        studio_version_parts = tuple(int(part) for part in studio_version.split("."))
    except (AttributeError, ValueError):
        studio_version_parts = ()
    if studio_version_parts < (0, 1, 1):
        raise AssertionError("Salamatrix Studio VSIX version is older than 0.1.1")
    if studio_package_lock.get("version") != studio_version or \
            studio_package_lock.get("packages", {}).get("", {}).get(
                "version") != studio_version:
        raise AssertionError("Salamatrix Studio package versions are inconsistent")
    studio_commands = {
        item.get("command") for item in
        studio_package.get("contributes", {}).get("commands", [])
    }
    for command in ("salamatrixStudio.createExtension",
                    "salamatrixStudio.addExistingExtensionFolder"):
        if command not in studio_commands:
            raise AssertionError(f"Salamatrix Studio does not contribute {command}")
    require(studio_extension,
            r"createExtensionProject\(\).*?findScaffoldConflicts.*?"
            r"createDirectory.*?writeFile",
            "Studio new-extension workflow does not preflight before writing")
    for section in ("Overview", "Menu Builder", "Dialogs", "Source Files"):
        if f"'{section}'" not in studio_explorer:
            raise AssertionError(
                f"Studio project explorer does not expose section {section}")
    require(studio_manifest_editor,
            r"enableGeneratedActions.*?integrateMenuDispatch.*?writeGeneratedActions",
            "Studio does not keep generated menu actions behind explicit migration")
    require(studio_menu_model,
            r"synchronizeMenuDocument.*?\.\.\.document.*?existing\.get\(handler\)",
            "Studio menu model does not preserve unknown project/action fields")
    for runtime in ("PowerShell", "Python.CPython", "JavaScript.Node",
                    "PHP.CLI", "Lua", "Automation.JScript"):
        if runtime not in studio_scaffold:
            raise AssertionError(
                f"Studio extension scaffolder omits runtime {runtime}")
    require(populate_build_dir,
            r"Release_x64.*?Microsoft\.VC143\.CRT.*?vcruntime140_1\.dll",
            "Release x64 populate does not copy vcruntime140_1.dll")
    require(inno_setup_x64,
            r'Source: "\{#PayloadDir\}\\vcruntime140_1\.dll"; '
            r'DestDir: "\{app\}"; Flags: ignoreversion',
            "Inno Setup x64 installer does not package vcruntime140_1.dll")
    require(inno_setup_x64,
            r'Source: "\{#PayloadDir\}\\uacbroker\.exe"; '
            r'DestDir: "\{app\}"; Flags: ignoreversion',
            "Inno Setup x64 installer does not package uacbroker.exe")
    require(uacbroker_project,
            r"<OutDir>\$\(UacOutputRoot\)salamander\\\$\(Configuration\)_"
            r"\$\(SalamanderPlatform\)\\</OutDir>.*?"
            r"<IntDir>\$\(UacOutputRoot\)uac\\\$\(Configuration\)_"
            r"\$\(Platform\)\\uacbroker\\</IntDir>",
            "uacbroker.exe is not written beside salamand.exe")
    require(codesign,
            r"'vcruntime140_1\.dll'",
            "Microsoft vcruntime140_1.dll is not excluded from product signing")
    require(salamatrix_ui, r"SplitterSubclassProc.*?IDC_SIZENS.*?"
                r"WM_SALAMATRIX_SPLITTER_MOVED.*?NotifyChanged",
            "native splitters do not report drag movement")
    require(ai, r'"history-splitter".*?"console-splitter".*?'
                r'HistoryPaneHeight.*?ConsolePaneHeight',
            "AI chat does not provide independently resizable text panes")
    require(salamatrix_ui, r'GetClientRect\(window, &clientRect\).*?'
                r'SendMessage\(window, WM_SIZE.*?ShowWindow\(window, SW_SHOWNORMAL\)',
            "modeless dialogs are shown before their first responsive layout pass")
    require(salamatrix_ui, r'ControlKindComboBox.*?SelectedIndex.*?CB_SETCURSEL',
            "preselected combo-box values are not restored during native dialog creation")
    require(ai_contract, r"Specific validation error:.*validation\.Message",
            "AI repair loop does not pass the concrete contract validation error back to the model")
    require(ai_contract, r"script must contain executable source code, not a placeholder",
            "AI validation accepts placeholder scripts")
    require(ai, r"CopyTextToClipboard", "AI generated script is no longer copied for review")
    require(ai, r"PostPluginMenuChanged", "AI package export does not refresh the existing menu/discovery surface")
    require(ai, r"RefreshExtensions", "AI package export does not request manifest discovery refresh")
    require(ai, r"RuntimeExecutionFlagOneShotWorker", "AI runtime execution fallback is missing")
    require(ai_rc2, r"IDS_AI_REFINE_PROMPT.*?What should be changed", "AI refinement prompt localization is missing")
    require_absent(ai, r"\.\./automation/extensionmanifest\.h", "AI directly depends on Automation's internal manifest parser")
    require(ai, r"result\.Interface == expected", "AI Release does not compare service pointer identity")
    for global_name in ("g_ai", "g_ui", "g_runtime", "g_runner"):
        require(ai, rf"{re.escape(global_name)}\s*=\s*NULL", f"AI Release does not clear {global_name}")
    require_absent(automation_header, r"\bCmdAskAssistant\b",
                   "Automation enum still contains CmdAskAssistant")
    require_absent(automation, r"\bCmdAskAssistant\b",
                   "Automation command dispatch still contains CmdAskAssistant")
    require(automation_entry, r"SetFlagLoadOnSalamanderStart\(TRUE\)",
            "Automation legacy runtime provider is not loaded on startup")
    require_absent(automation, r"IDS_ASKASSISTANT",
                   "Automation menu still references IDS_ASKASSISTANT")
    require_absent(automation, r"AddMenuItem\([^\n]*IDS_ASKASSISTANT",
                   "Automation BuildMenu still adds Ask AI menu item")
    require(automation, r"AppendFocusedItemName",
            "AppendFocusedItemName was removed")
    require_absent(
        automation,
        r"EscapeAssistantContext|LoadAssistantString|BuildAssistantPanelContext|SaveAssistantScript|AssistantTemporaryScript|AssistantWin32Path|WriteAssistantUtf8File|CreateAssistantTemporaryScript|GetAssistantRuntimeExtension|MakeAssistantExtensionId|AssistantUtf8ToWide|SaveAssistantExtensionPackage|RunAssistantScript",
        "Automation still contains removed AI assistant helpers")

    for name, runtime, registration_var in (
        ("JavaScript", javascriptruntime, "JavaScriptRegistration"),
        ("Python", pythonruntime, "PythonRegistration"),
        ("PowerShell", powershellruntime, "PowerShellRegistration"),
        ("PHP", phpruntime, "PHPRegistration"),
        ("Lua", luaruntime, "LuaRegistration"),
    ):
        require(runtime, r"SetPluginHomePageURL\(\"https://samandarin\.net/\"\)", f"{name} runtime homepage URL is not set")
        require(runtime, r"static void UnregisterRuntimeProvider\(",
                f"{name} runtime release guard helper is missing")
        require(runtime, r"SalamanderGeneral->QueryService\(&query, &serviceResult\)",
                f"{name} runtime release guard does not query SALAMATRIX_SERVICE_RUNTIME")
        require(runtime, r"runtimeService\s*!=\s*registration\.GetService\(\)",
                f"{name} runtime release guard does not compare against registration.GetService()")
        require(runtime, r"registration = Salamatrix::Runtime::RuntimeProviderRegistration\(\)",
                f"{name} runtime release guard does not clear local registration state")
        require(runtime, rf"UnregisterRuntimeProvider\(\s*{re.escape(registration_var)}\s*\)",
                f"{name} runtime Release does not call safe registration unregister")
        require(runtime,
                r"FUNCTION_AUTOMATIONFRAMEWORK\s*\|\s*FUNCTION_CONFIGURATION\s*\|\s*FUNCTION_LOADSAVECONFIGURATION",
                f"{name} runtime does not expose Plugin Manager configuration")
        require(runtime,
                r"RuntimeConfiguration::ShowDialog.*?InvalidateExecutablePath",
                f"{name} runtime configuration does not refresh executable resolution")
        require(runtime,
                r"RuntimeConfiguration::Load.*?RuntimeConfiguration::Save",
                f"{name} runtime does not persist custom executable settings")
        require(runtime,
                r"RuntimeSettings\.UseCustomExecutable.*?CustomExecutablePath.*?return;.*?GetEnvironmentString",
                f"{name} runtime does not prefer the configured executable")

    for name, runtime_resource in (
        ("JavaScript", javascriptruntime_rc),
        ("Python", pythonruntime_rc),
        ("PowerShell", powershellruntime_rc),
        ("PHP", phpruntime_rc),
        ("Lua", luaruntime_rc),
    ):
        require_absent(runtime_resource, r"sal_r\.ico", f"{name} runtime must use the default Plugin Manager icon")
        for resource_id in (
            "IDS_RUNTIME_CONFIG_TITLE",
            "IDS_RUNTIME_EXECUTABLE_IN_USE",
            "IDS_RUNTIME_USE_CUSTOM",
            "IDS_RUNTIME_CUSTOM_EXECUTABLE",
            "IDS_RUNTIME_FILE_FILTER",
            "IDS_RUNTIME_OK",
            "IDS_RUNTIME_CANCEL",
        ):
            require(runtime_resource, resource_id,
                    f"{name} runtime configuration text is not localizable: {resource_id}")
    require(runtime_configuration,
            r"options\.Width\s*=\s*420.*?options\.Height\s*=\s*146",
            "runtime configuration dialog is no longer compact")
    require(runtime_configuration,
            r"ControlKindTextBox.*?ControlKindCheckBox.*?ControlKindFilePicker.*?IDOK.*?IDCANCEL",
            "runtime configuration dialog controls are incomplete")
    require(runtime_configuration,
            r'"UseCustomExecutable".*?"CustomExecutablePath"',
            "runtime executable selection is not persisted")
    require(runtime_configuration + pythonruntime,
            r'ExecutableValidator executableValidator = NULL.*?'
            r'!executableValidator\(selectedWide\).*?'
            r'RuntimeConfiguration::ShowDialog\(.*?'
            r'PythonExecutableDiscovery::IsUsablePythonInterpreter',
            "Python custom executable does not use provider-specific validation")
    require(python_discovery,
            r'PythonProbeTimeoutMs\s*=\s*3000.*?'
            r' -I -S -c .*?sys\.version_info\.major == 3.*?'
            r'CREATE_NO_WINDOW.*?WaitForSingleObject\(.*?'
            r'PythonProbeTimeoutMs.*?TerminateProcess',
            "Python discovery does not safely probe Python 3 with a bounded hidden process")
    require(pythonruntime + python_discovery,
            r'UseCustomExecutable.*?IsUsablePythonInterpreter.*?'
            r'GetEnvironmentString\(m_pszEnvironmentVariable.*?'
            r'FindUsableExecutable.*?m_pszCandidateOne.*?m_pszCandidateTwo.*?'
            r'FindUsableExecutableInPath',
            "Python discovery does not validate custom, environment, and all PATH candidates")
    require(pythonruntime_rc,
            r'IDS_RUNTIME_CUSTOM_INVALID\s+"[^"]*Python 3 interpreter',
            "Python invalid custom executable message is not specific or localizable")
    require(runtime_configuration,
            r'SALAMATRIX_UI_VERSION_1_2.*?'
            r'if \(strcmp\(event->ControlId, "use-custom"\) == 0\).*?'
            r'CustomPath->SetEnabled\(event->Checked\).*?'
            r'customPath->SetEnabled\(candidateUseCustom \? TRUE : FALSE\)',
            "runtime custom executable picker does not follow its checkbox")
    require(ui_contract + salamatrix_ui,
            r'SALAMATRIX_UI_VERSION_1_2.*?'
            r'virtual BOOL WINAPI SetEnabled\(BOOL enabled\).*?'
            r'EnableWindow\(WindowHandle, enabled\).*?'
            r'EnableWindow\(BrowseWindowHandle, enabled\)',
            "Salamatrix file picker cannot disable both the path and browse button")
    require(salamatrix_runtime,
            r'GetVersion\(\) const.*?SALAMATRIX_UI_VERSION_1_4.*?'
            r'RegisterServiceOwned\(SALAMATRIX_SERVICE_UI, SALAMATRIX_UI_VERSION_1_4',
            "Salamatrix does not publish the controls-showcase UI contract version")
    for name, runtime in zip(
        ("Python", "PowerShell", "JavaScript", "PHP", "Lua"), runtime_provider_sources):
        require(runtime, r"SetFlagLoadOnSalamanderStart\(TRUE\)",
                f"{name} runtime provider is not loaded on Salamander startup")
        require(runtime, r'InvocationJson.*?(?:invocation-json|InvocationJson)',
                f"{name} runtime provider does not propagate invocation JSON")
    require(luaruntime, r'"Lua".*?"lua".*?"\.lua".*?SALAMATRIX_LUA',
            "Lua runtime descriptor or interpreter override is missing")
    require(luaruntime, r'salamatrix_worker\.lua',
            "Lua runtime does not resolve its worker bootstrap")
    require(luaruntime, r'runtime\\\\lua\.exe',
            "Lua runtime does not prefer its bundled interpreter")
    require(lua_worker, r'send_frame\("hello",\s*0,\s*\{protocol\s*=\s*1,\s*runtime\s*=\s*"lua"\}\)',
            "Lua worker does not perform the SMX1 hello handshake")
    require(lua_worker, r'salamander\.commands\.register.*?salamander\.storage\.set.*?salamander\.ui\.dialog\.create',
            "Lua worker does not expose the shared command/storage/dialog facade")
    runtime_workers = {
        "JavaScript": javascript_worker,
        "Python": python_worker,
        "PowerShell": powershell_worker,
        "PHP": php_worker,
        "Lua": lua_worker,
    }
    for name, worker in runtime_workers.items():
        require(worker, r'salamander\.host\.language',
                f"{name} worker does not expose host language")
        require(worker, r'salamander\.host\.appearance',
                f"{name} worker does not expose host appearance")
        require(worker, r'salamander\.ui\.messageBox.*?buttons.*?icon',
                f"{name} worker does not expose message-box buttons and icon")
        require(worker, r'salamander\.ui\.controls',
                f"{name} worker does not expose the framework controls showcase")
        require(worker, r'invocation',
                f"{name} worker does not expose role invocation context")
        require(worker, r'salamander\.fileSystem\.addItem',
                f"{name} worker does not expose flat file-system item publication")
        require(worker, r'salamander\.fileSystem\.addItems.*?addedCount',
                f"{name} worker does not expose batch file-system publication")
        require(worker, r'salamander\.fileSystem\.updateItems',
                f"{name} worker does not update file-system rows by id")
        require(worker, r'salamander\.fileSystem\.removeItems',
                f"{name} worker does not remove file-system rows by id")
    require(manifest,
            r'SchemaVersion != 1 && SchemaVersion != 2.*?viewers.*?fileSystems.*?File-system actions',
            "manifest schema 2 does not validate Viewer and flat FS contributions")
    require(salamatrix + packages,
            r'FUNCTION_VIEWER.*?FUNCTION_FILESYSTEM.*?RegisterViewerMasks.*?GetFileSystemExtension',
            "Salamatrix does not publish native Viewer and FS roles")
    require(
        plugins_header + plugins1 + dialogs + viewer_configuration + packages,
        r'ViewerLabels.*?AddViewerWithLabel.*?ViewerLabels.*?'
        r'CB_SETITEMDATA.*?CB_GETITEMDATA.*?VIEWERS_LABEL_REG',
        "registered extension Viewers are not separate persistent configuration choices")
    require(
        base_contract,
        r'SetIconListForGUI\(CGUIIconListAbstract\* iconList\) = 0;.*?'
        r'AddViewerWithLabel\(const char\* masks, BOOL force,.*?\n};',
        "labeled Viewer registration is not append-only in the public connect ABI")
    require(
        general_contract,
        r'CSalamanderPluginViewerData.*?'
        r'SALAMANDER_PLUGIN_VIEWER_SELECTION_MAGIC.*?'
        r'CSalamanderPluginViewerSelectionData.*?ViewerLabel',
        "selected plug-in Viewer identity has no versioned viewer-data contract")
    require(
        fileswn5 + plugins_header + plugins1,
        r'plugin->ViewFile\(.*?viewer->ViewerLabel.*?'
        r'const char\* viewerLabel = NULL.*?'
        r'CSalamanderPluginViewerSelectionData selectionData.*?'
        r'SelectionMagic = SALAMANDER_PLUGIN_VIEWER_SELECTION_MAGIC.*?'
        r'PluginIfaceForViewer\.ViewFile\(.*?viewerData',
        "Alt+F3 does not carry the selected named Viewer to the plug-in")
    require(
        packages,
        r'viewerData->Size >= sizeof\(CSalamanderPluginViewerSelectionData\).*?'
        r'SelectionMagic ==.*?SALAMANDER_PLUGIN_VIEWER_SELECTION_MAGIC.*?'
        r'RunViewer\(name, invocation\.c_str\(\), viewerLabel\).*?'
        r'if \(viewerLabel != NULL && viewerLabel\[0\] != 0\).*?'
        r'_stricmp\(label\.c_str\(\), viewerLabel\) == 0.*?'
        r'viewer\.Handler\.c_str\(\)',
        "selected named Viewer is still re-matched only by the file mask")
    require(
        packages,
        r'RegisteredViewers.*?AddViewerWithLabel\(group\.c_str\(\), FALSE.*?'
        r'firstRegistration.*?AddViewerWithLabel\(group\.c_str\(\), TRUE',
        "new extension Viewer masks are not registered once while preserving user removals")
    require(
        extensions_contract + salamatrix_runtime,
        r'SALAMATRIX_EXTENSIONS_VERSION_1_5.*?'
        r'ExtensionFlagMenuExtension.*?ExtensionFlagViewer.*?'
        r'ExtensionFlagFileSystem.*?ExtensionFlagConfiguration.*?'
        r'return SALAMATRIX_EXTENSIONS_VERSION_1_6.*?'
        r'virtual BOOL WINAPI SortManagedExtensions\(\).*?'
        r'ExtensionManagementSortByName.*?'
        r'RegisterServiceOwned\(SALAMATRIX_SERVICE_EXTENSIONS,\s*'
        r'SALAMATRIX_EXTENSIONS_VERSION_1_6',
        "Extensions 1.6 does not append alphabetical ordering after the 1.5 contract")
    require(
        packages,
        r'!manifest\.Commands\.empty\(\).*?ExtensionFlagMenuExtension.*?'
        r'!manifest\.Viewers\.empty\(\).*?ExtensionFlagViewer.*?'
        r'!manifest\.FileSystems\.empty\(\).*?ExtensionFlagFileSystem',
        "manifest contribution flags are not derived during package discovery")
    require(
        packages,
        r'SecurityDeclared.*?descriptor\.NetworkAccess.*?descriptor\.Elevation',
        "package discovery does not copy manifest security disclosure")
    require(
        packages,
        r'void PackageManager::RefreshContributionFlags\(Package\* package\).*?'
        r'ExtensionFlagMenuExtension.*?RegisterExtension.*?'
        r'commands\.register.*?RefreshContributionFlags\(package\).*?'
        r'commands\.unregister.*?RefreshContributionFlags\(package\)',
        "dynamic command registration does not refresh Menu Extension metadata")
    require(
        automation_scriptlist,
        r'!pScript->m_salamatrixManifestCommands\.empty\(\).*?'
        r'ExtensionFlagMenuExtension',
        "Automation compatibility registration omits its menu contribution")
    require(
        dialogs,
        r'ExtensionFlagViewer.*?IDS_PLUGINFUNCFILEVIEWER.*?'
        r'ExtensionFlagMenuExtension.*?IDS_PLUGINFUNCMENUEXTENSION.*?'
        r'ExtensionFlagFileSystem.*?IDS_PLUGINFUNCFILESYSTEM.*?'
        r'IDC_PLUGINFUNCTIONS.*?extensionFunctions',
        "Plugin Manager does not render extension contributions in Functions")
    require(
        dialogs,
        r"else if \(extension != NULL\).*?"
        r"IDS_PLUGIN_PACKAGE_ID_LABEL.*?"
        r"ShowPluginOnlyDetailRows\(FALSE\).*?"
        r"HomePageUrl.*?"
        r"PluginSecurityFormatForExtension.*?"
        r"Descriptor\.NetworkAccess",
        "Plugin Manager does not show Package ID, Web, and declared security for extensions")
    require(
        dialogs,
        r"void CPluginsDlg::ShowPluginOnlyDetailRows\(BOOL show\).*?"
        r"IDC_PLUGINFSNAME.*?IDC_PLUGINTHUMBNAILS.*?"
        r"SW_SHOW : SW_HIDE",
        "Plugin Manager does not hide FS Name and Thumbnails for extensions")
    viewer_registration = re.search(
        r'void PackageManager::RegisterViewerMasks\(.*?'
        r'(?=\nvoid PackageManager::SetRefreshDeferred)',
        packages, re.MULTILINE | re.DOTALL)
    if viewer_registration is None:
        raise AssertionError("Viewer registration implementation is missing")
    require_absent(
        viewer_registration.group(0), r'RuntimeUsable',
        "Viewer registration still depends on runtime-provider startup order")
    require(
        viewer_registration.group(0), r'ExtensionFlagDisabled',
        "Viewer registration does not exclude disabled extensions")
    require(packages, r'FileSystemListing.*?salamander\.fileSystem\.addItem.*?4096',
            "flat FS dispatcher does not bound runtime-provided items")
    require(
        packages,
        r'salamander\.fileSystem\.addItems.*?FindRawMember.*?items.*?'
        r'originalCount.*?PendingFileSystemItems\.resize\(originalCount\)',
        "batch FS publication is not parsed and rolled back atomically")
    require(
        packages,
        r'backgroundFileSystemItem.*?salamander\.fileSystem\.addItem.*?'
        r'FileSystemListing.*?!backgroundFileSystemItem',
        "FS items are still synchronously dispatched through the UI thread")
    require(
        packages,
        r'publishes each accepted batch.*?CacheReady = TRUE.*?'
        r'PostPanelRefresh\(TRUE\)',
        "file-system listings do not show accepted batches before the handler returns")
    require(
        packages,
        r'InterlockedExchange\(&package->Stopping,\s*TRUE\).*?'
        r'WaitForThreadWithSentMessageDispatch.*?'
        r'package->Session->Release\(\)',
        "package shutdown can release a runtime session before its pump thread exits")
    require_absent(
        packages,
        r'WaitForSingleObject\(package->PumpThread,\s*5000\)',
        "package shutdown still frees a live pump thread after a timed wait")
    require(
        automation_scriptlist,
        r'InterlockedExchange\(&m_lRuntimeStopping,\s*TRUE\).*?'
        r'WaitForThreadWithSentMessageDispatch.*?'
        r'm_pRuntimeSession->Release\(\)',
        "Automation shutdown can release a runtime session before its pump thread exits")
    require_absent(
        automation_scriptlist,
        r'(?:WaitForSingleObject\(m_hRuntimePumpThread,\s*5000\)|'
        r'TerminateThread\(m_hRuntimePumpThread)',
        "Automation still times out or terminates a live runtime pump thread")
    require(packages, r'FS_SERVICE_CONTEXTMENU.*?ContextMenu\(',
            "flat FS does not expose native actions")
    require(
        packages,
        r'DupStr\("\.\."\).*?FS_SERVICE_GETNEXTDIRLINEHOTPATH.*?'
        r'FS_SERVICE_GETPATHFORMAINWNDTITLE.*?GetNextDirectoryLineHotPath.*?'
        r'GetPathForMainWindowTitle',
        "flat FS does not expose up-directory, breadcrumb and title path services")
    require(
        packages,
        r'if \(isDir == 2\).*?GetParentPath\(\).*?ChangePanelPathToPluginFS\(.*?'
        r'SalamatrixFileSystemItemData\* data',
        "hierarchical FS does not navigate the native up-directory item to its parent")
    require(ui_contract + salamatrix_ui + salamatrix_runtime + packages,
            r'SALAMATRIX_UI_VERSION_1_4.*?'
            r'ShowControlsShowcase.*?ShowNativeControlsShowcase.*?'
            r'salamander\.ui\.controls.*?ShowControlsShowcase',
            "controls showcase is not owned and dispatched by Salamatrix Framework")
    require(ui_contract + salamatrix_ui,
            r'ControlKindStaticText.*?ControlKindHyperLink.*?'
            r'ControlKindProgressBar.*?ControlKindArrowButton.*?'
            r'ControlKindTextArrowButton.*?ControlKindColorArrowButton.*?'
            r'ControlKindToolbarHeader.*?AttachStaticText.*?AttachHyperLink.*?'
            r'AttachProgressBar.*?ChangeToArrowButton.*?AttachButton.*?'
            r'AttachColorArrowButton.*?AttachToolbarHeader',
            "Salamatrix UI does not expose every host control demonstrated by DemoPlug")
    require(ui_implementation, r'ControlKindColorArrowButton.*?ChooseColorW',
            "ColorArrowButton must open the Windows color picker")
    require(ui_contract, r'GetColor\(COLORREF\*',
            "IControl must expose GetColor for ColorArrowButton swatches")
    require(salamatrix_ui,
            r'options\.Width = 463.*?options\.Height = 236.*?'
            r'"CGUIStaticTextAbstract", 6, 4, 254, 108.*?'
            r'"CGUIProgressBarAbstract", 6, 118, 254, 66.*?'
            r'"CGUIHyperLinkAbstract", 269, 4, 185, 48.*?'
            r'"close", "Close", 403, 213, 50, 14',
            "Salamatrix controls showcase no longer matches DemoPlug geometry")
    require(salamatrix_ui,
            r'host->PrepareTheme.*?ApplyNativeDialogDarkMode.*?'
            r'AttachStaticText.*?AttachHyperLink.*?AttachProgressBar.*?'
            r'ApplyNativeDialogDarkMode\(hwnd\)',
            "host controls are not re-themed after attachment for dark mode")
    require(php_worker,
            r'function call\(\$method, \$arguments = array\(\)\).*?'
            r"salamander\.ui\.controls', array\(\)",
            "PHP no-argument controls call still violates the worker call signature")
    require(javascript_worker,
            r'salamander\.ui\.inputBox.*?\{\s*prompt,\s*title,\s*initial\s*\}',
            "JavaScript worker does not use the shared input-box payload")
    require_absent(javascript_worker, r'initialValue',
                   "JavaScript worker still uses the obsolete input-box field")
    for wire_method in ("column", "selection", "validation", "clearItems"):
        require(javascript_worker,
                rf'salamander\.ui\.dialog\.{wire_method}',
                f"JavaScript worker does not use dialog.{wire_method}")
    for obsolete_method in ("addColumn", "setSelectedIndex", "setValidation"):
        require_absent(
            javascript_worker,
            rf'salamander\.ui\.dialog\.{obsolete_method}',
            f"JavaScript worker still uses unsupported dialog.{obsolete_method}")
    require(javascript_worker,
            r'kind\s*===\s*"filepicker".*?payload\.filter.*?payload\.save',
            "JavaScript file-picker control drops filter or save options")
    operation_progress_facades = (
        (javascript_worker,
         r'constructor\(title = "Salamatrix", showStatus = true\).*?'
         r'showStatus: this\.showStatus.*?'
         r'operationProgress: async \(title = "Salamatrix", showStatus = true\)'),
        (python_worker,
         r'def operation_progress\(self, title: str = "Salamatrix",.*?'
         r'show_status: bool = True\).*?showStatus=bool\(show_status\)'),
        (powershell_worker,
         r'param\(\[string\]\$Title = \'Salamatrix\', '
         r'\[bool\]\$ShowStatus = \$true\).*?showStatus = \$ShowStatus'),
        (php_worker,
         r'function operationProgress\(\$title = \'Salamatrix\', '
         r'\$showStatus = true\).*?\'showStatus\' => \(bool\)\$showStatus'),
        (lua_worker,
         r'function ui\.operation_progress\(title, show_status\).*?'
         r'showStatus = show_status ~= false'),
    )
    for worker_source, pattern in operation_progress_facades:
        require(worker_source, pattern,
                "operation-progress showStatus default is not in parity across all runtimes")
    require(lua_demo,
            r'Salamander\.ui\.notify.*?Salamander\.ui\.operation_progress.*?progress\.update.*?progress\.is_cancelled.*?progress\.close.*?Salamander\.storage\.set\("lastRun",\s*"Lua"\)',
            "Lua demo does not exercise the shared notify/progress/storage flow")
    if "ui.dialogs" not in lua_demo_manifest.get("capabilities", []):
        raise AssertionError(
            "Lua demo manifest does not declare the canonical UI capability")
    manifest_paths = list((ROOT / "src/extensions").rglob("extension.json"))
    manifest_paths.extend((ROOT / "src/tools/salamatrix-studio/examples").rglob(
        "extension.json"))
    manifest_paths.extend((ROOT / "src/plugins/automation/sample-scripts").rglob(
        "extension.json"))
    for manifest_path in manifest_paths:
        package_manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
        if package_manifest.get("schema") not in {1, 2} or \
                "schemaVersion" in package_manifest:
            raise AssertionError(
                f"extension demo does not use canonical schema: {manifest_path}")
        aliases = {"ui.notify", "ui.progress"}.intersection(
            package_manifest.get("capabilities", []))
        if aliases:
            raise AssertionError(
                f"extension demo uses non-canonical capabilities {aliases}: "
                f"{manifest_path}")
        for command in package_manifest.get("commands", []):
            if command.get("menu", "plugin") not in {
                    "plugin", "context", "both", "none"}:
                raise AssertionError(
                    f"extension demo uses an invalid menu placement: "
                    f"{manifest_path}")
        relative = manifest_path.as_posix()
        if "/src/extensions/" in relative or relative.endswith("/src/extensions/" + manifest_path.name):
            if package_manifest.get("web") != "https://samandarin.net/":
                raise AssertionError(
                    f"first-party extension is missing Plugin Manager web URL: "
                    f"{manifest_path}")
            security = package_manifest.get("security")
            if not isinstance(security, dict) or \
                    security.get("networkAccess") not in {"yes", "no", "possible"} or \
                    security.get("externalProcesses") not in {"yes", "no", "possible"} or \
                    security.get("scriptExecution") not in {"yes", "no", "possible"} or \
                    security.get("activeWebContent") not in {"yes", "no", "possible"} or \
                    security.get("elevation") not in {"never", "install"}:
                raise AssertionError(
                    f"first-party extension is missing Plugin Manager security disclosure: "
                    f"{manifest_path}")
    demo_roles = {
        "Node": (javascript_demo_manifest, javascript_demo),
        "Python": (python_demo_manifest, python_demo),
        "PowerShell": (powershell_demo_manifest, powershell_demo),
        "PHP": (php_demo_manifest, php_demo),
        "Lua": (lua_demo_manifest, lua_demo),
    }
    demo_versions = {
        "Node": "1.4.2",
        "Python": "1.4.2",
        "PowerShell": "1.4.2",
        "PHP": "1.4.2",
        "Lua": "1.4.2",
    }
    demo_progress_calls = {
        "Node": r'Salamander\.ui\.operationProgress\([\s\S]*?false',
        "Python": r'Salamander\.ui\.operation_progress\([\s\S]*?show_status=False',
        "PowerShell": r'Salamander\.ui\.OperationProgress\([\s\S]*?\$false\)',
        "PHP": r'Salamander->ui->operationProgress\([\s\S]*?, false\)',
        "Lua": r'Salamander\.ui\.operation_progress\([\s\S]*?, false\)',
    }
    viewer_patterns = set()
    for runtime_name, (demo_manifest, demo_source) in demo_roles.items():
        viewers = demo_manifest.get("viewers", [])
        file_systems = demo_manifest.get("fileSystems", [])
        if (demo_manifest.get("schema") != 2 or not viewers or
                demo_manifest.get("version") != demo_versions[runtime_name] or
                not viewers[0].get("name") or
                viewers[0].get("handler") != "viewDemo" or
                not file_systems or
                file_systems[0].get("listHandler") != "listDemoMachines"):
            raise AssertionError(
                f"{runtime_name} demo does not declare named schema-2 Viewer/FS roles")
        if "ui.dialogs" not in demo_manifest.get("capabilities", []):
            raise AssertionError(
                f"{runtime_name} demo manifest lacks the native UI capability")
        require(demo_source, demo_progress_calls[runtime_name],
                f"{runtime_name} demo does not exercise showStatus=false")
        viewer_patterns.update(viewers[0].get("patterns", []))
        for handler in ("viewDemo", "listDemoMachines",
                        "inspectDemoMachine", "toggleDemoMachine"):
            if handler not in demo_source:
                raise AssertionError(
                    f"{runtime_name} demo does not implement {handler}")
    if len(viewer_patterns) != len(demo_roles):
        raise AssertionError("demo Viewer masks must be distinct across runtimes")
    for runtime_name, demo_source, obsolete_default in (
        ("Node", javascript_demo, r'storage\.get\(key, false\)'),
        ("Python", python_demo, r'storage\.get\(key, False\)'),
        ("PowerShell", powershell_demo, r'storage\.Get\(\$key, \$false\)'),
        ("PHP", php_demo, r'storage->get\(\$key, false\)'),
        ("Lua", lua_demo, r'storage\.get\(key, false\)'),
    ):
        require_absent(
            demo_source, obsolete_default,
            f"{runtime_name} FS toggle ignores the item's initial running state")
    require(setup, r"extension-runtimes\\luaruntime\\luaruntime\.spl.*?IsPluginSelected\('luaruntime'\)",
            "x64 installer does not package LuaRuntime.SPL")
    require(setup, r"extension-runtimes\\luaruntime\\runtime\\salamatrix_worker\.lua.*?IsPluginSelected\('luaruntime'\)",
            "x64 installer does not package the Lua worker")
    for bundled_asset in ("lua.exe", "lua.dll", "LICENSE-LUA.txt"):
        require(setup,
                rf"extension-runtimes\\luaruntime\\runtime\\{re.escape(bundled_asset)}.*?IsPluginSelected\('luaruntime'\)",
                f"x64 installer does not package bundled Lua asset {bundled_asset}")
    require(setup, r"AddPluginDependency\('luaruntime',\s*'salamatrix'\)",
            "x64 installer does not select Salamatrix for Lua Runtime")
    require(
        lua_runtime,
        r'AppendBase64Utf8QuotedArgument.*?'
        r'--invocation-json-base64.*?request->InvocationJson',
        "Lua runtime passes Unicode invocation JSON through narrow Windows argv")
    require(
        lua_worker,
        r'function decode_base64.*?invocation_json_base64.*?decode_json',
        "Lua worker does not restore Base64-protected Unicode invocation JSON")
    require(runtime_package_verifier,
            r"Name\s*=\s*'luaruntime'.*?extension-runtimes\\luaruntime.*?salamatrix_worker\.lua.*?lua\.exe.*?lua\.dll.*?LICENSE-LUA\.txt",
            "runtime package verifier does not validate the Lua provider layout")

    require(salamatrix_props, r"USE_DARKMODELIB=1", "Salamatrix Framework is not built with win32-darkmodelib")
    require(salamatrix, r"ApplyHostDarkModePolicy\(SalamanderGeneral", "Salamatrix host dark-mode policy is not initialized")
    require(salamatrix_runtime, r"DarkModeSetConfiguredColors", "Salamatrix dark-mode scheme colors are not synchronized")
    require(salamatrix_runtime, r"DarkModeMessageBoxW", "Salamatrix runtime message boxes do not use the Unicode dark-mode path")
    require(salamatrix_ui, r"WM_SETTINGCHANGE \|\| message == WM_THEMECHANGED", "Salamatrix dialog theme-change handling is missing")
    require(ui_salamander_host, r"DarkModeRefreshTitleBar\(window\)", "Salamatrix dialog title bar dark-mode refresh is missing")
    require(
        ui_salamander_host,
        r'SalamanderGUI->AttachStaticText.*?'
        r'SalamanderGUI->AttachHyperLink.*?'
        r'SalamanderGUI->AttachProgressBar.*?'
        r'SalamanderGUI->ChangeToArrowButton.*?'
        r'SalamanderGUI->AttachButton.*?'
        r'SalamanderGUI->AttachColorArrowButton.*?'
        r'SalamanderGUI->AttachToolbarHeader',
        "in-process Salamatrix dialogs do not use Salamander's native CGUI controls")
    require_absent(
        ui_salamander_host,
        r'AttachNative(?:StaticText|HyperLink|ProgressBar|Button|ColorArrowButton|ToolbarHeader)',
        "in-process Salamatrix dialogs incorrectly use the standalone preview fallback controls")
    require(
        salamatrix_ui,
        r'control->KeepOpen \|\| control->DialogResult == 0',
        "zero-result action buttons do not remain open for the legacy Automation facade")
    require(
        local_llama,
        r'closeOptions\.Id = "close";.*?'
        r'closeOptions\.DialogResult = IDCANCEL;',
        "Local Llama configuration Close button does not close its modal dialog")
    require(
        packages,
        r'interactiveModalCall.*?salamander\.ui\.dialog\.show.*?'
        r'salamander\.ui\.controls.*?salamander\.ui\.messageBox.*?'
        r'salamander\.ui\.pickFile.*?salamander\.ui\.pickFolder.*?'
        r'interactiveModalCall \? INFINITE : 120000',
        "modal extension UI calls can time out while the user keeps a dialog open")
    require(salamatrix_ui + ui_salamander_host, r"ApplyDarkScrollbarScopes\(BOOL dark\).*?SetDarkScrollbars.*?DarkModeAllowDarkScrollbars\(window\).*?DarkModeDisallowDarkScrollbars\(window\)",
            "Salamatrix dialogs do not scope the host dark scrollbar hook to controls")
    require(salamatrix_ui, r"PostMessage\(hwnd, WM_SALAMATRIX_APPLY_DARK_SCROLLBARS",
            "Salamatrix dialogs apply dark scrollbar scopes during WM_INIT reentrantly")
    require(salamatrix_ui, r'RegisterNativeDialog\(dialog\).*?'
                           r'WM_NCDESTROY.*?UnregisterNativeDialog\(dialog\)',
            "Salamatrix UI provider does not track active native dialog lifetimes")
    require(salamatrix_ui, r'CloseAllNativeDialogs\(\).*?'
                           r'ClosingAllNativeDialogs = TRUE.*?'
                           r'while \(!OpenNotificationWindows\.empty\(\)\).*?'
                           r'DestroyWindow\(window\).*?'
                           r'while \(!OpenNativeDialogs\.empty\(\)\).*?'
                           r'dialog->Close\(\)',
            "Salamatrix UI provider cannot close active windows before DLL unload")
    require(salamatrix_ui, r'RegisterNotificationWindow\(window\)',
            "Salamatrix UI provider does not track notification windows")
    require(salamatrix_ui, r'WM_NCDESTROY.*?UnregisterNotificationWindow\(window\)',
            "Salamatrix UI provider retains destroyed notification windows")
    require(salamatrix, r'CPluginInterface::Release.*?'
                        r'CloseAllNativeDialogs\(\).*?'
                        r'DestroyRuntimeServices\(\)',
            "Salamatrix unloads native dialog procedures before their HWNDs")

    require(packages, r"BOOL RuntimeUsable;", "extension package runtime usability state is missing")
    require(packages, r"plugins.*automation.*scripts", "Automation sample-script extension root is missing")
    require(packages, r"salamander\.ui\.progress\.create", "framework progress host dispatch is missing")
    require(
        packages,
        r'salamander\.ui\.pickFile.*?PickFile\(.*?'
        r'salamander\.ui\.pickFolder.*?PickFolder\(',
        "framework file and folder picker host dispatch is missing")
    require(
        packages + menu_builder,
        r'salamander\.ui\.renderIcon.*?CreateSVGIcon.*?'
        r'Get-BuilderPreviewImage.*?item\.Image',
        "Extension Menu Builder preview does not render command SVG icons")
    require(
        packages,
        r"SalamatrixIconSizeToPixels\(int iconSize\).*?"
        r"case SALICONSIZE_48:\s*return 48;.*?"
        r"GetPluginIcon\([\s\S]*?CreateSVGIcon\(preferred\.c_str\(\), pixels\)",
        "Salamatrix FS SVG icons do not honor SALICONSIZE_48 for thumbnail/tiles views")
    require_absent(
        packages,
        r"CreateSVGIcon\([^;]*iconSize == SALICONSIZE_32 \? 32 : 16\)",
        "Salamatrix FS SVG icons still collapse non-32 sizes to 16px")
    require(packages, r"SALAMATRIX_SERVICE_SCRIPT_RUNNER", "legacy compatibility script runner fallback is missing")
    require(packages, r"RuntimeAdapterFlagCompatibility", "legacy fallback is not limited to compatibility adapters")
    require(
        packages,
        r"\(!registeredRuntime \|\| !availableRuntime\).*?"
        r"Automation\.JScript.*?QueryScriptRunner.*?"
        r"registeredRuntime = true;.*?availableRuntime = true;",
        "Automation.JScript does not remain usable through its ScriptRunner fallback")
    require(packages, r"package->RuntimeUsable = registeredRuntime && availableRuntime",
            "extension package runtime usability is not derived from provider availability")
    require(
        packages,
        r"void PackageManager::Refresh\(\).*?"
        r"UnregisterToolbarButtons\(\);.*?RemovePackages\(\);.*?"
        r"RegisterToolbarButtons\(\);",
        "package refresh does not rebuild Extension Bar registrations cleanly")
    require(
        packages,
        r"void PackageManager::RemovePackages\(\).*?"
        r"removing\.swap\(Packages\).*?"
        r"UnregisterExtension\(package->Id\.c_str\(\), package\).*?"
        r"delete package",
        "extension removal leaves deleted packages reachable from Packages")
    require(packages, r"InvokeOnMainThread\(\s*HostDispatchOnMainThread",
            "extension host calls are not marshaled to Salamander's UI thread")
    host_dispatch = cpp_function(
        packages, "BOOL WINAPI PackageManager::HostDispatch(")
    require(
        host_dispatch,
        r'backgroundStorageAccess\s*=\s*StartsWith\(method,\s*"salamander\.storage\."\).*?'
        r'if \(CurrentMainThreadDispatch == NULL.*?!backgroundFileSystemItem.*?'
        r'!backgroundChecksumHash.*?!backgroundStorageAccess',
        "thread-safe Salamatrix storage RPCs must not block on the UI thread during scans")
    require(
        host_dispatch,
        r'interactiveModalCall\s*=.*?'
        r'method == "salamander\.ui\.operationProgress\.create".*?'
        r'method == "salamander\.ui\.operationProgress\.close".*?'
        r'InvokeOnMainThread\(\s*HostDispatchOnMainThread',
        "operation-progress creation and teardown must stay on Salamander's UI thread")
    require(
        host_dispatch,
        r'!backgroundStorageAccess.*?'
        r'const char\* requiredCapability = RuntimeCapabilityForMethod\(method\);.*?'
        r'ManifestAllowsCapability\(package->Manifest, requiredCapability\)',
        "direct storage dispatch must retain the manifest capability check")
    storage_service = read("src/plugins/salamatrix/salamatrix_storage.h")
    storage_implementation = storage_service[
        storage_service.index("class StorageService"):
    ]
    for signature in (
        "virtual StorageValueType WINAPI GetValueType(",
        "virtual BOOL WINAPI GetString(",
        "virtual BOOL WINAPI GetInteger(",
        "virtual BOOL WINAPI GetBoolean(",
        "virtual BOOL WINAPI SetString(",
        "virtual BOOL WINAPI SetInteger(",
        "virtual BOOL WINAPI SetBoolean(",
        "virtual BOOL WINAPI DeleteValue(",
        "virtual BOOL WINAPI ClearExtension(",
        "virtual int WINAPI GetKeyCount(",
        "virtual BOOL WINAPI GetKeyAt(",
    ):
        require(cpp_scope(storage_implementation, signature),
                r"ScopedLock lock\(&Lock\)",
                f"background storage RPC is not synchronized: {signature}")
    require(
        general_contract,
        r"#define WM_USER_SALAMANDER_MAIN_THREAD \(WM_APP \+ 434\)",
        "provider main-thread dispatch still shares an internal main-window message id")
    consts_contract = read("src/consts.h")
    require(
        consts_contract,
        r"#define WM_USER_SALAMANDER_MAIN_THREAD \(WM_APP \+ 434\)",
        "main-window constants do not reserve the provider dispatch message")
    require_absent(
        consts_contract,
        r"#define WM_USER_EXPLORER_SORT_DONE WM_APP \+ 434\b",
        "Explorer sort completion still collides with provider dispatch")
    mainwnd_impl = read("src/mainwnd3.cpp")
    main_thread_dispatch = re.search(
        r"case WM_USER_SALAMANDER_MAIN_THREAD:(.*?)case WM_CREATE:",
        mainwnd_impl,
        re.DOTALL)
    if main_thread_dispatch is None:
        raise AssertionError("provider main-thread dispatch handler is missing")
    require(
        main_thread_dispatch.group(1),
        r"return call->Callback\(call->Context\) \? 1 : 0;",
        "provider main-thread dispatch does not invoke its synchronous callback")
    require_absent(
        main_thread_dispatch.group(1),
        r"InSendMessage\(\)",
        "synchronous provider dispatch is rejected before its callback")
    require(packages, r"InteractiveParentWindow\(CSalamanderGeneralAbstract\* general\).*?"
            r"GetForegroundWindow\(\).*?GetWindowThreadProcessId",
            "extension UI does not select the active same-process window as its owner")
    require(packages, r"request\.ParentWindow = InteractiveParentWindow\(General\)",
            "extension runtime requests still use only the main message-box parent")
    require(
        native_viewer,
        r"CreateWindowExW\(extendedStyle, className, title\.c_str\(\),[\s\S]*?"
        r"nullptr,\s*nullptr,\s*parameters_->module,\s*this\)",
        "native viewers must be independent top-level windows so users can switch back to Salamander")
    require_absent(
        native_viewer,
        r"GWLP_HWNDPARENT",
        "reused native viewers must not restore owner z-order coupling")
    require(
        native_viewer,
        r"void RestoreOwnerActivation\(\)[\s\S]*?const HWND owner = parameters_->owner;[\s\S]*?"
        r"GetForegroundWindow\(\) == window_[\s\S]*?SetForegroundWindow\(owner\)",
        "closing native viewers do not reactivate the requested owner")
    require(
        native_viewer,
        r"bool Reopen\([\s\S]*?DestroyMenus\(\);\s*parameters_\.swap\(parameters\)",
        "reused native viewers do not update the requested activation owner")
    require(
        packages,
        r'salamander\.sides\.context.*?'
        r'GetSelectedItemCount.*?GetSelectedItem.*?'
        r'GetFocusedItem.*?'
        r'selectedItems.*?focusedItem',
        "process runtimes do not receive the selected and focused panel items")
    require_absent(
        packages,
        r'"selectedItems":\[\],"focusedItem":null',
        "process-runtime panel context still discards selection and focus")
    require(packages, r"MessageHello\).*?CopyResult\(\"\{\\\"ok\\\":true\}\"",
            "extension host does not acknowledge the runtime worker handshake")
    require(packages, r"if \(!package->RuntimeUsable\)\s+continue;.*?BuildMenu",
            "unavailable extension packages are not filtered from the menu")
    require(packages, r"Automation API &Reference\.\.\.",
            "Salamatrix plugin menu does not expose the installed Automation API reference")
    require(packages, r"OpenAutomationApiReference",
            "Salamatrix plugin menu does not open the Automation API reference")
    require(api_docs, r"plugins.*?salamatrix.*?salamatrix-automation-api\.html.*?"
                r"OpenFileInConfiguredViewer",
            "Automation API reference is not resolved from the installed Salamatrix plugin directory")
    require(general_contract, r"SetPanelsDetached.*?"
                r"OpenFileInConfiguredViewer\(HWND parent.*?"
                r"RegisterPanelColumnDefinition",
            "configured-viewer SDK method is not append-only")
    require(
        packages,
        r'ownerKey = "extension:" \+ manifest\.Id.*?'
        r'fileSystem\.Id \+ "/" \+ column\.Id.*?RegisterPanelColumnDefinition',
        "manifest filesystem columns are not registered before opening an extension panel")
    require(
        packages,
        r'COLUMN_CONFIG_INDEX_FLAG.*?COLUMN_CONFIG_INDEX_SHIFT.*?InsertColumn',
        "runtime Salamatrix columns do not retain their host catalog identity")
    require(general_impl, r"OpenFileInConfiguredViewer.*?"
                r"ViewFileInt\(parent, fileName, FALSE, 0xFFFFFFFF",
            "plugin documentation does not use the same configured-viewer selection path as built-in documentation")
    require(ai, r'"api-reference".*?OpenAutomationApiReference',
            "Salamatrix AI window has no Automation API reference button")
    require(ai, r'PHP\|\*\.php\|Lua\|\*\.lua\|All files',
            "Salamatrix AI Save script picker does not expose the Lua extension")
    require(setup, r"plugins\\salamatrix\\salamatrix-automation-api\.html",
            "installer does not package the Automation API HTML reference")
    for document in (
            "salamatrix-ui.html",
            "salamatrix-platform.html",
            "salamatrix-runtime-providers.html",
            "salamatrix-runtime-provider-development.html",
            "salamatrix-gap-analysis.html"):
        require(salamatrix_props, re.escape(document),
                f"Salamatrix build does not stage {document}")
        require(setup, re.escape(document),
                f"installer does not package {document}")
    require(packages, r"void PackageManager::RegisterToolbarButtons\(\).*?if \(!package->RuntimeUsable\)\s+continue;",
            "unavailable extension packages are not filtered from the toolbar")
    require(
        manifest + general_contract + packages,
        r"toolbarMenu.*?ToolbarMenu.*?"
        r"CSalamanderToolbarMenuItem.*?"
        r"button\.MenuItems",
        "package toolbar menus are not registered through the public toolbar API")
    require(
        toolbar8,
        r"GetToolbarButtonInfo\(.*?&menu\).*?"
        r"TLBI_STYLE_WHOLEDROPDOWN.*?TLBI_STYLE_DROPDOWN",
        "Extension Bar menu buttons are not rendered as dropdowns")
    require(
        plugins2,
        r"ExecuteToolbarButton\(.*?MenuItems.*?"
        r"RenderSVGIconBitmapFromFile.*?"
        r"MENU_MASK_IMAGEINDEX.*?"
        r"MENU_TRACK_RETURNCMD.*?"
        r"ExecuteMenuItem2",
        "Extension Bar menu buttons do not render icons and execute popup commands")
    require(
        plugins2 + packages,
        r"toolbarIdCount.*?ToolbarButtons\[index\]\.ToolbarId == toolbarId.*?"
        r"NextToolbarButtonId = toolbarId.*?"
        r"RefreshInProgress \|\| ActiveHostDispatches.*?ActiveExecutions.*?"
        r"RefreshPending.*?FinishHostDispatch.*?FinishExecution",
        "Extension Bar IDs are not recycled or package refresh can invalidate an active package operation")
    require(
        packages,
        r"class PackageManager::ExecutionGuard.*?"
        r"Owner->BeginExecution\(\).*?"
        r"Owner->FinishExecution\(\).*?"
        r"MenuExtension.*?ExecutionGuard execution\(Owner\).*?"
        r"RunViewer.*?ExecutionGuard execution\(this\).*?"
        r"ListFileSystem.*?ExecutionGuard execution\(this\).*?"
        r"ExecuteFileSystemAction.*?ExecutionGuard execution\(this\)",
        "package operations are not protected from a reentrant extension catalog refresh")
    require(
        packages,
        r"!action\.Refresh.*?QueueFileSystemAction.*?"
        r"CreateThread\(.*?FileSystemActionThreadProc.*?"
        r"ExecuteFileSystemActionNow.*?FinishExecution",
        "non-refreshing FS modal actions still block the panel callback thread")
    require(
        packages,
        r"ExecutionsIdleEvent\(CreateEvent.*?Shutdown.*?"
        r"WaitForThreadWithSentMessageDispatch.*?BeginExecution.*?"
        r"ResetEvent.*?FinishExecution.*?SetEvent",
        "asynchronous FS actions are not joined safely during shutdown")
    require(
        packages,
        r"FileSystemActionGeneration.*?FileSystemActionPending.*?"
        r"InterlockedCompareExchange.*?generation.*?"
        r"FileSystemActionThreadProc.*?task->Generation",
        "repeated FS modal actions can queue duplicate dialogs")
    require(
        packages,
        r"FileSystemExecutionLock.*?FileSystemActionExecutionLock.*?"
        r"ExecuteFileSystemActionNow.*?FileSystemActionExecutionLock",
        "modal FS actions can deadlock the UI by holding the listing lock")
    require(
        general_contract + plugins2 + packages,
        r"CSalamanderToolbarMenuItem.*?IconPath.*?IconDarkPath.*?"
        r"itemIconsEnd.*?"
        r"menuItem\.IconPath.*?menuItem\.IconDarkPath",
        "Extension Bar popup commands do not support per-item light/dark icons")
    require(
        packages,
        r"packageIconIndex.*?AddSubmenuStart\(\s*"
        r"packageIconIndex",
        "multi-command extension submenus do not display the package icon")
    change_drive_builder = cpp_function(
        packages, "BOOL PackageManager::BuildChangeDriveMenu(")
    change_drive_plugin = cpp_function(
        plugins1, "BOOL CPluginData::BuildChangeDriveMenu(")
    change_drive_menu = cpp_function(
        drivelst, "BOOL CDrivesList::LoadMenuFromData()")
    change_drive_map = cpp_function(
        drivelst, "BOOL CDrivesList::MapPluginMenuCommands(")
    change_drive_track = cpp_function(drivelst, "BOOL CDrivesList::Track()")
    change_drive_rebuild = cpp_function(drivelst, "BOOL CDrivesList::RebuildMenu()")
    change_drive_release = cpp_function(
        drivelst, "void CDrivesList::ReleasePluginMenuResources()")
    change_drive_mouse = cpp_function(
        menu2, "void CMenuPopup::DoDispatchMessage(")
    change_drive_click = cpp_function(
        menu2, "BOOL CMenuPopup::SetItemClickCommand(")
    change_drive_hover = cpp_function(menu2, "void CMenuPopup::OnTimerTimeout()")
    require(
        fs_contract,
        r"EnsureShareExistsOnServer\(.*?BuildChangeDriveMenu\(CGUIMenuPopupAbstract\* menu,"
        r".*?HIMAGELIST\* imageList.*?return FALSE;",
        "the optional Change Drive submenu callback is not appended to the FS SDK interface")
    require(
        sdk_versions,
        r"LAST_VERSION_OF_SALAMANDER 107.*?SAL_SDK_VER_CHANGEDRIVEMENU 107",
        "the new FS vtable method is not protected by SDK version 107")
    require(
        change_drive_plugin,
        r"!GetLoaded\(\).*?BuiltForVersion < SAL_SDK_VER_CHANGEDRIVEMENU.*?"
        r"Plugins\.RecalculateMenuStateCache\(\).*?"
        r"GetMaskForMenuItems\(pluginIndex\).*?PluginIfaceForFS\.BuildChangeDriveMenu.*?"
        r"if \(!built\).*?BuildMenu\(parent, TRUE\).*?ReleasePluginDynMenuIcons",
        "the Change Drive callback is not gated and built from the current plugin menu state")
    require(
        change_drive_menu,
        r"pluginData->BuildChangeDriveMenu.*?"
        r"SetImageList\(pluginMenuImages, TRUE\).*?"
        r"SetHotImageList\(pluginMenuHotImages, TRUE\).*?"
        r"MENU_MASK_SUBMENU.*?"
        r"MapPluginMenuCommands\(pluginSubMenu, item->DLLName\)",
        "the ordinary Change Drive entry does not receive a clickable cascading submenu")
    require(
        change_drive_map,
        r"MENU_MASK_SUBMENU.*?commandInfo\.SubMenu != NULL.*?"
        r"MapPluginMenuCommands\(.*?command\.DLLName = dllName;.*?"
        r"PluginMenuCommands\.push_back",
        "nested extension actions are not recursively mapped to executable commands")
    require(
        drivelst_header + change_drive_track,
        r"const char\* DLLName;.*?stable plugin-owned identity.*?"
        r"Plugins\.GetPluginData\(selectedCommand\.DLLName\)",
        "Change Drive command routing copies DLLName and cannot resolve the plugin identity")
    require_absent(
        change_drive_track,
        r"selectedCommand\.DLLName\.c_str\(\)",
        "Change Drive command routing must preserve the plugin-owned DLLName pointer")
    require(
        menu_header + menu_items + change_drive_menu + change_drive_click +
        change_drive_mouse,
        r"BOOL ClickCommand;.*?ClickCommand = FALSE;.*?"
        r"SetItemClickCommand\(i, TRUE\).*?Items\[index\]->ClickCommand = enabled;.*?"
        r"item->ClickCommand.*?WM_LBUTTONUP.*?FinishCommand\(item->ID.*?"
        r"WM_LBUTTONDOWN.*?WM_LBUTTONDBLCLK",
        "clicking Salamatrix's Change Drive row does not run its original action")
    require(
        change_drive_hover,
        r"selectedItem->SubMenu != NULL.*?CreatePopupWindow",
        "hovering the Change Drive row no longer opens its submenu")
    require(
        change_drive_builder,
        r'command\.Menu != "none".*?command\.Toolbar && !command\.ToolbarMenu',
        "the Change Drive submenu does not include plugin-menu and direct Extension Bar commands")
    require(
        change_drive_builder,
        r"!command\.Visible \|\| !command\.Toolbar \|\| !command\.ToolbarMenu.*?"
        r"hasToolbarMenu.*?"
        r"inExtensionBarMenu.*?block\.IsSubmenu = hasToolbarMenu \|\| packageMenuCommandCount > 1.*?"
        r"SalamanderGUI->CreateMenuPopup\(\).*?groupInfo\.SubMenu = extensionMenu",
        "Change Drive does not preserve per-extension Extension Bar dropdown submenus")
    require_absent(
        change_drive_builder,
        r"CMenuPopup",
        "Salamatrix must create nested menus through the plug-in GUI API")
    require(
        change_drive_builder,
        r"seenCommandIds.*?std::find\(seenCommandIds.*?seenCommandIds\.push_back",
        "the Change Drive submenu does not deduplicate commands exposed in both surfaces")
    require(
        change_drive_builder,
        r"GetMenuItemState\(commandId, eventMask\).*?CommandIconPaths.*?"
        r"CommandIconDarkPaths.*?package->IconPath.*?package->IconDarkPath",
        "the Change Drive submenu does not retain menu state and the correct light/dark icon sources")
    require(
        change_drive_builder,
        r"DarkModeIsWindowsDarkSchemeSelected\(\).*?CreateSVGIcon.*?"
        r"CreateAsCopy\(colorIcons, TRUE\).*?GetImageList\(\)",
        "the Change Drive submenu does not create DPI-sized grayscale and hot icon lists")
    require(
        change_drive_builder,
        r"MENU_MASK_IMAGEINDEX.*?info\.ImageIndex = entry\.ImageIndex",
        "Change Drive submenu entries do not select their manifest icon-list indices")
    require(
        change_drive_builder,
        r"for \(size_t b = 0; b < blocks\.size\(\); \+\+b\).*?"
        r"insertEntry\(menu, block\.Entries\[e\]\).*?"
        r"if \(!blocks\.empty\(\)\).*?MENU_TYPE_SEPARATOR.*?referenceInfo",
        "the API reference separator is not placed after all extension commands")
    require(
        change_drive_builder,
        r"Automation API &Reference",
        "the Change Drive submenu omits the existing Salamatrix Automation API reference command")
    require(
        change_drive_track,
        r"delete MenuPopup;.*?ExecuteMenuItem2\(.*?ExecuteToolbarCommand\(.*?"
        r"StoreSelection\(\).*?SetSel\(FALSE, -1, TRUE\).*?cmd = 0;.*?"
        r"ReleasePluginMenuResources\(\).*?return cmd != 0",
        "Change Drive submenu commands are not dispatched after the root popup closes")
    require_absent(
        change_drive_rebuild,
        r"ReleasePluginMenuResources",
        "Change Drive icon lists are released while the root popup can still be tracking")
    require(
        drivelst,
        r"NextPluginMenuCommandId = 0x7F000000u;.*?LoadMenuFromData\(\).*?"
        r"NextPluginMenuCommandId >= 0x7FFFFFFFu.*?"
        r"const DWORD menuId = NextPluginMenuCommandId\+\+",
        "rebuilt Change Drive submenus can reuse a command ID while the old menu remains active")
    require(
        change_drive_release,
        r"PluginMenuImageLists\.clear\(\);.*?NextPluginMenuCommandId = 0x7F000000u;",
        "Change Drive submenu command IDs are not reset after the root popup has closed")
    require(
        packages,
        r"ChangeDriveMenuItemContextMenu\(.*?popup->Track\(MENU_TRACK_RETURNCMD",
        "the existing right-click context menu callback was removed instead of adding a cascade")
    require(
        mainwnd3,
        r"WM_USER_TBDROPDOWN.*?CM_EXTTOOLBAR_MIN.*?"
        r"ExecuteToolbarButton\(.*?&r",
        "Extension Bar dropdown notifications are not routed to toolbar menus")
    require_absent(
        toolbar4,
        r"FillExtensionTII|GetToolbarButtonCount",
        "extension buttons can still leak into native Top/Middle/Panel toolbars")
    require(
        toolbar8,
        r"CExtensionBar::CreateExtensionButtons.*?"
        r"GetExtensionBarVisible.*?InsertItem2",
        "Extension Bar does not own and filter extension buttons")
    require(
        mainwnd1,
        r"ToggleExtensionBar.*?BANDID_EXTENSIONBAR.*?"
        r"InsertExtensionBarBand",
        "Extension Bar lifecycle is not integrated with the main rebar")
    require(
        mainwnd2,
        r"Show Extension Bar.*?ExtensionBarVisible.*?"
        r"ExtensionBarIndex",
        "Extension Bar visibility or placement is not persisted")
    require(
        mainwnd3 + main_menu,
        r"CM_TOGGLEEXTENSIONBAR",
        "Options - Show cannot toggle Extension Bar")
    require(
        dialogs,
        r"IDS_PLUGIN_RUNTIME_LABEL.*?"
        r"IDS_PLUGIN_SHOWINEXTENSIONBAR.*?"
        r"SetExtensionBarVisible",
        "Plugin Manager does not expose localized Extension Bar controls")
    require(
        dialogs,
        r"void CPluginsDlg::OnSelChanged\(\).*?"
        r"else if \(extension != NULL\).*?EnableButtons\(NULL\);\s*\}\s*"
        r"else\s*\{.*?EnableButtons\(NULL\);\s*\}\s*"
        r"EnableHeader\(\);\s*\}",
        "Plugin Manager does not refresh extension move buttons for every selection")
    require(
        dialogs,
        r"void CPluginsDlg::EnableHeader\(\).*?"
        r"TLBHDRMASK_TOP \| TLBHDRMASK_UP.*?"
        r"TLBHDRMASK_DOWN \| TLBHDRMASK_BOTTOM",
        "Plugin Manager does not enable move-to-top and move-to-bottom buttons")
    require(
        dialogs,
        r"void CPluginsDlg::OnMove\(BOOL up, BOOL toEnd\).*?"
        r"toEnd \? \(up \? 0 : Plugins\.GetCount\(\) - 1\).*?"
        r"while \(movedExtensionIndex != newExtensionIndex &&\s*"
        r"service->MoveManagedExtension\(extensionId, direction\)\)",
        "Plugin Manager does not move plugins and extensions to list boundaries")
    require(
        dialogs,
        r"TLBHDRMASK_SORT \| TLBHDRMASK_TOP \|\s*"
        r"TLBHDRMASK_UP \| TLBHDRMASK_DOWN \|\s*"
        r"TLBHDRMASK_BOTTOM.*?"
        r"case TLBHDR_TOP:.*?OnMove\(TRUE, TRUE\).*?"
        r"case TLBHDR_BOTTOM:.*?OnMove\(FALSE, TRUE\)",
        "Plugin Manager header does not expose boundary move commands")
    require(
        dialogs,
        r"case TLBHDR_SORT:.*?"
        r"if \(!Configuration\.KeepPluginsSorted\).*?"
        r"OnSort\(\).*?"
        r"ApplyAlphabeticalOrder\(\)",
        "Plugin Manager sort button does not alphabetize when sorting is already on")
    require(
        dialogs,
        r"void CPluginsDlg::ApplyAlphabeticalOrder\(\).*?"
        r"Plugins\.UpdatePluginsOrder\(TRUE\).*?"
        r"GetVersion\(\) >=\s*SALAMATRIX_EXTENSIONS_VERSION_1_6.*?"
        r"SortManagedExtensions\(\)",
        "Plugin Manager alphabetical order does not include extensions")
    require(
        packages,
        r"case Extensions::ExtensionManagementSortByName:.*?"
        r"return manager->SortExtensionsByName\(\).*?"
        r"BOOL PackageManager::SortExtensionsByName\(\).*?"
        r"CompareExtensionDisplayOrder\(.*?"
        r"ExtensionOrder\.clear\(\).*?"
        r"ExtensionOrder\.push_back\(keys\[index\]\.Id\).*?"
        r"ApplyUserOrder\(\).*?"
        r"if \(Extensions != NULL && !ExtensionOrder\.empty\(\)\).*?"
        r"ids\.push_back\(ExtensionOrder\[index\]\.c_str\(\)\).*?"
        r"Extensions->ApplyExtensionOrder\(",
        "alphabetical extension order is not persisted across discovery")
    require(
        dialog_resources,
        r'IDD_PLUGINS DIALOGEX.*?CAPTION "Plugins and Extensions Manager".*?'
        r'"Installed &Plugins and Extensions: \(total: %d, loaded: %d\)"',
        "Plugin Manager does not use the combined plugins and extensions title")
    require(
        dialog_resources,
        r"IDD_PLUGINS DIALOGEX[^\n]*\n"
        r"STYLE (?=[^\n]*DS_MODALFRAME)(?=[^\n]*WS_THICKFRAME)"
        r"(?![^\n]*(?:WS_MINIMIZEBOX|WS_MAXIMIZEBOX))[^\n]*\n"
        r".*?IDC_PLUGINS_GRIP.*?SBS_SIZEBOXBOTTOMRIGHTALIGN",
        "Plugin Manager does not use the Configuration-style resizable dialog frame and grip")
    require(
        dialogs,
        r"RESTORE_PLUGIN_MANAGER_GRIP_DEBUG_NEW_MACRO.*?"
        r"GripWindow = new \(std::nothrow\) CTPHGripWindow.*?"
        r"#define new new \(_NORMAL_BLOCK, __FILE__, __LINE__\).*?"
        r"if \(GripWindow == NULL\).*?"
        r"DarkModeApplyWindow\(GripWindow->HWindow\)",
        "Plugin Manager resize grip does not preserve nothrow OOM handling and dark mode")
    require(
        dialogs,
        r"void CPluginsDlg::LayoutControls\(\).*?"
        r"RDW_INVALIDATE \| RDW_ERASE \| "
        r"RDW_ALLCHILDREN \| RDW_UPDATENOW",
        "Plugin Manager does not fully repaint after resizing")
    require(
        configuration_header + configuration_defaults + mainwnd2 + dialogs,
        r"PluginsManagerWidth.*?PluginsManagerHeight.*?"
        r"PluginsManagerWidth = 0.*?PluginsManagerHeight = 0.*?"
        r"Plugins Manager Width.*?Plugins Manager Height.*?"
        r"CONFIG_PLUGINS_MANAGER_WIDTH.*?SetValue.*?"
        r"CONFIG_PLUGINS_MANAGER_HEIGHT.*?SetValue.*?"
        r"CONFIG_PLUGINS_MANAGER_WIDTH.*?GetValue.*?"
        r"CONFIG_PLUGINS_MANAGER_HEIGHT.*?GetValue.*?"
        r"Configuration\.PluginsManagerWidth.*?SetWindowPos.*?"
        r"GetWindowPlacement.*?rcNormalPosition.*?"
        r"Configuration\.PluginsManagerWidth = width.*?"
        r"Configuration\.PluginsManagerHeight = height",
        "Plugin Manager size is not restored and persisted through main configuration")
    require_absent(
        dialogs,
        r"_snprintf_s\([^;]*LoadStr\(IDS_PLUGIN_SHOWINEXTENSIONBAR\)",
        "localized Extension Bar text is still used as a printf format")
    require(
        dialogs,
        r'extensionNamePlaceholder.*?"%\.\*s%s%s"',
        "localized Extension Bar placeholder is not expanded as inert data")
    require(
        mainwnd3,
        r"ExtensionBar = new \(std::nothrow\) CExtensionBar.*?"
        r"if \(ExtensionBar == NULL\)",
        "Extension Bar allocation guard is not backed by nothrow allocation")
    require(
        mainwnd3,
        r"CWaitWindow closingProgress\(\s*"
        r"HWindow, IDS_CLOSINGEXTENSIONS.*?"
        r"closingProgress\.Create\(\).*?"
        r"ssdpSavingConfiguration.*?"
        r"SaveConfig\(closingProgress\.HWindow, ordinaryClose\).*?"
        r"Plugins\.UnloadAll\(closingProgress\.HWindow,\s*"
        r"&shutdownProgressService\).*?"
        r"ssdpClosingPanels.*?"
        r"ConfirmDetachedWindowClose\(closingProgress\.HWindow.*?"
        r"ssdpFinishingShutdown.*?"
        r"DiskCache\.PrepareForShutdown\(\).*?"
        r"DestroyWindow\(closingProgress\.HWindow\).*?"
        r"DestroyWindow\(HWindow\)",
        "ordinary close does not show localized progress across the full shutdown sequence")
    for resource_id in range(14196, 14199):
        occurrences = len(re.findall(
            rf"^{resource_id},1,\"[^\"]+\"$",
            shutdown_translations,
            re.MULTILINE))
        if occurrences != 10:
            raise AssertionError(
                f"shutdown status {resource_id} is not localized in all 10 translations")
    require(
        general_contract,
        r'SALAMANDER_SERVICE_STARTUP_PROGRESS.*?'
        r'class CSalamanderStartupProgressAbstract.*?'
        r'ReportStartupProgress',
        "shared SDK does not expose the temporary startup progress service")
    require(
        plugins2,
        r'CWaitWindow startupProgress\(.*?IDS_STARTUP_LOADINGPLUGINS.*?'
        r'startupProgress\.Create\(\).*?'
        r'RegisterService\(\s*SALAMANDER_SERVICE_STARTUP_PROGRESS.*?'
        r'Event\(PLUGINEVENT_STARTUPBATCHBEGIN, 0\).*?'
        r'InitDLL\(progressParent, TRUE\).*?'
        r'Event\(PLUGINEVENT_STARTUPCOMPLETE, 0\).*?'
        r'Event\(PLUGINEVENT_STARTUPBATCHCOMPLETE, 0\).*?'
        r'ssppFinishingStartup.*?UnregisterService\(.*?'
        r'DestroyWindow\(startupProgress\.HWindow\)',
        "load-on-start plugins and extensions are not covered by one progress window")
    for phase in (
            "ssppDiscoveringExtensions", "ssppRegisteringExtensions",
            "ssppRegisteringFileSystems", "ssppRegisteringMenuCommands",
            "ssppActivatingExtensions", "ssppRegisteringToolbarButtons",
            "ssppRegisteringViewers"):
        require(
            packages, phase,
            f"Salamatrix startup does not report {phase}")
    require(
        packages,
        r'query\.ServiceId = SALAMANDER_SERVICE_STARTUP_PROGRESS.*?'
        r'QueryService\(&query, &result\).*?ReportStartupProgress',
        "Salamatrix package manager does not use the temporary host progress service")
    require(
        salamatrix,
        r'IsLoadOnStartBatchActive\(\).*?'
        r'SetRefreshDeferred\(IsLoadOnStartBatchActive\(\)\).*?'
        r'PLUGINEVENT_STARTUPBATCHBEGIN.*?SetRefreshDeferred\(TRUE\).*?'
        r'PLUGINEVENT_STARTUPBATCHCOMPLETE.*?CompleteStartupRefreshBatch\(\)',
        "load-on-start runtime registrations are not coalesced into one catalog refresh")
    require(
        packages,
        r'CompleteStartupRefreshBatch\(\).*?RefreshPending = FALSE.*?'
        r'ResolveDependenciesAndActivate\(\)',
        "startup runtime completion still requires destructive catalog rediscovery")
    require_absent(
        salamatrix,
        r'PLUGINEVENT_CONFIGURATIONCHANGED.*?SalamatrixPackages->Refresh\(\)',
        "ordinary configuration changes still tear down and rediscover live extension file systems")
    require(
        packages,
        r'if \(RefreshDeferred\).*?RefreshPending = TRUE.*?'
        r'SALAMANDER_SERVICE_SHUTDOWN_PROGRESS.*?'
        r'QueryService\(&query, &result\).*?RefreshPending = FALSE',
        "catalog refreshes are not deferred during startup and suppressed during shutdown")
    for resource_id in range(14320, 14330):
        occurrences = len(re.findall(
            rf"^{resource_id},1,\"[^\"]+\"$",
            shutdown_translations,
            re.MULTILINE))
        if occurrences != 10:
            raise AssertionError(
                f"extension/startup status {resource_id} is not localized in all 10 translations")
    require(
        general_contract,
        r'SALAMANDER_SERVICE_SHUTDOWN_PROGRESS.*?'
        r'class CSalamanderShutdownProgressAbstract.*?'
        r'ReportShutdownProgress',
        "shared SDK does not expose the temporary shutdown progress service")
    require(
        mainwnd3,
        r'CShutdownProgressService.*?'
        r'RegisterService\(\s*SALAMANDER_SERVICE_SHUTDOWN_PROGRESS.*?'
        r'ssdpSavingConfiguration.*?'
        r'SaveConfig\(closingProgress\.HWindow, ordinaryClose\).*?'
        r'Plugins\.UnloadAll\(closingProgress\.HWindow,\s*'
        r'&shutdownProgressService\).*?ssdpClosingPanels.*?'
        r'ssdpFinishingShutdown.*?UnregisterService\(\s*'
        r'SALAMANDER_SERVICE_SHUTDOWN_PROGRESS',
        "application shutdown does not report its real phases through one progress service")
    require(
        plugins1,
        r'SupportLoadSave.*?!UnloadingPluginsForMainWindowClose',
        "shutdown still repeats every plug-in configuration save after the complete live SaveConfig pass")
    require(
        plugins2,
        r'CPlugins::UnloadAll\(.*?ReportShutdownProgress\(\s*'
        r'ssdpUnloadingPlugins, Data\[i\]->Name',
        "plug-in unload progress does not identify each loaded plug-in")
    unload_all = cpp_function(plugins2, "BOOL CPlugins::UnloadAll(")
    unload = cpp_function(plugins1, "BOOL CPluginData::Unload(HWND parent, BOOL ask, BOOL freeLibrary)")
    free_deferred = cpp_function(plugins1, "void CPluginData::FreeDeferredModule(")
    require(
        unload_all,
        r'Unload\(parent, FALSE, FALSE\).*?FreeDeferredModule\(\)',
        "exit still unmaps a plug-in DLL before every plug-in Release returns")
    require(
        unload_all,
        r'if \(!Data\[i\]->Unload\(parent, FALSE, FALSE\)\)\s*ret = FALSE;.*?'
        r'if \(ret\)\s*for \(i = Data.Count - 1; i >= 0; i--\)\s*'
        r'Data\[i\]->FreeDeferredModule\(\);',
        "a refused plug-in Release must retain all deferred provider references until a successful retry")
    require(
        plugins_header,
        r'std::vector<HINSTANCE>\s+DeferredModules;',
        "deferred ownership must retain every LoadLibrary reference, including identical module handles")
    require(
        unload,
        r'DeferredModules.reserve\(DeferredModules.size\(\) \+ 1\);.*?'
        r'PrepareNativeProcessExit\(TRUE\).*?PluginIface.Release\(.*?'
        r'if \(ret\).*?SalamanderGeneral.Clear\(\);.*?'
        r'if \(freeMappedModule && !freeLibrary\)\s*'
        r'DeferredModules.push_back\(DLL\);.*?'
        r'else if \(freeMappedModule\)\s*HANDLES\(FreeLibrary\(DLL\)\);\s*DLL = NULL;',
        "deferred plug-in unload must reserve before callbacks and transfer the released DLL reference before clearing it")
    require(
        unload,
        r'try\s*\{\s*DeferredModules.reserve\(DeferredModules.size\(\) \+ 1\);\s*\}'
        r'\s*catch \(\.\.\.\)\s*\{\s*TRACE_E\(LOW_MEMORY\);\s*'
        r'ThumbnailMasksDisabled = FALSE;\s*return FALSE;',
        "deferred ownership allocation failure must refuse unload before native finalization or Release")
    require_absent(
        unload,
        r'DeferredModules\.(?:clear|erase|pop_back)\s*\(|FreeDeferredModule\s*\(|'
        r'\bDeferredModules\s*=|\bDeferredModule\s*=',
        "an unload/reload must preserve all previously deferred module references")
    require(
        free_deferred,
        r'while \(!DeferredModules.empty\(\)\)\s*\{\s*'
        r'HINSTANCE module = DeferredModules.back\(\);\s*'
        r'DeferredModules.pop_back\(\);[^\n]*\n\s*'
        r'HANDLES\(FreeLibrary\(module\)\);\s*\}',
        "deferred cleanup must remove and free each exact owned reference once, including reentrant cleanup")
    require(
        packages,
        r'void PackageManager::DiscoverMissingPackages\(.*?'
        r'void PackageManager::IntegrateNewlyInstalledExtensions\(\).*?'
        r'DiscoverMissingPackages\(Roots\[index\]\)',
        "extension installs that finish after startup are not integrated")
    require(
        packages,
        r'bool PackageManager::IsInstallCommitted\(.*?'
        r'if \(!IsInstallCommitted\(directory\)\)\s*'
        r'return;',
        "extension discovery does not wait until extensions.ver commits the copy")
    require(
        packages,
        r'bool notReady = false;.*?'
        r'AcceptInstalledExtensionManifest\(line\.substr\(colon \+ 1\), &notReady\).*?'
        r'waitingForManifest = true;',
        "an unreadable extension manifest still consumes its install record")
    require(
        packages,
        r'RefreshInProgress = FALSE;\s*StartExtensionInstallWatch\(\)',
        "startup does not keep watching for an extension install that is still being copied")
    require(
        read("src/plugins/salamatrix/salamatrix.def"),
        r"EXPORTS SalamatrixIntegrateInstalledExtensions",
        "Salamatrix does not export late extension-install integration")
    require(
        dialogs,
        r'GetProcAddress\(salamatrix, "SalamatrixIntegrateInstalledExtensions"\)',
        "Plugin Manager does not integrate extension installs finished after startup")
    for phase in (
            "ssdpUnregisteringToolbarButtons",
            "ssdpUnregisteringExtensions",
            "ssdpStoppingExtensionRuntimes",
            "ssdpClosingExtensionWindows"):
        require(
            packages, phase,
            f"Salamatrix shutdown does not report {phase}")
    require(
        packages,
        r'query\.ServiceId = SALAMANDER_SERVICE_SHUTDOWN_PROGRESS.*?'
        r'QueryService\(&query, &result\).*?ReportShutdownProgress',
        "Salamatrix package manager does not use the temporary shutdown progress service")
    for resource_id in range(14330, 14337):
        occurrences = len(re.findall(
            rf"^{resource_id},1,\"[^\"]+\"$",
            shutdown_translations,
            re.MULTILINE))
        if occurrences != 10:
            raise AssertionError(
                f"extension/shutdown status {resource_id} is not localized in all 10 translations")
    version_match = re.search(
        r'#define VERSINFO_MAJOR\s+(\d+).*?'
        r'#define VERSINFO_MINORA\s+(\d+).*?'
        r'#define VERSINFO_MINORB\s+(\d+)',
        salamatrix_version,
        re.DOTALL)
    if version_match is None or tuple(int(part) for part in version_match.groups()) < (0, 7, 13):
        raise AssertionError("Salamatrix version was not bumped for file-system refresh lifetime safety")
    require(
        automation_salamatrix,
        r'ApplyPositions\(BOOL delayedPaint\).*?'
        r'SetPositions\(m_nPos, m_nTotalPos, delayedPaint\).*?'
        r'AddText\(static_cast<const char\*>\(textA\), TRUE\).*?'
        r'AddText is cached.*?ApplyPositions\(FALSE\).*?Step\(step, FALSE\)',
        "Automation Salamatrix progress does not coalesce text and position into one repaint")
    automation_version_match = re.search(
        r'#define VERSINFO_MAJOR\s+(\d+).*?'
        r'#define VERSINFO_MINORA\s+(\d+).*?'
        r'#define VERSINFO_MINORB\s+(\d+)',
        automation_version,
        re.DOTALL)
    if automation_version_match is None or tuple(int(part) for part in automation_version_match.groups()) < (2, 8, 0):
        raise AssertionError("Automation version was not bumped for cached Salamatrix services")
    require(
        automation_bridge,
        r'void CAutomationSalamatrixBridge::Refresh.*?'
        r'QueryService\(salamander, SALAMATRIX_SERVICE_AUTOMATION_ADAPTER.*?'
        r'if \(m_bQueried && m_pGeneral == salamander.*?'
        r'm_pRuntimeService == runtimeService.*?return;.*?'
        r'Reset\(\);.*?RegisterRuntimeAdapters\(\);',
        "Automation rebuilds unchanged Salamatrix services and runtime adapters on every API getter")
    require(
        plugins2,
        r"Extension Bar Hidden.*?GetExtensionBarVisible.*?"
        r"SetExtensionBarVisible",
        "per-extension Extension Bar visibility is not persisted")
    require(
        plugins2,
        r"CompositeExtensionToolbarBitmap.*?"
        r"ImageList_GetBkColor\(hotImageList\).*?"
        r"CompositeExtensionToolbarBitmap\(hotBitmap, hotBackground\).*?"
        r"ImageList_Add\(hotImageList",
        "Extension Bar SVG alpha is not flattened onto its light/dark background")
    require(python_demo, r"Salamander\.ui\.notify", "Python demo does not show a non-blocking result")
    require(
        python_demo,
        r'if handler == "run":.*?CPython extension package is running',
        "Python demo executes its Run UI during lifecycle activation")
    require(python_demo, r'handler == "viewDemo".*?message_box.*?SystemExit',
            "Python Viewer demo does not isolate its modal preview from ordinary commands")
    require(powershell_demo, r"\$Salamander\.ui\.Notify", "PowerShell demo does not show a non-blocking result")
    require(powershell_demo, r"command_handler -eq 'viewDemo'.*?MessageBox.*?return",
            "PowerShell Viewer demo does not isolate its modal preview from ordinary commands")
    require(
        navigator,
        r"source_side\.Context\(\)",
        "Git Worktree Navigator does not use the source-panel context")
    require(
        navigator,
        r"worktree.*?list.*?--porcelain",
        "Git Worktree Navigator does not derive worktrees from the source panel")
    require(
        navigator,
        r"Open-NavigatorTab.*?source_side.*?"
        r"Open-NavigatorTab.*?target_side",
        "Git Worktree Navigator does not integrate with both Salamander sides")
    require(
        navigator,
        r"status.*?--porcelain=v1.*?cannotRemoveDirty.*?worktree.*?remove",
        "Git Worktree Navigator removal is not guarded by a clean status check")
    require_absent(
        navigator, r"worktree.*?remove.*?--force",
        "Git Worktree Navigator must not force-remove worktrees")
    require(
        navigator,
        r"for-each-ref.*?refs/heads.*?refs/remotes.*?"
        r"Switch-NavigatorBranch.*?'switch'.*?"
        r"Invoke-NavigatorFetch.*?'fetch'.*?"
        r"Invoke-NavigatorPull.*?'pull'.*?'--ff-only'.*?"
        r"Invoke-NavigatorPush.*?'push'",
        "Git Worktree Navigator branch and remote operations are incomplete")
    require(
        navigator,
        r"Invoke-NavigatorCommit.*?'add'.*?'--all'.*?"
        r"'diff'.*?'--cached'.*?'commit'.*?'-m'",
        "Git Worktree Navigator commit flow is incomplete")
    require(
        navigator,
        r"SetPreferredAppModeDelegate.*?"
        r"AllowDarkModeForWindowDelegate.*?"
        r"Set-ExtensionDarkMode.*?"
        r"UseVisualStyleBackColor\s*=\s*\$false.*?"
        r"FlatStyle\s*=\s*'Flat'.*?"
        r"MouseOverBackColor.*?MouseDownBackColor.*?"
        r"EnableHeadersVisualStyles\s*=\s*\$false.*?"
        r"DwmSetWindowAttribute.*?"
        r"application\.Appearance\(\).*?windowsDarkMode",
        "Git Worktree Navigator does not follow Salamander's explicit Windows dark scheme")
    require(
        navigator,
        r"application\.Appearance\(\).*?EnableImmersiveDarkMode\(\).*?"
        r"Application\]::EnableVisualStyles\(\)",
        "Git Worktree Navigator enables WinForms visual styles before its dark-mode process opt-in")
    require(
        navigator,
        r"\$theme\s*=\s*'Explorer'.*?"
        r"\$theme\s*=\s*'DarkMode_Explorer'.*?"
        r"SetWindowTheme\(.*?\$theme.*?"
        r"SendMessage\(.*?0x031A",
        "Git Worktree Navigator does not refresh controls with class-appropriate visual themes")
    require_absent(
        navigator,
        r"FolderBrowserDialog|System\.Windows\.Forms\.MessageBox",
        "Git Worktree Navigator still opens an unthemed WinForms system dialog")
    if any(command.get("requiresExecutable") != "git.exe"
           for command in navigator_manifest.get("commands", [])):
        raise AssertionError(
            "Git Worktree Navigator commands are not gated by git.exe")
    require(
        manifest + packages,
        r"requiresExecutable.*?RequiresExecutable.*?"
        r"SearchPathW.*?command\.Enabled = false",
        "manifest executable requirements do not disable unavailable commands")
    require(
        packages,
        r"GetMenuItemState.*?Commands\[c\]\.Enabled.*?"
        r"button\.Enabled = command\.Enabled",
        "unavailable extension commands are not disabled in menus and toolbars")
    require(
        general_contract + plugins2 + toolbar8,
        r"BOOL Enabled.*?button->Enabled.*?"
        r"TLBI_STATE_GRAYED",
        "Extension Bar does not propagate disabled command state")
    require(
        general_contract + plugins2,
        r"CSalamanderToolbarButton.*?MenuItems.*?MenuItemCount.*?"
        r"offsetof\(\s*CSalamanderToolbarButton,\s*MenuItemCount\).*?"
        r"button->StructSize >= menuEnd",
        "Extension Bar popup fields are not appended with an action-button ABI fallback")
    command_ids = {
        command.get("id") for command in navigator_manifest.get("commands", [])
    }
    if "GitWorktreeNavigator.commit" not in command_ids:
        raise AssertionError(
            "Git Worktree Navigator does not expose Commit in the extension menu")
    if ("GitWorktreeNavigator.createLocalRepository"
            not in command_ids):
        raise AssertionError(
            "Git Worktree Navigator does not expose local repository creation")
    navigator_toolbar_commands = [
        command for command in navigator_manifest.get("commands", [])
        if command.get("toolbar")
    ]
    if (len(navigator_toolbar_commands) != 1 or
            not navigator_toolbar_commands[0].get("toolbarMenu")):
        raise AssertionError(
            "Git Worktree Navigator toolbar button does not open its package menu")
    navigator_menu_commands = [
        command for command in navigator_manifest.get("commands", [])
        if command.get("menu") in {"plugin", "both"}
    ]
    normal_icons = [command.get("icon") for command in navigator_menu_commands]
    dark_icons = [command.get("iconDark") for command in navigator_menu_commands]
    if (not all(normal_icons) or not all(dark_icons) or
            len(set(normal_icons)) != len(normal_icons) or
            len(set(dark_icons)) != len(dark_icons)):
        raise AssertionError(
            "Git Worktree Navigator menu commands do not declare distinct light/dark icons")
    for relative_icon in normal_icons + dark_icons:
        if not (ROOT / "src/extensions/git-worktree-navigator" /
                relative_icon).is_file():
            raise AssertionError(
                f"Git Worktree Navigator menu icon is missing: {relative_icon}")
    require(
        navigator,
        r"Invoke-NavigatorCreateLocalRepository.*?"
        r"'rev-parse', '--show-toplevel'.*?"
        r"alreadyRepository.*?"
        r"Arguments @\('init'\).*?"
        r"repositoryCreated",
        "Git Worktree Navigator local repository creation is incomplete")
    require(
        powershell_worker,
        r"Payload\.PSObject\.Properties\['ok'\].*?"
        r"\$null\s+-ne\s+\$okProperty",
        "PowerShell runtime assumes every successful host result has an ok field")
    require_absent(
        powershell_worker,
        r"frame\.Payload\.ok\s+-eq\s+\$false",
        "PowerShell runtime still reads an optional ok field under StrictMode")
    expected_locales = {
        path.stem for path in (
            ROOT / "src/extensions/json-viewer-nodejs/locales").glob("*.json")
    }
    if not expected_locales:
        raise AssertionError("JSON Viewer does not provide a supported locale inventory")
    if set(menu_builder_manifest.get("locales", {})) != expected_locales:
        raise AssertionError(
            "Extension Menu Builder does not declare every supported locale")
    builder_command_ids = {
        command.get("id")
        for command in menu_builder_manifest.get("commands", [])
    }
    builder_english_keys = None
    for locale, relative in menu_builder_manifest["locales"].items():
        localized = json.loads(read(
            "src/extensions/extension-menu-builder/" + relative))
        if set(localized.get("commands", {})) != builder_command_ids:
            raise AssertionError(
                f"menu builder command localization is incomplete: {locale}")
        localized_keys = set(localized.get("strings", {}))
        if builder_english_keys is None:
            builder_english_keys = localized_keys
        elif localized_keys != builder_english_keys:
            raise AssertionError(
                f"menu builder strings differ from English: {locale}")
    require(
        menu_builder,
        r"Save-BuilderProject.*?extension\.json.*?menu-builder\.json.*?"
        r"actions\.json.*?Get-GeneratedRuntimeScript",
        "Extension Menu Builder does not emit an editable runnable extension")
    require(
        menu_builder,
        r"iconDark.*?Copy-BuilderAsset.*?toolbarMenu.*?"
        r"Preview menu|preview",
        "Extension Menu Builder does not expose per-command icons and menu preview")
    require(
        menu_builder,
        r"focusedItem\.path.*?selectedItems.*?activePanel\.path.*?"
        r"targetPanel\.path",
        "generated custom menus do not expand Salamander panel tokens")
    require(
        menu_builder,
        r"-NoProfile -File",
        "generated custom menus do not launch the selected script file")
    require_absent(
        menu_builder,
        r"(?i)-executionpolicy\b|\bbypass\b",
        "Extension Menu Builder still embeds a policy override command")
    require(
        setup,
        r"AddPlugin\('extensionmenubuilder',\s*'Extension Menu Builder'",
        "x64 installer does not offer Extension Menu Builder")
    require(
        setup,
        r"extensions\\extension-menu-builder.*?"
        r"IsPluginSelected\('extensionmenubuilder'\)",
        "x64 installer does not package Extension Menu Builder")
    require(
        setup,
        r"AddPluginDependency\('extensionmenubuilder',\s*"
        r"'powershellruntime'\)",
        "x64 installer does not select the PowerShell runtime for Extension Menu Builder")
    require(
        salamatrix_project,
        r"ExtensionMenuBuilderFiles.*?extension-menu-builder.*?"
        r"Copy SourceFiles=\"@\(ExtensionMenuBuilderFiles\)\".*?"
        r"extensions\\extension-menu-builder",
        "Salamatrix build does not stage Extension Menu Builder")
    if set(navigator_manifest.get("locales", {})) != expected_locales:
        raise AssertionError(
            "Git Worktree Navigator does not declare every supported locale")
    english_keys = None
    for locale, relative in navigator_manifest["locales"].items():
        localized = json.loads(read(
            "src/extensions/git-worktree-navigator/" + relative))
        if not localized.get("name") or not localized.get("commands"):
            raise AssertionError(f"navigator locale metadata is incomplete: {locale}")
        if set(localized["commands"]) != command_ids:
            raise AssertionError(
                f"navigator localized commands are incomplete: {locale}")
        keys = set(localized.get("strings", {}))
        if english_keys is None:
            english_keys = keys
        elif keys != english_keys:
            raise AssertionError(f"navigator runtime strings are incomplete: {locale}")
    if set(lock_inspector_manifest.get("locales", {})) != expected_locales:
        raise AssertionError(
            "File Lock Inspector does not declare every supported locale")
    inspector_english_keys = None
    for locale, relative in lock_inspector_manifest["locales"].items():
        localized = json.loads(read(
            "src/extensions/file-lock-inspector/" + relative))
        if not localized.get("name") or not localized.get("commands"):
            raise AssertionError(
                f"lock inspector locale metadata is incomplete: {locale}")
        keys = set(localized.get("strings", {}))
        if inspector_english_keys is None:
            inspector_english_keys = keys
        elif keys != inspector_english_keys:
            raise AssertionError(
                f"lock inspector runtime strings are incomplete: {locale}")
    require(
        lock_inspector,
        r"rstrtmgr\.dll.*?RmStartSession.*?RmRegisterResources.*?"
        r"RmGetList.*?RmEndSession",
        "File Lock Inspector does not use a complete Restart Manager session")
    require(
        lock_inspector,
        r"source_side\.Context\(\).*?selectedItems.*?focusedItem.*?"
        r"Get-InspectorPaths -Context \$context.*?Show-InspectorWindow",
        "File Lock Inspector does not inspect the selected or focused files")
    require(
        lock_inspector,
        r"function Get-InspectorPaths.*?if \(\[bool\]\$item\.isDirectory\).*?"
        r"Get-ChildItem\s+-LiteralPath\s+\$path\s+"
        r"-File\s+-Recurse\s+-Force.*?"
        r"\$paths\.Add\(\$path\)",
        "File Lock Inspector does not recursively inspect selected directories")
    require(
        lock_inspector,
        r"\$items = @\(\$context\.selectedItems\s*\|\s*Where-Object.*?"
        r"if \(\$items\.Count -eq 0 -and \$null -ne \$context\.focusedItem\).*?"
        r"\$paths = @\(Get-InspectorPaths -Context \$context\)",
        "File Lock Inspector does not preserve focused-item fallback for directory scans")
    if set(process_explorer_manifest.get("locales", {})) != expected_locales:
        raise AssertionError(
            "Process Explorer does not declare every supported locale")
    packed_windows_locales = expected_locales | {
        "ar-SA", "bg-BG", "ca-ES", "cs-CZ", "da-DK", "de-DE", "el-GR", "en-US",
        "es-ES", "fi-FI", "fr-FR", "he-IL", "hr-HR", "hu-HU", "id-ID", "it-IT",
        "ja-JP", "ko-KR", "lt-LT", "nb-NO", "nl-NL", "pl-PL", "pt-BR", "ro-RO",
        "ru-RU", "sk-SK", "sl-SI", "sv-SE", "tr-TR", "uk-UA", "vi-VN",
    }
    for package_name, package_manifest, package_source, relative_root in (
            ("Windows Screensavers", windows_screensavers_manifest,
             windows_screensavers, "src/extensions/windows-screensavers/"),
            ("Windows Fonts", windows_fonts_manifest, windows_fonts,
             "src/extensions/windows-fonts/"),
            ("Network Scanner", network_scanner_manifest, network_scanner,
             "src/extensions/network-scanner/")):
        if set(package_manifest.get("locales", {})) != packed_windows_locales:
            raise AssertionError(
                f"{package_name} does not declare every packed Samandarin locale")
        if "function Get-HostLocale" not in package_source:
            raise AssertionError(
                f"{package_name} does not resolve the host locale tag")
        package_english_keys = None
        for locale, relative in package_manifest["locales"].items():
            localized = json.loads(read(relative_root + relative))
            if not localized.get("name") or not localized.get("description"):
                raise AssertionError(
                    f"{package_name} locale metadata is incomplete: {locale}")
            keys = set(localized.get("strings", {}))
            if package_english_keys is None:
                package_english_keys = keys
            elif keys != package_english_keys:
                raise AssertionError(
                    f"{package_name} runtime strings are incomplete: {locale}")
    require(
        windows_fonts,
        r"GetByteCount\(\$id\) -le 255.*?"
        r"NameSpace\(20\).*?"
        r"RegistryView\]::Registry64.*?"
        r"Inactive Fonts.*?"
        r"Count -ge 32.*?"
        r"file_system\.UpdateItems",
        "Windows Fonts does not list the control-panel Fonts folder in safe batches")
    require(
        windows_fonts,
        r"AddFontResource.*?RemoveFontResource",
        "Windows Fonts does not install or remove a font resource")
    require(
        windows_fonts,
        r"confirmDelete.*?YesNo",
        "Windows Fonts does not confirm uninstall with the Salamatrix dialog")
    require(
        windows_screensavers,
        r"Get-ScreensaverTitle.*?Count -ge 4.*?file_system\.UpdateItems",
        "Windows Screensavers still wait for every title before the first panel row")
    require_absent(
        windows_fonts,
        r"Get-ItemProperty|Sort-Object\s+name,\s*columns\.path",
        "Windows Fonts still uses the registry read or sort that drops the whole panel")
    fonts_file_system = windows_fonts_manifest["fileSystems"][0]
    if (fonts_file_system.get("deleteHandler") != "deleteFonts" or
            fonts_file_system.get("importHandler") != "importFonts"):
        raise AssertionError("Windows Fonts does not opt into delete and import")
    require(
        manifest,
        r'deleteHandler.*?importHandler',
        "Salamatrix manifests cannot declare delete or import handlers")
    require(
        packages,
        r"DeleteHandler\.empty\(\).*?FS_SERVICE_DELETE.*?"
        r"ImportHandler\.empty\(\).*?FS_SERVICE_COPYFROMDISKTOFS.*?"
        r"FS_SERVICE_MOVEFROMDISKTOFS.*?"
        r"ExecuteFileSystemActionNow",
        "Salamatrix file systems cannot opt into delete or a drop from disk")
    require(
        windows_screensavers,
        r"LoadString\(module, 1,.*?"
        r"FileDescription.*?"
        r"Sysnative.*?"
        r"Is64BitProcess.*?"
        r"Filter '\*\.scr'.*?"
        r"SCRNSAVE\.EXE",
        "Windows Screensavers do not use Change Screen Saver titles from native System32")
    require(
        windows_screensavers,
        r"Arguments = \$arguments.*?UseShellExecute = \$false",
        "Windows Screensavers still open through the file association")
    require(
        windows_screensavers,
        r"ContainsKey\(\$leaf\).*?SCRNSAVE\.EXE.*?SysWOW64",
        "Windows Screensavers omit third-party savers kept by Change Screen Saver")
    scanner_security = network_scanner_manifest.get("security", {})
    if (scanner_security.get("networkAccess") != "yes" or
            scanner_security.get("externalProcesses") != "yes" or
            scanner_security.get("scriptExecution") != "yes" or
            scanner_security.get("activeWebContent") != "no" or
            scanner_security.get("elevation") != "never" or
            network_scanner_manifest.get("events") != [] or
            set(network_scanner_manifest.get("capabilities", [])) !=
            {"file-system", "panels.write", "ui.dialogs", "clipboard"}):
        raise AssertionError(
            "Network Scanner manifest security or capabilities are wrong")
    scanner_file_system = network_scanner_manifest["fileSystems"][0]
    if (network_scanner_manifest.get("version") != "1.1.0" or
            scanner_file_system.get("id") != "scan" or
            scanner_file_system.get("refreshIntervalMs") != 2000 or
            scanner_file_system.get("refreshDepth") != 1 or
            scanner_file_system.get("refreshPaths")):
        raise AssertionError(
            "Network Scanner does not poll only below the network root")
    scanner_defaults = [
        action for action in scanner_file_system.get("actions", [])
        if action.get("default")]
    if (len(scanner_defaults) != 1 or
            scanner_defaults[0].get("id") != "deviceDetails" or
            scanner_defaults[0].get("itemIdPrefix") != "dev~" or
            scanner_defaults[0].get("handler") != "showDetails"):
        raise AssertionError(
            "Network Scanner double-click does not open device details")
    scanner_report = next(
        action for action in scanner_file_system.get("actions", [])
        if action.get("id") == "report")
    if scanner_report.get("default") or not scanner_report.get("panelMenu"):
        raise AssertionError(
            "Network Scanner still opens KillerScan on double-click")
    scanner_actions = {
        action.get("id") for action in scanner_file_system.get("actions", [])
        if not action.get("separator")}
    english_scanner = json.loads(read(
        "src/extensions/network-scanner/locales/en.json"))
    if (set(english_scanner["fileSystems"]["scan"]["actions"]) != scanner_actions or
            set(english_scanner["commands"]) != {"NetworkScanner.open"} or
            "KillerScan.Engine" not in english_scanner["description"]):
        raise AssertionError("Network Scanner locale actions do not match the manifest")
    placeholders = {
        "scanFailed": ("{0}",),
        "targetRejected": ("{0}",),
        "launchFailed": ("{0}",),
        "openFailed": ("{0}", "{1}"),
        "portRow": ("{0}",),
        "reportFailed": ("{0}",),
        "viewerPrompt": ("{0}",),
        "viewerFailed": ("{0}",),
        "detectDetail": ("{0}",),
        "unidentifiedPing": ("{0}",),
        "pingDone": ("{0}", "{1}", "{2}"),
        "pingNone": ("{0}",),
        "wolSent": ("{0}",),
        "watchStarted": ("{0}",),
        "vendorUpdated": ("{0}",),
        "vendorFailed": ("{0}",),
    }
    for locale, relative in network_scanner_manifest["locales"].items():
        localized = json.loads(read("src/extensions/network-scanner/" + relative))
        if "KillerScan.Engine" not in localized.get("description", ""):
            raise AssertionError(f"Network Scanner {locale} omits KillerScan.Engine")
        for key, marks in placeholders.items():
            text = localized.get("strings", {}).get(key, "")
            if any(mark not in text for mark in marks):
                raise AssertionError(
                    f"Network Scanner {locale} string {key} lost a placeholder")
        if (set(localized.get("fileSystems", {}).get("scan", {}).get("actions", {})) !=
                set(english_scanner["fileSystems"]["scan"]["actions"]) or
                set(localized.get("strings", {})) != set(english_scanner["strings"])):
            raise AssertionError(
                f"Network Scanner {locale} is missing actions or strings")
    if "escaneamento" not in json.loads(read(
            "src/extensions/network-scanner/locales/pt.json"))["description"]:
        raise AssertionError("Portuguese Network Scanner text is not Brazilian")
    if not network_scanner_license.startswith("Mozilla Public License Version 2.0"):
        raise AssertionError("Network Scanner does not ship the MPL-2.0 engine license")
    if ("1.9.9" not in network_scanner_notice or
            "MPL-2.0" not in network_scanner_notice or
            "3fdb6c81df3ae663e6c71344a6eece56e2783a8d" not in network_scanner_notice or
            "not marked \"Incompatible With Secondary Licenses\"" not in network_scanner_notice or
            "GPLv3" not in network_scanner_notice):
        raise AssertionError("Network Scanner notice does not explain the MPL engine")
    require(
        network_scanner_project,
        r'PackageReference Include="KillerScan\.Engine" Version="1\.9\.9"',
        "Network Scanner host does not pin KillerScan.Engine 1.9.9")
    require(
        network_scanner_host,
        r"fullScan:\s*false.*?DeepProbeHostAsync\(.*?"
        r"portConcurrency:\s*128.*?flushLocalDnsCache:\s*false.*?"
        r"FileShare\.None",
        "Network Scanner host does not keep quick scans and one-host probes")
    require(
        network_scanner_host,
        r"no-ports-with-mac.*?private-mac-few-ports.*?device\.SmbOs.*?"
        r"RefineStoredType\(stored\)",
        "Network Scanner host still stores the quick-scan IoT guess")
    require(
        network_scanner,
        r"hideUnidentified.*?function Show-Subnet\b.*?Get-ShownDeviceType.*?"
        r"-Directory \$false.*?function Show-Device\b.*?"
        r"segments\.Count -ge 2.*?Show-UnresolvedPath",
        "Network Scanner device rows still open another folder")
    show_subnet = re.search(
        r"function Show-Subnet\b.*?function Show-Device\b", network_scanner, re.S)
    if show_subnet is None or "Directory $true" in show_subnet.group(0):
        raise AssertionError(
            "Network Scanner device rows still open another folder")
    require(
        network_scanner_host,
        r"LocalNetwork\.Detect\(\).*?"
        r"DetectAdapters\(\).*?"
        r"existing\.adapters.*?"
        r"scanner\.Binding.*?"
        r"ScanBinding\.Available\(\).*?"
        r"GetIpAddrTable.*?"
        r"Tcpip\\Parameters\\Interfaces.*?"
        r"GetAdaptersAddresses.*?"
        r"GetAllNetworkInterfaces.*?"
        r"PrefixLength.*?"
        r"VendorDbUpdater\.UpdateAsync.*?"
        r"new SpeedTestEngine",
        "Network Scanner does not list every adapter or call the engine tools")
    require(
        network_scanner,
        r"Get-NetIPAddress.*?Win32_NetworkAdapterConfiguration.*?IPEnabled=True.*?"
        r"GetAdaptersAddresses.*?GetIpAddrTable.*?Tcpip\\Parameters\\Interfaces.*?"
        r"function Get-Adapters.*?/uiscan",
        "Network Scanner does not list every adapter or open the KillerScan window")
    require_absent(
        network_scanner_host,
        r"DeepPortsOverride|speed\.killerscan\.net",
        "Network Scanner host reaches a private engine hook or hard-codes the speed endpoint")
    engine_sources = [
        path for path in (ROOT / "src/extensions/network-scanner").rglob("*.cs")
        if "bin" not in path.parts and "obj" not in path.parts]
    if [path.name for path in engine_sources] != ["Program.cs"]:
        raise AssertionError("Network Scanner vendors KillerScan engine source")
    require(
        network_scanner,
        r"function Get-HostLocale.*?function New-NetworkItemId.*?"
        r"return 'net~' \+ \$key.*?function New-DeviceItemId.*?'dev~web~'.*?"
        r"@\('scan','--data',\$DataRoot,'--target',\$Target,'--quick'\)\) -WaitMs 800",
        "Network Scanner does not detach the subnet scan or bound its item ids")
    require(
        network_scanner_host,
        r"character == ' ' \|\| character == '\\t'",
        "Network Scanner cannot store a target that contains spaces")
    require_absent(
        network_scanner,
        r"-ExecutionPolicy|bypass|speed\.killerscan\.net",
        "Network Scanner script bypasses execution policy or calls the speed test")
    require_absent(
        network_scanner,
        r"IsNullOrWhiteSpace\(\$subject\)\) \{\s*Show-ScannerMessage",
        "Open KillerScan still stops when no subnet is selected")
    require_absent(
        network_scanner,
        r"New-Object System\.Collections\.Generic\.List\[object\]|\[OpenSamandarinNetwork\.IpAddressTable\]",
        "Network Scanner builds a list PowerShell cannot enumerate or looks up a missing type")
    require(
        network_scanner,
        r"return ,\(\[System\.Collections\.Generic\.List\[object\]\]::new\(\)\)",
        "Network Scanner unrolls an empty adapter list to null")
    require(
        network_scanner,
        r"List\[object\]\]::new\(\).*?Get-ListItems",
        "Network Scanner does not copy adapter lists without the array binder")
    live_adapters = re.search(
        r"function Get-LiveAdapters\b.*?function Get-Adapters\b",
        network_scanner, re.S)
    if (live_adapters is None or
            "Get-RegistryAdapters" not in live_adapters.group(0) or
            re.search(r"Get-IpAddressTableAdapters|Get-NetIpAdapters|Get-CimAdapters|"
                      r"Get-DotNetAdapters|Get-AddressTableAdapters|Invoke-ScannerHost|"
                      r"GetAllNetworkInterfaces|GetIPv4Properties",
                      live_adapters.group(0))):
        raise AssertionError(
            "Network Scanner listing waits on a provider that does not return")
    show_root = re.search(
        r"function Show-Root\b.*?function Show-Subnet\b", network_scanner, re.S)
    if show_root is None or "Invoke-ScannerHost" in show_root.group(0):
        raise AssertionError("Network Scanner root listing waits for ScannerHost")
    require(
        packages,
        r"fscmPanel.*?action\.PanelMenu.*?data->Item\.Id\.compare",
        "Empty panel space has no limited file-system menu")
    require(
        manifest,
        r'panelMenu.*?action\.PanelMenu',
        "File-system manifests cannot mark an action for empty panel space")
    require(
        setup,
        r"extensions\\network-scanner.*?IsPluginSelected\('networkscanner'\).*?"
        r"AddPluginDependency\('networkscanner',\s*'powershellruntime'\).*?"
        r"AddPlugin\('networkscanner',\s*'Network Scanner',\s*'1\.1\.0 \(x64\)'",
        "x64 installer does not package Network Scanner with its runtime")
    require(
        salamatrix_project,
        r"NetworkScannerFiles.*?network-scanner\\host\\bin.*?"
        r"Copy SourceFiles=\"@\(NetworkScannerFiles\)\".*?extensions\\network-scanner.*?"
        r"where dotnet.*?ScannerHost\.csproj",
        "Salamatrix build does not stage Network Scanner or skip a missing dotnet")
    require(
        salamatrix_project,
        r"WindowsScreensaverFiles.*?extensions\\windows-screensavers.*?"
        r"WindowsFontFiles.*?extensions\\windows-fonts.*?"
        r"Copy SourceFiles=\"@\(WindowsScreensaverFiles\)\".*?extensions\\windows-screensavers.*?"
        r"Copy SourceFiles=\"@\(WindowsFontFiles\)\".*?extensions\\windows-fonts",
        "Salamatrix build does not stage Windows Screensavers or Windows Fonts")
    scanner_catalog = next(
        item for item in stable_extensions_catalog.get("plugins", [])
        if item.get("id") == "network-scanner")
    scanner_hash = scanner_catalog.get("packageSha256", "")
    if (scanner_catalog.get("security") != scanner_security or
            scanner_catalog.get("packageType") != "extension" or
            scanner_catalog.get("latestVersion") != "1.0.0 (x64)" or
            re.fullmatch(r"[0-9a-f]{64}", scanner_hash) is None or
            scanner_catalog.get("dependencies") != ["powershellruntime"]):
        raise AssertionError("Network Scanner catalog entry does not match the package")
    if "\"network-scanner\": SECURITY_SCRIPT_NETWORK" not in read(
            "tools/catalogs/update_stable_plugin_catalog.py"):
        raise AssertionError("Catalog updater has no Network Scanner security map")
    for notice in (ROOT / "doc").glob("third_party*.md"):
        notice_text = notice.read_text(encoding="utf-8")
        if ("KillerScan.Engine 1.9.9" not in notice_text or
                "3fdb6c81df3ae663e6c71344a6eece56e2783a8d" not in notice_text or
                "MPL-2.0" not in notice_text):
            raise AssertionError(f"{notice.name} does not attribute KillerScan.Engine")
    process_english_keys = None
    for locale, relative in process_explorer_manifest["locales"].items():
        localized = json.loads(read(
            "src/extensions/process-explorer/" + relative))
        file_system = localized.get("fileSystems", {}).get("processes", {})
        if (not localized.get("name") or not localized.get("description") or
                set(file_system.get("columns", {})) !=
                {"pid", "status", "userName", "cpu", "memory"} or
                set(file_system.get("actions", {})) !=
                {"endTask", "endProcessTree", "openFileLocation", "properties"} or
                set(localized.get("commands", {})) !=
                {"ProcessExplorer.open"}):
            raise AssertionError(
                f"process explorer locale metadata is incomplete: {locale}")
        keys = set(localized.get("strings", {}))
        if process_english_keys is None:
            process_english_keys = keys
        elif keys != process_english_keys:
            raise AssertionError(
                f"process explorer runtime strings are incomplete: {locale}")
    process_file_system = process_explorer_manifest["fileSystems"][0]
    if (process_file_system.get("defaultFileIcon") != "default.ico" or
            not (ROOT / "src/extensions/process-explorer/default.ico").is_file()):
        raise AssertionError(
            "Process Explorer does not declare its packaged default item icon")
    columns = process_file_system.get("columns", [])
    if [column.get("id") for column in columns] != [
            "pid", "status", "cpu", "memory", "userName"] or not all(
                columns[index].get("numeric") for index in (0, 2, 3)):
        raise AssertionError("Process Explorer detailed columns are incomplete")
    actions = process_explorer_manifest["fileSystems"][0].get("actions", [])
    if ([action.get("id") for action in actions if not action.get("separator")] !=
            ["endTask", "endProcessTree", "openFileLocation", "properties"] or
            not actions[2].get("separator") or
            actions[3].get("refresh", True) or actions[4].get("refresh", True)):
        raise AssertionError("Process Explorer context actions are incomplete")
    commands = process_explorer_manifest.get("commands", [])
    if (len(commands) != 1 or not commands[0].get("toolbar") or
            commands[0].get("menu") != "none" or
            commands[0].get("path") !=
            "salamatrix:ProcessExplorer!processes" or
            commands[0].get("handler")):
        raise AssertionError("Process Explorer toolbar command is incomplete")
    require(
        process_explorer,
        r"Get-Process -IncludeUserName.*?MainModule.*?ModuleName.*?"
        r"FileName.*?GetExecutablePath\(.*?\$process\.Id.*?"
        r"Test-ProcessSuspended.*?UserName.*?"
        r"GetPrivateWorkingSet.*?compactName=.*?columns=@\{.*?pid=.*?"
        r"status=.*?userName=.*?cpu=.*?memory=.*?fileIcon.*?"
        r"knownExecutablePaths.*?minimumSampleSeconds.*?ProcessorCount.*?"
        r"TotalProcessorTime.*?Count -ge 32",
        "Process Explorer does not publish Task Manager fields and executable icons")
    require(
        process_explorer,
        r"GetPrivateWorkingSet.*?\[uint64\]\$privateWorkingSet\)\.ToString\(.*?"
        r"InvariantCulture.*?memory=\$memoryText",
        "Process Explorer does not publish its memory value as raw bytes")
    if not columns[3].get("size"):
        raise AssertionError(
            "Process Explorer memory column does not declare byte-size semantics")
    require(
        manifest + packages,
        r'ReadBoolean\(columnValue, "size".*?column\.Numeric = true.*?'
        r'SALCFG_SIZEFORMAT.*?PrintDiskSize.*?Columns\[index\]\.Size',
        "Salamatrix size columns do not follow the user's panel size format")
    require(
        process_explorer,
        r"List\[hashtable\].*?\$item = @\{.*?\.Add\(\$item\).*?"
        r"file_system\.UpdateItems",
        "Process Explorer does not publish its snapshot in one batch")
    require(
        process_explorer,
        r"QueryFullProcessImageName.*?CreateToolhelp32Snapshot.*?"
        r"TerminateProcess.*?ShellExecuteEx.*?ui\.FileProperties",
        "Process Explorer process actions are not functional")
    require(
        packages,
        r"salamander\.ui\.fileProperties.*?SHObjectProperties.*?"
        r"SHOP_FILEPATH",
        "File Properties is not hosted by Salamander through SHObjectProperties")
    for worker_source, marker in (
            (powershell_worker, "FileProperties"),
            (python_worker, "file_properties"),
            (javascript_worker, "fileProperties"),
            (php_worker, "fileProperties"),
            (lua_worker, "file_properties")):
        if marker not in worker_source or "salamander.ui.fileProperties" not in worker_source:
            raise AssertionError("File Properties runtime facade parity is incomplete")
    require(
        packages,
        r"command\.Path.*?ManifestAllowsCapability.*?panels\.write.*?"
        r"ChangePanelPath.*?PANEL_SOURCE",
        "Declarative toolbar path does not navigate the active panel natively")
    require(
        plugins1 + plugins2,
        r"ExecuteToolbarCommand.*?PluginIfaceForMenuExt\.ExecuteMenuItem.*?"
        r"ExecuteMenuItem2.*?plugin->ExecuteToolbarCommand",
        "Registered Extension Bar commands still depend on plugin-menu visibility")
    require(
        packages,
        r"PrivateExtractIconsW.*?HasSimplePluginIcon.*?FileIcon.*?"
        r"SalamatrixExtractFileIcon",
        "Salamatrix FS items do not resolve native file icons")
    require(
        packages,
        r"SalamatrixCreatePngIcon.*?CreateIconFromResourceEx",
        "Salamatrix FS items do not decode transport-safe PNG icons")
    require(
        packages,
        r'FindStringMember\(itemJson, "iconPng", &item\.IconPng\).*?'
        r'item\.IconPng\.size\(\) > 131068',
        "Salamatrix FS parser does not accept bounded iconPng values")
    require(
        packages,
        r"UpdateFileSystemItem\(.*?destination->Item\.IconPng.*?"
        r"destination->Item = incoming->Item",
        "Salamatrix FS refresh does not replace and invalidate changed PNG icons")
    require(
        manifest + packages,
        r"defaultFileIcon.*?DefaultFileIcon.*?"
        r"SalamatrixExtractFileIcon\(DefaultFileIcon",
        "Salamatrix FS does not apply its manifest default file icon fallback")
    require(
        packages,
        r"CompareFilesFromFS.*?Item\.Id.*?strcmp",
        "Salamatrix FS icon-cache comparator does not use stable item identity")
    icon_compare = re.search(
        r"virtual int WINAPI CompareFilesFromFS\(.*?"
        r"(?=\n    virtual void WINAPI SetupView\()",
        packages, re.MULTILINE | re.DOTALL)
    if (icon_compare is None or
            "SalamatrixFsTransferActCustomData" in icon_compare.group(0)):
        raise AssertionError(
            "Salamatrix FS icon-cache ordering still changes with the active sort column")
    require(
        packages,
        r"SalamatrixFileSystemNameText.*?CompactName.*?COLUMN_ID_CUSTOM",
        "Salamatrix FS compact names are not selected by panel view mode")
    require(
        fileswn4,
        r"nameColumn->ID == COLUMN_ID_CUSTOM.*?nameColumn->GetText",
        "Salamatrix FS compact names are not selected by panel view mode")
    require(
        filesmap,
        r"nameColumn->ID == COLUMN_ID_CUSTOM.*?nameColumn->GetText.*?"
        r"GetTextExtentPoint32\(dc, s, len",
        "Salamatrix FS item widths ignore the displayed compact name")
    require(
        filesbx2,
        r"index == 0.*?column->ID == COLUMN_ID_NAME.*?panel->SortType == stName.*?"
        r"column->ID == COLUMN_ID_CUSTOM.*?panel->SortType == stCustom.*?"
        r"index == 0.*?st = stName.*?column->ID == COLUMN_ID_CUSTOM\).*?"
        r"ChangeCustomSortType",
        "Plugin custom columns do not select or display their active sort order")
    require(
        fileswn3,
        r"FillPluginCustomSortCache.*?GetText.*?SortType == stCustom.*?"
        r"Is\(ptPluginFS\).*?SortPluginCustomNameExtAux",
        "Plugin custom columns are not sorted through their text callbacks")
    require(
        fileswn3,
        r"ParsePluginCustomNumber.*?strtod.*?KiB.*?multiplier",
        "Numeric plugin custom columns ignore numeric values or memory units")
    if "SHGetFileInfoW" in packages:
        raise AssertionError(
            "Salamatrix file icons still depend on extension associations")
    require(
        packages,
        r"FindStringMember\(itemJson, \"fileIcon\", &item\.FileIcon\)",
        "Salamatrix FS item parser drops the native file icon path")
    require(
        packages,
        r"if \(currentPath.*?CachedItems\.clear\(\).*?"
        r"if \(succeeded\).*?CacheReady = TRUE",
        "Failed background listings can leave the FS in an infinite retry loop")
    require(
        packages,
        r"action\.Separator.*?AppendMenuW\(menu, MF_SEPARATOR.*?"
        r"AppendMenuW\(menu, MF_STRING.*?action\.Refresh",
        "Salamatrix FS context menu does not support localized separators and refresh policy")
    require(
        packages,
        r"FSE_PATHCHANGED.*?CacheReady.*?StartThrobber",
        "Salamatrix FS does not show panel loading activity for an empty cache")
    require(
        packages,
        r"SalamatrixFileSystemColumnText.*?InsertColumn",
        "Salamatrix FS does not validate and render custom item columns")
    require(
        packages,
        r"ListingFileSystem.*?FindRawMember\(itemJson, \"columns\"",
        "Salamatrix FS does not validate custom item column payloads")
    require(
        packages,
        r"class PackageManager::OpenFileSystem.*?RefreshThreadProc.*?"
        r"RefreshInBackground.*?StartBackgroundRefresh.*?"
        r"ListCurrentPath.*?CachedItems.*?StartBackgroundRefresh",
        "Salamatrix FS listing is not cached and executed asynchronously")
    require(
        packages,
        r"void Close\(\).*?InterlockedExchange\(&ShuttingDown, 1\).*?"
        r"InterlockedCompareExchange\(&CloseState, 1, 0\).*?"
        r"EnterCriticalSection\(&RefreshThreadLock\).*?"
        r"refreshThread = RefreshThread.*?RefreshThread = NULL.*?"
        r"WaitForThreadWithSentMessageDispatch.*?CloseHandle\(refreshThread\).*?"
        r"InterlockedExchange\(&CloseState, 2\).*?SetEvent\(CloseCompleteEvent\)",
        "Salamatrix FS Close is not idempotent or does not synchronously join refresh")
    require(
        packages,
        r"virtual ~OpenFileSystem\(\).*?Close\(\).*?"
        r"DeleteCriticalSection\(&CacheLock\).*?"
        r"DeleteCriticalSection\(&RefreshThreadLock\)",
        "Salamatrix FS destructor does not close before destroying embedded locks")
    require(
        packages,
        r"class PackageManager::FileSystemExtension.*?"
        r"LiveFileSystems.*?RetiredFileSystems.*?"
        r"virtual void WINAPI CloseFS.*?LiveFileSystems\.erase.*?"
        r"if \(!retire\).*?opened->Close\(\).*?"
        r"RetiredFileSystems\.push_back\(opened\)",
        "Salamatrix CloseFS deletes instead of synchronously closing and retiring the object")
    require_absent(
        packages,
        r"virtual void WINAPI CloseFS\(.*?delete fs",
        "Salamatrix CloseFS still frees the FS allocation")
    require(
        packages,
        r"virtual ~FileSystemExtension\(\).*?"
        r"fileSystems\.swap\(LiveFileSystems\).*?RetiredFileSystems.*?"
        r"fileSystems\[index\]->Close\(\).*?delete fileSystems\[index\].*?"
        r"DeleteCriticalSection\(&FileSystemsLock\)",
        "Salamatrix FS quarantine is not finally destroyed at extension teardown")
    for guarded_callback in ("ChangePath", "ListCurrentPath", "Event"):
        require(
            packages,
            rf"virtual .*?{guarded_callback}\(.*?IsShuttingDown\(\)",
            f"Salamatrix retired FS {guarded_callback} callback does not reject shutdown")
    require_absent(
        packages,
        r"LifetimeState|LifetimeRegistry|CallbackGuard|RefreshWorkerContext",
        "Salamatrix FS still uses unsafe callback-entry registry/refcount lifetime guards")
    salamatrix_plugin = read("src/plugins/salamatrix/salamatrix.cpp")
    salamatrix_header = read("src/plugins/salamatrix/salamatrix.h")
    require(
        salamatrix_header,
        r"ReleasePluginDataInterface\(CPluginDataInterfaceAbstract\* pluginData\);",
        "Salamatrix plugin interface must release FS plugin-data objects")
    require(
        salamatrix_plugin,
        r"CPluginInterface::ReleasePluginDataInterface\(.*?"
        r"ReleaseSalamatrixFileSystemPluginData\(pluginData\);",
        "Salamatrix FS plugin-data object is leaked and later reused after release")
    require(
        packages,
        r"IsValidSalamatrixFileSystemItemData\(.*?"
        r"ReleasePluginData\(CFileData& file, BOOL isDir\).*?"
        r"IsValidSalamatrixFileSystemItemData.*?"
        r"delete reinterpret_cast<SalamatrixFileSystemItemData\*>\(file\.PluginData\).*?"
        r"file\.PluginData = 0;",
        "Salamatrix FS row release must reject invalid plugin-data and clear the row pointer")
    require(
        packages,
        r"ContextMenu\(.*?"
        r"IsValidSalamatrixFileSystemItemData\(.*?"
        r"data = reinterpret_cast<SalamatrixFileSystemItemData\*>\(file->PluginData\)",
        "Salamatrix FS context menu must reject stale row plugin-data before dereference")
    require(
        packages,
        r"GetInfoLineContent\(.*?"
        r"IsValidSalamatrixFileSystemItemData\(",
        "Salamatrix FS information line must reject stale row plugin-data")
    require(
        packages,
        r"SalamatrixFileSystemColumnText\(.*?"
        r"IsValidSalamatrixFileSystemItemData\(data\)",
        "Salamatrix FS custom columns must reject stale row plugin-data")
    require(
        packages,
        r"RefreshInBackground.*?if \(InterlockedCompareExchange\(&ShuttingDown, 0, 0\) == 0\).*?PostPanelRefresh\(\).*?InterlockedCompareExchange\(\s*&RefreshThreadRunning",
        "Salamatrix FS refresh worker publishes Idle only after its final object access")
    require(
        packages,
        r"void PackageManager::Shutdown\(\).*?"
        r"CancelFileSystemListingForShutdown\(Packages\[index\]->Id\).*?"
        r"ExecutionsIdleEvent",
        "shutdown must cancel extension-FS listings before waiting for executions")
    require_absent(
        packages,
        r"virtual ~OpenFileSystem\(\).*?CancelFileSystemListingForShutdown\(RefreshPackageId\)",
        "normal extension-FS close must not stop the persistent runtime")
    listing_body = re.search(
        r"virtual BOOL WINAPI ListCurrentPath\(.*?"
        r"(?=\n    virtual BOOL WINAPI TryCloseOrDetach)",
        packages, re.MULTILINE | re.DOTALL)
    if listing_body is None or "Owner->ListFileSystem" in listing_body.group(0):
        raise AssertionError(
            "Salamatrix FS still executes runtime listing synchronously on the UI path")
    require(
        setup,
        r"extensions\\process-explorer.*?IsPluginSelected\('processexplorer'\)",
        "x64 installer does not package Process Explorer")
    require(
        setup,
        r"AddPluginDependency\('processexplorer',\s*'powershellruntime'\)",
        "x64 installer does not select the Process Explorer runtime")
    require(
        setup,
        r"AddPlugin\('processexplorer',\s*'Process Explorer'",
        "x64 installer does not offer Process Explorer")
    require(
        salamatrix_project,
        r"ProcessExplorerFiles.*?process-explorer.*?"
        r"Copy SourceFiles=\"@\(ProcessExplorerFiles\)\".*?"
        r"extensions\\process-explorer",
        "Salamatrix build does not stage Process Explorer")
    if "panels.write" not in hardware_monitor_manifest.get("capabilities", []):
        raise AssertionError(
            "Hardware Monitor toolbar path command cannot change the active panel")
    if hardware_monitor_manifest["fileSystems"][0].get("openHandler"):
        raise AssertionError(
            "Hardware Monitor incorrectly uses an action handler to list a directory")
    require(
        hardware_monitor,
        r"invocation\.path.*?categoryId.*?viewId.*?file_system\.UpdateItems",
        "Hardware Monitor does not list category contents from its FS path")
    if "param([hashtable]$Strings)" in hardware_monitor:
        raise AssertionError(
            "Hardware Monitor rejects ConvertFrom-Json localization objects")
    require(
        hardware_monitor,
        r"Win32_PhysicalMemoryArray.*?MemoryDevices.*?"
        r"mem-slots-used.*?mem-slots-free.*?ConfiguredClockSpeed",
        "Hardware Monitor does not expose occupied and free RAM slots")
    require(
        hardware_monitor,
        r"pagefile-\$i.*?slotName.*?-replace '\[\\\\/\]'.*?"
        r"'cpu'.*?viewId -eq 'usage'.*?Get-CpuUsageInfo.*?"
        r"'memory'.*?viewId -eq 'usage'.*?Get-PhysicalMemoryInfo",
        "Hardware Monitor does not expose safe RAM slots and nested usage views")
    require(
        packages,
        r"opened->GetPath\(\).*?data->Item\.Id.*?ChangePanelPathToPluginFS",
        "Salamatrix FS does not navigate into extension-provided directories")
    require(
        packages,
        r"GetSupportedServices\(\).*?FS_SERVICE_VIEWFILE.*?ViewFile\(.*?ExecuteDefault",
        "Salamatrix FS leaf items do not advertise and dispatch their default action")
    require(
        packages,
        r"Invocation\(.*?parentWindow.*?GetMainWindowHWND\(\)",
        "Salamatrix FS actions do not receive their invoking parent window")
    require(
        packages,
        r"ScopedExclusiveSRWLock\(SRWLOCK\* lock, HWND mainWindow\).*?"
        r"MsgWaitForMultipleObjects\(.*?QS_SENDMESSAGE.*?PeekMessage.*?"
        r"ExecuteFileSystemAction\(.*?GetMainWindowHWND\(\)",
        "Salamatrix silently drops FS actions while a background listing is active")
    require(
        packages,
        r"isDir == 2.*?GetParentPath\(\).*?ChangePanelPathToPluginFS",
        "Salamatrix FS parent item skips directly to the global root")
    require(
        packages,
        r"if \(forceRefresh\).*?RefreshRequested.*?"
        r"FSE_ACTIVATEREFRESH \|\|.*?FSE_TIMER.*?ShouldRefreshPeriodically.*?"
        r"RequestDataRefresh",
        "Salamatrix FS does not limit timer refreshes by virtual path depth")
    require(
        packages,
        r"GetPanelItem\(\s*panel, &enumeration, &isDir\).*?panelItemIndex.*?"
        r"panelItemIds.*?AppendPanelNavigation\(&invocation, panel, data\)",
        "Salamatrix FS actions do not receive the current panel order")
    require(
        packages,
        r"maxNavigationItems = 64.*?firstItem.*?lastItem.*?"
        r"for \(size_t index = firstItem; index < lastItem; \+\+index\)",
        "Salamatrix passes an unbounded panel order on the worker command line")
    require(
        packages,
        r"if \(executed && selected != NULL && selected->Refresh\).*?"
        r"opened->ExecuteDefault\(file, panel\)",
        "Salamatrix FS default actions do not respect refresh=false")
    if hardware_monitor_manifest["fileSystems"][0].get("refreshDepth") != 2:
        raise AssertionError(
            "Hardware Monitor refreshes static root or category paths")
    if hardware_monitor_manifest["fileSystems"][0].get("refreshPaths") != [
            "cpu/usage", "memory/usage", "sensors/temperatures",
            "sensors/fans", "sensors/voltages", "sensors/all"]:
        raise AssertionError(
            "Hardware Monitor does not limit timer refreshes to dynamic views")
    require(
        packages,
        r"PeriodicRefreshPaths\.empty\(\).*?relativePath.*?"
        r"PeriodicRefreshPaths\[index\]",
        "Salamatrix ignores file-system refreshPaths")
    root_items = hardware_monitor_manifest["fileSystems"][0].get("rootItems", [])
    if [item.get("id") for item in root_items] != [
            "cpu", "gpu", "memory", "motherboard", "network", "sensors",
            "storage", "device-manager"]:
        raise AssertionError(
            "Hardware Monitor root categories are not declared for synchronous listing")
    expected_device_actions = {
        "updateDriver", "disableDevice", "uninstallDevice", "scanDevices",
        "deviceProperties"}
    for language, relative in hardware_monitor_manifest.get("locales", {}).items():
        localized = json.loads(read(
            "src/extensions/hardware-monitor/" + relative))
        localized_fs = localized.get("fileSystems", {}).get("hardware-info", {})
        if not localized_fs.get("rootItems", {}).get("device-manager"):
            raise AssertionError(
                f"Hardware Monitor {language} locale omits Device Manager")
        if set(localized_fs.get("actions", {})) != expected_device_actions:
            raise AssertionError(
                f"Hardware Monitor {language} locale has incomplete device actions")
        if not localized.get("categories", {}).get("deviceManager"):
            raise AssertionError(
                f"Hardware Monitor {language} locale omits the device category")
        localized_strings = localized.get("strings", {})
        if not all(localized_strings.get(key) for key in (
                "disableDevice", "uninstallDevice", "confirmDeviceAction")):
            raise AssertionError(
                f"Hardware Monitor {language} locale has incomplete confirmations")
    require(
        packages,
        r"Path\.c_str\(\), provider\.c_str\(\).*?rootItems\.empty.*?"
        r"AddItem\(dir, pluginData, item",
        "Salamatrix FS does not synchronously list manifest rootItems")
    require(
        packages,
        r"Invocation\(\"list\".*?RefreshPath\.c_str\(\)",
        "Salamatrix FS does not pass the current virtual path to list handlers")
    if not all(marker in hardware_monitor for marker in (
            "Get-CimInstance Win32_PnPEntity", "PNPClass", "PNPDeviceID",
            "'device-manager'", "deviceProperties", "DeviceProperties_RunDLL",
            "LaunchDeviceProperties", "DevicePropertiesRunDll",
            "invocation.parentWindow",
            "updateDriver", "DiShowUpdateDevice", "disableDevice",
            "/disable-device", "uninstallDevice", "/remove-device",
            "scanDevices", "/scan-devices")):
        raise AssertionError(
            "Hardware Monitor Device Manager hierarchy and actions are incomplete")
    require_absent(
        hardware_monitor,
        r"WaitForInputIdle|MainWindowHandle|SetWindowPos|rundll32\.exe",
        "Hardware Monitor still polls and repositions Device Properties")
    require(
        hardware_monitor,
        r"viewId\.StartsWith\('device-class-'\).*?Substring.*?"
        r"Get-DeviceManagerItems \$deviceClass",
        "Hardware Monitor does not decode a selected PnP class before listing devices")
    require(
        manifest + packages + json.dumps(hardware_monitor_manifest),
        r"itemIdPrefix.*?ItemIdPrefix.*?data->Item\.Id\.compare",
        "Device Manager actions are not scoped to matching FS items")
    event_fs = event_viewer_manifest["fileSystems"][0]
    if event_fs.get("refreshIntervalMs") != 0:
        raise AssertionError(
            "Event Viewer still queues background listings behind its modal dialog")
    if [item.get("id") for item in event_fs.get("rootItems", [])] != [
            "custom-views", "windows-logs", "applications-services"]:
        raise AssertionError("Event Viewer root log hierarchy is incomplete")
    if not all(marker in event_viewer for marker in (
            "Get-WinEvent -ListLog", "IsClassicLog", "Get-EventRecord",
            "-MaxEvents 250", "EventRecordID=$recordId", "Show-EventDetails",
            "ToXml()", "$Salamander.ui.Dialog", "'textbox'",
            "eventNavigation", "toolbarheader", "dialog.Show()", "$true)",
            "panelItemIds", "panelItemIndex", "$nextIndex",
            "-MaxEvents 1")):
        raise AssertionError(
            "Event Viewer does not expose log hierarchy, events, and native details")
    require_absent(
        event_viewer,
        r"function Get-AdjacentEvent|EventRecordID [<>] \$RecordId",
        "Event Properties navigation ignores the current panel sort order")
    require_absent(
        event_viewer,
        r"Show-EventDetails.*?Get-WinEvent -LogName \$LogName -MaxEvents 500",
        "Event Properties still blocks its initial display on a 500-event query")
    require(
        event_viewer,
        r"Add-EventDialogControl \$dialog @\('label', 'metadata'.*?"
        r"width=400;height=70",
        "Event Properties metadata is not rendered as a bounded multiline label")
    require(
        event_viewer,
        r"@\('button', 'close'.*?@\{x=350;y=312;width=60.*?"
        r"@\('textbox', 'message'.*?width=400.*?"
        r"@\('textbox', 'xml'.*?width=400",
        "Event Properties content blocks do not share the Close-button right edge")
    require(
        event_viewer,
        r"function Get-EventRecord.*?foreach \(\$attempt in 1\.\.5\).*?"
        r"Get-WinEvent.*?-FilterXPath.*?Start-Sleep -Milliseconds 75.*?"
        r"if \(\$handler -eq 'openEvent'\).*?Get-EventRecord.*?"
        r"Salamander\.ui\.MessageBox",
        "Event Properties can still disappear silently after a transient event query failure")
    require(
        json.dumps(event_viewer_manifest) + event_viewer,
        r'"id"\s*:\s*"logged".*?"dateTime"\s*:\s*true.*?'
        r'ToUnixTimeMilliseconds\(\).*?InvariantCulture',
        "Event Viewer Date and Time is not backed by a locale-independent UTC sort key")
    require(
        event_viewer,
        r"function Limit-EventDialogText.*?\$limit = 30000.*?"
        r"IsHighSurrogate.*?textTruncated.*?"
        r"\$message = Limit-EventDialogText.*?"
        r"\$xml = Limit-EventDialogText.*?"
        r"\$dialog = .*?try \{.*?finally \{ \$dialog\.Close\(\) \}",
        "Event Properties can leak a dialog or overflow host transport on a large event")
    require(
        event_viewer,
        r"'toolbarheader',\s*'eventNavigation'.*?buttonMask=0x30.*?"
        r"\$result -eq 5.*?\$result -eq 6.*?"
        r"\$offset = if \(\$result -eq 5\) \{ -1 \} else \{ 1 \}",
        "Event navigation does not use the native Up/Down toolbar commands")
    require(
        ui_implementation,
        r"ControlKindToolbarHeader.*?HIWORD\(wParam\).*?"
        r"TLBHDR_MODIFY.*?TLBHDR_BOTTOM.*?EndDialog\(hwnd, toolbarCommand\)",
        "native toolbar-header commands are not returned to modal runtime dialogs")
    require(
        read("src/plugins/salamatrix/salamatrix_manifest.h") + manifest +
        packages + fileswn3,
        r"bool DateTime.*?ReadBoolean\(columnValue, \"dateTime\".*?"
        r"SALAMATRIX_FS_DATETIME_COLUMN.*?"
        r"SalamatrixFormatFileSystemDateTime.*?LOCALE_USER_DEFAULT.*?"
        r"salamatrixDateTimeColumn.*?salamatrixSortKey",
        "dateTime columns do not separate the UTC sort key from user-locale display text")
    runtime_workers = [
        read("src/plugins/javascriptruntime/runtime/salamatrix_worker.mjs"),
        read("src/plugins/pythonruntime/runtime/salamatrix_worker.py"),
        read("src/plugins/powershellruntime/runtime/salamatrix_worker.ps1"),
        read("src/plugins/phpruntime/runtime/salamatrix_worker.php"),
        read("src/plugins/luaruntime/runtime/salamatrix_worker.lua")]
    if not all("resizable" in worker.lower() for worker in runtime_workers):
        raise AssertionError(
            "Resizable native dialogs are not exposed by every runtime provider")
    require(
        packages,
        r'FindBoolMember\(\s*payloadJson, "resizable", &options\.Resizable\)',
        "Salamatrix host ignores the runtime dialog resizable option")
    require(
        packages,
        r'dialog\.destroy.*?DestroyDialog\(dialog\).*?'
        r'InterlockedExchange\(&package->FileSystemActionPending, FALSE\)',
        "Closing a modal FS action still waits for worker teardown before reopening")
    for demo_manifest in (
            javascript_demo_manifest, python_demo_manifest,
            lua_demo_manifest, php_demo_manifest, powershell_demo_manifest):
        if demo_manifest["fileSystems"][0].get("refreshIntervalMs") != 0:
            raise AssertionError(
                "A demo FS still refreshes continuously without a data change")
    if "resizable=false" not in read(
            "src/plugins/salamatrix/salamatrix_ai.h"):
        raise AssertionError(
            "Model-visible UI contract omits the resizable dialog option")
    for language, relative in event_viewer_manifest.get("locales", {}).items():
        localized = json.loads(read("src/extensions/event-viewer/" + relative))
        if (not localized.get("descriptionLabel") or
                not localized.get("textTruncated") or
                not localized.get("openErrorTitle") or
                "{0}" not in localized.get("openError", "")):
            raise AssertionError(
                f"Event Viewer {language} locale omits required dialog text")
    require(
        event_viewer,
        r"subPath = @\(\).*?parts\.Count -gt 2.*?"
        r"subPath\[0\].*?-replace '\^log-'.*?Add-PagedEventRows \$logName.*?"
        r"decodedPath.*?-replace '\^log-node-'.*?decodedPath -join '/'",
        "Event Viewer does not decode nested log ids before querying Windows")
    require(
        event_viewer,
        r"function Add-PagedEventRows.*?Get-WinEvent -LogName \$logName.*?"
        r"-MaxEvents \$take.*?GetLogNames\(\)",
        "Event Viewer still loads a whole log before the first panel row")
    require(
        setup,
        r"extensions\\event-viewer.*?IsPluginSelected\('eventviewer'\).*?"
        r"AddPluginDependency\('eventviewer',\s*'powershellruntime'\).*?"
        r"AddPlugin\('eventviewer',\s*'Event Viewer'",
        "x64 installer does not package Event Viewer with its runtime")
    require(
        salamatrix_project,
        r"EventViewerFiles.*?event-viewer.*?"
        r"Copy SourceFiles=\"@\(EventViewerFiles\)\".*?extensions\\event-viewer",
        "Salamatrix build does not stage Event Viewer")
    require(
        read("src/plugins/salamatrix/salamatrix_poc.h"),
        r"CreatePocRuntimeServices.*?new \(std::nothrow\) Runtime::RuntimeServices.*?"
        r"RunAllPoc.*?Runtime::RuntimeServices\* services",
        "Salamatrix PoC still places the multi-megabyte RuntimeServices object on the stack")
    require(
        setup,
        r"extensions\\hardware-monitor.*?IsPluginSelected\('hardwaremonitor'\)",
        "x64 installer does not package Hardware Monitor")
    require(
        setup,
        r"AddPluginDependency\('hardwaremonitor',\s*'powershellruntime'\)",
        "x64 installer does not select the Hardware Monitor runtime")
    require(
        salamatrix_project,
        r"HardwareMonitorFiles.*?hardware-monitor.*?"
        r"Copy SourceFiles=\"@\(HardwareMonitorFiles\)\".*?"
        r"extensions\\hardware-monitor",
        "Salamatrix build does not stage Hardware Monitor")
    require(
        salamatrix_project,
        r"HardwareMonitorFiles.*?Exclude=.*?copy-sensor-dlls\.bat.*?"
        r"Delete Files=.*?copy-sensor-dlls\.bat",
        "Salamatrix build ships the Hardware Monitor developer copy helper")
    require(
        hardware_monitor,
        r"salamanderRoot.*?msvcp140\.dll.*?env:PATH.*?Add-Type.*?finally.*?"
        r"env:PATH = \$originalPath",
        "Hardware Monitor does not resolve its shared VC runtime from Salamander")
    require(
        hardware_monitor,
        r"GetAllSensorsPacked.*?FreePackedSensors.*?"
        r"Get-HardViewSensorInfo.*?ValidateSet\('Temperature', 'Fan', 'Voltage', 'All'\).*?"
        r"BitConverter\]::ToDouble.*?Temperature.*?RPM.*?Throughput.*?B/s",
        "Hardware Monitor does not enumerate and format all HardView sensors")
    require(
        hardware_monitor,
        r"viewId -eq 'temperatures'.*?Get-HardViewSensorInfo.*?'Temperature'.*?"
        r"viewId -eq 'fans'.*?Get-HardViewSensorInfo.*?'Fan'.*?"
        r"viewId -eq 'voltages'.*?Get-HardViewSensorInfo.*?'Voltage'.*?"
        r"viewId -eq 'all'.*?Get-HardViewSensorInfo.*?'All'.*?"
        r"id='temperatures'.*?id='fans'.*?id='voltages'.*?id='all'",
        "Hardware Monitor does not expose focused and complete sensor views")
    require(
        hardware_monitor,
        r"Get-SmartStorageInfo.*?DiskInfoToolkit\.StorageManager.*?"
        r"ReloadStorages.*?SmartAttributes.*?RawValueULong.*?"
        r"Get-PhysicalDisk.*?Get-StorageReliabilityCounter.*?"
        r"HealthStatus.*?PowerOnHours.*?"
        r"components.Count -gt 3.*?detailId.*?"
        r"viewId -eq 'smart'.*?Get-SmartStorageInfo \$strings \$detailId",
        "Hardware Monitor does not expose read-only SMART and NVMe information")
    require(
        hardware_monitor,
        r"Get-SmartStorageCacheView.*?directory=\$true.*?"
        r"Where-Object \{ \$_\.id -eq \$DiskId \}",
        "Hardware Monitor does not group SMART information by physical disk")
    require(
        hardware_monitor,
        r"Get-HidDeviceInfo.*?HidSharp\.DeviceList.*?GetHidDevices.*?"
        r"VendorID.*?ProductID.*?viewId -eq 'hid'",
        "Hardware Monitor does not expose installed HID device information")
    require(
        hardware_monitor,
        r"Get-SmbiosMemoryInfo.*?LibreHardwareMonitor\.Hardware\.SMBios.*?"
        r"MemoryDevices.*?ConfiguredVoltage.*?viewId -eq 'spd'",
        "Hardware Monitor does not expose safe SPD-like SMBIOS module information")
    require(
        hardware_monitor,
        r"ConvertTo-SafeHardwareItemName.*?Replace\('\\', ' - '\).*?"
        r"Replace\('/', ' - '\).*?subItem\.name = ConvertTo-SafeHardwareItemName.*?"
        r"Count -ge 32.*?Get-CimInstance Win32_PnPEntity -ErrorAction Stop \| ForEach-Object",
        "Hardware Monitor does not sanitize FS item names before atomic AddItems")
    for redundant_library in (
            "HardwareWrapper.deps.json", "HardwareWrapper.runtimeconfig.json",
            "msvcp140.dll", "vcruntime140.dll", "vcruntime140_1.dll",
            "hostpolicy.dll"):
        require_absent(
            hardware_wrapper_project,
            rf'<Copy SourceFiles=.*?{re.escape(redundant_library)}',
            f"Hardware Monitor still stages redundant {redundant_library}")
        require(
            hardware_wrapper_project,
            rf'RedundantHardwareMonitorFile Include=.*?{re.escape(redundant_library)}',
            f"Hardware Monitor does not clean stale {redundant_library}")
    require(
        lock_inspector,
        r"CloseMainWindow.*?confirmEnd.*?\.Kill\(\)",
        "File Lock Inspector does not separate graceful close from forced termination")
    require(
        lock_inspector,
        r"target_side\.CreateTab",
        "File Lock Inspector cannot open the process location")
    require(
        lock_inspector,
        r"clipboard\.CopyText",
        "File Lock Inspector cannot copy its report")
    inspector_commands = lock_inspector_manifest.get("commands", [])
    if not inspector_commands or not inspector_commands[0].get("toolbar"):
        raise AssertionError(
            "File Lock Inspector is not available in Extension Bar")
    require(
        lock_inspector,
        r"SetPreferredAppModeDelegate.*?"
        r"AllowDarkModeForWindowDelegate.*?"
        r"Set-ExtensionDarkMode.*?"
        r"UseVisualStyleBackColor\s*=\s*\$false.*?"
        r"FlatStyle\s*=\s*'Flat'.*?"
        r"MouseOverBackColor.*?MouseDownBackColor.*?"
        r"EnableHeadersVisualStyles\s*=\s*\$false.*?"
        r"DwmSetWindowAttribute.*?"
        r"application\.Appearance\(\).*?windowsDarkMode",
        "File Lock Inspector does not follow Salamander's explicit Windows dark scheme")
    require(
        lock_inspector,
        r"application\.Appearance\(\).*?EnableImmersiveDarkMode\(\).*?"
        r"Application\]::EnableVisualStyles\(\)",
        "File Lock Inspector enables WinForms visual styles before its dark-mode process opt-in")
    require(
        lock_inspector,
        r"\$theme\s*=\s*'Explorer'.*?"
        r"\$theme\s*=\s*'DarkMode_Explorer'.*?"
        r"SetWindowTheme\(.*?\$theme.*?"
        r"SendMessage\(.*?0x031A",
        "File Lock Inspector does not refresh controls with class-appropriate visual themes")
    require_absent(
        lock_inspector,
        r"System\.Windows\.Forms\.MessageBox",
        "File Lock Inspector still opens an unthemed WinForms message box")
    require(
        lock_inspector,
        r"if \(-not \$hasUsableSelection\).*?"
        r"ui\.MessageBox\(.*?selectFile.*?"
        r"Initialize-RestartManager",
        "File Lock Inspector does not explain missing panel selections")
    require(
        salamatrix,
        r"SalamanderLanguageID\s*=\s*salamander->GetCurrentSalamanderLanguageID",
        "framework does not capture Salamander's selected language")
    require(
        packages,
        r"CurrentSalamanderLocale.*?manifest\.Locales.*?ParseLocaleText",
        "framework package locales do not use Salamander's selected language")
    require(
        packages,
        r"packageMenuCommandCount\s*>\s*1.*?"
        r"Manifest\.Name.*?"
        r"AddSubmenuStart.*?"
        r"AddMenuItem.*?"
        r"AddSubmenuEnd",
        "multi-command extensions do not get a named extension submenu")
    require(
        packages,
        r'salamander\.host\.language.*?languageId.*?locale',
        "framework package host does not expose the selected Salamander language")
    require(
        packages,
        r'salamander\.host\.appearance.*?'
        r'DarkModeIsWindowsDarkSchemeSelected\(\).*?windowsDarkMode',
        "framework package host does not expose the explicit Windows dark scheme")
    require(
        panel_tooltips,
        r"Is\(ptPluginFS\).*?PluginData\.GetInfoLineContent\(.*?"
        r"AppendTipText\(text, textSize, info\).*?return;",
        "plugin file-system tooltips do not reuse item information-line details")
    require(
        panel_tooltips,
        r"ValidFileData\s*&\s*\(VALID_DATA_DATE\s*\|\s*VALID_DATA_TIME\).*?"
        r"FormatTipFileTime.*?ValidFileData\s*&\s*VALID_DATA_SIZE",
        "generic panel tooltips render invalid date or size metadata")
    require(
        packages,
        r"GetInfoLineContent\(.*?data->Item\.ColumnValues.*?"
        r"Columns\[index\]\.Name\.c_str\(\).*?value\.c_str\(\).*?"
        r"return buffer\[0\] != '\\0';",
        "Salamatrix FS tooltips do not expose declared item column values")
    require(
        powershell_worker,
        r'ScriptMethod Appearance.*?salamander\.host\.appearance',
        "PowerShell runtime does not expose Salamander appearance")
    require(
        packages,
        r'salamander\.host\.windowIcon.*?'
        r'DarkModeIsWindowsDarkSchemeSelected\(\).*?'
        r'CreateSVGIcon\(preferredPath, 32\).*?'
        r'GetMainWindowHWND\(\).*?SerializeWindowIcon\(icon\)',
        "Salamatrix does not provide extension/main-window icon fallback to workers")
    require(
        powershell_worker,
        r"Invoke-Host -Method 'salamander\.host\.windowIcon'.*?"
        r"ExtensionWindowIconFilter : IMessageFilter.*?"
        r"WM_SETICON.*?ICON_BIG.*?ICON_SMALL.*?"
        r"Application\]::AddMessageFilter\(\$filter\)",
        "PowerShell worker does not apply the extension icon to top-level windows")
    require(
        powershell_worker + packages,
        r'ScriptMethod MessageBox.*?buttons.*?icon.*?'
        r'MB_YESNO.*?MB_ICONWARNING',
        "PowerShell message boxes cannot use themed confirmations and error icons")
    require(
        setup,
        r"AddPlugin\('gitworktreenavigator',\s*'Git Worktree Navigator'",
        "x64 installer does not offer Git Worktree Navigator as a plugin")
    require(
        setup,
        r"extensions\\git-worktree-navigator.*?"
        r"IsPluginSelected\('gitworktreenavigator'\)",
        "x64 installer does not package the selected Git Worktree Navigator")
    require(
        setup,
        r"AddPluginDependency\('powershellruntime',\s*'salamatrix'\).*?"
        r"AddPluginDependency\('gitworktreenavigator',\s*"
        r"'powershellruntime'\)",
        "x64 installer does not include Git Worktree Navigator dependencies")
    require(
        setup,
        r"AddPlugin\('filelockinspector',\s*'File Lock Inspector'",
        "x64 installer does not offer File Lock Inspector as a plugin")
    require(
        setup,
        r"Salamatrix Progress Demo\\\*.*?recursesubdirs.*?"
        r"IsPluginSelected\('salamatrixdemos'\)",
        "x64 installer omits the Automation.JScript extension icon")
    require(
        setup,
        r"extensions\\file-lock-inspector.*?"
        r"IsPluginSelected\('filelockinspector'\)",
        "x64 installer does not package the selected File Lock Inspector")
    require(
        setup,
        r"AddPluginDependency\('powershellruntime',\s*'salamatrix'\).*?"
        r"AddPluginDependency\('filelockinspector',\s*"
        r"'powershellruntime'\)",
        "x64 installer does not include File Lock Inspector dependencies")

    require(
        codeql_workflow,
        r"name: Decide whether to analyze.*?runs-on: ubuntu-latest.*?id: codeql_gate",
        "CodeQL still decides whether to analyze on a Windows runner")
    require(
        codeql_workflow,
        r"name: Analyze C\+\+ \(MSBuild\).*?"
        r"needs: decide.*?"
        r"windows-2025.*?ubuntu-latest.*?"
        r"Skip analysis when no main-project C\+\+ changed",
        "CodeQL required analysis check does not succeed on Ubuntu when analysis is skipped")
    require(
        codeql_workflow,
        r"uses: actions/checkout@v4.*?submodules: recursive",
        "CodeQL does not checkout the HardView submodule recursively")
    require(
        codeql_workflow,
        r"Install Lua runtime dependency.*?build-third-party-libs\.ps1 -Triplet x64-windows -NoDefaultFeatures -ManifestFeature lua-runtime -SkipLegacyCopy",
        "CodeQL does not install only the Lua runtime dependency")
    require_absent(
        csvlib,
        r"index - rowSeek > 0",
        "CSV row detection compares an unsigned difference with zero")
    require_absent(
        bzip2_decoder,
        r"GetInputProcessedSize\(\) - packPos > 0",
        "BZip2 decoder compares an unsigned difference with zero")
    require_absent(
        ai,
        r"Options\.Text\s*=\s*LoadAssistantString\([^)]*\)\.c_str\(\)",
        "Salamatrix AI control options retain pointers to temporary labels")
    require_absent(
        local_llama,
        r"Options\.Text\s*=\s*AssetStatus\(\)\.c_str\(\)",
        "Local Llama status control retains a pointer to a temporary label")

    require(
        codeql_workflow,
        r"Setup MSVC Developer Command Prompt.*?Install Lua runtime dependency.*?Initialize CodeQL",
        "CodeQL starts tracing before the Lua dependency build")
    require_absent(
        salmon,
        r'sprintf\(name, "%%s%%s\.INF"',
        "Bug reporter builds an unbounded report path")
    require_absent(
        regedt_fs5,
        r"wcscpy\(ptr, name\)",
        "Registry copy uses an unbounded subkey copy")
    require_absent(
        regedt_finddlg,
        r"wcscpy\(ptr, name\)",
        "Registry search uses an unbounded subkey copy")
    require_absent(
        viewer,
        r"strcpy\(newText, Text\)|strcpy\(FileName, name\)|strcat\(text, selection\)",
        "Viewer history, file names, or status text use an unbounded copy")
    require(
        viewer,
        r"lstrcpyn\(DefaultConvert, Configuration\.DefaultConvert, _countof\(DefaultConvert\)\).*?StringCchPrintf\(text \+ strlen\(text\), _countof\(text\) - strlen\(text\),",
        "Viewer configuration or status text does not retain an explicit capacity")
    require_absent(
        viewer3,
        r"sprintf\(text, LoadStr\(IDS_FILEALREADYEXIST\), fileName\)",
        "Viewer overwrite warning formats a path without a capacity")
    require_absent(
        salamdr1,
        r"strcpy\(Configuration\.LoadedSLGName, Configuration\.SLGName\)",
        "Loaded SLG name is copied without its destination capacity")
    require_absent(
        viewer3,
        r"_snprintf_s\(text, _countof\(text\), _TRUNCATE, LoadStr\(IDS_FILEALREADYEXIST\), fileName\)",
        "Viewer overwrite warning still uses a non-constant printf format")
    require(
        viewer3,
        r"strstr\(fmt, \"%s\"\).*lstrcpyn\(text \+ prefixLen, fileName, _countof\(text\) - prefixLen\)",
        "Viewer overwrite warning does not insert the path with a bounded copy")
    require(
        pr_msbuild_workflow,
        r"matrix\.platform.*?-ne 'x64'.*?owner\.Name -eq 'HardwareWrapper'.*?continue",
        "PR build does not exclude the x64-only HardwareWrapper on other platforms")
    require(
        hardware_wrapper_project,
        r"<TargetFramework>net9\.0</TargetFramework>.*?"
        r"<MSBuildWarningsAsMessages>.*?MSB3277</MSBuildWarningsAsMessages>",
        "HardwareWrapper does not narrowly allow the prebuilt HardView framework warning")
    require(
        hardware_wrapper_project,
        r'HardwareWrapper\.cpp">.*?<DisableSpecificWarnings>4267;',
        "upstream HardwareWrapper narrowing warnings are not scoped to its source file")
    require_absent(
        hardware_wrapper_project,
        r"<ItemDefinitionGroup(?:(?!</ItemDefinitionGroup>).)*"
        r"<DisableSpecificWarnings>4267;",
        "HardwareWrapper suppresses narrowing warnings for the entire project")

    require(plugins1, r"CPluginData::InitDLL", "dynamic menu InitDLL lifecycle is missing")
    require(plugins1, r"PluginIfaceForMenuExt\.BuildMenu", "dynamic menu interface BuildMenu call is missing")
    require(plugins2, r"SupportDynMenuExt.*?BuildMenu", "dynamic menu rebuild path is missing")
    require(salamatrix, r"CPluginInterface::Connect.*?SalamatrixPackages->Refresh\(\)",
            "Salamatrix Connect does not re-evaluate package runtime states")

    wsl = read("src/wslnav.cpp")
    require(wsl, r"Lxss", "WSL enumeration does not read the Lxss registry key")
    require(wsl, r"RegEnumKeyExW", "WSL enumeration does not walk registry subkeys")
    require(wsl, r"DistributionName", "WSL enumeration does not read DistributionName")
    require(wsl, r"\bState\b", "WSL enumeration does not read the distribution State")
    require(wsl, r"wsl\.localhost", "WSL roots are not \\wsl.localhost paths")
    require_absent(wsl, r"wsl\.exe|CreateProcess|CreateFile",
                   "WSL enumeration starts a distribution or opens its filesystem")
    require(read("src/drivelst.h"), r"drvtWsl", "Change Drive has no WSL drive type")
    require(read("src/drivelst.cpp"), r"AddWslDistributions",
            "Change Drive does not add installed distributions")
    require(read("src/wslnav.h"), r"IsWslAvailable",
            "Configuration cannot ask whether WSL is installed")
    require(read("src/drivelst.cpp"),
            r"if \(!Configuration\.ChangeDriveShowWslDriveBar\)\s*return;",
            "WSL entries are still added when the checkbox is off")
    require(read("src/drivelst.cpp"), r"separatorPending",
            "An empty WSL block can still insert a separator")
    require(read("src/drivelst.cpp"), r"ChangeDriveBlockOrder",
            "Change Drive ignores the saved block order")
    require(read("src/dialogs5.cpp"),
            r"TLBHDRMASK_TOP \| TLBHDRMASK_UP \| TLBHDRMASK_DOWN \| TLBHDRMASK_BOTTOM",
            "The Change Drive order list has no move-to-end toolbar")
    require(read("src/dialogs5.cpp"),
            r"IDC_CHD_SHOWWSLDRIVEBAR && HIWORD\(wParam\) == BN_CLICKED\)\s*SyncWslBlockOrderRow",
            "The order list does not update when the WSL checkbox changes")
    require(read("src/dialogs5.cpp"),
            r"FindChangeDriveBlockRow\(HBlockList, 'w'\).*?ListView_DeleteItem\(HBlockList, existing\).*?"
            r"HiddenWslOrder.*?order\[insertAt\] = 'w'",
            "An unchecked WSL option still leaves its row in the order list")
    require(read("src/lang/texts.rc2"), r"Windows Subsystem for &Linux",
            "The WSL checkbox has no localized name")
    require(read("src/lang/texts.rc2"), r"Windows Subsystem for Linux was not found\.",
            "A missing WSL installation has no tooltip text")
    sdk_order = (r"GetSalamanderForOperations\(HWND panel\).*?"
                 r"LookupFileIconPng\(.*?CopyMovePaths\(.*?DeletePaths\(.*?"
                 r"RenamePath\(.*?CreateDirectoryPath\(")
    require(read("src/plugins/shared/spl_gen.h"), sdk_order,
            "SDK path methods are not appended after GetSalamanderForOperations")
    require(read("src/plugins.h"), sdk_order,
            "Concrete SDK path methods do not follow the abstract order")
    packages = read("src/plugins/salamatrix/salamatrix_packages.cpp")
    require(packages, r"salamander\.icons\.lookup", "Host does not dispatch icon lookup")
    require(packages,
            r'BOOL showStatus = TRUE;.*?FindBoolMember\(.*?"showStatus".*?'
            r'OpenOperationProgressEx\(',
            "Operation progress must default to visible status and honor per-call overrides")
    require(read("src/worker.cpp"),
            r'OpenExternalOperationProgress\(const char\* title,\s*'
            r'BOOL showStatus\).*?script->ShowStatus = showStatus',
            "External progress status must be configured per session")
    require(read("src/salamatrix_file_access.cpp"),
            r'OpenOperationProgress\(const char\* title\).*?'
            r'OpenOperationProgressEx\(title, TRUE\).*?'
            r'OpenOperationProgressEx\(.*?OpenExternalOperationProgress\(title, showStatus\)',
            "Existing operation-progress callers must retain the visible-status default")
    require(read("src/dialogs.cpp"),
            r'Script->ShowStatus \|\| Script->ExternalProgress != NULL.*?'
            r'IDB_PAUSERESUME',
            "Hiding transfer text must retain pause/resume for external sessions")
    require(packages, r"salamander\.fileOperations\.copyPaths",
            "Host does not dispatch explicit path copy")
    require(packages, r'return "icons"', "Icon calls do not require the icons capability")
    require(read("src/plugins/salamatrix/salamatrix_ai.h"), r'"icons"',
            "The assistant contract does not know the icons capability")
    require(ai_contract,
            r'operationProgress.*?showStatus=true.*?false hides transfer-only status text',
            "The assistant contract does not describe operation-progress status visibility")
    require(read("doc/salamatrix-automation-api.md"), r"copyPaths",
            "The automation API does not document copyPaths")
    require(read("doc/salamatrix-automation-api.md"),
            r'operationProgress.*?showStatus.*?defaults to `true`',
            "The automation API does not document operation-progress status defaults")
    require(read("src/pathops.cpp"), r"137, 80, 78, 71",
            "Icon PNG output does not start with the PNG signature")
    require(read("src/fileswn1.cpp"), r"GetFileIcon\(",
            "Tree View does not resolve icons with GetFileIcon")
    for provider in ("javascriptruntime", "pythonruntime", "powershellruntime",
                     "phpruntime", "luaruntime"):
        require(read(f"src/plugins/{provider}/{provider}.cpp"),
                r"response\(Salamatrix::Runtime::Protocol::MaxFrameBytes\)",
                provider + " still uses a reply buffer smaller than one icon batch")
    require(read("src/plugins/automation/salamatrixbridge.cpp"),
            r"response\(Salamatrix::Runtime::Protocol::MaxFrameBytes\)",
            "Automation bridge still uses a reply buffer smaller than one icon batch")
    worker_methods = {
        "src/plugins/javascriptruntime/runtime/salamatrix_worker.mjs":
            r"copyPaths",
        "src/plugins/pythonruntime/runtime/salamatrix_worker.py":
            r"copy_paths",
        "src/plugins/powershellruntime/runtime/salamatrix_worker.ps1":
            r"CopyPaths",
        "src/plugins/phpruntime/runtime/salamatrix_worker.php":
            r"copyPaths",
        "src/plugins/luaruntime/runtime/salamatrix_worker.lua":
            r"copy_paths",
        "src/plugins/automation/runtime/salamatrix_worker.py":
            r"copy_paths",
        "src/plugins/automation/runtime/salamatrix_worker.ps1":
            r"CopyPaths",
        "src/plugins/automation/runtime/salamatrix_worker.php":
            r"copyPaths",
    }
    for relative, pattern in worker_methods.items():
        worker = read(relative)
        require(worker, pattern, relative + " is missing explicit path copy")
        require(worker, r"salamander\.icons\.lookup",
                relative + " is missing icon lookup")
    protected_read = {
        "src/plugins/javascriptruntime/runtime/salamatrix_worker.mjs":
            r"beginElevatedRead",
        "src/plugins/pythonruntime/runtime/salamatrix_worker.py":
            r"begin_elevated_read",
        "src/plugins/powershellruntime/runtime/salamatrix_worker.ps1":
            r"BeginElevatedRead",
        "src/plugins/phpruntime/runtime/salamatrix_worker.php":
            r"beginElevatedRead",
        "src/plugins/luaruntime/runtime/salamatrix_worker.lua":
            r"begin_elevated_read",
    }
    for relative, pattern in protected_read.items():
        worker = read(relative)
        require(worker, r"salamander\.files\.beginElevatedRead",
                relative + " does not open a protected read")
        require(worker, r"salamander\.files\.hash",
                relative + " does not hash through the host")
        require(worker, r"salamander\.files\.locks",
                relative + " does not query file locks")
        require(worker, pattern, relative + " is missing the protected-read method")

    checksum_workers = {
        "src/plugins/javascriptruntime/runtime/salamatrix_worker.mjs":
            (r"hashFile", "const checksum = {", "const icons = {"),
        "src/plugins/pythonruntime/runtime/salamatrix_worker.py":
            (r"hash_file", "class _Checksum:", "class _Icons:"),
        "src/plugins/powershellruntime/runtime/salamatrix_worker.ps1":
            (r"HashFile", "$checksum = [pscustomobject]@{}", "$application ="),
        "src/plugins/phpruntime/runtime/salamatrix_worker.php":
            (r"hashFile", "class SalamatrixChecksum {", "class SalamatrixIcons {"),
        "src/plugins/luaruntime/runtime/salamatrix_worker.lua":
            (r"hash_file", "local checksum = {}", "local icons = {}"),
    }
    checksum_options = ("operation", "status", "target", "totalDone", "totalSize", "cancelPath", "cancelStorageKey")
    checksum_session_methods = ("createHasher", "hashFileWithSession", "destroyHasher")
    for relative, (method, start_marker, end_marker) in checksum_workers.items():
        worker = read(relative)
        start = worker.index(start_marker)
        end = worker.index(end_marker, start + len(start_marker))
        facade = worker[start:end]
        require(facade, r"salamander\.checksum\.algorithms",
                relative + " is missing checksum algorithm discovery")
        require(facade, r"salamander\.checksum\.hashFile",
                relative + " is missing the checksum host method")
        require(facade, method, relative + " is missing its public checksum facade")
        for option in checksum_options:
            require(facade, option,
                    relative + " does not forward checksum option " + option)
        for session_method in checksum_session_methods:
            require(facade, session_method,
                    relative + " does not expose reusable checksum session method " + session_method)

    packages = read("src/plugins/salamatrix/salamatrix_packages.cpp")
    manifest_cpp = read("src/plugins/salamatrix/salamatrix_manifest.cpp")
    require(
        manifest_cpp,
        r"ReadString\(actionValue, \"cancelStorageKey\", false, action\.CancelStorageKey.*?"
        r"IsIdentifier\(action\.CancelStorageKey\)",
        "file-system cancel keys must be parsed and validated in the manifest")
    file_system_action = cpp_function(
        packages, "BOOL PackageManager::ExecuteFileSystemAction(")
    require(
        file_system_action,
        r"!action\.CancelStorageKey\.empty\(\).*?ManifestAllowsCapability\(.*?"
        r"\"storage\".*?Storage->SetBoolean\(",
        "manifest cancellation actions must signal storage without starting another runtime")
    execute_command = cpp_function(packages, "BOOL PackageManager::ExecuteCommand(")
    require(
        execute_command,
        r"InterlockedCompareExchange\(&ShuttingDown,\s*FALSE,\s*FALSE\).*?"
        r"InterlockedCompareExchange\(&package->Stopping,\s*FALSE,\s*FALSE\).*?"
        r"session->Stop\(\)",
        "an active one-shot extension command must stop during package shutdown")
    require(
        execute_command,
        r'backgroundFileSystemListing\s*=\s*_stricmp\(commandId,\s*"salamatrix\.fileSystem\.list"\).*?'
        r'if \(!backgroundFileSystemListing\)\s*\{\s*'
        r'package->Operations = operations;\s*ReleaseProgress\(package\);\s*\}.*?'
        r'const bool zipProgressOpen = !backgroundFileSystemListing.*?'
        r'const bool operationOpen = !backgroundFileSystemListing.*?'
        r'if \(!backgroundFileSystemListing\)\s*\{\s*'
        r'ReleaseProgress\(package\);\s*package->Operations = NULL;\s*\}',
        "background file-system refresh must not close or overwrite a concurrent action's progress context")
    require(
        packages,
        r"BOOL ChecksumProgressCancelled\(.*?PackageStopping.*?"
        r"InterlockedCompareExchange\(context->PackageStopping.*?"
        r"ChecksumProgressStorageFlag\(context, context->CancelStorageKey\)",
        "checksum callbacks must observe shutdown and storage cancellation")
    require(
        packages,
        r"hasStorageCapability = ManifestAllowsCapability\(\s*package->Manifest,\s*\"storage\"\s*\).*?"
        r"cancelStorageKey.*?ConfigureChecksumProgress\(",
        "checksum cancellation storage must respect the extension storage capability")
    require(packages,
            r"backgroundChecksumHash\s*=\s*method == \"salamander\.checksum\.hashFile\"\s*\|\|\s*method == \"salamander\.checksum\.hashFileWithSession\"",
            "checksum requests are still marshalled synchronously through the UI thread")
    require(packages,
            r"if \(StartsWith\(method, \"salamander\.checksum\.\"\)\)\s*return \"files\.read\"",
            "checksum methods do not require the files.read capability")
    require(
        packages,
        r"ChecksumPluginService checksumService;\s*"
        r"if \(useChecksum && !checksumService\.Open\(\)\).*?"
        r"checksumService\.HashFileWithSession\(",
        "checksum session hashing calls an unopened provider and crashes at RIP=0")
    require(
        packages,
        r"ChecksumPluginService checksumService;\s*"
        r"if \(useChecksum && !checksumService\.Open\(\)\).*?"
        r"checksumService\.HashFile\(",
        "one-shot checksum hashing calls an unopened provider and crashes at RIP=0")
    dispatch_count = len(re.findall(
        r'if \(method == "salamander\.checksum\.(?:hashFile|createHasher|destroyHasher)" \|\|',
        packages))
    if dispatch_count != 1:
        raise AssertionError("checksum hash dispatch must have exactly one implementation")
    checksum_plugin = read("src/plugins/checksum/checksum.cpp")
    require(checksum_plugin, r"SalamanderChecksumHashFileV1",
            "Checksum does not export the shared hash service entry point")
    require(checksum_plugin, r"SalamanderChecksumCreateHasherV1",
            "Checksum does not export the reusable hasher constructor")
    require(checksum_plugin, r"SalamanderChecksumHashFileV2",
            "Checksum does not export session-based hashing")
    require(checksum_plugin, r"SalamanderChecksumDestroyHasherV1",
            "Checksum does not export reusable hasher cleanup")
    require(checksum_plugin,
            r"finalSize\.QuadPart != fileSize\.QuadPart",
            "Checksum can report a digest for a file that changed size during hashing")

    require(
        read("src/refsclone.cpp") + read("src/worker.cpp"),
        r"SameCloneVolume.*?dwVolumeSerialNumber.*?"
        r"DeviceIoControl\(\s*target, FSCTL_DUPLICATE_EXTENTS_TO_FILE.*?"
        r"Rewind\(source, target\).*?return FALSE.*?"
        r"!copyAsEncrypted && !useSpeedLimit &&\s*TryRefsBlockClone",
        "ReFS cloning is not limited to the same volume or does not rewind after failure")
    require(
        read("src/worker.cpp"),
        r'OperationJournalRecord\("move", op->SourceName, op->TargetName, "copied"\).*?'
        r"DeleteFileW\(sourcePath\.c_str\(\)\).*?"
        r'OperationJournalRecord\("move", op->SourceName, op->TargetName, "committed"\)',
        "A cross-volume move deletes the source before the copy is recorded")
    require(
        read("src/fileswn2.cpp") + read("src/pathops.cpp") + read("src/mainwnd3.cpp"),
        r"SalShowTreeViewContextMenu\(hwnd, GET_X_LPARAM\(lParam\), GET_Y_LPARAM\(lParam\)\).*?"
        r"SalTryTreeViewFileCommand\(command\).*?"
        r"SalTryTreeViewFileCommand\(CM_PROPERTIES\).*?"
        r"SalTryTreeViewFileCommand\(CM_CREATEDIR\)",
        "Tree View does not route its context menu through the focused path")
    require(
        read("src/opjournal.cpp"),
        r'state == "pending" \|\| state == "copied" \|\| state == "failed" \|\| state == "open"',
        "Operation recovery does not treat an unfinished copy as unresolved")
    require(
        read("src/opjournal.cpp"),
        r"v2\\tformat",
        "The operation journal does not identify records written by this build")
    require(
        read("src/opjournal.cpp"),
        r"SALAMATRIX_STORAGE_JOURNAL_EXTENSION",
        "Interrupted file operations are not stored in Salamatrix storage")
    require(
        read("src/opjournal.cpp"),
        r"SaveConfiguration",
        "Operation journal changes are not written back to the active configuration")
    require_absent(
        read("src/opjournal.cpp"),
        r"FILE_APPEND_DATA",
        "The operation journal still appends a log file")
    require(
        read("src/opjournal.cpp"),
        r"hadBytes && !JournalHasFormat\(\)\)\s*DeleteJournalFile",
        "A journal written before the current header is offered as a failed operation")
    require(
        read("src/opjournal.cpp") + read("src/worker.cpp"),
        r"OperationJournalWriteOpen.*?JournalRememberOpenOperation\(script\).*?"
        r"if \(!Error && !\*dlgData\.CancelWorker && !journalOpenKeys\.empty\(\)\)\s*"
        r"OperationJournalCommitOpen",
        "A killed file operation does not leave the selected items recorded")
    require(
        read("src/salamdr1.cpp"),
        r"currentCfgDoesNotExist \|\| !configLoaded\)\s*OperationJournalDiscard\(\)",
        "A new configuration keeps an operation journal when its registry key opens")
    require(
        read("src/dialogs4.cpp"),
        r"journalWasEnabled.*?ttDataFromWindow && !journalWasEnabled.*?OperationJournalDiscard\(\)",
        "Enabling recovery keeps a journal written while the option was off")
    require(
        read("src/opjournal.cpp"),
        r'sprintf_s\(number, "%d", values\[used\]\)',
        "Recovery counts are not formatted from a literal")
    require(
        read("src/opjournal.cpp"),
        r"StripTrailingSeparators",
        "Recovery still opens a directory path that ends with a separator")
    require(
        read("src/opjournal.cpp"),
        r"if \(!move \|\| targetExists\)",
        "A directory copy falls back to moving the directory")
    require(
        read("src/opjournal.cpp"),
        r"SalCopyMovePaths.*?SAL_PATHOP_CANCEL.*?MSGBOXEX_YESNOCANCEL \| MB_ICONWARNING.*?"
        r"IDS_OPJOURNAL_DISCARD.*?answer == DIALOG_NO.*?DeleteJournalFile.*?"
        r"answer != DIALOG_YES",
        "Interrupted-operation recovery does not offer Yes, Discard, and Cancel")
    require(
        read("src/opjournal.cpp") + read("src/mainwnd3.cpp") + read("src/salamdr1.cpp"),
        r"WM_USER_OPERATIONRECOVERY.*?OperationJournalDiscard",
        "Recovery does not wait for the main window, or a new configuration keeps an old journal")
    require(
        read("src/opjournal.cpp") + read("src/dialogs4.cpp") + read("src/mainwnd2.cpp") + read("src/cfgdlg.h"),
        r"if \(!Configuration\.OperationJournal\)\s*return;.*?OperationJournal = FALSE.*?"
        r'"Operation Journal".*?OperationJournal,',
        "Interrupted-operation recovery is not off until the user enables it")
    require(
        read("src/lang/lang.rc"),
        r"IDC_OPERATION_JOURNAL",
        "File Operations is missing the recovery checkbox")
    require(
        read("src/lang/texts.rc2"),
        r'IDS_OPJOURNAL_DISCARD, "&Discard"',
        "Discard button text is missing")
    require_absent(
        read("src/opjournal.cpp"),
        r"MB_YESNO \| MB_ICONWARNING",
        "Recovery still uses Yes/No and deletes the record for every answer except Yes")
    require_absent(
        read("src/opjournal.cpp"),
        r"copied > 0 \? MB_YESNO",
        "Recovery still hides Yes and No when no verified copy remains")
    require_absent(
        read("src/opjournal.cpp"),
        r"sprintf_s\([^;\n]*LoadStr",
        "A localized recovery string is passed to sprintf_s as its format")
    for folder in (
            "arabic", "bulgarian", "catalan", "chinesesimplified", "chinesetraditional",
            "croatian", "czech", "danish", "dutch", "finnish", "french", "german",
            "greek", "hebrew", "hungarian", "indonesian", "italian", "japanese",
            "korean", "lithuanian", "norwegian", "polish", "portuguese", "romanian",
            "russian", "slovak", "slovenian", "spanish", "swedish", "turkish",
            "ukrainian", "vietnamese"):
        translated = read(f"translations/{folder}/salamand.slt")
        for string_id in ("15006", "15007", "15008", "15009", "15010",
                          "15011", "15012", "15013"):
            if f"{string_id},1,\"" not in translated:
                raise AssertionError(f"{folder} is missing string {string_id}")
        body = re.search(r'15007,1,"([^"]*)"', translated)
        if body is None or body.group(1).count("%d") != 3:
            raise AssertionError(f"{folder} journal prompt does not contain three counts")
        if '1877,1,68,294,24,1,"' not in translated:
            raise AssertionError(f"{folder} File Operations page is missing the recovery checkbox")
        dialog = translated.find("[DIALOG 1085]")
        dialog_end = translated.find("\n[", dialog + 10) if dialog >= 0 else -1
        page = translated[dialog:dialog_end] if dialog >= 0 and dialog_end > dialog else ""
        if ("299,318,1,\"" not in page or "1107,1,264,294,40,1," not in page or
                "1158,1,164,294,82,1,\"" not in page):
            raise AssertionError(f"{folder} Change Drive page does not fit the order list")
        if '13133,1,"' not in translated or '13134,1,"' not in translated:
            raise AssertionError(f"{folder} is missing the Extensions menu strings")
    mainwnd3 = read("src/mainwnd3.cpp")
    require(
        main_menu,
        r"CML_PLUGINS,.*?IDS_MENU_EXT,.*?CML_EXTENSIONS,.*?IDS_MENU_EXT_MANAGER,.*?"
        r"CM_PLUGINS,.*?IDS_MENU_PLG_LASTCMD,.*?CM_LAST_PLUGIN_CMD,.*?CML_OPTIONS,",
        "Extensions menu is not between Plugins and Options")
    require(
        mainwnd3,
        r"void FillExtensionsMenu\(.*?BuildChangeDriveMenu\(.*?CM_LAST_PLUGIN_CMD.*?"
        r"UpdateLastCommandItem\(",
        "Extensions menu does not mirror the Salamatrix Change Drive menu and Last Command")
    require(
        mainwnd3,
        r"BackspaceAction == 1.*?CM_LPARENTDIR : CM_RPARENTDIR,.*?"
        r"CM_LBACK : CM_RBACK",
        "Go To menus do not move the Backspace shortcut with the Keyboard setting")
    require(
        mainwnd3,
        r"0x61ffffff.*?0x62000001.*?_stricmp\(plugin->DLLName, .salamatrix\\\\salamatrix\.spl.\).*?"
        r"ExecuteMenuItem2\(.*?ExecuteToolbarCommand\(",
        "Extensions commands lose their Salamatrix command identifiers")
    packages = {
        "share-link": ("sharelink", "Share Link", "powershellruntime"),
        "delivery-package": ("deliverypackage", "Delivery Package", "powershellruntime"),
        "folder-plan": ("folderplan", "Folder Plan", "powershellruntime"),
    }
    catalog_by_id = {
        item.get("id"): item for item in stable_extensions_catalog.get("plugins", [])
    }
    for package, (installer_id, title, runtime) in packages.items():
        catalog_entry = catalog_by_id.get(package)
        if (catalog_entry is None or catalog_entry.get("packageType") != "extension" or
                catalog_entry.get("name", {}).get("english") != title or
                runtime not in catalog_entry.get("dependencies", [])):
            raise AssertionError(f"{package} is missing from the stable extension catalog")
        manifest = json.loads(read(f"src/extensions/{package}/extension.json"))
        if manifest.get("schema") != 2 or manifest.get("runtime") != "PowerShell":
            raise AssertionError(f"{package} is not a schema 2 PowerShell extension")
        if set(manifest.get("locales", {})) != expected_locales:
            raise AssertionError(f"{package} does not declare every supported locale")
        for icon_name in (manifest.get("icon"), manifest.get("iconDark")):
            icon_path = ROOT / "src/extensions" / package / str(icon_name)
            if not icon_path.is_file() or "<svg" not in icon_path.read_text(encoding="utf-8"):
                raise AssertionError(f"{package} is missing a light or dark SVG icon")
        english = json.loads(read(f"src/extensions/{package}/locales/en.json"))
        english_keys = set(english.get("strings", {}))
        command_ids = {command.get("id") for command in manifest.get("commands", [])}
        script = read(f"src/extensions/{package}/main.ps1")
        used_keys = set(re.findall(r"\$[Ss]trings\.([A-Za-z]+)", script))
        if not used_keys <= english_keys:
            raise AssertionError(
                f"{package} uses strings missing from English: {sorted(used_keys - english_keys)}")
        for locale, relative in manifest["locales"].items():
            localized = json.loads(read(f"src/extensions/{package}/" + relative))
            if set(localized.get("commands", {})) != command_ids:
                raise AssertionError(f"{package} commands are incomplete in {locale}")
            if set(localized.get("strings", {})) != english_keys:
                raise AssertionError(f"{package} strings differ from English in {locale}")
            for key, value in localized.get("strings", {}).items():
                if (re.findall(r"\{[0-9]+\}", value) !=
                        re.findall(r"\{[0-9]+\}", english["strings"][key]) or
                        value.count("\n") != english["strings"][key].count("\n")):
                    raise AssertionError(
                        f"{package} placeholder mismatch in {locale}:{key}")
            if locale != "en" and localized.get("name") == english.get("name"):
                raise AssertionError(f"{package} leaves its name in English for {locale}")
        require(
            setup,
            rf"AddPlugin\('{installer_id}',\s*'{re.escape(title)}'",
            f"x64 installer does not offer {title}")
        require(
            setup,
            rf"extensions\\{re.escape(package)}.*?IsPluginSelected\('{installer_id}'\)",
            f"x64 installer does not package {title}")
        require(
            setup,
            rf"AddPluginDependency\('{installer_id}',\s*'{runtime}'\)",
            f"x64 installer does not select the runtime for {title}")
        require(
            read("src/plugins/salamatrix/vcxproj/salamatrix.vcxproj"),
            rf"extensions\\{re.escape(package)}",
            f"Salamatrix build does not stage {title}")
    require(
        read("src/salamatrix-sdk/native-ui-runtime/salamatrix_ui.cpp"),
        r"ES_MULTILINE \| ES_AUTOVSCROLL \| WS_VSCROLL;\s*"
        r"if \(!control->ReadOnly\)\s*style \|= ES_WANTRETURN;",
        "An editable multiline Salamatrix editor does not accept Enter")
    for package in ("share-link", "delivery-package", "folder-plan"):
        script = read(f"src/extensions/{package}/main.ps1")
        require(script, r"AddControl\(", f"{package} does not place Salamatrix controls explicitly")
        require_absent(
            script, r"ui\.Dialog\([^)]*\$true",
            f"{package} opens a resizable dialog with unused client area")
    require(
        read("src/extensions/share-link/main.ps1"),
        r"selectedCount.*?foldersNotShared.*?HttpWebRequest.*?"
        r"Get-QrBitmap.*?yesNo.*?failedNoLink.*?responseNoLink",
        "Share Link can upload more than one file or claim a link without a QR code")
    require(
        read("src/extensions/share-link/main.ps1"),
        r"serviceHelp",
        "Share Link does not explain the HTTPS service contract")
    require(
        read("src/extensions/delivery-package/main.ps1"),
        r"SHA256.*?sourceLength.*?WriteAllLines\(\(Join-Path \$destination 'CONTENTS\.txt'\)",
        "Delivery Package writes its checksum list before the copied sizes match")
    require(
        read("src/extensions/folder-plan/main.ps1"),
        r"Write-FolderPlan \$planPath \$plan.*?state = 'committed'.*?state = 'pending'",
        "Folder Plan moves files before its journal or forgets a move that did not finish")
    require_absent(
        read("src/extensions/folder-plan/main.ps1"),
        r"MovePaths\(",
        "Folder Plan still hands the move to a dialog that returns before the files move")
    qr_spec = importlib.util.spec_from_file_location(
        "share_link_qr", ROOT / "src/extensions/share-link/qr.py")
    qr_module = importlib.util.module_from_spec(qr_spec)
    qr_spec.loader.exec_module(qr_module)
    qr_expected = {
        ("A", 0): ("3f594cfc1843904d93447f4958be7aa4114f4062fecb67b78c5ea20479846f04", 1, 0, 21),
        ("HELLO", 2): ("28bc72b3a74e226d925fc60e14807402ac1b5ae878e55637a20347d5a77284d4", 1, 2, 21),
        ("https://example.com/a", None): (
            "a4333f7db0bd1e57970ea6398e2f9d609b25b1af72d7557d09a777cb35d3c376", 2, 2, 25),
    }
    for (text, mask), (digest, version, used_mask, size) in qr_expected.items():
        matrix, got_version, got_mask = qr_module.encode(text, mask)
        bits = "".join("1" if cell else "0" for row in matrix for cell in row)
        if (hashlib.sha256(bits.encode("ascii")).hexdigest() != digest or
                got_version != version or got_mask != used_mask or len(matrix) != size):
            raise AssertionError(f"QR matrix changed for {text!r} mask {mask}")

    generated_docs = subprocess.run(
        [sys.executable, "-B",
         str(ROOT / "tools" / "generate_salamatrix_automation_reference.py"),
         "--check"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    if generated_docs.returncode != 0:
        raise AssertionError(
            "generated Salamatrix HTML documentation is stale: "
            + generated_docs.stderr.strip()
        )

    print("Salamatrix regression source contracts passed.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except AssertionError as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        raise SystemExit(1)
