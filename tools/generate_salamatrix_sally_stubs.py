#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Include the compatibility precompiled header from generated stubs. | Stub translation units need the Samandarin SDK types. | | Grok 4.7 |
# | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |

"""Generate Salamatrix Sally compatibility class headers and stub bodies."""

from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SHARED = ROOT / "src" / "plugins" / "shared"


def strip_comments(text: str) -> str:
    # Strip line comments first so a '/*' inside a '//' comment cannot swallow
    # later class declarations.
    text = re.sub(r"//.*?$", "", text, flags=re.M)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return text


def extract_class_body(text: str, class_name: str) -> str:
    match = re.search(rf"class\s+{class_name}\b[^{{]*\{{", text)
    if not match:
        raise SystemExit(f"class {class_name} not found")
    start = match.end()
    depth = 1
    i = start
    while i < len(text) and depth:
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
        i += 1
    return text[start : i - 1]


def split_methods(body: str) -> list[str]:
    methods = []
    buf = []
    depth = 0
    for ch in body:
        buf.append(ch)
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == ";" and depth == 0:
            stmt = "".join(buf).strip()
            buf = []
            if "virtual" in stmt and "WINAPI" in stmt:
                methods.append(re.sub(r"\s+", " ", stmt))
    return methods


def parse_method(stmt: str) -> tuple[str, str, str, str] | None:
    stmt = stmt.replace("= 0", "").strip().rstrip(";").strip()
    # Drop inline bodies used by append-only SDK methods.
    brace = stmt.find("{")
    if brace >= 0:
        stmt = stmt[:brace].strip()
    match = re.search(
        r"virtual\s+(.+?)\s+WINAPI\s+([A-Za-z0-9_]+)\s*\((.*)\)\s*(const)?\s*$",
        stmt,
    )
    if not match:
        return None
    ret, name, args, const = match.groups()
    args = re.sub(r"\s*=\s*[^,]+(?=,|$)", "", args)
    return ret.strip(), name, args.strip(), " const" if const else ""


def default_return(ret: str) -> str:
    ret = ret.replace("WINAPI", "").strip()
    if ret == "void":
        return ""
    if ret in {"BOOL", "bool"}:
        return "    return FALSE;\n"
    if "*" in ret:
        return "    return NULL;\n"
    if ret in {"HWND", "HICON", "HBITMAP", "HIMAGELIST", "HANDLE", "HINSTANCE", "HMENU"}:
        return "    return NULL;\n"
    if ret == "COLORREF":
        return "    return CLR_INVALID;\n"
    return "    return 0;\n"


def unused_params(args: str) -> str:
    if not args or args == "void":
        return ""
    names = []
    for part in args.split(","):
        part = part.strip()
        if not part:
            continue
        token = re.sub(r"\[[^\]]*\]", "", part).strip()
        name = token.split()[-1].lstrip("*&")
        if name and name not in {"const"} and re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", name):
            names.append(name)
    if not names:
        return ""
    return "    " + " ".join(f"UNREFERENCED_PARAMETER({n});" for n in names) + "\n"


def collect_methods(headers: list[tuple[Path, str]]) -> list[tuple[str, str, str, str]]:
    methods = []
    seen = set()
    for header, class_name in headers:
        text = strip_comments(header.read_text(encoding="utf-8", errors="replace"))
        body = extract_class_body(text, class_name)
        for stmt in split_methods(body):
            parsed = parse_method(stmt)
            if not parsed:
                continue
            ret, name, args, const = parsed
            key = f"{name}({args}){const}"
            if key in seen:
                continue
            seen.add(key)
            methods.append((ret, name, args, const))
    return methods


FILE_HEADER = """// SPDX-FileCopyrightText: 2026 Open Samandarin Authors
// SPDX-License-Identifier: GPL-2.0-or-later
// | Date | Summary | Reason | Ticket | Model |
// | 2026-12-24 | Generate Sally compat class headers and unused-method stubs. | The plugin-only Sally port implements a Samandarin-shaped host facade. | | Grok 4.7 |

"""


def implemented_methods(class_name: str) -> set[str]:
    names: set[str] = set()
    host = ROOT / "src" / "plugins" / "salamatrix-host"
    for path in (host / "salamatrix_compat_impl.cpp", host / "salamatrix_compat_gui.cpp"):
        text = path.read_text(encoding="utf-8")
        names.update(re.findall(rf"{class_name}::(\w+)\s*\(", text))
    return names


def write_header(path: Path, impl: str, base: str, methods: list[tuple[str, str, str, str]], extra: str = "") -> None:
    lines = [
        FILE_HEADER.rstrip("\n"),
        f"// Generated declaration for {impl}. Do not edit by hand.",
        "#pragma once",
        "",
        f"class {impl} : public {base}",
        "{",
        "public:",
    ]
    for ret, name, args, const in methods:
        lines.append(f"    virtual {ret} WINAPI {name}({args}){const};")
    if extra:
        lines.append(extra)
    lines.append("};")
    lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8", newline="\n")


def write_stubs(path: Path, impl: str, methods: list[tuple[str, str, str, str]], skip: set[str]) -> None:
    lines = [
        FILE_HEADER.rstrip("\n"),
        f"// Generated stubs for {impl}. Do not edit by hand.",
        '#include "salamatrix_compat_precomp.h"',
        "",
    ]
    for ret, name, args, const in methods:
        if name in skip:
            continue
        lines.append(f"{ret} WINAPI {impl}::{name}({args}){const}")
        lines.append("{")
        unused = unused_params(args)
        if unused:
            lines.append(unused.rstrip("\n"))
        ret_stmt = default_return(ret)
        if ret_stmt:
            lines.append(ret_stmt.rstrip("\n"))
        lines.append("}")
        lines.append("")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--out-dir", required=True)
    args = parser.parse_args()
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    jobs = [
        (
            "general",
            "CSalamatrixCompatGeneral",
            "CSalamanderGeneralAbstract",
            [(SHARED / "spl_gen.h", "CSalamanderGeneralCoreAbstract"),
             (SHARED / "spl_gen.h", "CSalamanderGeneralAbstract")],
            {
                "SalMessageBox", "GetMainWindowHWND", "GetMsgBoxParent", "Alloc", "Free",
                "DupStr", "GetPanelPath", "GetPluginFSName", "GetPanelFocusedItem",
                "GetPanelItem", "GetPanelSelectedItem", "GetSourcePanel", "GetIconLRFlags",
                "LoadStr", "LoadStrW", "GetConfigParameter", "GetCurrentColor",
                "SetFlagLoadOnSalamanderStart", "ChangePanelPath", "ChangePanelPathToPluginFS",
                "CloseDetachedFS", "PostRefreshPanelFS", "PostPluginMenuChanged",
                "RefreshPanelPath", "StartThrobber", "AddPluginFSTimer", "DuplicateAmpersands",
                "PrintDiskSize", "CopyTextToClipboard", "SafeGetOpenFileName",
                "SafeGetSaveFileName", "AgreeMask", "GetPanelSelection", "SelectPanelItem",
                "SelectAllPanelItems", "SetPanelFocusedItem", "RepaintChangedItems",
                "GetSalamanderCommand", "PostSalamanderCommand", "QueryService",
                "RegisterService", "UnregisterService", "RegisterServiceOwned",
                "UnregisterServiceOwned", "AcquireService", "ReleaseService",
                "InvokeOnMainThread", "GetPanelTabCount", "GetPanelTabInfo", "GetPanelTabPath",
                "ActivatePanelTab", "CreatePanelTab", "ClosePanelTabById", "ReorderPanelTab",
                "MovePanelTab", "SetPanelsDetached", "RegisterToolbarButton",
                "UnregisterToolbarButton", "RegisterPanelColumnDefinition",
                "GetSalamanderForOperations", "LookupFileIconPng", "CopyMovePaths",
                "DeletePaths", "RenamePath", "CreateDirectoryPath",
                "QueryFileLockingProcesses", "BeginElevatedRead", "EndElevatedRead",
                "ListDirectoryPage", "HashFileSha256", "OpenOperationProgress",
                "OpenOperationProgressEx", "UpdateOperationProgress",
                "UpdateOperationProgressStatus", "OperationProgressPaused",
                "OperationProgressCancelled", "CloseOperationProgress",
                "DeletePathsWithPanelProgress", "OpenFileInConfiguredViewer",
                "ShowMessageBox",
            },
        ),
        (
            "gui",
            "CSalamatrixCompatGUI",
            "CSalamanderGUIAbstract",
            [(SHARED / "spl_gui.h", "CSalamanderGUIAbstract")],
            {
                "AttachStaticText", "AttachHyperLink", "AttachProgressBar",
                "ChangeToArrowButton", "AttachButton", "AttachColorArrowButton",
                "AttachToolbarHeader", "CreateIconList", "DestroyIconList",
                "CreateMenuPopup", "DestroyMenuPopup", "CreateSVGIcon",
            },
        ),
        (
            "registry",
            "CSalamatrixCompatRegistry",
            "CSalamanderRegistryAbstract",
            [(SHARED / "spl_base.h", "CSalamanderRegistryAbstract")],
            {
                "ClearKey", "CreateKey", "OpenKey", "CloseKey", "DeleteKey",
                "GetValue", "SetValue", "DeleteValue", "GetSize",
            },
        ),
        (
            "connect",
            "CSalamatrixCompatConnect",
            "CSalamanderConnectAbstract",
            [(SHARED / "spl_base.h", "CSalamanderConnectAbstract")],
            {
                "AddViewer", "AddViewerWithLabel", "AddMenuItem", "AddSubmenuStart",
                "AddSubmenuEnd", "SetChangeDriveMenuItem", "SetPluginIcon",
                "SetPluginMenuAndToolbarIcon", "SetIconListForGUI",
            },
        ),
        (
            "directory",
            "CSalamatrixCompatDirectory",
            "CSalamanderDirectoryAbstract",
            [(SHARED / "spl_com.h", "CSalamanderDirectoryAbstract")],
            {
                "Clear", "SetValidData", "SetFlags", "AddFile", "AddDir",
                "GetFilesCount", "GetDirsCount", "GetFile", "GetDir",
                "GetSalDir", "SetApproximateCount",
            },
        ),
        (
            "debug",
            "CSalamatrixCompatDebug",
            "CSalamanderDebugAbstract",
            [(SHARED / "spl_base.h", "CSalamanderDebugAbstract")],
            {
                "TraceI", "TraceIW", "TraceE", "TraceEW", "TraceAttachThread",
                "TraceSetThreadName", "TraceSetThreadNameW", "CallWithCallStack",
                "Push", "Pop", "SetThreadNameInVC", "SetThreadNameInVCAndTrace",
                "TraceConnectToServer", "AddModuleWithPossibleMemoryLeaks",
            },
        ),
        (
            "entry",
            "CSalamatrixCompatEntry",
            "CSalamanderPluginEntryAbstract",
            [(SHARED / "spl_base.h", "CSalamanderPluginEntryAbstract")],
            {
                "GetVersion", "GetParentWindow", "GetSalamanderDebug",
                "SetBasicPluginData", "GetSalamanderGeneral", "GetLoadInformation",
                "LoadLanguageModule", "GetCurrentSalamanderLanguageID",
                "GetSalamanderGUI", "GetSalamanderSafeFile", "SetPluginHomePageURL",
                "AddFSName", "SetPluginSettingsImport",
            },
        ),
    ]

    generated_headers = []
    for key, impl, base, headers, skip in jobs:
        methods = collect_methods(headers)
        skip = set(skip) | implemented_methods(impl)
        header_name = f"salamatrix_compat_{key}.h"
        write_header(out_dir / header_name, impl, base, methods)
        write_stubs(out_dir / f"salamatrix_compat_{key}_stubs.cpp", impl, methods, skip)
        generated_headers.append(header_name)
        print(f"{key}: {len(methods)} methods, {len(skip)} implemented")

    (out_dir / "salamatrix_compat_generated.h").write_text(
        FILE_HEADER + "#pragma once\n" + "".join(f'#include "{name}"\n' for name in generated_headers),
        encoding="utf-8",
        newline="\n",
    )


if __name__ == "__main__":
    main()
