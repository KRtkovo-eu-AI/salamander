# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-08 | Delete extra copies through the file progress dialog. | Shift+Delete follows the recycle setting, and the delete shows the native progress. | | Grok 4.7 |
# | 2026-12-07 | Enforce the hash selection limit while configuring. | Prevent an empty selection and disable unchecked choices at the maximum. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-07 | Add stored hash selection and a compact configuration dialog. | Users can choose the scan algorithms and see the active hashing engine. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-05 | Refresh scan results after the queued action completes. | The list worker could race the scan action's final storage writes. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-05 | Refresh the originating panel and add result reset actions. | The file-operation refresh command did not reload the virtual Same Files view. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Show localized file-count progress through listing, hashing, and matching. | Users need visible phase details before the scanner knows the total byte count. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Hide transfer-only status text during duplicate scans. | The native dialog should not imply that scan bytes are being copied. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Show native file-type icons on duplicate results. | The filesystem rows can render PNGs returned by Salamatrix icon lookup. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | List every duplicate copy in the results panel. | One group row showed a single file name and the next refresh replaced it with another copy. | | Grok 4.7 |
# | 2026-12-03 | Drive the scan with the copy progress dialog. | The search has to show the current file, both bars, pause, and minimize. | | Grok 4.7 |
# | 2026-12-03 | Keep the search result in Salamatrix storage. | The scan cache was a private AppData folder instead of the extension store. | | Grok 4.7 |
# | 2026-12-03 | Delete copies through the Salamatrix file operation. | The native delete already shows progress and files that are in use. | | Grok 4.7 |
# | 2026-12-03 | Show file progress and finish protected or locked files. | The search froze, and a status-file lock cancelled the result. | | Grok 4.7 |
# | 2026-12-03 | Open a native folder dialog and read the other panel. | The prompt row opened Explorer, and Scan other panel ignored a disk folder. | | Grok 4.7 |
# | 2026-12-03 | Browse duplicate files from a Salamatrix panel. | Folder search, Explorer, and delete keep the Same Files rules. | | Grok 4.7 |
# | 2026-12-04 | Let the scanner own initial result writes and require a cancellable progress dialog. | A parent-scope writer failed at startup, and missing progress disabled cancellation. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Keep scanner storage writes inside the scan script. | Parent-scope callbacks could not resolve main-script functions after scan startup. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Refresh results once the background scan is done. | Periodic list executions raced the scan's native progress dialog and froze the host. | | OpenAI GPT-6 Luna Pro |
Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'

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

function Get-SameFilesResource {
    param([string]$Locale)
    foreach ($candidate in @($Locale, ($Locale -split '-')[0], 'en')) {
        if ([string]::IsNullOrWhiteSpace($candidate)) { continue }
        $path = Join-Path $PSScriptRoot "locales\$candidate.json"
        if (Test-Path -LiteralPath $path -PathType Leaf) {
            $resource = Get-Content -LiteralPath $path -Raw -Encoding UTF8 | ConvertFrom-Json
            if ($null -ne $resource.strings) { return $resource }
        }
    }
    throw 'The English localization resource is missing.'
}

function Get-ObjectProperty {
    param($Object, [string]$Name)
    if ($null -eq $Object) { return $null }
    if ($Object -is [hashtable]) {
        if ($Object.ContainsKey($Name)) { return $Object[$Name] }
        return $null
    }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function ConvertTo-ItemArray {
    param($Value)
    if ($null -eq $Value) { return ,@() }
    if ($Value -is [string] -or $Value -is [System.Management.Automation.PSCustomObject]) {
        return ,$Value
    }
    if ($Value -is [System.Array]) { return ,$Value }
    if ($Value -is [System.Collections.IEnumerable]) {
        $copy = New-Object System.Collections.Generic.List[object]
        foreach ($entry in $Value) { $copy.Add($entry) }
        return ,$copy.ToArray()
    }
    return ,$Value
}

function Get-Number {
    param($Value)
    if ($null -eq $Value -or [string]::IsNullOrWhiteSpace([string]$Value)) { return [int64]0 }
    try { return [int64]$Value } catch { return [int64]0 }
}

function Format-Text {
    param([string]$Template, [object[]]$Arguments)
    if ($null -eq $Arguments -or $Arguments.Count -eq 0) { return [string]$Template }
    return [string]::Format([string]$Template, $Arguments)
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

function Limit-Utf8Tail {
    param([string]$Text, [int]$MaxBytes)
    $encoding = [Text.Encoding]::UTF8
    $text = [string]$Text
    if ($encoding.GetByteCount($text) -le $MaxBytes) { return $text }
    $budget = $MaxBytes - 3
    if ($budget -le 0) { return '...' }
    $bytes = $encoding.GetBytes($text)
    $start = $bytes.Length - $budget
    if ($start -lt 0) { $start = 0 }
    while ($start -lt $bytes.Length -and ($bytes[$start] -band 0xC0) -eq 0x80) { $start++ }
    if ($start -ge $bytes.Length) { return '...' }
    return '...' + $encoding.GetString($bytes, $start, $bytes.Length - $start)
}

function ConvertTo-PanelName {
    param([string]$Name, [string]$Fallback)
    $text = [string]$Name
    if ([string]::IsNullOrWhiteSpace($text)) { $text = [string]$Fallback }
    $text = ($text -replace '[\\/]', ' ' -replace '\s+', ' ').Trim()
    if ([string]::IsNullOrWhiteSpace($text) -or $text -eq '.' -or $text -eq '..') {
        $text = [string]$Fallback
    }
    if ([string]::IsNullOrWhiteSpace($text) -or $text -eq '.' -or $text -eq '..') {
        $text = 'file'
    }
    return (Limit-Utf8Text $text 1023)
}

function Add-UniqueName {
    param([string]$Name, $Used)
    $base = ConvertTo-PanelName $Name 'file'
    $candidate = $base
    $suffixNumber = 2
    while ($Used.ContainsKey($candidate)) {
        $suffix = ' (' + $suffixNumber.ToString([Globalization.CultureInfo]::InvariantCulture) + ')'
        $budget = 1023 - [Text.Encoding]::UTF8.GetByteCount($suffix)
        if ($budget -lt 1) { $budget = 1 }
        $candidate = (Limit-Utf8Text $base $budget) + $suffix
        $suffixNumber++
        if ($suffixNumber -gt 10000) { break }
    }
    $Used[$candidate] = $true
    return $candidate
}

function ConvertTo-StoredPath {
    param([string]$Path)
    $path = [string]$Path
    if ($path.StartsWith('\\?\UNC\')) { return '\\' + $path.Substring(8) }
    if ($path.StartsWith('\\?\')) { return $path.Substring(4) }
    return $path
}

function ConvertTo-ExtendedPath {
    param([string]$Path)
    $path = ConvertTo-StoredPath $Path
    if ($path.StartsWith('\\?\')) { return $path }
    if ($path.StartsWith('\\')) { return '\\?\UNC\' + $path.Substring(2) }
    return '\\?\' + $path
}

function Get-ExtensionStorage {
    if (-not (Test-Path variable:Salamander)) { return $null }
    return (Get-ObjectProperty $Salamander 'storage')
}

function Get-StorageText {
    param([string]$Key)
    $storage = Get-ExtensionStorage
    if ($null -eq $storage) { return '' }
    try { return [string]$storage.Get($Key, '') } catch { return '' }
}

function Set-StorageValue {
    param([string]$Key, $Value)
    $storage = Get-ExtensionStorage
    if ($null -eq $storage) { return $false }
    try { $storage.Set($Key, $Value); return $true } catch { return $false }
}

$script:SupportedHashAlgorithms = @('CRC32', 'MD5', 'SHA1', 'SHA256', 'SHA512')
$script:DefaultHashAlgorithms = @('SHA256', 'SHA512')

function Get-ConfiguredHashAlgorithms {
    $stored = [string](Get-StorageText 'hash.algorithms')
    if ([string]::IsNullOrWhiteSpace($stored)) {
        return $script:DefaultHashAlgorithms
    }
    $requested = @($stored.Split(','))
    if ($requested.Count -lt 1 -or $requested.Count -gt 2) {
        return $script:DefaultHashAlgorithms
    }
    $requestedNames = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    foreach ($name in $requested) {
        $trimmed = ([string]$name).Trim()
        if ([string]::IsNullOrWhiteSpace($trimmed) -or
            -not $requestedNames.Add($trimmed) -or
            $script:SupportedHashAlgorithms -notcontains $trimmed.ToUpperInvariant()) {
            return $script:DefaultHashAlgorithms
        }
    }
    $selected = New-Object System.Collections.Generic.List[string]
    foreach ($algorithm in $script:SupportedHashAlgorithms) {
        if ($requestedNames.Contains($algorithm)) { $selected.Add($algorithm) }
    }
    if ($selected.Count -lt 1 -or $selected.Count -gt 2) {
        return $script:DefaultHashAlgorithms
    }
    return $selected.ToArray()
}

function Get-SameFilesHashEngine {
    param($Text)
    $checksumApi = Get-ObjectProperty $Salamander 'checksum'
    if ($null -eq $checksumApi) { return [string]$Text.scriptEngine }
    try {
        $info = $checksumApi.Algorithms()
        if ([string](Get-ObjectProperty $info 'provider') -eq 'checksum') {
            return [string]$Text.checksumEngine
        }
    } catch {}
    return [string]$Text.scriptEngine
}

function Show-HashConfiguration {
    param($Text)
    if (Test-ScanRunning (Read-ScanStatus)) {
        Show-SameFilesMessage $Text ([string]$Text.busy) 'Information'
        return
    }

    $selection = @(Get-ConfiguredHashAlgorithms)
    $dialog = $null
    $chosen = New-Object System.Collections.Generic.List[string]
    try {
        $dialog = $Salamander.ui.Dialog(
            [string]$Text.errorTitle, 360, 158, $false)
        $dialog.AddControl('label', 'hint', [string]$Text.hashConfigHint,
            $false, $false, 0, @{x = 8; y = 7; width = 344; height = 22})
        $engineText = Format-Text ([string]$Text.hashEngine) @(
            (Get-SameFilesHashEngine $Text))
        $dialog.AddControl('label', 'engine', $engineText,
            $false, $false, 0, @{x = 8; y = 31; width = 344; height = 14})

        $controlIds = New-Object System.Collections.Generic.List[string]
        for ($index = 0; $index -lt $script:SupportedHashAlgorithms.Count; $index++) {
            $algorithm = [string]$script:SupportedHashAlgorithms[$index]
            $controlId = 'algorithm' + $index.ToString(
                [Globalization.CultureInfo]::InvariantCulture)
            $controlIds.Add($controlId)
            $checked = $selection -contains $algorithm
            $x = if (($index % 2) -eq 0) { 8 } else { 184 }
            $y = [int](53 + ([Math]::Floor($index / 2) * 18))
            $dialog.AddControl('checkbox', $controlId, $algorithm,
                $false, $checked, 0,
                @{x = $x; y = $y; width = 164; height = 14})
        }
        $dialog.AddControl('button', 'ok', [string]$Text.ok,
            $false, $false, 1, @{x = 192; y = 122; width = 72; height = 18},
            $false, $false, @{styleFlags = 0x100000})
        $dialog.AddControl('button', 'cancel', [string]$Text.cancel,
            $false, $false, 2, @{x = 272; y = 122; width = 72; height = 18})
        $dialog.SetCheckboxSelection($controlIds.ToArray(), 'ok', 1, 2)
        if ([int]$dialog.Show() -ne 1) { return }

        for ($index = 0; $index -lt $script:SupportedHashAlgorithms.Count; $index++) {
            $controlId = $controlIds[$index]
            $control = $dialog.Get($controlId)
            if ([bool](Get-ObjectProperty $control 'checked')) {
                $chosen.Add([string]$script:SupportedHashAlgorithms[$index])
            }
        }
    } finally {
        if ($null -ne $dialog) {
            try { $dialog.Close() } catch {}
        }
    }

    if ($chosen.Count -lt 1 -or $chosen.Count -gt 2) {
        Show-SameFilesMessage $Text ([string]$Text.hashConfigHint) 'Information'
        return
    }

    if (-not (Set-StorageValue 'hash.algorithms' ([string]::Join(',', $chosen.ToArray())))) {
        Show-SameFilesMessage $Text ([string]$Text.hashConfigSaveFailed) 'Error'
    }
}

function Remove-StorageValue {
    param([string]$Key)
    $storage = Get-ExtensionStorage
    if ($null -eq $storage) { return }
    try { [void]$storage.Remove($Key) } catch {}
}

function Write-StoredText {
    param([string]$Name, [string]$Text)
    $storage = Get-ExtensionStorage
    if ($null -eq $storage) { return $false }
    $previous = [int](Get-Number (Get-StorageText ($Name + '.count')))
    $encoding = [Text.Encoding]::UTF8
    $bytes = $encoding.GetBytes([string]$Text)
    $maxChunks = 200
    $maxBytes = $maxChunks * 12000
    if ($bytes.Length -gt $maxBytes) {
        $count = $maxBytes
        while ($count -gt 0 -and ($bytes[$count - 1] -band 0xC0) -eq 0x80) { $count-- }
        $text = if ($count -le 0) { '' } else { $encoding.GetString($bytes, 0, $count) }
        $end = $text.LastIndexOf('},{"hash":')
        if ($end -ge 0) { $text = $text.Substring(0, $end + 1) + ']}' }
        $bytes = $encoding.GetBytes($text)
    }
    $parts = New-Object System.Collections.Generic.List[string]
    $offset = 0
    while ($offset -lt $bytes.Length -and $parts.Count -lt $maxChunks) {
        $take = [Math]::Min(12000, $bytes.Length - $offset)
        while ($take -gt 1 -and ($offset + $take) -lt $bytes.Length -and
            ($bytes[$offset + $take] -band 0xC0) -eq 0x80) { $take-- }
        $parts.Add($encoding.GetString($bytes, $offset, $take))
        $offset += $take
    }
    for ($index = 0; $index -lt $parts.Count; $index++) {
        if (-not (Set-StorageValue ($Name + '.' + (Format-Count $index)) $parts[$index])) {
            Remove-StoredText $Name
            return $false
        }
    }
    if (-not (Set-StorageValue ($Name + '.count') $parts.Count)) {
        Remove-StoredText $Name
        return $false
    }
    for ($index = $parts.Count; $index -lt $previous; $index++) {
        Remove-StorageValue ($Name + '.' + (Format-Count $index))
    }
    return $true
}

function Read-StoredText {
    param([string]$Name)
    $count = [int](Get-Number (Get-StorageText ($Name + '.count')))
    if ($count -le 0 -or $count -gt 400) { return $null }
    $parts = New-Object System.Collections.Generic.List[string]
    for ($index = 0; $index -lt $count; $index++) {
        $parts.Add((Get-StorageText ($Name + '.' + (Format-Count $index))))
    }
    return [string]::Join('', $parts.ToArray())
}

function Remove-StoredText {
    param([string]$Name)
    $storage = Get-ExtensionStorage
    if ($null -eq $storage) { return }
    $prefix = $Name + '.'
    $enumerated = $false
    try {
        foreach ($entry in @($storage.Keys())) {
            $key = if ($entry -is [string]) { [string]$entry } else {
                [string](Get-ObjectProperty $entry 'key')
            }
            if ($key.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) {
                try { [void]$storage.Remove($key) } catch {}
            }
        }
        $enumerated = $true
    } catch { }
    if (-not $enumerated) {
        $count = [int](Get-Number (Get-StorageText ($Name + '.count')))
        if ($count -lt 0 -or $count -gt 400) { $count = 400 }
        for ($index = 0; $index -lt $count; $index++) {
            Remove-StorageValue ($Name + '.' + (Format-Count $index))
        }
    }
    Remove-StorageValue ($Name + '.count')
}

function Read-StoredJson {
    param([string]$Name)
    $text = Read-StoredText $Name
    if ([string]::IsNullOrWhiteSpace($text)) { return $null }
    try { return ($text | ConvertFrom-Json) } catch { return $null }
}

function Read-ScanStatus {
    $text = Get-StorageText 'scan.status'
    if ([string]::IsNullOrWhiteSpace($text)) { return $null }
    try { return ($text | ConvertFrom-Json) } catch { return $null }
}

function Read-DuplicateGroups {
    return (Read-StoredJson 'groups')
}

function Read-ScanOmitted {
    return (Read-StoredJson 'omitted')
}

function Write-ScanStatus {
    param(
        [string]$Root, [string]$State, [string]$Phase,
        [long]$Scanned, [long]$Total, [string]$Message, [int]$ProcessId)
    $payload = [pscustomobject]@{
        state = [string]$State
        phase = [string]$Phase
        root = [string]$Root
        scanned = $Scanned
        total = $Total
        pid = $ProcessId
        message = (Limit-Utf8Text ([string]$Message) 400)
    }
    $json = $payload | ConvertTo-Json -Compress
    return (Set-StorageValue 'scan.status' $json)
}

function Write-GroupsFile {
    param([string]$Root, $Groups)
    $rootJson = [string]$Root | ConvertTo-Json -Compress
    $items = New-Object System.Collections.Generic.List[string]
    foreach ($group in (ConvertTo-ItemArray $Groups)) {
        $hash = [string](Get-ObjectProperty $group 'hash')
        $sha256 = Get-ContentSha256 $group
        $sizeText = (Get-Number (Get-ObjectProperty $group 'size')).ToString(
            [Globalization.CultureInfo]::InvariantCulture)
        $paths = New-Object System.Collections.Generic.List[string]
        $pathValues = New-Object System.Collections.Generic.List[string]
        foreach ($path in (ConvertTo-ItemArray (Get-ObjectProperty $group 'paths'))) {
            $text = [string]$path
            if (-not [string]::IsNullOrWhiteSpace($text)) { $pathValues.Add($text) }
        }
        $pathValues.Sort([StringComparer]::OrdinalIgnoreCase)
        foreach ($path in $pathValues) {
            $paths.Add(([string]$path | ConvertTo-Json -Compress))
        }
        $hashJson = $hash | ConvertTo-Json -Compress
        $sha256Json = $sha256 | ConvertTo-Json -Compress
        $items.Add('{"hash":' + $hashJson + ',"sha256":' + $sha256Json + ',"size":' + $sizeText +
            ',"paths":[' + [string]::Join(',', $paths.ToArray()) + ']}')
    }
    $json = '{"root":' + $rootJson + ',"groups":[' +
        [string]::Join(',', $items.ToArray()) + ']}'
    return (Write-StoredText 'groups' $json)
}

function Test-ScanRunning {
    param($Status)
    if ($null -eq $Status) { return $false }
    if ([string](Get-ObjectProperty $Status 'state') -ne 'running') { return $false }
    $processId = [int](Get-Number (Get-ObjectProperty $Status 'pid'))
    if ($processId -le 0) { return $false }
    try {
        $process = [Diagnostics.Process]::GetProcessById($processId)
        return -not $process.HasExited
    } catch {
        return $false
    }
}

function Clear-ScanTransientData {
    foreach ($key in @('scan.request', 'scan.cancel', 'scan.pause', 'scan.work')) {
        Remove-StorageValue $key
    }
    Remove-StoredText 'status'
    Remove-StoredText 'hashes'
    Remove-StoredText 'singles'
}

function Clear-ScanResultData {
    Remove-StoredText 'groups'
    Remove-StoredText 'omitted'
}

function ConvertFrom-FileId {
    param([string]$ItemId)
    if ([string]::IsNullOrWhiteSpace($ItemId) -or -not $ItemId.StartsWith('f~')) { return $null }
    $body = $ItemId.Substring(2)
    $split = $body.LastIndexOf('~')
    if ($split -le 0 -or $split -ge ($body.Length - 1)) { return $null }
    $index = 0
    $indexText = $body.Substring($split + 1)
    $parsed = [int]::TryParse(
        $indexText,
        [Globalization.NumberStyles]::Integer,
        [Globalization.CultureInfo]::InvariantCulture,
        [ref]$index)
    if (-not $parsed) { return $null }
    return @{ hash = $body.Substring(0, $split); index = $index }
}

function Get-ExtraCopies {
    param($Groups, [string[]]$SelectedIds)
    $delete = New-Object System.Collections.Generic.List[string]
    $kept = $false
    $selected = @{}
    foreach ($id in $SelectedIds) {
        $parsed = ConvertFrom-FileId ([string]$id)
        if ($null -eq $parsed) { continue }
        $key = [string]$parsed.hash + '~' + $parsed.index.ToString(
            [Globalization.CultureInfo]::InvariantCulture)
        $selected[$key] = $true
    }
    foreach ($group in (ConvertTo-ItemArray $Groups)) {
        $hash = [string](Get-ObjectProperty $group 'hash')
        $paths = ConvertTo-ItemArray (Get-ObjectProperty $group 'paths')
        if ([string]::IsNullOrWhiteSpace($hash) -or $paths.Length -lt 2) { continue }
        $chosen = New-Object System.Collections.Generic.List[string]
        for ($i = 0; $i -lt $paths.Length; $i++) {
            $key = $hash + '~' + $i.ToString([Globalization.CultureInfo]::InvariantCulture)
            if ($selected.ContainsKey($key)) { $chosen.Add([string]$paths[$i]) }
        }
        if ($chosen.Count -eq 0) { continue }
        if ($chosen.Count -ge $paths.Count) { $kept = $true; continue }
        foreach ($path in $chosen) { $delete.Add([string]$path) }
    }
    return @{ Paths = $delete; KeptGroup = $kept }
}

function Get-GroupPaths {
    param($Group)
    return (ConvertTo-ItemArray (Get-ObjectProperty $Group 'paths'))
}

function Find-DuplicateGroup {
    param($Groups, [string]$GroupId)
    if ([string]::IsNullOrWhiteSpace($GroupId) -or -not $GroupId.StartsWith('g~')) { return $null }
    $hash = $GroupId.Substring(2)
    foreach ($group in (ConvertTo-ItemArray $Groups)) {
        $candidate = [string](Get-ObjectProperty $group 'hash')
        if ($candidate.Equals($hash, [StringComparison]::OrdinalIgnoreCase)) { return $group }
    }
    return $null
}

function Resolve-DuplicatePath {
    param($Groups, [string]$ItemId)
    $parsed = ConvertFrom-FileId $ItemId
    if ($null -ne $parsed) {
        foreach ($group in (ConvertTo-ItemArray $Groups)) {
            $hash = [string](Get-ObjectProperty $group 'hash')
            if (-not $hash.Equals([string]$parsed.hash, [StringComparison]::OrdinalIgnoreCase)) {
                continue
            }
            $paths = Get-GroupPaths $group
            if ($parsed.index -ge 0 -and $parsed.index -lt $paths.Length) {
                return [string]$paths[$parsed.index]
            }
        }
        return ''
    }
    if ($ItemId.StartsWith('g~')) {
        $group = Find-DuplicateGroup $Groups $ItemId
        $paths = Get-GroupPaths $group
        if ($paths.Length -gt 0) { return [string]$paths[0] }
    }
    return ''
}

function Measure-DuplicateFiles {
    param($Groups)
    $count = [int64]0
    foreach ($group in (ConvertTo-ItemArray $Groups)) {
        $count += (Get-GroupPaths $group).Length
    }
    return $count
}

function New-DuplicateItem {
    param(
        [string]$Id, [string]$Name, [bool]$Directory, [string]$Size,
        [string]$Copies, [string]$Path, [string]$Hash,
        [string]$FileIcon = '', [string]$IconPng = '', [bool]$Note = $false)
    $safeName = ConvertTo-PanelName $Name 'file'
    $item = @{
        id = $Id
        name = $safeName
        compactName = $safeName
        directory = $Directory
        enabled = $true
        columns = @{
            size = [string]$Size
            copies = [string]$Copies
            path = (Limit-Utf8Tail ([string]$Path) 1023)
            hash = (Limit-Utf8Text ([string]$Hash) 1023)
        }
    }
    if ($Note) {
        $item.icon = 'icon.svg'
        $item.iconDark = 'icon-dark.svg'
    } else {
        if (-not [string]::IsNullOrWhiteSpace($FileIcon)) {
            $item.fileIcon = [string]$FileIcon
        }
        if (-not [string]::IsNullOrWhiteSpace($IconPng)) {
            $item.iconPng = [string]$IconPng
        }
    }
    return $item
}

function Publish-DuplicateItems {
    param($Items)
    $batch = New-Object System.Collections.Generic.List[object]
    $batchBytes = 2
    $maxBatchBytes = 700 * 1024
    foreach ($item in $Items) {
        $itemJson = ConvertTo-Json -InputObject $item -Compress -Depth 10
        $itemBytes = [Text.Encoding]::UTF8.GetByteCount($itemJson)
        if ($itemBytes -gt $maxBatchBytes -and $item.ContainsKey('iconPng')) {
            [void]$item.Remove('iconPng')
            $itemJson = ConvertTo-Json -InputObject $item -Compress -Depth 10
            $itemBytes = [Text.Encoding]::UTF8.GetByteCount($itemJson)
        }
        if ($batch.Count -gt 0 -and
            ($batch.Count -ge 256 -or ($batchBytes + $itemBytes + 1) -gt $maxBatchBytes)) {
            [void]$Salamander.file_system.UpdateItems($batch.ToArray())
            $batch.Clear()
            $batchBytes = 2
        }
        $batch.Add($item)
        $batchBytes += $itemBytes + 1
        if ($batch.Count -ge 256) {
            [void]$Salamander.file_system.UpdateItems($batch.ToArray())
            $batch.Clear()
            $batchBytes = 2
        }
    }
    if ($batch.Count -gt 0) {
        [void]$Salamander.file_system.UpdateItems($batch.ToArray())
    }
}

function Get-ParentDirectory {
    param([string]$Path)
    $stored = ConvertTo-StoredPath $Path
    $parent = [IO.Path]::GetDirectoryName($stored)
    if ([string]::IsNullOrWhiteSpace($parent)) { return $stored }
    return $parent
}

function Format-Count {
    param([long]$Value)
    return $Value.ToString([Globalization.CultureInfo]::InvariantCulture)
}

function Get-DuplicatePanelName {
    param([string]$Path, $Used)
    $file = [IO.Path]::GetFileName($Path)
    $parent = [IO.Path]::GetFileName((Get-ParentDirectory $Path))
    $plain = ConvertTo-PanelName $file 'file'
    $preferred = $file
    if ($Used.ContainsKey($plain) -and
        -not [string]::IsNullOrWhiteSpace($parent) -and
        $parent -ne $plain) {
        $preferred = $file + ' [' + $parent + ']'
    }
    return (Add-UniqueName $preferred $Used)
}

function Get-DuplicateIconPngMap {
    param([string[]]$Paths)
    $iconsByPath = @{}
    $iconsApi = Get-ObjectProperty $Salamander 'icons'
    if ($null -eq $iconsApi) { return ,$iconsByPath }
    for ($offset = 0; $offset -lt $Paths.Length; $offset += 16) {
        $count = [Math]::Min(16, $Paths.Length - $offset)
        $batch = New-Object System.Collections.Generic.List[string]
        for ($index = $offset; $index -lt ($offset + $count); $index++) {
            $batch.Add([string]$Paths[$index])
        }
        $response = $null
        try { $response = $iconsApi.Lookup($batch.ToArray(), 48, $true) }
        catch { continue }
        foreach ($record in (ConvertTo-ItemArray (Get-ObjectProperty $response 'icons'))) {
            if ((Get-ObjectProperty $record 'ok') -ne $true) { continue }
            $path = [string](Get-ObjectProperty $record 'path')
            $png = [string](Get-ObjectProperty $record 'png')
            if ([string]::IsNullOrWhiteSpace($path) -or
                [string]::IsNullOrWhiteSpace($png)) { continue }
            $iconsByPath[$path] = $png
        }
    }
    return ,$iconsByPath
}

function Add-ListedDuplicateFiles {
    param(
        $Items, $Paths, [string]$Hash, [string]$Size, [string]$Copies,
        $Used, [int]$Shown, [int]$Limit)
    $added = 0
    for ($offset = 0; $offset -lt $Paths.Length -and ($Shown + $added) -lt $Limit; $offset += 16) {
        $count = [Math]::Min(16, [Math]::Min(
            $Paths.Length - $offset, $Limit - $Shown - $added))
        $batchPaths = New-Object System.Collections.Generic.List[string]
        for ($index = $offset; $index -lt ($offset + $count); $index++) {
            $batchPaths.Add([string]$Paths[$index])
        }
        $iconsByPath = Get-DuplicateIconPngMap $batchPaths.ToArray()
        for ($index = $offset; $index -lt ($offset + $count); $index++) {
            $path = [string]$Paths[$index]
            $iconPng = if ($iconsByPath.ContainsKey($path)) {
                [string]$iconsByPath[$path]
            } else { '' }
            $name = Get-DuplicatePanelName $path $Used
            $Items.Add((New-DuplicateItem -Id ('f~' + $Hash + '~' + (Format-Count $index)) `
                -Name $name -Directory $false -Size $Size -Copies $Copies `
                -Path (Get-ParentDirectory $path) -Hash $Hash -FileIcon $path `
                -IconPng $iconPng -Note $false))
            $added++
        }
    }
    return $added
}

function Show-DuplicateListing {
    param([string]$GroupId, $Text)
    $items = New-Object System.Collections.Generic.List[object]
    $status = $null
    $document = $null
    try { $status = Read-ScanStatus } catch { $status = $null }
    try { $document = Read-DuplicateGroups } catch { $document = $null }
    if ($null -ne $status -and
        -not (Test-ScanRunning $status) -and
        [string](Get-ObjectProperty $status 'state') -eq 'running') {
        $message = [string](Get-ObjectProperty $status 'message')
        if ([string]::IsNullOrWhiteSpace($message)) { $message = [string]$Text.scanCancelled }
        [void](Write-ScanStatus ([string](Get-ObjectProperty $status 'root')) `
            'failed' 'failed' 0 0 $message 0)
        Clear-ScanTransientData
        $status = Read-ScanStatus
    }
    $state = [string](Get-ObjectProperty $status 'state')
    $root = [string](Get-ObjectProperty $status 'root')
    if ([string]::IsNullOrWhiteSpace($root)) {
        $root = [string](Get-ObjectProperty $document 'root')
    }
    $groups = Get-ObjectProperty $document 'groups'
    if (-not [string]::IsNullOrWhiteSpace($GroupId)) {
        $group = Find-DuplicateGroup $groups $GroupId
        if ($null -eq $group) {
            $items.Add((New-DuplicateItem -Id 'note~missing' -Name ([string]$Text.groupGone) `
                -Directory $false -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
            Publish-DuplicateItems $items
            return
        }
        $paths = Get-GroupPaths $group
        $hash = [string](Get-ObjectProperty $group 'hash')
        $size = Format-Count (Get-Number (Get-ObjectProperty $group 'size'))
        $copies = Format-Count $paths.Length
        $used = @{}
        $limit = 4000
        $shown = Add-ListedDuplicateFiles $items $paths $hash $size $copies $used 0 $limit
        if ($paths.Length -gt $shown) {
            $items.Add((New-DuplicateItem -Id 'note~more' `
                -Name (Format-Text ([string]$Text.moreItems) @($shown, ($paths.Length - $shown))) `
                -Directory $false -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
        }
        Publish-DuplicateItems $items
        return
    }

    if ($state -eq 'running') {
        $phase = [string](Get-ObjectProperty $status 'phase')
        $scanned = Get-Number (Get-ObjectProperty $status 'scanned')
        $total = Get-Number (Get-ObjectProperty $status 'total')
        $progress = if ($phase -eq 'hashing' -or $phase -eq 'matching') {
            Format-Text ([string]$Text.comparing) @((Format-Count $scanned), (Format-Count $total))
        } else {
            Format-Text ([string]$Text.listing) @((Format-Count $scanned))
        }
        $items.Add((New-DuplicateItem -Id 'note~status' -Name $progress -Directory $false `
            -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
        Publish-DuplicateItems $items
        return
    } elseif ($state -eq 'failed') {
        $detail = [string](Get-ObjectProperty $status 'message')
        if ([string]::IsNullOrWhiteSpace($detail)) { $detail = [string]$Text.scanCancelled }
        $items.Add((New-DuplicateItem -Id 'note~status' `
            -Name (Format-Text ([string]$Text.scanFailed) @($detail)) -Directory $false `
            -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
    } elseif ($state -eq 'cancelled') {
        $items.Add((New-DuplicateItem -Id 'note~status' -Name ([string]$Text.scanCancelled) `
            -Directory $false -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
    }

    $listed = ConvertTo-ItemArray $groups
    if ($listed.Length -eq 0 -and $state -ne 'running' -and $state -ne 'cancelled' -and $state -ne 'failed') {
        $name = if ([string]::IsNullOrWhiteSpace($root)) { [string]$Text.noScan } else { [string]$Text.noDuplicates }
        $items.Add((New-DuplicateItem -Id 'note~status' -Name $name -Directory $false `
            -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
        Publish-DuplicateItems $items
        return
    }
    $used = @{}
    $shown = 0
    $fileCount = 0
    $limit = 4000
    foreach ($group in $listed) {
        $paths = Get-GroupPaths $group
        if ($paths.Length -ge 2) { $fileCount += $paths.Length }
    }
    foreach ($group in $listed) {
        if ($shown -ge $limit) { break }
        $paths = Get-GroupPaths $group
        if ($paths.Length -lt 2) { continue }
        $hash = [string](Get-ObjectProperty $group 'hash')
        if ([string]::IsNullOrWhiteSpace($hash)) { continue }
        $shown += Add-ListedDuplicateFiles $items $paths $hash `
            (Format-Count (Get-Number (Get-ObjectProperty $group 'size'))) `
            (Format-Count $paths.Length) $used $shown $limit
    }
    if ($fileCount -gt $shown) {
        $items.Add((New-DuplicateItem -Id 'note~more' `
            -Name (Format-Text ([string]$Text.moreItems) @($shown, ($fileCount - $shown))) `
            -Directory $false -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
    }
    if ($items.Count -eq 0) {
        $items.Add((New-DuplicateItem -Id 'note~status' -Name ([string]$Text.noScan) `
            -Directory $false -Size '' -Copies '' -Path '' -Hash '' -FileIcon '' -Note $true))
    }
    Publish-DuplicateItems $items
}

function Get-RequestedValues {
    param([string]$Name)
    $values = New-Object System.Collections.Generic.List[string]
    foreach ($value in (ConvertTo-ItemArray (Get-ObjectProperty $Salamander.invocation $Name))) {
        $text = [string]$value
        if (-not [string]::IsNullOrWhiteSpace($text)) { $values.Add($text) }
    }
    $listPath = [string](Get-ObjectProperty $Salamander.invocation ($Name + 'List'))
    if (-not [string]::IsNullOrWhiteSpace($listPath) -and
        (Test-Path -LiteralPath $listPath -PathType Leaf)) {
        foreach ($line in (Get-Content -LiteralPath $listPath -Encoding UTF8)) {
            if (-not [string]::IsNullOrWhiteSpace([string]$line)) { $values.Add([string]$line) }
        }
    }
    return ,$values.ToArray()
}

function Get-ContextPath {
    param($Side)
    if ($null -eq $Side) { return '' }
    try {
        $context = $Side.Context()
        return [string](Get-ObjectProperty $context 'path')
    } catch {
        return ''
    }
}

function Get-NormalizedFolder {
    param([string]$Path)
    $path = ConvertTo-StoredPath ([string]$Path).Trim()
    if ([string]::IsNullOrWhiteSpace($path)) { return '' }
    if ($path.StartsWith('salamatrix:')) { return '' }
    $path = $path.Replace('/', '\')
    if ($path.Length -eq 2 -and $path[1] -eq ':') { $path = $path + '\' }
    if ($path.Length -gt 3) { $path = $path.TrimEnd('\') }
    if ($path.IndexOf('"') -ge 0 -or $path.IndexOf("`n") -ge 0 -or $path.IndexOf("`r") -ge 0) {
        return ''
    }
    try { return [IO.Path]::GetFullPath($path) } catch { return '' }
}

function Test-FolderExists {
    param([string]$Path)
    $path = Get-NormalizedFolder $Path
    if ([string]::IsNullOrWhiteSpace($path)) { return $false }
    try {
        if ([IO.Directory]::Exists((ConvertTo-ExtendedPath $path))) { return $true }
    } catch {}
    try { return [IO.Directory]::Exists($path) } catch { return $false }
}

function Get-PanelFolder {
    param($Side)
    $raw = Get-ContextPath $Side
    if ([string]::IsNullOrWhiteSpace($raw) -or $raw.StartsWith('salamatrix:')) { return '' }
    $folder = Get-NormalizedFolder $raw
    if ([string]::IsNullOrWhiteSpace($folder) -or -not (Test-FolderExists $folder)) { return '' }
    return $folder
}

function Get-OtherDiskFolder {
    $sourceRaw = Get-ContextPath $Salamander.source_side
    $targetRaw = Get-ContextPath $Salamander.target_side
    if ($sourceRaw.StartsWith('salamatrix:') -and -not $targetRaw.StartsWith('salamatrix:')) {
        $folder = Get-PanelFolder $Salamander.target_side
        if (-not [string]::IsNullOrWhiteSpace($folder)) { return $folder }
    }
    if ($targetRaw.StartsWith('salamatrix:') -and -not $sourceRaw.StartsWith('salamatrix:')) {
        $folder = Get-PanelFolder $Salamander.source_side
        if (-not [string]::IsNullOrWhiteSpace($folder)) { return $folder }
    }
    foreach ($side in @(
            $Salamander.target_side, $Salamander.source_side,
            $Salamander.left_side, $Salamander.right_side)) {
        $raw = Get-ContextPath $side
        if ($raw.StartsWith('salamatrix:')) { continue }
        $folder = Get-PanelFolder $side
        if (-not [string]::IsNullOrWhiteSpace($folder)) { return $folder }
    }
    return ''
}

function ConvertTo-RootRequest {
    param([string[]]$Roots)
    $encoded = New-Object System.Collections.Generic.List[string]
    foreach ($root in $Roots) { $encoded.Add(([string]$root | ConvertTo-Json -Compress)) }
    return '{"root":' + $encoded[0] + ',"roots":[' + [string]::Join(',', $encoded.ToArray()) + ']}'
}

function Read-SearchFolders {
    param($Text)
    $initial = Get-OtherDiskFolder
    if (-not (Test-FolderExists $initial)) {
        $previous = ''
        try {
            $status = Read-ScanStatus
            $previous = [string](Get-ObjectProperty $status 'root')
        } catch { $previous = '' }
        $split = $previous.IndexOf('|')
        if ($split -ge 0) { $previous = $previous.Substring(0, $split) }
        $initial = Get-NormalizedFolder $previous
        if (-not (Test-FolderExists $initial)) { $initial = '' }
    }
    $browse = [string]$Text.browse
    $firstText = if ([string]::IsNullOrWhiteSpace($initial)) { $browse } else { $initial }
    $dialog = $null
    $chosenRoots = $null
    $problem = ''
    try {
        $dialog = $Salamander.ui.Dialog([string]$Text.errorTitle, 420, 146, $false)
        $dialog.AddControl('label', 'hint', [string]$Text.folderHint, $false, $false, 0,
            @{x = 8; y = 6; width = 404; height = 36})
        $dialog.AddControl('label', 'firstLabel', [string]$Text.firstFolder, $false, $false, 0,
            @{x = 8; y = 44; width = 404; height = 10})
        $dialog.AddControl('folderpicker', 'first', $firstText, $false, $false, 0,
            @{x = 8; y = 56; width = 404; height = 14})
        $dialog.AddControl('label', 'secondLabel', [string]$Text.secondFolder, $false, $false, 0,
            @{x = 8; y = 74; width = 404; height = 10})
        $dialog.AddControl('folderpicker', 'second', $browse, $false, $false, 0,
            @{x = 8; y = 86; width = 404; height = 14})
        $dialog.AddControl('button', 'ok', [string]$Text.ok, $false, $false, 1,
            @{x = 248; y = 112; width = 76; height = 18}, $false, $false, @{styleFlags = 0x100000})
        $dialog.AddControl('button', 'cancel', [string]$Text.cancel, $false, $false, 2,
            @{x = 332; y = 112; width = 76; height = 18})
        $result = [int]$dialog.Show()
        if ($result -ne 1) { return $null }
        $first = [string](Get-ObjectProperty ($dialog.Get('first')) 'text')
        $second = [string](Get-ObjectProperty ($dialog.Get('second')) 'text')
        if ($first.Trim() -eq $browse) { $first = '' }
        if ($second.Trim() -eq $browse) { $second = '' }
        $first = Get-NormalizedFolder $first
        $second = Get-NormalizedFolder $second
        if (-not (Test-FolderExists $first)) { $problem = [string]$Text.needFolder }
        else {
            $chosen = New-Object System.Collections.Generic.List[string]
            $chosen.Add($first)
            if (-not [string]::IsNullOrWhiteSpace($second)) {
                if (-not (Test-FolderExists $second)) { $problem = [string]$Text.needFolder }
                elseif ($first.Equals($second, [StringComparison]::OrdinalIgnoreCase)) {
                    $problem = [string]$Text.sameFolder
                } else { $chosen.Add($second) }
            }
            if ([string]::IsNullOrWhiteSpace($problem)) { $chosenRoots = $chosen.ToArray() }
        }
    } finally {
        if ($null -ne $dialog) {
            try { $dialog.Close() } catch {}
        }
    }
    if (-not [string]::IsNullOrWhiteSpace($problem)) {
        Show-SameFilesMessage $Text $problem 'Information'
        return $null
    }
    if ($null -eq $chosenRoots) { return $null }
    return ,$chosenRoots
}

function Show-SameFilesMessage {
    param($Text, [string]$Message, [string]$Icon)
    [void]$Salamander.ui.MessageBox($Message, [string]$Text.errorTitle, 'OK', $Icon)
}

function Request-SameFilesRefresh {
    try {
        $panelSide = [string](Get-ObjectProperty $Salamander.invocation 'panelSide')
        if ($panelSide -eq 'left') {
            $side = $Salamander.left_side
        } elseif ($panelSide -eq 'right') {
            $side = $Salamander.right_side
        } else {
            $side = $Salamander.source_side
        }
        $activeTab = $side.ActiveTab()
        $tab = Get-ObjectProperty $activeTab 'tab'
        $path = [string](Get-ObjectProperty $tab 'path')
        if ($path.StartsWith('salamatrix:SameFiles!duplicates', [StringComparison]::OrdinalIgnoreCase)) {
            [void]$side.Refresh($true, $false)
        }
    } catch { }
}

function Erase-DuplicateResults {
    param($Text)
    $status = Read-ScanStatus
    if (Test-ScanRunning $status) {
        Show-SameFilesMessage $Text ([string]$Text.busy) 'Information'
        return
    }
    Clear-ScanTransientData
    Clear-ScanResultData
    Remove-StorageValue 'scan.status'
    Request-SameFilesRefresh
}

function ConvertTo-ProgressInt {
    param([long]$Value)
    if ($Value -lt 0) { return 0 }
    if ($Value -gt 2147483647) { return 2147483647 }
    return [int]$Value
}

function Get-HostError {
    param($Result)
    return [int](Get-Number (Get-ObjectProperty $Result 'error'))
}

function Test-ProgressCancelled {
    param($Progress)
    if ($null -eq $Progress) { return $false }
    try { return [bool]$Progress.IsCancelled() } catch { return $false }
}

function Update-SearchProgress {
    param($Progress, [string]$Path, [int64]$FileDone, [int64]$FileTotal, [int64]$TotalDone, [int64]$TotalSize, [string]$Operation, [string]$Target, [string]$Status = '')
    if ($null -eq $Progress) { return $true }
    try {
        $continued = $Progress.Update($Path, $FileDone, $FileTotal, $TotalDone, $TotalSize, $Operation, '', $Target, $Status)
        if ($continued -eq $false) { return $false }
    } catch { }
    return -not (Test-ProgressCancelled $Progress)
}

function Get-ComparablePath {
    param([string]$Path)
    $path = ConvertTo-StoredPath ([string]$Path).Trim()
    if ([string]::IsNullOrWhiteSpace($path)) { return '' }
    $path = $path.Replace('/', '\')
    if ($path.Length -eq 2 -and $path[1] -eq ':') { $path = $path + '\' }
    if ($path.Length -gt 3) { $path = $path.TrimEnd('\') }
    try {
        $full = [IO.Path]::GetFullPath($path)
        if (-not [string]::IsNullOrWhiteSpace($full)) {
            if ($full.Length -gt 3) { return $full.TrimEnd('\') }
            return $full
        }
    } catch {}
    return $path
}

function Join-DiskPath {
    param([string]$Directory, [string]$Name)
    $directory = [string]$Directory
    if ($directory.Length -eq 3 -and $directory.EndsWith(':\')) { return $directory + $Name }
    return ($directory.TrimEnd('\') + '\' + $Name)
}

function Test-PathUnderRoot {
    param([string]$Path, [string]$Root)
    $path = Get-ComparablePath $Path
    $root = Get-ComparablePath $Root
    if ([string]::IsNullOrWhiteSpace($path) -or [string]::IsNullOrWhiteSpace($root)) { return $false }
    if ($path.Equals($root, [StringComparison]::OrdinalIgnoreCase)) { return $true }
    $prefix = $root
    if (-not $prefix.EndsWith('\')) { $prefix += '\' }
    return $path.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)
}

function Add-MergedHash {
    param($ByHash, $SizeByHash, $Known, [string]$Hash, [int64]$Size, [string]$Path)
    $hash = ([string]$Hash).Trim().ToUpperInvariant()
    $path = Get-ComparablePath $Path
    if ([string]::IsNullOrWhiteSpace($hash) -or [string]::IsNullOrWhiteSpace($path)) { return $false }
    if (-not $Known.Add($path)) { return $false }
    if (-not $ByHash.ContainsKey($hash)) {
        $ByHash.Add($hash, (New-Object System.Collections.Generic.List[string]))
    }
    [void]$ByHash[$hash].Add($path)
    if (-not $SizeByHash.ContainsKey($hash)) { $SizeByHash[$hash] = $Size }
    return $true
}

function Get-ContentSha256 {
    param($Record)
    $sha256 = [string](Get-ObjectProperty $Record 'sha256')
    if (-not [string]::IsNullOrWhiteSpace($sha256)) { return $sha256 }
    $hash = [string](Get-ObjectProperty $Record 'hash')
    $separator = $hash.IndexOf(':')
    if ($separator -gt 0) { return $hash.Substring(0, $separator) }
    return $hash
}

function Read-CatalogRows {
    param([string]$Name)
    $rows = New-Object System.Collections.Generic.List[object]
    $text = Read-StoredText $Name
    if ([string]::IsNullOrWhiteSpace($text)) { return ,$rows.ToArray() }
    foreach ($line in ($text -split "`r?`n")) {
        if ([string]::IsNullOrWhiteSpace($line)) { continue }
        try { $rows.Add(($line | ConvertFrom-Json)) } catch {}
    }
    return ,$rows.ToArray()
}

function Get-LockHolderNames {
    param([string]$Path)
    $names = New-Object System.Collections.Generic.List[string]
    $filesApi = Get-ObjectProperty $Salamander 'files'
    if ($null -eq $filesApi) { return ,$names.ToArray() }
    try {
        $info = $filesApi.Locks((ConvertTo-StoredPath $Path))
        foreach ($process in (ConvertTo-ItemArray (Get-ObjectProperty $info 'processes'))) {
            if ($names.Count -ge 3) { break }
            $name = [string](Get-ObjectProperty $process 'name')
            if ([string]::IsNullOrWhiteSpace($name)) { continue }
            $names.Add($name)
        }
    } catch {}
    return ,$names.ToArray()
}

function Repair-ProtectedDuplicates {
    param($Text, $Roots, $Progress)
    $omitted = Read-ScanOmitted
    $deniedDirectories = @(ConvertTo-ItemArray (Get-ObjectProperty $omitted 'deniedDirectories'))
    $deniedFiles = @(ConvertTo-ItemArray (Get-ObjectProperty $omitted 'deniedFiles'))
    if ($deniedDirectories.Count -eq 0 -and $deniedFiles.Count -eq 0) { return 'ok' }
    $filesApi = Get-ObjectProperty $Salamander 'files'
    if ($null -eq $filesApi) { return 'skipped' }
    $rootValues = New-Object System.Collections.Generic.List[string]
    foreach ($root in (ConvertTo-ItemArray $Roots)) {
        $folder = Get-NormalizedFolder ([string]$root)
        if (-not [string]::IsNullOrWhiteSpace($folder)) { [void]$rootValues.Add($folder) }
    }
    if ($rootValues.Count -eq 0) { return 'skipped' }
    $opened = $false
    try {
        $started = $null
        try { $started = $filesApi.BeginElevatedRead([string[]]$rootValues.ToArray()) }
        catch { $started = $null }
        $beginError = Get-HostError $started
        if ($null -eq $started -or $beginError -ne 0) {
            if ($beginError -eq 1223) { return 'cancelled' }
            return 'skipped'
        }
        $opened = $true
        [void](Update-SearchProgress $Progress '' 0 0 0 0 ([string]$Text.searchTitle) '' ([string]$Text.protectedRead))
        if (Test-ProgressCancelled $Progress) { return 'cancelled' }

        $byHash = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        $sizeByHash = @{}
        $hashBySha256 = @{}
        $known = [System.Collections.Generic.HashSet[string]]::new(
            [StringComparer]::OrdinalIgnoreCase)
        $document = Read-DuplicateGroups
        foreach ($group in (ConvertTo-ItemArray (Get-ObjectProperty $document 'groups'))) {
            $hash = Get-ContentSha256 $group
            if (-not $hashBySha256.ContainsKey($hash)) {
                $hashBySha256[$hash] = [string](Get-ObjectProperty $group 'hash')
            }
            $size = Get-Number (Get-ObjectProperty $group 'size')
            foreach ($path in (Get-GroupPaths $group)) {
                [void](Add-MergedHash $byHash $sizeByHash $known $hash $size ([string]$path))
            }
        }
        foreach ($row in (Read-CatalogRows 'hashes')) {
            [void](Add-MergedHash $byHash $sizeByHash $known `
                (Get-ContentSha256 $row) `
                (Get-Number (Get-ObjectProperty $row 'size')) `
                ([string](Get-ObjectProperty $row 'path')))
        }
        $pending = New-Object System.Collections.Generic.List[object]
        $seenDirectories = [System.Collections.Generic.HashSet[string]]::new(
            [StringComparer]::OrdinalIgnoreCase)
        foreach ($directory in $deniedDirectories) {
            $folder = Get-ComparablePath ([string]$directory)
            if ([string]::IsNullOrWhiteSpace($folder)) { continue }
            $stack = New-Object System.Collections.Generic.Stack[string]
            $stack.Push($folder)
            while ($stack.Count -gt 0) {
                if (Test-ProgressCancelled $Progress) { return 'cancelled' }
                $current = [string]$stack.Pop()
                if (-not $seenDirectories.Add($current)) { continue }
                $offset = 0
                while ($true) {
                    $page = $null
                    try { $page = $filesApi.List($current, $offset, 100) } catch { $page = $null }
                    if ($null -eq $page) { break }
                    $listError = Get-HostError $page
                    if ($listError -eq 1223) { return 'cancelled' }
                    if ($listError -ne 0) { break }
                    foreach ($entry in (ConvertTo-ItemArray (Get-ObjectProperty $page 'entries'))) {
                        $name = [string](Get-ObjectProperty $entry 'name')
                        if ([string]::IsNullOrWhiteSpace($name) -or $name -eq '.' -or $name -eq '..') { continue }
                        if ((Get-ObjectProperty $entry 'reparse') -eq $true) { continue }
                        $child = Join-DiskPath $current $name
                        if ((Get-ObjectProperty $entry 'directory') -eq $true) { $stack.Push($child) }
                        else { $pending.Add(@{ path = $child; size = (Get-Number (Get-ObjectProperty $entry 'size')) }) }
                    }
                    if ((Get-ObjectProperty $page 'more') -ne $true) { break }
                    $next = [int](Get-Number (Get-ObjectProperty $page 'nextOffset'))
                    if ($next -le $offset) { break }
                    $offset = $next
                }
            }
        }
        foreach ($file in $deniedFiles) {
            $path = Get-ComparablePath ([string]$file)
            if (-not [string]::IsNullOrWhiteSpace($path)) { $pending.Add(@{ path = $path; size = [int64]-1 }) }
        }
        $matchSizes = [System.Collections.Generic.HashSet[int64]]::new()
        $added = $false
        foreach ($item in $pending) {
            if (Test-ProgressCancelled $Progress) { return 'cancelled' }
            $path = [string]$item.path
            $fileSize = [int64]$item.size
            if ($fileSize -lt 0) { $fileSize = [int64]0 }
            if (-not (Update-SearchProgress $Progress $path 0 $fileSize 0 0 ([string]$Text.searchTitle) '' ([string]$Text.protectedRead))) { return 'cancelled' }
            if ($known.Contains($path)) {
                if ([int64]$item.size -ge 0) { [void]$matchSizes.Add([int64]$item.size) }
                continue
            }
            $hashed = $null
            try { $hashed = $filesApi.Hash($path) } catch { $hashed = $null }
            $hashError = Get-HostError $hashed
            if ($hashError -eq 1223) { return 'cancelled' }
            if ($null -eq $hashed -or $hashError -ne 0) { continue }
            $size = Get-Number (Get-ObjectProperty $hashed 'size')
            [void]$matchSizes.Add($size)
            if (Add-MergedHash $byHash $sizeByHash $known ([string](Get-ObjectProperty $hashed 'hash')) $size $path) {
                $added = $true
            }
        }
        if ($matchSizes.Count -gt 0) {
            foreach ($row in (Read-CatalogRows 'singles')) {
                $size = Get-Number (Get-ObjectProperty $row 'size')
                if (-not $matchSizes.Contains($size)) { continue }
                $path = Get-ComparablePath ([string](Get-ObjectProperty $row 'path'))
                if ([string]::IsNullOrWhiteSpace($path) -or $known.Contains($path)) { continue }
                if (Test-ProgressCancelled $Progress) { return 'cancelled' }
                if (-not (Update-SearchProgress $Progress $path 0 $size 0 0 ([string]$Text.searchTitle) '' ([string]$Text.protectedRead))) { return 'cancelled' }
                $hashed = $null
                try { $hashed = $filesApi.Hash($path) } catch { $hashed = $null }
                $hashError = Get-HostError $hashed
                if ($hashError -eq 1223) { return 'cancelled' }
                if ($null -eq $hashed -or $hashError -ne 0) { continue }
                $actual = Get-Number (Get-ObjectProperty $hashed 'size')
                if (Add-MergedHash $byHash $sizeByHash $known ([string](Get-ObjectProperty $hashed 'hash')) $actual $path) {
                    $added = $true
                }
            }
        }
        if ($added) {
            $groups = New-Object System.Collections.Generic.List[object]
            foreach ($entry in $byHash.GetEnumerator()) {
                $paths = $entry.Value
                if ($paths.Count -lt 2) { continue }
                if ($rootValues.Count -ge 2) {
                    $left = $false
                    $right = $false
                    foreach ($path in $paths) {
                        if (Test-PathUnderRoot $path $rootValues[0]) { $left = $true }
                        if (Test-PathUnderRoot $path $rootValues[1]) { $right = $true }
                    }
                    if (-not ($left -and $right)) { continue }
                }
                $groupHash = [string]$entry.Key
                if ($hashBySha256.ContainsKey($groupHash)) {
                    $groupHash = [string]$hashBySha256[$groupHash]
                }
                $groups.Add(@{
                    hash = $groupHash
                    sha256 = [string]$entry.Key
                    size = [int64]$sizeByHash[$entry.Key]
                    paths = $paths.ToArray()
                })
            }
            $display = [string](Get-ObjectProperty $document 'root')
            if ([string]::IsNullOrWhiteSpace($display)) {
                $display = if ($rootValues.Count -ge 2) {
                    $rootValues[0] + ' | ' + $rootValues[1]
                } else { $rootValues[0] }
            }
            [void](Write-GroupsFile $display $groups.ToArray())
        }
    } finally {
        if ($opened) {
            try { [void]$filesApi.EndElevatedRead() } catch {}
        }
    }
    return 'ok'
}

function Wait-ForDuplicateSearch {
    param($Text, $Roots)
    $progress = $null
    try {
        $progress = $Salamander.ui.OperationProgress([string]$Text.searchTitle, $true)
        if ($null -eq $progress) { throw 'The host did not create the operation progress dialog.' }
    } catch {
        $detail = Limit-Utf8Text ([string]$_.Exception.Message) 400
        $rootText = [string]::Join(' | ', [string[]](ConvertTo-ItemArray $Roots))
        [void](Write-ScanStatus $rootText 'failed' 'failed' 0 0 $detail $PID)
        Clear-ScanTransientData
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @($detail)) 'Error'
        return
    }
    $cancelled = $false
    $repair = 'ok'
    $checksumApi = Get-ObjectProperty $Salamander 'checksum'
    $hashSessionId = ''
    try {
        $algorithms = @(Get-ConfiguredHashAlgorithms)
        $progressOperation = [string](Get-ObjectProperty $Text 'searchTitle')
        $listingStatus = [string](Get-ObjectProperty $Text 'listingOperation')
        $hashingTemplate = [string](Get-ObjectProperty $Text 'hashOperation')
        $hashingStatus = Format-Text $hashingTemplate @(
            [string]::Join(' + ', [string[]]$algorithms))
        $matchingStatus = [string](Get-ObjectProperty $Text 'matchingOperation')
        $listingProgressText = [string](Get-ObjectProperty $Text 'listing')
        $comparingProgressText = [string](Get-ObjectProperty $Text 'comparing')
        if ([string]::IsNullOrWhiteSpace($listingStatus)) { $listingStatus = 'Listing files' }
        if ([string]::IsNullOrWhiteSpace($hashingTemplate)) {
            $hashingStatus = 'Hashing ' + [string]::Join(' + ', [string[]]$algorithms)
        }
        if ([string]::IsNullOrWhiteSpace($matchingStatus)) { $matchingStatus = 'Comparing hashes' }
        if ([string]::IsNullOrWhiteSpace($listingProgressText)) { $listingProgressText = 'Listing files: {0}' }
        if ([string]::IsNullOrWhiteSpace($comparingProgressText)) { $comparingProgressText = '{0}/{1}' }
        $hashProvider = $null
        if ($null -ne $checksumApi) {
            $algorithmInfo = $null
            try { $algorithmInfo = $checksumApi.Algorithms() } catch {}
            $provider = [string](Get-ObjectProperty $algorithmInfo 'provider')
            if ($provider -eq 'checksum') {
                $providerAlgorithms = New-Object System.Collections.Generic.List[string]
                foreach ($algorithm in $algorithms) {
                    $providerAlgorithms.Add([string]$algorithm)
                }
                if (-not $providerAlgorithms.Contains('SHA256')) {
                    $providerAlgorithms.Add('SHA256')
                }
                $hashSessionId = [string]$checksumApi.CreateHasher(
                    [string[]]$providerAlgorithms.ToArray())
                if ([string]::IsNullOrWhiteSpace($hashSessionId)) {
                    throw 'The Checksum plugin could not create a hash session.'
                }
                $hashProvider = {
                    param([string]$Path, [int64]$Length, [int64]$TotalDone,
                          [int64]$TotalSize, [string]$Root)
                    $options = @{
                        operation = $progressOperation
                        status = $hashingStatus
                        target = $Root
                        totalDone = $TotalDone
                        totalSize = $TotalSize
                        cancelStorageKey = 'scan.cancel'
                    }
                    $checksumApi.HashFileWithSession($hashSessionId, $Path, $options)
                }.GetNewClosure()
            }
        }
        $scanArguments = @{
            Storage = Get-ExtensionStorage
            Progress = $progress
            HashProvider = $hashProvider
            ProgressOperation = $progressOperation
            ListingStatus = $listingStatus
            HashingStatus = $hashingStatus
            MatchingStatus = $matchingStatus
            ListingProgressText = $listingProgressText
            ComparingProgressText = $comparingProgressText
        }
        $scanPath = Join-Path $PSScriptRoot 'scan.ps1'
        try {
            & $scanPath @scanArguments
        } catch {
            $detail = Limit-Utf8Text ([string]$_.Exception.Message) 400
            $failed = $null
            try { $failed = Read-ScanStatus } catch { $failed = $null }
            if ([string](Get-ObjectProperty $failed 'state') -ne 'failed') {
                $rootText = [string](Get-ObjectProperty $failed 'root')
                if ([string]::IsNullOrWhiteSpace($rootText)) {
                    $rootText = [string]::Join(' | ', [string[]](ConvertTo-ItemArray $Roots))
                }
                [void](Write-ScanStatus $rootText 'failed' 'failed' 0 0 $detail $PID)
            }
        }
        $status = $null
        try { $status = Read-ScanStatus } catch { $status = $null }
        $state = [string](Get-ObjectProperty $status 'state')
        if ($state -eq 'cancelled' -or (Test-ProgressCancelled $progress) -or
            [bool]$Salamander.storage.Get('scan.cancel', $false)) {
            $cancelled = $true
        }
        if (-not $cancelled -and $state -eq 'complete') {
            $repair = Repair-ProtectedDuplicates $Text $Roots $progress
        }
    } catch {
        $detail = Limit-Utf8Text ([string]$_.Exception.Message) 400
        $failed = $null
        try { $failed = Read-ScanStatus } catch { $failed = $null }
        if ([string](Get-ObjectProperty $failed 'state') -ne 'failed') {
            $rootText = [string](Get-ObjectProperty $failed 'root')
            if ([string]::IsNullOrWhiteSpace($rootText)) {
                $rootText = [string]::Join(' | ', [string[]](ConvertTo-ItemArray $Roots))
            }
            [void](Write-ScanStatus $rootText 'failed' 'failed' 0 0 $detail $PID)
        }
    } finally {
        if (-not [string]::IsNullOrWhiteSpace($hashSessionId) -and $null -ne $checksumApi) {
            try { $checksumApi.DestroyHasher($hashSessionId) } catch {}
        }
        [void](Set-StorageValue 'scan.pause' $false)
        try { if ($null -ne $progress) { $progress.Close() } } catch { }
    }
    if ($cancelled -or $repair -eq 'cancelled') {
        if ($cancelled) {
            Show-SameFilesMessage $Text ([string]$Text.scanCancelled) 'Information'
            Clear-ScanTransientData
            return
        }
    }
    if ($repair -eq 'skipped') {
        Show-SameFilesMessage $Text ([string]$Text.protectedSkipped) 'Warning'
    }
    $status = $null
    try { $status = Read-ScanStatus } catch { $status = $null }
    $state = [string](Get-ObjectProperty $status 'state')
    if ($state -eq 'complete') {
        $document = Read-DuplicateGroups
        $count = Measure-DuplicateFiles (Get-ObjectProperty $document 'groups')
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanComplete) @((Format-Count $count))) 'Information'
        if ($repair -ne 'cancelled') {
            $omitted = Read-ScanOmitted
            $locked = @(ConvertTo-ItemArray (Get-ObjectProperty $omitted 'lockedFiles'))
            $names = New-Object System.Collections.Generic.List[string]
            foreach ($path in $locked) {
                if ($names.Count -ge 3) { break }
                foreach ($holder in (Get-LockHolderNames ([string]$path))) {
                    if ($names.Count -ge 3) { break }
                    $names.Add([string]$holder)
                }
                if ($names.Count -eq 0) {
                    $file = [IO.Path]::GetFileName([string]$path)
                    if (-not [string]::IsNullOrWhiteSpace($file)) { $names.Add($file) }
                }
            }
            if ($names.Count -gt 0) {
                Show-SameFilesMessage $Text (Format-Text ([string]$Text.lockedFiles) @(([string]::Join(', ', $names.ToArray())))) 'Warning'
            }
        }
    } elseif ($state -eq 'cancelled') {
        Show-SameFilesMessage $Text ([string]$Text.scanCancelled) 'Information'
    } elseif ($state -eq 'failed') {
        $detail = [string](Get-ObjectProperty $status 'message')
        if ([string]::IsNullOrWhiteSpace($detail)) { $detail = [string]$Text.scanCancelled }
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @($detail)) 'Error'
    }
    if ($state -ne 'running') {
        Clear-ScanTransientData
    }
}

function Start-DuplicateSearch {
    param($Roots, $Text)
    $status = Read-ScanStatus
    if (Test-ScanRunning $status) {
        Show-SameFilesMessage $Text ([string]$Text.alreadyRunning) 'Information'
        return
    }
    $normalized = New-Object System.Collections.Generic.List[string]
    foreach ($root in (ConvertTo-ItemArray $Roots)) {
        $folder = Get-NormalizedFolder ([string]$root)
        if (-not (Test-FolderExists $folder)) { continue }
        $duplicate = $false
        foreach ($existing in $normalized) {
            if ($existing.Equals($folder, [StringComparison]::OrdinalIgnoreCase)) { $duplicate = $true }
        }
        if (-not $duplicate) { $normalized.Add($folder) }
        if ($normalized.Count -ge 2) { break }
    }
    if ($normalized.Count -eq 0) {
        Show-SameFilesMessage $Text ([string]$Text.needFolder) 'Information'
        return
    }
    $display = if ($normalized.Count -ge 2) {
        $normalized[0] + ' | ' + $normalized[1]
    } else { $normalized[0] }
    Clear-ScanTransientData
    Clear-ScanResultData
    $request = ConvertTo-RootRequest $normalized.ToArray()
    $started = (Set-StorageValue 'scan.cancel' $false) -and
        (Set-StorageValue 'scan.pause' $false) -and
        (Set-StorageValue 'scan.request' $request) -and
        (Write-ScanStatus $display 'running' 'listing' 0 0 '' $PID)
    if (-not $started) {
        Clear-ScanTransientData
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @('Salamatrix storage')) 'Error'
        return
    }
    Wait-ForDuplicateSearch $Text $normalized.ToArray()
}

function Stop-DuplicateSearch {
    param($Text)
    $status = Read-ScanStatus
    if (-not (Test-ScanRunning $status)) {
        Show-SameFilesMessage $Text ([string]$Text.notRunning) 'Information'
        return
    }
    if (-not (Set-StorageValue 'scan.cancel' $true)) {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @('Salamatrix storage')) 'Error'
    }
}

function Show-DuplicateLocation {
    param([string]$Path, $Text)
    $display = ConvertTo-StoredPath $Path
    if ([string]::IsNullOrWhiteSpace($display) -or
        -not [IO.File]::Exists((ConvertTo-ExtendedPath $display))) {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.showFailed) @([string]$Text.groupGone)) 'Warning'
        return
    }
    try {
        $start = New-Object Diagnostics.ProcessStartInfo
        $start.FileName = 'explorer.exe'
        $start.Arguments = '/select,"' + $display.Replace('"', '') + '"'
        $start.UseShellExecute = $true
        [void][Diagnostics.Process]::Start($start)
    } catch {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.showFailed) @($_.Exception.Message)) 'Warning'
    }
}

function Show-DuplicatePreview {
    param([string]$Path, $Text)
    $display = ConvertTo-StoredPath $Path
    if ([string]::IsNullOrWhiteSpace($display)) {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.previewFailed) @([string]$Text.groupGone)) 'Warning'
        return
    }
    $opened = $false
    try { $opened = [bool]$Salamander.ui.Viewer($display) } catch { $opened = $false }
    if (-not $opened) {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.previewFailed) @([string]$Text.groupGone)) 'Warning'
    }
}

function Test-SameFilesShiftDelete {
    $value = Get-ObjectProperty $Salamander.invocation 'shiftDelete'
    if ($value -is [bool]) { return [bool]$value }
    if ($value -is [int] -or $value -is [long] -or $value -is [decimal]) { return [int64]$value -ne 0 }
    $text = [string]$value
    return $text -eq 'true' -or $text -eq 'True' -or $text -eq '1'
}

function Remove-FrameworkCopies {
    param([string[]]$Paths, [bool]$InvertRecycleBin)
    $operations = Get-ObjectProperty $Salamander 'file_operations'
    if ($null -eq $operations) { return 'missing' }
    $stored = New-Object System.Collections.Generic.List[string]
    foreach ($path in $Paths) {
        $display = ConvertTo-StoredPath ([string]$path)
        if (-not [string]::IsNullOrWhiteSpace($display)) { [void]$stored.Add($display) }
    }
    for ($offset = 0; $offset -lt $stored.Count; $offset += 1024) {
        $count = [Math]::Min(1024, $stored.Count - $offset)
        $batch = New-Object string[] $count
        $stored.CopyTo($offset, $batch, 0, $count)
        $result = $null
        try { $result = $operations.DeletePaths($batch, $false, $true, $InvertRecycleBin) } catch { return 'error' }
        $code = [string](Get-ObjectProperty $result 'result')
        if ($code -eq 'cancel') { return 'cancel' }
        if ($code -ne 'ok') { return 'error' }
    }
    return 'ok'
}

function Remove-ExtraCopies {
    param($Text)
    $status = Read-ScanStatus
    if (Test-ScanRunning $status) {
        Show-SameFilesMessage $Text ([string]$Text.busy) 'Information'
        return
    }
    $document = Read-DuplicateGroups
    $groups = Get-ObjectProperty $document 'groups'
    $ids = New-Object System.Collections.Generic.List[string]
    foreach ($id in (Get-RequestedValues 'itemIds')) { $ids.Add([string]$id) }
    if ($ids.Count -eq 0) {
        $focused = Get-ObjectProperty $Salamander.invocation 'item'
        $focusedId = [string](Get-ObjectProperty $focused 'id')
        if (-not [string]::IsNullOrWhiteSpace($focusedId)) { $ids.Add($focusedId) }
    }
    $decision = Get-ExtraCopies $groups $ids.ToArray()
    if ($decision.Paths.Count -eq 0) {
        $message = if ($decision.KeptGroup) { [string]$Text.keptLastCopy } else { [string]$Text.nothingToDelete }
        Show-SameFilesMessage $Text $message 'Information'
        return
    }
    $lines = New-Object System.Collections.Generic.List[string]
    $shown = 0
    foreach ($path in $decision.Paths) {
        if ($shown -ge 12) { $lines.Add('...'); break }
        $lines.Add([IO.Path]::GetFileName([string]$path))
        $shown++
    }
    $answer = [int]$Salamander.ui.MessageBox(
        (Format-Text ([string]$Text.confirmDelete) @($decision.Paths.Count, ([string]::Join("`n", $lines.ToArray())))),
        [string]$Text.errorTitle, 'YesNo', 'Question')
    if ($answer -ne 6) { return }
    $shiftDelete = Test-SameFilesShiftDelete
    $outcome = Remove-FrameworkCopies @($decision.Paths) $shiftDelete
    $removed = New-Object System.Collections.Generic.List[string]
    foreach ($path in $decision.Paths) {
        $display = ConvertTo-StoredPath ([string]$path)
        $stillThere = $false
        try { $stillThere = [IO.File]::Exists((ConvertTo-ExtendedPath $display)) } catch { $stillThere = $true }
        if (-not $stillThere) { $removed.Add([string]$path) }
    }
    if ($removed.Count -eq 0) {
        if ($outcome -eq 'cancel') { return }
        $names = New-Object System.Collections.Generic.List[string]
        foreach ($path in $decision.Paths) {
            if ($names.Count -ge 3) { break }
            foreach ($holder in (Get-LockHolderNames ([string]$path))) {
                if ($names.Count -ge 3) { break }
                $names.Add([string]$holder)
            }
        }
        if ($names.Count -gt 0) {
            Show-SameFilesMessage $Text (Format-Text ([string]$Text.lockedFiles) @(([string]::Join(', ', $names.ToArray())))) 'Warning'
        } else {
            Show-SameFilesMessage $Text ([string]$Text.deleteIncomplete) 'Warning'
        }
        return
    }
    $remaining = New-Object System.Collections.Generic.List[object]
    $gone = @{}
    foreach ($path in $removed) { $gone[$path] = $true }
    foreach ($group in (ConvertTo-ItemArray $groups)) {
        $keptPaths = New-Object System.Collections.Generic.List[string]
        foreach ($path in (Get-GroupPaths $group)) {
            if (-not $gone.ContainsKey([string]$path)) { $keptPaths.Add([string]$path) }
        }
        if ($keptPaths.Count -ge 2) {
            $remaining.Add(@{
                hash = [string](Get-ObjectProperty $group 'hash')
                sha256 = [string](Get-ObjectProperty $group 'sha256')
                size = (Get-Number (Get-ObjectProperty $group 'size'))
                paths = $keptPaths.ToArray()
            })
        }
    }
    $root = [string](Get-ObjectProperty $document 'root')
    [void](Write-GroupsFile $root $remaining.ToArray())
    Show-SameFilesMessage $Text (Format-Text ([string]$Text.deleteDone) @((Format-Count $removed.Count))) 'Information'
    if ($decision.KeptGroup) {
        Show-SameFilesMessage $Text ([string]$Text.keptLastCopy) 'Information'
    }
    if ($outcome -ne 'cancel' -and $removed.Count -lt @($decision.Paths).Count) {
        Show-SameFilesMessage $Text ([string]$Text.deleteIncomplete) 'Warning'
    }
}

if (-not (Test-Path variable:Salamander)) { return }

$handler = [string]$Salamander.command_handler
$resource = Get-SameFilesResource (Get-HostLocale)
$text = $resource.strings

if ($handler -eq 'configureHashes') {
    Show-HashConfiguration $text
    return
}

if ($handler -eq 'scanFolder') {
    $status = Read-ScanStatus
    if (Test-ScanRunning $status) {
        Show-SameFilesMessage $text ([string]$text.alreadyRunning) 'Information'
        return
    }
    $roots = Read-SearchFolders $text
    if ($null -eq $roots) { return }
    Start-DuplicateSearch $roots $text
    return
}

if ($handler -eq 'scanOther') {
    $path = Get-OtherDiskFolder
    if ([string]::IsNullOrWhiteSpace($path)) {
        Show-SameFilesMessage $text ([string]$text.notAFolder) 'Information'
        return
    }
    Start-DuplicateSearch $path $text
    return
}

if ($handler -eq 'stopScan') {
    Stop-DuplicateSearch $text
    return
}

if ($handler -eq 'eraseResults') {
    Erase-DuplicateResults $text
    return
}

if ($handler -eq 'showLocation' -or $handler -eq 'previewFile') {
    $item = Get-ObjectProperty $Salamander.invocation 'item'
    $itemId = [string](Get-ObjectProperty $item 'id')
    if ($itemId.StartsWith('note~')) {
        if ($handler -eq 'showLocation') {
            $status = Read-ScanStatus
            if (Test-ScanRunning $status) {
                Show-SameFilesMessage $text ([string]$text.alreadyRunning) 'Information'
                return
            }
            $roots = Read-SearchFolders $text
            if ($null -ne $roots) { Start-DuplicateSearch $roots $text }
        }
        return
    }
    $document = Read-DuplicateGroups
    $path = Resolve-DuplicatePath (Get-ObjectProperty $document 'groups') $itemId
    if ($handler -eq 'showLocation') { Show-DuplicateLocation $path $text }
    else { Show-DuplicatePreview $path $text }
    return
}

if ($handler -eq 'deleteDuplicates') {
    Remove-ExtraCopies $text
    return
}

if ($handler -ne 'listDuplicates') { return }
$panelPath = ''
try { $panelPath = [string]$Salamander.invocation.path } catch { $panelPath = '' }
$groupId = ''
$parts = New-Object System.Collections.Generic.List[string]
foreach ($part in ($panelPath -split '[\\/]')) {
    if (-not [string]::IsNullOrWhiteSpace([string]$part)) { $parts.Add([string]$part) }
}
if ($parts.Count -ge 2 -and $parts[$parts.Count - 1].StartsWith('g~')) {
    $groupId = $parts[$parts.Count - 1]
}
Show-DuplicateListing $groupId $text
