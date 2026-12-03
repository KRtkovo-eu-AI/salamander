# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Guard the Same Files folder dialog and two-folder compare. | A prompt row opened Explorer, and the other panel was reported as not a disk folder. | | Grok 4.7 |
"""Same Files asks for folders in a Salamatrix dialog and compares two trees."""
import json
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXTENSION = ROOT / "src" / "extensions" / "same-files"
LOCALES = EXTENSION / "locales"
STRINGS = (
    "folderHint", "firstFolder", "secondFolder", "browse",
    "ok", "cancel", "needFolder", "sameFolder",
)


def fail(message):
    print("FAIL:", message)
    raise SystemExit(1)


def require(text, pattern, message):
    if pattern not in text:
        fail(message)


def main():
    manifest = json.loads((EXTENSION / "extension.json").read_text(encoding="utf-8"))
    capabilities = manifest["capabilities"]
    if "panels.read" not in capabilities:
        fail("Same Files cannot read the other panel without panels.read")
    actions = manifest["fileSystems"][0]["actions"]
    show = next(item for item in actions if item.get("id") == "showLocation")
    if show.get("default") is not True or show.get("refresh") is not True:
        fail("double-click must refresh after the folder dialog replaces Explorer")
    scan = next(item for item in actions if item.get("id") == "scanFolder")
    if scan.get("panelMenu") is not True or scan.get("handler") != "scanFolder":
        fail("Choose folders must stay on the panel menu")

    main_script = (EXTENSION / "main.ps1").read_text(encoding="utf-8")
    require(main_script, "folderpicker", "the folder dialog must use the Salamatrix folder picker")
    require(main_script, "function Get-OtherDiskFolder", "Scan other panel must resolve a disk folder")
    require(main_script, "StartsWith('note~')", "the prompt row must not open Explorer")
    require(main_script, "function Read-SearchFolders", "one dialog collects one or two folders")
    if "System.Windows.Forms" in main_script or "PickFolder(" in main_script:
        fail("Same Files must use the Salamatrix dialog instead of a private or single-folder picker")

    scan_script = (EXTENSION / "scan.ps1").read_text(encoding="utf-8")
    require(scan_script, "$secondSizes", "two folders are compared separately from one folder")
    require(scan_script, "secondHashes", "a compare keeps only content that exists in both folders")

    for locale in sorted(LOCALES.glob("*.json")):
        document = json.loads(locale.read_text(encoding="utf-8-sig"))
        strings = document["strings"]
        missing = [name for name in STRINGS if not strings.get(name)]
        if missing:
            fail(f"{locale.name} is missing {', '.join(missing)}")
        title = document["fileSystems"]["duplicates"]["actions"]["scanFolder"]
        if title.endswith("...") is False or not title.strip():
            fail(f"{locale.name} has no folder action title")

    with tempfile.TemporaryDirectory(prefix="same-files-") as temp:
        folder = Path(temp)
        left = folder / "left"
        right = folder / "right"
        data = folder / "data"
        left.mkdir()
        right.mkdir()
        data.mkdir()
        (left / "same.txt").write_bytes(b"hello")
        (left / "pair.txt").write_bytes(b"hello")
        (left / "only-left.txt").write_bytes(b"aaa")
        (right / "same-right.txt").write_bytes(b"hello")
        (right / "only-right.txt").write_bytes(b"bbb")
        run_scan(data, [str(left)])
        single = read_groups(data)
        if len(single) != 1 or set(names(single[0])) != {"same.txt", "pair.txt"}:
            fail(f"one folder should list only its own duplicate, got {single}")
        run_scan(data, [str(left), str(right)])
        compared = read_groups(data)
        if len(compared) != 1 or set(names(compared[0])) != {"same.txt", "pair.txt", "same-right.txt"}:
            fail(f"two folders should list the shared content, got {compared}")
    print("PASS: Same Files folder dialog and compare")
    return 0


def names(group):
    return [Path(path).name for path in group["paths"]]


def read_groups(data):
    document = json.loads((data / "groups.json").read_text(encoding="utf-8-sig"))
    return document["groups"]


def run_scan(data, roots):
    request = {"root": roots[0], "roots": roots}
    (data / "request.json").write_text(json.dumps(request), encoding="utf-8")
    cancel = data / "cancel.flag"
    if cancel.exists():
        cancel.unlink()
    completed = subprocess.run(
        ["powershell.exe", "-NoProfile", "-File", str(EXTENSION / "scan.ps1"),
         "-DataDir", str(data)],
        cwd=str(EXTENSION),
        timeout=60,
        check=False,
        capture_output=True,
        text=True,
    )
    if completed.returncode != 0:
        fail(completed.stdout + completed.stderr)


if __name__ == "__main__":
    raise SystemExit(main())
