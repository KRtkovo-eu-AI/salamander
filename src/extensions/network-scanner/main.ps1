# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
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
    $network = Read-JsonFile (Join-Path $DataRoot 'networks.json')
    $detected = [string](Get-ObjectProperty $network 'subnet')
    if ((Get-TargetKey $detected) -eq $Key) { return $detected }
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
    [void]$Salamander.file_system.AddItems($Items)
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
    param([string]$DataRoot, [string]$Target, $Strings)
    if (-not (Test-ScannerHostPresent)) { Show-HostMissing $Strings; return }
    if ([string]::IsNullOrWhiteSpace($Target)) {
        Show-ScannerMessage ([string]$Strings.strings.selectNetwork) $Strings 'Warning'
        return
    }
    $result = Invoke-ScannerHost -ArgumentList (@('scan','--data',$DataRoot,'--target',$Target,'--quick')) -WaitMs 800
    if ($null -eq $result) { Show-HostMissing $Strings; return }
    if ($result.running) { return }
    if ([int]$result.exitCode -eq 3) {
        Show-ScannerMessage ([string]$Strings.strings.alreadyRunning) $Strings 'Information'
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
        $network = Read-JsonFile (Join-Path $DataRoot 'networks.json')
        $detected = [string](Get-ObjectProperty $network 'subnet')
        if (-not [string]::IsNullOrWhiteSpace($detected)) { [void]$known.Add($detected) }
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

function Show-Root {
    param([string]$DataRoot, $Strings)
    if (Test-ScannerHostPresent) {
        [void](Invoke-ScannerHost -ArgumentList @('detect','--data',$DataRoot) -WaitMs 15000)
    }
    $network = Read-JsonFile (Join-Path $DataRoot 'networks.json')
    $detected = [string](Get-ObjectProperty $network 'subnet')
    $items = New-Object System.Collections.Generic.List[object]
    if (-not [string]::IsNullOrWhiteSpace($detected)) {
        $detailParts = New-Object System.Collections.Generic.List[string]
        $localIp = [string](Get-ObjectProperty $network 'localIp')
        $gateway = [string](Get-ObjectProperty $network 'gateway')
        $adapter = [string](Get-ObjectProperty $network 'adapter')
        if (-not [string]::IsNullOrWhiteSpace($localIp)) {
            $detailParts.Add([string]$Strings.strings.localAddress + ': ' + $localIp)
        }
        if (-not [string]::IsNullOrWhiteSpace($gateway)) {
            $detailParts.Add([string]$Strings.strings.gateway + ': ' + $gateway)
        }
        if (-not [string]::IsNullOrWhiteSpace($adapter)) { $detailParts.Add($adapter) }
        $networkId = New-NetworkItemId $detected
        if (-not [string]::IsNullOrWhiteSpace($networkId)) {
        $items.Add((New-ScanItem -Id $networkId `
            -Name (ConvertTo-PanelName $detected $detected) -Directory $true `
            -Address $detected -Kind ([string](Get-ObjectProperty $network 'interface')) `
            -Detail ($detailParts -join ' · ')))
        }
    }
    foreach ($target in (Get-CustomTargets $DataRoot)) {
        if ($target -eq $detected) { continue }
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
        $items.Add((New-ScanItem -Id $deviceId `
            -Name $name -Directory $true -Address $ip `
            -Kind ([string](Get-ObjectProperty $device 'type')) -Detail $detail))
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
}
