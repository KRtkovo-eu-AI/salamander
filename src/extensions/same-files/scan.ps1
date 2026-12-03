# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Report the current file and honor pause. | The copy dialog needs the file name, both bars, and a pause the scanner waits on. | | Grok 4.7 |
# | 2026-12-03 | Keep the status file writable while the panel reads it. | A sharing failure on status.json cancelled the whole search. | | Grok 4.7 |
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
    $encoding = New-Object Text.UTF8Encoding $false
    $bytes = $encoding.GetBytes([string]$Text)
    $last = $null
    for ($attempt = 0; $attempt -lt 8; $attempt++) {
        $stream = $null
        try {
            $stream = New-Object IO.FileStream(
                $Path,
                [IO.FileMode]::Create,
                [IO.FileAccess]::Write,
                [IO.FileShare]::ReadWrite)
            $stream.Write($bytes, 0, $bytes.Length)
            $stream.Flush()
            return
        } catch {
            $last = $_
            Start-Sleep -Milliseconds (25 * ($attempt + 1))
        } finally {
            if ($null -ne $stream) { $stream.Dispose() }
        }
    }
    if ($null -ne $last) { throw $last }
}

function Get-IoKind {
    param($ErrorRecord)
    $exception = $null
    if ($ErrorRecord -is [System.Exception]) { $exception = $ErrorRecord }
    elseif ($null -ne $ErrorRecord) { $exception = $ErrorRecord.Exception }
    $current = $exception
    while ($null -ne $current) {
        if ($current -is [UnauthorizedAccessException]) { return 'denied' }
        if ($current -is [IO.IOException]) {
            $code = 0
            try { $code = [int]($current.HResult -band 0xFFFF) } catch { $code = 0 }
            if ($code -eq 5) { return 'denied' }
            if ($code -eq 32 -or $code -eq 33) { return 'locked' }
        }
        $current = $current.InnerException
    }
    return 'other'
}

function Add-OmittedPath {
    param($List, [string]$Path)
    $stored = Get-IdentityPath (ConvertTo-StoredPath $Path)
    if ([string]::IsNullOrWhiteSpace($stored)) { return }
    foreach ($existing in $List) {
        if (([string]$existing).Equals($stored, [StringComparison]::OrdinalIgnoreCase)) { return }
    }
    [void]$List.Add($stored)
}

function ConvertTo-JsonStringList {
    param($Values)
    $items = New-Object System.Collections.Generic.List[string]
    foreach ($value in $Values) {
        $items.Add(([string]$value | ConvertTo-Json -Compress))
    }
    return '[' + [string]::Join(',', $items.ToArray()) + ']'
}

function Write-OmittedDocument {
    $json = '{"deniedDirectories":' + (ConvertTo-JsonStringList $script:DeniedDirectories) +
        ',"deniedFiles":' + (ConvertTo-JsonStringList $script:DeniedFiles) +
        ',"lockedFiles":' + (ConvertTo-JsonStringList $script:LockedFiles) + '}'
    Write-AtomicText (Join-Path $script:DataDirectory 'omitted.json') $json
}

function Remove-RecoveryCatalog {
    foreach ($name in @('hashes.txt', 'singles.txt')) {
        $path = Join-Path $script:DataDirectory $name
        try { if ([IO.File]::Exists($path)) { [IO.File]::Delete($path) } } catch {}
    }
}

function Write-RecoveryFiles {
    param($FirstSizes, $SecondSizes, $FirstHashes, $SecondHashes, $SizeByHash)
    Write-OmittedDocument
    if ((Test-ScanCancelled) -or
        ($script:DeniedDirectories.Count -eq 0 -and $script:DeniedFiles.Count -eq 0)) {
        if (-not (Test-ScanCancelled)) { Remove-RecoveryCatalog }
        return
    }
    $hashed = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    $lines = New-Object System.Collections.Generic.List[string]
    foreach ($table in @($FirstHashes, $SecondHashes)) {
        if ($null -eq $table) { continue }
        foreach ($entry in $table.GetEnumerator()) {
            $hash = [string]$entry.Key
            $size = [int64]0
            if ($null -ne $SizeByHash -and $SizeByHash.ContainsKey($hash)) {
                $size = [int64]$SizeByHash[$hash]
            }
            foreach ($path in $entry.Value) {
                if (-not $hashed.Add([string]$path)) { continue }
                $lines.Add(
                    '{"hash":' + ($hash | ConvertTo-Json -Compress) +
                    ',"size":' + $size.ToString([Globalization.CultureInfo]::InvariantCulture) +
                    ',"path":' + (([string]$path) | ConvertTo-Json -Compress) + '}')
            }
        }
    }
    Write-AtomicText (Join-Path $script:DataDirectory 'hashes.txt') (
        [string]::Join("`n", $lines.ToArray()))
    $singleLines = New-Object System.Collections.Generic.List[string]
    foreach ($table in @($FirstSizes, $SecondSizes)) {
        if ($null -eq $table) { continue }
        foreach ($bucket in $table.GetEnumerator()) {
            $size = [int64]$bucket.Key
            foreach ($path in $bucket.Value) {
                if ($hashed.Contains([string]$path)) { continue }
                $singleLines.Add(
                    '{"size":' + $size.ToString([Globalization.CultureInfo]::InvariantCulture) +
                    ',"path":' + (([string]$path) | ConvertTo-Json -Compress) + '}')
            }
        }
    }
    Write-AtomicText (Join-Path $script:DataDirectory 'singles.txt') (
        [string]::Join("`n", $singleLines.ToArray()))
}

function Test-ScanCancelled {
    return [IO.File]::Exists((Join-Path $script:DataDirectory 'cancel.flag'))
}

function Test-ScanPaused {
    return [IO.File]::Exists((Join-Path $script:DataDirectory 'pause.flag'))
}

function Wait-IfScanPaused {
    while ((Test-ScanPaused) -and -not (Test-ScanCancelled)) {
        Start-Sleep -Milliseconds 100
    }
}

function Add-ByteTotal {
    param([int64]$Size, [int64]$Count)
    if ($Size -le 0 -or $Count -le 0) { return }
    if ($Size -gt [int64]::MaxValue / $Count) {
        $script:TotalBytes = [int64]::MaxValue
        return
    }
    $product = $Size * $Count
    if ([int64]::MaxValue - $script:TotalBytes -lt $product) {
        $script:TotalBytes = [int64]::MaxValue
        return
    }
    $script:TotalBytes += $product
}

function Add-DoneBytes {
    param([int64]$Size)
    if ($Size -le 0) { return }
    if ([int64]::MaxValue - $script:DoneBytes -lt $Size) {
        $script:DoneBytes = [int64]::MaxValue
        return
    }
    $script:DoneBytes += $Size
}

function Write-ScanStatus {
    param(
        [string]$State, [string]$Phase, [long]$Scanned, [long]$Total, [string]$Message)
    $message = Limit-ScanText ([string]$Message) 400
    $done = [int64]$script:DoneBytes
    $partial = [int64]$script:FileDone
    if ($partial -gt 0 -and [int64]::MaxValue - $done -lt $partial) { $done = [int64]::MaxValue }
    else { $done += $partial }
    $payload = [pscustomobject]@{
        state = [string]$State
        phase = [string]$Phase
        root = [string]$script:ScanRoot
        path = Limit-ScanText ([string]$script:CurrentPath) 4096
        scanned = $Scanned
        total = $Total
        fileDone = [int64]$script:FileDone
        fileSize = [int64]$script:FileSize
        doneBytes = $done
        totalBytes = [int64]$script:TotalBytes
        pid = $PID
        message = $message
    }
    Write-AtomicText (Join-Path $script:DataDirectory 'status.json') (
        $payload | ConvertTo-Json -Compress)
}

function Update-ScanProgress {
    param([string]$Phase, [bool]$Force)
    $now = [Environment]::TickCount
    $elapsed = $now - $script:LastTick
    if ($elapsed -lt 0) { $elapsed = 1000 }
    if (-not $Force -and $elapsed -lt 200 -and
        $Phase -eq $script:LastPhase -and
        ($script:Scanned - $script:LastReported) -lt 32) { return }
    $script:LastPhase = $Phase
    $script:LastReported = $script:Scanned
    $script:LastPath = [string]$script:CurrentPath
    $script:LastTick = $now
    try { Write-ScanStatus 'running' $Phase $script:Scanned $script:Total '' } catch {}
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
            ([IO.FileShare]::ReadWrite -bor [IO.FileShare]::Delete))
        $buffer = New-Object byte[] 1048576
        while ($true) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return $null }
            $read = $stream.Read($buffer, 0, $buffer.Length)
            if ($read -le 0) { break }
            [void]$sha.TransformBlock($buffer, 0, $read, $buffer, 0)
            $script:FileDone += [int64]$read
            Update-ScanProgress 'hashing' $false
        }
        [void]$sha.TransformFinalBlock($buffer, 0, 0)
        return ([BitConverter]::ToString($sha.Hash)).Replace('-', '')
    } catch {
        $script:LastIoKind = Get-IoKind $_
        return $null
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
    $script:CurrentPath = $Path
    if ($Length -gt 0) {
        $script:FileSize = $Length
        $script:FileDone = $Length
    } else {
        $script:FileSize = [int64]1
        $script:FileDone = [int64]1
    }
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
        Wait-IfScanPaused
        if (Test-ScanCancelled) { return }
        $current = $pending.Pop()
        $script:CurrentPath = ConvertTo-StoredPath $current
        $script:FileDone = [int64]0
        $script:FileSize = [int64]0
        Update-ScanProgress 'listing' $false
        $files = $null
        try { $files = [IO.Directory]::GetFiles($current) }
        catch {
            $kind = Get-IoKind $_
            if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $current }
            elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $current }
            $files = $null
        }
        if ($null -ne $files) {
            foreach ($file in $files) {
                Wait-IfScanPaused
                if (Test-ScanCancelled) { return }
                $stored = ConvertTo-StoredPath $file
                $length = [int64]0
                try { $length = (New-Object IO.FileInfo (ConvertTo-ExtendedPath $stored)).Length }
                catch {
                    $kind = Get-IoKind $_
                    if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedFiles $stored }
                    elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $stored }
                    continue
                }
                Add-SizedFile $BySize $stored $length
            }
        }
        $directories = $null
        try { $directories = [IO.Directory]::GetDirectories($current) }
        catch {
            $kind = Get-IoKind $_
            if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $current }
            elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $current }
            $directories = $null
        }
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
            if ($paths.Count -gt 0) { $script:CurrentPath = [string]$paths[0] }
            $script:FileDone = [int64]0
            $script:FileSize = [int64]0
            $script:Scanned += [int64]$paths.Count
            Update-ScanProgress 'hashing' $false
            continue
        }
        foreach ($path in $paths) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $script:CurrentPath = [string]$path
            $script:FileSize = if ([int64]$bucket.Key -gt 0) { [int64]$bucket.Key } else { [int64]1 }
            $script:FileDone = [int64]0
            Update-ScanProgress 'hashing' $false
            $script:LastIoKind = ''
            $hash = $null
            try { $hash = Get-ContentHash $path } catch { $script:LastIoKind = Get-IoKind $_; $hash = $null }
            if (Test-ScanCancelled) { return }
            Add-DoneBytes ([int64]$bucket.Key)
            $script:FileDone = [int64]0
            $script:Scanned++
            Update-ScanProgress 'hashing' $false
            if ([string]::IsNullOrWhiteSpace($hash)) {
                if ($script:LastIoKind -eq 'denied') { Add-OmittedPath $script:DeniedFiles $path }
                elseif ($script:LastIoKind -eq 'locked') { Add-OmittedPath $script:LockedFiles $path }
                continue
            }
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
    $script:CurrentPath = ''
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
    $script:DoneBytes = [int64]0
    $script:TotalBytes = [int64]0
    $script:LastPath = ''
    $script:LastTick = 0
    $script:LastReported = [int64]-1000
    $script:LastPhase = ''
    $script:Groups = New-Object System.Collections.Generic.List[object]
    $script:DeniedDirectories = New-Object System.Collections.Generic.List[string]
    $script:DeniedFiles = New-Object System.Collections.Generic.List[string]
    $script:LockedFiles = New-Object System.Collections.Generic.List[string]
    $script:LastIoKind = ''
    Write-OmittedDocument
    $firstSizes = New-Object 'System.Collections.Generic.Dictionary[long,System.Collections.Generic.List[string]]'
    Write-ScanStatus 'running' 'listing' 0 0 ''
    Add-TreeFiles ([string]$roots[0]) $firstSizes
    $secondSizes = $null
    if ($roots.Count -ge 2) {
        $secondSizes = New-Object 'System.Collections.Generic.Dictionary[long,System.Collections.Generic.List[string]]'
        Add-TreeFiles ([string]$roots[1]) $secondSizes
    }
    if (Test-ScanCancelled) {
        Write-RecoveryFiles $firstSizes $secondSizes $null $null @{}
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
    $script:TotalBytes = [int64]0
    $script:DoneBytes = [int64]0
    foreach ($bucket in $firstSizes.GetEnumerator()) {
        $size = [int64]$bucket.Key
        if ($null -eq $secondSizes) {
            if ($bucket.Value.Count -ge 2) { Add-ByteTotal $size ([int64]$bucket.Value.Count) }
        } elseif ($secondSizes.ContainsKey($bucket.Key)) {
            Add-ByteTotal $size ([int64]$bucket.Value.Count)
            Add-ByteTotal $size ([int64]$secondSizes[$bucket.Key].Count)
        }
    }
    $script:Scanned = [int64]0
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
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

    Write-RecoveryFiles $firstSizes $secondSizes $firstHashes $secondHashes $sizeByHash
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
$script:CurrentPath = ''
$script:FileDone = [int64]0
$script:FileSize = [int64]0
$script:DoneBytes = [int64]0
$script:TotalBytes = [int64]0
$script:LastPath = ''
$script:LastTick = 0
$script:Groups = New-Object System.Collections.Generic.List[object]
try {
    Invoke-DuplicateScan
} catch {
    $detail = Limit-ScanText ([string]$_.Exception.Message) 400
    try { Write-ScanStatus 'failed' 'failed' 0 0 $detail } catch { }
    exit 1
}
