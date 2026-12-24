#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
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

    entry = read(ROOT / "src/plugins/salamatrix-host/salamatrix_sally_entry.cpp")
    require(entry, r"return LAST_VERSION_OF_SALAMANDER;",
            "Sally plugin entry does not return the vendored SDK version")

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
