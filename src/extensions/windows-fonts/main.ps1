# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Install dropped fonts and uninstall with a Yes/No dialog. | Delete and a copy from the other panel follow the Windows font folder. | | Grok 4.7 |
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

function Get-ObjectProperty {
    param($Object, [string]$Name)
    if ($null -eq $Object) { return $null }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function Get-RequestedValues {
    param([string]$Name)
    $values = New-Object System.Collections.Generic.List[string]
    foreach ($value in @(Get-ObjectProperty $Salamander.invocation $Name)) {
        $text = [string]$value
        if (-not [string]::IsNullOrWhiteSpace($text)) { $values.Add($text) }
    }
    $listPath = [string](Get-ObjectProperty $Salamander.invocation ($Name + 'List'))
    if (-not [string]::IsNullOrWhiteSpace($listPath) -and
        (Test-Path -LiteralPath $listPath -PathType Leaf)) {
        foreach ($line in @(Get-Content -LiteralPath $listPath -Encoding UTF8)) {
            if (-not [string]::IsNullOrWhiteSpace([string]$line)) { $values.Add([string]$line) }
        }
    }
    return ,$values
}

function Test-FontExtension {
    param([string]$Path)
    return ([IO.Path]::GetExtension([string]$Path) -match '^\.(ttf|otf|ttc|otc|fon)$')
}

function Get-UserFontDirectory {
    $root = [string]$env:LOCALAPPDATA
    if ([string]::IsNullOrWhiteSpace($root)) { return '' }
    return (Join-Path $root 'Microsoft\Windows\Fonts')
}

function Get-FontNative {
    try {
        if ($null -ne $script:FontNative) { return $script:FontNative }
    } catch {}
    try {
        $script:FontNative = Add-Type -Namespace OpenSamandarinFonts -Name Native -MemberDefinition @'
[DllImport("gdi32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern int AddFontResource(string fileName);
[DllImport("gdi32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern bool RemoveFontResource(string fileName);
[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern bool CopyFile(string existingFile, string newFile, bool failIfExists);
[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern bool DeleteFile(string fileName);
[DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
public static extern IntPtr SendMessageTimeout(IntPtr window, int message, IntPtr wParam, IntPtr lParam, int flags, int timeout, out IntPtr result);
'@ -PassThru
    } catch {
        $script:FontNative = [OpenSamandarinFonts.Native]
    }
    return $script:FontNative
}

function ConvertTo-ExtendedPath {
    param([string]$Path)
    $full = [IO.Path]::GetFullPath([string]$Path)
    if ($full.StartsWith('\\?\')) { return $full }
    if ($full.Length -lt 260) { return $full }
    if ($full.StartsWith('\\')) { return ('\\?\UNC\' + $full.Substring(2)) }
    return ('\\?\' + $full)
}

function Copy-FontFile {
    param([string]$Source, [string]$Destination)
    if ($Source.Length -ge 260 -or $Destination.Length -ge 260) {
        $native = Get-FontNative
        if (-not $native::CopyFile((ConvertTo-ExtendedPath $Source), (ConvertTo-ExtendedPath $Destination), $false)) {
            throw (New-Object ComponentModel.Win32Exception)
        }
        return
    }
    [IO.File]::Copy($Source, $Destination, $true)
}

function Remove-FontFile {
    param([string]$Path)
    if ($Path.Length -ge 260) {
        $native = Get-FontNative
        if (-not $native::DeleteFile((ConvertTo-ExtendedPath $Path))) {
            throw (New-Object ComponentModel.Win32Exception)
        }
        return
    }
    [IO.File]::Delete($Path)
}

function Send-FontChange {
    try {
        $native = Get-FontNative
        $result = [IntPtr]::Zero
        [void]$native::SendMessageTimeout(
            [IntPtr]0xffff, 0x001D, [IntPtr]::Zero, [IntPtr]::Zero, 2, 200, [ref]$result)
    } catch {}
}

function Get-FontFamilyNames {
    param([string]$Path)
    $names = New-Object System.Collections.Generic.List[string]
    try {
        Add-Type -AssemblyName System.Drawing
        $collection = New-Object System.Drawing.Text.PrivateFontCollection
        try {
            $collection.AddFontFile($Path)
            foreach ($family in @($collection.Families)) {
                $name = [string]$family.Name
                if (-not [string]::IsNullOrWhiteSpace($name)) { $names.Add($name) }
            }
        } finally { $collection.Dispose() }
    } catch {}
    if ($names.Count -eq 0) {
        $fallback = [IO.Path]::GetFileNameWithoutExtension([string]$Path)
        if (-not [string]::IsNullOrWhiteSpace($fallback)) { $names.Add($fallback) }
    }
    return ,$names
}

function Get-FontRegistrySuffix {
    param([string]$Extension)
    if ($Extension -match '^\.(otf|otc)$') { return ' (OpenType)' }
    return ' (TrueType)'
}

function Remove-FontRegistration {
    param([string]$Path)
    $full = ''
    $removed = $false
    try { $full = [IO.Path]::GetFullPath($Path) } catch { return $false }
    $key = [Microsoft.Win32.Registry]::CurrentUser.OpenSubKey(
        'SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts', $true)
    if ($null -eq $key) { return $false }
    try {
        foreach ($valueName in @($key.GetValueNames())) {
            $data = [string]$key.GetValue($valueName)
            if ([string]::IsNullOrWhiteSpace($data)) { continue }
            $candidate = $data
            try {
                $expanded = [Environment]::ExpandEnvironmentVariables($data)
                if ([IO.Path]::IsPathRooted($expanded)) {
                    $candidate = [IO.Path]::GetFullPath($expanded)
                }
            } catch {}
            if ([string]::Equals($candidate, $full, 'OrdinalIgnoreCase') -or
                [string]::Equals($data, $full, 'OrdinalIgnoreCase')) {
                $key.DeleteValue($valueName, $false)
                $removed = $true
            }
        }
    } finally { $key.Close() }
    return $removed
}

function Install-DroppedFont {
    param([string]$Source, [bool]$Move)
    if (-not (Test-FontExtension $Source)) { return 'not-font' }
    if (-not [IO.File]::Exists($Source)) { return 'missing' }
    $directory = Get-UserFontDirectory
    if ([string]::IsNullOrWhiteSpace($directory)) { return 'no-profile' }
    if (-not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $sourceFull = [IO.Path]::GetFullPath($Source)
    $destinationFull = [IO.Path]::GetFullPath((Join-Path $directory ([IO.Path]::GetFileName($sourceFull))))
    if (-not [string]::Equals($sourceFull, $destinationFull, 'OrdinalIgnoreCase')) {
        Copy-FontFile $sourceFull $destinationFull
    }
    $suffix = Get-FontRegistrySuffix ([IO.Path]::GetExtension($destinationFull))
    $key = [Microsoft.Win32.Registry]::CurrentUser.CreateSubKey(
        'SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts')
    if ($null -eq $key) { return 'registry' }
    try {
        foreach ($name in @(Get-FontFamilyNames $destinationFull)) {
            $valueName = [string]$name
            if (-not $valueName.EndsWith($suffix, [StringComparison]::OrdinalIgnoreCase)) {
                $valueName += $suffix
            }
            $key.SetValue($valueName, $destinationFull, [Microsoft.Win32.RegistryValueKind]::String)
        }
    } finally { $key.Close() }
    try {
        $native = Get-FontNative
        [void]$native::AddFontResource((ConvertTo-ExtendedPath $destinationFull))
    } catch {}
    if ($Move -and -not [string]::Equals($sourceFull, $destinationFull, 'OrdinalIgnoreCase')) {
        try { Remove-FontFile $sourceFull } catch {}
    }
    return ''
}

function Uninstall-InstalledFont {
    param([string]$Path)
    if ([string]::IsNullOrWhiteSpace($Path) -or -not [IO.File]::Exists($Path)) {
        return 'missing'
    }
    $full = [IO.Path]::GetFullPath($Path)
    $native = Get-FontNative
    $opened = ConvertTo-ExtendedPath $full
    try { [void]$native::RemoveFontResource($opened) } catch {}
    $userDirectory = Get-UserFontDirectory
    $windowsDirectory = ''
    if (-not [string]::IsNullOrWhiteSpace([string]$env:WINDIR)) {
        $windowsDirectory = [IO.Path]::GetFullPath((Join-Path $env:WINDIR 'Fonts'))
        if (-not $windowsDirectory.EndsWith('\')) { $windowsDirectory += '\' }
    }
    $userRoot = ''
    if (-not [string]::IsNullOrWhiteSpace($userDirectory)) {
        $userRoot = [IO.Path]::GetFullPath($userDirectory)
        if (-not $userRoot.EndsWith('\')) { $userRoot += '\' }
    }
    $owned = (-not [string]::IsNullOrWhiteSpace($userRoot) -and
            $full.StartsWith($userRoot, [StringComparison]::OrdinalIgnoreCase)) -or
        (-not [string]::IsNullOrWhiteSpace($windowsDirectory) -and
            $full.StartsWith($windowsDirectory, [StringComparison]::OrdinalIgnoreCase))
    if (-not $owned) {
        if (Remove-FontRegistration $full) { return '' }
        try { [void]$native::AddFontResource($opened) } catch {}
        return 'denied'
    }
    try { Remove-FontFile $full }
    catch {
        try { [void]$native::AddFontResource($opened) } catch {}
        return $_.Exception.Message
    }
    if ([IO.File]::Exists($full)) {
        try { [void]$native::AddFontResource($opened) } catch {}
        return 'denied'
    }
    [void](Remove-FontRegistration $full)
    return ''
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

if ($handler -eq 'deleteFonts') {
    $ids = @(Get-RequestedValues 'itemIds')
    if ($ids.Count -eq 0) {
        $focused = Get-ObjectProperty $Salamander.invocation 'item'
        $focusedId = [string](Get-ObjectProperty $focused 'id')
        if (-not [string]::IsNullOrWhiteSpace($focusedId)) { $ids = @($focusedId) }
    }
    $paths = New-Object System.Collections.Generic.List[string]
    foreach ($id in $ids) {
        $path = ConvertFrom-FontId ([string]$id)
        if (-not [string]::IsNullOrWhiteSpace($path)) { $paths.Add($path) }
    }
    if ($paths.Count -eq 0) { exit 1 }
    $lines = New-Object System.Collections.Generic.List[string]
    $shown = 0
    foreach ($path in $paths) {
        if ($shown -ge 12) { $lines.Add('...'); break }
        $lines.Add([IO.Path]::GetFileName($path))
        $shown++
    }
    $answer = [int]$Salamander.ui.MessageBox(
        ([string]::Format([string]$strings.strings.confirmDelete, $paths.Count,
            [string]::Join("`n", $lines.ToArray()))),
        [string]$strings.strings.errorTitle, 'YesNo', 'Question')
    if ($answer -ne 6) { exit 2 }
    $removed = 0
    $errors = New-Object System.Collections.Generic.List[string]
    foreach ($path in $paths) {
        $failure = ''
        try { $failure = [string](Uninstall-InstalledFont $path) }
        catch { $failure = $_.Exception.Message }
        if ([string]::IsNullOrWhiteSpace($failure)) { $removed++ }
        elseif ($errors.Count -lt 8) {
            $fileName = [IO.Path]::GetFileName($path)
            if ($failure -eq 'denied') {
                $errors.Add([string]::Format([string]$strings.strings.uninstallDenied, $fileName))
            } else {
                $reason = if ($failure -eq 'missing') { [string]$strings.strings.notAvailable } else { $failure }
                $errors.Add([string]::Format([string]$strings.strings.uninstallFailed, $fileName, $reason))
            }
        }
    }
    Send-FontChange
    if ($errors.Count -gt 0) {
        [void]$Salamander.ui.MessageBox(
            [string]::Join("`n", $errors.ToArray()),
            [string]$strings.strings.errorTitle, 'OK', 'Warning')
    }
    if ($removed -le 0) { exit 1 }
    exit 0
}

if ($handler -eq 'importFonts') {
    $move = [bool](Get-ObjectProperty $Salamander.invocation 'move')
    $paths = @(Get-RequestedValues 'sourcePaths')
    $installed = 0
    $errors = New-Object System.Collections.Generic.List[string]
    foreach ($path in $paths) {
        $failure = ''
        try { $failure = [string](Install-DroppedFont $path $move) }
        catch { $failure = $_.Exception.Message }
        if ([string]::IsNullOrWhiteSpace($failure)) { $installed++ }
        elseif ($errors.Count -lt 8) {
            $fileName = [IO.Path]::GetFileName([string]$path)
            if ($failure -eq 'not-font') {
                $errors.Add([string]::Format([string]$strings.strings.notAFont, $fileName))
            } else {
                $reason = if ($failure -eq 'missing') { [string]$strings.strings.notAvailable } else { $failure }
                $errors.Add([string]::Format([string]$strings.strings.installFailed, $fileName, $reason))
            }
        }
    }
    if ($installed -gt 0) { Send-FontChange }
    if ($installed -le 0 -and $errors.Count -eq 0) {
        $errors.Add([string]$strings.strings.nothingInstalled)
    }
    if ($errors.Count -gt 0) {
        [void]$Salamander.ui.MessageBox(
            [string]::Join("`n", $errors.ToArray()),
            [string]$strings.strings.errorTitle, 'OK',
            $(if ($installed -gt 0) { 'Warning' } else { 'Error' }))
    }
    if ($installed -le 0) { exit 1 }
    exit 0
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
