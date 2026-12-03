# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Compile and run the DiskMap region allocator regression. | Keep large volume scans from writing past the old 256-block array. The header uses C++20. | | Grok 4.7 |
"""Compile the DiskMap region allocator and allocate past its old fixed ceiling."""
import argparse
from pathlib import Path
import shutil
import tempfile
from safe_file_paths_tests import ROOT, compiler_environment, run


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--configuration", choices=("Debug", "Release", "Both"), default="Both")
    args = parser.parse_args()
    env = compiler_environment()
    compiler = shutil.which("cl", path=env.get("PATH"))
    if not compiler:
        print("FAIL: cl.exe was not found")
        return 1
    source = ROOT / "src/tests/diskmap_region_allocator_tests.cpp"
    with tempfile.TemporaryDirectory(prefix="diskmap-region-") as temp:
        folder = Path(temp)
        modes = ("Debug", "Release") if args.configuration == "Both" else (args.configuration,)
        for mode in modes:
            flags = ["/MTd", "/Od", "/D_DEBUG"] if mode == "Debug" else ["/MT", "/O2", "/DNDEBUG"]
            exe = folder / (mode + ".exe")
            print("DiskMap region allocator:", mode, flush=True)
            compile_result = run([compiler, "/nologo", "/std:c++20", "/EHsc", "/utf-8", "/W4", "/WX", *flags,
                                  str(source), "/Fe:" + str(exe)], cwd=folder, env=env, timeout=45)
            if compile_result.returncode:
                return compile_result.returncode
            result = run([str(exe)], cwd=folder, env=env, timeout=20)
            if result.returncode:
                return result.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
