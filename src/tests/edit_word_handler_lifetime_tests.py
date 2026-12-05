# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-05 | Link the common-controls edit subclass. | Compile the Unicode teardown handler in the native fixture. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
# | 2026-12-05 | Test destruction during word key handling. | Detect writes after the edit subclass has been released. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
"""Exercise the word key handler with an edit destroyed by a synchronous message."""
import argparse
from pathlib import Path
import shutil
import tempfile

from safe_file_paths_tests import ROOT, compiler_environment, read, run


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--configuration", choices=("Debug", "Release", "Both"), default="Both")
    parser.add_argument("--source-ref", help="use edit code from an earlier git revision")
    args = parser.parse_args()

    production = read("src/editwnd.cpp", args.source_ref)
    start = production.index("static int EditWordAnsiToWide(")
    end = production.index('// returns TRUE if this is the "cd *" command', start)
    handler = production[start:end]
    allocation = "HeapAlloc(GetProcessHeap(), 0, sizeof(EditWordSubclass))"
    release = "HeapFree(GetProcessHeap(), 0, subclass)"
    if allocation not in handler or release not in handler:
        raise AssertionError("cannot instrument the edit subclass allocation")
    # Keep the freed page inaccessible so an invalid write reliably fails.
    handler = handler.replace(allocation, "AllocateGuardedSubclass(sizeof(EditWordSubclass))")
    handler = handler.replace(release, "ReleaseGuardedSubclass(subclass)")
    fixture = read("src/tests/edit_word_handler_lifetime_tests.cpp.in")
    fixture = fixture.replace("@@EDIT_HANDLER@@", handler)

    env = compiler_environment()
    compiler = shutil.which("cl", path=env.get("PATH"))
    configurations = ("Debug", "Release") if args.configuration == "Both" else (args.configuration,)
    with tempfile.TemporaryDirectory(prefix="edit-handler-lifetime-") as temp:
        directory = Path(temp)
        source = directory / "test.cpp"
        source.write_text(fixture, encoding="utf-8")
        (directory / "edit_word_break.h").write_text(read("src/edit_word_break.h", args.source_ref), encoding="utf-8")
        exe = directory / "test.exe"
        for configuration in configurations:
            flags = ["/MDd", "/D_DEBUG", "/Od"] if configuration == "Debug" else ["/MD", "/DNDEBUG", "/O2"]
            print("Edit word handler lifetime:", configuration, flush=True)
            result = run([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX",
                          *flags, str(source), "/Fe:" + str(exe), "user32.lib", "comctl32.lib"],
                         cwd=directory, env=env, timeout=35)
            if result.returncode:
                return result.returncode
            result = run([str(exe)], cwd=directory, env=env, timeout=10)
            if result.returncode:
                print(f"Native test exited with {result.returncode:#x}", flush=True)
                return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
