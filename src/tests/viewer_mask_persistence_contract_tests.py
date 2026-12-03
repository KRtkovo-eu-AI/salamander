# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Anchor the startup fallback check on the stored LoadConfig result. | Journal discard now precedes the recovery branch, so the old if (!LoadConfig) call site is gone. | https://github.com/KRtkovo-eu-AI/salamander/issues/880 | Grok 4.7 |
# | 2026-11-05 | Require post-load TAR-family association restoration. | Guard the issue #748 archive association ownership fix. | https://github.com/KRtkovo-eu-AI/salamander/issues/748 | Composer |

from pathlib import Path
import re


REPOSITORY_ROOT = Path(__file__).resolve().parents[2]
PLUGINS = REPOSITORY_ROOT / "src" / "plugins2.cpp"
STARTUP = REPOSITORY_ROOT / "src" / "salamdr1.cpp"
CONFIGURATION = REPOSITORY_ROOT / "src" / "mainwnd2.cpp"
PERSISTENCE = REPOSITORY_ROOT / "src" / "salamdr2.cpp"


def main() -> None:
    plugins = PLUGINS.read_text(encoding="utf-8")
    startup = STARTUP.read_text(encoding="utf-8")
    configuration = CONFIGURATION.read_text(encoding="utf-8")
    persistence = PERSISTENCE.read_text(encoding="utf-8")

    load_config = configuration[configuration.index("BOOL CMainWindow::LoadConfig"):]

    check_viewers = re.search(
        r"void CPlugins::CheckViewerData\(\).*?(?=^BOOL CPlugins::)",
        plugins,
        re.DOTALL | re.MULTILINE,
    )
    if check_viewers is None:
        raise AssertionError("deferred viewer validation was not found")
    check_source = check_viewers.group(0)
    if "if (type < 0)" not in check_source or "Get(-type - 1) == NULL" not in check_source:
        raise AssertionError("plugin viewer references must be recognized explicitly")
    unresolved_branch = re.search(
        r"if \(type < 0\).*?continue;",
        check_source,
        re.DOTALL,
    )
    if unresolved_branch is None or "viewerMasks->Delete" in unresolved_branch.group(0):
        raise AssertionError("unresolved plugin viewer references must be preserved")

    if "Plugins.CheckViewerData()" in configuration:
        raise AssertionError("viewer validation must not run during early LoadConfig")

    plugins_load = load_config.index("Plugins.Load(HWindow, actKey)")
    viewers_load = load_config.index("LoadViewers(salamander, SALAMANDER_VIEWERS_REG, ViewerMasks)")
    packers_load = load_config.index("//---  Packers & Unpackers")
    if not plugins_load < viewers_load < packers_load:
        raise AssertionError("plugin-indexed viewer associations must load after Plugins and before archive references")
    if load_config[:viewers_load].count("LoadViewers(") != 0:
        raise AssertionError("viewer associations must not load before the plugin list")
    read_plugins = startup.index("Plugins.ReadPluginsVer(")
    validate_viewers = startup.index("Plugins.CheckViewerData()", read_plugins)
    load_plugins = startup.index("Plugins.HandleLoadOnStartFlag(", read_plugins)
    save_configuration = startup.index("MainWindow->SaveConfig()", read_plugins)
    if not read_plugins < validate_viewers < load_plugins < save_configuration:
        raise AssertionError(
            "viewer validation must run after plugin reconciliation and before configuration save"
        )

    save_viewers = re.search(
        r"BOOL SaveViewers\(.*?(?=^BOOL LoadEditors\()",
        persistence,
        re.DOTALL | re.MULTILINE,
    )
    if save_viewers is None:
        raise AssertionError("SaveViewers was not found")
    save_source = save_viewers.group(0)
    if "ClearKey(viewersKey)" in save_source:
        raise AssertionError("SaveViewers must not clear all persisted viewers before writing")
    write_complete = save_source.find("if (saved)")
    trailing_cleanup = save_source.find("DeleteKey(viewersKey, buf)")
    if (
        "if (!itemSaved)" not in save_source
        or "return saved;" not in save_source
        or write_complete < 0
        or trailing_cleanup < write_complete
    ):
        raise AssertionError(
            "obsolete viewer rows may be deleted only after a completely successful save"
        )

    load_viewers = re.search(
        r"BOOL LoadViewers\(.*?(?=^BOOL SaveViewers\()",
        persistence,
        re.DOTALL | re.MULTILINE,
    )
    if load_viewers is None:
        raise AssertionError("LoadViewers was not found")
    load_source = load_viewers.group(0)
    if (
        "Skipping invalid viewer configuration record" not in load_source
        or load_source.find("CloseKey(subKey)") < load_source.find(
            "Skipping invalid viewer configuration record"
        )
    ):
        raise AssertionError(
            "an invalid viewer record must be closed and skipped without truncating later rows"
        )
    if "char masks[MAX_GROUPMASK]" not in load_source:
        raise AssertionError("LoadViewers must load Masks into a MAX_GROUPMASK buffer")
    if "GetValue(subKey, VIEWERS_MASKS_REG, REG_SZ, masks, MAX_PATH)" in load_source:
        raise AssertionError("LoadViewers must not cap Masks at MAX_PATH")
    if "command.data()" not in load_source or "SAL_MAX_PATH" not in load_source:
        raise AssertionError(
            "LoadViewers must load viewer command/arguments/init-dir with SAL_MAX_PATH capacity"
        )
    if "new (std::nothrow) CViewerMasksItem(" not in load_source:
        raise AssertionError(
            "LoadViewers must use nothrow allocation so a NULL check remains valid"
        )

    load_editors = re.search(
        r"BOOL LoadEditors\(.*?(?=^BOOL SaveEditors\()",
        persistence,
        re.DOTALL | re.MULTILINE,
    )
    if load_editors is None:
        raise AssertionError("LoadEditors was not found")
    editors_source = load_editors.group(0)
    if "char masks[MAX_GROUPMASK]" not in editors_source:
        raise AssertionError("LoadEditors must load Masks into a MAX_GROUPMASK buffer")
    if "GetValue(subKey, EDITORS_MASKS_REG, REG_SZ, masks, MAX_PATH)" in editors_source:
        raise AssertionError("LoadEditors must not cap Masks at MAX_PATH")
    if "new (std::nothrow) CEditorMasksItem(" not in editors_source:
        raise AssertionError(
            "LoadEditors must use nothrow allocation so a NULL check remains valid"
        )

    if "GetValue(hSubKey, SALAMANDER_HLT_ITEM_MASKS, REG_SZ, masks, MAX_GROUPMASK)" not in configuration:
        raise AssertionError("highlight Masks must load into a MAX_GROUPMASK buffer")
    if "GetValue(hSubKey, SALAMANDER_HLT_ITEM_MASKS, REG_SZ, masks, MAX_PATH)" in configuration:
        raise AssertionError("highlight Masks must not cap the registry value at MAX_PATH")
    if "GetValue(key, PANEL_FILTER, REG_SZ, filter, MAX_GROUPMASK)" not in configuration:
        raise AssertionError("panel filter masks must load into a MAX_GROUPMASK buffer")
    for needle, description in (
        (
            "GetValue(actKey, CONFIG_RECYCLEMASKS_REG, REG_SZ,\n"
            "                     Configuration.RecycleMasks.GetWritableMasksString(), MAX_GROUPMASK)",
            "recycle masks",
        ),
        (
            "GetValue(actKey, CONFIG_CONFIGTIGNOREFILESMASKS_REG, REG_SZ,\n"
            "                     Configuration.CompareIgnoreFilesMasks.GetWritableMasksString(), MAX_GROUPMASK)",
            "compare ignore-files masks",
        ),
        (
            "GetValue(actKey, VIEWER_CONFIGTEXTMASK_REG, REG_SZ,\n"
            "                     Configuration.TextModeMasks.GetWritableMasksString(), MAX_GROUPMASK)",
            "viewer text-mode masks",
        ),
        (
            "GetValue(actKey, VIEWER_CONFIGHEXMASK_REG, REG_SZ,\n"
            "                     Configuration.HexModeMasks.GetWritableMasksString(), MAX_GROUPMASK)",
            "viewer hex-mode masks",
        ),
    ):
        if needle not in configuration:
            raise AssertionError(f"{description} must load into MAX_GROUPMASK, not MAX_PATH")

    startup_fallback = startup[startup.index("const BOOL configLoaded = MainWindow->LoadConfig"):startup.index("// Apply dark mode color scheme")]
    fallback_hide = startup_fallback.find("ShowWindow(MainWindow->HWindow, SW_HIDE);")
    fallback_uncloak = startup_fallback.find("DarkModeSetWindowCloaked(MainWindow->HWindow, false);")
    if (
        fallback_hide < 0
        or fallback_uncloak < fallback_hide
        or "ShowWindow(MainWindow->HWindow, cmdShow);" in startup_fallback
    ):
        raise AssertionError(
            "startup fallback must hide the incomplete main window before uncloaking its dialog owner"
        )

    require_text = CONFIGURATION.read_text(encoding="utf-8")
    if "RemoveExtensionsForPlugin" not in require_text or 'GetPluginDataFromSuffix(\"7zip.spl\")' not in require_text:
        raise AssertionError("7-Zip document cleanup must run after archive associations are loaded")
    if "RemoveExtensionsFromLegacyRows" not in require_text or "legacyArchiveMarkers" not in require_text:
        raise AssertionError("imported legacy archive rows must be cleaned by their contents, not unstable plugin indices")
    if 'GetPluginDataFromSuffix("zip.spl")' not in require_text:
        raise AssertionError("ZIP-owned imported archive rows must receive the same targeted document cleanup")
    if (
        'GetPluginDataFromSuffix("tar.spl")' not in require_text
        or "EnsureExtensionsForPlugin" not in require_text
        or "tarFamilyExts" not in require_text
    ):
        raise AssertionError("TAR-family panel associations must be restored after archive associations are loaded")
    if 'GetPluginDataFromSuffix("unrar.spl")' not in require_text:
        raise AssertionError("UnRAR-owned imported archive rows must lose stolen TAR-family extensions")

    dialog_phase_start = startup.index("Startup recovery, command-line handling")
    final_reveal = startup.index("MainWindow->RevealStartupWindow();", dialog_phase_start)
    dialog_phase = startup[dialog_phase_start:final_reveal]
    guard_hide = dialog_phase.find("ShowWindow(MainWindow->HWindow, SW_HIDE);")
    guard_uncloak = dialog_phase.find("DarkModeSetWindowCloaked(MainWindow->HWindow, false);")
    dialog_calls = (
        "MainWindow->ApplyCommandLineParams",
        "Plugins.AutoInstallStdPluginsDir",
        "Plugins.ReadPluginsVer",
        "Plugins.HandleLoadOnStartFlag",
        "Plugins.LoadAll",
        "DiskCache.ClearTEMPIfNeeded",
        "SalMessageBoxEx(&params)",
    )
    if guard_hide < 0 or guard_uncloak < guard_hide:
        raise AssertionError(
            "startup must hide the main owner while cloaked and then uncloak it for modal dialogs"
        )
    for call in dialog_calls:
        first_call = dialog_phase.find(call)
        last_call = dialog_phase.rfind(call)
        if first_call < guard_uncloak or last_call < guard_uncloak:
            raise AssertionError(
                f"all {call} calls must run after the main owner becomes hidden and uncloaked"
            )
    if (
        "DarkModeSetWindowCloaked(MainWindow->HWindow, true)" in dialog_phase
        or "ShowWindow(MainWindow->HWindow, cmdShow);" in dialog_phase
    ):
        raise AssertionError(
            "the main owner must remain hidden and uncloaked throughout synchronous startup UI"
        )

    reveal_body = re.search(
        r"void CMainWindow::RevealStartupWindow\(\).*?^}\n",
        configuration,
        re.DOTALL | re.MULTILINE,
    )
    if (
        reveal_body is None
        or reveal_body.group(0).find("DarkModeSetWindowCloaked(HWindow, true)") < 0
        or reveal_body.group(0).find("ShowWindow(HWindow, StartupShowCmd)")
        < reveal_body.group(0).find("DarkModeSetWindowCloaked(HWindow, true)")
    ):
        raise AssertionError(
            "final RevealStartupWindow must re-cloak before showing the completed main window"
        )

    print("Viewer mask persistence source-contract tests passed.")


if __name__ == "__main__":
    main()
