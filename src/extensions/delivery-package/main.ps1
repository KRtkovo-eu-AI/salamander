# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Review a delivery specification before writing checksums. | Omissions and conflicts are reported, and the manifest is written only after every file lands. | https://github.com/KRtkovo-eu-AI/salamander/issues/879 | Grok 4.7 |

Set-StrictMode -Version 2.0

function Get-DeliveryProperty($Object, [string]$Name) {
    if ($null -eq $Object) { return $null }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function Format-DeliveryText([string]$Template, [string[]]$Values) {
    $text = $Template
    for ($index = 0; $index -lt $Values.Count; $index++) {
        $text = $text.Replace('{' + $index + '}', [string]$Values[$index])
    }
    return $text
}

function Get-DeliveryStrings {
    $locale = ''
    try {
        $language = $Salamander.application.Language()
        $locale = [string](Get-DeliveryProperty $language 'locale')
    } catch { $locale = '' }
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
            return (Get-Content -LiteralPath $path -Raw -Encoding UTF8 | ConvertFrom-Json).strings
        }
    }
    throw 'The English localization resource is missing.'
}

function Get-DefaultDeliverySpec {
    return @"
name: handoff
output: handoff
pattern: ^[A-Za-z0-9._ -]+$
required: README.md
unique: LICENSE.txt
optional: *.pdf pdf
"@
}

function Convert-DeliveryGlob([string]$Pattern) {
    $escaped = [Regex]::Escape($Pattern).Replace('\*', '.*').Replace('\?', '.')
    return '^' + $escaped + '$'
}

function Test-DeliveryRuleMatch([string]$Relative, [string]$Glob) {
    $normal = $Relative.Replace('\', '/')
    $name = [System.IO.Path]::GetFileName($normal)
    $regex = Convert-DeliveryGlob $Glob
    if ($Glob.IndexOf('/') -ge 0 -or $Glob.IndexOf('\') -ge 0) {
        return [Regex]::IsMatch($normal, $regex, [Text.RegularExpressions.RegexOptions]::IgnoreCase)
    }
    return [Regex]::IsMatch($name, $regex, [Text.RegularExpressions.RegexOptions]::IgnoreCase)
}

function Read-DeliverySpec([string]$Text) {
    $spec = @{
        Name = 'package'
        Output = 'package'
        Pattern = ''
        Rules = (New-Object System.Collections.Generic.List[object])
        Error = ''
    }
    $lineNumber = 0
    foreach ($raw in ($Text -split "`r`n|`n|`r")) {
        $lineNumber++
        $line = $raw.Trim()
        if ($line.Length -eq 0 -or $line.StartsWith('#')) { continue }
        $split = $line.IndexOf(':')
        if ($split -le 0) { $spec.Error = [string]$lineNumber; return $spec }
        $key = $line.Substring(0, $split).Trim().ToLowerInvariant()
        $value = $line.Substring($split + 1).Trim()
        if ($key -eq 'name') { $spec.Name = $value; continue }
        if ($key -eq 'output') { $spec.Output = $value; continue }
        if ($key -eq 'pattern') {
            try { [void][Regex]::new($value) } catch { $spec.Error = [string]$lineNumber; return $spec }
            $spec.Pattern = $value
            continue
        }
        if ($key -ne 'required' -and $key -ne 'unique' -and $key -ne 'optional') {
            $spec.Error = [string]$lineNumber
            return $spec
        }
        $format = ''
        $glob = $value
        $space = $value.LastIndexOf(' ')
        if ($space -gt 0 -and $value.Substring($space + 1).IndexOfAny([char[]]@('*', '?', '.', '/', '\')) -lt 0) {
            $format = $value.Substring($space + 1)
            $glob = $value.Substring(0, $space).Trim()
        }
        if ([string]::IsNullOrWhiteSpace($glob)) { $spec.Error = [string]$lineNumber; return $spec }
        $spec.Rules.Add(@{ Kind = $key; Glob = $glob; Format = $format.TrimStart('.').ToLowerInvariant() })
    }
    if ($spec.Rules.Count -eq 0) { $spec.Error = '0' }
    $output = [string]$spec.Output
    if ($output.Length -eq 0 -or $output -eq '.' -or $output -eq '..' -or $output.IndexOfAny([char[]]@('\', '/', ':', '*', '?', '"', '<', '>', '|')) -ge 0) {
        $spec.Error = 'output'
    }
    return $spec
}

function Get-DeliveryFiles([string]$Root) {
    $files = New-Object System.Collections.Generic.List[string]
    $pending = New-Object System.Collections.Generic.Queue[string]
    $pending.Enqueue($Root)
    while ($pending.Count -gt 0 -and $files.Count -lt 2000) {
        $directory = New-Object System.IO.DirectoryInfo($pending.Dequeue())
        foreach ($entry in $directory.EnumerateFileSystemInfos()) {
            if (($entry.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { continue }
            $isDirectory = ($entry.Attributes -band [System.IO.FileAttributes]::Directory) -ne 0
            if ($isDirectory) { $pending.Enqueue($entry.FullName) }
            elseif ($files.Count -lt 2000) { $files.Add($entry.FullName) }
        }
    }
    return $files
}

function Get-DeliveryRelative([string]$Root, [string]$Path) {
    $prefix = $Root.TrimEnd('\', '/')
    if ($Path.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) {
        $relative = $Path.Substring($prefix.Length).TrimStart('\', '/')
        return $relative.Replace('\', '/')
    }
    return [System.IO.Path]::GetFileName($Path)
}

function Invoke-DeliveryScan($Spec, [string[]]$RelativePaths) {
    $selected = New-Object System.Collections.Generic.List[string]
    $issues = New-Object System.Collections.Generic.List[object]
    $chosen = @{}
    foreach ($rule in $Spec.Rules) {
        $matches = New-Object System.Collections.Generic.List[string]
        foreach ($relative in $RelativePaths) {
            if (Test-DeliveryRuleMatch $relative $rule.Glob) { $matches.Add($relative) }
        }
        if ($rule.Kind -eq 'required' -and $matches.Count -eq 0) {
            $issues.Add(@{ Code = 'missing'; Text = $rule.Glob })
        }
        if ($rule.Kind -eq 'unique' -and $matches.Count -eq 0) {
            $issues.Add(@{ Code = 'missing'; Text = $rule.Glob })
        }
        if ($rule.Kind -eq 'unique' -and $matches.Count -gt 1) {
            $issues.Add(@{ Code = 'conflict'; Text = $rule.Glob })
            continue
        }
        foreach ($relative in $matches) {
            $name = [System.IO.Path]::GetFileName($relative.Replace('/', '\'))
            if (-not [string]::IsNullOrEmpty($Spec.Pattern) -and -not [Regex]::IsMatch($name, [string]$Spec.Pattern)) {
                $issues.Add(@{ Code = 'name'; Text = $relative })
                continue
            }
            if (-not [string]::IsNullOrEmpty($rule.Format)) {
                $extension = [System.IO.Path]::GetExtension($name).TrimStart('.').ToLowerInvariant()
                if ($extension -ne $rule.Format) {
                    $issues.Add(@{ Code = 'format'; Text = $relative })
                    continue
                }
            }
            if (-not $chosen.ContainsKey($relative)) {
                $chosen[$relative] = $true
                $selected.Add($relative)
            }
        }
    }
    return @{ Files = $selected; Issues = $issues }
}

function Copy-DeliveryFile([string]$Source, [string]$Destination, $Progress, [string]$Label) {
    $inputStream = $null
    $outputStream = $null
    $crypto = $null
    $sha = $null
    try {
        $sha = [System.Security.Cryptography.SHA256]::Create()
        $inputStream = [System.IO.File]::Open($Source, [System.IO.FileMode]::Open, [System.IO.FileAccess]::Read, [System.IO.FileShare]::ReadWrite)
        $directory = [System.IO.Path]::GetDirectoryName($Destination)
        if (-not [string]::IsNullOrEmpty($directory)) { [void][System.IO.Directory]::CreateDirectory($directory) }
        $outputStream = [System.IO.File]::Create($Destination)
        $crypto = New-Object System.Security.Cryptography.CryptoStream(
            $outputStream, $sha, [System.Security.Cryptography.CryptoStreamMode]::Write)
        $buffer = New-Object byte[] 65536
        $sent = [int64]0
        while (($count = $inputStream.Read($buffer, 0, $buffer.Length)) -gt 0) {
            if ($Progress.IsCancelled() -eq $true) { return '' }
            $crypto.Write($buffer, 0, $count)
            $sent += $count
            $percent = 0
            if ($inputStream.Length -gt 0) { $percent = [int](($sent * 100) / $inputStream.Length) }
            if ($Progress.Update($percent, 100, $Label) -ne $true) { return '' }
        }
        $crypto.FlushFinalBlock()
        return ([BitConverter]::ToString($sha.Hash)).Replace('-', '').ToLowerInvariant()
    } finally {
        if ($null -ne $crypto) { $crypto.Dispose() }
        elseif ($null -ne $outputStream) { $outputStream.Dispose() }
        if ($null -ne $inputStream) { $inputStream.Dispose() }
        if ($null -ne $sha) { $sha.Dispose() }
    }
}

function Get-DeliveryPanelPath {
    $context = $Salamander.source_side.Context()
    return [string](Get-DeliveryProperty $context 'path')
}

function Show-DeliveryIssues($Strings, $Issues, [string[]]$Files) {
    $dialog = $Salamander.ui.Dialog($Strings.title, 520, 360, $true)
    $dialog.AddListView('findings')
    $dialog.AddColumn('findings', $Strings.scanTitle, 480)
    foreach ($issue in $Issues) {
        $label = $issue.Text
        if ($issue.Code -eq 'missing') { $label = Format-DeliveryText $Strings.missing @($issue.Text) }
        elseif ($issue.Code -eq 'conflict') { $label = Format-DeliveryText $Strings.conflict @($issue.Text) }
        elseif ($issue.Code -eq 'name') { $label = Format-DeliveryText $Strings.nameRule @($issue.Text) }
        elseif ($issue.Code -eq 'format') { $label = Format-DeliveryText $Strings.formatRule @($issue.Text) }
        [void]$dialog.AddItem('findings', $label, -1)
    }
    foreach ($file in $Files) { [void]$dialog.AddItem('findings', $file, -1) }
    $dialog.AddButton('close', $Strings.close, 1, $false)
    [void]$dialog.Show()
    $dialog.Close()
}

if (Test-Path variable:Salamander) {

$strings = Get-DeliveryStrings
if ($Salamander.command_handler -eq 'editSpec') {
    $current = [string]$Salamander.storage.Get('spec', '')
    if ([string]::IsNullOrWhiteSpace($current)) { $current = Get-DefaultDeliverySpec }
    $dialog = $Salamander.ui.Dialog($strings.title, 520, 360, $true)
    $dialog.AddLabel('prompt', $strings.specPrompt)
    $dialog.AddTextBox('spec', $current, $false, $true)
    $dialog.AddButton('save', $strings.save, 1, $false)
    $dialog.AddButton('close', $strings.close, 2, $false)
    if ([int]$dialog.Show() -eq 1) {
        $text = [string](Get-DeliveryProperty ($dialog.Get('spec')) 'text')
        $parsed = Read-DeliverySpec $text
        if (-not [string]::IsNullOrEmpty($parsed.Error)) {
            $dialog.Close()
            $Salamander.ui.MessageBox((Format-DeliveryText $strings.specInvalid @($parsed.Error)), $strings.title, 'OK', 'Warning')
            return
        }
        $Salamander.storage.Set('spec', $text)
        $dialog.Close()
        $Salamander.ui.MessageBox($strings.specSaved, $strings.title, 'OK', 'Information')
        return
    }
    $dialog.Close()
    return
}

function Get-StoredDeliverySpec($Strings) {
    $text = [string]$Salamander.storage.Get('spec', '')
    if ([string]::IsNullOrWhiteSpace($text)) { $text = Get-DefaultDeliverySpec }
    $parsed = Read-DeliverySpec $text
    if (-not [string]::IsNullOrEmpty($parsed.Error)) {
        $Salamander.ui.MessageBox((Format-DeliveryText $Strings.specInvalid @($parsed.Error)), $Strings.title, 'OK', 'Warning')
        return $null
    }
    return $parsed
}

$panel = Get-DeliveryPanelPath
if ([string]::IsNullOrWhiteSpace($panel) -or -not (Test-Path -LiteralPath $panel -PathType Container)) {
    $Salamander.ui.MessageBox($strings.needFolder, $strings.title, 'OK', 'Information')
    return
}

if ($Salamander.command_handler -eq 'verify') {
    $manifest = Join-Path $panel 'CONTENTS.txt'
    $focused = Get-DeliveryProperty (Get-DeliveryProperty ($Salamander.source_side.Context()) 'focusedItem') 'path'
    if (-not [string]::IsNullOrWhiteSpace([string]$focused) -and [System.IO.Path]::GetFileName([string]$focused) -eq 'CONTENTS.txt') {
        $manifest = [string]$focused
    }
    if (-not (Test-Path -LiteralPath $manifest -PathType Leaf)) {
        $Salamander.ui.MessageBox($strings.verifyMissing, $strings.title, 'OK', 'Warning')
        return
    }
    $root = [System.IO.Path]::GetDirectoryName($manifest)
    $mismatches = New-Object System.Collections.Generic.List[string]
    foreach ($raw in [System.IO.File]::ReadAllLines($manifest)) {
        $line = $raw.Trim()
        if ($line.Length -eq 0 -or $line.StartsWith('#')) { continue }
        $parts = $line.Split("`t")
        if ($parts.Length -lt 2) { $mismatches.Add($line); continue }
        $relative = $parts[0]
        $expected = $parts[1].ToLowerInvariant()
        $full = Join-Path $root ($relative.Replace('/', '\'))
        if (-not (Test-Path -LiteralPath $full -PathType Leaf)) { $mismatches.Add($relative); continue }
        $sha = [System.Security.Cryptography.SHA256]::Create()
        $stream = [System.IO.File]::OpenRead($full)
        try { $actual = ([BitConverter]::ToString($sha.ComputeHash($stream))).Replace('-', '').ToLowerInvariant() }
        finally { $stream.Dispose(); $sha.Dispose() }
        if ($actual -ne $expected) { $mismatches.Add($relative) }
    }
    if ($mismatches.Count -eq 0) {
        $Salamander.ui.MessageBox($strings.verifyOk, $strings.title, 'OK', 'Information')
    } else {
        $Salamander.ui.MessageBox((Format-DeliveryText $strings.verifyMismatch @(($mismatches -join "`n"))), $strings.title, 'OK', 'Warning')
    }
    return
}

if ($Salamander.command_handler -ne 'scan' -and $Salamander.command_handler -ne 'build') { return }

$spec = Get-StoredDeliverySpec $strings
if ($null -eq $spec) { return }
$paths = Get-DeliveryFiles $panel
$relative = New-Object System.Collections.Generic.List[string]
foreach ($full in $paths) { $relative.Add((Get-DeliveryRelative $panel $full)) }
$scan = Invoke-DeliveryScan $spec $relative.ToArray()
$blocking = @($scan.Issues | Where-Object { $_.Code -eq 'missing' -or $_.Code -eq 'conflict' -or $_.Code -eq 'name' -or $_.Code -eq 'format' })
if ($scan.Files.Count -eq 0 -and $blocking.Count -eq 0) {
    $Salamander.ui.MessageBox($strings.nothingToCopy, $strings.title, 'OK', 'Information')
    return
}
if ($Salamander.command_handler -eq 'scan' -or $blocking.Count -gt 0) {
    Show-DeliveryIssues $strings $scan.Issues $scan.Files.ToArray()
    if ($Salamander.command_handler -eq 'build') {
        $Salamander.ui.MessageBox($strings.buildRefused, $strings.title, 'OK', 'Warning')
    }
    return
}
$review = $Salamander.ui.Dialog($strings.title, 520, 360, $true)
$review.AddListView('files')
$review.AddColumn('files', $strings.ready, 480)
foreach ($file in $scan.Files) { [void]$review.AddItem('files', $file, -1) }
$review.AddButton('build', $strings.build, 1, $false)
$review.AddButton('close', $strings.close, 2, $false)
if ([int]$review.Show() -ne 1) { $review.Close(); return }
$review.Close()

$picked = $Salamander.ui.PickFolder($strings.pickFolder, '')
if (-not [bool](Get-DeliveryProperty $picked 'selected')) { return }
$parent = [string](Get-DeliveryProperty $picked 'path')
$destination = Join-Path $parent ([string]$spec.Output)
if (Test-Path -LiteralPath $destination) {
    $existing = @(Get-ChildItem -LiteralPath $destination -Force -ErrorAction SilentlyContinue)
    if ($existing.Count -gt 0) {
        $Salamander.ui.MessageBox($strings.destinationExists, $strings.title, 'OK', 'Warning')
        return
    }
}
[void][System.IO.Directory]::CreateDirectory($destination)
$progress = $Salamander.ui.Progress($strings.title, 100, $false, $true, $true, -1)
$records = New-Object System.Collections.Generic.List[string]
$failed = $false
try {
    foreach ($item in $scan.Files) {
        $source = Join-Path $panel ($item.Replace('/', '\'))
        $target = Join-Path $destination ($item.Replace('/', '\'))
        $hash = Copy-DeliveryFile $source $target $progress (Format-DeliveryText $strings.building @($item))
        if ([string]::IsNullOrEmpty($hash)) {
            $failed = $true
            if (Test-Path -LiteralPath $target) { Remove-Item -LiteralPath $target -Force }
            break
        }
        $length = (Get-Item -LiteralPath $target).Length
        $sourceLength = (Get-Item -LiteralPath $source).Length
        if ($length -ne $sourceLength) {
            $failed = $true
            Remove-Item -LiteralPath $target -Force
            break
        }
        $records.Add($item + "`t" + $hash)
    }
    if (-not $failed) {
        $header = @(
            '# Open Samandarin delivery package',
            '# name: ' + $spec.Name,
            '# Verify this folder with the Verify delivery package command.',
            ''
        )
        $encoding = New-Object System.Text.UTF8Encoding $false
        [System.IO.File]::WriteAllLines((Join-Path $destination 'CONTENTS.txt'), ($header + $records.ToArray()), $encoding)
    }
} finally {
    $progress.Close()
}
if ($failed) {
    $Salamander.ui.MessageBox($strings.incomplete, $strings.title, 'OK', 'Warning')
    return
}
$Salamander.ui.MessageBox((Format-DeliveryText $strings.manifestWritten @($destination)), $strings.title, 'OK', 'Information')

}
