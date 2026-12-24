# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# | 2026-11-07 | Run the handle-relative directory creation fixture. | Verify parent substitution, reparse rejection and long paths in CI. | | GPT-6.1 Sol (Codex) |
# | 2026-11-07 | Run the UAC broker transport fixture. | Exercise real peer rejection and disconnect in CI. | | GPT-6.1 Sol (Codex) |
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Run the Sally overlay adapter and export checks. | Stock Sally loads SDK 109 DLLs and has no host QueryService. | | Grok 4.7 |
# | 2026-12-07 | Run project workspace and tab-label contracts in CI. | Guard portable tab prefix and group name persistence. | | GPT-6 (Codex) |
# | 2026-12-05 | Run the edit word handler lifetime fixture. | Test synchronous control destruction during word commands. | https://github.com/KRtkovo-eu-AI/salamander/issues/923 | GPT-6 |
# | 2026-12-03 | Run the Same Files folder-dialog contract. | The panel must ask for one or two folders and must read the other panel. | | Grok 4.7 |
# | 2026-12-03 | Run the DiskMap region allocator regression. | Large volume scans must grow past the old 256-block ceiling without corrupting memory. | | Grok 4.7 |
# | 2026-11-28 | Run the Internal Viewer menu keyboard regression. | Keep Alt mnemonics and F10 working with the custom viewer menu. | https://github.com/KRtkovo-eu-AI/salamander/issues/862 | openrouter/openai/gpt-6-luna-pro |
# | 2026-11-26 | Run the working-directory history metadata test. | Cover persisted source identity and last-known captions in native CI. | https://github.com/KRtkovo-eu-AI/salamander/issues/867 | GPT-6 |
# | 2026-11-25 | Run protected copy regressions and PictView performance tests. | Native CI keeps both the UAC worker checks and the viewer timings. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
# | 2026-11-21 | Run native PictView performance logging tests. | Validate exclusive timings, anonymous CSV, and viewer sample lifecycle. | | GPT-6 (Codex) |
# | 2026-11-11 | Run native overwrite transactions and worker conflict regressions. | Verify replacement recovery, read-only moves and original UI decisions. | #731 | GPT-6.1 Sol |
# | 2026-11-11 | Run shared native copy and delete regressions. | Cover large copies, attribute-aware unlink and host delete confirmations. | #731 | GPT-6.1 Sol |
# | 2026-11-10 | Print captured output for failed native and contract test groups. | Surface compiler diagnostics in Actions logs as well as the JUnit artifact. | https://github.com/KRtkovo-eu-AI/salamander/pull/844 | GPT-6 |
# | 2026-11-10 | Run the file-association model and Apply contract test. | Catch regressions in selected pattern fallback, user-override persistence, and canonical table refresh. | https://github.com/KRtkovo-eu-AI/salamander/issues/733 | GPT-6 |
# | 2026-11-07 | Run the native Find log ownership fixture. | Verify real worker log storage and snapshots without a dialog. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | GPT-6 (Codex) |
# | 2026-11-07 | Run the Find search scheduling contract test. | Keep large Find searches from synchronously blocking on GUI result refreshes. | https://github.com/KRtkovo-eu-AI/salamander/issues/819 | OpenAI GPT-5.6 Luna Pro |
# | 2026-11-06 | Preserve upstream regressions and register integration tests. | Integrate the port while retaining JSON Viewer and directory-cancellation coverage. | https://github.com/KRtkovo-eu-AI/salamander/pull/769 | GPT-6 (Codex) |
# | 2026-11-05 | Run the Find Look in contract test. | Keep HistoryComboBox from replacing the current panel path with history[0]. | https://github.com/KRtkovo-eu-AI/salamander/issues/743 | Composer |
# | 2026-11-05 | Run the shell-extension crash-protection contract test. | Faulty third-party shell extensions must not TerminateProcess Salamander. | https://github.com/KRtkovo-eu-AI/salamander/issues/773 | Composer |
# | 2026-11-05 | Run the SVG FS-panel icon contract test. | Salamatrix/SVG panel icons must keep 16/32/48 sizes and a clean alpha path. | | Composer |
# | 2026-11-05 | Run the JSON Web Viewer extension contract tests. | Guard the Salamatrix WebView2 JSON viewer package layout and session prep. |  | Composer |
# | 2026-11-04 | Retry a native build that reaches the runner limit, and wait up to 119 seconds. | The first MSBuild codegen step reached the old 110 second cap on a cold runner. | https://github.com/KRtkovo-eu-AI/salamander/issues/777 | Grok 4.7 |
# | 2026-11-04 | Run the panel-toolbar customize contract test. | The panel and middle toolbar catalogs must stay the same set of commands. | https://github.com/KRtkovo-eu-AI/salamander/issues/777 | Grok 4.7 |
# | 2026-11-04 | Keep the viewer hex and Quick Search contract tests together. | Both entries were added at the same place in the native test list. | https://github.com/KRtkovo-eu-AI/salamander/pull/768 | Grok 4.7 |

[CmdletBinding()]
param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',

    [ValidateSet('x64')]
    [string]$Platform = 'x64',

    [string]$ResultsPath = 'test-results/native.xml',

    [ValidateRange(1, 119)]
    [int]$CommandTimeoutSeconds = 119
)

$ErrorActionPreference = 'Stop'
$repositoryRoot = Split-Path -Parent $PSScriptRoot
$resultsFullPath = [System.IO.Path]::GetFullPath(
    (Join-Path $repositoryRoot $ResultsPath))
$resultsDirectory = Split-Path -Parent $resultsFullPath
$ciBuildRoot = Join-Path $repositoryRoot 'build\ci-tests'
$buildOutput = Join-Path $ciBuildRoot "tests\$($Configuration)_$Platform"
$workerRoot = Join-Path $repositoryRoot 'build\ci-worker-root'
$results = [System.Collections.Generic.List[object]]::new()

function Invoke-TestProcess {
    param(
        [Parameter(Mandatory = $true)]
        [string]$FilePath,
        [string[]]$Arguments = @(),
        [Parameter(Mandatory = $true)]
        [string]$WorkingDirectory
    )

    $startInfo = [System.Diagnostics.ProcessStartInfo]::new()
    $startInfo.FileName = $FilePath
    $startInfo.WorkingDirectory = $WorkingDirectory
    $startInfo.UseShellExecute = $false
    $startInfo.CreateNoWindow = $true
    $startInfo.RedirectStandardOutput = $true
    $startInfo.RedirectStandardError = $true
    foreach ($argument in $Arguments) {
        [void]$startInfo.ArgumentList.Add($argument)
    }

    $process = [System.Diagnostics.Process]::new()
    $process.StartInfo = $startInfo
    $stopwatch = [System.Diagnostics.Stopwatch]::StartNew()
    [void]$process.Start()
    $standardOutput = $process.StandardOutput.ReadToEndAsync()
    $standardError = $process.StandardError.ReadToEndAsync()
    $timedOut = -not $process.WaitForExit($CommandTimeoutSeconds * 1000)
    if ($timedOut) {
        try {
            $process.Kill($true)
        }
        catch {
            $process.Kill()
        }
        [void]$process.WaitForExit(5000)
    }
    [System.Threading.Tasks.Task]::WaitAll(
        [System.Threading.Tasks.Task[]]@($standardOutput, $standardError))
    $stopwatch.Stop()

    [pscustomobject]@{
        ExitCode = if ($timedOut) { -1 } else { $process.ExitCode }
        TimedOut = $timedOut
        Duration = $stopwatch.Elapsed.TotalSeconds
        Output = (($standardOutput.Result, $standardError.Result) -join
            [Environment]::NewLine).Trim()
    }
}

function Add-TestResult {
    param(
        [Parameter(Mandatory = $true)]
        [string]$ClassName,
        [Parameter(Mandatory = $true)]
        [string]$Name,
        [Parameter(Mandatory = $true)]
        [object]$ProcessResult
    )

    if ($ProcessResult.ExitCode -ne 0 -or $ProcessResult.TimedOut) {
        Write-Host "Failed test output ($ClassName/$Name):"
        if ([string]::IsNullOrWhiteSpace($ProcessResult.Output)) {
            Write-Host '(no output captured)'
        }
        else {
            Write-Host $ProcessResult.Output
        }
    }

    $message = if ($ProcessResult.TimedOut) {
        "Command exceeded the $CommandTimeoutSeconds second timeout."
    }
    elseif ($ProcessResult.ExitCode -ne 0) {
        "Command exited with code $($ProcessResult.ExitCode)."
    }
    else {
        ''
    }
    $results.Add([pscustomobject]@{
        ClassName = $ClassName
        Name = $Name
        Passed = $ProcessResult.ExitCode -eq 0 -and -not $ProcessResult.TimedOut
        Message = $message
        Output = $ProcessResult.Output
        Duration = $ProcessResult.Duration
    })
}

function Add-CData {
    param(
        [Parameter(Mandatory = $true)]
        [System.Xml.XmlDocument]$Document,
        [Parameter(Mandatory = $true)]
        [System.Xml.XmlElement]$Element,
        [string]$Value
    )

    $safeValue = if ($null -eq $Value) { '' } else {
        $Value.Replace(']]>', ']] >')
    }
    [void]$Element.AppendChild($Document.CreateCDataSection($safeValue))
}

function Resolve-ApplicationPath {
    param(
        [Parameter(Mandatory = $true)]
        [string]$Name
    )

    $command = Get-Command $Name -CommandType Application `
        -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($null -eq $command -or [string]::IsNullOrWhiteSpace($command.Source)) {
        throw "Required application was not found: $Name"
    }
    return [string]$command.Source
}

try {
    New-Item -ItemType Directory -Force -Path $resultsDirectory, $workerRoot |
        Out-Null
    $workerFiles = @{
        'salamatrix_worker.py' =
            'src\plugins\pythonruntime\runtime\salamatrix_worker.py'
        'salamatrix_worker.ps1' =
            'src\plugins\powershellruntime\runtime\salamatrix_worker.ps1'
        'salamatrix_worker.php' =
            'src\plugins\phpruntime\runtime\salamatrix_worker.php'
    }
    foreach ($workerName in $workerFiles.Keys) {
        Copy-Item -LiteralPath (
            Join-Path $repositoryRoot $workerFiles[$workerName]
        ) -Destination $workerRoot -Force
    }
    $env:SALAMATRIX_WORKER_ROOT = $workerRoot

    $msbuild = Resolve-ApplicationPath -Name 'msbuild.exe'
    $testProjects = @(
        Get-ChildItem -Path (Join-Path $repositoryRoot 'src') `
            -Filter '*_tests.vcxproj' -File -Recurse |
            Where-Object { $_.Directory.Name -eq 'tests' } |
            Sort-Object FullName
    )
    if ($testProjects.Count -eq 0) {
        throw 'No native test projects were found.'
    }

    foreach ($project in $testProjects) {
        $testName = [System.IO.Path]::GetFileNameWithoutExtension($project.Name)
        Write-Host "Building $testName..."
        $buildArguments = @(
            $project.FullName,
            '/m',
            '/t:Build',
            "/p:Configuration=$Configuration",
            "/p:Platform=$Platform",
            "/p:OPENSAL_BUILD_DIR=$ciBuildRoot\",
            '/p:PreferredToolArchitecture=x64',
            '/p:RestoreFallbackFolders=',
            '/nr:false',
            '/v:minimal'
        )
        $buildResult = Invoke-TestProcess -FilePath $msbuild -Arguments $buildArguments `
            -WorkingDirectory $repositoryRoot
        # The first cold codegen can sit past the cap. The compiler is warm on the retry.
        if ($buildResult.TimedOut) {
            $firstOutput = $buildResult.Output
            Write-Host "Build of $testName exceeded $CommandTimeoutSeconds seconds; retrying once."
            Start-Sleep -Seconds 3
            $buildResult = Invoke-TestProcess -FilePath $msbuild -Arguments $buildArguments `
                -WorkingDirectory $repositoryRoot
            if ($buildResult.TimedOut -or $buildResult.ExitCode -ne 0) {
                $buildResult.Output = @(
                    'First build exceeded the timeout.',
                    $firstOutput,
                    '',
                    'Retry:',
                    $buildResult.Output
                ) -join [Environment]::NewLine
            }
        }
        if ($buildResult.ExitCode -ne 0 -or $buildResult.TimedOut) {
            Add-TestResult -ClassName 'native-build' -Name $testName `
                -ProcessResult $buildResult
            continue
        }

        $testExecutable = Join-Path $buildOutput "$testName.exe"
        if (-not (Test-Path -LiteralPath $testExecutable -PathType Leaf)) {
            $missingResult = [pscustomobject]@{
                ExitCode = 1
                TimedOut = $false
                Duration = $buildResult.Duration
                Output = "MSBuild succeeded but did not create $testExecutable."
            }
            Add-TestResult -ClassName 'native-test' -Name $testName `
                -ProcessResult $missingResult
            continue
        }

        Write-Host "Running $testName..."
        $testResult = Invoke-TestProcess -FilePath $testExecutable `
            -WorkingDirectory $repositoryRoot
        Add-TestResult -ClassName 'native-test' -Name $testName `
            -ProcessResult $testResult
    }

    $python = Resolve-ApplicationPath -Name 'python.exe'
    foreach ($contractTest in @(
        @{
            Name = 'viewer_hex_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\viewer_hex_contract_tests.py')
            )
        },
        @{
            Name = 'viewer_menu_keyboard_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\viewer_menu_keyboard_contract_tests.py')
            )
        },
        @{
            Name = 'quick_search_unicode_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\quick_search_unicode_contract_tests.py')
            )
        },
        @{
            Name = 'salamatrix_regression_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\plugins\salamatrix\tests\salamatrix_regression_tests.py')
            )
        },
        @{
            Name = 'sally_overlay_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\plugins\salamatrix\tests\sally_overlay_tests.py')
            )
        },
        @{
            Name = 'generated_automation_reference'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'tools\generate_salamatrix_automation_reference.py'),
                '--check'
            )
        },
        @{
            Name = 'detached_tab_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\detached_tab_contract_tests.py')
            )
        },
        @{
            Name = 'ui_font_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\ui_font_contract_tests.py')
            )
        },
        @{
            Name = 'main_window_move_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\main_window_move_contract_tests.py')
            )
        },
        @{
            Name = 'directory_listing_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\directory_listing_contract_tests.py')
            )
        },
        @{
            Name = 'zip_filename_encoding_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\zip_filename_encoding_contract_tests.py')
            )
        },
        @{
            Name = 'panel_rendering_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\panel_rendering_contract_tests.py')
            )
        },
        @{
            Name = 'panel_toolbar_customize_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\panel_toolbar_customize_contract_tests.py')
            )
        },
        @{
            Name = 'association_icon_cache_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\association_icon_cache_tests.py')
            )
        },
        @{
            Name = 'panel_tab_location_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\panel_tab_location_contract_tests.py')
            )
        },
        @{
            Name = 'explorer_columns_configuration_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\explorer_columns_configuration_contract_tests.py')
            )
        },
        @{
            Name = 'webview2_render_viewer_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\webview2_render_viewer_contract_tests.py')
            )
        },
        @{
            Name = 'json_web_viewer_extension_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\json_web_viewer_extension_tests.py')
            )
        },
        @{
            Name = 'viewer_mask_persistence_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\viewer_mask_persistence_contract_tests.py')
            )
        },
        @{
            Name = 'file_association_model_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\file_association_model_contract_tests.py')
            )
        },
        @{
            Name = 'pictview_native_decoder_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\pictview_native_decoder_contract_tests.py')
            )
        },
        @{
            Name = 'svg_fs_panel_icon_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\svg_fs_panel_icon_contract_tests.py')
            )
        },
        @{
            Name = 'archive_ctrl_pgdn_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\archive_ctrl_pgdn_contract_tests.py')
            )
        },
        @{
            Name = 'regedt_search_stop_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\regedt_search_stop_contract_tests.py')
            )
        },
        @{
            Name = 'plugin_trust_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\plugin_trust_contract_tests.py')
            )
        },
        @{
            Name = 'update_stable_plugin_catalog_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'tools\catalogs\tests\test_update_stable_plugin_catalog.py')
            )
        },
        @{
            Name = 'codepage_and_clipboard_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\codepage_and_clipboard_contract_tests.py')
            )
        },
        @{
            Name = 'shell_extension_crash_protection_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\shell_extension_crash_protection_contract_tests.py')
            )
        },
        @{
            Name = 'viewer_live_log_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\viewer_live_log_contract_tests.py')
            )
        },
        @{
            Name = 'viewer_worker_options_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\viewer_worker_options_tests.py'))
        },
        @{
            Name = 'branch_shell_exception_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_shell_exception_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'upstream_core_integration_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\upstream_core_integration_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'plugin_shutdown_integration_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\plugin_shutdown_integration_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'copy_move_dialog_path_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\copy_move_dialog_path_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'split_create_notification_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\split_create_notification_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'disk_target_identity_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\disk_target_identity_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'localized_text_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\localized_text_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'parse_path_context_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\parse_path_context_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'pack_context_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\pack_context_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'pack_directory_tree_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\pack_directory_tree_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_pack_preview_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_pack_preview_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'archive_source_identity_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\archive_source_identity_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_target_identity_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_target_identity_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_unpack_completion_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_unpack_completion_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_volume_collection_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_volume_collection_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_volume_handoff_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_volume_handoff_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_volume_paths_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_volume_paths_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_controller_context_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_controller_context_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'external_unpack_context_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\external_unpack_context_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_backend_binding_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_backend_binding_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_whole_post_init_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_whole_post_init_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_post_init_target_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_post_init_target_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_copy_destination_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_copy_destination_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_cleanup_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_cleanup_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'unpack_dialog_path_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\unpack_dialog_path_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_unpack_source_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_unpack_source_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_edit_properties_dialog_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_edit_properties_dialog_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_edit_properties_io_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_edit_properties_io_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_ntfs_confirmation_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_ntfs_confirmation_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_ntfs_worker_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_ntfs_worker_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_attribute_selection_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_attribute_selection_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_attribute_worker_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_attribute_worker_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_shortcut_target_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_shortcut_target_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'sevenzip_listing_ownership_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\sevenzip_listing_ownership_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_archive_entry_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_archive_entry_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_shell_retry_guard_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_shell_retry_guard_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_rename_fallback_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_rename_fallback_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_directory_leaf_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_directory_leaf_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uacbroker_transport_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uacbroker_transport_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_native_copy_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_native_copy_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_disk_overwrite_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_disk_overwrite_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_move_overwrite_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_move_overwrite_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_overwrite_worker_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_overwrite_worker_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_delete_attributes_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_delete_attributes_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'uac_delete_confirmation_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\uac_delete_confirmation_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'edit_word_handler_lifetime_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\edit_word_handler_lifetime_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'create_directory_wrapper_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\create_directory_wrapper_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'safe_file_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\safe_file_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'panel_item_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\panel_item_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'pictview_wic_output_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\pictview_wic_output_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'pictview_thumbnail_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\pictview_thumbnail_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'pictview_performance_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\pictview_performance_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'branch_watch_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_watch_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_restore_state_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_restore_state_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'working_directory_history_source_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\working_directory_history_source_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_archive_selection_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_archive_selection_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'branch_plugin_commands_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_plugin_commands_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'automation_repository_paths_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\plugins\automation\tests\repository_paths_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'message_box_wrap_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\message_box_wrap_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'sevenzip_unpack_completion_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\sevenzip_unpack_completion_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'sevenzip_gather_items_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\sevenzip_gather_items_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'sevenzip_extract_target_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\sevenzip_extract_target_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_extract_target_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_extract_target_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_sfx_paths_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_sfx_paths_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'zip_comment_paths_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\zip_comment_paths_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'archive_menu_selection_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\archive_menu_selection_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'pak_optimize_snapshot_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\pak_optimize_snapshot_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'undelete_selection_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\undelete_selection_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'branch_program_launch_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\branch_program_launch_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'branch_panel_getters_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\branch_panel_getters_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'branch_delete_worker_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\branch_delete_worker_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'disk_file_size_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\disk_file_size_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'directory_size_cancel_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\directory_size_cancel_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'branch_view_file_action_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_view_file_action_contract_tests.py'))
        },
        @{
            Name = 'disk_selection_snapshot_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\disk_selection_snapshot_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'automation_selection_snapshot_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\plugins\automation\tests\selection_snapshot_tests.py'),
                '--configuration', $Configuration,
                '--scope', 'All'
            )
        },
        @{
            Name = 'splitcbn_selection_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\plugins\splitcbn\tests\selection_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'checksum_selection_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\checksum_selection_paths_tests.py')
            )
        },
        @{
            Name = 'renamer_panel_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\renamer_panel_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'renamer_io_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\renamer_io_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'filecomp_panel_paths_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\filecomp_panel_paths_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'icon_reader_path_scratch_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\icon_reader_path_scratch_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'filecomp_dialog_lifetime_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\filecomp_dialog_lifetime_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'zip_listing_lifetime_tests'
            ClassName = 'native-generated'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot 'src\tests\zip_listing_lifetime_tests.py'),
                '--configuration', $Configuration
            )
        },
        @{
            Name = 'project_workspace_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\project_workspace_contract_tests.py'))
        },
        @{
            Name = 'branch_view_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_view_contract_tests.py'))
        },
        @{
            Name = 'branch_properties_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_properties_contract_tests.py'))
        },
        @{
            Name = 'branch_activation_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_activation_contract_tests.py'))
        },
        @{
            Name = 'branch_transition_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_transition_contract_tests.py'))
        },
        @{
            Name = 'branch_operations_contract_tests'
            ClassName = 'source-contract'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\branch_operations_contract_tests.py'), '--scope', 'All')
        },
        @{
            Name = 'build_operation_name_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\build_operation_name_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'worker_copy_path_contract_tests'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\worker_copy_path_contract_tests.py'))
        },
        @{
            Name = 'copy_move_scheduling_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\copy_move_scheduling_contract_tests.py')
            )
        },
        @{
            Name = 'find_look_in_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\find_look_in_contract_tests.py')
            )
        },
        @{
            Name = 'find_search_schedule_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\find_search_schedule_contract_tests.py')
            )
        },
        @{
            Name = 'find_log_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\find_log_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'operations_queue_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\operations_queue_tests.py')
            )
        },
        @{
            Name = 'diskmap_region_allocator_tests'
            ClassName = 'native-generated'
            Arguments = @('-B', (Join-Path $repositoryRoot 'src\tests\diskmap_region_allocator_tests.py'), '--configuration', $Configuration)
        },
        @{
            Name = 'same_files_contract_tests'
            Arguments = @(
                '-B',
                (Join-Path $repositoryRoot `
                    'src\tests\same_files_contract_tests.py')
            )
        }
    )) {
        Write-Host "Running $($contractTest.Name)..."
        $contractResult = Invoke-TestProcess -FilePath $python `
            -Arguments $contractTest.Arguments -WorkingDirectory $repositoryRoot
        $testClass = if ($contractTest.ContainsKey('ClassName')) { $contractTest.ClassName } else { 'source-contract' }
        Add-TestResult -ClassName $testClass -Name $contractTest.Name `
            -ProcessResult $contractResult
    }

    $nodeCommand = Get-Command 'node.exe' -CommandType Application `
        -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($null -eq $nodeCommand -or
        [string]::IsNullOrWhiteSpace($nodeCommand.Source)) {
        Write-Host ('SKIPPED Prism node tests: node.exe was not found on ' +
            'PATH (install Node.js to run them).')
    }
    else {
        foreach ($nodeTest in @(
            'prism_frontend_loading_runtime_tests',
            'prism_frontend_reset_runtime_tests'
        )) {
            Write-Host "Running $nodeTest..."
            $nodeResult = Invoke-TestProcess -FilePath $nodeCommand.Source `
                -Arguments @(
                    (Join-Path $repositoryRoot "src\tests\$nodeTest.js")
                ) -WorkingDirectory $repositoryRoot
            Add-TestResult -ClassName 'source-contract' -Name $nodeTest `
                -ProcessResult $nodeResult
        }
    }

    $windowsPowerShell = Resolve-ApplicationPath -Name 'powershell.exe'
    Write-Host 'Running extension_menu_builder_smoke_tests...'
    $menuBuilderResult = Invoke-TestProcess -FilePath $windowsPowerShell `
        -Arguments @(
            '-NoProfile',
            '-ExecutionPolicy',
            'Bypass',
            '-File',
            (Join-Path $repositoryRoot `
                'src\plugins\salamatrix\tests\menu_builder_smoke_tests.ps1')
        ) -WorkingDirectory $repositoryRoot
    Add-TestResult -ClassName 'source-contract' `
        -Name 'extension_menu_builder_smoke_tests' `
        -ProcessResult $menuBuilderResult
}
catch {
    $infrastructureFailure = [pscustomobject]@{
        ExitCode = 1
        TimedOut = $false
        Duration = 0.0
        Output = ($_ | Out-String).Trim()
    }
    Add-TestResult -ClassName 'test-infrastructure' `
        -Name 'native-test-runner' -ProcessResult $infrastructureFailure
}

$document = [System.Xml.XmlDocument]::new()
[void]$document.AppendChild(
    $document.CreateXmlDeclaration('1.0', 'utf-8', $null))
$suite = $document.CreateElement('testsuite')
$suite.SetAttribute('name', 'Open Salamander native and contract tests')
$suite.SetAttribute('tests', [string]$results.Count)
$suite.SetAttribute(
    'failures', [string]@($results | Where-Object { -not $_.Passed }).Count)
$suite.SetAttribute('errors', '0')
$suite.SetAttribute('skipped', '0')
$suite.SetAttribute(
    'time',
    [string]::Format(
        [Globalization.CultureInfo]::InvariantCulture,
        '{0:0.000}',
        ($results | Measure-Object -Property Duration -Sum).Sum))
[void]$document.AppendChild($suite)

foreach ($result in $results) {
    $testCase = $document.CreateElement('testcase')
    $testCase.SetAttribute('classname', $result.ClassName)
    $testCase.SetAttribute('name', $result.Name)
    $testCase.SetAttribute(
        'time',
        [string]::Format(
            [Globalization.CultureInfo]::InvariantCulture,
            '{0:0.000}',
            $result.Duration))
    if (-not $result.Passed) {
        $failure = $document.CreateElement('failure')
        $failure.SetAttribute('message', $result.Message)
        Add-CData -Document $document -Element $failure -Value $result.Output
        [void]$testCase.AppendChild($failure)
    }
    elseif (-not [string]::IsNullOrWhiteSpace($result.Output)) {
        $systemOutput = $document.CreateElement('system-out')
        Add-CData -Document $document -Element $systemOutput `
            -Value $result.Output
        [void]$testCase.AppendChild($systemOutput)
    }
    [void]$suite.AppendChild($testCase)
}

$settings = [System.Xml.XmlWriterSettings]::new()
$settings.Encoding = [System.Text.UTF8Encoding]::new($false)
$settings.Indent = $true
$writer = [System.Xml.XmlWriter]::Create($resultsFullPath, $settings)
try {
    $document.Save($writer)
}
finally {
    $writer.Dispose()
}

$failedCount = @($results | Where-Object { -not $_.Passed }).Count
Write-Host "Wrote $($results.Count) results to $resultsFullPath."
if ($failedCount -ne 0) {
    Write-Host "$failedCount native, contract, or infrastructure test groups failed."
    exit 1
}
