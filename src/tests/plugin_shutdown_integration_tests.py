# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Keep ABI checks aware of the split General interface and install warning. | Verify inherited slot order and require consent before a Tandem Commander plug-in entry point runs. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-10 | Require shutdown to outwait a cancelled plugin-update check. | Closing must not resume that check into a dialog. | | Grok 4.7 |
# | 2026-12-10 | Compile the newsletter annotation policy test. | The Help item follows the annotation window without opening Salamander. | | Grok 4.7 |
# | 2026-12-09 | Expect the broker directory copy at the SDK tail. | Protected package replacement stays an appended method. | https://github.com/KRtkovo-eu-AI/salamander/issues/978 | Grok 4.7 |
# | 2026-12-08 | Expect panel-progress delete at the SDK tail. | The file-operation dialog stays an appended method. | | Grok 4.7 |
# | 2026-12-03 | Expect the status-update method after the progress status option. | Verify all operation-progress additions remain at the SDK tail. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Keep the status-option method at the SDK tail. | The new progress option must not shift any existing plug-in vtable slot. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Expect the operation-progress methods after protected reads. | The copy dialog stays an appended SDK suffix and the elevated-read lock stays alive. | | Grok 4.7 |
# | 2026-12-03 | Expect protected reads after the path-operation methods. | File locks and elevated reads stay an appended SDK suffix. | | Grok 4.7 |
# | 2026-12-02 | Expect the path-operation methods at the SDK tail. | Icon lookup and explicit paths are appended after GetSalamanderForOperations. | https://github.com/KRtkovo-eu-AI/salamander/issues/886 | Grok 4.7 |
# | 2026-12-02 | Compile production catalog-policy unit tests with the shutdown fixtures. | Verify package-kind and proxy matching without launching Salamander. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-02 | Assert settings persistence runs through the host UI thread. | Salamander rejects CallLoadOrSaveConfiguration from updater workers. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Check that the elevated installer loads 7-Zip beside the plugin host. | The rundll32 helper must not resolve archive dependencies from System32. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Assert forced release waits for native worker termination. | Prevent tests from accepting a plugin-unmap race. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Isolate Unicode and long-path fixtures per configuration. | Run Debug and Release native shutdown checks in one temporary root. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Verify process-close recovery after updater preflight pauses. | A refused close must restore native updater work. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Validate native updater worker and process-exit integration. | Ensure the Samandarin unload hook owns its worker without CLR hosting. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Keep compiled shutdown fixtures explicitly unelevated. | The noninteractive source-contract test must not inherit an elevation manifest. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-28 | Use neutral names for compiled test executables. | Avoid Windows elevation heuristics for the word shutdown. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-06 | Compile actual Unload ownership through refusal and reload. | Independently count duplicate HMODULE load references and allocation-failure preservation. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
# | 2026-11-06 | Validate merged SDK prefixes and native shutdown ordering. | Keep provider modules mapped through refusal/retry while preserving native callback gates. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
"""Compile full actual Unload/UnloadAll and exact InitDLL acquisition fragment, with explicit host doubles."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
DEADLINE = time.monotonic() + 95

def run(command, **kwargs):
    timeout = min(kwargs.pop("timeout", 45), max(1, DEADLINE - time.monotonic()))
    return subprocess.run(command, timeout=timeout, **kwargs)

def read(path):
    return (ROOT / path).read_text(encoding="utf-8-sig")

def block(text, marker):
    start = text.index(marker)
    opening = text.index("{", start)
    depth, end = 1, opening + 1
    while depth:
        depth += (text[end] == "{") - (text[end] == "}")
        end += 1
    return text[start:end]

def abi_check():
    def methods(text):
        text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
        declarations = {}
        pattern = r"class\s+(\w+Abstract)\s*(?::\s*public\s+(\w+Abstract))?\s*\{"
        for match in re.finditer(pattern, text):
            body = block(text, match.group(0))
            own = [re.sub(r"\s+", " ", method).strip()
                   for method in re.findall(r"virtual\s+.*?=\s*0\s*;", body, re.S)]
            declarations[match.group(1)] = (match.group(2), own)

        def inherited_methods(name, active=()):
            if name in active:
                raise AssertionError(f"Cyclic abstract interface inheritance: {name}")
            base, own = declarations[name]
            prefix = inherited_methods(base, active + (name,)) if base in declarations else []
            return prefix + own

        return {name: inherited_methods(name) for name in declarations}
    sdk = read("src/plugins/shared/spl_gen.h")
    current = methods(sdk)
    golden = json.loads(read("src/tests/disk_selection_snapshot_abi.json"))
    for name, old in golden["interfaces"].items():
        assert current.get(name, [])[:len(old)] == old, f"Released SDK prefix changed: {name}"
    assert hashlib.sha256(read("src/plugins/shared/spl_com.h").encode()).hexdigest() == golden["spl_com_sha256"], "CFileData/shared layout changed"
    for reference in ("053d7f6e75da5114e8037917d25f1bd4aa00a639", "304beb54b3a9463df483c48dac3d9ba405f4fc16"):
        available = run(["git", "rev-parse", "--verify", reference + "^{commit}"], cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=10)
        if available.returncode:
            continue
        previous = run(["git", "show", reference + ":src/plugins/shared/spl_gen.h"], cwd=ROOT, stdout=subprocess.PIPE, check=True, timeout=10).stdout.decode("utf-8-sig")
        for name, old in methods(previous).items():
            assert current.get(name, [])[:len(old)] == old, f"Integration SDK prefix changed: {reference}:{name}"
    general = current["CSalamanderGeneralAbstract"]
    progress_tail = [
        "CloseOperationProgress(void* session",
        "OpenOperationProgressEx(const char* title",
        "UpdateOperationProgressStatus(void* session",
        "DeletePathsWithPanelProgress(const wchar_t* const* paths",
        "CopyDirectoryTreeElevated(HWND owner",
    ]
    for expected in progress_tail:
        assert any(expected in method for method in general), expected
    assert any("CreateDirectoryPath(const wchar_t* path" in method for method in general)
    concrete = block(read("src/plugins.h"), "class CSalamanderGeneral :")
    names = lambda text: re.findall(r"\bWINAPI\s+(\w+)\s*\(", text)
    concrete = re.sub(r"//[^\n]*|/\*.*?\*/", "", concrete, flags=re.S)
    concrete_virtuals = "\n".join(re.findall(r"virtual\s+.*?;", concrete, re.S))
    # Existing overrides inherit their SDK slots; the historical concrete header
    # declares GetMouseWheelScrollChars earlier. Compare each exact declaration
    # sequence with its own baseline rather than reordering legacy overrides.
    concrete_declarations = [re.sub(r"\s+", " ", x).strip()
                             for x in re.findall(r"virtual\s+.*?;", concrete, re.S)]
    for reference in ("a84dbed6db632a9e63b5ed9f4bc6691e4cc5f449", "053d7f6e75da5114e8037917d25f1bd4aa00a639", "304beb54b3a9463df483c48dac3d9ba405f4fc16"):
        available = run(["git", "rev-parse", "--verify", reference + "^{commit}"], cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=10)
        if available.returncode:
            continue
        baseline = run(["git", "show", reference + ":src/plugins.h"], cwd=ROOT, stdout=subprocess.PIPE, check=True, timeout=10).stdout.decode("utf-8-sig")
        previous = re.sub(r"//[^\n]*|/\*.*?\*/", "", block(baseline, "class CSalamanderGeneral :"), flags=re.S)
        previous_declarations = [re.sub(r"\s+", " ", x).strip()
                                 for x in re.findall(r"virtual\s+.*?;", previous, re.S)]
        assert concrete_declarations[:len(previous_declarations)] == previous_declarations, f"Concrete virtual declaration prefix changed: {reference}"
    expected_tail = ["GetSalamanderForOperations", "LookupFileIconPng", "CopyMovePaths",
                      "DeletePaths", "RenamePath", "CreateDirectoryPath",
                      "QueryFileLockingProcesses", "BeginElevatedRead", "EndElevatedRead",
                      "ListDirectoryPage", "HashFileSha256", "OpenOperationProgress",
                      "UpdateOperationProgress", "OperationProgressPaused",
                      "OperationProgressCancelled", "CloseOperationProgress",
                      "OpenOperationProgressEx", "UpdateOperationProgressStatus",
                      "DeletePathsWithPanelProgress", "CopyDirectoryTreeElevated"]
    access = read("src/salamatrix_file_access.cpp")
    assert "static ElevatedReadState state" not in access
    assert "new (std::nothrow) ElevatedReadState" in access
    assert "DeleteCriticalSection" not in access
    assert "RunExternalOperationProgress" in read("src/worker.cpp")
    abstract_names = [match for method in general for match in names(method)]
    concrete_names = [match for method in concrete_declarations for match in names(method)]
    def has_contiguous_methods(actual, expected):
        return any(actual[index:index + len(expected)] == expected
                   for index in range(len(actual) - len(expected) + 1))
    assert has_contiguous_methods(abstract_names, expected_tail), "Path methods are not contiguous in the shared General prefix"
    assert has_contiguous_methods(concrete_names, expected_tail), "Concrete host declarations changed the shared General method order"
    assert all(name in sdk for name in ("SALAMANDER_SERVICE_VIEWER_ENUMERATION", "SALAMANDER_SERVICE_PANEL_ITEM_PATHS", "SALAMANDER_SERVICE_DISK_SELECTION"))
    dispatch = block(read("src/zip.cpp"), "BOOL CSalamanderGeneral::QueryService")
    assert all(name in dispatch for name in ("GetViewerEnumerationService", "GetPanelItemPathsService", "GetDiskSelectionService"))
    print(f"SDK ABI: {len(golden['interfaces'])} released interfaces; {len(general)} general methods; CFileData unchanged", flush=True)

def integration_contract():
    source = read("src/plugins1.cpp")
    initialize = block(source, "BOOL CPluginData::InitDLL(")
    detection = initialize.index("IsTandemCommanderPlugin = DetectTandemCommanderPlugin")
    warning = initialize.index("IDS_TANDEM_PLUGIN_WARNING")
    entry = initialize.index("resIface = entry(&salamander)")
    warning_guard = initialize[detection:entry]
    assert detection < warning < entry
    assert "Plugins.LoadInfoBase & LOADINFO_INSTALL" in warning_guard
    assert "MB_YESNO" in warning_guard and "MB_DEFBUTTON2" in warning_guard
    assert "!= IDYES" in warning_guard
    resume = block(source, "void CPluginData::ResumeNativeProcessExit(")
    assert "Samandarin_ResumeAfterProcessExit" in resume
    unload = block(source, "BOOL CPluginData::Unload(")
    assert "BOOL freeLibrary" in unload
    assert unload.index("PrepareNativeProcessExit(TRUE)") < unload.index("DeleteManager.PluginMayBeUnloaded") < unload.index("SalamanderGeneral.Clear()") < unload.index("DeferredModules.push_back(DLL)")
    assert unload.index("DeferredModules.reserve(") < unload.index("PrepareNativeProcessExit(TRUE)")
    failure = block(unload, "if (!PrepareNativeProcessExit(TRUE))")
    assert "return FALSE;" in failure and "FreeLibrary" not in failure and "DLL =" not in failure
    unload_all = block(read("src/plugins2.cpp"), "BOOL CPlugins::UnloadAll(")
    assert unload_all.index("PrepareNativeProcessExit(FALSE)") < unload_all.index("Data[i]->Unload")
    assert "ResumeNativeProcessExit()" in unload_all
    updater = read("src/plugins/samandarin/native_updater.cpp")
    updater_ui = read("src/plugins/samandarin/native_ui.cpp")
    archive = read("src/plugins/samandarin/native_archive.cpp")
    assert "GetModulePath(DLLInstance)" in archive
    plugin = read("src/plugins/samandarin/samandarin.cpp")
    assert "NativeUpdater_ShutdownForce()" in plugin
    force_shutdown = block(updater, "BOOL NativeUpdater_ShutdownForce()")
    assert force_shutdown.index("StopWorker()") < force_shutdown.index("JoinWorker(2000)")
    assert force_shutdown.index("JoinWorker(2000)") < force_shutdown.index("CloseWorkerHandles()")
    ensure_worker = block(updater, "bool EnsureWorker()")
    assert "CreateThread(nullptr, 0, WorkerThreadProc" in ensure_worker
    assert "CreateEventW(nullptr, FALSE, FALSE, nullptr)" in ensure_worker
    assert "FetchPluginCatalog" in updater and "StageAndSchedulePackage" in updater
    assert "NativeUi_PostCheckCompletion" in updater and "NativeUi_PostCatalogCompletion(completion)" in updater
    finalize = block(updater, "BOOL NativeUpdater_PrepareForProcessExit(")
    assert finalize.index("StopWorker()") < finalize.index("JoinWorker(timeoutMs)")
    assert finalize.index("JoinWorker(timeoutMs)") < finalize.index("RemainingProcessExitWaitMs(timeoutMs)")
    assert finalize.index("RemainingProcessExitWaitMs(timeoutMs)") < finalize.index("ResumeWorkerAfterProcessExit()")
    assert finalize.index("JoinWorker(extra)") < finalize.index("ResumeWorkerAfterProcessExit()")
    assert "kProcessExitJoinBudgetMs = 25000" in updater
    assert finalize.index("JoinWorker(timeoutMs)") < finalize.index("SamandarinNativeCallGate.TryClose()")
    assert finalize.index("SamandarinNativeCallGate.TryClose()") < finalize.index("NativeUi_Shutdown()")
    assert finalize.index("NativeUi_Shutdown()") < finalize.index("HANDLES_FINALIZE_FOR_PROCESS_EXIT()")
    assert "WaitForSamandarinWorker" in read("src/plugins/samandarin/native_shutdown.h")
    assert "ResumeWorkerAfterProcessExit" in updater and "NativeUpdater_ResumeAfterProcessExit" in updater
    assert not any(token in updater for token in ("ICLRRuntimeHost", "ExecuteInDefaultAppDomain", "mscoree.h", "metahost.h"))
    process_check = block(updater, "void ProcessCheck(const WorkItem& work)")
    assert "Samandarin_LoadSettings" not in process_check and "Samandarin_SaveSettings" not in process_check
    assert "work.CatalogSources" in process_check
    assert process_check.index("const LONG epoch = CurrentCheckEpoch()") < process_check.index("HttpGet(")
    assert process_check.rindex("CheckWasAbandoned(epoch)") < process_check.index("NativeUi_PostCheckCompletion(completion)")
    assert process_check.index("completion->ResultEpoch = epoch") < process_check.index("NativeUi_PostCheckCompletion(completion)")
    assert "InterlockedIncrement(const_cast<LONG*>(&gResultEpoch))" in block(updater, "void StopWorker()")
    check_completion = block(updater_ui, "void HandleCheckCompletion(CheckCompletion* completion)")
    before_save = check_completion[:check_completion.index("Samandarin_LoadSettings")]
    assert "NativeUpdater_IsProcessExiting()" in before_save
    assert "NativeUpdater_IsCurrentCheckEpoch(completion->ResultEpoch)" in before_save
    assert check_completion.index("Samandarin_LoadSettings") < check_completion.index("Samandarin_SaveSettings")
    assert check_completion.index("Samandarin_SaveSettings") < check_completion.index("NativeUpdater_UpdateSettingsSnapshot")
    http = read("src/plugins/samandarin/native_http.cpp")
    connect_at = http.index("WinHttpConnect")
    send_at = http.index("WinHttpSendRequest")
    receive_at = http.index("WinHttpReceiveResponse")
    assert "IsCancelled(cancelFlag)" in http[connect_at:send_at]
    assert "IsCancelled(cancelFlag)" in http[send_at:receive_at]
    host_settings = block(read("src/zip.cpp"), "void CSalamanderGeneral::CallLoadOrSaveConfiguration(")
    assert "MainThreadID != GetCurrentThreadId()" in host_settings and "return;" in host_settings
    print("Native updater integration contracts: PASS", flush=True)

def compiler_environment():
    env = os.environ.copy()
    if shutil.which("cl", path=env.get("PATH")):
        return env
    vswhere = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio/Installer/vswhere.exe"
    installation = run([str(vswhere), "-latest", "-products", "*", "-requires", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath"], check=True, stdout=subprocess.PIPE, timeout=10).stdout.decode("utf-8-sig").strip()
    assert installation, "MSVC tools unavailable"
    setup = Path(installation) / "Common7/Tools/VsDevCmd.bat"
    result = run(f'cmd /d /s /c "call "{setup}" -arch=x64 -host_arch=x64 >nul && set"', check=True, stdout=subprocess.PIPE, timeout=30)
    for line in result.stdout.decode(errors="replace").splitlines():
        if "=" in line and not line.startswith("="):
            key, value = line.split("=", 1)
            env[key.upper()] = value
    return env

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--configuration", choices=("Debug", "Release"))
    args = parser.parse_args()
    abi_check()
    integration_contract()
    source = read("src/tests/plugin_shutdown_integration_tests.cpp.in")
    production = read("src/plugins1.cpp")
    initialize = block(production, "BOOL CPluginData::InitDLL(")
    begin = initialize.index("    if (DLL == NULL && IsGood())")
    end = initialize.index("        if (DLL == NULL) // error", begin)
    # This is the actual admission/path/load fragment, not a reimplementation.
    # ABI negotiation after acquisition and unrelated architecture UI are out of scope.
    acquisition = initialize[begin:end]
    assert "DLL = HANDLES(LoadLibrary(s));" in acquisition
    load_phase = ("BOOL CPluginData::InitDLLLoadPhase(BOOL waitCursor)\n{\n" + acquisition
                  + "        (void)refreshUNCRootPaths;\n"
                  + "        if (DLL != NULL) PluginIface.Present = TRUE;\n"
                  + "    }\n    return DLL != NULL;\n}")
    replacements = {
        "PREPARE": block(read("src/plugins1.cpp"), "BOOL CPluginData::PrepareNativeProcessExit("),
        "RESUME": block(read("src/plugins1.cpp"), "void CPluginData::ResumeNativeProcessExit("),
        "FREE": block(read("src/plugins1.cpp"), "void CPluginData::FreeDeferredModule("),
        "UNLOAD_ALL": block(read("src/plugins2.cpp"), "BOOL CPlugins::UnloadAll("),
        "UNLOAD": block(production, "BOOL CPluginData::Unload("),
        "INIT_LOAD_PHASE": load_phase,
    }
    for name, text in replacements.items():
        source = source.replace("@@" + name + "@@", text)
    assert "@@" not in source
    env = compiler_environment()
    compiler = shutil.which("cl", path=env.get("PATH"))
    with tempfile.TemporaryDirectory(prefix="plugin-shutdown-integration-") as temp:
        directory = Path(temp)
        generated = directory / "shutdown.cpp"
        generated.write_text(source, encoding="utf-8")
        for config, flags in (("Debug", ["/MDd", "/D_DEBUG", "/Od"]), ("Release", ["/MD", "/DNDEBUG", "/O2"])):
            if args.configuration and args.configuration != config:
                continue
            print("Native shutdown integration:", config, flush=True)
            executable = directory / "host-unload-fixture.exe"
            for command in ([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX", "/D_CRT_SECURE_NO_WARNINGS", *flags, str(generated), "/Fe:" + str(executable), "user32.lib", "/link", "/MANIFESTUAC:level='asInvoker' uiAccess='false'"], [str(executable)]):
                result = run(command, cwd=directory, env=env)
                if result.returncode:
                    return result.returncode
            native = directory / "native-fixture.exe"
            result = run([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX", *flags, str(ROOT / "src/tests/samandarin_native_shutdown_tests.cpp"), "/Fe:" + str(native), "user32.lib", "/link", "/MANIFESTUAC:level='asInvoker' uiAccess='false'"], cwd=directory, env=env)
            if result.returncode:
                return result.returncode
            catalog_policy = directory / "catalog-policy-fixture.exe"
            result = run([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX", *flags,
                          str(ROOT / "src/tests/samandarin_native_catalog_policy_tests.cpp"),
                          "/Fe:" + str(catalog_policy)], cwd=directory, env=env)
            if result.returncode:
                return result.returncode
            result = run([str(catalog_policy)], cwd=directory, env=env)
            if result.returncode:
                return result.returncode
            newsletter = directory / "newsletter-fixture.exe"
            result = run([compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4", "/WX", *flags,
                          str(ROOT / "src/tests/samandarin_native_newsletter_tests.cpp"),
                          "/Fe:" + str(newsletter)], cwd=directory, env=env)
            if result.returncode:
                return result.returncode
            result = run([str(newsletter)], cwd=directory, env=env)
            if result.returncode:
                return result.returncode
            unicode_directory = directory / (config + "-Unicode-" + "\u65e5\u010d\U0001f600" * 35)
            unicode_directory.mkdir()
            unicode_executable = unicode_directory / "native-fixture.exe"
            shutil.copy2(native, unicode_executable)
            result = run([str(unicode_executable)], cwd=directory, env=env, timeout=15)
            if result.returncode:
                return result.returncode
            long_directory = Path("\\\\?\\" + str(directory / (config + "-Long-" + "\u65e5" * 90) / ("Unicode-" + "\u010d" * 90)))
            long_directory.mkdir(parents=True)
            long_executable = long_directory / "native-fixture.exe"
            assert len(str(long_executable)) > 260
            shutil.copy2(native, long_executable)
            try:
                result = run([str(long_executable)], executable=str(long_executable), cwd=directory, env=env, timeout=15)
                if result.returncode:
                    return result.returncode
            finally:
                # Extended-path cleanup stays within this test's freshly allocated root.
                assert str(long_directory).startswith("\\\\?\\" + str(directory) + "\\")
                shutil.rmtree(long_directory.parent)
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
