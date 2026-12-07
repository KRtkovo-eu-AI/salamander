# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-07 | Fail scans when the checksum provider returns invalid results. | A provider failure must not look like a successful empty duplicate search. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-07 | Apply stored hash selections with a hidden SHA-256 recovery index. | Configurable scan digests must remain compatible with protected-file recovery. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-04 | Keep all scan state in Salamatrix storage. | Temp workspace files could disappear between async actions and left scan data outside the extension store. | | OpenAI GPT-6 Luna Pro |
# | 2026-12-03 | Stream directory listing in bounded batches and throttle progress polling. | Large directories retained every entry and triggered per-file UI updates while totals were unknown. | | openai/gpt-6-luna-pro |
# | 2026-12-03 | Compare full-file SHA-256 and SHA-512 in one read pass. | Avoid edge sampling and repeated reads while rejecting same-size non-matches. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Sample both file edges before full SHA-256 verification. | Shared headers alone sent many unrelated same-size files through full hashing. | | openrouter/openai/gpt-6-luna-pro |
# | 2026-12-03 | Hash a short sample before reading a whole file. | A full SHA-256 and a fresh buffer made every file look stuck. | | Grok 4.7 |
# | 2026-12-03 | Report the current file and honor pause. | The copy dialog needs the file name, both bars, and a pause the scanner waits on. | | Grok 4.7 |
# | 2026-12-03 | Compare two folders as well as one. | A second folder means files that occur in both trees, not only copies inside one folder. | | Grok 4.7 |
# | 2026-12-03 | Find duplicate files by size and SHA-256. | A folder search has to keep running after the panel script returns. | | Grok 4.7 |
# | 2026-12-04 | Write scan chunks directly through Salamatrix storage. | Avoid parent-scope callback lookup failures during result persistence. | | OpenAI GPT-6 Luna Pro |
param(
    [Parameter(Mandatory = $true)][object]$Storage,
    [object]$Progress = $null,
    [scriptblock]$HashProvider = $null,
    [string]$ProgressOperation = 'Searching for duplicate files',
    [string]$ListingStatus = 'Listing files',
    [string]$HashingStatus = 'Hashing SHA-256 + SHA-512',
    [string]$MatchingStatus = 'Comparing hashes',
    [string]$ListingProgressText = 'Listing files: {0}',
    [string]$ComparingProgressText = '{0}/{1}'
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

function Get-ScanProperty {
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

function Get-ScanStoredCount {
    param([string]$Name)
    try {
        $value = $script:Storage.Get($Name + '.count', 0)
        if ($null -eq $value) { return 0 }
        return [int]$value
    } catch {
        return 0
    }
}

function Remove-ScanStoredText {
    param([string]$Name)
    if ($null -eq $script:Storage) { return }
    $prefix = $Name + '.'
    $enumerated = $false
    try {
        foreach ($entry in @($script:Storage.Keys())) {
            $key = if ($entry -is [string]) { [string]$entry } else {
                [string](Get-ScanProperty $entry 'key')
            }
            if ($key.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) {
                try { [void]$script:Storage.Remove($key) } catch { }
            }
        }
        $enumerated = $true
    } catch { }
    if (-not $enumerated) {
        for ($index = 0; $index -lt 400; $index++) {
            $key = $Name + '.' + $index.ToString([Globalization.CultureInfo]::InvariantCulture)
            try { [void]$script:Storage.Remove($key) } catch { }
        }
    }
    try { [void]$script:Storage.Remove($Name + '.count') } catch { }
}

function Write-ScanStoredText {
    param([string]$Name, [AllowEmptyString()][string]$Text)
    if ($null -eq $script:Storage) { throw 'Salamatrix storage is unavailable.' }
    $previous = Get-ScanStoredCount $Name
    if ($previous -lt 0 -or $previous -gt 400) { $previous = 400 }
    $encoding = [Text.Encoding]::UTF8
    $bytes = $encoding.GetBytes([string]$Text)
    $maxChunks = 200
    $maxBytes = $maxChunks * 12000
    if ($bytes.Length -gt $maxBytes) {
        $count = $maxBytes
        while ($count -gt 0 -and ($bytes[$count - 1] -band 0xC0) -eq 0x80) { $count-- }
        $limitedText = if ($count -le 0) { '' } else { $encoding.GetString($bytes, 0, $count) }
        $end = $limitedText.LastIndexOf('},{"hash":')
        if ($end -ge 0) { $limitedText = $limitedText.Substring(0, $end + 1) + ']}' }
        $bytes = $encoding.GetBytes($limitedText)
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
    try {
        for ($index = 0; $index -lt $parts.Count; $index++) {
            $key = $Name + '.' + $index.ToString([Globalization.CultureInfo]::InvariantCulture)
            [void]$script:Storage.Set($key, $parts[$index])
        }
        [void]$script:Storage.Set($Name + '.count', $parts.Count)
        for ($index = $parts.Count; $index -lt $previous; $index++) {
            $key = $Name + '.' + $index.ToString([Globalization.CultureInfo]::InvariantCulture)
            [void]$script:Storage.Remove($key)
        }
    } catch {
        Remove-ScanStoredText $Name
        throw 'Salamatrix storage could not save the scan data.'
    }
}

function Get-ScanIoKindFromCode {
    param([int]$Code)
    if ($Code -eq 5) { return 'denied' }
    if ($Code -eq 32 -or $Code -eq 33) { return 'locked' }
    if ($Code -eq 1223) { return 'cancelled' }
    if ($Code -eq 2 -or $Code -eq 3) { return 'missing' }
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
    Write-ScanStoredText 'omitted' $json
}

function Remove-RecoveryCatalog {
    foreach ($name in @('hashes', 'singles')) {
        try { Remove-ScanStoredText $name } catch {}
    }
}

function Write-RecoveryFiles {
    param(
        $FirstSizes, $SecondSizes, $FirstHashes, $SecondHashes, $SizeByHash,
        $HashByKey, $Sha256ByKey)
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
            $identity = [string]$entry.Key
            $hash = [string]$HashByKey[$identity]
            $sha256 = [string]$Sha256ByKey[$identity]
            $size = [int64]0
            if ($null -ne $SizeByHash -and $SizeByHash.ContainsKey($identity)) {
                $size = [int64]$SizeByHash[$identity]
            }
            foreach ($path in $entry.Value) {
                if (-not $hashed.Add([string]$path)) { continue }
                $lines.Add(
                    '{"hash":' + ($hash | ConvertTo-Json -Compress) +
                    ',"sha256":' + ($sha256 | ConvertTo-Json -Compress) +
                    ',"size":' + $size.ToString([Globalization.CultureInfo]::InvariantCulture) +
                    ',"path":' + (([string]$path) | ConvertTo-Json -Compress) + '}')
            }
        }
    }
    Write-ScanStoredText 'hashes' ([string]::Join("`n", $lines.ToArray()))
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
    Write-ScanStoredText 'singles' ([string]::Join("`n", $singleLines.ToArray()))
}

function Update-ScanControl {
    param([bool]$Force)
    $now = [Environment]::TickCount
    $elapsed = $now - $script:ControlTick
    if ($elapsed -lt 0) { $elapsed = 1000 }
    if (-not $Force -and $script:ControlTick -ne 0 -and $elapsed -lt 100) { return }
    $script:ControlTick = $now
    $script:CancelCached = [bool]$script:Storage.Get('scan.cancel', $false)
    $storedPause = [bool]$script:Storage.Get('scan.pause', $false)
    if ($null -ne $script:Progress) {
        try {
            if ([bool]$script:Progress.IsCancelled()) { $script:CancelCached = $true }
        } catch { }
        try {
            $progressPaused = [bool]$script:Progress.IsPaused()
            if ($progressPaused -ne $storedPause) {
                $script:Storage.Set('scan.pause', $progressPaused)
            }
            $script:PauseCached = $progressPaused
        } catch { }
    } else { $script:PauseCached = $storedPause }
}

function Test-ScanCancelled {
    Update-ScanControl $false
    return [bool]$script:CancelCached
}

function Wait-IfScanPaused {
    Update-ScanControl $false
    while ($script:PauseCached -and -not $script:CancelCached) {
        Start-Sleep -Milliseconds 100
        Update-ScanControl $true
    }
}

function Get-ScanHashAlgorithms {
    $default = @('SHA256', 'SHA512')
    $stored = ''
    try { $stored = [string]$script:Storage.Get('hash.algorithms', '') } catch {}
    if ([string]::IsNullOrWhiteSpace($stored)) { return $default }

    $requested = @($stored.Split(','))
    if ($requested.Count -lt 1 -or $requested.Count -gt 2) { return $default }
    $requestedNames = [System.Collections.Generic.HashSet[string]]::new(
        [StringComparer]::OrdinalIgnoreCase)
    $supported = @('CRC32', 'MD5', 'SHA1', 'SHA256', 'SHA512')
    foreach ($name in $requested) {
        $trimmed = ([string]$name).Trim()
        if ([string]::IsNullOrWhiteSpace($trimmed) -or
            -not $requestedNames.Add($trimmed) -or
            $supported -notcontains $trimmed.ToUpperInvariant()) {
            return $default
        }
    }
    $selected = New-Object System.Collections.Generic.List[string]
    foreach ($algorithm in $supported) {
        if ($requestedNames.Contains($algorithm)) { $selected.Add($algorithm) }
    }
    if ($selected.Count -lt 1 -or $selected.Count -gt 2) { return $default }
    return $selected.ToArray()
}

function Initialize-Crc32Type {
    if ($null -ne ('SameFilesCrc32' -as [type])) { return }
    $source = @'
using System;
using System.Globalization;

public sealed class SameFilesCrc32
{
    private static readonly uint[] Table = CreateTable();
    private uint value;

    private static uint[] CreateTable()
    {
        uint[] table = new uint[256];
        for (int index = 0; index < table.Length; ++index)
        {
            uint item = (uint)index;
            for (int bit = 0; bit < 8; ++bit)
                item = (item & 1) != 0 ? (item >> 1) ^ 0xEDB88320u : item >> 1;
            table[index] = item;
        }
        return table;
    }

    public void Initialize() { value = 0xFFFFFFFFu; }

    public void Append(byte[] buffer, int offset, int count)
    {
        int end = offset + count;
        for (int index = offset; index < end; ++index)
            value = (value >> 8) ^ Table[(value ^ buffer[index]) & 0xFF];
    }

    public string GetHashHex()
    {
        return (value ^ 0xFFFFFFFFu).ToString("X8", CultureInfo.InvariantCulture);
    }
}
'@
    Add-Type -TypeDefinition $source -Language CSharp -ErrorAction Stop
}

function Initialize-ContentHash {
    if ($null -eq $script:HashBuffer -or $script:HashBuffer.Length -lt 1048576) {
        $script:HashBuffer = New-Object byte[] 1048576
    }
    if ($null -eq $script:Hashers) { $script:Hashers = @{} }
    foreach ($algorithm in $script:HashingAlgorithms) {
        if ($algorithm -eq 'CRC32') {
            Initialize-Crc32Type
            if ($null -eq $script:Crc32Algorithm) {
                $script:Crc32Algorithm = New-Object SameFilesCrc32
            }
            $script:Crc32Algorithm.Initialize()
            continue
        }
        if (-not $script:Hashers.ContainsKey($algorithm)) {
            $hasher = $null
            switch ($algorithm) {
                'MD5' { $hasher = [Security.Cryptography.MD5]::Create() }
                'SHA1' { $hasher = [Security.Cryptography.SHA1]::Create() }
                'SHA256' { $hasher = [Security.Cryptography.SHA256]::Create() }
                'SHA512' { $hasher = [Security.Cryptography.SHA512]::Create() }
            }
            if ($null -eq $hasher) { throw ('Unsupported hash algorithm: ' + $algorithm) }
            $script:Hashers[$algorithm] = $hasher
        }
        $script:Hashers[$algorithm].Initialize()
    }
}

function Close-ContentHash {
    if ($null -ne $script:Hashers) {
        foreach ($hasher in $script:Hashers.Values) {
            if ($null -ne $hasher) { $hasher.Dispose() }
        }
        $script:Hashers = $null
    }
    $script:Crc32Algorithm = $null
    $script:HashBuffer = $null
}

function Initialize-DirectoryListing {
    if ($script:FinderReady) { return }
    $script:FinderReady = $true
    $script:FinderNative = $false
    if ($null -ne ('SameFilesFinder' -as [type]) -and
        $null -ne ('SameFilesDirectoryBatchCallback' -as [type])) {
        $script:FinderNative = $true
        return
    }
    # cFileName is the Win32 WIN32_FIND_DATA component field. A file name
    # component is at most 255 characters; the directory path is passed separately.
    $source = @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

public delegate bool SameFilesDirectoryBatchCallback(
    string[] fileNames, long[] fileSizes, int[] fileReparse,
    string[] directoryNames);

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

    static bool FlushBatch(
        SameFilesDirectoryBatchCallback callback,
        List<string> fileNames, List<long> fileSizes,
        List<int> fileReparse, List<string> directoryNames) {
        if (fileNames.Count == 0 && directoryNames.Count == 0) return true;
        bool continued = callback(
            fileNames.ToArray(), fileSizes.ToArray(),
            fileReparse.ToArray(), directoryNames.ToArray());
        fileNames.Clear();
        fileSizes.Clear();
        fileReparse.Clear();
        directoryNames.Clear();
        return continued;
    }

    public static int ListDirectory(
        string directory, SameFilesDirectoryBatchCallback callback) {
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
        List<string> fileNames = new List<string>();
        List<long> fileSizes = new List<long>();
        List<int> fileReparse = new List<int>();
        List<string> directoryNames = new List<string>();
        int bufferedEntries = 0;
        int lastFlushTick = Environment.TickCount;
        try {
            do {
                string name = data.FileName;
                if (name != "." && name != "..") {
                    if ((data.Attributes & FileAttributeDirectory) != 0) {
                        directoryNames.Add(name);
                    } else {
                        fileNames.Add(name);
                        fileSizes.Add(((long)data.SizeHigh << 32) | data.SizeLow);
                        fileReparse.Add((data.Attributes & FileAttributeReparsePoint) != 0 ? 1 : 0);
                    }
                    bufferedEntries++;
                }
                uint elapsed = unchecked((uint)(Environment.TickCount - lastFlushTick));
                if (bufferedEntries >= 128 || elapsed >= 200) {
                    if (!FlushBatch(callback, fileNames, fileSizes, fileReparse, directoryNames))
                        return 1223;
                    bufferedEntries = 0;
                    lastFlushTick = Environment.TickCount;
                }
            } while (FindNextFileW(handle, out data));
            if (!FlushBatch(callback, fileNames, fileSizes, fileReparse, directoryNames))
                return 1223;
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

function Get-ScanOperationText {
    param([string]$Phase)
    if ($Phase -eq 'listing') { return [string]$script:ListingStatus }
    if ($Phase -eq 'hashing') { return [string]$script:HashingStatus }
    if ($Phase -eq 'matching') { return [string]$script:MatchingStatus }
    return [string]$script:ProgressOperation
}

function Get-ScanProgressStatus {
    param([string]$Phase)
    if ($Phase -eq 'listing') {
        try {
            return [string]::Format(
                [Globalization.CultureInfo]::CurrentCulture,
                [string]$script:ListingProgressText,
                [object[]]@([int64]$script:Listed))
        } catch {
            return [string](Get-ScanOperationText $Phase)
        }
    }
    if ($Phase -eq 'hashing' -or $Phase -eq 'matching') {
        $done = [int64]$script:Scanned
        $total = [int64]$script:Total
        if ($Phase -eq 'matching') {
            $done = [int64]$script:MatchingDone
            $total = [int64]$script:MatchingTotal
        }
        try {
            $counts = [string]::Format(
                [Globalization.CultureInfo]::CurrentCulture,
                [string]$script:ComparingProgressText,
                [object[]]@($done, $total))
            return [string](Get-ScanOperationText $Phase) + ' (' + $counts + ')'
        } catch {
            return [string](Get-ScanOperationText $Phase)
        }
    }
    return [string](Get-ScanOperationText $Phase)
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
        operation = Get-ScanOperationText $Phase
        pid = $PID
        message = $message
    }
    $script:Storage.Set('scan.status', ($payload | ConvertTo-Json -Compress))
}

function Update-ScanProgress {
    param([string]$Phase, [bool]$Force)
    $now = [Environment]::TickCount
    $elapsed = $now - $script:LastTick
    if ($elapsed -lt 0) { $elapsed = 1000 }
    if (-not $Force -and $elapsed -lt 250 -and
        $Phase -eq $script:LastPhase -and
        ($script:Scanned - $script:LastReported) -lt 128) { return }
    $script:LastPhase = $Phase
    $script:LastReported = $script:Scanned
    $script:LastTick = $now
    if ($null -ne $script:Progress) {
        $totalDone = [int64]$script:DoneBytes
        if ($script:FileDone -gt 0 -and [int64]::MaxValue - $totalDone -ge [int64]$script:FileDone) {
            $totalDone += [int64]$script:FileDone
        } elseif ($script:FileDone -gt 0) {
            $totalDone = [int64]::MaxValue
        }
        $fileDone = [int64]$script:FileDone
        $fileSize = [int64]$script:FileSize
        $totalSize = [int64]$script:TotalBytes
        if ($Phase -eq 'listing' -or $Phase -eq 'matching') {
            $fileDone = [int64]0
            $fileSize = [int64]0
            $totalDone = [int64]0
            $totalSize = [int64]0
        }
        try {
            $continued = $script:Progress.Update(
                [string]$script:CurrentPath,
                $fileDone,
                $fileSize,
                $totalDone,
                $totalSize,
                [string]$script:ProgressOperation,
                '',
                [string]$script:ScanRoot,
                (Get-ScanProgressStatus $Phase))
            if ($continued -eq $false) { $script:CancelCached = $true }
        } catch { }
    }
    $statusScanned = [int64]$script:Scanned
    $statusTotal = [int64]$script:Total
    if ($Phase -eq 'matching') {
        $statusScanned = [int64]$script:MatchingDone
        $statusTotal = [int64]$script:MatchingTotal
    }
    try { Write-ScanStatus 'running' $Phase $statusScanned $statusTotal '' } catch {}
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
        $sha256Json = ([string]$group.sha256) | ConvertTo-Json -Compress
        $sizeText = ([int64]$group.size).ToString(
            [Globalization.CultureInfo]::InvariantCulture)
        $items.Add('{"hash":' + $hashJson + ',"sha256":' + $sha256Json + ',"size":' + $sizeText +
            ',"paths":[' + [string]::Join(',', $paths.ToArray()) + ']}')
    }
    $json = '{"root":' + $rootJson + ',"groups":[' +
        [string]::Join(',', $items.ToArray()) + ']}'
    Write-ScanStoredText 'groups' $json
}

function Add-ResultGroup {
    param([string]$Hash, [string]$Sha256, [int64]$Size, $Paths)
    $sorted = New-Object System.Collections.Generic.List[string]
    foreach ($path in $Paths) {
        Wait-IfScanPaused
        if (Test-ScanCancelled) { return $false }
        $text = [string]$path
        if (-not [string]::IsNullOrWhiteSpace($text)) { $sorted.Add($text) }
    }
    if ($sorted.Count -lt 2) { return $true }
    $sorted.Sort([StringComparer]::OrdinalIgnoreCase)
    $script:Groups.Add(@{
        hash = [string]$Hash
        sha256 = [string]$Sha256
        size = $Size
        paths = $sorted.ToArray()
    })
    return $true
}

function ConvertTo-HashText {
    param([byte[]]$Hash)
    return ([BitConverter]::ToString($Hash)).Replace('-', '')
}

function Get-ContentHashes {
    param([string]$Path, [int64]$Length)
    $script:CurrentPath = $Path
    $script:FileSize = if ($Length -gt 0) { $Length } else { [int64]1 }
    $script:FileDone = [int64]0

    if ($null -ne $script:HashProvider) {
        $script:HashProviderFailure = ''
        $provided = $null
        try {
            $provided = & $script:HashProvider $Path $Length `
                ([int64]$script:DoneBytes) ([int64]$script:TotalBytes) `
                ([string]$script:ScanRoot)
        } catch {
            $script:LastIoKind = Get-IoKind $_
            if ($script:LastIoKind -eq 'other') {
                $script:LastIoKind = 'provider_error'
                $script:HashProviderFailure = [string]$_.Exception.Message
            }
            return $null
        }
        $provider = [string](Get-ScanProperty $provided 'provider')
        if (-not [string]::IsNullOrWhiteSpace($provider)) {
            $errorCode = 0
            try { $errorCode = [int](Get-ScanProperty $provided 'error') } catch { $errorCode = 0 }
            if ($errorCode -ne 0) {
                $script:LastIoKind = Get-ScanIoKindFromCode $errorCode
                if ($script:LastIoKind -eq 'other') {
                    $script:LastIoKind = 'provider_error'
                    $script:HashProviderFailure =
                        'The checksum provider returned error code ' + $errorCode.ToString(
                            [Globalization.CultureInfo]::InvariantCulture) + '.'
                }
                return $null
            }
            $actualLength = [int64]0
            try { $actualLength = [int64](Get-ScanProperty $provided 'size') } catch { }
            if ($actualLength -ne $Length) {
                $script:LastIoKind = 'changed'
                return $null
            }
            $providedHashes = Get-ScanProperty $provided 'hashes'
            $sha256 = [string](Get-ScanProperty $provided 'sha256')
            if ([string]::IsNullOrWhiteSpace($sha256)) {
                $sha256 = [string](Get-ScanProperty $providedHashes 'SHA256')
            }
            if ($sha256 -notmatch '^[0-9A-Fa-f]{64}$') {
                $script:LastIoKind = 'provider_error'
                $script:HashProviderFailure = 'The checksum provider omitted a valid SHA-256 digest.'
                return $null
            }
            $selectedHashes = New-Object System.Collections.Generic.List[string]
            foreach ($algorithm in $script:HashAlgorithms) {
                $digest = [string](Get-ScanProperty $providedHashes $algorithm)
                if ([string]::IsNullOrWhiteSpace($digest)) {
                    $digest = [string](Get-ScanProperty $provided $algorithm.ToLowerInvariant())
                }
                $expectedLength = switch ($algorithm) {
                    'CRC32' { 8 }
                    'MD5' { 32 }
                    'SHA1' { 40 }
                    'SHA256' { 64 }
                    'SHA512' { 128 }
                    default { 0 }
                }
                if ($expectedLength -le 0 -or
                    $digest -notmatch ('^[0-9A-Fa-f]{' + $expectedLength + '}$')) {
                    $script:LastIoKind = 'provider_error'
                    $script:HashProviderFailure = 'The checksum provider omitted a valid ' +
                        $algorithm + ' digest.'
                    return $null
                }
                $selectedHashes.Add($digest.ToUpperInvariant())
            }
            $script:FileDone = [int64]$Length
            return [pscustomobject]@{
                hash = [string]::Join(':', $selectedHashes.ToArray())
                sha256 = $sha256.ToUpperInvariant()
            }
        }
        if ([string](Get-ScanProperty $provided 'code') -eq 'permission_denied') {
            $script:LastIoKind = 'denied'
            return $null
        }
        # Older Salamatrix hosts may not publish the checksum service. Keep the
        # local streaming hasher available as a compatibility fallback.
        $script:HashProvider = $null
    }

    Initialize-ContentHash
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
        $remaining = $Length
        while ($remaining -gt 0) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return $null }
            $want = $buffer.Length
            if ([int64]$want -gt $remaining) { $want = [int]$remaining }
            $read = $stream.Read($buffer, 0, $want)
            if ($read -le 0) { break }
            foreach ($algorithm in $script:HashingAlgorithms) {
                if ($algorithm -eq 'CRC32') {
                    $script:Crc32Algorithm.Append($buffer, 0, $read)
                } else {
                    [void]$script:Hashers[$algorithm].TransformBlock(
                        $buffer, 0, $read, $buffer, 0)
                }
            }
            $script:FileDone += [int64]$read
            $remaining -= [int64]$read
            Update-ScanProgress 'hashing' $false
        }
        if ($remaining -ne 0 -or [int64]$stream.Length -ne $Length) {
            $script:LastIoKind = 'changed'
            return $null
        }
        $finalBlock = New-Object byte[] 0
        $digests = @{}
        foreach ($algorithm in $script:HashingAlgorithms) {
            if ($algorithm -eq 'CRC32') {
                $digests[$algorithm] = [string]$script:Crc32Algorithm.GetHashHex()
            } else {
                $hasher = $script:Hashers[$algorithm]
                [void]$hasher.TransformFinalBlock($finalBlock, 0, 0)
                $digests[$algorithm] = ConvertTo-HashText $hasher.Hash
            }
        }
        $selectedHashes = New-Object System.Collections.Generic.List[string]
        foreach ($algorithm in $script:HashAlgorithms) {
            $selectedHashes.Add([string]$digests[$algorithm])
        }
        return [pscustomobject]@{
            hash = [string]::Join(':', $selectedHashes.ToArray())
            sha256 = [string]$digests['SHA256']
        }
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

function Add-TreeDirectoryBatch {
    param(
        $BySize, [string]$Current,
        [string[]]$FileNames, [long[]]$FileSizes,
        [int[]]$FileReparse, [string[]]$DirectoryNames)
    $script:CurrentPath = ConvertTo-StoredPath $Current
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
    for ($index = 0; $index -lt $FileNames.Length; $index++) {
        Wait-IfScanPaused
        if (Test-ScanCancelled) { return $false }
        Add-ListedFile $BySize $Current ([string]$FileNames[$index]) `
            ([int64]$FileSizes[$index]) ($FileReparse[$index] -ne 0)
    }
    foreach ($name in $DirectoryNames) {
        Wait-IfScanPaused
        if (Test-ScanCancelled) { return $false }
        $script:PendingDirectories.Add((Join-FoundPath $Current ([string]$name)))
    }
    Update-ScanProgress 'listing' $false
    return -not (Test-ScanCancelled)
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
    $listedInBatch = 0
    $lastProgressTick = [Environment]::TickCount
    try {
        foreach ($file in $info.EnumerateFiles()) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $reparse = ($file.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0
            Add-ListedFile $BySize $Current $file.Name ([int64]$file.Length) $reparse
            $listedInBatch++
            $now = [Environment]::TickCount
            $elapsed = $now - $lastProgressTick
            if ($elapsed -lt 0) { $elapsed = 1000 }
            if ($listedInBatch -ge 128 -or $elapsed -ge 200) {
                Update-ScanProgress 'listing' $false
                $listedInBatch = 0
                $lastProgressTick = $now
            }
        }
    } catch {
        $kind = Get-IoKind $_
        if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $Current }
        elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Current }
    }
    Update-ScanProgress 'listing' $false
    $directoriesInBatch = 0
    $lastProgressTick = [Environment]::TickCount
    try {
        foreach ($directory in $info.EnumerateDirectories()) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { return }
            $script:PendingDirectories.Add((Join-FoundPath $Current $directory.Name))
            $directoriesInBatch++
            $now = [Environment]::TickCount
            $elapsed = $now - $lastProgressTick
            if ($elapsed -lt 0) { $elapsed = 1000 }
            if ($directoriesInBatch -ge 128 -or $elapsed -ge 200) {
                Update-ScanProgress 'listing' $false
                $directoriesInBatch = 0
                $lastProgressTick = $now
            }
        }
    } catch {
        $kind = Get-IoKind $_
        if ($kind -eq 'denied') { Add-OmittedPath $script:DeniedDirectories $Current }
        elseif ($kind -eq 'locked') { Add-OmittedPath $script:LockedFiles $Current }
    }
    Update-ScanProgress 'listing' $false
}

function Add-TreeDirectory {
    param([string]$Current, $BySize)
    Initialize-DirectoryListing
    if (-not $script:FinderNative) {
        Add-TreeFilesFallback $Current $BySize
        return
    }
    $callbackState = @{ received = $false; error = $null }
    $batchHandler = {
        param([string[]]$fileNames, [long[]]$fileSizes,
            [int[]]$fileReparse, [string[]]$directoryNames)
        $callbackState.received = $true
        try {
            return [bool](Add-TreeDirectoryBatch $BySize $Current `
                $fileNames $fileSizes $fileReparse $directoryNames)
        } catch {
            $callbackState.error = $_
            return $false
        }
    }
    $callback = [SameFilesDirectoryBatchCallback]$batchHandler
    $code = 0
    try {
        $code = [SameFilesFinder]::ListDirectory($Current, $callback)
    } catch {
        if (-not $callbackState.received) {
            Add-TreeFilesFallback $Current $BySize
            return
        }
        if ($null -ne $callbackState.error) { throw $callbackState.error }
        throw
    }
    if ($null -ne $callbackState.error) {
        throw $callbackState.error
    }
    if ($code -eq 1223) {
        return
    }
    if ($code -ne 0) {
        Add-DirectoryOmission $Current $code $true
        return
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
    $accounted = [int64]$script:FileDone
    if ($script:FileSize -gt $accounted) { $accounted = [int64]$script:FileSize }
    Add-DoneBytes $accounted
    $script:FileDone = [int64]0
    $script:Scanned++
    Update-ScanProgress 'hashing' $false
}

function Add-TotalScanBytes {
    param([int64]$Size, [int64]$Count)
    if ($Size -le 0 -or $Count -le 0) { return }
    $bytes = [int64]::MaxValue
    if ($Size -le ([int64]::MaxValue / $Count)) {
        $bytes = [int64]($Size * $Count)
    }
    if ([int64]::MaxValue - $script:TotalBytes -lt $bytes) {
        $script:TotalBytes = [int64]::MaxValue
    } else {
        $script:TotalBytes += $bytes
    }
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
    elseif ($script:LastIoKind -eq 'provider_error') {
        $detail = [string]$script:HashProviderFailure
        if ([string]::IsNullOrWhiteSpace($detail)) {
            $detail = 'The checksum provider returned an invalid result.'
        }
        throw $detail
    }
}

function Add-ContentHashes {
    param($BySize, $OtherSizes, $ByHash, $SizeByHash, $HashByKey, $Sha256ByKey)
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
            $hashResult = $null
            try { $hashResult = Get-ContentHashes ([string]$path) $size }
            catch { $script:LastIoKind = Get-IoKind $_; $hashResult = $null }
            if (Test-ScanCancelled) { return }
            if ($null -eq $hashResult) {
                Add-HashFailure ([string]$path)
                Add-FinishedFile
                continue
            }
            $hash = [string](Get-ScanProperty $hashResult 'hash')
            $sha256 = [string](Get-ScanProperty $hashResult 'sha256')
            if ([string]::IsNullOrWhiteSpace($hash) -or
                $sha256 -notmatch '^[0-9A-Fa-f]{64}$') {
                $script:LastIoKind = 'other'
                Add-HashFailure ([string]$path)
                Add-FinishedFile
                continue
            }
            $identity = $hash + '|' + $sha256.ToUpperInvariant()
            Add-HashGroup $ByHash $identity ([string]$path)
            if (-not $SizeByHash.ContainsKey($identity)) { $SizeByHash[$identity] = $size }
            $HashByKey[$identity] = $hash
            $Sha256ByKey[$identity] = $sha256.ToUpperInvariant()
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
    $requestText = [string]$script:Storage.Get('scan.request', '')
    if ([string]::IsNullOrWhiteSpace($requestText)) {
        throw 'The scan request is missing from Salamatrix storage.'
    }
    $request = $requestText | ConvertFrom-Json
    $script:RequestedRoots = $null
    Get-ScanRoots $request
    $roots = $script:RequestedRoots
    $script:ScanRoot = if ($roots.Count -ge 2) {
        [string]$roots[0] + ' | ' + [string]$roots[1]
    } else { [string]$roots[0] }
    $script:HashAlgorithms = Get-ScanHashAlgorithms
    $hashingAlgorithms = New-Object System.Collections.Generic.List[string]
    foreach ($algorithm in $script:HashAlgorithms) {
        if (-not $hashingAlgorithms.Contains([string]$algorithm)) {
            $hashingAlgorithms.Add([string]$algorithm)
        }
    }
    if (-not $hashingAlgorithms.Contains('SHA256')) { $hashingAlgorithms.Add('SHA256') }
    $script:HashingAlgorithms = $hashingAlgorithms.ToArray()
    $script:Listed = [int64]0
    $script:Scanned = [int64]0
    $script:Total = [int64]0
    $script:MatchingDone = [int64]0
    $script:MatchingTotal = [int64]0
    $script:CurrentPath = ''
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
    $script:DoneBytes = [int64]0
    $script:TotalBytes = [int64]0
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
        Write-RecoveryFiles $firstSizes $secondSizes $null $null @{} @{} @{}
        Write-DuplicateGroups
        Write-ScanStatus 'cancelled' 'cancelled' $script:Listed $script:Listed ''
        return
    }

    $candidateCount = [int64]0
    foreach ($bucket in $firstSizes.GetEnumerator()) {
        if ($null -ne $secondSizes -and $secondSizes.ContainsKey($bucket.Key)) {
            $candidateCount += [int64]$bucket.Value.Count
            $candidateCount += [int64]$secondSizes[$bucket.Key].Count
            Add-TotalScanBytes ([int64]$bucket.Key) ([int64]$bucket.Value.Count)
            Add-TotalScanBytes ([int64]$bucket.Key) ([int64]$secondSizes[$bucket.Key].Count)
        } elseif ($null -eq $secondSizes -and $bucket.Value.Count -ge 2) {
            Add-TotalScanBytes ([int64]$bucket.Key) ([int64]$bucket.Value.Count)
        }
    }
    $script:Total = if ($null -eq $secondSizes) { $script:Listed } else { $candidateCount }
    $script:DoneBytes = [int64]0
    $script:Scanned = [int64]0
    $script:FileDone = [int64]0
    $script:FileSize = [int64]0
    $script:LastReported = [int64]-1000
    Update-ScanProgress 'hashing' $true
    if ($null -eq $script:HashProvider) { Initialize-ContentHash }
    $firstHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
    $sizeByHash = @{}
    $hashByKey = @{}
    $sha256ByKey = @{}
    Add-ContentHashes $firstSizes $secondSizes $firstHashes $sizeByHash $hashByKey $sha256ByKey
    $secondHashes = $null
    if ($null -ne $secondSizes -and -not (Test-ScanCancelled)) {
        $secondHashes = New-Object 'System.Collections.Generic.Dictionary[string,System.Collections.Generic.List[string]]'
        Add-ContentHashes $secondSizes $firstSizes $secondHashes $sizeByHash $hashByKey $sha256ByKey
    }
    if (-not (Test-ScanCancelled)) {
        $script:MatchingDone = [int64]0
        $script:MatchingTotal = [int64]$firstHashes.Count
        $script:FileDone = [int64]0
        $script:FileSize = [int64]0
        $script:LastReported = [int64]-1000
        Update-ScanProgress 'matching' $true
        foreach ($sameHash in $firstHashes.GetEnumerator()) {
            Wait-IfScanPaused
            if (Test-ScanCancelled) { break }
            if ($null -eq $secondHashes) {
                if ($sameHash.Value.Count -ge 2) {
                    [void](Add-ResultGroup ([string]$hashByKey[$sameHash.Key]) `
                        ([string]$sha256ByKey[$sameHash.Key]) `
                        ([int64]$sizeByHash[$sameHash.Key]) $sameHash.Value)
                }
            } elseif ($secondHashes.ContainsKey($sameHash.Key)) {
                $seen = [System.Collections.Generic.HashSet[string]]::new(
                    [StringComparer]::OrdinalIgnoreCase)
                $paths = New-Object System.Collections.Generic.List[string]
                foreach ($path in $sameHash.Value) {
                    Wait-IfScanPaused
                    if (Test-ScanCancelled) { break }
                    if ($seen.Add([string]$path)) { $paths.Add([string]$path) }
                }
                if (Test-ScanCancelled) { break }
                foreach ($path in $secondHashes[$sameHash.Key]) {
                    Wait-IfScanPaused
                    if (Test-ScanCancelled) { break }
                    if ($seen.Add([string]$path)) { $paths.Add([string]$path) }
                }
                if (Test-ScanCancelled) { break }
                [void](Add-ResultGroup ([string]$hashByKey[$sameHash.Key]) `
                    ([string]$sha256ByKey[$sameHash.Key]) `
                    ([int64]$sizeByHash[$sameHash.Key]) $paths)
            }
            if (Test-ScanCancelled) { break }
            $script:MatchingDone++
            Update-ScanProgress 'matching' $false
        }
    }

    Write-RecoveryFiles $firstSizes $secondSizes $firstHashes $secondHashes `
        $sizeByHash $hashByKey $sha256ByKey
    Write-DuplicateGroups
    if (Test-ScanCancelled) {
        Write-ScanStatus 'cancelled' 'cancelled' $script:Scanned $script:Total ''
    } else {
        $script:Scanned = $script:Total
        Write-ScanStatus 'complete' 'complete' $script:Scanned $script:Total ''
    }
}

if ($null -eq $Storage) { throw 'Salamatrix storage is unavailable.' }
$script:Storage = $Storage
$script:ScanRoot = ''
$script:CurrentPath = ''
$script:FileDone = [int64]0
$script:FileSize = [int64]0
$script:DoneBytes = [int64]0
$script:TotalBytes = [int64]0
$script:LastTick = 0
$script:ControlTick = 0
$script:CancelCached = $false
$script:PauseCached = $false
$script:Progress = $Progress
$script:HashProvider = $HashProvider
$script:ProgressOperation = if ([string]::IsNullOrWhiteSpace($ProgressOperation)) {
    'Searching for duplicate files'
} else { $ProgressOperation }
$script:ListingStatus = if ([string]::IsNullOrWhiteSpace($ListingStatus)) {
    'Listing files'
} else { $ListingStatus }
$script:HashingStatus = if ([string]::IsNullOrWhiteSpace($HashingStatus)) {
    'Hashing SHA-256 + SHA-512'
} else { $HashingStatus }
$script:MatchingStatus = if ([string]::IsNullOrWhiteSpace($MatchingStatus)) {
    'Comparing hashes'
} else { $MatchingStatus }
$script:ListingProgressText = if ([string]::IsNullOrWhiteSpace($ListingProgressText)) {
    'Listing files: {0}'
} else { $ListingProgressText }
$script:ComparingProgressText = if ([string]::IsNullOrWhiteSpace($ComparingProgressText)) {
    '{0}/{1}'
} else { $ComparingProgressText }
$script:MatchingDone = [int64]0
$script:MatchingTotal = [int64]0
$script:HashAlgorithms = @()
$script:HashingAlgorithms = @()
$script:Hashers = @{}
$script:HashProviderFailure = ''
$script:Crc32Algorithm = $null
$script:HashBuffer = $null
$script:FinderReady = $false
$script:FinderNative = $false
$script:PendingDirectories = $null
$script:Groups = New-Object System.Collections.Generic.List[object]
try {
    Invoke-DuplicateScan
} catch {
    $detail = Limit-ScanText ([string]$_.Exception.Message) 400
    try { Write-ScanStatus 'failed' 'failed' 0 0 $detail } catch { }
    throw
} finally {
    Close-ContentHash
}
