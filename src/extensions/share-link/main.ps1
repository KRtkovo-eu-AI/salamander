# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Share one confirmed file and show its link as a QR code. | Uploads stay explicit, cancellable, and silent when the service does not return a link. | https://github.com/KRtkovo-eu-AI/salamander/issues/878 | Grok 4.7 |

Set-StrictMode -Version 2.0
. (Join-Path $PSScriptRoot 'qr.ps1')

function Get-ShareProperty($Object, [string]$Name) {
    if ($null -eq $Object) { return $null }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function Format-ShareText([string]$Template, [string[]]$Values) {
    $text = $Template
    for ($index = 0; $index -lt $Values.Count; $index++) {
        $text = $text.Replace('{' + $index + '}', [string]$Values[$index])
    }
    return $text
}

function Get-ShareStrings {
    $locale = ''
    try {
        $language = $Salamander.application.Language()
        $locale = [string](Get-ShareProperty $language 'locale')
    } catch {
        $locale = ''
    }
    $candidates = New-Object System.Collections.Generic.List[string]
    if (-not [string]::IsNullOrWhiteSpace($locale)) {
        $candidates.Add($locale)
        $primary = ($locale -split '-')[0]
        if ($primary -ne $locale) { $candidates.Add($primary) }
    }
    $candidates.Add('en')
    foreach ($candidate in $candidates) {
        $path = Join-Path $PSScriptRoot "locales\$candidate.json"
        if (Test-Path -LiteralPath $path -PathType Leaf) {
            $document = Get-Content -LiteralPath $path -Raw -Encoding UTF8 | ConvertFrom-Json
            return $document.strings
        }
    }
    throw 'The English localization resource is missing.'
}

function Test-ShareHttps([string]$Value) {
    if ([string]::IsNullOrWhiteSpace($Value)) { return $false }
    try { $uri = [Uri]$Value.Trim() } catch { return $false }
    if ($uri.Scheme -ne 'https' -or [string]::IsNullOrEmpty($uri.Host)) { return $false }
    if (-not [string]::IsNullOrEmpty($uri.UserInfo)) { return $false }
    return $true
}

function Add-ShareLongPrefix([string]$Path) {
    if ([string]::IsNullOrEmpty($Path) -or $Path.StartsWith('\\?\')) { return $Path }
    if ($Path.StartsWith('\\')) { return '\\?\UNC\' + $Path.Substring(2) }
    if ($Path.Length -ge 240) { return '\\?\' + $Path }
    return $Path
}

function Get-ShareFile($Strings) {
    $context = $Salamander.source_side.Context()
    $selected = @(Get-ShareProperty $context 'selectedItems') | Where-Object { $null -ne $_ }
    $truncated = [bool](Get-ShareProperty $context 'selectedItemsTruncated')
    $selectedCount = 0
    $countValue = Get-ShareProperty $context 'selectedCount'
    if ($null -ne $countValue) { $selectedCount = [int]$countValue }
    if ($truncated -or $selected.Count -gt 1 -or $selectedCount -gt 1) {
        $Salamander.ui.MessageBox($Strings.needOneFile, $Strings.title, 'OK', 'Warning')
        return $null
    }
    $item = $null
    if ($selected.Count -eq 1) { $item = $selected[0] }
    else { $item = Get-ShareProperty $context 'focusedItem' }
    if ($null -eq $item) {
        $Salamander.ui.MessageBox($Strings.needFile, $Strings.title, 'OK', 'Information')
        return $null
    }
    if ([bool](Get-ShareProperty $item 'isDirectory')) {
        $Salamander.ui.MessageBox($Strings.foldersNotShared, $Strings.title, 'OK', 'Warning')
        return $null
    }
    $path = [string](Get-ShareProperty $item 'path')
    if ([string]::IsNullOrWhiteSpace($path)) {
        $Salamander.ui.MessageBox($Strings.needFile, $Strings.title, 'OK', 'Information')
        return $null
    }
    return $path
}

function Save-ShareSettings($Strings) {
    $current = [string]$Salamander.storage.Get('endpoint', '')
    $endpointBox = $Salamander.ui.InputBox($Strings.endpointPrompt, $Strings.title, $current)
    if (-not [bool](Get-ShareProperty $endpointBox 'accepted')) { return $false }
    $endpoint = ([string](Get-ShareProperty $endpointBox 'value')).Trim()
    if (-not (Test-ShareHttps $endpoint)) {
        $Salamander.ui.MessageBox($Strings.endpointInvalid, $Strings.title, 'OK', 'Warning')
        return $false
    }
    $tokenBox = $Salamander.ui.InputBox($Strings.tokenPrompt, $Strings.title, '')
    if (-not [bool](Get-ShareProperty $tokenBox 'accepted')) { return $false }
    $token = [string](Get-ShareProperty $tokenBox 'value')
    $Salamander.storage.Set('endpoint', $endpoint)
    $Salamander.storage.Set('token', $token.Trim())
    $Salamander.ui.MessageBox($Strings.configureSaved, $Strings.title, 'OK', 'Information')
    return $true
}

function Get-ShareUrl([string]$Body) {
    if ([string]::IsNullOrWhiteSpace($Body)) { return '' }
    $trimmed = $Body.Trim()
    if ($trimmed.Length -gt 65536) { $trimmed = $trimmed.Substring(0, 65536) }
    try {
        $parsed = $trimmed | ConvertFrom-Json
        $value = [string](Get-ShareProperty $parsed 'url')
        if (Test-ShareHttps $value) { return $value.Trim() }
    } catch {
    }
    if ($trimmed.StartsWith('https://') -and $trimmed.IndexOfAny([char[]]@(' ', "`n", "`r", "`t")) -lt 0 -and (Test-ShareHttps $trimmed)) {
        return $trimmed
    }
    return ''
}

function Send-ShareFile([string]$Path, [string]$Endpoint, [string]$Token, [string]$Name, $Progress, $Strings) {
    $file = $null
    $output = $null
    $response = $null
    try {
        $file = [System.IO.File]::Open(
            (Add-ShareLongPrefix $Path),
            [System.IO.FileMode]::Open,
            [System.IO.FileAccess]::Read,
            [System.IO.FileShare]::ReadWrite)
        $request = [System.Net.HttpWebRequest]::Create($Endpoint)
        $request.Method = 'POST'
        $request.AllowWriteStreamBuffering = $false
        $request.ContentLength = $file.Length
        $request.ContentType = 'application/octet-stream'
        $request.Timeout = 3600000
        $request.ReadWriteTimeout = 3600000
        if (-not [string]::IsNullOrEmpty($Token)) {
            $request.Headers['Authorization'] = 'Bearer ' + $Token
        }
        $request.Headers['X-File-Name'] = [Uri]::EscapeDataString($Name)
        $output = $request.GetRequestStream()
        $buffer = New-Object byte[] 65536
        $sent = [int64]0
        while (($count = $file.Read($buffer, 0, $buffer.Length)) -gt 0) {
            $percent = 0
            if ($file.Length -gt 0) { $percent = [int](($sent * 100) / $file.Length) }
            $continued = $Progress.Update($percent, 100, (Format-ShareText $Strings.uploading @($Name)))
            if ($continued -ne $true) { return @{ Cancelled = $true; Error = '' ; Body = '' } }
            $output.Write($buffer, 0, $count)
            $sent += $count
        }
        $output.Close()
        $output = $null
        $response = $request.GetResponse()
        $reader = New-Object System.IO.StreamReader($response.GetResponseStream())
        $body = $reader.ReadToEnd()
        $reader.Close()
        return @{ Cancelled = $false; Error = ''; Body = $body }
    } catch {
        return @{ Cancelled = $false; Error = $_.Exception.Message; Body = '' }
    } finally {
        if ($null -ne $output) { $output.Close() }
        if ($null -ne $response) { $response.Close() }
        if ($null -ne $file) { $file.Close() }
    }
}

function Show-ShareQr([string]$Url, $Strings) {
    try {
        $symbol = Get-QrMatrix $Url
        $bytes = Get-QrBitmap $symbol.Matrix
        $path = Join-Path ([System.IO.Path]::GetTempPath()) ('share-link-' + [Guid]::NewGuid().ToString('n') + '.bmp')
        [System.IO.File]::WriteAllBytes($path, $bytes)
        $opened = $Salamander.ui.Viewer($path, @{ renderer = 'auto'; title = [string]$Strings.qrSaved })
        if (-not $opened) {
            $Salamander.ui.MessageBox((Format-ShareText $Strings.qrFailed @($path)), $Strings.title, 'OK', 'Warning')
        }
    } catch {
        $Salamander.ui.MessageBox($Strings.qrTooLong, $Strings.title, 'OK', 'Warning')
    }
}

$strings = Get-ShareStrings
if ($Salamander.command_handler -eq 'configure') {
    [void](Save-ShareSettings $strings)
    return
}

if ($Salamander.command_handler -eq 'showQr') {
    $last = [string]$Salamander.storage.Get('lastUrl', '')
    if (-not (Test-ShareHttps $last)) {
        $Salamander.ui.MessageBox($strings.lastMissing, $strings.title, 'OK', 'Information')
        return
    }
    Show-ShareQr $last $strings
    return
}

if ($Salamander.command_handler -ne 'share') { return }

$path = Get-ShareFile $strings
if ([string]::IsNullOrEmpty($path)) { return }
$endpoint = [string]$Salamander.storage.Get('endpoint', '')
if (-not (Test-ShareHttps $endpoint)) {
    if (-not (Save-ShareSettings $strings)) { return }
    $endpoint = [string]$Salamander.storage.Get('endpoint', '')
    if (-not (Test-ShareHttps $endpoint)) { return }
}
$token = [string]$Salamander.storage.Get('token', '')
$confirmation = Format-ShareText $strings.confirm @($path, $endpoint)
$answer = $Salamander.ui.MessageBox($confirmation, $strings.title, 'yesNo', 'Question')
if ([int]$answer -ne 6) { return }

$name = [System.IO.Path]::GetFileName($path)
$progress = $Salamander.ui.Progress($strings.title, 100, $false, $true, $true, -1)
$upload = $null
try {
    $upload = Send-ShareFile $path $endpoint $token $name $progress $strings
} finally {
    $progress.Close()
}
if ($null -eq $upload -or $upload.Cancelled) {
    $Salamander.ui.MessageBox($strings.cancelled, $strings.title, 'OK', 'Warning')
    return
}
if (-not [string]::IsNullOrEmpty($upload.Error)) {
    $Salamander.ui.MessageBox((Format-ShareText $strings.failedNoLink @($upload.Error)), $strings.title, 'OK', 'Error')
    return
}
$url = Get-ShareUrl $upload.Body
if (-not (Test-ShareHttps $url)) {
    $Salamander.ui.MessageBox($strings.responseNoLink, $strings.title, 'OK', 'Error')
    return
}
$Salamander.storage.Set('lastUrl', $url)
$dialog = $Salamander.ui.Dialog($strings.title, 460, 180, $false)
$dialog.AddLabel('caption', $strings.success)
$dialog.AddTextBox('url', $url, $true, $true)
$dialog.AddButton('copy', $strings.copyLink, 1, $false)
$dialog.AddButton('close', $strings.close, 2, $false)
$result = [int]$dialog.Show()
$dialog.Close()
if ($result -eq 1) {
    [void]$Salamander.clipboard.CopyText($url, $false)
    $Salamander.ui.MessageBox($strings.copied, $strings.title, 'OK', 'Information')
}
Show-ShareQr $url $strings
