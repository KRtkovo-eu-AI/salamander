# SPDX-License-Identifier: GPL-2.0-or-later
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Remove the Windows recycle helper from the isolated worker fixture. | The fixture verifies routing with a temporary local destination. | https://github.com/KRtkovo-eu-AI/salamander/issues/988 | GPT-6.2 Sol |
# | 2026-11-11 | Compile the shared Hidden/System confirmation with the delete worker. | Retain the actual ordinary confirmation behavior after helper extraction. | #731 | GPT-6.1 Sol |
# | 2026-11-10 | Compile the production directory delete worker with the fixture. | Use the actual worker for long Unicode directory removal. | #731 | GPT-6.1 Sol |
# | 2026-11-09 | Supply lock-recovery dependencies to the isolated worker fixture. | Compile and exercise the updated delete-worker dialog contract. | https://github.com/KRtkovo-eu-AI/salamander/pull/842 | GPT-6 (Codex) |
"""Actual delete worker over an owned temporary tree; UI and progress are facades."""
from pathlib import Path
import argparse, shutil, tempfile
from branch_panel_getters_tests import block, read, compiler_environment, run, ROOT

def main():
    p=argparse.ArgumentParser();p.add_argument('--configuration',choices=('Debug','Release','Both'),default='Both');args=p.parse_args()
    worker=read('src/worker.cpp');validation=read('src/salamdr5.cpp')
    code=read('src/tests/branch_delete_worker_tests.cpp.in')
    pieces={'DELETE':block(worker,'BOOL DoDeleteFile('),'DELETE_DIR':block(worker,'BOOL DoDeleteDir('),'INVALID':block(validation,'BOOL FileNameIsInvalid('),'LOCK_ERROR':block(worker,'static BOOL IsLockRecoveryError('),'WORKER_HEADER':str(ROOT/'src/workerpath.h').replace(chr(92),'/'),'FILELOCK_HEADER':str(ROOT/'src/filelock.h').replace(chr(92),'/')}
    pieces['DELETE_CONFIRM'] = block(worker, 'enum class FileDeleteDecision', ';') + '\n' + block(worker, 'static FileDeleteDecision ConfirmDeleteFileAttributes(')
    for k,v in pieces.items():code=code.replace('@@'+k+'@@',v)
    assert '@@' not in code
    env=compiler_environment();compiler=shutil.which('cl',path=env.get('PATH'))
    with tempfile.TemporaryDirectory(prefix='branch-delete-worker-') as directory:
        directory=Path(directory);source=directory/'test.cpp';source.write_text(code,encoding='utf-8');exe=directory/'test.exe'
        for config,flags in [('Debug',['/MDd','/D_DEBUG','/Od']),('Release',['/MD','/DNDEBUG','/O2'])]:
            if args.configuration not in ('Both',config):continue
            print('Actual DoDeleteFile:',config,flush=True)
            for cmd in ([compiler,'/nologo','/std:c++17','/EHsc','/utf-8','/W4','/WX',*flags,str(source),'/Fe:'+str(exe),'user32.lib','shell32.lib','ole32.lib','uuid.lib'],[str(exe),str(directory)]):
                result=run(cmd,cwd=directory,env=env,timeout=30)
                if result.returncode:return result.returncode
    return 0
if __name__=='__main__':raise SystemExit(main())
