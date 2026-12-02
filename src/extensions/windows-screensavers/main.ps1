# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Resolve host locale tags and cover packed Windows locales. | Samandarin reports cs-CZ-style names; Plugin Manager needs those aliases. | | Cursor Grok 4.6 |
Set-StrictMode -Version 2.0

function Get-HostLocale {
    try {
        $language = $Salamander.application.Language()
        if ($null -eq $language) { return 'en' }
        $localeProperty = $language.PSObject.Properties['locale']
        if ($null -ne $localeProperty -and
            -not [string]::IsNullOrWhiteSpace([string]$localeProperty.Value)) {
            return [string]$localeProperty.Value
        }
        $text = [string]$language
        if (-not [string]::IsNullOrWhiteSpace($text) -and $text -notmatch '\s') {
            return $text
        }
    } catch {}
    return 'en'
}

function Get-ScreensaverStrings {
    param([string]$Locale)
    foreach ($candidate in @($Locale, ($Locale -split '-')[0], 'en')) {
        if ([string]::IsNullOrWhiteSpace($candidate)) { continue }
        $path = Join-Path $PSScriptRoot "locales\$candidate.json"
        if (Test-Path -LiteralPath $path -PathType Leaf) {
            $resource = Get-Content -LiteralPath $path -Raw -Encoding UTF8 |
                ConvertFrom-Json
            if ($null -ne $resource.strings) { return $resource }
        }
    }
    throw 'The English localization resource is missing.'
}

function ConvertTo-ScreensaverId {
    param([string]$Path, [bool]$HasSettings = $false)
    $prefix = if ($HasSettings) { 'scr-settings-' } else { 'scr-' }
    return $prefix + [Convert]::ToBase64String(
        [Text.Encoding]::UTF8.GetBytes($Path)).TrimEnd('=').Replace('+', '-').Replace('/', '_')
}

function ConvertFrom-ScreensaverId {
    param([string]$ItemId)
    if ($ItemId -notmatch '^scr(?:-settings)?-(.+)$') { return '' }
    $encoded = $Matches[1].Replace('-', '+').Replace('_', '/')
    while (($encoded.Length % 4) -ne 0) { $encoded += '=' }
    try { return [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($encoded)) }
    catch { return '' }
}

function Test-ScreensaverSettings {
    param([string]$Path)
    $leaf = [IO.Path]::GetFileName($Path)
    $classKey = "Registry::HKEY_CLASSES_ROOT\Applications\$leaf\shell\config"
    $scrKey = 'Registry::HKEY_CLASSES_ROOT\SystemFileAssociations\.scr\shell\config'
    return (Test-Path -LiteralPath $classKey) -or (Test-Path -LiteralPath $scrKey)
}

function Start-ScreensaverVerb {
    param([string]$Path, [string]$Verb, $Strings)
    try {
        $arguments = if ($Verb -eq 'preview') { '/s' } else { '/c' }
        Start-Process -FilePath $Path -ArgumentList $arguments -ErrorAction Stop
    } catch {
        [void]$Salamander.ui.MessageBox(
            ([string]::Format([string]$Strings.strings.launchFailed, $Path,
                $_.Exception.Message)),
            [string]$Strings.strings.errorTitle, 'OK', 'Error')
    }
}

$handler = [string]$Salamander.command_handler
$locale = Get-HostLocale
$strings = Get-ScreensaverStrings $locale

if ($handler -eq 'preview' -or $handler -eq 'settings') {
    $path = ConvertFrom-ScreensaverId ([string]$Salamander.invocation.item.id)
    if (-not [string]::IsNullOrWhiteSpace($path) -and
        (Test-Path -LiteralPath $path -PathType Leaf)) {
        Start-ScreensaverVerb $path $handler $strings
    } else {
        [void]$Salamander.ui.MessageBox(
            [string]$strings.strings.notAvailable,
            [string]$strings.strings.errorTitle, 'OK', 'Error')
    }
    return
}

if ($handler -ne 'listScreensavers') { return }

$roots = @(
    (Join-Path $env:WINDIR 'System32'),
    (Join-Path $env:WINDIR 'SysWOW64'),
    (Join-Path $env:WINDIR 'Sysnative')
) | Where-Object { Test-Path -LiteralPath $_ -PathType Container }
$paths = foreach ($root in $roots) {
    Get-ChildItem -LiteralPath $root -Filter '*.scr' -File -ErrorAction SilentlyContinue
}
$configuredSaver = try {
    [string](Get-ItemPropertyValue -LiteralPath `
        'Registry::HKEY_CURRENT_USER\Control Panel\Desktop' `
        -Name 'SCRNSAVE.EXE' -ErrorAction Stop)
} catch { '' }
if (-not [string]::IsNullOrWhiteSpace($configuredSaver) -and
    (Test-Path -LiteralPath $configuredSaver -PathType Leaf)) {
    $paths += Get-Item -LiteralPath $configuredSaver -ErrorAction SilentlyContinue
}
$items = New-Object 'System.Collections.Generic.List[hashtable]'
$seen = @{}
foreach ($file in ($paths | Sort-Object FullName -Unique)) {
    $path = [string]$file.FullName
    $key = $path.ToUpperInvariant()
    if ($seen.ContainsKey($key)) { continue }
    $seen[$key] = $true
    $hasSettings = Test-ScreensaverSettings $path
    $items.Add(@{
        id=(ConvertTo-ScreensaverId $path $hasSettings)
        name=[string]$file.BaseName
        compactName=[string]$file.Name
        directory=$false
        enabled=$true
        fileIcon=$path
        columns=@{path=$path}
    })
}
[void]$Salamander.file_system.AddItems($items.ToArray())
