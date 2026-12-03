# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Open a native folder dialog and read the other panel. | The prompt row opened Explorer, and Scan other panel ignored a disk folder. | | Grok 4.7 |
# | 2026-12-03 | Browse duplicate files from a Salamatrix panel. | Folder search, Explorer, and delete keep the Same Files rules. | | Grok 4.7 |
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

function Get-SameFilesDirectory {
    $root = [string]$env:LOCALAPPDATA
    if ([string]::IsNullOrWhiteSpace($root)) { $root = [string]$env:TEMP }
    if ([string]::IsNullOrWhiteSpace($root)) { return '' }
    return (Join-Path $root 'Open Samandarin\same-files')
}

function Write-AtomicText {
    param([string]$Path, [string]$Text)
    $directory = [IO.Path]::GetDirectoryName($Path)
    if (-not [IO.Directory]::Exists($directory)) {
        [void][IO.Directory]::CreateDirectory($directory)
    }
    $temporary = $Path + '.tmp'
    $encoding = New-Object Text.UTF8Encoding $false
    [IO.File]::WriteAllText($temporary, $Text, $encoding)
    try {
        if ([IO.File]::Exists($Path)) {
            [IO.File]::Replace($temporary, $Path, $null)
        } else {
            [IO.File]::Move($temporary, $Path)
        }
    } catch {
        if ([IO.File]::Exists($Path)) { [IO.File]::Delete($Path) }
        if ([IO.File]::Exists($temporary)) { [IO.File]::Move($temporary, $Path) }
    }
}

function Read-JsonFile {
    param([string]$Path)
    if ([string]::IsNullOrWhiteSpace($Path) -or -not [IO.File]::Exists($Path)) { return $null }
    $text = [IO.File]::ReadAllText($Path, [Text.Encoding]::UTF8)
    if ([string]::IsNullOrWhiteSpace($text)) { return $null }
    return ($text | ConvertFrom-Json)
}

function Read-ScanStatus {
    param([string]$DataDir)
    return (Read-JsonFile (Join-Path $DataDir 'status.json'))
}

function Read-DuplicateGroups {
    param([string]$DataDir)
    return (Read-JsonFile (Join-Path $DataDir 'groups.json'))
}

function Write-ScanStatusFile {
    param(
        [string]$DataDir, [string]$Root, [string]$State, [string]$Phase,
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
    Write-AtomicText (Join-Path $DataDir 'status.json') ($payload | ConvertTo-Json -Compress)
}

function Write-GroupsFile {
    param([string]$DataDir, [string]$Root, $Groups)
    $rootJson = [string]$Root | ConvertTo-Json -Compress
    $items = New-Object System.Collections.Generic.List[string]
    foreach ($group in (ConvertTo-ItemArray $Groups)) {
        $hash = [string](Get-ObjectProperty $group 'hash')
        $sizeText = (Get-Number (Get-ObjectProperty $group 'size')).ToString(
            [Globalization.CultureInfo]::InvariantCulture)
        $paths = New-Object System.Collections.Generic.List[string]
        foreach ($path in (ConvertTo-ItemArray (Get-ObjectProperty $group 'paths'))) {
            $paths.Add(([string]$path | ConvertTo-Json -Compress))
        }
        $hashJson = $hash | ConvertTo-Json -Compress
        $items.Add('{"hash":' + $hashJson + ',"size":' + $sizeText +
            ',"paths":[' + [string]::Join(',', $paths.ToArray()) + ']}')
    }
    $json = '{"root":' + $rootJson + ',"groups":[' +
        [string]::Join(',', $items.ToArray()) + ']}'
    Write-AtomicText (Join-Path $DataDir 'groups.json') $json
}

function Test-ScanRunning {
    param($Status, [string]$DataDir)
    if ($null -eq $Status) { return $false }
    if ([string](Get-ObjectProperty $Status 'state') -ne 'running') { return $false }
    $processId = [int](Get-Number (Get-ObjectProperty $Status 'pid'))
    if ($processId -le 0) {
        $path = Join-Path $DataDir 'status.json'
        if (-not [IO.File]::Exists($path)) { return $false }
        $age = [DateTime]::UtcNow - [IO.File]::GetLastWriteTimeUtc($path)
        return $age.TotalSeconds -lt 20
    }
    try {
        $process = [Diagnostics.Process]::GetProcessById($processId)
        return -not $process.HasExited
    } catch {
        return $false
    }
}

function Get-CommonFileName {
    param($Paths)
    $counts = @{}
    $first = ''
    foreach ($path in (ConvertTo-ItemArray $Paths)) {
        $name = [IO.Path]::GetFileName([string]$path)
        if ([string]::IsNullOrWhiteSpace($name)) { continue }
        if ([string]::IsNullOrWhiteSpace($first)) { $first = $name }
        if ($counts.ContainsKey($name)) { $counts[$name] = [int]$counts[$name] + 1 }
        else { $counts[$name] = 1 }
    }
    $best = $first
    $bestCount = -1
    foreach ($key in @($counts.Keys)) {
        if ([int]$counts[$key] -gt $bestCount) {
            $best = [string]$key
            $bestCount = [int]$counts[$key]
        }
    }
    if ([string]::IsNullOrWhiteSpace($best)) { return 'file' }
    return $best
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
        [string]$Copies, [string]$Path, [string]$Hash, [string]$FileIcon,
        [bool]$Note)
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
    } elseif (-not [string]::IsNullOrWhiteSpace($FileIcon)) {
        $item.fileIcon = [string]$FileIcon
    }
    return $item
}

function Publish-DuplicateItems {
    param($Items)
    $batch = New-Object System.Collections.Generic.List[object]
    foreach ($item in $Items) {
        $batch.Add($item)
        if ($batch.Count -ge 256) {
            [void]$Salamander.file_system.UpdateItems($batch.ToArray())
            $batch.Clear()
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

function Show-DuplicateListing {
    param([string]$DataDir, [string]$GroupId, $Text)
    $items = New-Object System.Collections.Generic.List[object]
    $status = $null
    $document = $null
    try { $status = Read-ScanStatus $DataDir } catch { $status = $null }
    try { $document = Read-DuplicateGroups $DataDir } catch { $document = $null }
    if ($null -ne $status -and
        -not (Test-ScanRunning $status $DataDir) -and
        [string](Get-ObjectProperty $status 'state') -eq 'running') {
        $message = [string](Get-ObjectProperty $status 'message')
        if ([string]::IsNullOrWhiteSpace($message)) { $message = [string]$Text.scanCancelled }
        Write-ScanStatusFile $DataDir ([string](Get-ObjectProperty $status 'root')) `
            'failed' 'failed' 0 0 $message 0
        $status = Read-ScanStatus $DataDir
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
        $shown = 0
        $limit = 4000
        for ($i = 0; $i -lt $paths.Length; $i++) {
            if ($shown -ge $limit) { break }
            $path = [string]$paths[$i]
            $name = Add-UniqueName ([IO.Path]::GetFileName($path)) $used
            $items.Add((New-DuplicateItem -Id ('f~' + $hash + '~' + (Format-Count $i)) `
                -Name $name -Directory $false -Size $size -Copies $copies `
                -Path (Get-ParentDirectory $path) -Hash $hash -FileIcon $path -Note $false))
            $shown++
        }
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
        $progress = if ($phase -eq 'hashing') {
            Format-Text ([string]$Text.comparing) @((Format-Count $scanned), (Format-Count $total))
        } else {
            Format-Text ([string]$Text.listing) @((Format-Count $scanned))
        }
        $items.Add((New-DuplicateItem -Id 'note~status' -Name $progress -Directory $false `
            -Size '' -Copies '' -Path $root -Hash '' -FileIcon '' -Note $true))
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
    $limit = 4000
    foreach ($group in $listed) {
        if ($shown -ge $limit) { break }
        $paths = Get-GroupPaths $group
        if ($paths.Length -lt 2) { continue }
        $hash = [string](Get-ObjectProperty $group 'hash')
        if ([string]::IsNullOrWhiteSpace($hash)) { continue }
        $name = Add-UniqueName (Get-CommonFileName $paths) $used
        $items.Add((New-DuplicateItem -Id ('g~' + $hash) -Name $name -Directory $true `
            -Size (Format-Count (Get-Number (Get-ObjectProperty $group 'size'))) `
            -Copies (Format-Count $paths.Length) -Path $root -Hash $hash `
            -FileIcon ([string]$paths[0]) -Note $false))
        $shown++
    }
    if ($listed.Length -gt $shown) {
        $items.Add((New-DuplicateItem -Id 'note~more' `
            -Name (Format-Text ([string]$Text.moreItems) @($shown, ($listed.Length - $shown))) `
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
            $status = Read-ScanStatus (Get-SameFilesDirectory)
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

function Get-WindowsPowerShell {
    $candidate = ''
    if (-not [string]::IsNullOrWhiteSpace([string]$env:SystemRoot)) {
        $candidate = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
    }
    if (-not [string]::IsNullOrWhiteSpace($candidate) -and [IO.File]::Exists($candidate)) {
        return $candidate
    }
    return 'powershell.exe'
}

function Format-QuotedArgument {
    param([string]$Value)
    return '"' + ([string]$Value).Replace('"', '') + '"'
}

function ConvertTo-ProgressInt {
    param([long]$Value)
    if ($Value -lt 0) { return 0 }
    if ($Value -gt 2147483647) { return 2147483647 }
    return [int]$Value
}

function Wait-ForDuplicateSearch {
    param([string]$DataDir, $Text, $Process)
    $watch = [Diagnostics.Stopwatch]::StartNew()
    $progress = $null
    try {
        $progress = $Salamander.ui.Progress([string]$Text.searchTitle, 1, $false, $false, $true)
    } catch { $progress = $null }
    $cancelled = $false
    try {
        while ($watch.Elapsed.TotalSeconds -lt 90) {
            if ($null -ne $Process -and $Process.HasExited) { break }
            $status = $null
            try { $status = Read-ScanStatus $DataDir } catch { $status = $null }
            $state = [string](Get-ObjectProperty $status 'state')
            if (-not [string]::IsNullOrWhiteSpace($state) -and $state -ne 'running') { break }
            if ($null -ne $progress) {
                $phase = [string](Get-ObjectProperty $status 'phase')
                $scanned = Get-Number (Get-ObjectProperty $status 'scanned')
                $total = Get-Number (Get-ObjectProperty $status 'total')
                $label = if ($phase -eq 'hashing') {
                    Format-Text ([string]$Text.comparing) @((Format-Count $scanned), (Format-Count $total))
                } else {
                    Format-Text ([string]$Text.listing) @((Format-Count $scanned))
                }
                $position = 0
                $maximum = 1
                if ($phase -eq 'hashing' -and $total -gt 0) {
                    $position = ConvertTo-ProgressInt $scanned
                    $maximum = ConvertTo-ProgressInt $total
                }
                $continued = $progress.Update($position, $maximum, $label, $true)
                $dialogCancelled = $false
                try { $dialogCancelled = [bool]$progress.IsCancelled() } catch { $dialogCancelled = $false }
                if ($continued -eq $false -or $dialogCancelled) { $cancelled = $true; break }
            }
            Start-Sleep -Milliseconds 250
        }
    } finally {
        if ($null -ne $progress) {
            try { $progress.Close() } catch {}
        }
    }
    if ($cancelled) {
        $encoding = New-Object Text.UTF8Encoding $false
        [IO.File]::WriteAllText((Join-Path $DataDir 'cancel.flag'), 'stop', $encoding)
        Show-SameFilesMessage $Text ([string]$Text.scanCancelled) 'Information'
        return
    }
    $status = $null
    try { $status = Read-ScanStatus $DataDir } catch { $status = $null }
    $state = [string](Get-ObjectProperty $status 'state')
    if ($state -eq 'complete') {
        $document = Read-DuplicateGroups $DataDir
        $count = Measure-DuplicateFiles (Get-ObjectProperty $document 'groups')
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanComplete) @((Format-Count $count))) 'Information'
    } elseif ($state -eq 'cancelled') {
        Show-SameFilesMessage $Text ([string]$Text.scanCancelled) 'Information'
    } elseif ($state -eq 'failed') {
        $detail = [string](Get-ObjectProperty $status 'message')
        if ([string]::IsNullOrWhiteSpace($detail)) { $detail = [string]$Text.scanCancelled }
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @($detail)) 'Error'
    } elseif ($null -ne $Process -and $Process.HasExited -and $state -eq 'running') {
        Write-ScanStatusFile $DataDir ([string](Get-ObjectProperty $status 'root')) `
            'failed' 'failed' 0 0 ([string]$Text.scanCancelled) 0
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @([string]$Text.scanCancelled)) 'Error'
    }
}

function Start-DuplicateSearch {
    param($Roots, $Text)
    $dataDir = Get-SameFilesDirectory
    if ([string]::IsNullOrWhiteSpace($dataDir)) {
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @('TEMP')) 'Error'
        return
    }
    if (-not [IO.Directory]::Exists($dataDir)) {
        [void][IO.Directory]::CreateDirectory($dataDir)
    }
    $status = Read-ScanStatus $dataDir
    if (Test-ScanRunning $status $dataDir) {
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
    $cancelPath = Join-Path $dataDir 'cancel.flag'
    if ([IO.File]::Exists($cancelPath)) { [IO.File]::Delete($cancelPath) }
    Write-AtomicText (Join-Path $dataDir 'request.json') (ConvertTo-RootRequest $normalized.ToArray())
    Write-GroupsFile $dataDir $display @()
    Write-ScanStatusFile $dataDir $display 'running' 'listing' 0 0 '' 0
    $scriptPath = Join-Path $PSScriptRoot 'scan.ps1'
    $start = New-Object Diagnostics.ProcessStartInfo
    $start.FileName = Get-WindowsPowerShell
    $start.Arguments = '-NoProfile -File ' + (Format-QuotedArgument $scriptPath) +
        ' -DataDir ' + (Format-QuotedArgument $dataDir)
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.WorkingDirectory = $PSScriptRoot
    $process = $null
    try { $process = [Diagnostics.Process]::Start($start) }
    catch {
        Write-ScanStatusFile $dataDir $display 'failed' 'failed' 0 0 $_.Exception.Message 0
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @($_.Exception.Message)) 'Error'
        return
    }
    if ($null -eq $process) {
        Write-ScanStatusFile $dataDir $display 'failed' 'failed' 0 0 ([string]$Text.scanCancelled) 0
        Show-SameFilesMessage $Text (Format-Text ([string]$Text.scanFailed) @([string]$Text.scanCancelled)) 'Error'
        return
    }
    Wait-ForDuplicateSearch $dataDir $Text $process
}

function Stop-DuplicateSearch {
    param($Text)
    $dataDir = Get-SameFilesDirectory
    $status = Read-ScanStatus $dataDir
    if (-not (Test-ScanRunning $status $dataDir)) {
        Show-SameFilesMessage $Text ([string]$Text.notRunning) 'Information'
        return
    }
    $encoding = New-Object Text.UTF8Encoding $false
    [IO.File]::WriteAllText((Join-Path $dataDir 'cancel.flag'), 'stop', $encoding)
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

function Remove-DuplicateFile {
    param([string]$Path)
    $extended = ConvertTo-ExtendedPath $Path
    $info = New-Object IO.FileInfo $extended
    if (-not $info.Exists) { return $false }
    if ($info.IsReadOnly) { $info.IsReadOnly = $false }
    [IO.File]::Delete($extended)
    return $true
}

function Remove-ExtraCopies {
    param($Text)
    $dataDir = Get-SameFilesDirectory
    $status = Read-ScanStatus $dataDir
    if (Test-ScanRunning $status $dataDir) {
        Show-SameFilesMessage $Text ([string]$Text.busy) 'Information'
        return
    }
    $document = Read-DuplicateGroups $dataDir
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
    $removed = New-Object System.Collections.Generic.List[string]
    $failed = $false
    foreach ($path in $decision.Paths) {
        $deleted = $false
        try { $deleted = [bool](Remove-DuplicateFile ([string]$path)) }
        catch { $deleted = $false }
        if ($deleted) { $removed.Add([string]$path) } else { $failed = $true }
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
                size = (Get-Number (Get-ObjectProperty $group 'size'))
                paths = $keptPaths.ToArray()
            })
        }
    }
    $root = [string](Get-ObjectProperty $document 'root')
    Write-GroupsFile $dataDir $root $remaining.ToArray()
    Show-SameFilesMessage $Text (Format-Text ([string]$Text.deleteDone) @((Format-Count $removed.Count))) 'Information'
    if ($decision.KeptGroup) {
        Show-SameFilesMessage $Text ([string]$Text.keptLastCopy) 'Information'
    }
    if ($failed) {
        Show-SameFilesMessage $Text ([string]$Text.deleteIncomplete) 'Warning'
    }
}

if (-not (Test-Path variable:Salamander)) { return }

$handler = [string]$Salamander.command_handler
$resource = Get-SameFilesResource (Get-HostLocale)
$text = $resource.strings
$dataDir = Get-SameFilesDirectory

if ($handler -eq 'scanFolder') {
    $status = Read-ScanStatus $dataDir
    if (Test-ScanRunning $status $dataDir) {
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

if ($handler -eq 'showLocation' -or $handler -eq 'previewFile') {
    $item = Get-ObjectProperty $Salamander.invocation 'item'
    $itemId = [string](Get-ObjectProperty $item 'id')
    if ($itemId.StartsWith('note~')) {
        if ($handler -eq 'showLocation') {
            $status = Read-ScanStatus $dataDir
            if (Test-ScanRunning $status $dataDir) {
                Show-SameFilesMessage $text ([string]$text.alreadyRunning) 'Information'
                return
            }
            $roots = Read-SearchFolders $text
            if ($null -ne $roots) { Start-DuplicateSearch $roots $text }
        }
        return
    }
    $document = Read-DuplicateGroups $dataDir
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
Show-DuplicateListing $dataDir $groupId $text
