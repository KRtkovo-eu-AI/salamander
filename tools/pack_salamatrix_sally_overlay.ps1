# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-24 | Skip build Intermediate folders when packing the Sally overlay. | Overlay payload directories also contain compiler intermediates. | | Grok 4.7 |
# | 2026-12-24 | Pack the Salamatrix Sally overlay as a ZIP. | Users can copy the overlay into a stock Sally tree without an Open Samandarin installer. | | Grok 4.7 |

[CmdletBinding()]
param(
    [string]$PayloadDir,

    [string]$OutputZip,

    [ValidateSet('x64', 'x86', 'arm64')]
    [string]$Platform = 'x64',

    [ValidateSet('Release', 'Debug')]
    [string]$Configuration = 'Release'
)

$ErrorActionPreference = 'Stop'

if (-not $PayloadDir) {
    $buildRoot = $env:OPENSAL_BUILD_DIR
    if (-not $buildRoot) {
        $buildRoot = Join-Path (Split-Path -Parent $PSScriptRoot) 'build\'
    }
    $PayloadDir = Join-Path $buildRoot ("salamander\{0}_{1}_sally" -f $Configuration, $Platform)
}
$PayloadDir = [System.IO.Path]::GetFullPath($PayloadDir)
if (-not (Test-Path -LiteralPath (Join-Path $PayloadDir 'plugins\salamatrix\salamatrix.dll'))) {
    throw "Salamatrix Sally overlay payload was not found in $PayloadDir"
}

if (-not $OutputZip) {
    $OutputZip = Join-Path $PayloadDir ("salamatrix-sally-overlay-{0}-{1}.zip" -f $Configuration.ToLowerInvariant(), $Platform)
}
$OutputZip = [System.IO.Path]::GetFullPath($OutputZip)
if (Test-Path -LiteralPath $OutputZip) {
    Remove-Item -LiteralPath $OutputZip -Force
}

function Copy-OverlayTree([string]$Source, [string]$Destination) {
    if (-not (Test-Path -LiteralPath $Source)) { return }
    New-Item -ItemType Directory -Force -Path $Destination | Out-Null
    Get-ChildItem -LiteralPath $Source -Force | ForEach-Object {
        if ($_.PSIsContainer -and $_.Name -eq 'Intermediate') { return }
        $target = Join-Path $Destination $_.Name
        if ($_.PSIsContainer) {
            Copy-OverlayTree $_.FullName $target
        }
        else {
            Copy-Item -LiteralPath $_.FullName -Destination $target -Force
        }
    }
}

$stage = Join-Path ([System.IO.Path]::GetTempPath()) ("salamatrix-sally-overlay-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force -Path $stage | Out-Null
try {
    foreach ($name in @('plugins', 'extensions', 'utils')) {
        $source = Join-Path $PayloadDir $name
        if (Test-Path -LiteralPath $source) {
            Copy-OverlayTree $source (Join-Path $stage $name)
        }
    }
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'install_salamatrix_sally_overlay.ps1') -Destination (Join-Path $stage 'install_salamatrix_sally_overlay.ps1') -Force
    Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $OutputZip -Force
}
finally {
    Remove-Item -LiteralPath $stage -Recurse -Force -ErrorAction SilentlyContinue
}

Write-Output $OutputZip
