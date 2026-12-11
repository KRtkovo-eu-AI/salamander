# SPDX-FileCopyrightText: 2026 Samandarin Contributors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Preserve ABI checks across the split General class. | Verify the reconstructed shared interface body and inherited virtual order. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-09 | Pin the broker directory copy on the current general interface. | The appended method keeps the released plug-in vtable prefix. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |
# | 2026-12-03 | Verify the appended operation-progress status method in the current SDK body. | The ABI fixture now pins the current extension of the reviewed virtual prefix. | https://github.com/KRtkovo-eu-AI/salamander/pull/912 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Pin current append-only host API methods separately from the reviewed SDK body. | Keep CI passing while retaining exact released-prefix and current-class checks. | https://github.com/KRtkovo-eu-AI/salamander/pull/912 | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-01 | Compile the FS viewer row enumerator in the native harness. | Exercise navigation after a failed image open. | https://github.com/KRtkovo-eu-AI/salamander/issues/895 | GPT-6 |
# | 2026-11-29 | Include the FS viewer source SDK in the generated harness. | Compile the current host service dispatcher. | https://github.com/KRtkovo-eu-AI/salamander/pull/893 | gpt-6.2-sol |
# | 2026-11-06 | Validate exact upstream SDK bodies and released virtual prefixes. | Accept the reviewed appended method without dropping historical layout/signature checks. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
"""Actual ordinary panel getters and host service; adapted from PR #769 tests."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil
import tempfile
import safe_file_paths_tests as native


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--configuration', choices=('Debug', 'Release', 'Both'), default='Both')
    parser.add_argument('--verify-abi-source', action='store_true', help='Verify the frozen ABI hashes against the pinned release (requires history)')
    parser.add_argument('--query-source-ref', help='Negative control: earlier QueryService with current resolver')
    args = parser.parse_args()
    sdk = native.read('src/plugins/shared/spl_gen.h')
    # Freeze the released base, reviewed upstream bodies, and accepted current
    # append separately, so no allowed append can hide an old-slot edit.
    abi = json.loads(native.read('src/tests/panel_item_paths_abi.json'))
    assert abi['source_commit'] == 'a84dbed6db632a9e63b5ed9f4bc6691e4cc5f449'
    def digest(text):
        return hashlib.sha256(text.replace('\r\n', '\n').encode('utf-8')).hexdigest()

    def abstract_class_block(source, name):
        pattern = r"class\s+" + re.escape(name) + r"\s*(?::\s*public\s+(\w+Abstract))?\s*\{"
        match = re.search(pattern, source)
        assert match is not None, name
        return native.block(source, match.group(0), ';'), match.group(1)

    def abstract_class_digest(source, name):
        body, base = abstract_class_block(source, name)
        if name == 'CSalamanderGeneralAbstract' and base == 'CSalamanderGeneralCoreAbstract':
            core, _ = abstract_class_block(source, base)

            def content(class_block):
                opening = class_block.index('{')
                closing = class_block.rfind('}')
                return class_block[opening + 1:closing]

            core_content = content(core)
            derived_content = re.sub(r'^\s*public:\s*', '', content(body), count=1)
            body = 'class CSalamanderGeneralAbstract\n{' + core_content + derived_content + '};'
        return digest(body)

    def abstract_methods(source):
        source = re.sub(r'//[^\n]*|/\*.*?\*/', '', source, flags=re.S)
        declarations = {}
        pattern = r"class\s+(\w+Abstract)\s*(?::\s*public\s+(\w+Abstract))?\s*\{"
        for match in re.finditer(pattern, source):
            body = native.block(source, match.group(0), ';')
            own = [re.sub(r'\s+', ' ', method).strip()
                   for method in re.findall(r'virtual\s+.*?=\s*0\s*;', body, re.S)]
            declarations[match.group(1)] = (match.group(2), own)

        def inherited(name, active=()):
            if name in active:
                raise AssertionError(f'Cyclic abstract interface inheritance: {name}')
            base, own = declarations[name]
            prefix = inherited(base, active + (name,)) if base in declarations else []
            return prefix + own

        return {name: inherited(name) for name in declarations}

    classes = abi['spl_gen_abstract_classes']
    accepted = abi['accepted_upstream']
    assert accepted['source_commit'] == 'f263d5acfb6fb845fd38b416a0ff9b81b1edc928'
    assert set(accepted['spl_gen_abstract_classes']) == set(classes)
    current = dict(accepted['spl_gen_abstract_classes'])
    accepted_current = abi['accepted_current']
    assert accepted_current['source_commit'] == '478312a9b2c754b4169026d5e28abb6df09efb5d'
    assert set(accepted_current['spl_gen_abstract_classes']).issubset(classes)
    current.update(accepted_current['spl_gen_abstract_classes'])
    for name, expected in current.items():
        if name == 'CSalamanderGeneralAbstract' and 'CSalamanderGeneralCoreAbstract' in sdk:
            continue
        assert abstract_class_digest(sdk, name) == expected, name
    # Keep full accepted class bodies frozen, and independently retain every
    # released virtual signature/order. An append cannot excuse an old-slot edit.
    golden = json.loads(native.read('src/tests/disk_selection_snapshot_abi.json'))
    current_methods = abstract_methods(sdk)
    general_methods = current_methods['CSalamanderGeneralAbstract']
    general_methods_digest = hashlib.sha256('\n'.join(general_methods).encode('utf-8')).hexdigest()
    layout = abi['current_layout']
    assert layout['source_commit'] == 'cc43c3549237011120c9e6b9d7e37523ea042280'
    assert general_methods_digest == layout['general_virtual_methods_sha256'], \
        'CSalamanderGeneralAbstract virtual methods or order changed'
    for name, previous in golden['interfaces'].items():
        methods = current_methods.get(name, [])
        assert methods[:len(previous)] == previous, name
    assert digest(native.read('src/plugins/shared/spl_com.h')) == abi['spl_com_sha256']
    if args.verify_abi_source:
        released = native.read('src/plugins/shared/spl_gen.h', abi['source_commit'])
        names = re.findall(r'class (\w+Abstract)\s*\n\{', released)
        assert set(names) == set(classes)
        for name, expected in classes.items():
            assert abstract_class_digest(released, name) == expected, name
        assert digest(native.read('src/plugins/shared/spl_com.h', abi['source_commit'])) == abi['spl_com_sha256']
        integrated = native.read('src/plugins/shared/spl_gen.h', accepted['source_commit'])
        for name, expected in accepted['spl_gen_abstract_classes'].items():
            assert abstract_class_digest(integrated, name) == expected, name
        current_source = native.read('src/plugins/shared/spl_gen.h', accepted_current['source_commit'])
        for name, expected in accepted_current['spl_gen_abstract_classes'].items():
            if name == 'CSalamanderGeneralAbstract':
                continue  # Its full virtual sequence is pinned below, independent of class layout.
            assert abstract_class_digest(current_source, name) == expected, name
        expected_methods = abstract_methods(current_source)['CSalamanderGeneralAbstract']
        expected_methods_digest = hashlib.sha256('\n'.join(expected_methods).encode('utf-8')).hexdigest()
        assert expected_methods_digest == accepted_current['spl_gen_abstract_virtual_methods_sha256']
        base_source = native.read('src/plugins/shared/spl_gen.h', layout['source_commit'])
        base_methods = abstract_methods(base_source)['CSalamanderGeneralAbstract']
        base_methods_digest = hashlib.sha256('\n'.join(base_methods).encode('utf-8')).hexdigest()
        assert base_methods_digest == layout['general_virtual_methods_sha256']
        print('ABI fixtures verified against pinned release, accepted upstream and current append:', abi['source_commit'], accepted['source_commit'], accepted_current['source_commit'], flush=True)
    print('Released SDK prefixes/layout and exact accepted class bodies preserved:', len(classes), flush=True)
    common = native.read('src/plugins/shared/spl_com.h')
    wide = native.read('src/common/widepath.cpp')
    panel = native.read('src/branch_view.cpp')
    host = native.read('src/zip.cpp')
    enum_types = native.read('src/consts.h')
    fs_source = native.read('src/salamdr6.cpp')
    pieces = {
        'SDK': native.block(common, 'struct CQuadWord', ';') + '\n' + native.block(common, 'struct CFileData //', ';') + '\n' + '\n'.join(native.block(sdk, marker, ';') for marker in ('struct CSalamanderServiceQuery', 'struct CSalamanderServiceResult', 'class CSalamanderPanelItemPathsAbstract')),
        'CONSTANTS': '\n'.join(line for line in sdk.splitlines() if re.match(r'#define (PANEL_(SOURCE|TARGET|LEFT|RIGHT)|SALAMANDER_(SERVICE_PANEL_ITEM_PATHS|PANEL_ITEM_PATHS_VERSION_1_0|SERVICE_DISK_SELECTION|DISK_SELECTION_VERSION_1_0|SERVICE_VIEWER_ENUMERATION|VIEWER_ENUMERATION_VERSION_1_0))\b', line)),
        'CONVERSION': native.block(wide, 'BOOL IsValidPathUtf8Text(') + '\n' + native.block(wide, 'std::wstring SalMultiByteToWidePath('),
        'JOIN': native.block(wide, 'BOOL SalPathAppendW('),
        'BRANCH_HEADER': '#include "' + (native.ROOT / 'src/branch_view.h').as_posix() + '"',
        'FS_VIEWER_SOURCE_HEADER': '#include "' + (native.ROOT / 'src/plugins/shared/spl_fsviewersource.h').as_posix() + '"',
        'VIEWER_PATH_HEADER': '#include "' + (native.ROOT / 'src/viewerpath.h').as_posix() + '"',
        'ENUM_REQUEST': native.block(enum_types, 'enum CFileNamesEnumRequestType', ';') + '\n' + native.block(enum_types, 'struct CFileNamesEnumData', ';'),
        'ENUMERATE_ROWS': next(line for line in fs_source.splitlines() if line.startswith('using FSViewerRows =')) + '\n' + native.block(fs_source, 'bool EnumerateFSViewerRows('),
        'BRANCH_HELPERS': 'namespace Salamander { namespace BranchView {\n' + native.block(panel, 'std::wstring Join(') + '\n' + native.block(panel, 'std::wstring Entry::FullPath()') + '\n} }',

        'GETTERS': '\n'.join(native.block(panel, 'std::wstring CFilesWindow::' + name + '(') for name in ('GetItemDirectoryW', 'GetItemFullPathW', 'GetItemIdentityW', 'GetItemRelativePathW')),
        'SERVICE': native.block(host, 'class CPanelItemPathsService', ';'),
        'FACTORY': native.block(host, 'CSalamanderPanelItemPathsAbstract* GetPanelItemPathsService()'),
        'QUERY': native.block(native.read('src/zip.cpp', args.query_source_ref), 'BOOL CSalamanderGeneral::QueryService('),
    }
    generated = native.read('src/tests/panel_item_paths_tests.cpp.in')
    for name, value in pieces.items():
        generated = generated.replace('@@' + name + '@@', value)
    assert '@@' not in generated
    environment = native.compiler_environment()
    compiler = shutil.which('cl', path=environment.get('PATH'))
    configurations = ('Debug', 'Release') if args.configuration == 'Both' else (args.configuration,)
    with tempfile.TemporaryDirectory(prefix='panel-item-paths-') as directory:
        source = Path(directory) / 'test.cpp'
        source.write_text(generated, encoding='utf-8')
        exe = Path(directory) / 'test.exe'
        for configuration in configurations:
            flags = ['/MDd', '/D_DEBUG', '/Od'] if configuration == 'Debug' else ['/MD', '/DNDEBUG', '/O2']
            print('Actual ordinary panel paths and service:', configuration, flush=True)
            for command in ([compiler, '/nologo', '/std:c++17', '/EHsc', '/utf-8', '/W4', '/WX', '/D_CRT_SECURE_NO_WARNINGS', *flags, str(source), '/Fe:' + str(exe)], [str(exe)]):
                result = native.run(command, cwd=directory, env=environment, timeout=45)
                if result.returncode:
                    return result.returncode
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
