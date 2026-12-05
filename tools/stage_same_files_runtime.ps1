# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-05 | Stage Same Files with the PowerShell extension runtime. | Its worker lives under extension-runtimes/powershellruntime in Release x64. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-04 | Stage Same Files and its PowerShell runtime for Release x64. | The Inno payload stager omits this extension and its runtime bootstrap. | | OpenAI GPT-6 Luna Pro |

[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$RepositoryRoot
)

$ErrorActionPreference = 'Stop'

$repositoryRoot = (Resolve-Path -LiteralPath $RepositoryRoot).Path
$releaseRoot = Join-Path $repositoryRoot 'build\salamander\Release_x64'
$extensionSourceRoot = Join-Path $repositoryRoot 'src\extensions\same-files'
$extensionDestinationRoot = Join-Path $releaseRoot 'extensions\same-files'
$workerSource = Join-Path $repositoryRoot 'src\plugins\powershellruntime\runtime\salamatrix_worker.ps1'
$workerDestination = Join-Path $releaseRoot 'plugins\extension-runtimes\powershellruntime\runtime\salamatrix_worker.ps1'

foreach ($requiredPath in @(
    $releaseRoot,
    $extensionSourceRoot,
    $extensionDestinationRoot,
    (Split-Path -Parent $workerSource),
    (Split-Path -Parent $workerDestination)
)) {
    if (-not (Test-Path -LiteralPath $requiredPath -PathType Container)) {
        throw "Required staging directory is missing: $requiredPath"
    }
}
if (-not (Test-Path -LiteralPath (Join-Path $extensionSourceRoot 'extension.json') -PathType Leaf) -or
    -not (Test-Path -LiteralPath $workerSource -PathType Leaf)) {
    throw 'Same Files source or PowerShell runtime worker is missing.'
}

function Copy-IfDifferent {
    param([string]$SourcePath, [string]$DestinationPath)

    $sourceHash = (Get-FileHash -LiteralPath $SourcePath -Algorithm SHA256).Hash
    if (Test-Path -LiteralPath $DestinationPath -PathType Leaf) {
        $destinationHash = (Get-FileHash -LiteralPath $DestinationPath -Algorithm SHA256).Hash
        if ($sourceHash -eq $destinationHash) { return $false }
    }
    Copy-Item -LiteralPath $SourcePath -Destination $DestinationPath -Force
    return $true
}

$sourceRootFull = [System.IO.Path]::GetFullPath($extensionSourceRoot).TrimEnd('\') + '\'
$extensionFiles = @(Get-ChildItem -LiteralPath $sourceRootFull -Recurse -File -Force |
    Where-Object { ($_.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -eq 0 })
$updated = 0
foreach ($file in $extensionFiles) {
    $relativePath = $file.FullName.Substring($sourceRootFull.Length)
    $destinationPath = Join-Path $extensionDestinationRoot $relativePath
    if (Copy-IfDifferent -SourcePath $file.FullName -DestinationPath $destinationPath) {
        $updated++
    }
}
if (Copy-IfDifferent -SourcePath $workerSource -DestinationPath $workerDestination) {
    $updated++
}

Write-Host "Staged $($extensionFiles.Count) Same Files files and the PowerShell runtime worker ($updated updated)."
