# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-10 | Open device details, correct quick-scan computer types, and describe bare addresses. | A double-click looped back to the subnet list, ordinary PCs were labeled IoT, and ping-only addresses had no explanation. | | Grok 4.7 |
# | 2026-12-03 | Return adapter lists without letting PowerShell unroll them. | An empty list came back as null, so adding a row threw and the panel stayed on the note. | | Grok 4.7 |
# | 2026-12-03 | List subnets from the TCP/IP registry without blocking calls. | Interface and WMI queries kept the panel loading and published no rows. | | Grok 4.7 |
# | 2026-12-03 | Enumerate adapter lists without the PowerShell array binder. | New-Object List[object] made every reader throw before a subnet could be published. | | Grok 4.7 |
# | 2026-12-03 | List subnets from the IPv4 table and open KillerScan with no selection. | A zero mask and a missing subnet made the panel and Open KillerScan look empty. | | Grok 4.7 |
# | 2026-12-03 | Read every IPv4 adapter from the address table. | A zero .NET mask left the panel on the no-network row. | | Grok 4.7 |
# | 2026-12-03 | Open the KillerScan window for the selected network. | The panel lists every adapter and the project's own window is the viewer. | | Grok 4.7 |
# | 2026-12-03 | Refresh network rows that are already listed. | A panel refresh updates hosts in place instead of clearing every row. | | Grok 4.7 |
# | 2026-12-03 | Prefer live IPv4 prefixes over an empty detection file. | The panel still showed only the no-network row when the host snapshot had no adapters. | | Grok 4.7 |
# | 2026-12-03 | Read live IPv4 adapters when detection returns none. | An empty adapter list replaced the subnet fallback and the panel reported no network. | | Grok 4.7 |
# | 2026-12-03 | Show every adapter and open a network report. | One subnet and a message box were not the scanner's device, service, and topology views. | | Grok 4.7 |
# | 2026-12-02 | Keep panel ids inside the 255-byte item limit. | Base64 of a long target was rejected by the file-system host. | | Grok 4.7 |
# | 2026-12-02 | List cached network scans and start KillerScan.Engine beside the panel. | A subnet scan does not fit in the file-system worker timeout. | | Grok 4.7 |
Set-StrictMode -Version 2.0

# The manifest interval cannot be changed by a list handler. refreshDepth 1
# keeps the root still and polls subnet and device folders while a detached
# scan rewrites its result file.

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

function Get-ScannerStrings {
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

function Get-ObjectProperty {
    param($Object, [string]$Name)
    if ($null -eq $Object) { return $null }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function New-ObjectList {
    # Windows PowerShell throws "Argument types do not match" from @() and foreach
    # on a List[object] created by New-Object. The constructor does not.
    # The comma keeps the empty list itself. Without it the return is enumerated
    # to nothing, the caller gets $null, and the next method call fails.
    return ,([System.Collections.Generic.List[object]]::new())
}

function Get-ListItems {
    param($Value)
    # The comma keeps an empty array as one object. A bare return @() vanishes.
    # ToArray avoids @() and the indexer. Both can hang or throw on List[object].
    if ($null -eq $Value) { return ,@() }
    if ($Value -is [string]) {
        $single = New-Object object[] 1
        $single[0] = $Value
        return ,$single
    }
    if ($Value -is [System.Array]) { return ,$Value }
    try {
        $copy = $Value.ToArray()
        if ($copy -is [System.Array]) { return ,$copy }
    } catch {}
    $single = New-Object object[] 1
    $single[0] = $Value
    return ,$single
}

function Get-NativeType {
    param([string]$Name, [string]$Definition)
    $dot = $Name.LastIndexOf('.')
    $namespace = $Name.Substring(0, $dot)
    $simple = $Name.Substring($dot + 1)
    try {
        $created = Add-Type -Namespace $namespace -Name $simple -MemberDefinition $Definition -PassThru
        if ($created -is [System.Array]) { return $created[0] }
        return $created
    } catch {
        foreach ($assembly in [AppDomain]::CurrentDomain.GetAssemblies()) {
            $found = $assembly.GetType($Name, $false)
            if ($null -ne $found) { return $found }
        }
        throw
    }
}

function Get-ScannerDataRoot {
    $root = [Environment]::GetFolderPath('LocalApplicationData')
    if ([string]::IsNullOrWhiteSpace($root)) { $root = $env:LOCALAPPDATA }
    if ([string]::IsNullOrWhiteSpace($root)) {
        throw 'The local application data folder is not available.'
    }
    $path = Join-Path $root 'Open Samandarin\network-scanner'
    if (-not (Test-Path -LiteralPath $path)) {
        New-Item -ItemType Directory -Path $path -Force | Out-Null
    }
    return $path
}

function Get-ScannerHostPath {
    return (Join-Path $PSScriptRoot 'lib\ScannerHost.exe')
}

function Test-ScannerHostPresent {
    return Test-Path -LiteralPath (Get-ScannerHostPath) -PathType Leaf
}

function ConvertTo-PanelName {
    param([string]$Name, [string]$Fallback)
    if ([string]::IsNullOrWhiteSpace($Name)) { $Name = $Fallback }
    $safe = ([string]$Name).Replace('\', [string][char]0x2215).Replace('/', [string][char]0x2215)
    $builder = New-Object System.Text.StringBuilder
    foreach ($character in $safe.ToCharArray()) {
        if ([int]$character -ge 32) { [void]$builder.Append($character) }
    }
    $safe = $builder.ToString().Trim()
    if ([string]::IsNullOrWhiteSpace($safe)) { $safe = $Fallback }
    if ($safe.Length -gt 180) {
        $limit = 180
        if ([char]::IsHighSurrogate($safe[$limit - 1])) { $limit-- }
        $safe = $safe.Substring(0, $limit)
    }
    return $safe
}

function Get-TargetKey {
    param([string]$Target)
    $builder = New-Object System.Text.StringBuilder
    foreach ($character in ([string]$Target).Trim().ToCharArray()) {
        if ($character -eq '/' -or $character -eq '\' -or $character -eq ':') {
            [void]$builder.Append('_')
        } elseif ($character -eq ' ' -or $character -eq "`t") {
            continue
        } elseif ($character -match '[0-9A-Za-z._-]') {
            [void]$builder.Append($character)
        } else { return '' }
    }
    $key = $builder.ToString()
    if ($key.Length -eq 0 -or $key.Length -gt 180) { return '' }
    return $key
}

# Panel item ids are limited to 255 bytes. The storage key is at most 180
# characters and contains no slash, so a prefixed id stays inside that limit.
function New-NetworkItemId {
    param([string]$Target)
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { return '' }
    return 'net~' + $key
}

function New-DeviceItemId {
    param([string]$Target, [string]$Ip, [bool]$Web)
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { return '' }
    $prefix = if ($Web) { 'dev~web~' } else { 'dev~' }
    return $prefix + $key + '~' + $Ip
}

function New-RowItemId {
    param([string]$Target, [string]$Ip, [string]$Kind, [string]$Value, [bool]$Web)
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { return '' }
    $prefix = if ($Web) { 'row~web~' } else { 'row~' }
    return $prefix + $key + '~' + $Ip + '~' + $Kind + '~' + $Value
}

function New-NoteItemId {
    param([string]$Kind, [string]$Target)
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { $key = 'none' }
    return 'note~' + $Kind + '~' + $key
}

function Resolve-ScannerTarget {
    param([string]$DataRoot, [string]$Key)
    if ([string]::IsNullOrWhiteSpace($Key)) { return '' }
    $scan = Read-JsonFile (Join-Path (Join-Path $DataRoot 'scans') ($Key + '.json'))
    $recorded = [string](Get-ObjectProperty $scan 'target')
    if ((Get-TargetKey $recorded) -eq $Key) { return $recorded }
    $adapters = (Get-ListItems (Get-Adapters $DataRoot))
    foreach ($adapter in $adapters) {
        if ((Get-AdapterStorageKey $adapter $adapters) -eq $Key) {
            return [string](Get-ObjectProperty $adapter 'subnet')
        }
    }
    foreach ($candidate in (Get-CustomTargets $DataRoot)) {
        if ((Get-TargetKey $candidate) -eq $Key) { return $candidate }
    }
    return ''
}

function Format-ProcessArgument {
    param([string]$Value)
    $text = [string]$Value
    if ($text.IndexOf('"') -ge 0 -or $text.IndexOf("`n") -ge 0 -or
        $text.IndexOf("`r") -ge 0) {
        throw 'An argument contains a character that cannot be passed safely.'
    }
    return '"' + $text + '"'
}

function Invoke-ScannerHost {
    param([string[]]$ArgumentList, [int]$WaitMs = 20000)
    $executable = Get-ScannerHostPath
    if (-not (Test-Path -LiteralPath $executable -PathType Leaf)) { return $null }
    $quoted = @()
    try {
        foreach ($argument in $ArgumentList) { $quoted += (Format-ProcessArgument $argument) }
    } catch {
        return ,@{running=$false; exitCode=2; error=$_.Exception.Message}
    }
    $start = New-Object System.Diagnostics.ProcessStartInfo
    $start.FileName = $executable
    $start.Arguments = ($quoted -join ' ')
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.WorkingDirectory = $PSScriptRoot
    $process = [Diagnostics.Process]::Start($start)
    if ($null -eq $process) { return $null }
    $finished = $process.WaitForExit($WaitMs)
    return ,@{running=(-not $finished); exitCode=$(if ($finished) { [int]$process.ExitCode } else { $null }); error=''}
}

function Read-JsonFile {
    param([string]$Path)
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $null }
    try {
        return (Get-Content -LiteralPath $Path -Raw -Encoding UTF8 | ConvertFrom-Json)
    } catch { return $null }
}

function Write-JsonFile {
    param([string]$Path, $Value)
    $directory = Split-Path -Parent $Path
    if (-not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $temporary = $Path + '.tmp'
    $json = $Value | ConvertTo-Json -Depth 6 -Compress
    [IO.File]::WriteAllText($temporary, $json, (New-Object System.Text.UTF8Encoding $false))
    if (Test-Path -LiteralPath $Path) { Remove-Item -LiteralPath $Path -Force }
    [IO.File]::Move($temporary, $Path)
}

function Get-ScanFilePath {
    param([string]$DataRoot, [string]$Target)
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { return '' }
    return (Join-Path (Join-Path $DataRoot 'scans') ($key + '.json'))
}

function Get-InvocationItemId {
    $item = Get-ObjectProperty $Salamander.invocation 'item'
    return [string](Get-ObjectProperty $item 'id')
}

function Get-ScanPathSegments {
    $path = [string](Get-ObjectProperty $Salamander.invocation 'path')
    $marker = 'NetworkScanner!scan'
    $index = $path.IndexOf($marker)
    if ($index -lt 0) { return ,@() }
    $relative = $path.Substring($index + $marker.Length).TrimStart('\','/')
    if ([string]::IsNullOrWhiteSpace($relative)) { return ,@() }
    $segments = @($relative -split '[\\/]+' | Where-Object { -not [string]::IsNullOrWhiteSpace($_) })
    return ,$segments
}

function Get-CurrentPathItemId {
    $segments = @(Get-ScanPathSegments)
    if ($null -eq $segments -or $segments.Count -eq 0) { return '' }
    return [string]$segments[$segments.Count - 1]
}

function Get-IdentityFromItemId {
    param([string]$ItemId)
    $identity = @{kind=''; key=''; target=''; ip=''; row=''; value=''}
    if ([string]::IsNullOrWhiteSpace($ItemId)) { return $identity }
    $prefix = ''
    foreach ($candidate in @('dev~web~','row~web~','dev~','row~','net~','note~')) {
        if ($ItemId.StartsWith($candidate)) { $prefix = $candidate; break }
    }
    if ($prefix -eq '') { return $identity }
    $rest = $ItemId.Substring($prefix.Length)
    $parts = @($rest -split '~')
    switch ($prefix) {
        'net~' { $identity.kind = 'net'; $identity.key = $rest }
        'note~' {
            $identity.kind = 'note'
            if ($parts.Count -ge 1) { $identity.row = [string]$parts[0] }
            if ($parts.Count -ge 2) { $identity.key = [string]$parts[1] }
        }
        default {
            $identity.kind = if ($prefix.StartsWith('dev~')) { 'dev' } else { 'row' }
            if ($parts.Count -ge 1) { $identity.key = [string]$parts[0] }
            if ($parts.Count -ge 2) { $identity.ip = [string]$parts[1] }
            if ($parts.Count -ge 3) { $identity.row = [string]$parts[2] }
            if ($parts.Count -ge 4) { $identity.value = [string]$parts[3] }
        }
    }
    return ,$identity
}

function Complete-ScannerIdentity {
    param([string]$DataRoot, [string]$ItemId)
    $identity = Get-IdentityFromItemId $ItemId
    $identity.target = Resolve-ScannerTarget $DataRoot ([string]$identity.key)
    return ,$identity
}

function New-ScanItem {
    param(
        [string]$Id, [string]$Name, [bool]$Directory,
        [string]$Address, [string]$Kind, [string]$Detail)
    return ,@{
        id=$Id
        name=$Name
        compactName=$Name
        directory=$Directory
        enabled=$true
        columns=@{address=$Address; kind=$Kind; detail=$Detail}
    }
}

function Add-ScanItems {
    param([object[]]$Items)
    if ($null -eq $Items -or $Items.Count -eq 0) { return }
    [void]$Salamander.file_system.UpdateItems($Items)
}

function Get-StageText {
    param($Scan, $Strings)
    switch ([string](Get-ObjectProperty $Scan 'stage')) {
        'discovering' { return [string]$Strings.strings.stageDiscovering }
        'resolvingMacs' { return [string]$Strings.strings.stageResolvingMacs }
        'probing' { return [string]$Strings.strings.stageProbing }
        'resolvingHosts' { return [string]$Strings.strings.stageResolvingHosts }
        'complete' { return [string]$Strings.strings.stageComplete }
        'probe' { return [string]$Strings.strings.stageProbe }
        default { return [string]$Strings.strings.scanning }
    }
}

function Get-ConfidenceText {
    param([string]$Confidence, $Strings)
    switch ($Confidence) {
        'low' { return [string]$Strings.strings.confidenceLow }
        'medium' { return [string]$Strings.strings.confidenceMedium }
        'high' { return [string]$Strings.strings.confidenceHigh }
        'manual' { return [string]$Strings.strings.confidenceManual }
        default { return $Confidence }
    }
}

function Test-RecordedWebAddress {
    param([string]$Address)
    return $Address -match '^https?://(?:\d{1,3}\.){3}\d{1,3}:\d{1,5}/$'
}

function Get-CustomTargets {
    param([string]$DataRoot)
    $document = Read-JsonFile (Join-Path $DataRoot 'custom-targets.json')
    $targets = @(Get-ObjectProperty $document 'targets')
    $clean = New-Object System.Collections.Generic.List[string]
    foreach ($target in $targets) {
        $text = [string]$target
        if (-not [string]::IsNullOrWhiteSpace($text)) { $clean.Add($text) }
    }
    return ,$clean.ToArray()
}

function Get-DeviceRecord {
    param([string]$DataRoot, [string]$Target, [string]$Ip)
    $path = Get-ScanFilePath $DataRoot $Target
    if ([string]::IsNullOrWhiteSpace($path)) { return $null }
    $scan = Read-JsonFile $path
    foreach ($device in @(Get-ObjectProperty $scan 'devices')) {
        if ($null -eq $device) { continue }
        if ([string](Get-ObjectProperty $device 'ip') -eq $Ip) { return $device }
    }
    return $null
}

function Show-ScannerMessage {
    param([string]$Message, $Strings, [string]$Icon = 'Information')
    [void]$Salamander.ui.MessageBox(
        $Message, [string]$Strings.strings.errorTitle, 'OK', $Icon)
}

function Show-HostMissing {
    param($Strings)
    Show-ScannerMessage ([string]$Strings.strings.hostMissing) $Strings 'Warning'
}

function Start-RecordedScan {
    param([string]$DataRoot, [string]$Target, $Strings, [bool]$Full = $false, [bool]$Quiet = $false)
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $Strings; return }
    if ([string]::IsNullOrWhiteSpace($Target)) {
        Show-ScannerMessage ([string]$Strings.strings.selectNetwork) $Strings 'Warning'
        return
    }
    if ($Full) {
        $result = Invoke-ScannerHost -ArgumentList (@('scan','--data',$DataRoot,'--target',$Target,'--full')) -WaitMs 800
    } else {
        $result = Invoke-ScannerHost -ArgumentList (@('scan','--data',$DataRoot,'--target',$Target,'--quick')) -WaitMs 800
    }
    if ($null -eq $result) { Show-HostMissing $Strings; return }
    if ($result.running) { return }
    if ([int]$result.exitCode -eq 3) {
        if (-not $Quiet) {
            Show-ScannerMessage ([string]$Strings.strings.alreadyRunning) $Strings 'Information'
        }
        return
    }
    $scan = Read-JsonFile (Get-ScanFilePath $DataRoot $Target)
    $errorText = [string](Get-ObjectProperty $scan 'error')
    if (-not [string]::IsNullOrWhiteSpace([string]$result.error)) { $errorText = [string]$result.error }
    if ([string]::IsNullOrWhiteSpace($errorText)) { $errorText = [string]$result.exitCode }
    if ([int]$result.exitCode -eq 2) {
        Show-ScannerMessage ([string]::Format([string]$Strings.strings.targetRejected, $errorText)) $Strings 'Warning'
    } else {
        Show-ScannerMessage ([string]::Format([string]$Strings.strings.scanFailed, $errorText)) $Strings 'Error'
    }
}

function Start-RecordedProbe {
    param([string]$DataRoot, [string]$Target, [string]$Ip, $Strings)
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $Strings; return }
    if ($Ip -notmatch '^(?:\d{1,3}\.){3}\d{1,3}$') {
        Show-ScannerMessage ([string]::Format([string]$Strings.strings.targetRejected, $Ip)) $Strings 'Warning'
        return
    }
    $result = Invoke-ScannerHost -ArgumentList @(
        'probe','--data',$DataRoot,'--target',$Target,'--address',$Ip) -WaitMs 800
    if ($null -eq $result) { Show-HostMissing $Strings; return }
    if ($result.running) { return }
    if ([int]$result.exitCode -eq 3) {
        Show-ScannerMessage ([string]$Strings.strings.alreadyRunning) $Strings 'Information'
        return
    }
    Show-ScannerMessage ([string]::Format(
        [string]$Strings.strings.scanFailed, [string]$result.exitCode)) $Strings 'Error'
}

function Open-RecordedWeb {
    param([string]$Address, $Strings)
    if (-not (Test-RecordedWebAddress $Address)) {
        Show-ScannerMessage ([string]$Strings.strings.unsafeAddress) $Strings 'Warning'
        return
    }
    try {
        Start-Process -FilePath $Address -ErrorAction Stop
    } catch {
        Show-ScannerMessage ([string]::Format(
            [string]$Strings.strings.openFailed, $Address, $_.Exception.Message)) $Strings 'Error'
    }
}

function Copy-RecordedAddress {
    param([string]$Address, $Strings)
    if ([string]::IsNullOrWhiteSpace($Address)) { return }
    try {
        [void]$Salamander.clipboard.CopyText($Address, $true)
    } catch {
        Show-ScannerMessage ([string]$Strings.strings.copyFailed) $Strings 'Error'
    }
}

# A quick scan does not probe ports. The engine then guesses IoT for a normal PC
# network card and Mobile for a random Windows MAC. Correct that from the fields
# the scan already stored. A vendor or port signal that actually won stays as-is.
$script:ScannerMacComputerName = New-Object Text.RegularExpressions.Regex (
    '\bmacbook|\bimac(?:pro)?\b|\bmac[\s\-]?mini\b|\bmac[\s\-]?pro(?:\d|\b)|\bmac[\s\-]?studio\b',
    ([Text.RegularExpressions.RegexOptions]::IgnoreCase -bor [Text.RegularExpressions.RegexOptions]::CultureInvariant))
$script:ScannerWindowsHostName = New-Object Text.RegularExpressions.Regex (
    '\b(?:desktop|laptop|notebook)\b|\bwin-[a-z0-9]+\b',
    ([Text.RegularExpressions.RegexOptions]::IgnoreCase -bor [Text.RegularExpressions.RegexOptions]::CultureInvariant))
$script:ScannerPcNicVendor = New-Object Text.RegularExpressions.Regex (
    '\b(?:intel|realtek|broadcom|atheros|azurewave|rivet|ralink|dell|lenovo|asus|asustek|acer|gigabyte|framework|micro-star)\b',
    ([Text.RegularExpressions.RegexOptions]::IgnoreCase -bor [Text.RegularExpressions.RegexOptions]::CultureInvariant))
$script:ScannerHpVendor = New-Object Text.RegularExpressions.Regex (
    '\b(?:hp|hewlett-packard|hewlett packard)\b',
    ([Text.RegularExpressions.RegexOptions]::IgnoreCase -bor [Text.RegularExpressions.RegexOptions]::CultureInvariant))
$script:ScannerWindowsMdns = New-Object Text.RegularExpressions.Regex (
    '_workstation\._tcp|_smb\._tcp|_microsoft',
    ([Text.RegularExpressions.RegexOptions]::IgnoreCase -bor [Text.RegularExpressions.RegexOptions]::CultureInvariant))

function Test-ScannerText {
    param($Pattern, [string]$Text)
    if ([string]::IsNullOrWhiteSpace($Text)) { return $false }
    return $Pattern.IsMatch($Text)
}

function Test-WeakComputerFallback {
    param($Device)
    $type = [string](Get-ObjectProperty $Device 'type')
    if ([string]::IsNullOrWhiteSpace($type)) { $type = 'Unknown' }
    $meaningful = 0
    foreach ($signal in @(Get-ObjectProperty $Device 'signals')) {
        if ($null -eq $signal) { continue }
        $source = [string](Get-ObjectProperty $signal 'source')
        if ([string]::IsNullOrWhiteSpace($source)) { continue }
        $meaningful++
        $source = $source.Trim()
        if ($source.Equals('ttl', [StringComparison]::OrdinalIgnoreCase)) { continue }
        if ($source.Equals('fallback', [StringComparison]::OrdinalIgnoreCase)) {
            $detail = [string](Get-ObjectProperty $signal 'detail')
            if ($detail.IndexOf('no-ports-with-mac', [StringComparison]::OrdinalIgnoreCase) -ge 0 -or
                $detail.IndexOf('private-mac-few-ports', [StringComparison]::OrdinalIgnoreCase) -ge 0) {
                continue
            }
        }
        return $false
    }
    if ($meaningful -eq 0) { return ($type -eq 'IoT' -or $type -eq 'Mobile') }
    return $true
}

function Test-WindowsEvidence {
    param($Device)
    if (-not [string]::IsNullOrWhiteSpace([string](Get-ObjectProperty $Device 'netbios'))) { return $true }
    $smb = [string](Get-ObjectProperty $Device 'smb')
    if ($smb.IndexOf('windows', [StringComparison]::OrdinalIgnoreCase) -ge 0) { return $true }
    $ssdp = [string](Get-ObjectProperty $Device 'ssdp')
    if ($ssdp.IndexOf('windows', [StringComparison]::OrdinalIgnoreCase) -ge 0 -or
        $ssdp.IndexOf('microsoft', [StringComparison]::OrdinalIgnoreCase) -ge 0) { return $true }
    if (Test-ScannerText $script:ScannerWindowsHostName ([string](Get-ObjectProperty $Device 'hostname'))) {
        return $true
    }
    foreach ($name in @(Get-ObjectProperty $Device 'mdns')) {
        if (Test-ScannerText $script:ScannerWindowsMdns ([string]$name)) { return $true }
    }
    return $false
}

function Test-MacComputerName {
    param($Device)
    if (Test-ScannerText $script:ScannerMacComputerName ([string](Get-ObjectProperty $Device 'hostname'))) {
        return $true
    }
    foreach ($name in @(Get-ObjectProperty $Device 'mdns')) {
        if (Test-ScannerText $script:ScannerMacComputerName ([string]$name)) { return $true }
    }
    return $false
}

function Test-MacComputerType {
    param([string]$Type)
    return $Type -eq 'iPhone' -or $Type -eq 'iPad' -or $Type -eq 'Mobile' -or
        $Type -eq 'IoT' -or $Type -eq 'Unknown' -or $Type -eq 'Other'
}

function Test-PcNicVendor {
    param($Device)
    $vendor = [string](Get-ObjectProperty $Device 'vendor')
    if (Test-ScannerText $script:ScannerPcNicVendor $vendor) { return $true }
    $ttl = [string](Get-ObjectProperty $Device 'ttl')
    return ($ttl -eq '128' -and (Test-ScannerText $script:ScannerHpVendor $vendor))
}

function Get-ShownDeviceType {
    param($Device)
    $type = [string](Get-ObjectProperty $Device 'type')
    if ([string]::IsNullOrWhiteSpace($type)) { $type = 'Unknown' }
    $weak = Test-WeakComputerFallback $Device
    if ((Test-MacComputerName $Device) -and ($type -ne 'Windows') -and
        ($weak -or (Test-MacComputerType $type))) {
        return 'Mac'
    }
    if (-not $weak) { return $type }
    if (Test-WindowsEvidence $Device) { return 'Windows' }
    if (Test-PcNicVendor $Device) {
        if ([string](Get-ObjectProperty $Device 'ttl') -eq '128') { return 'Windows' }
        return 'Computer'
    }
    return $type
}

function Test-UnidentifiedDevice {
    param($Device)
    if ((Get-ShownDeviceType $Device) -ne 'Unknown') { return $false }
    foreach ($name in @(
        'mac', 'hostname', 'vendor', 'netbios', 'ssdp', 'httpTitle',
        'sshBanner', 'tlsSubject', 'snmp', 'smb')) {
        if (-not [string]::IsNullOrWhiteSpace([string](Get-ObjectProperty $Device $name))) { return $false }
    }
    foreach ($port in @(Get-ObjectProperty $Device 'ports')) {
        if ($null -ne $port -and -not [string]::IsNullOrWhiteSpace([string]$port)) { return $false }
    }
    foreach ($name in @(Get-ObjectProperty $Device 'mdns')) {
        if (-not [string]::IsNullOrWhiteSpace([string]$name)) { return $false }
    }
    return $true
}

function Get-UnidentifiedDetail {
    param($Device, $Strings)
    $ttl = [string](Get-ObjectProperty $Device 'ttl')
    if ($ttl -match '^\d+$') {
        return [string]::Format([string]$Strings.strings.unidentifiedPing, $ttl)
    }
    return [string]$Strings.strings.unidentifiedSilent
}

function Test-HideUnidentified {
    param([string]$DataRoot)
    $saved = Read-JsonFile (Join-Path $DataRoot 'scan-options.json')
    $value = Get-ObjectProperty $saved 'hideUnidentified'
    if ($value -is [bool]) { return $value }
    if ($value -is [string]) { return $value.Equals('true', [StringComparison]::OrdinalIgnoreCase) }
    return $false
}

function Show-UnresolvedPath {
    param($Strings)
    $name = [string]$Strings.strings.notScanned
    $items = New-ObjectList
    $items.Add((New-ScanItem -Id (New-NoteItemId 'missing' 'path') `
        -Name (ConvertTo-PanelName $name $name) -Directory $false `
        -Address '' -Kind '' -Detail ''))
    Add-ScanItems $items.ToArray()
}

function Show-DeviceDetails {
    param($Device, $Strings)
    if ($null -eq $Device) {
        Show-ScannerMessage ([string]$Strings.strings.notScanned) $Strings 'Information'
        return
    }
    $lines = New-Object System.Collections.Generic.List[string]
    if (Test-UnidentifiedDevice $Device) {
        $lines.Add((Get-UnidentifiedDetail $Device $Strings))
        $lines.Add('')
    }
    $pairs = @(
        @('hostname', [string](Get-ObjectProperty $Device 'hostname')),
        @('mac', [string](Get-ObjectProperty $Device 'mac')),
        @('vendor', [string](Get-ObjectProperty $Device 'vendor')),
        @('deviceType', (Get-ShownDeviceType $Device)),
        @('confidence', (Get-ConfidenceText ([string](Get-ObjectProperty $Device 'confidence')) $Strings)),
        @('ports', ((@(Get-ObjectProperty $Device 'ports') | Where-Object { $null -ne $_ }) -join ', ')),
        @('webPage', [string](Get-ObjectProperty $Device 'web')),
        @('ttl', [string](Get-ObjectProperty $Device 'ttl'))
    )
    foreach ($pair in $pairs) {
        if (-not [string]::IsNullOrWhiteSpace([string]$pair[1])) {
            $label = [string](Get-ObjectProperty $Strings.strings $pair[0])
            $lines.Add($label + ': ' + [string]$pair[1])
        }
    }
    $signalLines = New-Object System.Collections.Generic.List[string]
    foreach ($signal in @(Get-ObjectProperty $Device 'signals')) {
        if ($null -eq $signal) { continue }
        $source = [string](Get-ObjectProperty $signal 'source')
        $detail = [string](Get-ObjectProperty $signal 'detail')
        if ([string]::IsNullOrWhiteSpace($source)) { continue }
        $signalLines.Add($(if ([string]::IsNullOrWhiteSpace($detail)) { $source } else { $source + ': ' + $detail }))
    }
    if ($signalLines.Count -gt 0) {
        $lines.Add('')
        $lines.Add([string]$Strings.strings.signals)
        foreach ($signalLine in $signalLines) { $lines.Add($signalLine) }
    }
    $protocolLines = @(
        @('HTTP', [string](Get-ObjectProperty $Device 'httpTitle')),
        @('SSH', [string](Get-ObjectProperty $Device 'sshBanner')),
        @('TLS', [string](Get-ObjectProperty $Device 'tlsSubject')),
        @('SNMP', [string](Get-ObjectProperty $Device 'snmp')),
        @('NetBIOS', [string](Get-ObjectProperty $Device 'netbios')),
        @('SMB', [string](Get-ObjectProperty $Device 'smb')),
        @('SSDP', [string](Get-ObjectProperty $Device 'ssdp'))
    )
    foreach ($pair in $protocolLines) {
        if (-not [string]::IsNullOrWhiteSpace([string]$pair[1])) {
            $lines.Add([string]$pair[0] + ': ' + [string]$pair[1])
        }
    }
    $httpServer = [string](Get-ObjectProperty $Device 'httpServer')
    if (-not [string]::IsNullOrWhiteSpace($httpServer)) {
        $lines.Add('HTTP server: ' + $httpServer)
    }
    $mdns = ((@(Get-ObjectProperty $Device 'mdns') | Where-Object { -not [string]::IsNullOrWhiteSpace([string]$_) }) -join ', ')
    if (-not [string]::IsNullOrWhiteSpace($mdns)) { $lines.Add('mDNS: ' + $mdns) }
    $text = [string]::Join("`r`n", $lines.ToArray())
    if ($text.Length -gt 4000) {
        $limit = 4000
        if ([char]::IsHighSurrogate($text[$limit - 1])) { $limit-- }
        $text = $text.Substring(0, $limit)
    }
    $title = [string](Get-ObjectProperty $Device 'ip')
    if ([string]::IsNullOrWhiteSpace($title)) { $title = [string]$Strings.name }
    $dialog = $Salamander.ui.Dialog($title, 420, 300)
    try {
        $dialog.AddControl('textbox', 'details', $text, $true, $false, 0,
            @{x=8; y=8; width=404; height=252}, $false, $true)
        $dialog.AddControl('button', 'close', [string]$Strings.strings.close,
            $false, $false, 1, @{x=340; y=270; width=72; height=20},
            $false, $false, @{styleFlags=0x100000})
        [void]$dialog.Show()
    } finally { $dialog.Close() }
}

function Add-NetworkTarget {
    param([string]$DataRoot, $Strings)
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $Strings; return }
    $dialog = $Salamander.ui.Dialog([string]$Strings.strings.addTargetTitle, 360, 118)
    $entered = ''
    try {
        $dialog.AddControl('label', 'prompt', [string]$Strings.strings.addTargetPrompt,
            $false, $false, 0, @{x=8; y=8; width=344; height=24})
        $dialog.AddControl('textbox', 'target', '', $false, $false, 0,
            @{x=8; y=36; width=344; height=14})
        $dialog.AddControl('button', 'ok', [string]$Strings.strings.ok,
            $false, $false, 1, @{x=188; y=88; width=76; height=20},
            $false, $false, @{styleFlags=0x100000})
        $dialog.AddControl('button', 'cancel', [string]$Strings.strings.cancel,
            $false, $false, 2, @{x=272; y=88; width=76; height=20})
        $result = [int]$dialog.Show()
        if ($result -eq 1) {
            $entered = [string](Get-ObjectProperty ($dialog.Get('target')) 'text')
        }
    } finally { $dialog.Close() }
    if ([string]::IsNullOrWhiteSpace($entered)) { return }
    $resultPath = Join-Path $DataRoot ('validate-' + [guid]::NewGuid().ToString('n') + '.json')
    try {
        $validation = Invoke-ScannerHost -ArgumentList @(
            'validate','--data',$DataRoot,'--target',$entered.Trim(),'--result',$resultPath) -WaitMs 20000
        $document = Read-JsonFile $resultPath
        $accepted = $false
        if ($null -ne $validation -and -not $validation.running -and
            [int]$validation.exitCode -eq 0) {
            $accepted = [bool](Get-ObjectProperty $document 'ok')
        }
        if (-not $accepted) {
            $detail = [string](Get-ObjectProperty $document 'detail')
            $reason = [string](Get-ObjectProperty $document 'error')
            if (-not [string]::IsNullOrWhiteSpace($detail)) {
                $reason = ($reason + ' ' + $detail).Trim()
            }
            if ([string]::IsNullOrWhiteSpace($reason)) { $reason = $entered.Trim() }
            Show-ScannerMessage ([string]::Format(
                [string]$Strings.strings.targetRejected, $reason)) $Strings 'Warning'
            return
        }
        $existing = Get-CustomTargets $DataRoot
        $known = New-Object 'System.Collections.Generic.HashSet[string]'
        foreach ($target in $existing) { [void]$known.Add($target) }
        foreach ($adapter in (Get-Adapters $DataRoot)) {
            $detected = [string](Get-ObjectProperty $adapter 'subnet')
            if (-not [string]::IsNullOrWhiteSpace($detected)) { [void]$known.Add($detected) }
        }
        foreach ($target in @(Get-ObjectProperty $document 'targets')) {
            $text = [string]$target
            if (-not [string]::IsNullOrWhiteSpace($text) -and $known.Add($text)) {
                $existing.Add($text)
            }
        }
        Write-JsonFile (Join-Path $DataRoot 'custom-targets.json') @{targets=@($existing)}
    } finally {
        if (Test-Path -LiteralPath $resultPath) {
            Remove-Item -LiteralPath $resultPath -Force -ErrorAction SilentlyContinue
        }
    }
}

function Get-ListedDevices {
    param($Scan)
    $devices = @()
    foreach ($device in @(Get-ObjectProperty $Scan 'devices')) {
        if ($null -eq $device) { continue }
        $ip = [string](Get-ObjectProperty $device 'ip')
        if (-not [string]::IsNullOrWhiteSpace($ip)) { $devices += $device }
    }
    return @($devices | Sort-Object { ConvertTo-IpSortKey ([string](Get-ObjectProperty $_ 'ip')) })
}

function ConvertTo-IpSortKey {
    param([string]$Ip)
    $parts = $Ip.Split('.')
    if ($parts.Count -ne 4) { return [int64]0 }
    $value = [int64]0
    foreach ($part in $parts) {
        $octet = 0
        if (-not [int]::TryParse($part, [ref]$octet) -or $octet -lt 0 -or $octet -gt 255) {
            return [int64]0
        }
        $value = ($value * 256) + $octet
    }
    return $value
}

function Limit-PanelText {
    param([string]$Text)
    $text = [string]$Text
    $encoding = [Text.Encoding]::UTF8
    if ($encoding.GetByteCount($text) -le 900) { return $text }
    $bytes = $encoding.GetBytes($text)
    $count = [Math]::Min(900, $bytes.Length)
    while ($count -gt 0 -and ($bytes[$count - 1] -band 0xC0) -eq 0x80) { $count-- }
    if ($count -le 0) { return '' }
    return $encoding.GetString($bytes, 0, $count)
}

function ConvertTo-JsonString {
    param([string]$Text)
    $builder = New-Object Text.StringBuilder
    foreach ($char in ([string]$Text).ToCharArray()) {
        $code = [int]$char
        if ($char -eq '"') { [void]$builder.Append('\"') }
        elseif ($char -eq '\') { [void]$builder.Append('\\') }
        elseif ($char -eq "`b") { [void]$builder.Append('\b') }
        elseif ($char -eq "`f") { [void]$builder.Append('\f') }
        elseif ($char -eq "`n") { [void]$builder.Append('\n') }
        elseif ($char -eq "`r") { [void]$builder.Append('\r') }
        elseif ($char -eq "`t") { [void]$builder.Append('\t') }
        elseif ($code -lt 32) { [void]$builder.Append(('\u{0:x4}' -f $code)) }
        else { [void]$builder.Append($char) }
    }
    return $builder.ToString()
}

function Get-AddressPrefix {
    param([string]$Address, [string]$Mask)
    $prefix = ConvertTo-PrefixLength $Mask
    if ($prefix -gt 0 -and $prefix -le 32) { return $prefix }
    # A missing mask still has to produce a row. /24 stays inside the scan ceiling.
    if ($Address -match '^169\.254\.') { return 16 }
    return 24
}

function ConvertTo-PrefixLength {
    param([string]$Mask)
    $text = ([string]$Mask).Trim()
    if ($text -match '^\d{1,2}$') {
        $numeric = 0
        if ([int]::TryParse($text, [ref]$numeric) -and $numeric -ge 1 -and $numeric -le 32) {
            return $numeric
        }
    }
    $parts = $text.Split('.')
    if ($parts.Count -ne 4) { return 0 }
    $prefix = 0
    foreach ($part in $parts) {
        $octet = 0
        if (-not [int]::TryParse($part, [ref]$octet) -or $octet -lt 0 -or $octet -gt 255) { return 0 }
        for ($bit = 7; $bit -ge 0; $bit--) {
            if (($octet -band (1 -shl $bit)) -ne 0) { $prefix++ }
            else { return $prefix }
        }
    }
    return $prefix
}

function ConvertTo-Ipv4Network {
    param([string]$Address, [int]$Prefix)
    $parts = ([string]$Address).Split('.')
    if ($parts.Count -ne 4) { return [string]$Address }
    $octets = New-Object int[] 4
    $remaining = $Prefix
    for ($index = 0; $index -lt 4; $index++) {
        $octet = 0
        if (-not [int]::TryParse($parts[$index], [ref]$octet) -or $octet -lt 0 -or $octet -gt 255) {
            return [string]$Address
        }
        $bits = $remaining
        if ($bits -gt 8) { $bits = 8 }
        if ($bits -lt 0) { $bits = 0 }
        $remaining -= $bits
        $maskByte = 0
        if ($bits -gt 0) { $maskByte = ((0xFF -shl (8 - $bits)) -band 0xFF) }
        $octets[$index] = $octet -band $maskByte
    }
    return ($octets -join '.')
}

function Format-LinkSpeed {
    param($Bits)
    $value = [int64]0
    try { $value = [int64]$Bits } catch { return '' }
    if ($value -le 0) { return '' }
    $culture = [Globalization.CultureInfo]::InvariantCulture
    if ($value -ge 1000000000L) {
        return (([double]$value / 1000000000).ToString('0.##', $culture) + ' Gbps')
    }
    return (([double]$value / 1000000).ToString('0.##', $culture) + ' Mbps')
}

function Select-FirstIpv4 {
    param($Values)
    foreach ($value in (Get-ListItems $Values)) {
        $text = [string]$value
        if ($text -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$') {
            return $text
        }
    }
    return ''
}

function Write-AdapterSnapshot {
    param([string]$Path, $Adapters)
    $builder = New-Object Text.StringBuilder
    [void]$builder.Append('{"adapters":[')
    $first = $true
    foreach ($adapter in (Get-ListItems $Adapters)) {
        if (-not $first) { [void]$builder.Append(',') }
        $first = $false
        $wireless = 'false'
        $wirelessValue = Get-ObjectProperty $adapter 'wireless'
        if ($wirelessValue -eq $true) { $wireless = 'true' }
        [void]$builder.Append('{')
        [void]$builder.Append('"subnet":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'subnet')) + '"')
        [void]$builder.Append(',"localIp":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'localIp')) + '"')
        [void]$builder.Append(',"gateway":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'gateway')) + '"')
        [void]$builder.Append(',"dns":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'dns')) + '"')
        [void]$builder.Append(',"adapter":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'adapter')) + '"')
        [void]$builder.Append(',"name":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'name')) + '"')
        [void]$builder.Append(',"interface":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'interface')) + '"')
        [void]$builder.Append(',"linkSpeed":"' + (ConvertTo-JsonString (Get-ObjectProperty $adapter 'linkSpeed')) + '"')
        [void]$builder.Append(',"wireless":' + $wireless + '}')
    }
    [void]$builder.Append(']}')
    $directory = Split-Path -Parent $Path
    if (-not [string]::IsNullOrWhiteSpace($directory) -and -not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $temporary = $Path + '.tmp'
    [IO.File]::WriteAllText($temporary, $builder.ToString(), (New-Object Text.UTF8Encoding $false))
    if (Test-Path -LiteralPath $Path) { Remove-Item -LiteralPath $Path -Force }
    [IO.File]::Move($temporary, $Path)
}

function New-AdapterRecord {
    param(
        [string]$Subnet, [string]$LocalIp, [string]$Gateway, [string]$Dns,
        [string]$Adapter, [string]$Name, [string]$InterfaceKind,
        [string]$LinkSpeed, [bool]$Wireless)
    return [pscustomobject]@{
        subnet = $Subnet
        localIp = $LocalIp
        gateway = $Gateway
        dns = $Dns
        adapter = $Adapter
        name = $Name
        interface = $InterfaceKind
        linkSpeed = $LinkSpeed
        wireless = $Wireless
    }
}

function Get-NetIpAdapters {
    # PrefixLength from the TCP/IP stack is the value Windows itself uses.
    # A zero IPv4 mask in the older interface API is not an empty network.
    $withGateway = New-ObjectList
    $withoutGateway = New-ObjectList
    $seen = @{}
    $routes = @{}
    try {
        foreach ($route in @(Get-NetRoute -AddressFamily IPv4 -DestinationPrefix '0.0.0.0/0' -ErrorAction Stop)) {
            $hop = [string](Get-ObjectProperty $route 'NextHop')
            if ($hop -eq '0.0.0.0') { $hop = '' }
            $index = [string](Get-ObjectProperty $route 'InterfaceIndex')
            if (-not [string]::IsNullOrWhiteSpace($index) -and -not $routes.ContainsKey($index)) {
                $routes[$index] = $hop
            }
        }
    } catch {}
    $adapters = @{}
    try {
        foreach ($adapter in @(Get-NetAdapter -ErrorAction Stop)) {
            $index = [string](Get-ObjectProperty $adapter 'ifIndex')
            if (-not [string]::IsNullOrWhiteSpace($index)) { $adapters[$index] = $adapter }
        }
    } catch {}
    $dnsByIndex = @{}
    try {
        foreach ($server in @(Get-DnsClientServerAddress -AddressFamily IPv4 -ErrorAction Stop)) {
            $index = [string](Get-ObjectProperty $server 'InterfaceIndex')
            if ([string]::IsNullOrWhiteSpace($index) -or $dnsByIndex.ContainsKey($index)) { continue }
            $dnsByIndex[$index] = Select-FirstIpv4 (Get-ObjectProperty $server 'ServerAddresses')
        }
    } catch {}
    foreach ($address in @(Get-NetIPAddress -AddressFamily IPv4 -ErrorAction Stop)) {
        $localIp = [string](Get-ObjectProperty $address 'IPAddress')
        if ($localIp -notmatch '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$' -or $localIp.StartsWith('127.')) { continue }
        $prefix = 0
        try { $prefix = [int](Get-ObjectProperty $address 'PrefixLength') } catch { $prefix = 0 }
        if ($prefix -le 0 -or $prefix -gt 32) { continue }
        $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
        $identity = $subnet + '|' + $localIp
        if ($seen.ContainsKey($identity)) { continue }
        $seen[$identity] = $true
        $index = [string](Get-ObjectProperty $address 'InterfaceIndex')
        $alias = [string](Get-ObjectProperty $address 'InterfaceAlias')
        $adapter = $null
        if ($adapters.ContainsKey($index)) { $adapter = $adapters[$index] }
        $medium = [string](Get-ObjectProperty $adapter 'NdisPhysicalMedium')
        $media = [string](Get-ObjectProperty $adapter 'PhysicalMediaType')
        $kind = 'Ethernet'
        $wireless = $false
        if ($medium -match 'Wireless|802' -or $media -match 'Wireless|802' -or $alias -match 'Wi-Fi|Wireless') {
            $kind = 'Wi-Fi'
            $wireless = $true
        }
        $gateway = if ($routes.ContainsKey($index)) { [string]$routes[$index] } else { '' }
        $dns = if ($dnsByIndex.ContainsKey($index)) { [string]$dnsByIndex[$index] } else { '' }
        $item = New-AdapterRecord $subnet $localIp $gateway $dns `
            ([string](Get-ObjectProperty $adapter 'InterfaceDescription')) $alias `
            $kind ([string](Get-ObjectProperty $adapter 'LinkSpeed')) $wireless
        if ([string]::IsNullOrWhiteSpace($gateway)) { $withoutGateway.Add($item) }
        else { $withGateway.Add($item) }
    }
    foreach ($item in (Get-ListItems $withoutGateway)) { [void]$withGateway.Add($item) }
    return ,$withGateway
}

function Get-CimAdapters {
    # The host skips an address when Windows reports a zero IPv4 mask.
    # IPEnabled configurations still carry the address and the dotted subnet.
    $withGateway = New-ObjectList
    $withoutGateway = New-ObjectList
    $byIndex = @{}
    try {
        foreach ($adapter in @(Get-CimInstance -ClassName Win32_NetworkAdapter -ErrorAction Stop)) {
            $byIndex[[string]$adapter.Index] = $adapter
        }
    } catch {}
    $configs = @()
    try {
        $configs = @(Get-CimInstance -ClassName Win32_NetworkAdapterConfiguration -Filter 'IPEnabled=True' -ErrorAction Stop)
    } catch {
        try {
            $configs = @(Get-CimInstance -ClassName Win32_NetworkAdapterConfiguration -ErrorAction Stop |
                Where-Object { $_.IPEnabled -eq $true })
        } catch { return ,(New-ObjectList) }
    }
    $seen = @{}
    foreach ($config in $configs) {
        $adapter = $null
        $adapterIndex = [string]$config.Index
        if ($byIndex.ContainsKey($adapterIndex)) { $adapter = $byIndex[$adapterIndex] }
        $addresses = @($config.IPAddress)
        $masks = @($config.IPSubnet)
        $count = [Math]::Min($addresses.Count, $masks.Count)
        for ($addressIndex = 0; $addressIndex -lt $count; $addressIndex++) {
            $localIp = [string]$addresses[$addressIndex]
            if ($localIp -notmatch '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$' -or $localIp.StartsWith('127.')) { continue }
            $prefix = ConvertTo-PrefixLength ([string]$masks[$addressIndex])
            if ($prefix -le 0 -or $prefix -gt 32) { continue }
            $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
            $identity = $subnet + '|' + $localIp
            if ($seen.ContainsKey($identity)) { continue }
            $seen[$identity] = $true
            $gateway = Select-FirstIpv4 $config.DefaultIPGateway
            $dns = Select-FirstIpv4 $config.DNSServerSearchOrder
            $description = ''
            $connection = ''
            $speed = ''
            $kind = 'Ethernet'
            $wireless = $false
            if ($null -ne $adapter) {
                $description = [string]$adapter.Description
                $connection = [string]$adapter.NetConnectionID
                $speed = Format-LinkSpeed $adapter.Speed
                $type = [string]$adapter.AdapterType
                if ($type -match '802\.11|Wireless|Wi-Fi' -or $connection -match 'Wi-Fi|Wireless') {
                    $kind = 'Wi-Fi'
                    $wireless = $true
                }
            }
            $item = [pscustomobject]@{
                subnet = $subnet
                localIp = $localIp
                gateway = $gateway
                dns = $dns
                adapter = $description
                name = $connection
                interface = $kind
                linkSpeed = $speed
                wireless = $wireless
            }
            if ([string]::IsNullOrWhiteSpace($gateway)) { $withoutGateway.Add($item) }
            else { $withGateway.Add($item) }
        }
    }
    foreach ($item in (Get-ListItems $withoutGateway)) { [void]$withGateway.Add($item) }
    return ,$withGateway
}

function Get-DotNetAdapters {
    $withGateway = New-ObjectList
    $withoutGateway = New-ObjectList
    $seen = @{}
    $interfaces = $null
    try {
        $interfaces = [Net.NetworkInformation.NetworkInterface]::GetAllNetworkInterfaces()
    } catch { return ,(New-ObjectList) }
    foreach ($iface in @($interfaces)) {
        try {
            $status = [string]$iface.OperationalStatus
            if ($status -ne 'Up' -and $status -ne 'Unknown') { continue }
            $typeName = [string]$iface.NetworkInterfaceType
            if ($typeName -eq 'Loopback' -or $typeName -eq 'Tunnel') { continue }
            $props = $iface.GetIPProperties()
            $gateway = ''
            foreach ($gate in @($props.GatewayAddresses)) {
                try {
                    $candidate = [string]$gate.Address
                    if ($candidate -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$' -and $candidate -ne '0.0.0.0') {
                        $gateway = $candidate
                        break
                    }
                } catch {}
            }
            $dns = ''
            foreach ($server in @($props.DnsAddresses)) {
                $candidate = [string]$server
                if ($candidate -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$') {
                    $dns = $candidate
                    break
                }
            }
            $kind = 'Ethernet'
            $wireless = $false
            if ($typeName -eq 'Wireless80211') { $kind = 'Wi-Fi'; $wireless = $true }
            $speed = ''
            try { $speed = Format-LinkSpeed $iface.Speed } catch {}
            foreach ($unicast in @($props.UnicastAddresses)) {
                if ([string]$unicast.Address.AddressFamily -ne 'InterNetwork') { continue }
                $localIp = [string]$unicast.Address
                if ($localIp.StartsWith('127.')) { continue }
                $prefix = 0
                try {
                    $mask = $unicast.IPv4Mask
                    if ($null -ne $mask) { $prefix = ConvertTo-PrefixLength ([string]$mask) }
                } catch {}
                if ($prefix -le 0) {
                    try {
                        $prefixValue = [int]$unicast.PrefixLength
                        if ($prefixValue -gt 0 -and $prefixValue -le 32) { $prefix = $prefixValue }
                    } catch {}
                }
                if ($prefix -le 0 -or $prefix -gt 32) { continue }
                $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
                $identity = $subnet + '|' + $localIp
                if ($seen.ContainsKey($identity)) { continue }
                $seen[$identity] = $true
                $item = New-AdapterRecord $subnet $localIp $gateway $dns `
                    ([string]$iface.Description) ([string]$iface.Name) $kind $speed $wireless
                if ([string]::IsNullOrWhiteSpace($gateway)) { $withoutGateway.Add($item) }
                else { $withGateway.Add($item) }
            }
        } catch {}
    }
    foreach ($item in (Get-ListItems $withoutGateway)) { [void]$withGateway.Add($item) }
    return ,$withGateway
}

function Get-AddressTableNative {
    try {
        if ($null -ne $script:AddressTableNative) { return $script:AddressTableNative }
    } catch {}
    # ref int, not ref uint: Windows PowerShell cannot bind a uint reference and
    # reports it as "Argument types do not match". A new type name avoids an
    # older definition already loaded in this process.
    $script:AddressTableNative = Get-NativeType 'OpenSamandarinNetwork.AdapterAddressTable' @'
[DllImport("iphlpapi.dll", SetLastError = true)]
public static extern int GetAdaptersAddresses(uint family, uint flags, IntPtr reserved, IntPtr addresses, ref int size);
'@
    return $script:AddressTableNative
}

function Read-SocketIpv4 {
    param([IntPtr]$SocketAddress)
    if ($SocketAddress -eq [IntPtr]::Zero) { return '' }
    $sock = [Runtime.InteropServices.Marshal]::ReadIntPtr($SocketAddress)
    if ($sock -eq [IntPtr]::Zero) { return '' }
    if ([Runtime.InteropServices.Marshal]::ReadInt16($sock) -ne 2) { return '' }
    $bytes = New-Object byte[] 4
    [Runtime.InteropServices.Marshal]::Copy([IntPtr]::Add($sock, 4), $bytes, 0, 4)
    if ($bytes[0] -eq 0 -and $bytes[1] -eq 0 -and $bytes[2] -eq 0 -and $bytes[3] -eq 0) { return '' }
    return ('{0}.{1}.{2}.{3}' -f $bytes[0], $bytes[1], $bytes[2], $bytes[3])
}

function Read-FirstListedIpv4 {
    param([IntPtr]$Node)
    for ($hop = 0; $Node -ne [IntPtr]::Zero -and $hop -lt 16; $hop++) {
        $next = [Runtime.InteropServices.Marshal]::ReadIntPtr($Node, 8)
        try {
            $address = Read-SocketIpv4 ([IntPtr]::Add($Node, (8 + [IntPtr]::Size)))
            if (-not [string]::IsNullOrWhiteSpace($address)) { return $address }
        } catch {}
        $Node = $next
    }
    return ''
}

function Add-AddressTableAdapter {
    param(
        [IntPtr]$Adapter,
        $Seen,
        $WithGateway,
        $WithoutGateway)
    $length = [Runtime.InteropServices.Marshal]::ReadInt32($Adapter)
    $pointer = [IntPtr]::Size
    $ifTypeOffset = $(if ($pointer -eq 8) { 100 } else { 64 })
    if ($length -lt ($ifTypeOffset + 4)) { return }
    $ifType = [Runtime.InteropServices.Marshal]::ReadInt32($Adapter, $ifTypeOffset)
    # Software loopback and tunnels are not local networks.
    if ($ifType -eq 24 -or $ifType -eq 131) { return }
    $description = ''
    $friendly = ''
    $descriptionOffset = $(if ($pointer -eq 8) { 64 } else { 36 })
    $friendlyOffset = $(if ($pointer -eq 8) { 72 } else { 40 })
    if ($length -gt $descriptionOffset) {
        $text = [Runtime.InteropServices.Marshal]::ReadIntPtr($Adapter, $descriptionOffset)
        if ($text -ne [IntPtr]::Zero) { $description = [string][Runtime.InteropServices.Marshal]::PtrToStringUni($text) }
    }
    if ($length -gt $friendlyOffset) {
        $text = [Runtime.InteropServices.Marshal]::ReadIntPtr($Adapter, $friendlyOffset)
        if ($text -ne [IntPtr]::Zero) { $friendly = [string][Runtime.InteropServices.Marshal]::PtrToStringUni($text) }
    }
    $speed = [int64]0
    $speedOffset = $(if ($pointer -eq 8) { 184 } else { 144 })
    if ($length -ge ($speedOffset + 8)) {
        $speed = [Runtime.InteropServices.Marshal]::ReadInt64($Adapter, $speedOffset)
    }
    $gateway = ''
    $gatewayOffset = $(if ($pointer -eq 8) { 208 } else { 164 })
    if ($length -gt $gatewayOffset) {
        $gateway = Read-FirstListedIpv4 ([Runtime.InteropServices.Marshal]::ReadIntPtr($Adapter, $gatewayOffset))
    }
    $dns = ''
    $dnsOffset = $(if ($pointer -eq 8) { 48 } else { 28 })
    if ($length -gt $dnsOffset) {
        $dns = Read-FirstListedIpv4 ([Runtime.InteropServices.Marshal]::ReadIntPtr($Adapter, $dnsOffset))
    }
    $unicastOffset = $(if ($pointer -eq 8) { 24 } else { 16 })
    if ($length -le $unicastOffset) { return }
    $unicast = [Runtime.InteropServices.Marshal]::ReadIntPtr($Adapter, $unicastOffset)
    $wireless = ($ifType -eq 71)
    $kind = $(if ($wireless) { 'Wi-Fi' } elseif ($ifType -eq 6) { 'Ethernet' } else { 'Adapter' })
    for ($hop = 0; $unicast -ne [IntPtr]::Zero -and $hop -lt 32; $hop++) {
        $next = [Runtime.InteropServices.Marshal]::ReadIntPtr($unicast, 8)
        try {
            $localIp = Read-SocketIpv4 ([IntPtr]::Add($unicast, (8 + $pointer)))
            if (-not [string]::IsNullOrWhiteSpace($localIp) -and -not $localIp.StartsWith('127.')) {
                $entryLength = [Runtime.InteropServices.Marshal]::ReadInt32($unicast)
                $prefixOffset = 8 + $pointer + $(if ($pointer -eq 8) { 16 } else { 8 }) + 24
                $prefix = 0
                if ($entryLength -gt $prefixOffset) {
                    $prefix = [int][Runtime.InteropServices.Marshal]::ReadByte($unicast, $prefixOffset)
                }
                if ($prefix -gt 0 -and $prefix -le 32) {
                    $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
                    $identity = $subnet + '|' + $localIp
                    if (-not $Seen.ContainsKey($identity)) {
                        $Seen[$identity] = $true
                        $item = New-AdapterRecord $subnet $localIp $gateway $dns `
                            $description $friendly $kind (Format-LinkSpeed $speed) $wireless
                        if ([string]::IsNullOrWhiteSpace($gateway)) { $WithoutGateway.Add($item) }
                        else { $WithGateway.Add($item) }
                    }
                }
            }
        } catch {}
        $unicast = $next
    }
}

function Get-AddressTableAdapters {
    # OnLinkPrefixLength is the prefix Windows stores beside the address.
    # UnicastIPAddressInformation.IPv4Mask is often 0.0.0.0 and hides every card.
    $withGateway = New-ObjectList
    $withoutGateway = New-ObjectList
    $seen = @{}
    $native = $null
    try { $native = Get-AddressTableNative } catch { return ,$withGateway }
    $flags = [uint32](0x0010 -bor 0x0080 -bor 0x0002 -bor 0x0004)
    $size = [int]16384
    $buffer = [IntPtr]::Zero
    $cursor = [IntPtr]::Zero
    try {
        for ($attempt = 0; $attempt -lt 3 -and $cursor -eq [IntPtr]::Zero; $attempt++) {
            if ($buffer -ne [IntPtr]::Zero) {
                [Runtime.InteropServices.Marshal]::FreeHGlobal($buffer)
                $buffer = [IntPtr]::Zero
            }
            $buffer = [Runtime.InteropServices.Marshal]::AllocHGlobal([int]$size)
            $written = [int]$size
            $queryStatus = [int]$native::GetAdaptersAddresses([uint32]2, $flags, [IntPtr]::Zero, $buffer, [ref]$written)
            if ($queryStatus -eq 111 -and $written -gt $size) { $size = $written }
            elseif ($queryStatus -eq 0) { $cursor = $buffer }
        }
        for ($hop = 0; $cursor -ne [IntPtr]::Zero -and $hop -lt 128; $hop++) {
            $next = [Runtime.InteropServices.Marshal]::ReadIntPtr($cursor, 8)
            try { Add-AddressTableAdapter $cursor $seen $withGateway $withoutGateway } catch {}
            $cursor = $next
        }
    } catch {
    } finally {
        if ($buffer -ne [IntPtr]::Zero) {
            [Runtime.InteropServices.Marshal]::FreeHGlobal($buffer)
        }
    }
    foreach ($item in (Get-ListItems $withoutGateway)) { [void]$withGateway.Add($item) }
    return ,$withGateway
}

function Get-IpTableNative {
    try {
        if ($null -ne $script:IpTableNative) { return $script:IpTableNative }
    } catch {}
    $script:IpTableNative = Get-NativeType 'OpenSamandarinNetwork.IpAddressTable' @'
[DllImport("iphlpapi.dll", SetLastError = true)]
public static extern int GetIpAddrTable(IntPtr table, ref int size, bool order);
'@
    return $script:IpTableNative
}

function Format-TableIpv4 {
    param([IntPtr]$Buffer, [int]$Offset)
    $bytes = New-Object byte[] 4
    [Runtime.InteropServices.Marshal]::Copy([IntPtr]::Add($Buffer, $Offset), $bytes, 0, 4)
    return ('{0}.{1}.{2}.{3}' -f $bytes[0], $bytes[1], $bytes[2], $bytes[3])
}

function Get-InterfaceByIndex {
    $map = @{}
    try {
        foreach ($iface in @([Net.NetworkInformation.NetworkInterface]::GetAllNetworkInterfaces())) {
            try {
                $ipv4 = $iface.GetIPProperties().GetIPv4Properties()
                if ($null -ne $ipv4) { $map[[string][int]$ipv4.Index] = $iface }
            } catch {}
        }
    } catch {}
    return $map
}

function Get-IpAddressTableAdapters {
    # MIB_IPADDRROW is 24 bytes. dwAddr and dwMask are network-order, so the first
    # memory byte is the first octet. wType at offset 22 has the deleted flag 0x40.
    # This is the mask Windows routes with. UnicastIPAddressInformation.IPv4Mask is
    # often 0.0.0.0 and is what made every card disappear.
    $withGateway = New-ObjectList
    $withoutGateway = New-ObjectList
    $seen = @{}
    $native = Get-IpTableNative
    $size = [int]15000
    $buffer = [IntPtr]::Zero
    $status = -1
    $interfaces = Get-InterfaceByIndex
    try {
        for ($attempt = 0; $attempt -lt 3 -and $status -ne 0; $attempt++) {
            if ($buffer -ne [IntPtr]::Zero) {
                [Runtime.InteropServices.Marshal]::FreeHGlobal($buffer)
                $buffer = [IntPtr]::Zero
            }
            if ($size -le 4 -or $size -gt 65536) { throw 'GetIpAddrTable returned an unexpected size' }
            $buffer = [Runtime.InteropServices.Marshal]::AllocHGlobal($size)
            $status = [int]$native::GetIpAddrTable($buffer, [ref]$size, $false)
            if ($status -ne 0 -and $status -ne 122) { throw "GetIpAddrTable returned $status" }
        }
        if ($status -ne 0) { throw "GetIpAddrTable returned $status" }
        $count = [Runtime.InteropServices.Marshal]::ReadInt32($buffer)
        $capacity = [int](($size - 4) / 24)
        if ($count -gt $capacity) { $count = $capacity }
        if ($count -lt 0) { $count = 0 }
        for ($index = 0; $index -lt $count -and $index -lt 256; $index++) {
            $offset = 4 + ($index * 24)
            $flags = [int][Runtime.InteropServices.Marshal]::ReadInt16($buffer, ($offset + 22))
            if ($flags -lt 0) { $flags += 65536 }
            $localIp = Format-TableIpv4 $buffer $offset
            $mask = Format-TableIpv4 $buffer ($offset + 8)
            $prefix = ConvertTo-PrefixLength $mask
            $usable = (($flags -band 0x40) -eq 0) -and ($localIp -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$') -and
                (-not $localIp.StartsWith('127.')) -and ($localIp -ne '0.0.0.0') -and
                ($prefix -gt 0) -and ($prefix -le 32)
            if ($usable) {
                $interfaceIndex = [string][Runtime.InteropServices.Marshal]::ReadInt32($buffer, ($offset + 4))
                $iface = $null
                if ($interfaces.ContainsKey($interfaceIndex)) { $iface = $interfaces[$interfaceIndex] }
                $gateway = ''
                $dns = ''
                $description = ''
                $connection = ''
                $speed = ''
                $kind = 'Ethernet'
                $wireless = $false
                if ($null -ne $iface) {
                    $description = [string]$iface.Description
                    $connection = [string]$iface.Name
                    try { $speed = Format-LinkSpeed $iface.Speed } catch {}
                    $typeName = [string]$iface.NetworkInterfaceType
                    if ($typeName -eq 'Wireless80211' -or $connection -match 'Wi-Fi|Wireless|WLAN') {
                        $kind = 'Wi-Fi'
                        $wireless = $true
                    }
                    try {
                        foreach ($gate in @($iface.GetIPProperties().GatewayAddresses)) {
                            $candidate = [string]$gate.Address
                            if ($candidate -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$' -and $candidate -ne '0.0.0.0') {
                                $gateway = $candidate
                                break
                            }
                        }
                    } catch {}
                    try {
                        foreach ($server in @($iface.GetIPProperties().DnsAddresses)) {
                            $candidate = [string]$server
                            if ($candidate -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$') {
                                $dns = $candidate
                                break
                            }
                        }
                    } catch {}
                }
                $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
                $identity = $subnet + '|' + $localIp
                if (-not $seen.ContainsKey($identity)) {
                    $seen[$identity] = $true
                    $item = New-AdapterRecord $subnet $localIp $gateway $dns `
                        $description $connection $kind $speed $wireless
                    if ([string]::IsNullOrWhiteSpace($gateway)) { $withoutGateway.Add($item) }
                    else { $withGateway.Add($item) }
                }
            }
        }
    } finally {
        if ($buffer -ne [IntPtr]::Zero) {
            [Runtime.InteropServices.Marshal]::FreeHGlobal($buffer)
        }
    }
    foreach ($item in (Get-ListItems $withoutGateway)) { [void]$withGateway.Add($item) }
    return ,$withGateway
}

function Get-RegistryEntries {
    param($Value)
    $list = New-Object System.Collections.Generic.List[string]
    if ($null -ne $Value) {
        foreach ($item in (Get-ListItems $Value)) {
            if ($null -eq $item) { continue }
            $text = ([string]$item).Trim()
            if (-not [string]::IsNullOrWhiteSpace($text)) { $list.Add($text) }
        }
    }
    return ,$list
}

function Get-RegistryPropertyValue {
    param($Item, [string]$Name)
    if ($null -eq $Item) { return $null }
    $property = $Item.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function Add-RegistryAddressPairs {
    param($Found, $Seen, $Addresses, $Masks, [string]$Gateway, [string]$Dns, [string]$Name)
    for ($index = 0; $index -lt $Addresses.Count; $index++) {
        $localIp = [string]$Addresses[$index]
        if ([string]::IsNullOrWhiteSpace($localIp)) { continue }
        $accepted = ($localIp -match '^(?:[0-9]{1,3}\.){3}[0-9]{1,3}$') -and
            (-not $localIp.StartsWith('127.')) -and ($localIp -ne '0.0.0.0')
        if (-not $accepted) { continue }
        $mask = ''
        if ($index -lt $Masks.Count) { $mask = [string]$Masks[$index] }
        $prefix = Get-AddressPrefix $localIp $mask
        if ($prefix -le 0 -or $prefix -gt 32) { continue }
        $subnet = (ConvertTo-Ipv4Network $localIp $prefix) + '/' + [string]$prefix
        $identity = $subnet + '|' + $localIp
        if ($Seen.ContainsKey($identity)) { continue }
        $Seen[$identity] = $true
        $wireless = $Name -match 'Wi-Fi|Wireless|WLAN'
        $kind = if ($wireless) { 'Wi-Fi' } else { 'Ethernet' }
        $Found.Add((New-AdapterRecord $subnet $localIp $Gateway $Dns '' $Name $kind '' $wireless))
    }
}

function Get-RegistryAdapters {
    # HKLM TCP/IP interface keys keep the address and subnet even when the .NET mask is empty.
    $found = New-ObjectList
    $seen = @{}
    $names = @{}
    $networkClass = 'HKLM:\SYSTEM\CurrentControlSet\Control\Network\{4D36E972-E325-11CE-BFC1-08002BE10318}'
    if (Test-Path -LiteralPath $networkClass) {
        foreach ($key in (Get-ListItems (Get-ChildItem -LiteralPath $networkClass -ErrorAction SilentlyContinue))) {
            if ($null -eq $key) { continue }
            try {
                $connectionKey = Join-Path $key.PSPath 'Connection'
                if (Test-Path -LiteralPath $connectionKey) {
                    $connection = Get-ItemProperty -LiteralPath $connectionKey -ErrorAction Stop
                    $name = [string](Get-RegistryPropertyValue $connection 'Name')
                    if (-not [string]::IsNullOrWhiteSpace($name)) { $names[$key.PSChildName] = $name }
                }
            } catch {}
        }
    }
    $root = 'HKLM:\SYSTEM\CurrentControlSet\Services\Tcpip\Parameters\Interfaces'
    if (-not (Test-Path -LiteralPath $root)) { return ,$found }
    foreach ($key in (Get-ListItems (Get-ChildItem -LiteralPath $root -ErrorAction SilentlyContinue))) {
        if ($null -eq $key) { continue }
        try {
            $properties = Get-ItemProperty -LiteralPath $key.PSPath -ErrorAction Stop
            $connection = ''
            if ($names.ContainsKey($key.PSChildName)) { $connection = [string]$names[$key.PSChildName] }
            $staticAddresses = Get-RegistryEntries (Get-RegistryPropertyValue $properties 'IPAddress')
            $staticMasks = Get-RegistryEntries (Get-RegistryPropertyValue $properties 'SubnetMask')
            $dhcpAddresses = Get-RegistryEntries (Get-RegistryPropertyValue $properties 'DhcpIPAddress')
            $dhcpMasks = Get-RegistryEntries (Get-RegistryPropertyValue $properties 'DhcpSubnetMask')
            $gateway = Select-FirstIpv4 (Get-RegistryEntries (Get-RegistryPropertyValue $properties 'DefaultGateway'))
            if ([string]::IsNullOrWhiteSpace($gateway)) {
                $gateway = Select-FirstIpv4 (Get-RegistryEntries (Get-RegistryPropertyValue $properties 'DhcpDefaultGateway'))
            }
            $dnsText = [string](Get-RegistryPropertyValue $properties 'NameServer')
            if ([string]::IsNullOrWhiteSpace($dnsText)) {
                $dnsText = [string](Get-RegistryPropertyValue $properties 'DhcpNameServer')
            }
            $dns = ''
            if (-not [string]::IsNullOrWhiteSpace($dnsText)) {
                $dns = Select-FirstIpv4 ($dnsText -split '[,\s;]+')
            }
            Add-RegistryAddressPairs $found $seen $staticAddresses $staticMasks $gateway $dns $connection
            Add-RegistryAddressPairs $found $seen $dhcpAddresses $dhcpMasks $gateway $dns $connection
        } catch {}
    }
    return ,$found
}

function Add-UniqueAdapters {
    param($Found, $Seen, $Adapters)
    foreach ($adapter in (Get-ListItems $Adapters)) {
        if ($null -eq $adapter) { continue }
        $subnet = [string](Get-ObjectProperty $adapter 'subnet')
        $local = [string](Get-ObjectProperty $adapter 'localIp')
        if ([string]::IsNullOrWhiteSpace($subnet)) { continue }
        $identity = $subnet + '|' + $local
        if ($Seen.ContainsKey($identity)) {
            foreach ($existing in (Get-ListItems $Found)) {
                if ([string](Get-ObjectProperty $existing 'subnet') -ne $subnet) { continue }
                if ([string](Get-ObjectProperty $existing 'localIp') -ne $local) { continue }
                foreach ($field in @('gateway', 'dns', 'adapter', 'name', 'interface', 'linkSpeed')) {
                    $current = [string](Get-ObjectProperty $existing $field)
                    $incoming = [string](Get-ObjectProperty $adapter $field)
                    if ([string]::IsNullOrWhiteSpace($current) -and
                        -not [string]::IsNullOrWhiteSpace($incoming)) {
                        $existing.$field = $incoming
                    }
                }
                break
            }
            continue
        }
        $Seen[$identity] = $true
        $Found.Add($adapter)
    }
}

function Get-LiveAdapters {
    # The panel thread must return. Address-table, interface, CIM, and NetTCPIP
    # queries can block forever on a down or virtual adapter, and the panel
    # then stays empty. The TCP/IP registry already has the address and mask.
    $merged = New-ObjectList
    $seen = @{}
    $script:ScannerDetectErrors = New-Object System.Collections.Generic.List[string]
    try {
        Add-UniqueAdapters $merged $seen (Get-RegistryAdapters)
    } catch {
        $message = [string]$_.Exception.Message
        if ([string]::IsNullOrWhiteSpace($message)) { $message = [string]$_ }
        [void]$script:ScannerDetectErrors.Add('registry: ' + $message)
    }
    if ($merged.Count -eq 0 -and $script:ScannerDetectErrors.Count -eq 0) {
        [void]$script:ScannerDetectErrors.Add('The TCP/IP registry has no local IPv4 address.')
    }
    return ,$merged.ToArray()
}

function Get-Adapters {
    param([string]$DataRoot)
    $path = Join-Path $DataRoot 'networks.json'
    $found = New-ObjectList
    $seen = @{}
    try { Add-UniqueAdapters $found $seen (Get-LiveAdapters) } catch {}
    $network = Read-JsonFile $path
    Add-UniqueAdapters $found $seen (Get-ObjectProperty $network 'adapters')
    if ($found.Count -eq 0) {
        $subnet = [string](Get-ObjectProperty $network 'subnet')
        if (-not [string]::IsNullOrWhiteSpace($subnet)) { $found.Add($network) }
    } else {
        try { Write-AdapterSnapshot $path $found } catch {}
    }
    return ,$found.ToArray()
}

function Get-AdapterStorageKey {
    param($Adapter, $Adapters)
    $wantedSubnet = [string](Get-ObjectProperty $Adapter 'subnet')
    $wantedLocal = [string](Get-ObjectProperty $Adapter 'localIp')
    $used = New-Object 'System.Collections.Generic.HashSet[string]'
    foreach ($candidate in (Get-ListItems $Adapters)) {
        $subnet = [string](Get-ObjectProperty $candidate 'subnet')
        $base = Get-TargetKey $subnet
        if ([string]::IsNullOrWhiteSpace($base)) { continue }
        $key = $base
        if (-not $used.Add($key)) {
            $local = Get-TargetKey ([string](Get-ObjectProperty $candidate 'localIp'))
            $key = if ([string]::IsNullOrWhiteSpace($local)) { $base + 'x' } else { $base + '~' + $local }
            [void]$used.Add($key)
        }
        if ($subnet -eq $wantedSubnet -and
            [string](Get-ObjectProperty $candidate 'localIp') -eq $wantedLocal) {
            return $key
        }
    }
    return (Get-TargetKey $wantedSubnet)
}

function Get-PreviousAddresses {
    param([string]$DataRoot, [string]$Target)
    $map = @{}
    $key = Get-TargetKey $Target
    if ([string]::IsNullOrWhiteSpace($key)) { return $map }
    $directory = Join-Path (Join-Path $DataRoot 'history') $key
    if (-not (Test-Path -LiteralPath $directory -PathType Container)) { return $map }
    $file = @(Get-ChildItem -LiteralPath $directory -Filter '*.json' -File -ErrorAction SilentlyContinue |
        Sort-Object LastWriteTimeUtc) | Select-Object -Last 1
    if ($null -eq $file) { return $map }
    $scan = Read-JsonFile $file.FullName
    foreach ($device in @(Get-ObjectProperty $scan 'devices')) {
        $ip = [string](Get-ObjectProperty $device 'ip')
        if (-not [string]::IsNullOrWhiteSpace($ip)) { $map[$ip] = $true }
    }
    return $map
}

function Get-WatchedHosts {
    param([string]$DataRoot)
    $map = @{}
    $document = Read-JsonFile (Join-Path $DataRoot 'keepalive.json')
    foreach ($entry in @(Get-ObjectProperty $document 'hosts')) {
        $ip = [string](Get-ObjectProperty $entry 'ip')
        if (-not [string]::IsNullOrWhiteSpace($ip)) {
            $map[$ip] = [bool](Get-ObjectProperty $entry 'online')
        }
    }
    return $map
}

function Get-KillerScanCandidates {
    param([string]$DataRoot)
    $candidates = New-Object System.Collections.Generic.List[string]
    $candidates.Add((Join-Path $PSScriptRoot 'lib\KillerScan.exe'))
    if (-not [string]::IsNullOrWhiteSpace($DataRoot)) {
        $candidates.Add((Join-Path $DataRoot 'KillerScan.exe'))
    }
    if (-not [string]::IsNullOrWhiteSpace([string]$env:LOCALAPPDATA)) {
        $candidates.Add((Join-Path $env:LOCALAPPDATA 'Programs\KillerScan\KillerScan.exe'))
    }
    if (-not [string]::IsNullOrWhiteSpace([string]$env:ProgramFiles)) {
        $candidates.Add((Join-Path $env:ProgramFiles 'KillerScan\KillerScan.exe'))
    }
    $programFiles32 = [string]${env:ProgramFiles(x86)}
    if (-not [string]::IsNullOrWhiteSpace($programFiles32)) {
        $candidates.Add((Join-Path $programFiles32 'KillerScan\KillerScan.exe'))
    }
    foreach ($root in @(
        'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\App Paths\KillerScan.exe',
        'HKCU:\SOFTWARE\Microsoft\Windows\CurrentVersion\App Paths\KillerScan.exe'
    )) {
        try {
            $item = Get-ItemProperty -LiteralPath $root -ErrorAction Stop
            $registered = [string](Get-RegistryPropertyValue $item '(default)')
            if (-not [string]::IsNullOrWhiteSpace($registered)) { $candidates.Add($registered) }
        } catch {}
    }
    try {
        $command = Get-Command -Name 'KillerScan.exe' -CommandType Application -ErrorAction Stop
        if ($null -ne $command -and -not [string]::IsNullOrWhiteSpace([string]$command.Source)) {
            $candidates.Add([string]$command.Source)
        }
    } catch {}
    return ,$candidates
}

function Find-KillerScanExecutable {
    param([string]$DataRoot)
    foreach ($candidate in @(Get-KillerScanCandidates $DataRoot)) {
        if ([string]::IsNullOrWhiteSpace($candidate)) { continue }
        try {
            if ([IO.File]::Exists($candidate)) { return [IO.Path]::GetFullPath($candidate) }
        } catch {}
    }
    return ''
}

function Save-KillerScanExecutable {
    param([string]$DataRoot)
    if ([string]::IsNullOrWhiteSpace($DataRoot)) { throw 'The scanner data directory is missing.' }
    if (-not (Test-Path -LiteralPath $DataRoot)) {
        New-Item -ItemType Directory -Path $DataRoot -Force | Out-Null
    }
    $destination = Join-Path $DataRoot 'KillerScan.exe'
    $temporary = $destination + '.download'
    $client = New-Object System.Net.WebClient
    try {
        # Official portable window for the same 1.9.9 release as KillerScan.Engine.
        $client.DownloadFile(
            'https://github.com/SteveTheKiller/KillerScan/releases/download/v1.9.9/KillerScan.exe',
            $temporary)
        $length = (Get-Item -LiteralPath $temporary).Length
        if ($length -lt 1000000) { throw 'The downloaded KillerScan.exe is incomplete.' }
        $stream = [IO.File]::Open($temporary, 'Open', 'Read', 'Read')
        try {
            $magic = New-Object byte[] 2
            $read = $stream.Read($magic, 0, 2)
            if ($read -ne 2 -or $magic[0] -ne 0x4D -or $magic[1] -ne 0x5A) {
                throw 'The downloaded file is not a Windows executable.'
            }
        } finally { $stream.Dispose() }
    } catch {
        if (Test-Path -LiteralPath $temporary) {
            Remove-Item -LiteralPath $temporary -Force -ErrorAction SilentlyContinue
        }
        throw
    } finally { $client.Dispose() }
    if (Test-Path -LiteralPath $destination) { Remove-Item -LiteralPath $destination -Force }
    [IO.File]::Move($temporary, $destination)
    return [IO.Path]::GetFullPath($destination)
}

function Get-KillerScanSubject {
    param([string]$DataRoot, [string]$Target, [string]$Ip)
    if ($Ip -match '^(?:\d{1,3}\.){3}\d{1,3}$' -and -not $Ip.StartsWith('127.')) { return $Ip }
    if (-not [string]::IsNullOrWhiteSpace($Target)) { return $Target }
    # ScanTargets.Parse accepts several CIDRs or hosts separated by commas.
    $subjects = New-Object System.Collections.Generic.List[string]
    foreach ($adapter in (Get-ListItems (Get-Adapters $DataRoot))) {
        $subnet = [string](Get-ObjectProperty $adapter 'subnet')
        if (-not [string]::IsNullOrWhiteSpace($subnet) -and -not $subjects.Contains($subnet)) {
            $subjects.Add($subnet)
        }
        if ($subjects.Count -ge 32) { break }
    }
    if ($subjects.Count -gt 0) { return ($subjects -join ',') }
    foreach ($custom in @(Get-CustomTargets $DataRoot)) {
        if (-not [string]::IsNullOrWhiteSpace($custom) -and -not $subjects.Contains($custom)) {
            $subjects.Add($custom)
        }
        if ($subjects.Count -ge 32) { break }
    }
    if ($subjects.Count -eq 0) { return '' }
    return ($subjects -join ',')
}

function Open-NetworkReport {
    param([string]$DataRoot, [string]$Target, [string]$Ip, $Strings)
    # No selected subnet still opens the window. KillerScan fills the subnet box
    # from LocalNetwork.Detect. /uiscan is only for a real target: it opens the
    # window and starts the scan. The command has to be the first argument.
    $subject = Get-KillerScanSubject $DataRoot $Target $Ip
    $executable = Find-KillerScanExecutable $DataRoot
    if ([string]::IsNullOrWhiteSpace($executable)) {
        $shown = if ([string]::IsNullOrWhiteSpace($subject)) { 'KillerScan' } else { $subject }
        $answer = [int]$Salamander.ui.MessageBox(
            ([string]::Format([string]$Strings.strings.viewerPrompt, $shown)),
            [string]$Strings.strings.errorTitle, 'YesNo', 'Question')
        if ($answer -ne 6) { return }
        try { $executable = Save-KillerScanExecutable $DataRoot }
        catch {
            Show-ScannerMessage ([string]::Format(
                [string]$Strings.strings.viewerFailed, $_.Exception.Message)) $Strings 'Error'
            return
        }
    }
    try { Unblock-File -LiteralPath $executable -ErrorAction SilentlyContinue } catch {}
    try {
        $start = New-Object System.Diagnostics.ProcessStartInfo
        $start.FileName = $executable
        $start.WorkingDirectory = [IO.Path]::GetDirectoryName($executable)
        $start.UseShellExecute = $true
        if (-not [string]::IsNullOrWhiteSpace($subject)) {
            $start.Arguments = '/uiscan ' + (Format-ProcessArgument $subject)
        }
        $process = [Diagnostics.Process]::Start($start)
        if ($null -eq $process) { throw 'KillerScan did not start.' }
        Start-Sleep -Milliseconds 400
        if ($process.HasExited -and [int]$process.ExitCode -ne 0) {
            throw ('KillerScan exited with code ' + [string]$process.ExitCode)
        }
    } catch {
        Show-ScannerMessage ([string]::Format(
            [string]$Strings.strings.viewerFailed, $_.Exception.Message)) $Strings 'Error'
    }
}

function Read-ToolDocument {
    param([string]$DataRoot, [string]$Name)
    return Read-JsonFile (Join-Path (Join-Path $DataRoot 'tools') ($Name + '.json'))
}

function Show-ScanOptions {
    param([string]$DataRoot, $Strings)
    $features = @(
        @('neighbor-cache', 'featureNeighbor'), @('arp', 'featureArp'), @('icmp', 'featureIcmp'),
        @('tcp-liveness', 'featureTcp'), @('dns', 'featureDns'), @('mdns', 'featureMdns'),
        @('ssdp', 'featureSsdp'), @('ports', 'featurePorts'), @('http', 'featureHttp'),
        @('tls', 'featureTls'), @('ssh', 'featureSsh'), @('snmp', 'featureSnmp'),
        @('netbios', 'featureNetbios')
    )
    $saved = Read-JsonFile (Join-Path $DataRoot 'scan-options.json')
    $disabled = New-Object 'System.Collections.Generic.HashSet[string]'
    foreach ($name in @(Get-ObjectProperty $saved 'disabled')) {
        if (-not [string]::IsNullOrWhiteSpace([string]$name)) { [void]$disabled.Add(([string]$name).ToLowerInvariant()) }
    }
    $dialog = $Salamander.ui.Dialog([string](Get-ObjectProperty $Strings.strings 'optionsTitle'), 360, 280)
    try {
        $dialog.AddControl('label', 'prompt', [string](Get-ObjectProperty $Strings.strings 'optionsPrompt'),
            $false, $false, 0, @{x=8; y=8; width=344; height=16})
        $y = 28
        $index = 0
        foreach ($feature in $features) {
            $checked = -not $disabled.Contains($feature[0])
            $caption = [string](Get-ObjectProperty $Strings.strings $feature[1])
            $dialog.AddControl('checkbox', ('opt' + $index), $caption, $false, $checked, 0,
                @{x=8; y=$y; width=250; height=12})
            $y += 14
            $index++
        }
        $dialog.AddControl('checkbox', 'hideBare', [string]$Strings.strings.hideUnidentified,
            $false, (Test-HideUnidentified $DataRoot), 0, @{x=8; y=216; width=344; height=12})
        $dialog.AddControl('button', 'ok', [string]$Strings.strings.ok,
            $false, $false, 1, @{x=188; y=250; width=76; height=20},
            $false, $false, @{styleFlags=0x100000})
        $dialog.AddControl('button', 'cancel', [string]$Strings.strings.cancel,
            $false, $false, 2, @{x=272; y=250; width=76; height=20})
        if ([int]$dialog.Show() -ne 1) { return }
        $chosen = New-Object System.Collections.Generic.List[string]
        for ($index = 0; $index -lt $features.Count; $index++) {
            $control = $dialog.Get('opt' + $index)
            if (-not [bool](Get-ObjectProperty $control 'checked')) { $chosen.Add($features[$index][0]) }
        }
        $quoted = @()
        foreach ($name in $chosen) { $quoted += ('"' + $name + '"') }
        $hideBare = [bool](Get-ObjectProperty ($dialog.Get('hideBare')) 'checked')
        $hideText = if ($hideBare) { 'true' } else { 'false' }
        $json = '{"disabled":[' + ($quoted -join ',') + '],"hideUnidentified":' + $hideText + '}'
        [IO.File]::WriteAllText((Join-Path $DataRoot 'scan-options.json'), $json,
            (New-Object Text.UTF8Encoding $false))
    } finally { $dialog.Close() }
}

function Show-Root {
    param([string]$DataRoot, $Strings)
    $script:ScannerDetectErrors = New-Object System.Collections.Generic.List[string]
    $adapters = (Get-ListItems (Get-Adapters $DataRoot))
    $knownSubnets = New-Object 'System.Collections.Generic.HashSet[string]'
    $items = New-ObjectList
    foreach ($adapter in $adapters) {
        $detected = [string](Get-ObjectProperty $adapter 'subnet')
        if ([string]::IsNullOrWhiteSpace($detected)) { continue }
        [void]$knownSubnets.Add($detected)
        $detailParts = New-Object System.Collections.Generic.List[string]
        $localIp = [string](Get-ObjectProperty $adapter 'localIp')
        $gateway = [string](Get-ObjectProperty $adapter 'gateway')
        $adapterName = [string](Get-ObjectProperty $adapter 'adapter')
        $connection = [string](Get-ObjectProperty $adapter 'name')
        $speed = [string](Get-ObjectProperty $adapter 'linkSpeed')
        if (-not [string]::IsNullOrWhiteSpace($connection)) { $detailParts.Add($connection) }
        if (-not [string]::IsNullOrWhiteSpace($localIp)) {
            $detailParts.Add([string]$Strings.strings.localAddress + ': ' + $localIp)
        }
        if (-not [string]::IsNullOrWhiteSpace($gateway)) {
            $detailParts.Add([string]$Strings.strings.gateway + ': ' + $gateway)
        }
        if (-not [string]::IsNullOrWhiteSpace($speed)) {
            $detailParts.Add([string]$Strings.strings.linkSpeed + ': ' + $speed)
        }
        if (-not [string]::IsNullOrWhiteSpace($adapterName)) { $detailParts.Add($adapterName) }
        $storageKey = Get-AdapterStorageKey $adapter $adapters
        if ([string]::IsNullOrWhiteSpace($storageKey)) { continue }
        $kind = [string](Get-ObjectProperty $adapter 'interface')
        if ($kind -eq 'Wi-Fi') { $kind = [string]$Strings.strings.wifi }
        elseif ($kind -eq 'Ethernet') { $kind = [string]$Strings.strings.ethernet }
        $items.Add((New-ScanItem -Id ('net~' + $storageKey) `
            -Name (ConvertTo-PanelName $detected $detected) -Directory $true `
            -Address $detected -Kind $kind `
            -Detail (Limit-PanelText ($detailParts -join ' · '))))
    }
    foreach ($target in (Get-CustomTargets $DataRoot)) {
        if ($knownSubnets.Contains($target)) { continue }
        $customId = New-NetworkItemId $target
        if ([string]::IsNullOrWhiteSpace($customId)) { continue }
        $items.Add((New-ScanItem -Id $customId `
            -Name (ConvertTo-PanelName $target $target) -Directory $true `
            -Address $target -Kind ([string]$Strings.strings.customTarget) -Detail ''))
    }
    if ($items.Count -eq 0) {
        $message = if (Test-ScannerHostPresent) {
            [string]$Strings.strings.noSubnet
        } else { [string]$Strings.strings.hostMissing }
        $detail = ''
        $template = [string](Get-ObjectProperty $Strings.strings 'detectDetail')
        if (-not [string]::IsNullOrWhiteSpace($template) -and
            $null -ne $script:ScannerDetectErrors -and $script:ScannerDetectErrors.Count -gt 0) {
            $joined = ([string]::Join('; ', $script:ScannerDetectErrors.ToArray())).Replace('{', '(').Replace('}', ')')
            $detail = Limit-PanelText ([string]::Format($template, $joined))
        }
        $items.Add((New-ScanItem -Id (New-NoteItemId 'host' '') -Name (ConvertTo-PanelName $message $message) `
            -Directory $false -Address '' -Kind '' -Detail $detail))
    }
    Add-ScanItems $items.ToArray()
}

function Show-Subnet {
    param([string]$DataRoot, [string]$Target, $Strings)
    $scan = Read-JsonFile (Get-ScanFilePath $DataRoot $Target)
    $items = New-ObjectList
    $state = [string](Get-ObjectProperty $scan 'state')
    if ($state -eq 'running' -or $state -eq 'failed') {
        $name = if ($state -eq 'failed') {
            [string]$Strings.strings.scanFailed.Replace("`n{0}", '').Trim()
        } else { Get-StageText $scan $Strings }
        $items.Add((New-ScanItem -Id (New-NoteItemId 'status' $Target) `
            -Name (ConvertTo-PanelName $name $name) -Directory $false -Address '' `
            -Kind $name -Detail ([string](Get-ObjectProperty $scan 'error'))))
    }
    $devices = @(Get-ListedDevices $scan)
    $usedNames = New-Object 'System.Collections.Generic.HashSet[string]'
    $hideUnidentified = Test-HideUnidentified $DataRoot
    $shown = 0
    $skippedUnidentified = 0
    foreach ($device in $devices) {
        if ($shown -ge 4000) { break }
        $ip = [string](Get-ObjectProperty $device 'ip')
        if ($hideUnidentified -and (Test-UnidentifiedDevice $device)) {
            $skippedUnidentified++
            continue
        }
        $hostname = [string](Get-ObjectProperty $device 'hostname')
        $display = if ([string]::IsNullOrWhiteSpace($hostname)) { $ip } else { $hostname }
        $name = ConvertTo-PanelName $display $ip
        if (-not $usedNames.Add($name)) { $name = ConvertTo-PanelName ($display + ' (' + $ip + ')') $ip }
        $web = [string](Get-ObjectProperty $device 'web')
        $deviceId = New-DeviceItemId $Target $ip (Test-RecordedWebAddress $web)
        if ([string]::IsNullOrWhiteSpace($deviceId)) { continue }
        $detail = [string](Get-ObjectProperty $device 'vendor')
        if ([string]::IsNullOrWhiteSpace($detail)) { $detail = $hostname }
        if ([string]::IsNullOrWhiteSpace($detail)) {
            if (Test-UnidentifiedDevice $device) {
                $detail = Get-UnidentifiedDetail $device $Strings
            } else {
                $mac = [string](Get-ObjectProperty $device 'mac')
                if (-not [string]::IsNullOrWhiteSpace($mac)) { $detail = $mac }
            }
        }
        $previous = Get-PreviousAddresses $DataRoot $Target
        if ($previous.Count -gt 0 -and -not $previous.ContainsKey($ip)) {
            $badge = [string]$Strings.strings.newDevice
            $detail = if ([string]::IsNullOrWhiteSpace($detail)) { $badge } else { $badge + ' · ' + $detail }
        }
        $watched = Get-WatchedHosts $DataRoot
        if ($watched.ContainsKey($ip)) {
            $presence = if ($watched[$ip]) { [string]$Strings.strings.online } else { [string]$Strings.strings.offline }
            $detail = if ([string]::IsNullOrWhiteSpace($detail)) { $presence } else { $detail + ' · ' + $presence }
        }
        # A device is a file, so a double-click opens Details instead of another folder.
        $items.Add((New-ScanItem -Id $deviceId `
            -Name $name -Directory $false -Address $ip `
            -Kind (Get-ShownDeviceType $device) -Detail (Limit-PanelText $detail)))
        $shown++
    }
    if ($shown -eq 0 -and $devices.Count -gt 0 -and $skippedUnidentified -eq $devices.Count -and
        $state -ne 'running') {
        $name = [string]$Strings.strings.hiddenUnidentified
        $items.Add((New-ScanItem -Id (New-NoteItemId 'hidden' $Target) `
            -Name (ConvertTo-PanelName $name $name) -Directory $false -Address '' `
            -Kind '' -Detail ''))
    }
    if ($devices.Count -eq 0 -and $state -ne 'running') {
        $name = [string]$Strings.strings.notScanned
        $items.Add((New-ScanItem -Id (New-NoteItemId 'empty' $Target) `
            -Name (ConvertTo-PanelName $name $name) -Directory $false -Address '' `
            -Kind '' -Detail ''))
    }
    Add-ScanItems $items.ToArray()
}

function Show-Device {
    param([string]$DataRoot, [string]$Target, [string]$Ip, $Strings)
    $device = Get-DeviceRecord $DataRoot $Target $Ip
    $items = New-ObjectList
    if ($null -eq $device) {
        $name = [string]$Strings.strings.notScanned
        $items.Add((New-ScanItem -Id (New-NoteItemId 'missing' $Target) `
            -Name (ConvertTo-PanelName $name $name) -Directory $false -Address '' -Kind '' -Detail ''))
        Add-ScanItems $items.ToArray()
        return
    }
    $web = [string](Get-ObjectProperty $device 'web')
    foreach ($port in @(Get-ObjectProperty $device 'ports')) {
        if ($null -eq $port) { continue }
        $portText = [string]$port
        $isWeb = (Test-RecordedWebAddress $web) -and ($web -match (':' + [regex]::Escape($portText) + '/$'))
        $rowId = New-RowItemId $Target $Ip 'port' $portText $isWeb
        if ([string]::IsNullOrWhiteSpace($rowId)) { continue }
        $kind = if ($web.StartsWith('https://') -and $isWeb) { 'https' } elseif ($isWeb) { 'http' } else { 'tcp' }
        $items.Add((New-ScanItem -Id $rowId `
            -Name (ConvertTo-PanelName ([string]::Format([string]$Strings.strings.portRow, $portText)) $portText) `
            -Directory $false -Address $portText -Kind $kind -Detail $(if ($isWeb) { $web } else { '' })))
    }
    $signalIndex = 0
    foreach ($signal in @(Get-ObjectProperty $device 'signals')) {
        if ($null -eq $signal) { continue }
        $source = [string](Get-ObjectProperty $signal 'source')
        if ([string]::IsNullOrWhiteSpace($source)) { continue }
        $signalId = New-RowItemId $Target $Ip 'signal' $signalIndex.ToString() $false
        if ([string]::IsNullOrWhiteSpace($signalId)) { continue }
        $items.Add((New-ScanItem -Id $signalId `
            -Name (ConvertTo-PanelName $source $source) -Directory $false -Address $source `
            -Kind ([string]$Strings.strings.signals) `
            -Detail ([string](Get-ObjectProperty $signal 'detail'))))
        $signalIndex++
    }
    if ($items.Count -eq 0) {
        $name = [string]$Strings.strings.noDetails
        $items.Add((New-ScanItem -Id (New-NoteItemId 'details' $Target) `
            -Name (ConvertTo-PanelName $name $name) -Directory $false -Address '' -Kind '' -Detail ''))
    }
    Add-ScanItems $items.ToArray()
}

function Show-CurrentLevel {
    param([string]$DataRoot, $Strings)
    $segments = @(Get-ScanPathSegments)
    if ($null -eq $segments -or $segments.Count -eq 0) { Show-Root $DataRoot $Strings; return }
    $network = Complete-ScannerIdentity $DataRoot ([string]$segments[0])
    if ($segments.Count -ge 2 -and [string]::IsNullOrWhiteSpace($network.target)) {
        Show-UnresolvedPath $Strings
        return
    }
    if ([string]::IsNullOrWhiteSpace($network.target)) { Show-Root $DataRoot $Strings; return }
    if ($segments.Count -eq 1) { Show-Subnet $DataRoot $network.target $Strings; return }
    $device = Complete-ScannerIdentity $DataRoot ([string]$segments[1])
    if ([string]::IsNullOrWhiteSpace($device.ip)) {
        Show-UnresolvedPath $Strings
        return
    }
    Show-Device $DataRoot $network.target $device.ip $Strings
}

$handler = [string]$Salamander.command_handler
$strings = Get-ScannerStrings (Get-HostLocale)
$dataRoot = Get-ScannerDataRoot

if ($handler -eq 'listScan') {
    try {
        Show-CurrentLevel $dataRoot $strings
    } catch {
        $message = [string]$strings.strings.noSubnet
        $detail = ''
        try { $detail = Limit-PanelText ([string]$_.Exception.Message) } catch {}
        $note = New-ScanItem -Id (New-NoteItemId 'host' '') `
            -Name (ConvertTo-PanelName $message $message) -Directory $false `
            -Address '' -Kind '' -Detail $detail
        Add-ScanItems (Get-ListItems $note)
    }
} elseif ($handler -eq 'scanTarget') {
    Start-RecordedScan $dataRoot (Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)).target $strings
} elseif ($handler -eq 'probeHost') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    Start-RecordedProbe $dataRoot $identity.target $identity.ip $strings
} elseif ($handler -eq 'showDetails') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    Show-DeviceDetails (Get-DeviceRecord $dataRoot $identity.target $identity.ip) $strings
} elseif ($handler -eq 'openWeb') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    $device = Get-DeviceRecord $dataRoot $identity.target $identity.ip
    Open-RecordedWeb ([string](Get-ObjectProperty $device 'web')) $strings
} elseif ($handler -eq 'copyAddress') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    $device = Get-DeviceRecord $dataRoot $identity.target $identity.ip
    $address = $identity.ip
    if ($identity.row -eq 'port') {
        $web = [string](Get-ObjectProperty $device 'web')
        if ((Test-RecordedWebAddress $web) -and ($web -match (':' + [regex]::Escape($identity.value) + '/$'))) {
            $address = $web
        } elseif (-not [string]::IsNullOrWhiteSpace($identity.value)) {
            $address = $identity.ip + ':' + $identity.value
        }
    }
    Copy-RecordedAddress $address $strings
} elseif ($handler -eq 'addTarget') {
    Add-NetworkTarget $dataRoot $strings
} elseif ($handler -eq 'fullScan') {
    Start-RecordedScan $dataRoot (Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)).target $strings $true
} elseif ($handler -eq 'scanAll') {
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
    else {
        $started = $false
        foreach ($adapter in (Get-Adapters $dataRoot)) {
            $subnet = [string](Get-ObjectProperty $adapter 'subnet')
            if ([string]::IsNullOrWhiteSpace($subnet)) { continue }
            Start-RecordedScan $dataRoot $subnet $strings $false $true
            $started = $true
        }
        foreach ($target in (Get-CustomTargets $dataRoot)) {
            if ([string]::IsNullOrWhiteSpace([string]$target)) { continue }
            Start-RecordedScan $dataRoot $target $strings $false $true
            $started = $true
        }
        if (-not $started) {
            Show-ScannerMessage ([string]$strings.strings.selectNetwork) $strings 'Warning'
        }
    }
} elseif ($handler -eq 'openReport') {
    $itemId = Get-InvocationItemId
    if ([string]::IsNullOrWhiteSpace($itemId) -or $itemId.StartsWith('note~')) {
        $itemId = Get-CurrentPathItemId
    }
    $identity = Complete-ScannerIdentity $dataRoot $itemId
    Open-NetworkReport $dataRoot $identity.target $identity.ip $strings
} elseif ($handler -eq 'pingHost') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    if ($identity.ip -notmatch '^(?:\d{1,3}\.){3}\d{1,3}$') {
        Show-ScannerMessage ([string]::Format([string]$strings.strings.pingNone, $identity.ip)) $strings 'Warning'
    } elseif (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
    else {
        $pingResult = Invoke-ScannerHost -ArgumentList @('ping','--data',$dataRoot,'--address',$identity.ip) -WaitMs 15000
        $pingDocument = Read-ToolDocument $dataRoot ('ping-' + $identity.ip)
        $replies = [int](Get-ObjectProperty $pingDocument 'count')
        $average = [double](Get-ObjectProperty $pingDocument 'latency')
        if ($replies -gt 0) {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.pingDone, $identity.ip, $replies, $average.ToString('0'))) $strings 'Information'
        } else {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.pingNone, $identity.ip)) $strings 'Warning'
        }
    }
} elseif ($handler -eq 'traceHost') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    if ($identity.ip -notmatch '^(?:\d{1,3}\.){3}\d{1,3}$') {
        Show-ScannerMessage ([string]$strings.strings.traceFailed) $strings 'Warning'
    } elseif (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
    else {
        [void](Invoke-ScannerHost -ArgumentList @('trace','--data',$dataRoot,'--address',$identity.ip) -WaitMs 25000)
        $trace = Read-ToolDocument $dataRoot ('trace-' + $identity.ip)
        $lines = New-Object System.Collections.Generic.List[string]
        foreach ($hop in @(Get-ObjectProperty $trace 'hops')) {
            $lines.Add(([string](Get-ObjectProperty $hop 'ttl')) + '  ' +
                [string](Get-ObjectProperty $hop 'address') + '  ' +
                [string](Get-ObjectProperty $hop 'status'))
        }
        $traceText = [string]::Join("`r`n", $lines.ToArray())
        if ([string]::IsNullOrWhiteSpace($traceText)) { $traceText = [string]$strings.strings.traceFailed }
        $dialog = $Salamander.ui.Dialog([string]$strings.strings.traceTitle, 420, 280)
        try {
            $dialog.AddControl('textbox', 'hops', $traceText, $true, $false, 0,
                @{x=8; y=8; width=404; height=232}, $false, $true)
            $dialog.AddControl('button', 'close', [string]$strings.strings.close,
                $false, $false, 1, @{x=340; y=250; width=72; height=20},
                $false, $false, @{styleFlags=0x100000})
            [void]$dialog.Show()
        } finally { $dialog.Close() }
    }
} elseif ($handler -eq 'wakeHost') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    $device = Get-DeviceRecord $dataRoot $identity.target $identity.ip
    $mac = [string](Get-ObjectProperty $device 'mac')
    if ([string]::IsNullOrWhiteSpace($mac)) {
        Show-ScannerMessage ([string]$strings.strings.wolNoMac) $strings 'Warning'
    } elseif (Test-ScannerHostPresent) {
        $wake = Invoke-ScannerHost -ArgumentList @('wol','--data',$dataRoot,'--address',$mac) -WaitMs 8000
        if ($null -ne $wake -and -not $wake.running -and [int]$wake.exitCode -eq 0) {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.wolSent, $mac)) $strings 'Information'
        } else {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.scanFailed, $mac)) $strings 'Error'
        }
    } else { Show-HostMissing $strings }
} elseif ($handler -eq 'watchHost') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    $listPath = Join-Path $dataRoot 'watch-list.json'
    $existing = Read-JsonFile $listPath
    $addresses = New-Object System.Collections.Generic.List[string]
    foreach ($item in @(Get-ObjectProperty $existing 'addresses')) {
        $text = [string]$item
        if ($text -match '^(?:\d{1,3}\.){3}\d{1,3}$' -and -not $addresses.Contains($text)) { $addresses.Add($text) }
    }
    if ($identity.ip -match '^(?:\d{1,3}\.){3}\d{1,3}$' -and -not $addresses.Contains($identity.ip)) {
        if ($addresses.Count -ge 16) {
            Show-ScannerMessage ([string]$strings.strings.watchFull) $strings 'Warning'
        } else { $addresses.Add($identity.ip) }
    }
    $quoted = @()
    foreach ($item in $addresses) { $quoted += ('"' + $item + '"') }
    [IO.File]::WriteAllText($listPath, '{"addresses":[' + ($quoted -join ',') + ']}',
        (New-Object Text.UTF8Encoding $false))
    if ($addresses.Count -gt 0 -and (Test-ScannerHostPresent)) {
        $joined = [string]::Join(',', $addresses.ToArray())
        $watch = Invoke-ScannerHost -ArgumentList @('watch','--data',$dataRoot,'--addresses',$joined) -WaitMs 800
        if ($null -ne $watch -and -not $watch.running -and [int]$watch.exitCode -eq 3) {
            [IO.File]::WriteAllText((Join-Path $dataRoot 'watch.stop'), 'stop', (New-Object Text.UTF8Encoding $false))
            Start-Sleep -Seconds 8
            $watch = Invoke-ScannerHost -ArgumentList @('watch','--data',$dataRoot,'--addresses',$joined) -WaitMs 800
        }
        if ($null -ne $watch -and $watch.running) {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.watchStarted, $addresses.Count)) $strings 'Information'
        } elseif ($null -ne $watch -and -not $watch.running -and [int]$watch.exitCode -eq 0) {
            Show-ScannerMessage ([string]$strings.strings.watchStopped) $strings 'Information'
        } else {
            Show-ScannerMessage ([string]$strings.strings.alreadyRunning) $strings 'Information'
        }
    } elseif (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
} elseif ($handler -eq 'stopWatch') {
    [IO.File]::WriteAllText((Join-Path $dataRoot 'watch.stop'), 'stop', (New-Object Text.UTF8Encoding $false))
    Show-ScannerMessage ([string]$strings.strings.watchStopped) $strings 'Information'
} elseif ($handler -eq 'speedTest') {
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
    else {
        $answer = [int]$Salamander.ui.MessageBox(
            [string]$strings.strings.speedConfirm, [string]$strings.strings.errorTitle, 'yesNo', 'Question')
        if ($answer -eq 6) {
            $speed = Invoke-ScannerHost -ArgumentList @('speed','--data',$dataRoot) -WaitMs 800
            if ($null -ne $speed -and -not $speed.running -and [int]$speed.exitCode -eq 3) {
                Show-ScannerMessage ([string]$strings.strings.alreadyRunning) $strings 'Information'
            } else {
                Show-ScannerMessage ([string]$strings.strings.speedRunning) $strings 'Information'
            }
        }
    }
} elseif ($handler -eq 'updateVendors') {
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $strings }
    else {
        [void](Invoke-ScannerHost -ArgumentList @('vendors','--data',$dataRoot) -WaitMs 60000)
        $vendors = Read-JsonFile (Join-Path $dataRoot 'vendors.json')
        $vendorKey = [string](Get-ObjectProperty $vendors 'key')
        $vendorCount = [string](Get-ObjectProperty $vendors 'count')
        $vendorDetail = [string](Get-ObjectProperty $vendors 'detail')
        if ([string]::IsNullOrWhiteSpace($vendorDetail)) { $vendorDetail = [string](Get-ObjectProperty $vendors 'error') }
        if ($vendorKey -eq 'Str_Db_Updated' -or $vendorKey -eq 'Str_Db_UpToDate') {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.vendorUpdated, $vendorCount)) $strings 'Information'
        } else {
            Show-ScannerMessage ([string]::Format([string]$strings.strings.vendorFailed, $vendorDetail)) $strings 'Warning'
        }
    }
} elseif ($handler -eq 'scanOptions') {
    Show-ScanOptions $dataRoot $strings
} elseif ($handler -eq 'openSsh') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
    $ssh = Join-Path $env:SystemRoot 'System32\OpenSSH\ssh.exe'
    if (-not (Test-Path -LiteralPath $ssh -PathType Leaf)) {
        Show-ScannerMessage ([string]$strings.strings.sshMissing) $strings 'Warning'
    } elseif ($identity.ip -notmatch '^(?:\d{1,3}\.){3}\d{1,3}$') {
        Show-ScannerMessage ([string]$strings.strings.sshRejected) $strings 'Warning'
    } else {
        $userName = ''
        $dialog = $Salamander.ui.Dialog([string]$strings.strings.sshTitle, 320, 110)
        try {
            $dialog.AddControl('label', 'prompt', [string]$strings.strings.sshPrompt,
                $false, $false, 0, @{x=8; y=8; width=300; height=16})
            $dialog.AddControl('textbox', 'user', '', $false, $false, 0,
                @{x=8; y=28; width=300; height=14})
            $dialog.AddControl('button', 'ok', [string]$strings.strings.ok,
                $false, $false, 1, @{x=148; y=80; width=76; height=20},
                $false, $false, @{styleFlags=0x100000})
            $dialog.AddControl('button', 'cancel', [string]$strings.strings.cancel,
                $false, $false, 2, @{x=232; y=80; width=76; height=20})
            if ([int]$dialog.Show() -eq 1) {
                $userName = [string](Get-ObjectProperty ($dialog.Get('user')) 'text')
            }
        } finally { $dialog.Close() }
        if ($userName -match '^[A-Za-z0-9._-]{1,32}$') {
            $start = New-Object System.Diagnostics.ProcessStartInfo
            $start.FileName = $ssh
            $start.Arguments = ($userName + '@' + $identity.ip)
            $start.UseShellExecute = $true
            [void][Diagnostics.Process]::Start($start)
        } elseif (-not [string]::IsNullOrWhiteSpace($userName)) {
            Show-ScannerMessage ([string]$strings.strings.sshRejected) $strings 'Warning'
        }
    }
}
