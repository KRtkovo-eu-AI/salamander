# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Compare two folders as well as one. | A second folder means files that occur in both trees, not only copies inside one folder. | | Grok 4.7 |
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

function Add-SizedFile {
    param($BySize, [string]$Path, [int64]$Length)
    $bucket = $null
    if ($BySize.ContainsKey($Length)) {
        $BySize[$Length].Add($Path)
    } else {
        $bucket = New-Object System.Collections.Generic.List[string]
        $bucket.Add($Path)
        $BySize.Add($Length, $bucket)
    }
    $script:Listed++
    $script:Scanned = $script:Listed
    Update-ScanProgress 'listing' $false
}

function Add-TreeFiles {
    param([string]$Root, $BySize)
    $pending = New-Object System.Collections.Generic.Stack[string]
    $seen = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    $rootIdentity = Get-IdentityPath $Root
    if ($seen.Add($rootIdentity)) {
        $pending.Push((ConvertTo-ExtendedPath $rootIdentity))
    }
    while ($pending.Count -gt 0) {
        if (Test-ScanCancelled) { return }
        $current = $pending.Pop()
        $files = $null
        try { $files = [IO.Directory]::GetFiles($current) } catch { $files = $null }
        if ($null -ne $files) {
            foreach ($file in $files) {
                $stored = ConvertTo-StoredPath $file
                $length = [int64]0
                try { $length = (New-Object IO.FileInfo (ConvertTo-ExtendedPath $stored)).Length }
                catch { continue }
                Add-SizedFile $BySize $stored $length
            }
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
}

function Add-HashGroup {
    param($ByHash, [string]$Hash, [string]$Path)
    if ($ByHash.ContainsKey($Hash)) {
        $ByHash[$Hash].Add($Path)
        return
    }
    $same = New-Object System.Collections.Generic.List[string]
    $same.Add($Path)
    $ByHash.Add($Hash, $same)
}

function Add-HashedFiles {
    param($BySize, $OtherSizes, $ByHash, $SizeByHash)
    foreach ($bucket in $BySize.GetEnumerator()) {
        if (Test-ScanCancelled) { return }
        if ($null -ne $OtherSizes -and -not $OtherSizes.ContainsKey($bucket.Key)) { continue }
        $paths = $bucket.Value
        if ($null -eq $OtherSizes -and $paths.Count -lt 2) {
            $script:Scanned += [int64]$paths.Count
            Update-ScanProgress 'hashing' $false
            continue
        }
        foreach ($path in $paths) {
            if (Test-ScanCancelled) { return }
            $hash = $null
            try { $hash = Get-ContentHash $path } catch { $hash = $null }
            $script:Scanned++
            Update-ScanProgress 'hashing' $false
            if ([string]::IsNullOrWhiteSpace($hash)) { continue }
            Add-HashGroup $ByHash $hash $path
            if (-not $SizeByHash.ContainsKey($hash)) { $SizeByHash[$hash] = [int64]$bucket.Key }
        }
    }
}

function Get-ScanRoots {
    param($Request)
    $roots = New-Object System.Collections.Generic.List[string]
    $seen = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    $rawRoots = $null
    $rootsProperty = $Request.PSObject.Properties['roots']
    if ($null -ne $rootsProperty) { $rawRoots = $rootsProperty.Value }
    $values = @()
    if ($rawRoots -is [string]) { $values = @([string]$rawRoots) }
    elseif ($null -ne $rawRoots) { $values = @($rawRoots) }
    if ($values.Count -eq 0) {
        $rootProperty = $Request.PSObject.Properties['root']
        if ($null -ne $rootProperty) { $values = @([string]$rootProperty.Value) }
    }
    foreach ($value in $values) {
        $root = [string]$value
        if ([string]::IsNullOrWhiteSpace($root)) { continue }
        if ($root.Length -gt 3) { $root = $root.TrimEnd('\') }
        try { $root = [IO.Path]::GetFullPath($root) } catch { }
        if (-not $seen.Add($root)) { continue }
        if (-not [IO.Directory]::Exists((ConvertTo-ExtendedPath $root))) {
            throw 'The folder does not exist.'
        }
        $roots.Add($root)
        if ($roots.Count -ge 2) { break }
    }
    if ($roots.Count -eq 0) { throw 'The folder does not exist.' }
    $script:RequestedRoots = $roots
}

function Invoke-DuplicateScan {
    $requestPath = Join-Path $script:DataDirectory 'request.json'
    $request = Get-Content -LiteralPath $requestPath -Raw -Encoding UTF8 | ConvertFrom-Json
    $script:RequestedRoots = $null
    Get-ScanRoots $request
    $roots = $script:RequestedRoots
    $script:ScanRoot = if ($roots.Count -ge 2) {
        [string]$roots[0] + ' | ' + [string]$roots[1]
    } else { [string]$roots[0] }
    $script:Listed = [int64]0
    $script:Scanned = [int64]0
    $script:Total = [int64]0
    $script:LastReported = [int64]-1000
    $script:LastPhase = ''
    $script:Groups = New-Object System.Collections.Generic.List[object]
    $firstSizes = New-Object 'System.Collections.Generic.Dictionary[long,System.Collections.Generic.List[string]]'
    Write-ScanStatus 'running' 'listing' 0 0 ''
    Add-TreeFiles ([string]$roots[0]) $firstSizes
    $secondSizes = $null
    if ($roots.Count -ge 2) {
        $secondSizes = New-Object 'System.Collections.Generic.Dictionary[long,System.Collections.Generic.List[string]]'
        Add-TreeFiles ([string]$roots[1]) $secondSizes
    }
    if (Test-ScanCancelled) {
        Write-DuplicateGroups
        Write-ScanStatus 'cancelled' 'cancelled' $script:Listed $script:Listed ''
        return
    }

    $candidateCount = [int64]0
    foreach ($bucket in $firstSizes.GetEnumerator()) {
        if ($null -ne $secondSizes -and $secondSizes.ContainsKey($bucket.Key)) {
            $candidateCount += [int64]$bucket.Value.Count
            $candidateCount += [int64]$secondSizes[$bucket.Key].Count
        }
    }
    $script:Total = if ($null -eq $secondSizes) { $script:Listed } else { $candidateCount }
    $script:Scanned = [int64]0
    $script:LastReported = [int64]-1000
    Update-ScanProgress 'hashing' $true
    $firstHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
    $sizeByHash = @{}
    Add-HashedFiles $firstSizes $secondSizes $firstHashes $sizeByHash
    $secondHashes = $null
    if ($null -ne $secondSizes -and -not (Test-ScanCancelled)) {
        $secondHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        Add-HashedFiles $secondSizes $firstSizes $secondHashes $sizeByHash
    }
    if (-not (Test-ScanCancelled)) {
        if ($null -eq $secondHashes) {
            foreach ($sameHash in $firstHashes.GetEnumerator()) {
                if ($sameHash.Value.Count -lt 2) { continue }
                $script:Groups.Add(@{
                    hash = [string]$sameHash.Key
                    size = [int64]$sizeByHash[$sameHash.Key]
                    paths = $sameHash.Value.ToArray()
                })
                Write-DuplicateGroups
            }
        } else {
            foreach ($sameHash in $firstHashes.GetEnumerator()) {
                if (-not $secondHashes.ContainsKey($sameHash.Key)) { continue }
                $seen = [System.Collections.Generic.HashSet[string]]::new(
                    [StringComparer]::OrdinalIgnoreCase)
                $paths = New-Object System.Collections.Generic.List[string]
                foreach ($path in $sameHash.Value) {
                    if ($seen.Add([string]$path)) { $paths.Add([string]$path) }
                }
                foreach ($path in $secondHashes[$sameHash.Key]) {
                    if ($seen.Add([string]$path)) { $paths.Add([string]$path) }
                }
                if ($paths.Count -lt 2) { continue }
                $script:Groups.Add(@{
                    hash = [string]$sameHash.Key
                    size = [int64]$sizeByHash[$sameHash.Key]
                    paths = $paths.ToArray()
                })
                Write-DuplicateGroups
            }
        }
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
