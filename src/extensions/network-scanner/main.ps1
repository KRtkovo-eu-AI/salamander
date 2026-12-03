# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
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
    foreach ($adapter in (Get-Adapters $DataRoot)) {
        if ((Get-AdapterStorageKey $adapter (Get-Adapters $DataRoot)) -eq $Key) {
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
    return ,$clean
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

function Show-DeviceDetails {
    param($Device, $Strings)
    if ($null -eq $Device) {
        Show-ScannerMessage ([string]$Strings.strings.notScanned) $Strings 'Information'
        return
    }
    $lines = New-Object System.Collections.Generic.List[string]
    $pairs = @(
        @('hostname', [string](Get-ObjectProperty $Device 'hostname')),
        @('mac', [string](Get-ObjectProperty $Device 'mac')),
        @('vendor', [string](Get-ObjectProperty $Device 'vendor')),
        @('deviceType', [string](Get-ObjectProperty $Device 'type')),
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
    foreach ($value in @($Values)) {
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
    foreach ($adapter in @($Adapters)) {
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
    $withGateway = New-Object System.Collections.Generic.List[object]
    $withoutGateway = New-Object System.Collections.Generic.List[object]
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
    foreach ($item in $withoutGateway) { $withGateway.Add($item) }
    return ,$withGateway
}

function Get-CimAdapters {
    # The host skips an address when Windows reports a zero IPv4 mask.
    # IPEnabled configurations still carry the address and the dotted subnet.
    $withGateway = New-Object System.Collections.Generic.List[object]
    $withoutGateway = New-Object System.Collections.Generic.List[object]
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
        } catch { return ,(New-Object System.Collections.Generic.List[object]) }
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
    foreach ($item in $withoutGateway) { $withGateway.Add($item) }
    return ,$withGateway
}

function Get-DotNetAdapters {
    $withGateway = New-Object System.Collections.Generic.List[object]
    $withoutGateway = New-Object System.Collections.Generic.List[object]
    $seen = @{}
    $interfaces = $null
    try {
        $interfaces = [Net.NetworkInformation.NetworkInterface]::GetAllNetworkInterfaces()
    } catch { return ,(New-Object System.Collections.Generic.List[object]) }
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
    foreach ($item in $withoutGateway) { $withGateway.Add($item) }
    return ,$withGateway
}

function Get-LiveAdapters {
    foreach ($reader in @(
        { Get-NetIpAdapters },
        { Get-CimAdapters },
        { Get-DotNetAdapters }
    )) {
        try {
            $found = @(& $reader)
            if ($found.Count -gt 0) { return ,$found }
        } catch {}
    }
    return ,(New-Object System.Collections.Generic.List[object])
}

function Get-Adapters {
    param([string]$DataRoot)
    $path = Join-Path $DataRoot 'networks.json'
    $found = New-Object System.Collections.Generic.List[object]
    try {
        foreach ($adapter in @(Get-LiveAdapters)) {
            if ($null -eq $adapter) { continue }
            if (-not [string]::IsNullOrWhiteSpace([string](Get-ObjectProperty $adapter 'subnet'))) {
                $found.Add($adapter)
            }
        }
    } catch {}
    if ($found.Count -gt 0) {
        try { Write-AdapterSnapshot $path $found } catch {}
        return ,$found
    }
    $network = Read-JsonFile $path
    foreach ($adapter in @(Get-ObjectProperty $network 'adapters')) {
        if ($null -eq $adapter) { continue }
        if (-not [string]::IsNullOrWhiteSpace([string](Get-ObjectProperty $adapter 'subnet'))) {
            $found.Add($adapter)
        }
    }
    if ($found.Count -eq 0) {
        $subnet = [string](Get-ObjectProperty $network 'subnet')
        if (-not [string]::IsNullOrWhiteSpace($subnet)) { $found.Add($network) }
    }
    return ,$found
}

function Get-AdapterStorageKey {
    param($Adapter, $Adapters)
    $wantedSubnet = [string](Get-ObjectProperty $Adapter 'subnet')
    $wantedLocal = [string](Get-ObjectProperty $Adapter 'localIp')
    $used = New-Object 'System.Collections.Generic.HashSet[string]'
    foreach ($candidate in @($Adapters)) {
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

function ConvertTo-HtmlText {
    param([string]$Text)
    return (([string]$Text).Replace('&', '&amp;').Replace('<', '&lt;').Replace('>', '&gt;').Replace('"', '&quot;'))
}

function Get-ServiceName {
    param([string]$Port)
    switch ($Port) {
        '22' { return 'SSH' }
        '53' { return 'DNS' }
        '80' { return 'HTTP' }
        '443' { return 'HTTPS' }
        '445' { return 'SMB' }
        '548' { return 'AFP' }
        '631' { return 'IPP' }
        '1900' { return 'SSDP' }
        '5353' { return 'mDNS' }
        '8080' { return 'HTTP' }
        '8443' { return 'HTTPS' }
        default { return 'TCP' }
    }
}

function New-NetworkReportHtml {
    param([string]$DataRoot, [string]$Target, [string]$FocusIp, $Strings)
    $text = $Strings.strings
    $label = {
        param([string]$Name, [string]$Fallback)
        $value = [string](Get-ObjectProperty $text $Name)
        if ([string]::IsNullOrWhiteSpace($value)) { return $Fallback }
        return $value
    }
    $targets = New-Object System.Collections.Generic.List[string]
    if (-not [string]::IsNullOrWhiteSpace($Target)) { $targets.Add($Target) }
    else {
        foreach ($adapter in (Get-Adapters $DataRoot)) {
            $subnet = [string](Get-ObjectProperty $adapter 'subnet')
            if (-not [string]::IsNullOrWhiteSpace($subnet)) { $targets.Add($subnet) }
        }
        foreach ($custom in (Get-CustomTargets $DataRoot)) {
            if (-not $targets.Contains($custom)) { $targets.Add($custom) }
        }
    }
    $deviceRows = New-Object System.Text.StringBuilder
    $serviceRows = New-Object System.Text.StringBuilder
    $historyRows = New-Object System.Text.StringBuilder
    $svg = New-Object System.Text.StringBuilder
    $adapterRows = New-Object System.Text.StringBuilder
    foreach ($adapter in (Get-Adapters $DataRoot)) {
        [void]$adapterRows.Append('<tr><td>')
        [void]$adapterRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $adapter 'subnet'))))
        [void]$adapterRows.Append('</td><td>')
        [void]$adapterRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $adapter 'name'))))
        [void]$adapterRows.Append('</td><td>')
        [void]$adapterRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $adapter 'localIp'))))
        [void]$adapterRows.Append('</td><td>')
        [void]$adapterRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $adapter 'gateway'))))
        [void]$adapterRows.Append('</td><td>')
        [void]$adapterRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $adapter 'linkSpeed'))))
        [void]$adapterRows.Append('</td></tr>')
    }
    $nodes = New-Object System.Collections.Generic.List[object]
    foreach ($scanTarget in $targets) {
        $scan = Read-JsonFile (Get-ScanFilePath $DataRoot $scanTarget)
        $previous = Get-PreviousAddresses $DataRoot $scanTarget
        $current = @{}
        $devices = @(Get-ListedDevices $scan)
        if (-not [string]::IsNullOrWhiteSpace($FocusIp)) {
            $devices = @($devices | Sort-Object { if ([string](Get-ObjectProperty $_ 'ip') -eq $FocusIp) { 0 } else { 1 } }, { ConvertTo-IpSortKey ([string](Get-ObjectProperty $_ 'ip')) })
        }
        foreach ($device in $devices) {
            $ip = [string](Get-ObjectProperty $device 'ip')
            if ([string]::IsNullOrWhiteSpace($ip)) { continue }
            $current[$ip] = $true
            $name = [string](Get-ObjectProperty $device 'hostname')
            if ([string]::IsNullOrWhiteSpace($name)) { $name = $ip }
            $badge = ''
            if ($previous.Count -gt 0 -and -not $previous.ContainsKey($ip)) { $badge = (& $label 'newDevice' 'New') }
            [void]$deviceRows.Append('<tr><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText $name))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText $ip))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $device 'mac'))))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $device 'vendor'))))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $device 'type'))))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText ((@(Get-ObjectProperty $device 'ports') | Where-Object { $null -ne $_ }) -join ', ')))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText (Get-ConfidenceText ([string](Get-ObjectProperty $device 'confidence')) $Strings)))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $device 'web'))))
            [void]$deviceRows.Append('</td><td>')
            [void]$deviceRows.Append((ConvertTo-HtmlText $badge))
            [void]$deviceRows.Append('</td></tr>')
            foreach ($port in @(Get-ObjectProperty $device 'ports')) {
                if ($null -eq $port) { continue }
                $portText = [string]$port
                [void]$serviceRows.Append('<tr><td>')
                [void]$serviceRows.Append((ConvertTo-HtmlText $ip))
                [void]$serviceRows.Append('</td><td>')
                [void]$serviceRows.Append((ConvertTo-HtmlText $portText))
                [void]$serviceRows.Append('</td><td>')
                [void]$serviceRows.Append((ConvertTo-HtmlText (Get-ServiceName $portText)))
                [void]$serviceRows.Append('</td><td>')
                [void]$serviceRows.Append((ConvertTo-HtmlText $name))
                [void]$serviceRows.Append('</td></tr>')
            }
            if ($nodes.Count -lt 64) { $nodes.Add([pscustomobject]@{ip=$ip; name=$name}) }
        }
        foreach ($address in @($previous.Keys)) {
            if (-not $current.ContainsKey([string]$address)) {
                [void]$historyRows.Append('<tr><td>')
                [void]$historyRows.Append((ConvertTo-HtmlText (& $label 'missingDevices' 'Missing')))
                [void]$historyRows.Append('</td><td>')
                [void]$historyRows.Append((ConvertTo-HtmlText ([string]$address)))
                [void]$historyRows.Append('</td></tr>')
            }
        }
        foreach ($address in @($current.Keys)) {
            if ($previous.Count -gt 0 -and -not $previous.ContainsKey([string]$address)) {
                [void]$historyRows.Append('<tr><td>')
                [void]$historyRows.Append((ConvertTo-HtmlText (& $label 'addedDevices' 'New')))
                [void]$historyRows.Append('</td><td>')
                [void]$historyRows.Append((ConvertTo-HtmlText ([string]$address)))
                [void]$historyRows.Append('</td></tr>')
            }
        }
    }
    if ($historyRows.Length -eq 0) {
        [void]$historyRows.Append('<tr><td colspan="2">')
        [void]$historyRows.Append((ConvertTo-HtmlText (& $label 'noHistory' 'No earlier scan')))
        [void]$historyRows.Append('</td></tr>')
    }
    $center = ''
    foreach ($adapter in (Get-Adapters $DataRoot)) {
        if ([string](Get-ObjectProperty $adapter 'subnet') -eq $Target -or [string]::IsNullOrWhiteSpace($Target)) {
            $center = [string](Get-ObjectProperty $adapter 'gateway')
            if (-not [string]::IsNullOrWhiteSpace($center)) { break }
        }
    }
    if ([string]::IsNullOrWhiteSpace($center)) { $center = (& $label 'gateway' 'Gateway') }
    [void]$svg.Append('<line x1="420" y1="250" x2="420" y2="250" />')
    [void]$svg.Append('<circle cx="420" cy="250" r="28" />')
    [void]$svg.Append('<text x="420" y="254" text-anchor="middle">')
    [void]$svg.Append((ConvertTo-HtmlText $center))
    [void]$svg.Append('</text>')
    $count = $nodes.Count
    for ($index = 0; $index -lt $count; $index++) {
        $angle = (6.28318530718 * $index / $count) - 1.57079632679
        $x = 420 + [Math]::Cos($angle) * 280
        $y = 250 + [Math]::Sin($angle) * 180
        $xText = $x.ToString('0', [Globalization.CultureInfo]::InvariantCulture)
        $yText = $y.ToString('0', [Globalization.CultureInfo]::InvariantCulture)
        [void]$svg.Append('<line x1="420" y1="250" x2="' + $xText + '" y2="' + $yText + '" />')
        [void]$svg.Append('<circle cx="' + $xText + '" cy="' + $yText + '" r="16" />')
        [void]$svg.Append('<text x="' + $xText + '" y="' + ([int]$y + 28).ToString([Globalization.CultureInfo]::InvariantCulture) + '" text-anchor="middle">')
        [void]$svg.Append((ConvertTo-HtmlText $nodes[$index].name))
        [void]$svg.Append('</text>')
    }
    $watchRows = New-Object System.Text.StringBuilder
    $keepalive = Read-JsonFile (Join-Path $DataRoot 'keepalive.json')
    foreach ($entry in @(Get-ObjectProperty $keepalive 'hosts')) {
        $ip = [string](Get-ObjectProperty $entry 'ip')
        $state = if ([bool](Get-ObjectProperty $entry 'online')) { (& $label 'online' 'Online') } else { (& $label 'offline' 'Offline') }
        [void]$watchRows.Append('<tr><td>')
        [void]$watchRows.Append((ConvertTo-HtmlText $ip))
        [void]$watchRows.Append('</td><td>')
        [void]$watchRows.Append((ConvertTo-HtmlText $state))
        [void]$watchRows.Append('</td><td>')
        [void]$watchRows.Append((ConvertTo-HtmlText ([string](Get-ObjectProperty $entry 'roundtrip'))))
        [void]$watchRows.Append('</td></tr>')
    }
    $speed = Read-JsonFile (Join-Path $DataRoot 'speed.json')
    $speedText = ''
    if ($null -ne $speed) {
        $speedText = (& $label 'download' 'Download') + ' ' + [string](Get-ObjectProperty $speed 'download') +
            ' Mbps · ' + (& $label 'upload' 'Upload') + ' ' + [string](Get-ObjectProperty $speed 'upload') +
            ' Mbps · ' + (& $label 'latency' 'Latency') + ' ' + [string](Get-ObjectProperty $speed 'latency') +
            ' ms · ' + (& $label 'jitter' 'Jitter') + ' ' + [string](Get-ObjectProperty $speed 'jitter') + ' ms'
    }
    $title = ConvertTo-HtmlText (& $label 'reportTitle' 'Network report')
    return @"
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>$title</title>
<style>
:root { color-scheme: light dark; --bg:#f4f6f8; --fg:#1b1d21; --card:#fff; --line:#d5d9e0; --accent:#0b6e8a; }
@media (prefers-color-scheme: dark) {
  :root { --bg:#17191d; --fg:#f3f4f6; --card:#24282e; --line:#3c424a; --accent:#8fd0e6; }
}
body { margin:0; background:var(--bg); color:var(--fg); font:14px system-ui, sans-serif; }
main { padding:16px 20px 32px; }
h1 { font-size:22px; margin:0 0 12px; }
nav { display:flex; gap:8px; margin:0 0 16px; }
nav label { border:1px solid var(--line); background:var(--card); padding:6px 10px; cursor:pointer; }
input.tab { position:absolute; opacity:0; }
section { display:none; background:var(--card); border:1px solid var(--line); padding:12px; }
#tab-devices:checked ~ main section.devices,
#tab-services:checked ~ main section.services,
#tab-topology:checked ~ main section.topology,
#tab-history:checked ~ main section.history,
#tab-tools:checked ~ main section.tools { display:block; }
#tab-devices:checked ~ main label[for=tab-devices],
#tab-services:checked ~ main label[for=tab-services],
#tab-topology:checked ~ main label[for=tab-topology],
#tab-history:checked ~ main label[for=tab-history],
#tab-tools:checked ~ main label[for=tab-tools] { border-color:var(--accent); }
table { border-collapse:collapse; width:100%; }
th, td { border-bottom:1px solid var(--line); text-align:left; padding:4px 8px; vertical-align:top; }
svg { width:100%; height:520px; background:var(--bg); }
circle { fill:var(--card); stroke:var(--accent); }
line { stroke:var(--line); }
text { fill:var(--fg); font-size:11px; }
</style>
</head>
<body>
<input class="tab" id="tab-devices" type="radio" name="view" checked>
<input class="tab" id="tab-services" type="radio" name="view">
<input class="tab" id="tab-topology" type="radio" name="view">
<input class="tab" id="tab-history" type="radio" name="view">
<input class="tab" id="tab-tools" type="radio" name="view">
<main>
<h1>$title</h1>
<nav>
<label for="tab-devices">$(ConvertTo-HtmlText (& $label 'reportDevices' 'Devices'))</label>
<label for="tab-services">$(ConvertTo-HtmlText (& $label 'reportServices' 'Services'))</label>
<label for="tab-topology">$(ConvertTo-HtmlText (& $label 'reportTopology' 'Topology'))</label>
<label for="tab-history">$(ConvertTo-HtmlText (& $label 'reportHistory' 'History'))</label>
<label for="tab-tools">$(ConvertTo-HtmlText (& $label 'reportTools' 'Tools'))</label>
</nav>
<section class="devices"><table><thead><tr><th>$(ConvertTo-HtmlText (& $label 'hostname' 'Name'))</th><th>$(ConvertTo-HtmlText (& $label 'localAddress' 'Address'))</th><th>$(ConvertTo-HtmlText (& $label 'mac' 'MAC'))</th><th>$(ConvertTo-HtmlText (& $label 'vendor' 'Vendor'))</th><th>$(ConvertTo-HtmlText (& $label 'deviceType' 'Type'))</th><th>$(ConvertTo-HtmlText (& $label 'ports' 'Ports'))</th><th>$(ConvertTo-HtmlText (& $label 'confidence' 'Confidence'))</th><th>$(ConvertTo-HtmlText (& $label 'webPage' 'Web page'))</th><th>$(ConvertTo-HtmlText (& $label 'newDevice' 'New'))</th></tr></thead><tbody>$deviceRows</tbody></table></section>
<section class="services"><table><thead><tr><th>$(ConvertTo-HtmlText (& $label 'localAddress' 'Address'))</th><th>$(ConvertTo-HtmlText (& $label 'ports' 'Port'))</th><th>$(ConvertTo-HtmlText (& $label 'deviceType' 'Type'))</th><th>$(ConvertTo-HtmlText (& $label 'hostname' 'Name'))</th></tr></thead><tbody>$serviceRows</tbody></table></section>
<section class="topology"><svg viewBox="0 0 840 520">$svg</svg></section>
<section class="history"><table><tbody>$historyRows</tbody></table></section>
<section class="tools">
<h2>$(ConvertTo-HtmlText (& $label 'reportAdapters' 'Adapters'))</h2>
<table><tbody>$adapterRows</tbody></table>
<h2>$(ConvertTo-HtmlText (& $label 'keepAlive' 'Keep alive'))</h2>
<table><tbody>$watchRows</tbody></table>
<h2>$(ConvertTo-HtmlText (& $label 'speed' 'Speed test'))</h2>
<p>$(ConvertTo-HtmlText $speedText)</p>
</section>
</main>
</body>
</html>
"@
}

function Open-NetworkReport {
    param([string]$DataRoot, [string]$Target, [string]$Ip, $Strings)
    $directory = Join-Path $DataRoot 'reports'
    if (-not (Test-Path -LiteralPath $directory)) {
        New-Item -ItemType Directory -Path $directory -Force | Out-Null
    }
    $path = Join-Path $directory 'network-report.html'
    $html = New-NetworkReportHtml $DataRoot $Target $Ip $Strings
    $language = Get-HostLocale
    if ($language -notmatch '^[A-Za-z]{2,3}(-[A-Za-z0-9]{2,8})?$') { $language = 'en' }
    $html = $html.Replace('lang="en"', 'lang="' + $language + '"')
    [IO.File]::WriteAllText($path, $html, (New-Object Text.UTF8Encoding $false))
    try {
        $title = [string](Get-ObjectProperty $Strings.strings 'reportTitle')
        [void]$Salamander.ui.Viewer($path, @{
            renderer = 'document'
            title = $title
            documentName = $title
            window = @{width=1100; height=760}
        })
    } catch {
        Show-ScannerMessage ([string]::Format(
            [string](Get-ObjectProperty $Strings.strings 'reportFailed'), $_.Exception.Message)) $Strings 'Error'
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
        $json = '{"disabled":[' + ($quoted -join ',') + ']}'
        [IO.File]::WriteAllText((Join-Path $DataRoot 'scan-options.json'), $json,
            (New-Object Text.UTF8Encoding $false))
    } finally { $dialog.Close() }
}

function Show-Root {
    param([string]$DataRoot, $Strings)
    if (Test-ScannerHostPresent) {
        [void](Invoke-ScannerHost -ArgumentList @('detect','--data',$DataRoot) -WaitMs 15000)
    }
    $adapters = @(Get-Adapters $DataRoot)
    $knownSubnets = New-Object 'System.Collections.Generic.HashSet[string]'
    $items = New-Object System.Collections.Generic.List[object]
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
        $items.Add((New-ScanItem -Id (New-NoteItemId 'host' '') -Name (ConvertTo-PanelName $message $message) `
            -Directory $false -Address '' -Kind '' -Detail ''))
    }
    Add-ScanItems $items.ToArray()
}

function Show-Subnet {
    param([string]$DataRoot, [string]$Target, $Strings)
    $scan = Read-JsonFile (Get-ScanFilePath $DataRoot $Target)
    $items = New-Object System.Collections.Generic.List[object]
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
    $shown = 0
    foreach ($device in $devices) {
        if ($shown -ge 4000) { break }
        $ip = [string](Get-ObjectProperty $device 'ip')
        $hostname = [string](Get-ObjectProperty $device 'hostname')
        $display = if ([string]::IsNullOrWhiteSpace($hostname)) { $ip } else { $hostname }
        $name = ConvertTo-PanelName $display $ip
        if (-not $usedNames.Add($name)) { $name = ConvertTo-PanelName ($display + ' (' + $ip + ')') $ip }
        $web = [string](Get-ObjectProperty $device 'web')
        $deviceId = New-DeviceItemId $Target $ip (Test-RecordedWebAddress $web)
        if ([string]::IsNullOrWhiteSpace($deviceId)) { continue }
        $detail = [string](Get-ObjectProperty $device 'vendor')
        if ([string]::IsNullOrWhiteSpace($detail)) { $detail = $hostname }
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
        $items.Add((New-ScanItem -Id $deviceId `
            -Name $name -Directory $true -Address $ip `
            -Kind ([string](Get-ObjectProperty $device 'type')) -Detail (Limit-PanelText $detail)))
        $shown++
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
    $items = New-Object System.Collections.Generic.List[object]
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
    $path = [string](Get-ObjectProperty $Salamander.invocation 'path')
    $marker = 'NetworkScanner!scan'
    $index = $path.IndexOf($marker)
    $relative = ''
    if ($index -ge 0) { $relative = $path.Substring($index + $marker.Length).TrimStart('\','/') }
    $segments = @()
    if (-not [string]::IsNullOrWhiteSpace($relative)) {
        $segments = @($relative -split '[\\/]+' | Where-Object { -not [string]::IsNullOrWhiteSpace($_) })
    }
    if ($segments.Count -eq 0) { Show-Root $DataRoot $Strings; return }
    $network = Complete-ScannerIdentity $DataRoot ([string]$segments[0])
    if ([string]::IsNullOrWhiteSpace($network.target)) { Show-Root $DataRoot $Strings; return }
    if ($segments.Count -eq 1) { Show-Subnet $DataRoot $network.target $Strings; return }
    $device = Complete-ScannerIdentity $DataRoot ([string]$segments[1])
    if ([string]::IsNullOrWhiteSpace($device.ip)) {
        Show-Subnet $DataRoot $network.target $Strings
        return
    }
    Show-Device $DataRoot $network.target $device.ip $Strings
}

$handler = [string]$Salamander.command_handler
$strings = Get-ScannerStrings (Get-HostLocale)
$dataRoot = Get-ScannerDataRoot

if ($handler -eq 'listScan') {
    Show-CurrentLevel $dataRoot $strings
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
        foreach ($adapter in (Get-Adapters $dataRoot)) {
            Start-RecordedScan $dataRoot ([string](Get-ObjectProperty $adapter 'subnet')) $strings $false $true
        }
        foreach ($target in (Get-CustomTargets $dataRoot)) {
            Start-RecordedScan $dataRoot $target $strings $false $true
        }
    }
} elseif ($handler -eq 'openReport') {
    $identity = Complete-ScannerIdentity $dataRoot (Get-InvocationItemId)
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
