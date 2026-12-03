# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Find duplicate files by size and SHA-256. | A folder search has to keep running after the panel script returns. | | Grok 4.7 |
param(
    [Parameter(Mandatory = $true)][string]$DataDir
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = 'Stop'

function Limit-ScanText {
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

function Get-IdentityPath {
    param([string]$Path)
    $stored = ConvertTo-StoredPath $Path
    if ($stored.Length -gt 3) { return $stored.TrimEnd('\') }
    return $stored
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

function Test-ScanCancelled {
    return [IO.File]::Exists((Join-Path $script:DataDirectory 'cancel.flag'))
}

function Write-ScanStatus {
    param(
        [string]$State, [string]$Phase, [long]$Scanned, [long]$Total, [string]$Message)
    $message = Limit-ScanText ([string]$Message) 400
    $payload = [pscustomobject]@{
        state = [string]$State
        phase = [string]$Phase
        root = [string]$script:ScanRoot
        scanned = $Scanned
        total = $Total
        pid = $PID
        message = $message
    }
    Write-AtomicText (Join-Path $script:DataDirectory 'status.json') (
        $payload | ConvertTo-Json -Compress)
}

function Update-ScanProgress {
    param([string]$Phase, [bool]$Force)
    if (-not $Force -and $Phase -eq $script:LastPhase -and
        ($script:Scanned - $script:LastReported) -lt 32) { return }
    $script:LastPhase = $Phase
    $script:LastReported = $script:Scanned
    Write-ScanStatus 'running' $Phase $script:Scanned $script:Total ''
}

function Write-DuplicateGroups {
    $rootJson = $script:ScanRoot | ConvertTo-Json -Compress
    $items = New-Object System.Collections.Generic.List[string]
    foreach ($group in $script:Groups) {
        $paths = New-Object System.Collections.Generic.List[string]
        foreach ($path in $group.paths) {
            $paths.Add(($path | ConvertTo-Json -Compress))
        }
        $hashJson = $group.hash | ConvertTo-Json -Compress
        $sizeText = ([int64]$group.size).ToString(
            [Globalization.CultureInfo]::InvariantCulture)
        $items.Add('{"hash":' + $hashJson + ',"size":' + $sizeText +
            ',"paths":[' + [string]::Join(',', $paths.ToArray()) + ']}')
    }
    $json = '{"root":' + $rootJson + ',"groups":[' +
        [string]::Join(',', $items.ToArray()) + ']}'
    Write-AtomicText (Join-Path $script:DataDirectory 'groups.json') $json
}

function Get-ContentHash {
    param([string]$Path)
    $sha = [Security.Cryptography.SHA256]::Create()
    $stream = $null
    try {
        $stream = [IO.File]::Open(
            (ConvertTo-ExtendedPath $Path),
            [IO.FileMode]::Open,
            [IO.FileAccess]::Read,
            [IO.FileShare]::Read)
        $buffer = New-Object byte[] 1048576
        while ($true) {
            if (Test-ScanCancelled) { return $null }
            $read = $stream.Read($buffer, 0, $buffer.Length)
            if ($read -le 0) { break }
            [void]$sha.TransformBlock($buffer, 0, $read, $buffer, 0)
        }
        [void]$sha.TransformFinalBlock($buffer, 0, 0)
        return ([BitConverter]::ToString($sha.Hash)).Replace('-', '')
    } finally {
        if ($null -ne $stream) { $stream.Dispose() }
        $sha.Dispose()
    }
}

function Add-ListedFile {
    param([string]$Path)
    $stored = ConvertTo-StoredPath $Path
    $length = [int64]0
    try { $length = (New-Object IO.FileInfo (ConvertTo-ExtendedPath $stored)).Length }
    catch { return }
    $bucket = $null
    if ($script:BySize.ContainsKey($length)) {
        $script:BySize[$length].Add($stored)
    } else {
        $bucket = New-Object System.Collections.Generic.List[string]
        $bucket.Add($stored)
        $script:BySize.Add($length, $bucket)
    }
    $script:Listed++
    $script:Scanned = $script:Listed
    Update-ScanProgress 'listing' $false
}

function Invoke-DuplicateScan {
    $requestPath = Join-Path $script:DataDirectory 'request.json'
    $request = Get-Content -LiteralPath $requestPath -Raw -Encoding UTF8 | ConvertFrom-Json
    $root = [string]$request.root
    if ($root.Length -gt 3) { $root = $root.TrimEnd('\') }
    try { $root = [IO.Path]::GetFullPath($root) } catch { }
    if (-not [IO.Directory]::Exists((ConvertTo-ExtendedPath $root))) {
        throw 'The folder does not exist.'
    }
    $script:ScanRoot = $root
    $script:Listed = [int64]0
    $script:Scanned = [int64]0
    $script:Total = [int64]0
    $script:LastReported = [int64]-1000
    $script:LastPhase = ''
    $script:Groups = New-Object System.Collections.Generic.List[object]
    $script:BySize = New-Object 'System.Collections.Generic.Dictionary[long,System.Collections.Generic.List[string]]'
    Write-ScanStatus 'running' 'listing' 0 0 ''

    $pending = New-Object System.Collections.Generic.Stack[string]
    $seen = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    $rootIdentity = Get-IdentityPath $root
    if ($seen.Add($rootIdentity)) {
        $pending.Push((ConvertTo-ExtendedPath $rootIdentity))
    }
    while ($pending.Count -gt 0) {
        if (Test-ScanCancelled) { break }
        $current = $pending.Pop()
        $files = $null
        try { $files = [IO.Directory]::GetFiles($current) } catch { $files = $null }
        if ($null -ne $files) {
            foreach ($file in $files) { Add-ListedFile $file }
        }
        $directories = $null
        try { $directories = [IO.Directory]::GetDirectories($current) }
        catch { $directories = $null }
        if ($null -eq $directories) { continue }
        foreach ($directory in $directories) {
            $identity = Get-IdentityPath $directory
            if ([string]::IsNullOrWhiteSpace($identity)) { continue }
            if (-not $seen.Add($identity)) { continue }
            $pending.Push((ConvertTo-ExtendedPath $identity))
        }
    }

    if (Test-ScanCancelled) {
        Write-DuplicateGroups
        Write-ScanStatus 'cancelled' 'cancelled' $script:Listed $script:Listed ''
        return
    }

    $script:Total = $script:Listed
    $script:Scanned = [int64]0
    $script:LastReported = [int64]-1000
    Update-ScanProgress 'hashing' $true
    foreach ($bucket in $script:BySize.GetEnumerator()) {
        if (Test-ScanCancelled) { break }
        $paths = $bucket.Value
        if ($paths.Count -lt 2) {
            $script:Scanned += [int64]$paths.Count
            Update-ScanProgress 'hashing' $false
            continue
        }
        $byHash = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        foreach ($path in $paths) {
            if (Test-ScanCancelled) { break }
            $hash = $null
            try { $hash = Get-ContentHash $path } catch { $hash = $null }
            if (Test-ScanCancelled) { break }
            $script:Scanned++
            Update-ScanProgress 'hashing' $false
            if ([string]::IsNullOrWhiteSpace($hash)) { continue }
            $same = $null
            if ($byHash.ContainsKey($hash)) {
                $byHash[$hash].Add($path)
            } else {
                $same = New-Object System.Collections.Generic.List[string]
                $same.Add($path)
                $byHash.Add($hash, $same)
            }
        }
        $added = $false
        foreach ($sameHash in $byHash.GetEnumerator()) {
            if ($sameHash.Value.Count -lt 2) { continue }
            $script:Groups.Add(@{
                hash = [string]$sameHash.Key
                size = [int64]$bucket.Key
                paths = $sameHash.Value.ToArray()
            })
            $added = $true
        }
        if ($added) { Write-DuplicateGroups }
        if (Test-ScanCancelled) { break }
    }

    Write-DuplicateGroups
    if (Test-ScanCancelled) {
        Write-ScanStatus 'cancelled' 'cancelled' $script:Scanned $script:Total ''
    } else {
        $script:Scanned = $script:Total
        Write-ScanStatus 'complete' 'complete' $script:Scanned $script:Total ''
    }
}

$script:DataDirectory = [IO.Path]::GetFullPath($DataDir)
$script:ScanRoot = ''
$script:Groups = New-Object System.Collections.Generic.List[object]
try {
    Invoke-DuplicateScan
} catch {
    $detail = Limit-ScanText ([string]$_.Exception.Message) 400
    try { Write-ScanStatus 'failed' 'failed' 0 0 $detail } catch { }
    exit 1
}
