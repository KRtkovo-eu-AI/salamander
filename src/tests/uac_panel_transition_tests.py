# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Exercise the protected Explorer attribute probe. | Verify the fallback using simulated directory metadata. | | GPT-6.2 Sol |
# | 2026-12-11 | Extract the protected Explorer choices for native tests. | Verify folder selection with injected permissions and UI. | | GPT-6.2 Sol |
# | 2026-12-11 | Check the protected panel's Shift+F3 route. | Forward the folder to the normal Windows Explorer process without a broker launch. | | GPT-6.2 Sol |
# | 2026-11-15 | Test administrator listing denial text. | Differentiate actual denials, cancellation and broken sessions. | #731 | GPT-6 |
# | 2026-11-11 | Exercise the protected panel transition controller. | Preserve old sessions on denial while committing only verified new listings. | #731 | GPT-6.1 Terra |
"""Compile the production panel transition with simulated filesystem and consent seams."""
import argparse
import shutil
import tempfile
from pathlib import Path
from branch_panel_getters_tests import block, compiler_environment, read, run


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--configuration', choices=('Debug', 'Release', 'Both'), default='Both')
    args = parser.parse_args()
    folders = read('src/fileswn1.cpp')
    open_active = block(folders, 'void CFilesWindow::OpenActiveFolder(')
    open_explorer = block(folders, 'static DWORD OpenFolderInExplorer(')
    prepare_explorer = block(folders, 'static DWORD PrepareExplorerFolder(')
    assert 'CheckPath(FALSE)' in open_active
    assert 'pathError == ERROR_ACCESS_DENIED' in open_active
    assert 'ProtectedListing->IsOpen()' in open_active and 'ProtectedListing->Contains(' in open_active
    assert open_active.index('ERROR_USER_TERMINATED') < open_active.index('OpenProtectedFolderInExplorer(')
    assert open_active.index('OpenProtectedFolderInExplorer(') < open_active.index('OpenFolderAndFocusItem(')
    assert 'GetPluginFS()->OpenActiveFolder(' in open_active
    assert 'GetSystemWindowsDirectoryW(' in open_explorer and 'L"explorer.exe"' in open_explorer
    assert 'execute.lpParameters = arguments.c_str();' in open_explorer
    assert 'ShellExecuteExW(&execute)' in open_explorer and 'execute.lpVerb' not in open_explorer
    probe_explorer = block(folders, 'static DWORD ProbeExplorerFolder(')
    assert 'FILE_LIST_DIRECTORY | FILE_READ_ATTRIBUTES' in probe_explorer
    assert 'FILE_ATTRIBUTE_DIRECTORY' in probe_explorer
    code = read('src/fileswn2.cpp')
    close = block(code, 'void CFilesWindow::CloseCurrentPath(')
    assert 'if (!cancel && !KeepProtectedListing)' in close
    assert 'if (!cancel && (!newPathIsTheSame || !isRefresh)) LeaveBranchView();' in close
    archive = close[close.index('if (Is(ptZIPArchive))'):]
    assert archive.index('if (!cancel)') < archive.index('ProtectedZipSession.reset();')
    scope = code[code.index('BOOL CFilesWindow::ChangePathToDisk('):]
    listing = scope[scope.index('        bool protectedPath = false;'):scope.index('        if (protectedPath)\n        {\n            err =')]
    commit = scope[scope.index('                KeepProtectedListing = protectedPath'):scope.index('                if (samePath)', scope.index('                KeepProtectedListing = protectedPath'))]
    generated = read('src/tests/uac_panel_transition_tests.cpp.in').replace('@@LISTING@@', listing).replace('@@COMMIT@@', commit)
    generated = generated.replace('@@ERROR_HELPER@@', block(code, 'static void ShowProtectedListingError('))
    widepath = read('src/common/widepath.cpp')
    wide_helpers = '\n\n'.join(block(widepath, marker) for marker in (
        'BOOL SalIsExtendedLengthPathW(', 'std::wstring SalPathRemoveExtendedPrefixW('))
    generated = generated.replace('@@EXPLORER_WIDE@@', wide_helpers)
    generated = generated.replace('@@EXPLORER_PREPARE@@', prepare_explorer)
    generated = generated.replace('@@EXPLORER_PARENT@@', block(folders, 'static std::wstring FindReadableExplorerParent('))
    generated = generated.replace('@@EXPLORER_ATTRIBUTES@@', block(folders, 'static DWORD ProbeExplorerFolderAttributes('))
    generated = generated.replace('@@EXPLORER_CHOICE@@', block(folders, 'static DWORD OpenProtectedFolderInExplorer('))
    if '@@' in generated:
        raise AssertionError('unexpanded fixture')
    env = compiler_environment()
    compiler = shutil.which('cl', path=env.get('PATH'))
    with tempfile.TemporaryDirectory(prefix='uac-panel-transition-') as temp:
        folder = Path(temp)
        source = folder / 'test.cpp'
        source.write_text(generated, encoding='utf-8')
        executable = folder / 'test.exe'
        for config in (('Debug', 'Release') if args.configuration == 'Both' else (args.configuration,)):
            flags = ['/MDd', '/D_DEBUG', '/Od'] if config == 'Debug' else ['/MD', '/DNDEBUG', '/O2']
            print('Protected panel transition:', config, flush=True)
            for command in ([compiler, '/nologo', '/std:c++17', '/EHsc', '/utf-8', '/W4', '/WX',
                             *flags, str(source), '/Fe:' + str(executable)], [str(executable)]):
                if run(command, cwd=folder, env=env, timeout=35).returncode:
                    return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
