#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Generate Sally overlay plugin projects from the Samandarin plugin projects. | Keep one source tree while producing SDK 109 .dll plugins. | | Grok 4.7 |

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROJECTS = [
    ROOT / "src/plugins/salamatrix/vcxproj/salamatrix.vcxproj",
    ROOT / "src/plugins/javascriptruntime/vcxproj/javascriptruntime.vcxproj",
    ROOT / "src/plugins/pythonruntime/vcxproj/pythonruntime.vcxproj",
    ROOT / "src/plugins/powershellruntime/vcxproj/powershellruntime.vcxproj",
    ROOT / "src/plugins/phpruntime/vcxproj/phpruntime.vcxproj",
    ROOT / "src/plugins/luaruntime/vcxproj/luaruntime.vcxproj",
    ROOT / "src/plugins/salamatrixai/vcxproj/salamatrixai.vcxproj",
    ROOT / "src/plugins/salamatrixailocalllama/vcxproj/local_llama.vcxproj",
]


def sally_path(source: Path) -> Path:
    return source.with_name(source.stem + "_sally.vcxproj")


GUIDS = {
    "salamatrix.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A11}",
    "javascriptruntime.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A12}",
    "pythonruntime.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A13}",
    "powershellruntime.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A14}",
    "phpruntime.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A15}",
    "luaruntime.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A16}",
    "salamatrixai.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A17}",
    "local_llama.vcxproj": "{A1C0E8B1-4D27-4F91-9B6A-2E7C5D8F0A18}",
}


def transform(text: str, source: Path) -> str:
    import re

    sally_import = '<Import Project="..\\..\\shared\\vcxproj\\plugin_sally.props" />'

    def add_sally_props(match: re.Match[str]) -> str:
        block = match.group(0)
        if "plugin_sally.props" in block:
            return block
        return block.replace("</ImportGroup>", "    " + sally_import + "\n  </ImportGroup>")

    text = re.sub(
        r"<ImportGroup\b[^>]*Label=\"PropertySheets\"[^>]*>.*?</ImportGroup>",
        add_sally_props,
        text,
        flags=re.DOTALL,
    )
    guid = GUIDS.get(source.name)
    if guid is not None:
        text = re.sub(r"<ProjectGuid>\{[^}]+\}</ProjectGuid>", "<ProjectGuid>" + guid + "</ProjectGuid>", text, count=1)
    project_name = {
        "salamatrix.vcxproj": "salamatrix",
        "javascriptruntime.vcxproj": "javascriptruntime",
        "pythonruntime.vcxproj": "pythonruntime",
        "powershellruntime.vcxproj": "powershellruntime",
        "phpruntime.vcxproj": "phpruntime",
        "luaruntime.vcxproj": "luaruntime",
        "salamatrixai.vcxproj": "salamatrixai",
        "local_llama.vcxproj": "salamatrixailocalllama",
    }.get(source.name)
    if project_name is not None:
        if "<ProjectName>" in text:
            text = re.sub(r"<ProjectName>[^<]+</ProjectName>", "<ProjectName>" + project_name + "</ProjectName>", text, count=1)
        else:
            text = text.replace(
                "<RootNamespace>",
                "<ProjectName>" + project_name + "</ProjectName><RootNamespace>",
                1,
            )
    if "plugin_sally.targets" not in text:
        text = text.replace(
            '<Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />',
            '<Import Project="..\\..\\shared\\vcxproj\\plugin_sally.targets" />\n  <Import Project="$(VCTargetsPath)\\Microsoft.Cpp.targets" />',
        )
    if source.name == "salamatrix.vcxproj" and "salamatrix_sally_services.cpp" not in text:
        text = text.replace(
            "<ClCompile Include=\"..\\salamatrix.cpp\" />",
            "<ClCompile Include=\"..\\salamatrix.cpp\" />\n    <ClCompile Include=\"..\\..\\salamatrix-host\\salamatrix_sally_services.cpp\">\n      <PrecompiledHeader>NotUsing</PrecompiledHeader>\n    </ClCompile>",
        )
    header = (
        "<!--\n"
        "| Date | Summary | Reason | Ticket | Model |\n"
        "| 2026-12-24 | Build this plugin as a Sally SDK 109 DLL. | Stock Sally cannot load Samandarin .spl plugins. | | Grok 4.7 |\n"
        "-->\n"
    )
    if "Build this plugin as a Sally SDK 109 DLL." not in text:
        if text.startswith("<?xml"):
            newline = text.find("\n")
            text = text[: newline + 1] + header + text[newline + 1 :]
        else:
            text = header + text
    return text


def main() -> None:
    for source in PROJECTS:
        dest = sally_path(source)
        dest.write_text(transform(source.read_text(encoding="utf-8"), source), encoding="utf-8")
        print(dest.relative_to(ROOT))


if __name__ == "__main__":
    main()
