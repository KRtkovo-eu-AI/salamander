# SPDX-FileCopyrightText: 2026 Samandarin Contributors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-05 | Exercise the production F7 edit subclass chain. | Verify keyboard selection and final cleanup on confirmation and cancellation. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
# | 2026-11-29 | Compile calendar and panel expansion helpers and target numbering. | Exercise all grouped F7 choices without opening a modal dialog. | | GPT-6.2-sol |
# | 2026-11-29 | Test the F7 preview text with the production evaluator. | Cover rendering valid, incomplete and invalid templates. | | GPT-6.2-sol |
# | 2026-11-29 | Exercise F7 edit-menu commands in the native fixture. | Verify variable coverage and caret or selection insertion. | | GPT-6.2-sol |
# | 2026-11-29 | Compile the production F7 template evaluator in the native fixture. | Verify variable values and malformed templates. | | GPT-6.2-sol |
# | 2026-11-07 | Compile the F7 command with its real Windows wrappers. | Verify or preserve the F7 local creation contract. | | GPT-6.1 Sol (Codex) |
"""Exercise the actual F7 command and host/SDK create-directory wrappers."""
import argparse
from pathlib import Path
import re
import shutil
import tempfile
from safe_file_paths_tests import block, compiler_environment, read, run


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--configuration", choices=("Debug", "Release", "Both"), default="Both")
    parser.add_argument("--edit-source-ref", help="use the word handler from an earlier Git revision")
    args = parser.parse_args()
    host = block(read("src/worker.cpp"), "BOOL SalCreateDirectoryEx(const char* name, DWORD* err)")
    sdk = block(read("src/zip.cpp"), "BOOL CSalamanderGeneral::SalCreateDirectoryEx(")
    generated = read("src/tests/create_directory_wrapper_tests.cpp.in")
    generated = generated.replace("@@WORKER_PATH_HEADER@@", (Path(__file__).resolve().parents[1] / "workerpath.h").as_posix())
    generated = generated.replace("@@HOST_WRAPPER@@", host).replace("@@SDK_WRAPPER@@", sdk)
    panel = read("src/fileswn5.cpp")
    dialog = read("src/dialogs3.cpp")
    dialog_helpers = read("src/salamdr3.cpp")
    edit = read("src/editwnd.cpp", args.edit_source_ref)
    word_start = edit.index("static int EditWordAnsiToWide(")
    word_end = edit.index('// returns TRUE if this is the "cd *" command', word_start)
    menu_code = "\n".join((
        block(dialog, "struct MkdirVariableItem", ";"),
        block(dialog, "constexpr MkdirVariableItem MkdirVariables[]", ";"),
        block(dialog, "std::wstring GetMkdirPreviewText("),
        block(dialog, "bool InsertMkdirVariable("),
        block(dialog, "enum MkdirEditCommand", ";"),
        block(dialog, "bool ShowMkdirEditMenu("),
        "#define RemoveWindowSubclass RecordMkdirSubclassRemoval",
        block(dialog, "LRESULT CALLBACK MkdirEditSubclass("),
        "#undef RemoveWindowSubclass",
    ))
    resource_ids = sorted(set(re.findall(r"\bIDS_\w+", menu_code)) -
                          {"IDS_TOOLONGPATH", "IDS_MKDIR_TEMPLATE_SYNTAX"})
    wide = read("src/common/widepath.cpp")
    pieces = {
        "WORD_HANDLER": edit[word_start:word_end],
        "DIALOG_KEYS": "\n".join((
            re.search(r"(?m)^#define WM_USER_KEYDOWN [^\n]+", read("src/plugins/shared/spl_gui.h")).group(),
            "#define stricmp _stricmp",
            block(dialog_helpers, "DWORD OnKeyDownHandleSelectAll("),
            "#undef stricmp",
            block(dialog_helpers, "struct KeyForwarderState", ";"),
            block(dialog_helpers, "static LRESULT CALLBACK KeyForwarderSubclassProc("),
            block(dialog_helpers, "BOOL CreateKeyForwarder("),
        )),
        "WIDE_WRAPPER": "\n".join((
            block(wide, "BOOL SalIsExtendedLengthPathW("),
            block(wide, "std::wstring SalPathAddExtendedPrefixW("),
            block(read("src/salamdr3.cpp"), "BOOL SalCreateDirectoryExW("),
        )),
        "F7_COMMAND": "\n".join((
            block(panel, "BOOL FileNameInvalidForManualCreate("),
            block(panel, "struct LocalDirectoryCreateResult", ";"),
            block(panel, "static LocalDirectoryCreateResult CreateLocalDirectoryLeaf("),
        )),
        "F7_TEMPLATE": "\n".join((
            re.search(r"(?m)^#define SAL_MAX_PATH[ \t]+[0-9]+", read("src/consts.h")).group(),
            block(wide, "std::string SalWideToMultiBytePath("),
            block(wide, "std::wstring SalMultiByteToWidePath("),
            block(wide, "BOOL SalPathAppendW("),
            "#pragma warning(push)\n#pragma warning(disable: 4100)",
            block(wide, "BOOL SalGetFullNameW("),
            "#pragma warning(pop)",
            block(panel, "BOOL MakeValidFileName("),
            block(read("src/salamdr5.cpp"), "void SlashesToBackslashesAndRemoveDups("),
            block(dialog, "bool ShiftMkdirDate("),
            block(dialog, "void FormatMkdirDate("),
            block(dialog, "int ReadMkdirVariable("),
            block(dialog, "int ResolveMkdirSequence("),
            block(dialog, "int CMkdirDialog::ExpandTemplate("),
        )),
        "F7_CONTEXT": block(read("src/dialogs.h"), "struct MkdirTemplateContext", ";"),
        "F7_MENU": "enum { " + ", ".join(resource_ids) + " };\n"
        + re.search(r"(?m)^const UINT WM_USER_UPDATEMKDIRPREVIEW = .+;", dialog).group() + "\n" + menu_code,
    }
    for name, source in pieces.items():
        generated = generated.replace("@@" + name + "@@", source)
    if "@@" in generated:
        raise AssertionError("unexpanded production fixture")
    env = compiler_environment()
    compiler = shutil.which("cl", path=env.get("PATH"))
    configurations = ("Debug", "Release") if args.configuration == "Both" else (args.configuration,)
    with tempfile.TemporaryDirectory(prefix="create-directory-wrapper-") as temp:
        directory = Path(temp)
        source = directory / "test.cpp"
        source.write_text(generated, encoding="utf-8")
        (directory / "edit_word_break.h").write_text(
            read("src/edit_word_break.h", args.edit_source_ref), encoding="utf-8")
        exe = directory / "test.exe"
        for configuration in configurations:
            flags = ["/MDd", "/D_DEBUG", "/Od"] if configuration == "Debug" else ["/MD", "/DNDEBUG", "/O2"]
            print("Actual F7, host and SDK create-directory commands:", configuration, flush=True)
            for command in ([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX",
                             *flags, str(source), "/Fe:" + str(exe), "advapi32.lib", "user32.lib", "comctl32.lib"], [str(exe)]):
                result = run(command, cwd=directory, env=env, timeout=35)
                if result.returncode:
                    return result.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
