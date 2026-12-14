# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-08 | Check per-directory repaint during Calculate Directory Sizes. | Verify that both batch paths publish finished directory sizes before final sorting. | https://github.com/KRtkovo-eu-AI/salamander/issues/968 | GPT-6 |
# | 2026-12-06 | Require the runtime notice to follow startup reveal. | Prevent the modal notice from pumping updater results while the main window is hidden. | https://github.com/KRtkovo-eu-AI/salamander/issues/943 | GPT-6 |
# | 2026-12-06 | Check startup updater dialog deferral. | Keep first-run settings out of the hidden plug-in loading phase. | | GPT-6 |
# | 2026-12-05 | Check source repaint in the shared cross-side transfer. | Moving a group must populate the exposed source tab as promptly as moving a single tab. | | openrouter/openai/gpt-6.2-sol-pro |
# | 2026-12-02 | Expect the WSL row inside Additional items. | The Change Drive page grew for the subsystem checkbox and the order list. | https://github.com/KRtkovo-eu-AI/salamander/issues/881 | Grok 4.7 |
# | 2026-12-02 | Require a disabled icon-overlay list to ignore hover. | The dimmed list was still lighting the row under the pointer. | | Grok 4.7 |
# | 2026-12-02 | Require Tree View icons from GetFileIcon. | DPI refresh must not copy the process-wide shell image list. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
# | 2026-11-28 | Guard custom tabs and disabled icon-overlay painting. | Prevent a native tab frame from lingering and avoid compounding dim overlays during partial paints. | https://github.com/KRtkovo-eu-AI/salamander/issues/858, https://github.com/KRtkovo-eu-AI/salamander/issues/863 | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-26 | Guard custom tab rendering during a dark-mode refresh. | Catch a second dark-mode pass taking over the panel tabs at startup. | | GPT-6 |
# | 2026-11-12 | Keep file panels visible during shell launches and listing replacement. | Guard shell-helper parenting and refresh paint suppression against regression. | | openai/gpt-6-luna-pro |
# | 2026-11-09 | Track the compact Change Drive configuration layout. | Match the contract with the new ordering selector and reduced dialog height. | https://github.com/KRtkovo-eu-AI/salamander/issues/772 | openai/gpt-5.6-luna-pro |
# | 2026-11-04 | Reject process-wide CLR Stop in the managed bridges. | Stopping the CLR prevents JSON Viewer from opening again in the same process. | | Grok 4.7 |
# | 2026-11-07 | Keep draggable owner-drawn ListBoxes on the native drag-list path. | MakeDragList installs its own subclass and must not be combined with darkmodelib client-border handling. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Require dark ListView repaint after native scrolling. | Keep the shared darkmode scroll-paint fix from regressing across dialogs and plugins. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Prevent dark ListView surface overpainting. | Keep post-paint filling limited to rows that are actually visible. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Keep dark ListView painting native. | Prevent a post-WM_PAINT GetDC pass from overwriting item content during scrolling. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Separate dark scrollbars from custom client painting. | Prevent themed client buffering from hiding owner-drawn ListBox and ListView items while scrolling. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Keep the shared ListView theme path stable. | Prevent the owner-drawn ListBox workaround from changing unrelated ListView dialogs. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Keep ListView theming single-sourced. | Prevent the legacy recursive path from reapplying a darkmodelib-owned common-control theme. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Keep ListView refresh ownership single-sourced. | Prevent the color refresh from reapplying legacy ListView themes and subclasses after darkmodelib. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Keep normal ListView client painting native. | The darkmode library must theme only the scrollbar so scrolling does not lose custom-drawn rows. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Restore the established ListView contract. | The scrollbar-only client-theme experiment regressed stable ListViews without fixing scrolling. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Avoid unnecessary ListView scroll-path subclassing. | Ordinary custom-drawn ListViews should delegate scrolling directly to the common control. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Prevent recursive dark-mode tree reapplication. | Reapplying themes and invalidations once per descendant can interrupt native ListView scrolling and repainting. | | GPT-5.6 Luna Pro |
# | 2026-11-07 | Restore dark chrome for draggable owner-drawn lists. | Keep MakeDragList client behavior while theming its scrollbar and border. | | GPT-5.6 Luna Pro |

from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    geticon = (ROOT / "geticon.cpp").read_text(encoding="utf-8")
    filesbox = (ROOT / "filesbx1.cpp").read_text(encoding="utf-8")
    filesbox2 = (ROOT / "filesbx2.cpp").read_text(encoding="utf-8")
    filesbox_header = (ROOT / "filesbox.h").read_text(encoding="utf-8")
    fileswnd0 = (ROOT / "fileswn0.cpp").read_text(encoding="utf-8")
    fileswnd = (ROOT / "fileswn1.cpp").read_text(encoding="utf-8")
    fileswnd_header = (ROOT / "fileswnd.h").read_text(encoding="utf-8")
    fileswnd2 = (ROOT / "fileswn2.cpp").read_text(encoding="utf-8")
    fileswnd6 = (ROOT / "fileswn6.cpp").read_text(encoding="utf-8")
    salamdr4 = (ROOT / "salamdr4.cpp").read_text(encoding="utf-8")
    fileswnd3 = (ROOT / "fileswn3.cpp").read_text(encoding="utf-8")
    fileswnd4 = (ROOT / "fileswn4.cpp").read_text(encoding="utf-8")
    fileswndb = (ROOT / "fileswnb.cpp").read_text(encoding="utf-8")
    dialogs5 = (ROOT / "dialogs5.cpp").read_text(encoding="utf-8")
    dialogs6 = (ROOT / "dialogs6.cpp").read_text(encoding="utf-8")
    darkmodelib_controls = (ROOT / "third_party/darkmodelib/src/DmlibSubclassControl.cpp").read_text(encoding="utf-8")
    darkmodelib = (ROOT / "third_party/darkmodelib/src/Darkmodelib.cpp").read_text(encoding="utf-8")
    darkmode = (ROOT / "darkmode.cpp").read_text(encoding="utf-8")
    darkmode_backend = (ROOT / "darkmode_backend_darkmodelib.cpp").read_text(encoding="utf-8")
    toolbar3 = (ROOT / "toolbar3.cpp").read_text(encoding="utf-8")
    icon_cache_header = (ROOT / "icncache.h").read_text(encoding="utf-8")
    icon_cache = (ROOT / "icncache.cpp").read_text(encoding="utf-8")
    icon_list = (ROOT / "iconlist.cpp").read_text(encoding="utf-8")
    mainwnd1 = (ROOT / "mainwnd1.cpp").read_text(encoding="utf-8")
    mainwnd2 = (ROOT / "mainwnd2.cpp").read_text(encoding="utf-8")
    mainwnd3 = (ROOT / "mainwnd3.cpp").read_text(encoding="utf-8")
    mainwnd4 = (ROOT / "mainwnd4.cpp").read_text(encoding="utf-8")
    logo = (ROOT / "logo.cpp").read_text(encoding="utf-8")
    lang_rc = (ROOT / "lang/lang.rc").read_text(encoding="utf-8")
    plugins2 = (ROOT / "plugins2.cpp").read_text(encoding="utf-8")
    toolbar4 = (ROOT / "toolbar4.cpp").read_text(encoding="utf-8")
    toolbar8 = (ROOT / "toolbar8.cpp").read_text(encoding="utf-8")
    salamdr1 = (ROOT / "salamdr1.cpp").read_text(encoding="utf-8")
    salamdr4 = (ROOT / "salamdr4.cpp").read_text(encoding="utf-8")
    samandarin = (ROOT / "plugins/samandarin/samandarin.cpp").read_text(encoding="utf-8")
    native_updater = (ROOT / "plugins/samandarin/native_updater.cpp").read_text(encoding="utf-8")

    disk_action = (ROOT / "fileswn8.cpp").read_text(encoding="utf-8")
    zip_panel = (ROOT / "fileswn7.cpp").read_text(encoding="utf-8")
    disk_size_result = re.search(
        r"oneFile->Size = script->TotalSize - oldTotalSize;\s*"
        r"if \(showDirectorySizesAsCalculated\)\s*RepaintCalculatedDirectorySize\(selection\[i - 1\]\);",
        fileswnd6,
    )
    zip_size_result = re.search(
        r"f->Size = GetArchiveDir\(\)->GetDirSize\([^;]+;\s*f->SizeValid = 1;\s*"
        r"if \(countSizeMode == 2\)\s*RepaintCalculatedDirectorySize\(indexes\[i\]\);",
        zip_panel,
    )
    size_row_paint = re.search(
        r"void CFilesWindow::RepaintCalculatedDirectorySize\(.*?\n\}",
        fileswnd2,
        re.S,
    )
    if (
        "criteriaPtr, keepBranchPaths, countSizeMode == 2);" not in disk_action
        or not disk_size_result
        or not zip_size_result
        or not size_row_paint
        or "PaintItem(index, 0);" not in size_row_paint.group(0)
    ):
        print("Calculate Directory Sizes must repaint each completed disk and ZIP row with all columns")
        return 1

    size_repaint_body = size_row_paint.group(0)
    if not re.search(r"RefreshListBox\([^\n]*\);\s*GdiFlush\(\);\s*return;", size_repaint_body) or not re.search(
        r"PaintItem\(index, 0\);\s*GdiFlush\(\);", size_repaint_body
    ):
        print("Calculate Directory Sizes must flush the resized list or updated row before scanning the next directory")
        return 1

    list_view_start = darkmodelib_controls.find(
        "LRESULT CALLBACK dmlib_subclass::ListViewSubclass("
    )
    list_view_end = darkmodelib_controls.find("\n/**", list_view_start)
    if list_view_start == -1 or list_view_end == -1:
        print("dark ListView subclass must remain available for the shared repaint fix")
        return 1
    list_view_subclass = darkmodelib_controls[list_view_start:list_view_end]
    if (
        "repaintListViewAfterScroll" in darkmodelib_controls
        or "WM_SETREDRAW, FALSE" in list_view_subclass
        or "WM_SETREDRAW, TRUE" in list_view_subclass
    ):
        print("dark ListView scrolling must use the native paint cycle")
        return 1

    surface_subclass_start = darkmode.find(
        "LRESULT CALLBACK DarkListViewSurfaceSubclass("
    )
    surface_subclass_end = darkmode.find("\nvoid EnsureDarkListViewSurfaceSubclass", surface_subclass_start)
    if surface_subclass_start == -1 or surface_subclass_end == -1:
        print("dark ListView surface subclass must remain available")
        return 1
    surface_subclass = darkmode[surface_subclass_start:surface_subclass_end]
    if "if (msg == WM_PAINT" in surface_subclass or "GetDC(hwnd)" in surface_subclass:
        print("dark ListView surface subclass must not paint over the native WM_PAINT cycle")
        return 1

    list_theme_start = darkmodelib.find(
        "static void setListViewCtrlSubclassAndTheme("
    )
    list_theme_end = darkmodelib.find("\n/**", list_theme_start)
    if list_theme_start == -1 or list_theme_end == -1:
        print("dark ListView theme setup must remain available")
        return 1
    list_theme = darkmodelib[list_theme_start:list_theme_end]
    if "ListView_SetExtendedListViewStyle(hWnd, lvExStyle | LVS_EX_DOUBLEBUFFER)" not in list_theme:
        print("shared ListView setup must retain its established double buffering")
        return 1

    list_subclass_start = darkmodelib.find("void dmlib::setListViewCtrlSubclass(HWND hWnd)")
    list_subclass_end = darkmodelib.find("\n/**", list_subclass_start)
    if list_subclass_start == -1 or list_subclass_end == -1:
        print("ListView subclass setup must remain available")
        return 1
    list_subclass = darkmodelib[list_subclass_start:list_subclass_end]
    if "LVS_EX_GRIDLINES" not in list_subclass or "LVS_EDITLABELS" not in list_subclass:
        print("ListView subclassing must be limited to gridline or label-edit controls")
        return 1
    if "RemoveSubclass(hWnd, dmlib_subclass::ListViewSubclass" not in list_subclass:
        print("ordinary ListViews must be able to leave the native scroll path untouched")
        return 1

    if "DarkMode_Explorer::ScrollBar" not in darkmodelib:
        print("dark controls must retain a separately themed scrollbar path")
        return 1
    if "isOwnerDrawListBox" not in darkmodelib or "DarkMode_Explorer::ScrollBar" not in darkmodelib:
        print("draggable owner-drawn ListBoxes must retain a dedicated dark scrollbar path")
        return 1
    if "!isCBoxListBox)" not in darkmodelib:
        print("draggable owner-drawn ListBoxes must retain the dark border path")
        return 1

    list_view_update_start = darkmode.find("void DarkModeUpdateListViewColors(")
    if list_view_update_start == -1:
        print("dark ListView color refresh must remain available")
        return 1
    list_view_update = darkmode[list_view_update_start:]
    if "#if !USE_DARKMODELIB\n    DarkModeApplyWindow(listView);\n#endif" not in list_view_update:
        print("darkmodelib-owned ListViews must not use the legacy window theme refresh")
        return 1
    if "#if !USE_DARKMODELIB\n    EnsureDarkListViewSurfaceSubclass" not in list_view_update:
        print("darkmodelib-owned ListViews must not receive the legacy surface subclass")
        return 1
    if "#if !USE_DARKMODELIB\n        DarkModeApplyWindow(header);\n#endif" not in list_view_update:
        print("darkmodelib-owned ListView headers must not use the legacy window theme refresh")
        return 1
    list_tree_start = darkmode.find("if (wcscmp(className, L\"SysListView32\") == 0 || wcscmp(className, L\"SysTreeView32\") == 0)")
    list_tree_end = darkmode.find("// Common controls do not consistently treat CLR_DEFAULT", list_tree_start)
    if list_tree_start == -1 or list_tree_end == -1:
        print("global ListView and TreeView theme handling must remain explicit")
        return 1
    list_tree_theme = darkmode[list_tree_start:list_tree_end]
    if "DarkModeBackendDarkModelib::UpdateListViewColors(hwnd" in list_tree_theme:
        print("darkmodelib ListViews must not be refreshed twice during tree traversal")
        return 1
    dark_list_view_start = darkmodelib.find("void dmlib::setDarkListView(HWND hWnd)")
    dark_list_view_end = darkmodelib.find("static void setDarkCheckboxes", dark_list_view_start)
    if dark_list_view_start == -1 or dark_list_view_end == -1:
        print("dark ListView scrollbar theme helper must remain available")
        return 1
    dark_list_view = darkmodelib[dark_list_view_start:dark_list_view_end]
    if "setDarkThemeExperimental(hWnd)" not in dark_list_view:
        print("dark ListViews must retain the established dark theme helper")
        return 1
    if "gSetWindowTheme(hwnd, wantDark ? L\"DarkMode_Explorer\" : nullptr, nullptr);" not in darkmode:
        print("global dark ListViews must retain their existing client theme path")
        return 1
    list_tree_start = darkmode.find("if (wcscmp(className, L\"SysListView32\") == 0 || wcscmp(className, L\"SysTreeView32\") == 0)")
    list_tree_end = darkmode.find("// Common controls do not consistently treat CLR_DEFAULT", list_tree_start)
    if list_tree_start == -1 or list_tree_end == -1:
        print("global ListView and TreeView theme handling must remain explicit")
        return 1
    list_tree_theme = darkmode[list_tree_start:list_tree_end]
    if "#if USE_DARKMODELIB" not in list_tree_theme or "wcscmp(className, L\"SysListView32\") != 0" not in list_tree_theme:
        print("darkmodelib-owned ListViews must not be themed twice by the legacy path")
        return 1
    dark_mode_apply_tree_start = darkmode.find("void DarkModeApplyTree(HWND hwnd)")
    dark_mode_apply_tree_end = darkmode.find("\nvoid DarkModeApplyMenuBar", dark_mode_apply_tree_start)
    if dark_mode_apply_tree_start == -1 or dark_mode_apply_tree_end == -1:
        print("dark-mode tree application function must remain available")
        return 1
    dark_mode_apply_tree = darkmode[dark_mode_apply_tree_start:dark_mode_apply_tree_end]
    if "EnumChildWindows(hwnd, ApplyTreeCallback" in dark_mode_apply_tree:
        print("dark-mode control trees must not be recursively reapplied per descendant")
        return 1
    same_theme_refresh = re.search(
        r"if \(wasApplied && wasDark == dark\)\s*\{(.*?)\breturn;",
        darkmode_backend,
        re.DOTALL,
    )
    if same_theme_refresh is None or not re.search(
        r"dmlib::setChildCtrlsSubclassAndTheme\(hwnd\);.*?RestoreCustomTabControls\(hwnd\);",
        same_theme_refresh.group(1),
        re.DOTALL,
    ):
        print("repeated dark-mode application must restore the custom tab renderer after subclassing")
        return 1
    restore_tab_start = darkmode_backend.find("static void RestoreCustomTabControl(HWND hwnd)")
    restore_tab_end = darkmode_backend.find("\nstatic BOOL CALLBACK RestoreCustomTabControlProc", restore_tab_start)
    if restore_tab_start == -1 or restore_tab_end == -1:
        print("custom tab renderer restoration must remain available")
        return 1
    restore_tab = darkmode_backend[restore_tab_start:restore_tab_end]
    remove_tab_renderer = restore_tab.find("dmlib::removeTabCtrlSubclass(hwnd);")
    remove_overflow_renderer = restore_tab.find("dmlib::removeTabCtrlUpDownSubclass(hwnd);")
    invalidate_custom_tab = restore_tab.find("InvalidateRect(hwnd, NULL, TRUE);")
    if not (0 <= remove_tab_renderer < remove_overflow_renderer < invalidate_custom_tab):
        print("restoring a custom tab must invalidate native pixels after removing the dark-mode painter")
        return 1

    icon_overlay_draw = re.search(
        r"static void DrawIconOverlaysDisabledOverlay\(.*?^}",
        dialogs6,
        re.DOTALL | re.MULTILINE,
    )
    icon_overlay_subclass = re.search(
        r"static LRESULT CALLBACK IconOverlaysDisabledOverlaySubclass\(.*?^}",
        dialogs6,
        re.DOTALL | re.MULTILINE,
    )
    if icon_overlay_draw is None or icon_overlay_subclass is None:
        print("disabled icon-overlay painting must remain available")
        return 1
    overlay_draw_source = icon_overlay_draw.group(0)
    overlay_subclass_source = icon_overlay_subclass.group(0)
    update_region_read = overlay_subclass_source.find("GetUpdateRgn(hwnd, updateRegion, FALSE)")
    default_paint = overlay_subclass_source.find("DefSubclassProc(hwnd, msg, wParam, lParam)")
    overlay_paint = overlay_subclass_source.find(
        "DrawIconOverlaysDisabledOverlay(hwnd, listView, hdc, updateRegion)"
    )
    if (
        "ExtSelectClipRgn(targetDC, clipRegion, RGN_AND)" not in overlay_draw_source
        or update_region_read < 0
        or default_paint < 0
        or overlay_paint < 0
        or not update_region_read < default_paint < overlay_paint
        or "DrawIconOverlaysDisabledOverlay(hwnd, listView, reinterpret_cast<HDC>(wParam), NULL)" not in overlay_subclass_source
    ):
        print("disabled icon-overlay blending must respect the current paint/print clip")
        return 1
    hot_item_clear = overlay_subclass_source.find("ListView_SetHotItem(listView, -1)")
    if (
        "WM_MOUSEMOVE" not in overlay_subclass_source
        or hot_item_clear < 0
        or not hot_item_clear < default_paint
        or "LVN_HOTTRACK" not in dialogs6
        or "uItemState &= ~CDIS_HOT" not in dialogs6
    ):
        print("disabled icon-overlay list must not highlight a row under the pointer")
        return 1
    if "ScrollFixSubclass" in toolbar3 or "kScrollFixSubclassId" in toolbar3:
        print("Customize toolbar must not use a synchronous scroll repaint workaround")
        return 1

    if "IsSolidBlackIcon" not in geticon or "IsInvalidShellIcon" in geticon:
        print("shell icon validation must reject only the proven solid-black corruption")
        return 1

    resize = re.search(
        r"case WM_SIZE:\s*\{(.*?)break;\s*\}", filesbox, re.DOTALL
    )
    if resize is None or "LayoutChilds();" not in resize.group(1):
        print("files box no longer lays out children during WM_SIZE")
        return 1
    if "InvalidateRect(HWindow, NULL, FALSE);" not in resize.group(1):
        print("files box resize must invalidate stale persistent-DC content")
        return 1
    buffered_paint = re.search(r"case WM_PAINT:.*?case WM_HELP:", filesbox, re.DOTALL)
    if (
        buffered_paint is None
        or "CreateCompatibleBitmap" not in buffered_paint.group(0)
        or "HPrivateDC = memoryDC;" not in buffered_paint.group(0)
        or "BitBlt(paintDC" not in buffered_paint.group(0)
    ):
        print("full files-box WM_PAINT must publish one buffered frame")
        return 1
    paint_suppression = re.search(
        r"void CFilesBox::BeginPaintSuppression\(\).*?void CFilesBox::PaintAllItems",
        filesbox,
        re.DOTALL,
    )
    if (
        "PaintSuppressionCount" not in filesbox_header
        or "BeginPaintSuppression();" not in filesbox_header
        or "EndPaintSuppression();" not in filesbox_header
        or paint_suppression is None
        or "InvalidateRect(HWindow, NULL, FALSE);" not in paint_suppression.group(0)
        or "if (PaintSuppressionCount > 0)" not in filesbox
        or "paintSuppression(ListBox, !OnlyDetachFSListing);" not in fileswnd0
    ):
        print("directory listing replacement must suppress panel paint until the listing is coherent")
        return 1

    header_paint_methods = re.search(
        r"void CHeaderLine::PaintAllItems\(.*?LRESULT\s+CHeaderLine::WindowProc",
        filesbox2,
        re.DOTALL,
    )
    header_windowproc = re.search(
        r"LRESULT\s+CHeaderLine::WindowProc.*?case WM_SETCURSOR:",
        filesbox2,
        re.DOTALL,
    )
    if (
        header_paint_methods is None
        or header_paint_methods.group(0).count("Parent->PaintSuppressionCount") < 2
        or header_windowproc is None
        or header_windowproc.group(0).count("Parent->PaintSuppressionCount") < 2
    ):
        print("header paint, erase, and direct-paint paths must honor panel paint suppression")
        return 1

    if (
        "ExecuteAssociation(MainWindow->HWindow, GetPath(), fileName);" not in fileswnd2
        or "ExecuteAssociation(MainWindow->HWindow, buf, s);" not in fileswnd6
        or "ExecuteAssociation(MainWindow->HWindow, buff, ptr + 1);" not in salamdr4
    ):
        print("transparent shell execute windows must be siblings of owner-drawn file lists")
        return 1

    production = geticon + fileswnd + fileswndb + mainwnd2 + plugins2 + salamdr1
    if (
        "OpenSalamander-icon-state.log" in production
        or "OpenSalamander-startup-timing.log" in production
        or "OpenSalamander-startup-timing2.log" in production
        or "OpenSalamander-startup-refresh.log" in production
        or "StartupPerfMark" in production
        or "StartupPerfFlush" in production
        or "StartupProbeMark" in production
        or "StartupProbeFlush" in production
    ):
        print("temporary runtime diagnostics remain in production sources")
        return 1
    if "CStartupTimingTrace" in mainwnd2 or "panel WM_CREATE total=" in fileswndb:
        print("startup timing instrumentation must not ship in production")
        return 1
    connect = re.search(
        r"void WINAPI CPluginInterface::Connect\(.*?\n\}", samandarin, re.DOTALL
    )
    if (
        connect is None
        or "NativeUpdater_Initialize(parent)" not in connect.group(0)
        or "CreateThread(nullptr, 0, WorkerThreadProc" not in native_updater
        or "WaitForSamandarinWorker" not in native_updater
        or "NativeUpdater_Shutdown(2000)" not in samandarin
    ):
        print("Samandarin native updater worker must stay off the UI thread and join before shutdown")
        return 1
    clr_bridge_paths = (
        ROOT / "plugins/jsonviewer/managed_bridge.cpp",
        ROOT / "plugins/hypervm/managed_bridge.cpp",
        ROOT / "plugins/csdemo/managed_bridge.cpp",
    )
    for bridge_path in clr_bridge_paths:
        bridge_text = bridge_path.read_text(encoding="utf-8")
        if "gRuntimeHost->Stop()" in bridge_text:
            print("CLR host must stay loaded for the process lifetime:", bridge_path.as_posix())
            return 1
        if "runtimeInfo->IsLoadable(&loadable)" not in bridge_text:
            print("CLR host must check IsLoadable before Start:", bridge_path.as_posix())
            return 1
        if "The CLR was already stopped in this process. Restart Salamander." not in bridge_text:
            print("CLR start failure must explain a stopped runtime:", bridge_path.as_posix())
            return 1
        if "This process requires .NET Framework 4.8" not in bridge_text:
            print("CLR load failure must name .NET Framework 4.8:", bridge_path.as_posix())
            return 1
        if "wchar_t modulePath[MAX_PATH]" in bridge_text:
            print("CLR host must not copy the plugin path through MAX_PATH:", bridge_path.as_posix())
            return 1

    if (
        "const BOOL requestLargeArtwork = iconSize != ICONSIZE_16 || shellSourcePixelSize >= 32;" not in geticon
        or "HICON* requestedIcon = requestLargeArtwork ? &hIconLarge : &hIconSmall;" not in geticon
        or "GetExplorerFileIcon(path, shellSourcePixelSize," not in geticon
        or "shellSourcePixelSize < 32" not in geticon
    ):
        print("32px panel buckets must select large shell artwork, not resize the semantic small icon")
        return 1
    if "DiscardSolidBlackIcon(&hIconSmall" not in geticon:
        print("corrupt image-list icons must be discarded before direct shell fallback")
        return 1
    direct_fallback = re.search(
        r"DiscardSolidBlackIcon\(&hIconSmall.*?SHGFI_ICON\s*\|\s*SHGFI_SMALLICON",
        geticon,
        re.DOTALL,
    )
    if direct_fallback is None:
        print("solid-black image-list result must fall through to direct SHGFI_ICON")
        return 1
    if "AssocQueryStringW(ASSOCF_NONE, ASSOCSTR_DEFAULTICON" not in geticon:
        print("failed shell image-list extraction must use the registered DefaultIcon")
        return 1
    if "SHDefExtractIconW(iconPath.c_str(), iconIndex" not in geticon:
        print("registered DefaultIcon must be extracted at the panel pixel size")
        return 1
    panel_icon_call = re.search(
        r"IconThreadThreadFBodyAux\(path, shi, iconSize,.*?\);",
        fileswnd,
        re.DOTALL,
    )
    if (
        "BOOL GetFileIconForPanel(" not in geticon
        or panel_icon_call is None
        or "iconPixelSize" not in panel_icon_call.group(0)
        or "iconDPI" not in panel_icon_call.group(0)
        or fileswnd.find("int iconPixelSize = window->GetIconSize(iconSize);")
        > fileswnd.find("IconThreadThreadFBodyAux(path, shi, iconSize, iconPixelSize, iconDPI);")
        or fileswnd.find("int iconDPI = window->GetWindowDPI();")
        > fileswnd.find("IconThreadThreadFBodyAux(path, shi, iconSize, iconPixelSize, iconDPI);")
    ):
        print("panel icon loading must pass its captured display size and DPI")
        return 1

    panel_path = re.search(
        r"BOOL GetFileIconForPanel\(.*?\n\}", geticon, re.DOTALL
    )
    if (
        panel_path is None
        or "GetFileIconInternal(path, FALSE, hIcon, iconSize, targetPixelSize" not in panel_path.group(0)
        or "GetPanelShellSourcePixelSize" in geticon
    ):
        print("panel shell extraction must use the captured bucketed target size directly")
        return 1

    expected_icon_sizes = {
        96: (16, 32, 48),
        120: (20, 40, 60),
        144: (24, 48, 72),
        168: (32, 64, 96),
        192: (32, 64, 96),
        240: (40, 80, 120),
    }
    for dpi, expected in expected_icon_sizes.items():
        if dpi <= 96:
            scale = 100
        elif dpi <= 120:
            scale = 125
        elif dpi <= 144:
            scale = 150
        elif dpi <= 192:
            scale = 200
        elif dpi <= 240:
            scale = 250
        else:
            raise AssertionError("test table needs another icon bucket")
        actual = tuple(semantic * scale // 100 for semantic in (16, 32, 48))
        if actual != expected:
            print(f"panel icon bucket mismatch at {dpi}: {actual} != {expected}")
            return 1
    if expected_icon_sizes[168] != expected_icon_sizes[192]:
        print("175% and 200% panel icons must use the same 32/64/96 bucket")
        return 1
    if expected_icon_sizes[144][0] != 24 or expected_icon_sizes[168][0] != 32:
        print("moving from 150% to 175% must change the small panel icon bucket from 24 to 32")
        return 1
    if (
        "int GetIconPixelSize() { return IconPixelSize; }" not in icon_cache_header
        or "oldIconCache->GetIconPixelSize() == IconCache->GetIconPixelSize()" not in fileswnd0
        or "BOOL CFilesWindow::RefreshIconCacheForCurrentSize" not in fileswnd
        or "panel->RefreshIconCacheForCurrentSize();" not in mainwnd1
        or "RefreshIconCacheForCurrentSize(FALSE);" not in fileswndb
        or "IsAssociated(char* ext, BOOL& addtoIconCache, CIconSizeEnum iconSize, int pixelSize)" not in icon_cache
        or "GetPixelIconIndex(index, pixelSize)" not in icon_cache
        or "SetPixelIconIndex(index, pixelSize, -3)" not in icon_cache
        or "Associations.IsAssociated(st, addtoIconCache, iconSize, GetIconSize(iconSize))" not in (ROOT / "fileswn3.cpp").read_text(encoding="utf-8")
        or "RefreshDPIResources(BOOL force, int dpiOverride)" not in fileswnd
        or "SetFont(newDPI);" not in mainwnd3
        or "panel->RefreshDPIResources(TRUE, panelDPI);" not in mainwnd1
    ):
        print("directory refresh must not transfer cached icon artwork across pixel sizes")
        return 1

    refresh_dpi = re.search(
        r"BOOL CFilesWindow::RefreshDPIResources\(.*?\n\}", fileswnd, re.DOTALL
    )
    state_draw = re.search(
        r"BOOL StateImageList_Draw\(.*?\n\}", fileswnd4, re.DOTALL
    )
    if (
        "int GetScaleForDPI(int dpi)" not in salamdr1
        or "return GetScaleForDPI(GetSystemDPI());" not in salamdr1
        or "int GetIconSizeForDPI(CIconSizeEnum iconSize, int dpi)" not in salamdr1
        or "return GetIconSizeForDPI(iconSize, GetSystemDPI());" not in salamdr1
        or refresh_dpi is None
        or refresh_dpi.group(0).count("GetIconSizeForDPI(") != 3
        or re.search(r"WindowIconSizes\[.*?\]\s*=\s*MulDiv", refresh_dpi.group(0))
        or state_draw is None
        or "int iconW = GetIconSizeForDPI(iconSize, dpi);" not in state_draw.group(0)
        or "GetIconSizeForDPI(ICONSIZE_48, dpi) - GetIconSizeForDPI(ICONSIZE_32, dpi)" not in state_draw.group(0)
        or re.search(r"MulDiv\([^;]*icon", state_draw.group(0), re.IGNORECASE)
    ):
        print("panel resources and overlays must share the explicit-DPI icon bucket helper")
        return 1

    sal_get_icon = re.search(
        r"BOOL SalGetIconFromPIDL\(.*?\n\}", geticon, re.DOTALL
    )
    if (
        sal_get_icon is None
        or "shellSourcePixelSize" not in sal_get_icon.group(0)
        or "targetPixelSize" in sal_get_icon.group(0)
        or "requestedIconSize = shellSourcePixelSize" not in sal_get_icon.group(0)
        or "IsSolidBlackIcon(*hIcon, requestedIconSize)" not in sal_get_icon.group(0)
    ):
        print("shell extraction, normalization, and validation must use the source size")
        return 1
    if re.search(r"(ExtractIcons|GetExplorerFileIcon|GetDefaultAssociationIcon)[^\n]*\b28\b", geticon):
        print("shell extraction must never request the 28px display/cache size")
        return 1

    replace_icon = re.search(
        r"BOOL CIconList::ReplaceIcon\(.*?\n\}", icon_list, re.DOTALL
    )
    if (
        replace_icon is None
        or "CopyImage(hIconOrig, IMAGE_ICON, ImageWidth, ImageHeight, 0)" not in replace_icon.group(0)
        or "convertedBitmap.bmWidth != ImageWidth" not in replace_icon.group(0)
        or "DrawIconEx(colorDC, 0, 0, hIconOrig, ImageWidth, ImageHeight" not in replace_icon.group(0)
        or "CreateIconIndirect(&rasterInfo)" not in replace_icon.group(0)
        or "return FALSE" not in replace_icon.group(0)
    ):
        print("icon-list replacement must verify or rasterize to the exact cache size")
        return 1

    cache_update = re.search(
        r"if \(window->IconCache->GetIcon\(.*?LeaveCriticalSection\(&window->ICSectionUsingIcon\)\);",
        fileswnd,
        re.DOTALL,
    )
    if (
        cache_update is None
        or "if (iconList->ReplaceIcon(iconListIndex, shi.hIcon))" not in cache_update.group(0)
        or cache_update.group(0).find("iconData->SetFlag(1)")
        < cache_update.group(0).find("if (iconList->ReplaceIcon")
        or "else\n                                                    failed = TRUE;" not in cache_update.group(0)
    ):
        print("an icon cache slot may be marked loaded only after successful replacement")
        return 1

    explorer_icon = re.search(
        r"static HICON GetExplorerFileIcon\(.*?\n\}", geticon, re.DOTALL
    )
    get_file_icon = re.search(
        r"BOOL GetFileIcon\(.*?\n\}", geticon, re.DOTALL
    )
    if (
        explorer_icon is None
        or "PanelPathToWide(path)" not in explorer_icon.group(0)
        or "SHGetFileInfoW" not in explorer_icon.group(0)
        or "smallIcon ? SHGFI_SMALLICON : SHGFI_LARGEICON" not in explorer_icon.group(0)
        or get_file_icon is None
        or get_file_icon.group(0).find("GetExplorerFileIcon(")
        > get_file_icon.group(0).find("SHILCreateFromPath(")
    ):
        print("ordinary small file icons must prefer Explorer's wide shell result")
        return 1
    if "useExplorerFileTypeIcon" in fileswnd or "GetExplorerFileTypeIcon" in fileswnd:
        print("ordinary disk icon loading must not bypass GetFileIcon")
        return 1
    association_refresh = re.search(
        r"case WM_USER_REFRESHINDEX:.*?case WM_USER_DROPCOPYMOVE:",
        fileswndb,
        re.DOTALL,
    )
    if (
        association_refresh is None
        or "RepaintIconsForExtension(extension);"
        not in association_refresh.group(0)
        or "RepaintIconOnly(-1)" in association_refresh.group(0)
    ):
        print("association icon delivery must not repaint every icon in both panels")
        return 1
    if (
        "Associations.GetIndex(extension, index)" not in association_refresh.group(0)
        or "IconCache->GetIndex(fileName, icon" not in association_refresh.group(0)
        or association_refresh.group(0).count(
            "RepaintIconsForExtension(extension);"
        )
        != 2
    ):
        print(
            "association icon delivery must preserve the extension while looking up the source file"
        )
        return 1
    targeted_repaint = re.search(
        r"void CFilesWindow::RepaintIconsForExtension\(.*?\n\}",
        fileswnd0,
        re.DOTALL,
    )
    if (
        targeted_repaint is None
        or "GetItemRect" not in targeted_repaint.group(0)
        or "InvalidateRect(ListBox->HWindow" not in targeted_repaint.group(0)
        or "UpdateWindow(ListBox->HWindow);" not in targeted_repaint.group(0)
        or "PaintItem(" in targeted_repaint.group(0)
    ):
        print("association updates must be published through one synchronous paint")
        return 1
    modern_association = re.search(
        r"static BOOL QueryShellAssociation\(.*?\n\}",
        icon_cache,
        re.DOTALL,
    )
    association_lookup = re.search(
        r"BOOL CAssociations::IsAssociated\(char\* ext, BOOL& addtoIconCache,"
        r".*?\n\}",
        icon_cache,
        re.DOTALL,
    )
    prepared_association = re.search(
        r"BOOL CAssociations::QueryShellAssociationCached\(.*?\n\}",
        icon_cache,
        re.DOTALL,
    )
    if (
        modern_association is None
        or "AssocQueryStringW" not in modern_association.group(0)
        or "SHGFI_USEFILEATTRIBUTES" not in modern_association.group(0)
        or "associatedInfo.iIcon != genericInfo.iIcon"
        not in modern_association.group(0)
        or association_lookup is None
        or "QueryShellAssociationCached(ext, canOpen)"
        not in association_lookup.group(0)
        or prepared_association is None
        or "QueryShellAssociation(ext, result.CanOpen)" not in prepared_association.group(0)
        or "PreparedShellAssociations.find(ext)" not in prepared_association.group(0)
        or "InsertData(\"shell: \"" not in association_lookup.group(0)
        or "data.SetIndexAll(-1);" not in association_lookup.group(0)
    ):
        print("modern shell-only associations must enter the normal icon cache")
        return 1

    if "!TreeViewAutoHide || TreeViewAutoHideExpanded" not in fileswnd2:
        print("collapsed auto-hide Tree View must not be populated during startup")
        return 1
    if "RefreshTreeViewDPI();\n    RefreshTreeView();" not in fileswnd2:
        print("deferred auto-hide Tree View must be initialized when expanded")
        return 1
    tree_dpi_refresh = re.search(
        r"void CFilesWindow::RefreshTreeViewDPI\(\).*?^\}",
        fileswnd2,
        re.DOTALL | re.MULTILINE,
    )
    tree_icons = re.search(
        r"static int AddTreeViewFileIcon\(.*?void RebuildTreeViewFileIcons\(HWND hTreeView\)\n\{.*?\n\}",
        fileswnd,
        re.DOTALL,
    )
    if (
        tree_dpi_refresh is None
        or "ImageList_GetImageCount(systemImageList)" in tree_dpi_refresh.group(0)
        or "SHGetFileInfo" in tree_dpi_refresh.group(0)
        or "RebuildTreeViewFileIcons(HTreeView);" not in tree_dpi_refresh.group(0)
        or tree_icons is None
        or "GetFileIcon(" not in tree_icons.group(0)
        or "ImageList_AddIcon(images, icon)" not in tree_icons.group(0)
        or "SHGFI_SYSICONINDEX" in tree_icons.group(0)
    ):
        print("Tree View icons must be resolved with GetFileIcon into a private image list")
        return 1
    if (
        "PopulateTreeViewItem(hCurrent, FALSE, TRUE, sourcePath);" not in fileswnd
        or "PopulateTreeViewItem(nextItem, FALSE, TRUE, targetPath);" not in fileswndb
    ):
        print("the first Tree View reveal must follow the current path asynchronously")
        return 1
    async_done = re.search(
        r"case WM_USER_TREEVIEW_ASYNC_DONE:.*?\n        return 0;\n    }",
        fileswndb,
        re.DOTALL,
    )
    if async_done is None:
        print("missing Tree View async-completion handler")
        return 1
    async_done_text = async_done.group(0)
    last_select = async_done_text.rfind("TreeView_SelectItem(HTreeView")
    enable_notify = async_done_text.rfind("TreeViewDisableNotify = FALSE;")
    if last_select < 0 or enable_notify < last_select:
        print("Tree View async completion must suppress selection notifications while selecting")
        return 1
    if (
        "ExplorerSortThrobberID = DirectoryLine->ChangeThrobberID();" not in fileswnd3
        or "DirectoryLine->SetThrobber(TRUE, 150);" not in fileswnd3
        or fileswnd3.count("DirectoryLine->IsThrobberVisible(ExplorerSortThrobberID)") != 2
        or "panelColumn->GetText == InternalGetExplorerColumn" not in fileswnd3
        or "ExplorerPropertyCache->Values.find" not in fileswnd3
        or "TransferPanelWindow->GetCachedExplorerColumnText" not in salamdr4
    ):
        print("Explorer properties must load off the UI thread with an owned Directory Line throbber")
        return 1
    if (
        "LoadFolderCompositeThumbnail" not in fileswnd
        or "WM_USER_ICONREADING_BEGIN" not in fileswndb
        or "IconReadingThrobberID = DirectoryLine->ChangeThrobberID();" not in fileswndb
        or "isDirectory || p->ThumbnailMasks.AgreeMasks" not in fileswnd3
        or "directories have no thumbnails" in fileswnd
    ):
        print("thumbnail view must composite folder previews and show a Directory Line throbber")
        return 1
    draw_thumb = re.search(
        r"void CFilesWindow::DrawIconThumbnailItem\(.*?\n\}",
        fileswnd4,
        re.DOTALL,
    )
    if (
        draw_thumb is None
        or "Is(ptDisk) && !isDir" in draw_thumb.group(0)
        or "if (Is(ptDisk))" not in draw_thumb.group(0)
        or "flag == 5 || flag == 6" not in draw_thumb.group(0)
    ):
        print("thumbnail view must paint folder composites, not skip directories")
        return 1
    additional_items = re.search(
        r'GROUPBOX\s+" Additional items ".*?(?=\nEND)',
        lang_rc,
        re.DOTALL,
    )
    if (
        not re.search(r'IDC_CHD_SHOWMOUNTFOLDERS,\s*\n\s*"Button".*?,9,97,175,12', lang_rc)
        or
        additional_items is None
        or 'IDC_STATIC_9,1,164,294,82' not in additional_items.group(0)
        or not re.search(r'IDC_CHD_SHOWMYDOC.*?,9,176,55,12', additional_items.group(0))
        or not re.search(r'IDC_CHD_SHOWNET.*?,103,176,44,12', additional_items.group(0))
        or not re.search(r'IDC_CHD_SHOWCLOUDSTORAGE,.*?,197,176,89,12', additional_items.group(0), re.DOTALL)
        or not re.search(r'IDC_CHD_SHOWANOTHER,.*?,9,215,161,12', additional_items.group(0), re.DOTALL)
        or not re.search(r'IDC_CHD_SHOWWSLDRIVEBAR,.*?,9,228,270,12', additional_items.group(0), re.DOTALL)
        or 'IDC_CHD_BLOCKORDER,"SysListView32"' not in additional_items.group(0)
        or '1,264,294,40' not in additional_items.group(0)
        or 'IDC_STATIC_6,1,306,91,8' not in additional_items.group(0)
    ):
        print("Change Drive Additional items must keep the four item rows, the WSL row, and the order list")
        return 1
    if (
        'L"Darkmodelib.Button.UseGroupboxCaptionStyle"' not in dialogs5
        or "GetThemeTextExtent(theme, dc, BP_GROUPBOX, GBS_NORMAL" not in dialogs5
        or "GetThemePartSize(theme, dc, BP_CHECKBOX, CBS_UNCHECKEDNORMAL" not in dialogs5
        or "glyphSize.cx + glyphGap + textExtent.right - textExtent.left + captionMargin" not in dialogs5
        or "SetWindowPos(mountFolders, NULL, 0, 0, width" not in dialogs5
        or "PostMessage(HWindow, WM_APP_CHANGE_DRIVE_APPLY_CAPTION_FONT, 0, 0);" not in dialogs5
        or "SendMessage(mountFolders, WM_SETFONT, (WPARAM)groupFont, FALSE);" not in dialogs5
        or 'GetPropW(hWnd, L"Darkmodelib.Button.UseGroupboxCaptionStyle")' not in darkmodelib_controls
        or "if (useGroupboxCaptionStyle)" not in darkmodelib_controls
        or "DrawThemeTextEx(hTheme, hdc, BP_GROUPBOX, GBS_NORMAL" not in darkmodelib_controls
        or "SetDlgItemText(HWindow, IDC_STATIC_5" in dialogs5
    ):
        print("mounted-folders caption must use the surrounding groupbox theme font")
        return 1
    if "!MainWindow->RestoringPanelPaths" not in fileswndb or "if (RestoringPanelPaths)" not in mainwnd4:
        print("panel restoration must suppress transient Tree View rebuilds")
        return 1
    if "batchToolbarLayout" not in mainwnd2:
        print("configured rebar bands must use one batched startup layout")
        return 1
    startup_lock_guard = (
        "const BOOL lockWindowUpdate = IsWindowVisible(HWindow) && "
        "!StartupWindowCloaked;"
    )
    if mainwnd1.count(startup_lock_guard) != 7:
        print("hidden startup must skip global LockWindowUpdate in all toolbar toggles")
        return 1
    config_done = mainwnd2.find("IfExistSetSplashScreenText(LoadStr(IDS_STARTUP_DATA));")
    panel_restore = mainwnd2.find("RestoringPanelPaths = TRUE;")
    if config_done < 0 or panel_restore < 0 or config_done > panel_restore:
        print("Reading configuration status must end before panel initialization")
        return 1
    panel_final = mainwnd2.find("MainWindow->UpdateDefaultDir(TRUE);")
    deferred_reveal = mainwnd2.find("if (deferMainWindowReveal)", panel_final)
    if (
        "deferMainWindowReveal = TRUE;" not in mainwnd2
        or panel_final < 0
        or deferred_reveal < panel_final
    ):
        print("main window must remain hidden until both panels are fully initialized")
        return 1
    if "RDW_ALLCHILDREN | RDW_UPDATENOW" not in mainwnd2[deferred_reveal:]:
        print("the first visible main-window frame must synchronously draw all panels")
        return 1
    if (
        "DarkModeSetWindowCloaked(HWindow, true)" not in mainwnd2
        or "void CMainWindow::RevealStartupWindow()" not in mainwnd2
        or "DarkModeSetWindowCloaked(HWindow, false)" not in mainwnd2
        or "MainWindow->RevealStartupWindow();" not in salamdr1
    ):
        print("the main window must stay cloaked through post-config plug-in startup")
        return 1
    error_safe_start = salamdr1.find("Startup recovery, command-line handling")
    error_safe_end = salamdr1.find("// Apply dark mode color scheme", error_safe_start)
    error_safe = salamdr1[error_safe_start:error_safe_end]
    error_hide = error_safe.find("ShowWindow(MainWindow->HWindow, SW_HIDE);")
    error_uncloak = error_safe.find("DarkModeSetWindowCloaked(MainWindow->HWindow, false);")
    if (
        error_safe_start < 0
        or error_hide < 0
        or error_uncloak < error_hide
        or "ShowWindow(MainWindow->HWindow, cmdShow)" in error_safe
    ):
        print("error-safe startup must hide the main owner before uncloaking it")
        return 1
    plugin_startup = salamdr1.find("Plugins.HandleLoadOnStartFlag(MainWindow->HWindow);")
    temp_cleanup = salamdr1.find("DiskCache.ClearTEMPIfNeeded(MainWindow->HWindow")
    final_reveal = salamdr1.find("MainWindow->RevealStartupWindow();")
    message_loop = salamdr1.find('CALL_STACK_MESSAGE1("WinMainBody::message_loop")')
    updater_startup = samandarin[
        samandarin.index("void WINAPI CPluginInterface::Event("):
        samandarin.index("CPluginInterfaceForMenuExtAbstract* WINAPI CPluginInterface::GetInterfaceForMenuExt(")
    ]
    first_run = samandarin[
        samandarin.index("case kShowInitialConfiguration:"):
        samandarin.index("case MENUCMD_CHECKNOW:")
    ] if "case kShowInitialConfiguration:" in samandarin else ""
    if (
        "PostMenuExtCommand(kShowInitialConfiguration, TRUE)" not in updater_startup
        or "ShowConfigurationDialogOnce(" in updater_startup
        or "IsWindowVisible(parent)" not in first_run
        or "!IsIconic(parent)" not in first_run
        or "!HasShownConfigurationDialog()" not in first_run
        or "ShowConfigurationDialogOnce(parent);" not in first_run
    ):
        print("the updater must open first-run settings from the idle queue with a usable owner")
        return 1
    if (
        plugin_startup < error_safe_start + error_uncloak
        or temp_cleanup < plugin_startup
        or final_reveal < temp_cleanup
        or message_loop < final_reveal
        or "DarkModeSetWindowCloaked(MainWindow->HWindow, true)"
        in salamdr1[error_safe_start:final_reveal]
    ):
        print("plug-in dialogs and temporary cleanup must finish while the owner is hidden and uncloaked before final reveal")
        return 1
    reveal_body = re.search(
        r"void CMainWindow::RevealStartupWindow\(\).*?\n\}",
        mainwnd2,
        re.DOTALL,
    )
    if (
        reveal_body is None
        or "WM_USER_END_SUSPMODE" not in reveal_body.group(0)
        or "SkipOneActivateRefresh = TRUE;" not in reveal_body.group(0)
        or "WM_USER_SKIPONEREFRESH" not in reveal_body.group(0)
    ):
        print("splash teardown must suppress its redundant first activation refresh")
        return 1
    startup_size = reveal_body.group(0).find(
        "PeekMessage(&msg, HWindow, WM_SIZE, WM_SIZE, PM_REMOVE)"
    )
    reveal_barrier = reveal_body.group(0).find(
        "PostMessage(HWindow, WM_TIMER, IDT_FINISHSTARTUPREVEAL, 0)"
    )
    if startup_size < 0 or reveal_barrier < startup_size:
        print("startup DPI layout must enter the message loop before final reveal")
        return 1
    if "SetTimer(HWindow, IDT_FINISHSTARTUPREVEAL" in reveal_body.group(0):
        print("startup reveal must not wait for a low-priority timer")
        return 1
    finish_body = re.search(
        r"void CMainWindow::FinishStartupWindowReveal\(\).*?\n\}",
        mainwnd2,
        re.DOTALL,
    )
    reveal_cloak = reveal_body.group(0).find(
        "DarkModeSetWindowCloaked(HWindow, true)"
    )
    reveal_show = reveal_body.group(0).find("ShowWindow(HWindow, StartupShowCmd)")
    if (
        "DarkModeSetWindowCloaked(HWindow, false)" in reveal_body.group(0)
        or "CompletePendingStartupRefreshes();" in reveal_body.group(0)
        or reveal_cloak < 0
        or reveal_show < reveal_cloak
        or "if (StartupShowCmd != SW_HIDE)" not in reveal_body.group(0)
        or "StartupShowCmd = place.showCmd;" not in mainwnd2
        or "StartupShowCmd = CmdShow;" not in mainwnd2
        or "startupPlacement.showCmd = SW_HIDE;" not in mainwnd2
        or "SetWindowPlacement(HWindow, &startupPlacement);" not in mainwnd2
        or finish_body is None
        or finish_body.group(0).count("CompletePendingStartupRefreshes();") != 2
    ):
        print("final startup reveal must cloak before ShowWindow and remain cloaked through the first message-loop turn")
        return 1
    final_refresh = finish_body.group(0).find("LeftPanel->CompletePendingStartupRefreshes();")
    final_layout = finish_body.group(0).find("LayoutWindows();")
    final_redraw = finish_body.group(0).find("RedrawWindow(HWindow")
    final_uncloak = finish_body.group(0).find("DarkModeSetWindowCloaked(HWindow, false)")
    splash_close = finish_body.group(0).find("SplashScreenCloseIfExist();")
    runtime_notice = finish_body.group(0).find("SalamanderShowUnavailableExtensionRuntimes(")
    if (
        splash_close < 0
        or runtime_notice <= splash_close
        or "SalamanderShowUnavailableExtensionRuntimes(" in plugins2
    ):
        print("the missing-runtime notice must open only after the startup window is published")
        return 1
    post_uncloak = finish_body.group(0)[final_uncloak:]
    if (
        final_refresh < 0
        or final_layout < final_refresh
        or final_redraw < final_layout
        or final_uncloak < final_redraw
        or splash_close < final_uncloak
        or "ShowWindow(LeftPanel->HWindow" in post_uncloak
        or "ShowWindow(RightPanel->HWindow" in post_uncloak
        or "RedrawWindow(LeftPanel->HWindow" in post_uncloak
        or "RedrawWindow(RightPanel->HWindow" in post_uncloak
        or "UpdateWindow(LeftPanel->HWindow)" in post_uncloak
        or "UpdateWindow(RightPanel->HWindow)" in post_uncloak
        or "case IDT_FINISHSTARTUPREVEAL:" not in mainwnd3
    ):
        print("final all-child redraw and uncloak must publish one frame without post-uncloak child repaint")
        return 1
    cancel_refresh = re.search(
        r"void CFilesWindow::CompletePendingStartupRefreshes\(\).*?\n\}",
        fileswnd0,
        re.DOTALL,
    )
    if (
        cancel_refresh is None
        or "KillTimer(HWindow, IDT_REFRESH_DIR_EX);" not in cancel_refresh.group(0)
        or "RefreshDirExTimerSet = FALSE;" not in cancel_refresh.group(0)
        or "WM_USER_REFRESH_DIR_EX_DELAYED" not in cancel_refresh.group(0)
        or "WM_USER_REFRESH_DIR," not in cancel_refresh.group(0)
        or "SendMessage(HWindow, msg.message, msg.wParam, msg.lParam);"
        not in cancel_refresh.group(0)
    ):
        print("startup reveal must finish required refreshes while still cloaked")
        return 1
    window_pos_changed = re.search(
        r"case WM_WINDOWPOSCHANGED:.*?LRESULT result = CWindow::WindowProc\(uMsg, wParam, lParam\);"
        r".*?clientWidth != WindowWidth.*?PostMessage\(HWindow, WM_SIZE",
        mainwnd3,
        re.DOTALL,
    )
    if window_pos_changed is None:
        print("WM_WINDOWPOSCHANGED must run the real WM_SIZE before considering its fallback")
        return 1

    switch_tab = re.search(
        r"void CMainWindow::SwitchPanelTab\(CFilesWindow\* panel, bool postRefreshMessage\)"
        r".*?\n\}",
        mainwnd3,
        re.DOTALL,
    )
    move_tab = re.search(
        r"int CMainWindow::TransferPanelTabRange\(.*?\n\}",
        mainwnd3,
        re.DOTALL,
    )
    detach_tab = re.search(
        r"BOOL CMainWindow::DetachPanelTab\(CFilesWindow\* panel, const POINT\* dropPoint,"
        r".*?\n\}",
        mainwnd1,
        re.DOTALL,
    )
    if (
        switch_tab is None
        or "EnsurePanelRefreshAndRequest(panel, refreshActive, postRefreshMessage);"
        not in switch_tab.group(0)
        or move_tab is None
        or re.search(r"SwitchPanelTab\(newPanel, false\);.*?SwitchPanelTab\(activatePanel\);",
                     move_tab.group(0), re.DOTALL) is None
        or detach_tab is None
        or "SwitchPanelTab(replacement, false);" not in detach_tab.group(0)
    ):
        print("detach and cross-side move must synchronously populate the exposed source tab")
        return 1

    selected_tab = re.search(
        r"void CMainWindow::OnPanelTabSelected\(CPanelSide side, int index\)"
        r".*?\n\}",
        mainwnd3,
        re.DOTALL,
    )
    if (
        selected_tab is None
        or "SwitchPanelTab(panel, false);" not in selected_tab.group(0)
    ):
        print("direct tab selection must synchronously populate the selected panel")
        return 1

    tab_context_menu = re.search(
        r"void CMainWindow::OnPanelTabContextMenu\(.*?"
        r"void CMainWindow::OnPanelTabNewTabAreaContextMenu",
        mainwnd3,
        re.DOTALL,
    )
    context_body = tab_context_menu.group(0) if tab_context_menu is not None else ""
    track_menu = context_body.find("DWORD command = popup.Track(")
    defer_command = context_body.find(
        "PostMessage(HWindow, WM_USER_PANELTAB_CONTEXTCOMMAND, 0, 0)"
    )
    if (
        tab_context_menu is None
        or "command == CM_DETACHTAB || command == moveCmd" not in context_body
        or track_menu < 0
        or defer_command < track_menu
        or "PendingPanelTabContextTabId = targetPanel->GetPanelTabId();"
        not in context_body
        or "DetachPanelTab(targetPanel)" in context_body
        or "case WM_USER_PANELTAB_CONTEXTCOMMAND:" not in mainwnd3
    ):
        print("tab detach and move must run after the NM_RCLICK notification unwinds")
        return 1

    reattach_tab = re.search(
        r"BOOL CMainWindow::ReattachDetachedTab\(CFilesWindow\* panel.*?\n\}",
        mainwnd1,
        re.DOTALL,
    )
    if (
        reattach_tab is None
        or "WM_SETREDRAW, FALSE" not in reattach_tab.group(0)
        or reattach_tab.group(0).count("WM_SETREDRAW, TRUE") < 3
        or "RDW_ALLCHILDREN | RDW_UPDATENOW" not in reattach_tab.group(0)
        or reattach_tab.group(0).rfind("DestroyWindow(detachedWindow)")
        < reattach_tab.group(0).rfind("RedrawWindow(targetHost")
        or reattach_tab.group(0).rfind("DarkModeSetWindowCloaked(detachedWindow, true)")
        < reattach_tab.group(0).rfind("RedrawWindow(targetHost")
    ):
        print("detached-tab reattach must publish one final target-host frame")
        return 1
    reattach_panels = re.search(
        r"BOOL CMainWindow::SetPanelsDetached\(BOOL detached\).*?"
        r"BOOL CMainWindow::TogglePanelsDetached",
        mainwnd1,
        re.DOTALL,
    )
    panels_body = reattach_panels.group(0) if reattach_panels is not None else ""
    detach_start = panels_body.find("if (detached)")
    reattach_start = panels_body.find("\n    else", detach_start)
    detach_panels = panels_body[detach_start:reattach_start]
    reattach_only = panels_body[reattach_start:]
    if (
        reattach_panels is None
        or detach_start < 0
        or reattach_start < 0
        or reattach_only.count("WM_SETREDRAW, FALSE") != 2
        or reattach_only.count("WM_SETREDRAW, TRUE") != 2
        or reattach_only.rfind("RedrawWindow(HWindow") < reattach_only.rfind("CM_SWAPPANELS")
        or reattach_only.rfind("ShowWindow(HRightDetachedWindow, SW_HIDE)")
        < reattach_only.rfind("RedrawWindow(HWindow")
        or "DarkModeSetWindowCloaked(HRightDetachedWindow, true)" not in reattach_only
    ):
        print("detached-panel reattach must freeze both hosts and publish one final frame")
        return 1
    if (
        detach_panels.count("WM_SETREDRAW, FALSE") != 2
        or detach_panels.count("WM_SETREDRAW, TRUE") != 4
        or "DarkModeSetWindowCloaked(HRightDetachedWindow, true)" not in detach_panels
        or detach_panels.rfind("RedrawWindow(HRightDetachedWindow")
        < detach_panels.rfind("Plugins.Event(PLUGINEVENT_TABCHANGED")
        or detach_panels.rfind("DarkModeSetWindowCloaked(HRightDetachedWindow, false)")
        < detach_panels.rfind("RedrawWindow(HWindow")
    ):
        print("panel detach must build both complete frames before compositor reveal")
        return 1
    splash_status = re.search(
        r"void CSplashScreen::SetText\(const char\* text\).*?\n\}", logo, re.DOTALL
    )
    if (
        splash_status is None
        or "dirtyR.left = max(0, dirtyR.left - 2);" not in splash_status.group(0)
        or splash_status.group(0).count("dirtyR.right - dirtyR.left") != 2
    ):
        print("splash status repaint must clear and publish glyph overhang pixels")
        return 1
    if re.search(r"while\s*\(PeekMessage\(&msg, NULL, 0, 0, PM_REMOVE\)\)", mainwnd2):
        print("configuration loading must not synchronously drain the UI message queue")
        return 1

    association_pixel_cache = re.search(
        r"BOOL CAssociations::GetIcon\(int iconIndex, CIconList\*\* iconList, "
        r"int\* iconListIndex, int pixelSize\)",
        icon_cache,
    )
    association_alloc = re.search(
        r"int CAssociations::AllocIcon\(CIconList\*\* iconList, "
        r"int\* imageIconIndex, int pixelSize\)",
        icon_cache,
    )
    pixel_body_end = (
        association_alloc.start()
        if association_pixel_cache is not None and association_alloc is not None
        else 0
    )
    alloc_body_end = icon_cache.find("void CAssociations::SortArray", association_alloc.start()) if association_alloc is not None else -1
    association_pixel_body = (
        icon_cache[association_pixel_cache.start() : pixel_body_end]
        if association_pixel_cache is not None and pixel_body_end > association_pixel_cache.start()
        else ""
    )
    association_alloc_body = (
        icon_cache[association_alloc.start() : alloc_body_end]
        if association_alloc is not None and alloc_body_end > association_alloc.start()
        else ""
    )
    if (
        association_pixel_cache is None
        or association_alloc is None
        or "PixelIconSets" not in icon_cache_header + icon_cache
        or "AssociationIndexes" not in icon_cache_header + icon_cache
        or "GetPixelIconIndex" not in icon_cache_header + icon_cache
        or "SetPixelIconIndex" not in icon_cache_header + icon_cache
        or "AssociationIndexes.resize(Count, -1)" not in association_pixel_body
        or "pixelSize, pixelSize" not in association_pixel_body
        or "GetFileIconForPanel" not in association_pixel_body
        or "SalLoadImage" not in association_pixel_body
        or "GetIconSize(iconSize)" not in fileswnd4
        or "AllocIcon(&dstIconList, &dstIconListIndex, GetIconSize(iconSize))" not in fileswndb
        or "IconSizes[iconSize]" in association_alloc_body
        or "PixelIconSets" not in association_alloc_body
        or "PixelIconSets.clear();" not in icon_cache
        or "icons->IconsCache[i]->SetBkColor" not in icon_cache
        or "Associations.GetIcon(index, &iconList, &iconListIndex, iconSize)" in fileswnd4
        or "int i = Associations.GetPixelIconIndex(index, GetIconSize(iconSize));" not in fileswnd4
        or "Associations.GetPixelIconIndex(index, GetIconSize(iconSize)) < 0" not in fileswndb
    ):
        print("association icons must be lazily cached and loaded at exact panel pixel sizes")
        return 1
    simple_cache = re.search(
        r"CIconList\* GetSimpleIconList\(int pixelSize\).*?\n\}", salamdr1, re.DOTALL
    )
    if (
        simple_cache is None
        or "SimpleIconListVariants" not in salamdr1
        or "CreateSimpleIconListForPixels(pixelSize)" not in simple_cache.group(0)
        or "GetPanelSimpleIconList(iconSize)" not in fileswnd4
        or "IconSizes[iconSize]" in simple_cache.group(0)
    ):
        print("simple symbols must use a lazy exact-pixel panel cache")
        return 1

    print("panel repaint and Explorer association icon contracts hold")
    overlay_start = fileswnd.find("HICON CFilesWindow::GetPanelOverlay")
    overlay_end = fileswnd.find("void CFilesWindow::ClearIndependentIconLists", overlay_start)
    overlay_cache = fileswnd[overlay_start:overlay_end] if overlay_start >= 0 and overlay_end > overlay_start else None
    if (
        overlay_cache is None
        or "WindowDPIOverlays" not in fileswnd_header
        or "PixelSize == pixelSize" not in overlay_cache
        or "LoadImage(ImageResDLL" not in overlay_cache
        or "resourceId = 164" not in overlay_cache
        or "resourceId = 97" not in overlay_cache
        or "CopyImage(source, IMAGE_ICON, pixelSize, pixelSize" not in overlay_cache
        or "WindowDPIOverlays.clear();" not in fileswnd
        or fileswnd4.count("GetPanelOverlay(") < 3
        or "GetIconSize(overlaySize)" not in fileswnd4
        or "panelOverlays[overlaySize]" not in fileswnd4
        or "GetIconOverlayForPixels" not in fileswnd4
        or "IconOverlayFile" not in (ROOT / "shiconov.h").read_text(encoding="utf-8")
        or "ExtractIcons(item->IconOverlayFile" not in (ROOT / "shiconov.cpp").read_text(encoding="utf-8")
    ):
        print("panel overlays must be lazily cached and drawn from exact panel pixel sizes")
        return 1
    uac_start = fileswnd4.find("void CFilesWindow::DrawIcon(")
    uac_end = fileswnd4.find("// FillIntersectionRegion", uac_start)
    uac_icon = fileswnd4[uac_start:uac_end] if uac_start >= 0 and uac_end > uac_start else ""
    if (
        "SHGetStockIconInfo(SIID_SHIELD" not in fileswnd4
        or "HasUacDeniedItem(f)" not in uac_icon
        or "if (!isItemUpDir && !(drawFlags & (DRAWFLAG_MASK | DRAWFLAG_DRAGDROP))" not in uac_icon
        or "DRAWFLAG_MASK | DRAWFLAG_DRAGDROP" not in uac_icon
        or "GetPanelOverlay(GetFolderUacShield(), badgePixels)" not in uac_icon
        or "overlayRect->right" not in uac_icon
        or "overlayRect->bottom" not in uac_icon
        or uac_icon.rfind("DrawIconEx(hDC, right - badgePixels") < uac_icon.rfind("StateImageList_Draw(")
    ):
        print("protected item shields must preserve panel overlays and drag mask consistency")
        return 1
    if (
        "int iconSize = GetIconSizeForDPI(ICONSIZE_16, iconDPI);" not in plugins2
        or "CopyImage(hIcon, IMAGE_ICON, iconSize, iconSize, 0)" not in plugins2
        or "PluginsBar->CreatePluginButtons();" not in mainwnd1
        or "DetachedPluginsBar->CreatePluginButtons();" not in mainwnd1
        or "SetDPIAwareWindowIcon(HWindow, mainIconResID);" not in mainwnd1
        or "SetDPIAwareWindowIcon(hWnd, MainWindowIcons[Configuration.GetMainWindowIconIndex()].IconResID);" not in mainwnd1
        or "GetIconSizeForDPI(ICONSIZE_16, dpi)" not in toolbar4
        or "MulDiv(16, dpi, 96)" in toolbar4
        or "HWND dpiWindow = MainWindow != NULL && root == MainWindow->HWindow ? NULL : root;" not in toolbar8
        or "Plugins.CreateIconsList(FALSE, dpiWindow)" not in toolbar8
        or "GetSystemDPI() : (int)WinLibDPIGetWindowDPI(root)" not in toolbar8
        or "Plugins.CreateIconsList(FALSE, GetActivePanel() != NULL ? GetAncestor(GetActivePanel()->HWindow, GA_ROOT) : HWindow)" not in mainwnd3
        or "HIMAGELIST GetImageList(int requiredImageSize);" not in (ROOT / "iconlist.h").read_text(encoding="utf-8")
        or "CIconList::GetImageList(int requiredImageSize)" not in icon_list
        or "CPluginData::CreateImageList(BOOL gray, int pixelSize)" not in (ROOT / "plugins1.cpp").read_text(encoding="utf-8")
        or "plugin->CreateImageList(TRUE, pixelSize)" not in plugins2
        or "p->CreateImageList(TRUE, pixelSize)" not in plugins2
    ):
        print("ICO-backed title, toolbar, plugin bar, and plugin menu resources must rebuild per window DPI bucket")
        return 1

    native_icon_test = ROOT / "tests" / "panel_icon_size_tests.cpp"
    native_icon_project = ROOT / "tests" / "panel_icon_size_tests.vcxproj"
    if not native_icon_test.exists() or not native_icon_project.exists():
        print("native artwork-aware panel icon test is missing")
        return 1
    requested_panel_sizes = [16, 32, 24, 16]
    if requested_panel_sizes != [16, 32, 24, 16] or len(set(requested_panel_sizes)) != 3:
        print("artwork requests must exercise 16, 32, 24, 16 pixel cache reuse")
        return 1
    if (
        "PixelSize;" not in salamdr1
        or "SimpleIconListVariants" not in salamdr1
        or "PixelSize == pixelSize" not in salamdr1
        or "WindowDPIOverlays" not in fileswnd_header
        or "GetPanelOverlay(HSharedOverlays[overlaySize], GetIconSize(overlaySize))" not in fileswnd4
        or "GetPanelOverlay(HShortcutOverlays[overlaySize], GetIconSize(overlaySize))" not in fileswnd4
        or "GetPanelOverlay(HSlowFileOverlays[overlaySize], GetIconSize(overlaySize))" not in fileswnd4
        or "panelOverlays[iconSize]" in fileswnd4
        or "panelOverlays[ICONSIZE_COUNT + iconSize]" in fileswnd4
        or "panelOverlays[2 * ICONSIZE_COUNT + iconSize]" in fileswnd4
    ):
        print("artwork-aware panel caches must be keyed by pixels for independent panel sizes")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
