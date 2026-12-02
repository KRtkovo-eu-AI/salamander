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

function Get-FontStrings {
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

function ConvertTo-FontId {
    param([string]$Path)
    return 'font-' + [Convert]::ToBase64String(
        [Text.Encoding]::UTF8.GetBytes($Path)).TrimEnd('=').Replace('+', '-').Replace('/', '_')
}

function ConvertFrom-FontId {
    param([string]$ItemId)
    if ($ItemId -notmatch '^font-(.+)$') { return '' }
    $encoded = $Matches[1].Replace('-', '+').Replace('_', '/')
    while (($encoded.Length % 4) -ne 0) { $encoded += '=' }
    try { return [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($encoded)) }
    catch { return '' }
}

function Show-FontPreview {
    param([string]$Path, $Strings)
    try {
        # The Windows Font Viewer renders the actual family and all available
        # variants, which is more accurate than a runtime-created sample.
        Start-Process -FilePath $Path -ErrorAction Stop
    } catch {
        [void]$Salamander.ui.MessageBox(
            ([string]::Format([string]$Strings.strings.launchFailed, $Path,
                $_.Exception.Message)),
            [string]$Strings.strings.errorTitle, 'OK', 'Error')
    }
}

$handler = [string]$Salamander.command_handler
$locale = Get-HostLocale
$strings = Get-FontStrings $locale

if ($handler -eq 'preview') {
    $path = ConvertFrom-FontId ([string]$Salamander.invocation.item.id)
    if (-not [string]::IsNullOrWhiteSpace($path) -and
        (Test-Path -LiteralPath $path -PathType Leaf)) {
        Show-FontPreview $path $strings
    } else {
        [void]$Salamander.ui.MessageBox(
            [string]$strings.strings.notAvailable,
            [string]$strings.strings.errorTitle, 'OK', 'Error')
    }
    return
}

if ($handler -ne 'listFonts') { return }

$fontDirectories = @(
    (Join-Path $env:WINDIR 'Fonts'),
    (Join-Path $env:LOCALAPPDATA 'Microsoft\Windows\Fonts')
) | Where-Object { Test-Path -LiteralPath $_ -PathType Container }
$registries = @(
    'Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts',
    'Registry::HKEY_CURRENT_USER\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts'
)
$items = New-Object 'System.Collections.Generic.List[hashtable]'
$seen = @{}
foreach ($registryPath in $registries) {
    if (-not (Test-Path -LiteralPath $registryPath)) { continue }
    $properties = Get-ItemProperty -LiteralPath $registryPath -ErrorAction SilentlyContinue
    foreach ($property in $properties.PSObject.Properties) {
        $value = [string]$property.Value
        if ([string]::IsNullOrWhiteSpace($value)) { continue }
        $path = if ([IO.Path]::IsPathRooted($value)) {
            $value
        } else {
            $candidate = $fontDirectories | ForEach-Object {
                Join-Path $_ $value
            } | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
                Select-Object -First 1
            if ($null -ne $candidate) { [string]$candidate } else { $value }
        }
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { continue }
        $key = $path.ToUpperInvariant()
        if ($seen.ContainsKey($key)) { continue }
        $seen[$key] = $true
        $style = [string]$property.Name
        $items.Add(@{
            id=(ConvertTo-FontId $path)
            name=$style
            compactName=$style
            directory=$false
            enabled=$true
            fileIcon=$path
            columns=@{style=$style; path=$path}
        })
    }
}
[void]$Salamander.file_system.AddItems(
    @($items | Sort-Object name, columns.path))
