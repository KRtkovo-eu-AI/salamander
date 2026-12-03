# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Refresh font rows that are already listed. | A panel refresh updates families in place instead of clearing every row. | | Grok 4.7 |
# | 2026-12-03 | Publish font rows while the shell folder is still scanning. | The panel stayed empty until every family had been collected and sorted. | | Grok 4.7 |
# | 2026-12-03 | List the fonts shown by the Fonts control panel. | Registry property reads and one oversized batch left the panel empty. | | Grok 4.7 |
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

function Limit-Utf8Text {
    param([string]$Text, [int]$MaxBytes)
    $text = [string]$Text
    $encoding = [Text.Encoding]::UTF8
    if ($encoding.GetByteCount($text) -le $MaxBytes) { return $text }
    $bytes = $encoding.GetBytes($text)
    $count = [Math]::Min($MaxBytes, $bytes.Length)
    while ($count -gt 0 -and ($bytes[$count - 1] -band 0xC0) -eq 0x80) { $count-- }
    if ($count -le 0) { return '' }
    return $encoding.GetString($bytes, 0, $count)
}

function ConvertTo-PanelName {
    param([string]$Name, [string]$Fallback)
    $text = [string]$Name
    if ([string]::IsNullOrWhiteSpace($text)) { $text = [string]$Fallback }
    $text = ($text -replace '[\\/]', ' ' -replace '\s+', ' ').Trim()
    if ([string]::IsNullOrWhiteSpace($text) -or $text -eq '.' -or $text -eq '..') {
        $text = 'font'
    }
    return (Limit-Utf8Text $text 1023)
}

function Get-FontAliasPath {
    $root = $env:LOCALAPPDATA
    if ([string]::IsNullOrWhiteSpace($root)) { return '' }
    return (Join-Path $root 'Open Samandarin\windows-fonts\aliases.json')
}

function Read-FontAliases {
    $path = Get-FontAliasPath
    $map = @{}
    if ([string]::IsNullOrWhiteSpace($path) -or -not (Test-Path -LiteralPath $path -PathType Leaf)) {
        return $map
    }
    try {
        $parsed = Get-Content -LiteralPath $path -Raw -Encoding UTF8 | ConvertFrom-Json
        foreach ($property in $parsed.PSObject.Properties) {
            $map[$property.Name] = [string]$property.Value
        }
    } catch {}
    return $map
}

function Save-FontAliases {
    param([hashtable]$Aliases)
    if ($Aliases.Count -eq 0) { return }
    $path = Get-FontAliasPath
    if ([string]::IsNullOrWhiteSpace($path)) { return }
    $directory = [IO.Path]::GetDirectoryName($path)
    if (-not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $existing = Read-FontAliases
    foreach ($key in $Aliases.Keys) { $existing[$key] = [string]$Aliases[$key] }
    $json = $existing | ConvertTo-Json -Compress
    $temporary = $path + '.tmp'
    [IO.File]::WriteAllText($temporary, $json, (New-Object Text.UTF8Encoding $false))
    if (Test-Path -LiteralPath $path) {
        [IO.File]::Replace($temporary, $path, $null)
    } else {
        [IO.File]::Move($temporary, $path)
    }
}

function ConvertTo-FontId {
    param([string]$Path, [hashtable]$Aliases)
    $bytes = [Text.Encoding]::UTF8.GetBytes([string]$Path)
    $encoded = [Convert]::ToBase64String($bytes).TrimEnd('=').Replace('+', '-').Replace('/', '_')
    $id = 'font-' + $encoded
    if ([Text.Encoding]::UTF8.GetByteCount($id) -le 255) { return $id }
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        $hash = ([BitConverter]::ToString($sha.ComputeHash($bytes))).Replace('-', '').ToLowerInvariant()
    } finally {
        $sha.Dispose()
    }
    $Aliases[$hash] = [string]$Path
    return ('fonth-' + $hash)
}

function ConvertFrom-FontId {
    param([string]$ItemId)
    if ($ItemId -match '^fonth-([0-9a-f]{64})$') {
        $aliases = Read-FontAliases
        if ($aliases.ContainsKey($Matches[1])) { return [string]$aliases[$Matches[1]] }
        return ''
    }
    if ($ItemId -notmatch '^font-(.+)$') { return '' }
    $encoded = $Matches[1].Replace('-', '+').Replace('_', '/')
    while (($encoded.Length % 4) -ne 0) { $encoded += '=' }
    try { return [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($encoded)) }
    catch { return '' }
}

function ConvertTo-FontDisplayName {
    param([string]$RegistryName)
    $name = [string]$RegistryName
    foreach ($suffix in @(
            ' (TrueType Collection)', ' (TrueType)', ' (OpenType)',
            ' (All res)', ' (VGA res)', ' (Raster Font)', ' (Raster)')) {
        if ($name.EndsWith($suffix, [StringComparison]::OrdinalIgnoreCase)) {
            return $name.Substring(0, $name.Length - $suffix.Length).Trim()
        }
    }
    return $name.Trim()
}

function Resolve-FontFile {
    param([string]$Value, [string[]]$Directories)
    $text = [Environment]::ExpandEnvironmentVariables([string]$Value).Trim()
    if ([string]::IsNullOrWhiteSpace($text)) { return '' }
    $candidates = New-Object System.Collections.Generic.List[string]
    if ([IO.Path]::IsPathRooted($text)) { $candidates.Add($text) }
    else {
        foreach ($directory in $Directories) {
            if (-not [string]::IsNullOrWhiteSpace($directory)) {
                $candidates.Add((Join-Path $directory $text))
            }
        }
    }
    foreach ($candidate in $candidates) {
        try {
            if ([IO.File]::Exists($candidate)) { return [IO.Path]::GetFullPath($candidate) }
        } catch {}
    }
    return ''
}

function Add-FontRecord {
    param($Records, [string]$Path, [string]$Name, [string]$Source)
    if ([string]::IsNullOrWhiteSpace($Path)) { return }
    try { $fullPath = [IO.Path]::GetFullPath($Path) } catch { return }
    if (-not [IO.File]::Exists($fullPath)) { return }
    $key = $fullPath.ToUpperInvariant()
    $created = -not $Records.ContainsKey($key)
    if ($created) {
        $Records[$key] = [pscustomobject]@{
            Path = $fullPath
            ShellName = ''
            RegistryName = ''
        }
    }
    if ($Source -eq 'shell' -and -not [string]::IsNullOrWhiteSpace($Name)) {
        $Records[$key].ShellName = $Name
    } elseif ($Source -eq 'registry' -and [string]::IsNullOrWhiteSpace($Records[$key].RegistryName)) {
        $Records[$key].RegistryName = $Name
    }
    if ($created) { Queue-FontRecord $Records[$key] }
}

function Add-ShellFontFolder {
    param($Folder, $Records, [int]$Depth)
    if ($null -eq $Folder -or $Depth -gt 2) { return }
    $items = $null
    try { $items = $Folder.Items() } catch { return }
    if ($null -eq $items) { return }
    $count = 0
    try { $count = [int]$items.Count } catch { return }
    for ($index = 0; $index -lt $count; $index++) {
        try {
            $item = $items.Item($index)
            if ($null -eq $item) { continue }
            $isFolder = $false
            try { $isFolder = [bool]$item.IsFolder } catch {}
            if ($isFolder) {
                $child = $null
                try { $child = $item.GetFolder } catch {}
                Add-ShellFontFolder $child $Records ($Depth + 1)
                continue
            }
            $path = ''
            $name = ''
            try { $path = [string]$item.Path } catch {}
            try { $name = [string]$item.Name } catch {}
            Add-FontRecord $Records $path $name 'shell'
        } catch {}
    }
}

function Get-ShellFontRecords {
    param($Records)
    try {
        $shell = New-Object -ComObject Shell.Application
        # CSIDL_FONTS is the Control Panel Fonts folder.
        Add-ShellFontFolder ($shell.NameSpace(20)) $Records 0
    } catch {}
}

function Get-RegistryFontRecords {
    param($Records, [string[]]$Directories)
    $hives = @(
        [Microsoft.Win32.RegistryHive]::LocalMachine,
        [Microsoft.Win32.RegistryHive]::CurrentUser
    )
    foreach ($hive in $hives) {
        $base = $null
        $key = $null
        try {
            $base = [Microsoft.Win32.RegistryKey]::OpenBaseKey(
                $hive, [Microsoft.Win32.RegistryView]::Registry64)
            $key = $base.OpenSubKey('SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts')
            if ($null -eq $key) { continue }
            foreach ($valueName in @($key.GetValueNames())) {
                if ([string]::IsNullOrWhiteSpace($valueName)) { continue }
                $data = $key.GetValue($valueName)
                if ($data -isnot [string]) { continue }
                $path = Resolve-FontFile $data $Directories
                Add-FontRecord $Records $path (ConvertTo-FontDisplayName $valueName) 'registry'
            }
        } catch {
        } finally {
            if ($null -ne $key) { $key.Dispose() }
            if ($null -ne $base) { $base.Dispose() }
        }
    }
}

function Get-InactiveFontNames {
    $inactive = @{}
    $base = $null
    $key = $null
    try {
        $base = [Microsoft.Win32.RegistryKey]::OpenBaseKey(
            [Microsoft.Win32.RegistryHive]::CurrentUser,
            [Microsoft.Win32.RegistryView]::Registry64)
        $key = $base.OpenSubKey('SOFTWARE\Microsoft\Windows NT\CurrentVersion\Font Management')
        if ($null -eq $key) { return $inactive }
        $value = $key.GetValue('Inactive Fonts')
        foreach ($entry in @($value)) {
            $text = [string]$entry
            if ([string]::IsNullOrWhiteSpace($text)) { continue }
            $inactive[$text.ToUpperInvariant()] = $true
            try {
                $inactive[([IO.Path]::GetFileName($text)).ToUpperInvariant()] = $true
            } catch {}
        }
    } catch {
    } finally {
        if ($null -ne $key) { $key.Dispose() }
        if ($null -ne $base) { $base.Dispose() }
    }
    return $inactive
}

function Test-FontVisible {
    param([string]$Path, [hashtable]$Inactive)
    try {
        $attributes = [IO.File]::GetAttributes($Path)
        if (($attributes -band [IO.FileAttributes]::Hidden) -ne 0) { return $false }
    } catch {}
    $leaf = ''
    try { $leaf = [IO.Path]::GetFileName($Path).ToUpperInvariant() } catch { return $true }
    if ($Inactive.ContainsKey($leaf)) { return $false }
    if ($Inactive.ContainsKey($Path.ToUpperInvariant())) { return $false }
    return $true
}

function Select-FontName {
    param($Record)
    $fileName = ''
    try { $fileName = [IO.Path]::GetFileName($Record.Path) } catch {}
    $shellName = [string]$Record.ShellName
    $shellIsFile = -not [string]::IsNullOrWhiteSpace($fileName) -and
        [string]::Equals($shellName, $fileName, [StringComparison]::OrdinalIgnoreCase)
    if (-not $shellIsFile -and -not [string]::IsNullOrWhiteSpace($shellName)) {
        return $shellName
    }
    if (-not [string]::IsNullOrWhiteSpace([string]$Record.RegistryName)) {
        return [string]$Record.RegistryName
    }
    if (-not [string]::IsNullOrWhiteSpace($shellName)) { return $shellName }
    return [IO.Path]::GetFileNameWithoutExtension($Record.Path)
}

function Submit-PanelItems {
    param($Items)
    $batch = New-Object System.Collections.Generic.List[hashtable]
    foreach ($item in @($Items)) {
        $batch.Add($item)
        if ($batch.Count -ge 32) {
            [void]$Salamander.file_system.UpdateItems($batch.ToArray())
            $batch.Clear()
        }
    }
    if ($batch.Count -eq 1) {
        $only = $batch[0]
        [void]$Salamander.file_system.AddItem([string]$only.id, [string]$only.name, @{
            compactName = [string]$only.compactName
            directory = $false
            enabled = $true
            icon = 'icon.svg'
            iconDark = 'icon-dark.svg'
            columns = $only.columns
        })
    } elseif ($batch.Count -gt 1) {
        [void]$Salamander.file_system.UpdateItems($batch.ToArray())
    }
}

function Queue-FontRecord {
    param($Record)
    if ($null -eq $script:FontQueue -or $null -eq $Record) { return }
    $key = ''
    try { $key = ([string]$Record.Path).ToUpperInvariant() } catch { return }
    if ([string]::IsNullOrWhiteSpace($key) -or $script:FontQueued.ContainsKey($key)) { return }
    if (-not (Test-FontVisible $Record.Path $script:FontInactive)) { return }
    $displayName = ConvertTo-PanelName (Select-FontName $Record) $Record.Path
    $id = ConvertTo-FontId $Record.Path $script:FontAliases
    if ([Text.Encoding]::UTF8.GetByteCount($id) -gt 255) { return }
    $script:FontQueued[$key] = $true
    $pathText = Limit-Utf8Text ([string]$Record.Path) 1023
    $script:FontQueue.Add(@{
        id = $id
        name = $displayName
        compactName = $displayName
        directory = $false
        enabled = $true
        icon = 'icon.svg'
        iconDark = 'icon-dark.svg'
        columns = @{ style = $displayName; path = $pathText }
    })
    if ($script:FontQueue.Count -ge 32) { Submit-FontQueue }
}

function Submit-FontQueue {
    if ($null -eq $script:FontQueue -or $script:FontQueue.Count -eq 0) { return }
    Submit-PanelItems @($script:FontQueue.ToArray())
    $script:FontQueue.Clear()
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

$script:FontQueue = $null
$script:FontQueued = @{}
$script:FontInactive = @{}
$script:FontAliases = @{}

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

$fontDirectories = New-Object System.Collections.Generic.List[string]
if (-not [string]::IsNullOrWhiteSpace([string]$env:WINDIR)) {
    $fontDirectories.Add((Join-Path $env:WINDIR 'Fonts'))
}
if (-not [string]::IsNullOrWhiteSpace([string]$env:LOCALAPPDATA)) {
    $fontDirectories.Add((Join-Path $env:LOCALAPPDATA 'Microsoft\Windows\Fonts'))
}
$script:FontInactive = Get-InactiveFontNames
$script:FontAliases = @{}
$script:FontQueued = @{}
$script:FontQueue = New-Object System.Collections.Generic.List[hashtable]
$records = @{}
# Registry names are ready immediately. The shell Fonts folder is the slow
# part, and it only adds families that were not already published.
Get-RegistryFontRecords $records $fontDirectories
Get-ShellFontRecords $records
Submit-FontQueue
try { Save-FontAliases $script:FontAliases } catch {}
$script:FontQueue = $null
