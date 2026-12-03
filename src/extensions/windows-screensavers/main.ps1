# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | List every screensaver Change Screen Saver can offer. | Third-party savers live beside System32, in Windows, and in the selected saver's folder. | | Grok 4.7 |
# | 2026-12-03 | Launch screensaver preview with CreateProcess. | ShellExecute followed the file association and opened the saver in Notepad. | | Grok 4.7 |
# | 2026-12-03 | Use the Change Screen Saver titles and native System32 list. | File names omitted localized titles such as Blank, 3D Text, and Photos. | | Grok 4.7 |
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
    $text = $text -replace '&(?!&)', '' -replace '&&', '&'
    $text = ($text -replace '[\\/]', ' ' -replace '\s+', ' ').Trim()
    if ([string]::IsNullOrWhiteSpace($text) -or $text -eq '.' -or $text -eq '..') {
        $text = 'screensaver'
    }
    return (Limit-Utf8Text $text 1023)
}

function Initialize-ScreensaverTitleReader {
    if ($null -ne ('OpenSamandarin.WindowsScreensavers.Title' -as [type])) { return }
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;

namespace OpenSamandarin.WindowsScreensavers
{
    public static class Title
    {
        const uint LoadAsDataFile = 0x2;
        const uint LoadAsImageResource = 0x20;

        [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        static extern IntPtr LoadLibraryEx(string fileName, IntPtr file, uint flags);

        [DllImport("kernel32.dll", SetLastError = true)]
        static extern bool FreeLibrary(IntPtr module);

        [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
        static extern int LoadString(IntPtr instance, uint id, StringBuilder buffer, int bufferMax);

        public static string Read(string path)
        {
            IntPtr module = LoadLibraryEx(path, IntPtr.Zero, LoadAsDataFile | LoadAsImageResource);
            if (module == IntPtr.Zero) return "";
            try
            {
                StringBuilder buffer = new StringBuilder(1024);
                int copied = LoadString(module, 1, buffer, buffer.Capacity);
                return copied > 0 ? buffer.ToString() : "";
            }
            finally
            {
                FreeLibrary(module);
            }
        }
    }
}
'@ -Language CSharp
}

function Get-ScreensaverTitle {
    param([string]$Path)
    $fileName = [IO.Path]::GetFileName($Path)
    $directory = [IO.Path]::GetDirectoryName($Path)
    $culture = [Globalization.CultureInfo]::CurrentUICulture
    foreach ($tag in @($culture.Name, $culture.TwoLetterISOLanguageName)) {
        if ([string]::IsNullOrWhiteSpace($tag)) { continue }
        $mui = Join-Path (Join-Path $directory $tag) ($fileName + '.mui')
        if (-not [IO.File]::Exists($mui)) { continue }
        try {
            $localized = [OpenSamandarin.WindowsScreensavers.Title]::Read($mui)
            if (-not [string]::IsNullOrWhiteSpace($localized)) { return $localized.Trim() }
        } catch {}
    }
    try {
        $embedded = [OpenSamandarin.WindowsScreensavers.Title]::Read($Path)
        if (-not [string]::IsNullOrWhiteSpace($embedded)) { return $embedded.Trim() }
    } catch {}
    try {
        $description = [Diagnostics.FileVersionInfo]::GetVersionInfo($Path).FileDescription
        if (-not [string]::IsNullOrWhiteSpace($description)) { return $description.Trim() }
    } catch {}
    return [IO.Path]::GetFileNameWithoutExtension($Path)
}

function Get-ScreensaverAliasPath {
    $root = $env:LOCALAPPDATA
    if ([string]::IsNullOrWhiteSpace($root)) { return '' }
    return (Join-Path $root 'Open Samandarin\windows-screensavers\aliases.json')
}

function Read-ScreensaverAliases {
    $path = Get-ScreensaverAliasPath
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

function Save-ScreensaverAliases {
    param([hashtable]$Aliases)
    if ($Aliases.Count -eq 0) { return }
    $path = Get-ScreensaverAliasPath
    if ([string]::IsNullOrWhiteSpace($path)) { return }
    $directory = [IO.Path]::GetDirectoryName($path)
    if (-not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $existing = Read-ScreensaverAliases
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

function ConvertTo-ScreensaverId {
    param([string]$Path, [bool]$HasSettings = $false, [hashtable]$Aliases)
    $prefix = if ($HasSettings) { 'scr-settings-' } else { 'scr-' }
    $encoded = [Convert]::ToBase64String(
        [Text.Encoding]::UTF8.GetBytes($Path)).TrimEnd('=').Replace('+', '-').Replace('/', '_')
    $id = $prefix + $encoded
    if ([Text.Encoding]::UTF8.GetByteCount($id) -le 255) { return $id }
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        $hash = ([BitConverter]::ToString($sha.ComputeHash(
            [Text.Encoding]::UTF8.GetBytes($Path)))).Replace('-', '').ToLowerInvariant()
    } finally {
        $sha.Dispose()
    }
    if ($null -ne $Aliases) { $Aliases[$hash] = [string]$Path }
    return ($prefix + 'h' + $hash)
}

function ConvertFrom-ScreensaverId {
    param([string]$ItemId)
    if ($ItemId -match '^scr(?:-settings)?-h([0-9a-f]{64})$') {
        $aliases = Read-ScreensaverAliases
        if ($aliases.ContainsKey($Matches[1])) { return [string]$aliases[$Matches[1]] }
        return ''
    }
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

function Get-ScreensaverIdentity {
    param([string]$Path)
    $full = [IO.Path]::GetFullPath($Path)
    return (($full -replace '(?i)\\Sysnative\\', '\System32\').ToUpperInvariant())
}

function Get-NativeSystem32 {
    $sysnative = Join-Path $env:WINDIR 'Sysnative'
    if (-not [Environment]::Is64BitProcess -and (Test-Path -LiteralPath $sysnative -PathType Container)) {
        return $sysnative
    }
    return (Join-Path $env:WINDIR 'System32')
}

function ConvertTo-ScreensaverLaunchPath {
    param([string]$Path)
    if ([Environment]::Is64BitProcess) { return $Path }
    # A 32-bit host is redirected from System32 into SysWOW64, which is not the
    # directory Change Screen Saver enumerates.
    return ($Path -replace '(?i)\\System32\\', '\Sysnative\')
}

function Add-ScreensaverFiles {
    param($Files, $KnownNames, [string]$Directory)
    if ([string]::IsNullOrWhiteSpace($Directory)) { return }
    if (-not (Test-Path -LiteralPath $Directory -PathType Container)) { return }
    # Change Screen Saver keeps the first copy of a file name. System32 is
    # added before SysWOW64, so a 32-bit twin of a system saver stays hidden
    # while a third-party saver that exists only in SysWOW64 is kept.
    foreach ($file in @(Get-ChildItem -LiteralPath $Directory -Filter '*.scr' -File -Force -ErrorAction SilentlyContinue)) {
        $leaf = $file.Name.ToUpperInvariant()
        if ($KnownNames.ContainsKey($leaf)) { continue }
        $KnownNames[$leaf] = $true
        $Files.Add([string]$file.FullName)
    }
}

function Add-ConfiguredScreensaver {
    param($Files, $KnownNames, [string]$Path)
    if ([string]::IsNullOrWhiteSpace($Path)) { return }
    $full = ''
    try {
        if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return }
        $full = (Get-Item -LiteralPath $Path).FullName
    } catch { return }
    $directory = [IO.Path]::GetDirectoryName($full)
    Add-ScreensaverFiles $Files $KnownNames $directory
    $leaf = [IO.Path]::GetFileName($full).ToUpperInvariant()
    if ($KnownNames.ContainsKey($leaf)) { return }
    $KnownNames[$leaf] = $true
    $Files.Add($full)
}

function Add-ConfiguredScreensaverKeys {
    param($Files, $KnownNames)
    $locations = @(
        @([Microsoft.Win32.RegistryHive]::CurrentUser, 'Control Panel\Desktop'),
        @([Microsoft.Win32.RegistryHive]::CurrentUser, 'Software\Policies\Microsoft\Windows\Control Panel\Desktop'),
        @([Microsoft.Win32.RegistryHive]::LocalMachine, 'SOFTWARE\Policies\Microsoft\Windows\Control Panel\Desktop')
    )
    foreach ($view in @([Microsoft.Win32.RegistryView]::Registry64, [Microsoft.Win32.RegistryView]::Default)) {
        foreach ($location in $locations) {
            $base = $null
            $key = $null
            try {
                $base = [Microsoft.Win32.RegistryKey]::OpenBaseKey($location[0], $view)
                $key = $base.OpenSubKey([string]$location[1])
                if ($null -eq $key) { continue }
                Add-ConfiguredScreensaver $Files $KnownNames ([string]$key.GetValue('SCRNSAVE.EXE'))
            } catch {
            } finally {
                if ($null -ne $key) { $key.Dispose() }
                if ($null -ne $base) { $base.Dispose() }
            }
        }
    }
}

function Start-ScreensaverVerb {
    param([string]$Path, [string]$Verb, $Strings)
    try {
        $arguments = if ($Verb -eq 'preview') { '/s' } else { '/c' }
        # CreateProcess runs the saver itself. ShellExecute would honor a
        # document association and open the .scr file in an editor.
        $start = New-Object System.Diagnostics.ProcessStartInfo
        $start.FileName = $Path
        $start.Arguments = $arguments
        $start.UseShellExecute = $false
        $directory = [IO.Path]::GetDirectoryName($Path)
        if (-not [string]::IsNullOrWhiteSpace($directory)) {
            $start.WorkingDirectory = $directory
        }
        $process = [Diagnostics.Process]::Start($start)
        if ($null -eq $process) { throw 'The screensaver process did not start.' }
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

try { Initialize-ScreensaverTitleReader } catch {}
$seen = @{}
$aliases = @{}
$files = New-Object System.Collections.Generic.List[string]
$knownNames = @{}
Add-ScreensaverFiles $files $knownNames (Get-NativeSystem32)
Add-ScreensaverFiles $files $knownNames ([string]$env:WINDIR)
Add-ScreensaverFiles $files $knownNames ([IO.Path]::Combine([string]$env:WINDIR, 'SysWOW64'))
Add-ConfiguredScreensaverKeys $files $knownNames

$items = New-Object System.Collections.Generic.List[object]
foreach ($filePath in $files) {
    try {
        $fullPath = ConvertTo-ScreensaverLaunchPath ([IO.Path]::GetFullPath($filePath))
    } catch { continue }
    $key = Get-ScreensaverIdentity $fullPath
    if ($seen.ContainsKey($key)) { continue }
    $seen[$key] = $true
    $title = ''
    try { $title = Get-ScreensaverTitle $fullPath } catch {}
    $displayName = ConvertTo-PanelName $title ([IO.Path]::GetFileNameWithoutExtension($fullPath))
    $hasSettings = $false
    try { $hasSettings = Test-ScreensaverSettings $fullPath } catch {}
    $id = ConvertTo-ScreensaverId $fullPath $hasSettings $aliases
    if ([Text.Encoding]::UTF8.GetByteCount($id) -gt 255) { continue }
    $items.Add([pscustomobject]@{
        id = $id
        name = $displayName
        path = $fullPath
    })
}
try { Save-ScreensaverAliases $aliases } catch {}
$ordered = @($items | Sort-Object @{ Expression = { [string]$_.name } }, @{ Expression = { [string]$_.path } })
$panelItems = New-Object System.Collections.Generic.List[hashtable]
foreach ($item in $ordered) {
    $panelItems.Add(@{
        id = [string]$item.id
        name = [string]$item.name
        compactName = [string]$item.name
        directory = $false
        enabled = $true
        fileIcon = [string]$item.path
        columns = @{ path = (Limit-Utf8Text ([string]$item.path) 1023) }
    })
}
if ($panelItems.Count -eq 1) {
    $only = $panelItems[0]
    [void]$Salamander.file_system.AddItem([string]$only.id, [string]$only.name, @{
        compactName = [string]$only.compactName
        directory = $false
        enabled = $true
        fileIcon = [string]$only.fileIcon
        columns = $only.columns
    })
} elseif ($panelItems.Count -gt 1) {
    [void]$Salamander.file_system.AddItems($panelItems.ToArray())
}
