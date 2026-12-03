# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-03 | Sample both file edges before full SHA-256 verification. | Shared headers alone sent many unrelated same-size files through full hashing. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Hash a short sample before reading a whole file. | A full SHA-256 and a fresh buffer made every file look stuck. | | Grok 4.7 |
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

function Update-ScanControl {
    param([bool]$Force)
    $now = [Environment]::TickCount
    $elapsed = $now - $script:ControlTick
    if ($elapsed -lt 0) { $elapsed = 1000 }
    if (-not $Force -and $script:ControlTick -ne 0 -and $elapsed -lt 100) { return }
    $script:ControlTick = $now
    $directory = [string]$script:DataDirectory
    $script:CancelCached = [IO.File]::Exists((Join-Path $directory 'cancel.flag'))
    $script:PauseCached = [IO.File]::Exists((Join-Path $directory 'pause.flag'))
}

function Test-ScanCancelled {
    Update-ScanControl $false
    return [bool]$script:CancelCached
}

function Wait-IfScanPaused {
    Update-ScanControl $true
    while ($script:PauseCached -and -not $script:CancelCached) {
        Start-Sleep -Milliseconds 100
        Update-ScanControl $true
    }
}

function Initialize-ContentHash {
    if ($null -eq $script:HashAlgorithm) {
        $script:HashAlgorithm = [Security.Cryptography.SHA256]::Create()
    }
    if ($null -eq $script:HashBuffer -or $script:HashBuffer.Length -lt 1048576) {
        $script:HashBuffer = New-Object byte[] 1048576
    }
    if ($null -eq $script:EmptyHashBuffer) {
        $script:EmptyHashBuffer = New-Object byte[] 0
    }
}

function Close-ContentHash {
    if ($null -ne $script:HashAlgorithm) {
        $script:HashAlgorithm.Dispose()
        $script:HashAlgorithm = $null
    }
    $script:HashBuffer = $null
}

function Initialize-DirectoryListing {
    if ($script:FinderReady) { return }
    $script:FinderReady = $true
    $script:FinderNative = $false
    # cFileName is the Win32 WIN32_FIND_DATA component field. A file name
    # component is at most 255 characters; the directory path is passed separately.
    $source = @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

public static class SameFilesFinder {
    const int FindExInfoBasic = 1;
    const int FindExSearchNameMatch = 0;
    const int FindFirstExLargeFetch = 2;
    const uint FileAttributeDirectory = 0x10;
    const uint FileAttributeReparsePoint = 0x400;

    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    struct FindData {
        public uint Attributes;
        public System.Runtime.InteropServices.ComTypes.FILETIME Creation;
        public System.Runtime.InteropServices.ComTypes.FILETIME Access;
        public System.Runtime.InteropServices.ComTypes.FILETIME Write;
        public uint SizeHigh;
        public uint SizeLow;
        public uint Reserved0;
        public uint Reserved1;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 260)]
        public string FileName;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 14)]
        public string Alternate;
    }

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    static extern IntPtr FindFirstFileExW(
        string fileName, int infoLevel, out FindData data,
        int searchOp, IntPtr filter, int flags);

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    static extern bool FindNextFileW(IntPtr handle, out FindData data);

    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool FindClose(IntPtr handle);

    public static int ListDirectory(
        string directory, List<string> fileNames, List<long> fileSizes,
        List<int> fileReparse, List<string> directoryNames) {
        string pattern;
        if (directory.Length >= 2 && directory.EndsWith(":\\"))
            pattern = directory + "*";
        else
            pattern = directory.TrimEnd('\\') + "\\*";
        FindData data;
        IntPtr handle = FindFirstFileExW(
            pattern, FindExInfoBasic, out data, FindExSearchNameMatch,
            IntPtr.Zero, FindFirstExLargeFetch);
        if (handle == new IntPtr(-1)) return Marshal.GetLastWin32Error();
        try {
            do {
                string name = data.FileName;
                if (name == "." || name == "..") continue;
                if ((data.Attributes & FileAttributeDirectory) != 0) {
                    directoryNames.Add(name);
                    continue;
                }
                fileNames.Add(name);
                fileSizes.Add(((long)data.SizeHigh << 32) | data.SizeLow);
                fileReparse.Add((data.Attributes & FileAttributeReparsePoint) != 0 ? 1 : 0);
            } while (FindNextFileW(handle, out data));
            return 0;
        } finally {
            FindClose(handle);
        }
    }
}
'@
    try {
        Add-Type -TypeDefinition $source -Language CSharp
        $script:FinderNative = $true
    } catch {
        $script:FinderNative = $false
    }
}

function Add-DirectoryOmission {
    param([string]$Path, [int]$Code, [bool]$Directory)
    $list = $script:DeniedFiles
    if ($Directory) { $list = $script:DeniedDirectories }
    if ($Code -eq 5) { Add-OmittedPath $list $Path }
    elseif ($Code -eq 32 -or $Code -eq 33) { Add-OmittedPath $script:LockedFiles $Path }
}

function Join-FoundPath {
    param([string]$Directory, [string]$Name)
    $stored = ConvertTo-StoredPath $Directory
    if ($stored.Length -eq 3 -and $stored.EndsWith(':\')) { return $stored + $Name }
    return ($stored.TrimEnd('\') + '\' + $Name)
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
    $ordered = @($script:Groups.ToArray() | Sort-Object { [string]$_.paths[0] })
    $items = New-Object System.Collections.Generic.List[string]
    foreach ($group in $ordered) {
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

function Add-ResultGroup {
    param([string]$Hash, [int64]$Size, $Paths)
    $sorted = New-Object System.Collections.Generic.List[string]
    foreach ($path in $Paths) {
        $text = [string]$path
        if (-not [string]::IsNullOrWhiteSpace($text)) { $sorted.Add($text) }
    }
    if ($sorted.Count -lt 2) { return }
    $sorted.Sort([StringComparer]::OrdinalIgnoreCase)
    $script:Groups.Add(@{
        hash = [string]$Hash
        size = $Size
        paths = $sorted.ToArray()
    })
}

function ConvertTo-HashText {
    param([byte[]]$Hash)
    return ([BitConverter]::ToString($Hash)).Replace('-', '')
}

function Get-ContentHash {
    param([string]$Path, [int64]$Length, [int64]$ReadLimit)
    if ($ReadLimit -lt 0 -or $ReadLimit -gt $Length) { $ReadLimit = $Length }
    $script:CurrentPath = $Path
    $script:FileSize = if ($ReadLimit -gt 0) { $ReadLimit } else { [int64]1 }
    $script:FileDone = [int64]0
    Initialize-ContentHash
    $sha = $script:HashAlgorithm
    $stream = $null
    try {
        $stream = New-Object IO.FileStream(
            (ConvertTo-ExtendedPath $Path),
            [IO.FileMode]::Open,
            [IO.FileAccess]::Read,
            [IO.FileShare]::Read,
            1048576,
            [IO.FileOptions]::SequentialScan)
        if ([int64]$stream.Length -ne $Length) {
            $script:LastIoKind = 'changed'
            return $null
        }
        $buffer = $script:HashBuffer
        if ($ReadLimit -le [int64]$buffer.Length) {
            $sampled = $ReadLimit -lt $Length
            $firstLimit = $ReadLimit
            $tailLimit = [int64]0
            if ($sampled) {
                $firstLimit = [int64][Math]::Floor($ReadLimit / 2)
                $tailLimit = $ReadLimit - $firstLimit
            }
            $got = [int64]0
            while ($got -lt $firstLimit) {
                Wait-IfScanPaused
                if (Test-ScanCancelled) { return $null }
                $want = [int]([Math]::Min([int64]$buffer.Length - $got, $firstLimit - $got))
                $read = $stream.Read($buffer, [int]$got, $want)
                if ($read -le 0) { break }
                $got += [int64]$read
                $script:FileDone = $got
                Update-ScanProgress 'hashing' $false
            }
            if ($got -ne $firstLimit) {
                $script:LastIoKind = 'changed'
                return $null
            }
            $tailGot = [int64]0
            if ($tailLimit -gt 0) {
                $tailOffset = $Length - $tailLimit
                [void]$stream.Seek($tailOffset, [IO.SeekOrigin]::Begin)
                while ($tailGot -lt $tailLimit) {
                    Wait-IfScanPaused
                    if (Test-ScanCancelled) { return $null }
                    $want = [int]([Math]::Min(
                        [int64]$buffer.Length - $firstLimit - $tailGot,
                        $tailLimit - $tailGot))
                    $read = $stream.Read(
                        $buffer, [int]($firstLimit + $tailGot), $want)
                    if ($read -le 0) { break }
                    $tailGot += [int64]$read
                    $script:FileDone = $firstLimit + $tailGot
                    Update-ScanProgress 'hashing' $false
                }
            }
            if ($tailGot -ne $tailLimit -or [int64]$stream.Length -ne $Length) {
                $script:LastIoKind = 'changed'
                return $null
            }
            $got += $tailGot
            $script:FileDone = $got
            $hashBytes = if ($got -le 0) {
                $sha.ComputeHash($script:EmptyHashBuffer)
            } else {
                $sha.ComputeHash($buffer, 0, [int]$got)
            }
            return (ConvertTo-HashText $hashBytes)
        }
        $sha.Initialize()
        $remaining = $ReadLimit
        while ($remaining -gt 0) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return $null }
            $want = $buffer.Length
            if ([int64]$want -gt $remaining) { $want = [int]$remaining }
            $read = $stream.Read($buffer, 0, $want)
            if ($read -le 0) { break }
            [void]$sha.TransformBlock($buffer, 0, $read, $buffer, 0)
            $script:FileDone += [int64]$read
            $remaining -= [int64]$read
            Update-ScanProgress 'hashing' $false
        }
        if ($remaining -ne 0 -or [int64]$stream.Length -ne $Length) {
            $script:LastIoKind = 'changed'
            return $null
        }
        [void]$sha.TransformFinalBlock($buffer, 0, 0)
        return (ConvertTo-HashText $sha.Hash)
    } catch {
        $script:LastIoKind = Get-IoKind $_
        return $null
    } finally {
        if ($null -ne $stream) { $stream.Dispose() }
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
    $script:FileSize = [int64]0
    $script:FileDone = [int64]0
    Update-ScanProgress 'listing' $false
}

function Add-ListedFile {
    param($BySize, [string]$Directory, [string]$Name, [int64]$Length, [bool]$Reparse)
    $stored = Join-FoundPath $Directory $Name
    if ($Reparse) {
        try { $Length = (New-Object IO.FileInfo (ConvertTo-ExtendedPath $stored)).Length }
        catch {
            $kind = Get-IoKind $_
            if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedFiles $stored }
            elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $stored }
            return
        }
    }
    Add-SizedFile $BySize $stored $Length
}

function Add-TreeFilesFallback {
    param([string]$Current, $BySize)
    $info = $null
    try { $info = New-Object IO.DirectoryInfo $Current }
    catch {
        $kind = Get-IoKind $_
        if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $Current }
        elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Current }
        return
    }
    try {
        foreach ($file in $info.EnumerateFiles()) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $reparse = ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0
            Add-ListedFile $BySize $Current $file.Name ([int64]$file.Length) $reparse
        }
    } catch {
        $kind = Get-IoKind $_
        if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $Current }
        elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Current }
    }
    try {
        foreach ($directory in $info.EnumerateDirectories()) {
            $script:PendingDirectories.Add((Join-FoundPath $Current $directory.Name))
        }
    } catch {
        $kind = Get-IoKind $_
        if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $Current }
        elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Current }
    }
}

function Add-TreeDirectory {
    param([string]$Current, $BySize)
    Initialize-DirectoryListing
    if (-not $script:FinderNative) {
        Add-TreeFilesFallback $Current $BySize
        return
    }
    $names = New-Object System.Collections.Generic.List[string]
    $sizes = New-Object System.Collections.Generic.List[long]
    $reparse = New-Object System.Collections.Generic.List[int]
    $directories = New-Object System.Collections.Generic.List[string]
    $code = 0
    try {
        $code = [SameFilesFinder]::ListDirectory($Current, $names, $sizes, $reparse, $directories)
    } catch {
        Add-TreeFilesFallback $Current $BySize
        return
    }
    if ($code -ne 0) {
        Add-DirectoryOmission $Current $code $true
        return
    }
    for ($index = 0; $index -lt $names.Count; $index++) {
        Wait-IfScanPaused
        if (Test-ScanCancelled) { return }
        Add-ListedFile $BySize $Current ([string]$names[$index]) ([int64]$sizes[$index]) ($reparse[$index] -ne 0)
    }
    foreach ($name in $directories) {
        $script:PendingDirectories.Add((Join-FoundPath $Current ([string]$name)))
    }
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
        $script:PendingDirectories = New-Object System.Collections.Generic.List[string]
        Update-ScanProgress 'listing' $false
        Add-TreeDirectory $current $BySize
        foreach ($directory in $script:PendingDirectories) {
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

function Add-FinishedFile {
    Add-DoneBytes ([int64]$script:FileDone)
    $script:FileDone = [int64]0
    $script:Scanned++
    Update-ScanProgress 'hashing' $false
}

function Test-SizeSelected {
    param($Paths, $OtherSizes, [int64]$Size)
    if ($null -ne $OtherSizes) { return $OtherSizes.ContainsKey($Size) }
    return $Paths.Count -ge 2
}

function Add-HashFailure {
    param([string]$Path)
    if ($script:LastIoKind -eq 'denied') { Add-OmittedPath $script:DeniedFiles $Path }
    elseif ($script:LastIoKind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Path }
}

function Get-SampleKey {
    param([int64]$Size, [string]$Hash)
    return $Size.ToString([Globalization.CultureInfo]::InvariantCulture) + '|' + $Hash
}

function Add-SampledHashes {
    param($BySize, $OtherSizes, $ByHash, $SizeByHash, $Pending)
    foreach ($bucket in $BySize.GetEnumerator()) {
        if (Test-ScanCancelled) { return }
        $paths = $bucket.Value
        $size = [int64]$bucket.Key
        if (-not (Test-SizeSelected $paths $OtherSizes $size)) {
            if ($null -eq $OtherSizes) {
                if ($paths.Count -gt 0) { $script:CurrentPath = [string]$paths[0] }
                $script:FileDone = [int64]0
                $script:FileSize = [int64]0
                $script:Scanned += [int64]$paths.Count
                Update-ScanProgress 'hashing' $false
            }
            continue
        }
        foreach ($path in $paths) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $script:LastIoKind = ''
            $limit = $script:PartialBytes
            if ($size -le $limit) { $limit = $size }
            $hash = $null
            try { $hash = Get-ContentHash ([string]$path) $size $limit }
            catch { $script:LastIoKind = Get-IoKind $_; $hash = $null }
            if (Test-ScanCancelled) { return }
            if ([string]::IsNullOrWhiteSpace($hash)) {
                Add-HashFailure ([string]$path)
                Add-FinishedFile
                continue
            }
            if ($size -le $script:PartialBytes) {
                Add-HashGroup $ByHash $hash ([string]$path)
                if (-not $SizeByHash.ContainsKey($hash)) { $SizeByHash[$hash] = $size }
                Add-FinishedFile
                continue
            }
            Add-HashGroup $Pending (Get-SampleKey $size $hash) ([string]$path)
            Add-DoneBytes ([int64]$script:FileDone)
            $script:FileDone = [int64]0
            Update-ScanProgress 'hashing' $false
        }
    }
}

function Add-FullHashes {
    param($Pending, $OtherPending, $ByHash, $SizeByHash)
    foreach ($entry in $Pending.GetEnumerator()) {
        if (Test-ScanCancelled) { return }
        $keep = $false
        if ($null -eq $OtherPending) { $keep = $entry.Value.Count -ge 2 }
        else { $keep = $OtherPending.ContainsKey([string]$entry.Key) }
        $split = ([string]$entry.Key).IndexOf('|')
        $size = [int64]0
        if ($split -gt 0) {
            [void][int64]::TryParse(
                ([string]$entry.Key).Substring(0, $split),
                [Globalization.NumberStyles]::Integer,
                [Globalization.CultureInfo]::InvariantCulture,
                [ref]$size)
        }
        if (-not $keep) {
            if ($entry.Value.Count -gt 0) { $script:CurrentPath = [string]$entry.Value[0] }
            $script:FileDone = [int64]0
            $script:FileSize = [int64]0
            $script:Scanned += [int64]$entry.Value.Count
            Update-ScanProgress 'hashing' $false
            continue
        }
        foreach ($path in $entry.Value) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $script:LastIoKind = ''
            $hash = $null
            try { $hash = Get-ContentHash ([string]$path) $size $size }
            catch { $script:LastIoKind = Get-IoKind $_; $hash = $null }
            if (Test-ScanCancelled) { return }
            if ([string]::IsNullOrWhiteSpace($hash)) {
                Add-HashFailure ([string]$path)
                Add-FinishedFile
                continue
            }
            Add-HashGroup $ByHash $hash ([string]$path)
            if (-not $SizeByHash.ContainsKey($hash)) { $SizeByHash[$hash] = $size }
            Add-FinishedFile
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
    $script:Scanned = [int64]0
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
    $script:LastReported = [int64]-1000
    Update-ScanProgress 'hashing' $true
    Initialize-ContentHash
    $firstHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
    $sizeByHash = @{}
    $firstPending = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
    Add-SampledHashes $firstSizes $secondSizes $firstHashes $sizeByHash $firstPending
    $secondHashes = $null
    $secondPending = $null
    if ($null -ne $secondSizes -and -not (Test-ScanCancelled)) {
        $secondHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        $secondPending = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        Add-SampledHashes $secondSizes $firstSizes $secondHashes $sizeByHash $secondPending
    }
    if (-not (Test-ScanCancelled)) {
        Add-FullHashes $firstPending $secondPending $firstHashes $sizeByHash
    }
    if ($null -ne $secondPending -and -not (Test-ScanCancelled)) {
        Add-FullHashes $secondPending $firstPending $secondHashes $sizeByHash
    }
    if (-not (Test-ScanCancelled)) {
        if ($null -eq $secondHashes) {
            foreach ($sameHash in $firstHashes.GetEnumerator()) {
                if ($sameHash.Value.Count -lt 2) { continue }
                Add-ResultGroup ([string]$sameHash.Key) ([int64]$sizeByHash[$sameHash.Key]) $sameHash.Value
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
                Add-ResultGroup ([string]$sameHash.Key) ([int64]$sizeByHash[$sameHash.Key]) $paths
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
$script:ControlTick = 0
$script:CancelCached = $false
$script:PauseCached = $false
$script:PartialBytes = [int64]65536
$script:HashAlgorithm = $null
$script:HashBuffer = $null
$script:EmptyHashBuffer = $null
$script:FinderReady = $false
$script:FinderNative = $false
$script:PendingDirectories = $null
$script:Groups = New-Object System.Collections.Generic.List[object]
try {
    Invoke-DuplicateScan
} catch {
    $detail = Limit-ScanText ([string]$_.Exception.Message) 400
    try { Write-ScanStatus 'failed' 'failed' 0 0 $detail } catch { }
    exit 1
} finally {
    Close-ContentHash
}
