# SPDX-FileCopyrightText: 2026 Samandarin Contributors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Cover batch planning from a live protected listing. | Preserve source revalidation for unsupported and unprepared deletes. | | GPT-6.2 Sol |
# | 2026-12-10 | Check selected transfers against the protected destination identity. | Keep the capture and recheck when combining both controller paths. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
# | 2026-12-10 | Include the selected F5 batch in destination checks. | Require revalidation of the reviewed target before launching the batch. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
# | 2026-12-10 | Capture the protected target for folder copies too. | The listing identity is the destination parent, not only a file selection. | | Grok 4.7 |
# | 2026-11-10 | Check the disk-only gate for both protected transfers. | Match the current controller condition. | #731 | GPT-6.1 Sol |
# | 2026-11-10 | Check the protected source gate for Branch View. | Keep confirmed operations tied to the current disk targets. | #731 | GPT-6.1 Sol |
# | 2026-11-10 | Track the named native transfer dialog. | Preserve the target guards around shielded OK. | #731 | GPT-6 (Codex) |
# | 2026-11-10 | Check the protected source bypass only in permanent deletion. | Keep transfer target and source revalidation independent. | #731 | GPT-6 (Codex) |
"""Actual disk target snapshot with explicit tab-registry doubles; guard placement contracts."""
import argparse
from pathlib import Path
import shutil
import tempfile
from branch_panel_getters_tests import block, read, compiler_environment, run


def controller_contract():
    for unit in ('src/fileswn7.cpp', 'src/fileswn8.cpp'):
        assert '#include "fileactiondisktarget.h"' in read(unit), unit
    controller = block(read('src/fileswn8.cpp'), 'void CFilesWindow::FilesAction(')
    assert 'if (target != NULL && target->IsBranchView() &&' in controller
    assert '!CFilesActionDiskTarget::AllowsBranchTransfer(type, countSizeMode, copyToSelectedDirs, Is(ptDisk), target->Is(ptDisk))) return;' in controller
    assert controller.index('!CFilesActionDiskTarget::AllowsBranchTransfer(') < controller.index('diskTarget.Capture(')
    assert controller.index('diskTarget.Capture(MainWindow, target)') < controller.index('CheckPath(TRUE)')
    assert 'memcpy(path, diskTarget.DefaultPath.c_str(), diskTarget.DefaultPath.size() + 1);' in controller
    source = block(controller, 'const auto sourceAvailable =')
    assert 'CheckPath(TRUE) == ERROR_SUCCESS' in source
    delete_source = block(controller, 'const auto protectedDeleteSource =')
    assert 'type == atDelete && permanent && Is(ptDisk) && ProtectedListing' in delete_source
    assert 'allowProtectedDelete && protectedDeleteSource()' in source
    assert 'if (!sourceAvailable(true) || !validateDiskTarget())' in controller
    recycle_gate = block(controller, 'if (recycleAll && Is(ptDisk) && !IsBranchView())')
    assert 'OperationIsInRecycleBin(shellPath)' in recycle_gate
    assert 'IDS_RECYCLE_ALREADY_IN_BIN' in recycle_gate
    assert controller.index('IDS_RECYCLE_ALREADY_IN_BIN') < controller.index('if (!sourceAvailable(true)')
    batch = controller[controller.index('const bool planListedDeleteBatch'):controller.index('std::unique_ptr<Uac::PreparedLeaf> preparedDelete')]
    assert 'permanentDelete && count > 1 && protectedDeleteSource()' in batch
    assert 'Uac::CanOfferElevation()' in batch
    plan = block(controller, 'const auto canPlanProtectedDelete =')
    assert 'preparedDelete != nullptr || (planListedDeleteBatch && protectedDeleteSource())' in plan
    assert 'protectedDeleteSource() && !canPlanProtectedDelete() && CheckPath(TRUE)' in controller
    assert 'sourceAvailable(canPlanProtectedDelete() || IsBranchView()) && validateDiskTarget()' in controller
    assert 'BOOL res2 = validateDiskTarget();' in controller
    assert 'if (!validateDiskTarget() ||\n                                !BuildScriptMain(' in controller
    assert 'else if (res2)\n                    {\n                        res2 = BuildScriptMain(' in controller
    dialog = controller.index('CCopyMoveMoreDialog dialog(')
    parser = controller.index('const bool parsedProtectedDefault =')
    assert controller[dialog:parser].count('if (!validateDiskTarget())') >= 2
    assert 'target->ProtectedListing->IsOpen() && target->ProtectedListing->Contains(targetRoot)' in controller[:dialog]
    assert 'target->ProtectedListing->CaptureTransferTarget(targetRoot, captured) == ERROR_SUCCESS' in controller[:dialog]
    assert 'captured.directory == targetRoot' in controller[:dialog]
    assert 'ProtectedListing->PrepareTransferSource(treeSource, f->Attr,' in controller[:dialog]
    assert 'Uac::Operation::CopyDirectoryEntry, *listedTreeSource)' in controller[:dialog]
    capture = controller[controller.index('if (((localTransfer && filesOnly) || copyTree || preview.selectedTrees)'):dialog]
    assert 'target->ProtectedListing &&' in capture
    assert 'preview.listedTarget = &*listedTransferTarget;' in capture
    parsed = controller.index('if ((IsBranchView() || protectedTransferSource) && pathType != PATH_TYPE_WINDOWS)')
    assert 'if (!validateDiskTarget())' in controller[parser:parsed]
    late = controller.index('if (!validateDiskTarget()) cancel = TRUE;')
    assert controller.index('BOOL occupiedSpTooBig') < late < controller.index('!StartProgressDialog(')
    classify = controller.index('const bool useDefaultDiskTarget =')
    normalize = controller.index('if (!IsPluginFSPath(path)')
    recheck = controller[classify:normalize]
    for required in ('(useDefaultDiskTarget || listedEditedTarget) && shieldedTransferTarget',
                     'diskTarget.IsCurrent(MainWindow)', 'target->ProtectedListing->IsOpen()',
                     'target->ProtectedListing->Contains(reviewedRoot)',
                     'target->ProtectedListing->CaptureTransferTarget(reviewedRoot, current) == ERROR_SUCCESS',
                     'current.directory == listedTransferTarget->directory',
                     'current.volume == listedTransferTarget->volume',
                     'current.relative == listedTransferTarget->relative',
                     'current.identity.serial == listedTransferTarget->identity.serial',
                     'std::memcmp(current.identity.id, listedTransferTarget->identity.id',
                     'shieldedTransferTarget->serial == current.identity.serial',
                     'std::memcmp(shieldedTransferTarget->id, current.identity.id',
                     'if ((copyTree || preview.selectedTrees) && (useDefaultDiskTarget || listedEditedTarget))',
                     'shieldedTransferTarget.reset()',
                     'listedTransferTarget.reset()'):
        assert required in recheck, required
    invalidated = recheck.index('if (!unchanged)')
    abort = recheck.index('if (!copyTreeBatch.roots.empty())', invalidated)
    assert 'res = IDCANCEL;' in recheck[abort:recheck.index('shieldedTransferTarget.reset()', abort)]
    preflight = controller.index('!diskTarget.MatchesParsedDefault(')
    split = controller.index('if (SalSplitWindowsPath(')
    packed = controller.index('!diskTarget.MatchesSplitDefault(')
    assert dialog < classify < normalize < parser < preflight < split < packed
    assert 'diskTarget.ParseProtectedDefault(' in controller[parser:preflight]
    assert 'listedTransferTarget.has_value()' in controller[parser:preflight]
    assert 'parsedProtectedDefault || ParsePath(' in controller[parser:preflight]
    assert 'useDefaultDiskTarget &&' in controller[preflight-80:preflight]
    assert 'useDefaultDiskTarget &&' in controller[packed-80:packed]
    assert 'if (!validateDiskTarget())' in controller[split:packed]
    assert '#define PATH_TYPE_WINDOWS 1 ' in read('src/plugins/shared/spl_gen.h')
    print('Disk target controller placement: PASS (only disk Copy/Move Branch admission)', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--configuration', choices=('Debug','Release','Both'), default='Both')
    args = parser.parse_args()
    controller_contract()
    wide = read('src/common/widepath.cpp')
    helpers = '\n'.join(block(wide, marker) for marker in (
        'BOOL IsValidPathUtf8Text(', 'std::wstring SalMultiByteToWidePath(',
        'std::string SalWideToMultiBytePath('))
    generated = read('src/tests/disk_target_identity_tests.cpp.in')
    generated = generated.replace('@@ACTION@@', block(read('src/fileswnd.h'), 'enum CActionType')+';')
    generated = generated.replace('@@WIDE@@', helpers).replace('@@SNAPSHOT@@',
        block(read('src/fileactiondisktarget.h'), 'struct CFilesActionDiskTarget')+';')
    assert '@@' not in generated
    env = compiler_environment()
    compiler = shutil.which('cl', path=env.get('PATH'))
    with tempfile.TemporaryDirectory(prefix='disk-target-identity-') as temp:
        directory = Path(temp)
        source = directory/'test.cpp'
        source.write_text(generated, encoding='utf8')
        executable = directory/'test.exe'
        for config, flags in [('Debug',['/MDd','/D_DEBUG','/Od']),('Release',['/MD','/DNDEBUG','/O2'])]:
            if args.configuration not in ('Both',config): continue
            print('Actual disk target identity:', config, flush=True)
            for command in ([compiler,'/nologo','/std:c++17','/EHsc','/utf-8','/J','/W4','/WX',
                             *flags,str(source),'/Fe:'+str(executable)], [str(executable)]):
                result = run(command, cwd=directory, env=env, timeout=40)
                if result.returncode: return result.returncode
    return 0


if __name__ == '__main__': raise SystemExit(main())
