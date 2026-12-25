#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Require Sally FS updates to stay off process-heap walking. | Guessing host array layouts froze the main window and left the listing incomplete. | | Grok 4.7 |
# | 2026-12-24 | Require Sally FS updates to change only added or removed rows. | A self-posted refresh restarted listing and Sally rebuilt the whole panel, so the extension list kept clearing. | | Grok 4.7 |
# | 2026-12-24 | Require ReleasePluginData to clear the host PluginData pointer and keep a live FS listing across runtime unload. | Closing Sally with the Salamatrix FS panel open left a deleted pointer and rebuilt the catalog under that panel. | | Grok 4.7 |
# | 2026-12-24 | Require FileFromBridge to zero CFileData when the bridge file is missing. | Plugin-FS SetupView passes a NULL upper directory and then frees the converted copy. | | Grok 4.7 |
# | 2026-12-24 | Require the Sally view flush to keep unread host columns. | Opening the Salamatrix FS panel wrote NULL GetText callbacks over Size/Date columns. | | Grok 4.7 |
# | 2026-12-24 | Require the Sally extension dialog to keep a clicked list row selected. | LBN_SELCHANGE was handled as a button command and refilled the list immediately. | | Grok 4.7 |
# | 2026-12-24 | Require the overlay installer to warn against adding extension.json. | Sally Plugin Manager loads a selected .json file as a language catalog and reports error 2. | | Grok 4.7 |
# | 2026-12-24 | Require the Sally adapter to cache host interfaces during PluginEntry. | The host entry object is stack-allocated and cannot be used during plugin unload. | | Grok 4.7 |
# | 2026-12-24 | Require plugin sources to keep the Samandarin SDK version check. | A bare spl_vers.h include made the framework demand Sally SDK 109 from the compat host. | | Grok 4.7 |
# | 2026-12-24 | Verify the Sally overlay adapter, exports, and service lookup. | Stock Sally loads SDK 109 DLLs and has no host QueryService. | | Grok 4.7 |

"""Noninteractive checks for the Salamatrix Sally overlay."""

from __future__ import annotations

import ctypes
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
PLUGIN_DLLS = (
    ("salamatrix", "salamatrix.dll"),
    ("javascriptruntime", "javascriptruntime.dll"),
    ("pythonruntime", "pythonruntime.dll"),
    ("powershellruntime", "powershellruntime.dll"),
    ("phpruntime", "phpruntime.dll"),
    ("luaruntime", "luaruntime.dll"),
    ("salamatrixai", "salamatrixai.dll"),
    ("salamatrixailocalllama", "salamatrixailocalllama.dll"),
)


def fail(message: str) -> None:
    raise SystemExit(message)


def read(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def require(text: str, pattern: str, message: str) -> None:
    if re.search(pattern, text, flags=re.S) is None:
        fail(message)


def source_contracts() -> None:
    sally_vers = read(ROOT / "src/plugins/shared-sally/spl_vers.h")
    require(sally_vers, r"#define LAST_VERSION_OF_SALAMANDER 109",
            "vendored Sally SDK does not report LAST_VERSION_OF_SALAMANDER 109")
    sam_vers = read(ROOT / "src/plugins/shared/spl_vers.h")
    require(sam_vers, r"#define LAST_VERSION_OF_SALAMANDER 107",
            "Samandarin SDK is no longer 107")
    props = read(ROOT / "src/plugins/shared/vcxproj/plugin_sally.props")
    require(props, r"\.\.\\\.\.\\shared;\.\.\\\.\.\\shared-sally",
            "Sally plugin props do not keep Samandarin SDK headers ahead of the vendored Sally SDK")
    versinfo = read(ROOT / "src/plugins/salamatrix/versinfo.rh2")
    require(versinfo, r'#include "\.\./shared/spl_vers\.h"',
            "Salamatrix versinfo still includes spl_vers.h by bare name")

    entry = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_entry.cpp")
    require(entry, r"return LAST_VERSION_OF_SALAMANDER;",
            "Sally plugin entry does not return the vendored SDK version")
    require(entry, r"SalamatrixHostSetSallyEntry\(salamander\);",
            "Sally plugin entry does not cache the host interfaces")
    require(entry, r"SalamatrixHostDropSallyEntryObject\(\);",
            "Sally plugin entry keeps the stack-allocated host entry object")

    bridge = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_bridge.cpp")
    require(bridge, r"g_sallyGeneral = entry->GetSalamanderGeneral\(\);",
            "Sally bridge does not cache GetSalamanderGeneral during PluginEntry")
    require(bridge, r"g_sallyGUI = entry->GetSalamanderGUI\(\);",
            "Sally bridge does not cache GetSalamanderGUI during PluginEntry")
    require(bridge, r"CSalamanderGeneralAbstract\* General\(\)\s*\{\s*return g_sallyGeneral;",
            "Sally bridge still resolves General through the host entry object")
    if "Entry()->GetSalamanderGeneral()" in bridge:
        fail("Sally bridge still calls GetSalamanderGeneral on the host entry object")

    wrappers = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_wrappers.cpp")
    if "SalamatrixHostGetSallyEntry()" in wrappers:
        fail("Sally wrappers still dereference the host entry object after PluginEntry")

    compat_view = read(ROOT / "src/plugins/salamatrix-host/salamatrix_compat_impl.cpp")
    require(compat_view, r"Loaded\[index\] = TRUE;",
            "compat view does not mark columns loaded by GetColumn")
    require(compat_view, r"if \(!Loaded\[i\]\)\s+continue;",
            "compat view flush still writes unread host columns")
    if re.search(r"for \(int i = 0; i < ColumnCount && i < 64; \+\+i\)", compat_view):
        fail("compat view flush still iterates GetColumnsCount instead of loaded columns")

    require(bridge, r"TerminateCompatTransferBuffer\(\);",
            "Sally column trampoline does not NUL-terminate plugin transfer text")
    require(bridge, r"ConvertColumnToSally\(\*column, sally, TRUE\);",
            "Sally InsertColumn does not install a plugin GetText trampoline")
    require(bridge, r"incomingGetText != previousGetText",
            "Sally SetColumn still replaces unchanged host GetText callbacks")
    require(bridge, r"SalamatrixWideToUtf8\(name\.Text\(\), buf, MAX_PATH\);",
            "GetPluginFSName still writes past the Samandarin MAX_PATH buffer")
    require(compat_view, r"CFileData\* FileFromBridge\(const SalamatrixBridgeFile\* bridge, CFileData& file\)\s*\{\s*memset\(&file, 0, sizeof\(file\)\);\s*if \(bridge == NULL\)\s*return NULL;",
            "FileFromBridge still leaves CFileData uninitialized when the bridge file is NULL")
    require(compat_view, r"PluginData\(compat\)->ReleasePluginData\(data, isDir\);\s*if \(file != NULL\)\s*file->PluginData = data\.PluginData;",
            "ReleasePluginData still leaves the deleted PluginData pointer on the Sally host item")
    require(wrappers, r"SalamatrixCompatPluginDataRelease\(Compat, &bridge, isDir\);\s*file\.PluginData = bridge\.PluginData;",
            "Sally ReleasePluginData wrapper does not write the cleared PluginData pointer back to the host item")

    packages = read(ROOT / "src/plugins/salamatrix/salamatrix_packages.cpp")
    require(packages, r"if \(FileSystem != NULL && FileSystem->HasLiveFileSystems\(\)\)",
            "catalog Refresh still tears down packages while a Salamatrix FS panel is open")
    require(packages, r"Owner->ReevaluateRuntimeUsability\(\);",
            "root Salamatrix listing does not re-check runtime usability before adding items")
    require(packages, r"FileSystem->RefreshLiveFileSystems\(\);",
            "a newly usable runtime does not refresh an already open Salamatrix FS panel")
    require(packages, r"if \(forceRefresh && !selfPostedRefresh\)",
            "a self-posted Sally FS refresh still restarts the background listing")
    require(packages, r"listingChanged = !succeeded \|\| !previousComplete \|\|",
            "a completed Sally FS listing still posts a panel refresh when nothing changed")
    require(packages, r"SalamatrixSallyApplyIncrementalListing\(",
            "Sally FS updates still ask the host to rebuild the whole panel")
    incremental = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_incremental.cpp")
    require(incremental, r"general->GetPanelItem\(panel, &index, &isDir\)",
            "Sally incremental refresh does not read the live panel rows")
    require(incremental, r"general->RepaintChangedItems\(panel\);",
            "Sally incremental refresh does not repaint updated rows")
    if "HeapWalk(" in incremental or "HeapLock(" in incremental:
        fail("Sally incremental refresh still walks process heaps on the UI thread")
    require(packages, r"if \(liveById.size\(\) != desired.size\(\)\)",
            "Sally FS refresh still tries to mutate the panel when rows were added or removed")
    stubs = read(ROOT / "src/plugins/salamatrix-host/salamatrix_compat_general_stubs.cpp")
    require(stubs, r"SalamatrixSallyGetPanelWithPluginFS\(SalamatrixSallyLookupFS\(pluginFS\), &panel\)",
            "compat GetPanelWithPluginFS still cannot find the Sally panel that owns the FS")

    framework = read(ROOT / "src/plugins/salamatrix/salamatrix.cpp")
    require(framework, r"HIWORD\(wParam\) != BN_CLICKED",
            "Sally extension dialog still treats listbox selection as a button command")
    require(framework, r"FillSallyExtensionList\(dialog, extIndex\)",
            "Sally extension dialog does not restore the selected row after Enable/Disable/Configure")
    require(framework, r"LB_SETCURSEL, selectedListIndex",
            "Sally extension list does not restore the selected row after refill")
    if re.search(r"FillSallyExtensionList\(dialog\);\s*return TRUE;", framework):
        fail("Sally extension dialog still refills the list after every WM_COMMAND")

    compat_entry = read(ROOT / "src/plugins/salamatrix-host/salamatrix_compat_impl.cpp")
    require(compat_entry, r"CSalamatrixCompatEntry::GetVersion\(\) \{ return LAST_VERSION_OF_SALAMANDER; \}",
            "compat entry no longer reports the Samandarin SDK version to plugin sources")

    fill = read(ROOT / "src/plugins/salamatrix-host/salamatrix_compat_impl.cpp")
    require(fill, r"SalamatrixCompatFillFileData",
            "compat facade does not fill Samandarin CFileData from the Sally bridge")
    require(fill, r"SalamatrixWideToUtf8\(bridge\.NameW",
            "CFileData fill does not convert Sally wide names to UTF-8")
    require(fill, r"strlen\(file\.Name\) > 511 \? 511",
            "CFileData fill does not cap Samandarin NameLen at 511")
    require(fill, r"file\.NameW = bridge\.NameW",
            "CFileData fill does not preserve the Sally wide name")

    framework_def = read(ROOT / "src/plugins/salamatrix/salamatrix_sally.def")
    for name in (
        "SalamanderPluginEntry",
        "SalamanderPluginGetReqVer",
        "SalamatrixQueryService",
        "SalamatrixRegisterServiceOwned",
        "SalamatrixUnregisterServiceOwned",
        "SalamatrixAcquireService",
        "SalamatrixReleaseService",
    ):
        require(framework_def, name, f"framework Sally DEF does not export {name}")

    lookup = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_bridge.cpp")
    require(lookup, r'GetModuleHandleW\(L"salamatrix\.dll"\)',
            "runtime lookup does not load the plugin-local framework registry")
    require(lookup, r'GetProcAddress\(framework, "SalamatrixQueryService"\)',
            "runtime lookup does not resolve SalamatrixQueryService")
    require(lookup, r"if \(framework == NULL\)\s+return FALSE;",
            "runtime lookup does not fail closed when the framework DLL is not loaded yet")

    for runtime in (
        "javascriptruntime",
        "pythonruntime",
        "powershellruntime",
        "phpruntime",
        "luaruntime",
    ):
        source = read(ROOT / f"src/plugins/{runtime}/{runtime}.cpp")
        require(source, r"TryRegister\w+Runtime\(\)",
                f"{runtime} no longer retries runtime registration")
        require(source, r"Event\(", f"{runtime} has no Event handler for load-order retry")

    projects = list((ROOT / "src/plugins").glob("*/vcxproj/*_sally.vcxproj"))
    if len(projects) < 8:
        fail("Sally overlay projects are missing")
    for project in projects:
        text = read(project)
        require(text, r"plugin_sally\.props", f"{project.name} does not import Sally props")
        require(text, r"plugin_sally\.targets", f"{project.name} does not compile the Sally adapter")

    installer = read(ROOT / "tools/install_salamatrix_sally_overlay.ps1")
    require(installer, r"sally\.exe", "overlay installer does not detect sally.exe")
    require(installer, r"plugins\.ver", "overlay installer does not document plugins.ver")
    require(installer, r"extension\.json", "overlay installer does not warn against adding extension.json")
    require(installer, r"Salamatrix Framework", "overlay installer does not point extension setup at Salamatrix Configuration")
    if "Set-Content" in installer and "plugins.ver" in installer:
        fail("overlay installer must leave plugins.ver unchanged")

    for notice in (ROOT / "doc").glob("third_party*.md"):
        if "Sally plugin SDK 109" not in read(notice):
            fail(f"{notice.name} does not credit the vendored Sally plugin SDK")


def build_root() -> Path | None:
    env = os.environ.get("OPENSAL_BUILD_DIR")
    candidates = []
    if env:
        candidates.append(Path(env) / "salamander" / "Debug_x64_sally")
        candidates.append(Path(env) / "salamander" / "Release_x64_sally")
    candidates.append(ROOT / "build" / "salamander" / "Debug_x64_sally")
    candidates.append(ROOT / "build" / "salamander" / "Release_x64_sally")
    for path in candidates:
        if (path / "plugins" / "salamatrix" / "salamatrix.dll").is_file():
            return path
    return None


def load_dll(path: Path) -> ctypes.WinDLL:
    if hasattr(os, "add_dll_directory"):
        os.add_dll_directory(str(path.parent))
    return ctypes.WinDLL(str(path))


def binary_checks(root: Path) -> None:
    loaded = {}
    for folder, name in PLUGIN_DLLS:
        path = root / "plugins" / folder / name
        if not path.is_file():
            fail(f"missing {path}")
        dll = load_dll(path)
        dll.SalamanderPluginGetReqVer.restype = ctypes.c_int
        version = dll.SalamanderPluginGetReqVer()
        if version != 109:
            fail(f"{name} does not report SDK 109")
        loaded[name] = dll

    framework_bytes = (root / "plugins" / "salamatrix" / "salamatrix.dll").read_bytes()
    if b"This plugin requires Open Samandarin" not in framework_bytes:
        fail("salamatrix.dll does not keep the Samandarin SDK version check")
    if b"This plugin requires Sally" in framework_bytes:
        fail("salamatrix.dll still demands Sally SDK 109 from the compat host")

    fw = loaded["salamatrix.dll"]
    query = fw.SalamatrixQueryService
    register = fw.SalamatrixRegisterServiceOwned
    unregister = fw.SalamatrixUnregisterServiceOwned
    query.argtypes = [ctypes.c_char_p, ctypes.c_uint, ctypes.POINTER(ctypes.c_void_p),
                      ctypes.POINTER(ctypes.c_uint), ctypes.POINTER(ctypes.c_char_p)]
    query.restype = ctypes.c_int
    register.argtypes = [ctypes.c_char_p, ctypes.c_uint, ctypes.c_void_p, ctypes.c_char_p, ctypes.c_void_p]
    register.restype = ctypes.c_int
    unregister.argtypes = [ctypes.c_char_p, ctypes.c_void_p, ctypes.c_void_p]
    unregister.restype = ctypes.c_int

    marker = ctypes.c_int(42)
    iface = ctypes.c_void_p()
    version = ctypes.c_uint()
    provider = ctypes.c_char_p()
    service_id = b"Salamatrix.SallyOverlay.Test"
    if not register(service_id, 0x00010000, ctypes.cast(ctypes.pointer(marker), ctypes.c_void_p),
                    b"sally-overlay-test", None):
        fail("SalamatrixRegisterServiceOwned failed")
    if not query(service_id, 0x00010000, ctypes.byref(iface), ctypes.byref(version), ctypes.byref(provider)):
        fail("SalamatrixQueryService failed")
    if version.value != 0x00010000:
        fail("SalamatrixQueryService returned the wrong version")
    if not unregister(service_id, ctypes.cast(ctypes.pointer(marker), ctypes.c_void_p), None):
        fail("SalamatrixUnregisterServiceOwned failed")
    if query(service_id, 0x00010000, ctypes.byref(iface), ctypes.byref(version), ctypes.byref(provider)):
        fail("unregistered service is still visible")


def find_vcvars() -> Path | None:
    vswhere = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio/Installer/vswhere.exe"
    if vswhere.is_file():
        install = subprocess.check_output(
            [str(vswhere), "-latest", "-products", "*", "-requires",
             "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
             "-property", "installationPath"],
            text=True,
        ).strip()
        candidate = Path(install) / "VC/Auxiliary/Build/vcvars64.bat"
        if candidate.is_file():
            return candidate
    fallback = Path(r"C:\Program Files\Microsoft Visual Studio\18\Enterprise\VC\Auxiliary\Build\vcvars64.bat")
    return fallback if fallback.is_file() else None


def utf_roundtrip() -> None:
    source = ROOT / "src/plugins/salamatrix/tests/sally_utf_tests.cpp"
    utf = ROOT / "src/plugins/salamatrix-host/salamatrix_host_utf.cpp"
    vcvars = find_vcvars()
    if vcvars is None:
        print("MSVC vcvars64.bat is unavailable; skipped native UTF conversion test.")
        return
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "sally_utf_tests.exe"
        command = (
            f'call "{vcvars}" >nul && cl /nologo /EHsc /std:c++17 '
            f'/I"{ROOT / "src/plugins/salamatrix-host"}" '
            f'"{source}" "{utf}" /Fe:"{exe}"'
        )
        compiled = subprocess.run(command, cwd=tmp, capture_output=True, text=True, shell=True)
        if compiled.returncode != 0:
            fail("native UTF conversion test failed to compile:\n" + compiled.stdout + compiled.stderr)
        ran = subprocess.run([str(exe)], capture_output=True, text=True)
        if ran.returncode != 0:
            fail("native UTF conversion test failed:\n" + ran.stdout + ran.stderr)


def installer_dry_run(root: Path) -> None:
    installer = ROOT / "tools/install_salamatrix_sally_overlay.ps1"
    with tempfile.TemporaryDirectory() as tmp:
        sally = Path(tmp) / "sally"
        plugins = sally / "plugins"
        plugins.mkdir(parents=True)
        (sally / "sally.exe").write_bytes(b"MZ")
        plugins_ver = plugins / "plugins.ver"
        plugins_ver.write_text("stock-sally-plugins\n", encoding="utf-8")
        completed = subprocess.run(
            [
                "powershell", "-NoProfile", "-ExecutionPolicy", "Bypass",
                "-File", str(installer),
                "-SallyDir", str(sally),
                "-PayloadDir", str(root),
            ],
            capture_output=True,
            text=True,
        )
        if completed.returncode != 0:
            fail("overlay installer dry-run failed:\n" + completed.stdout + completed.stderr)
        if not (plugins / "salamatrix" / "salamatrix.dll").is_file():
            fail("overlay installer did not copy salamatrix.dll")
        if not (sally / "extensions").is_dir():
            fail("overlay installer did not copy extensions")
        if plugins_ver.read_text(encoding="utf-8") != "stock-sally-plugins\n":
            fail("overlay installer modified plugins.ver")


def main() -> int:
    source_contracts()
    utf_roundtrip()
    root = build_root()
    if root is None:
        print("Sally overlay binaries are not built; source contracts passed.")
        return 0
    binary_checks(root)
    installer_dry_run(root)
    print(f"Sally overlay checks passed against {root}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
