# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Review a delivery package in a compact dialog. | The specification is editable with Enter, and the build uses the other panel when it is a safe destination. | https://github.com/KRtkovo-eu-AI/salamander/issues/879 | Grok 4.7 |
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
# Lines starting with # are ignored.
# name: title stored in CONTENTS.txt
# output: folder created in the destination. Relative folders are allowed.
# pattern: regular expression applied to each file name
# required: every match is packaged, and at least one must exist
# unique: exactly one match; several matches are a conflict
# optional: packaged when present. A final word can require an extension.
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
    $output = ([string]$spec.Output).Replace('\', '/').Trim('/')
    $spec.Output = $output
    if ($output.Length -eq 0 -or $output.StartsWith('/') -or $output.Contains('..')) { $spec.Error = 'output' }
    foreach ($segment in $output.Split('/')) {
        if ($segment.Length -eq 0 -or $segment -eq '.' -or $segment.IndexOfAny([char[]]@(':', '*', '?', '"', '<', '>', '|')) -ge 0) {
            $spec.Error = 'output'
        }
    }
    return $spec
}

function Add-DeliveryLongPrefix([string]$Path) {
    if ([string]::IsNullOrEmpty($Path) -or $Path.StartsWith('\\?\')) { return $Path }
    if ($Path.StartsWith('\\')) { return '\\?\UNC\' + $Path.Substring(2) }
    if ($Path.Length -ge 240) { return '\\?\' + $Path }
    return $Path
}

function Remove-DeliveryLongPrefix([string]$Path) {
    if ($Path.StartsWith('\\?\UNC\')) { return '\\' + $Path.Substring(8) }
    if ($Path.StartsWith('\\?\')) { return $Path.Substring(4) }
    return $Path
}

function Get-DeliveryFiles([string]$Root, [int]$Limit) {
    $files = New-Object System.Collections.Generic.List[string]
    $pending = New-Object System.Collections.Generic.Queue[string]
    $pending.Enqueue((Add-DeliveryLongPrefix $Root))
    while ($pending.Count -gt 0 -and $files.Count -le $Limit) {
        $directory = New-Object System.IO.DirectoryInfo($pending.Dequeue())
        foreach ($entry in $directory.EnumerateFileSystemInfos()) {
            if (($entry.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { continue }
            $fullName = Remove-DeliveryLongPrefix $entry.FullName
            $isDirectory = ($entry.Attributes -band [System.IO.FileAttributes]::Directory) -ne 0
            if ($isDirectory) { $pending.Enqueue((Add-DeliveryLongPrefix $fullName)) }
            elseif ($files.Count -le $Limit) { $files.Add($fullName) }
        }
    }
    return $files
}

function Test-DeliveryInside([string]$Parent, [string]$Child) {
    $left = $Parent.TrimEnd('\', '/')
    $right = $Child.TrimEnd('\', '/')
    if ($right.Equals($left, [StringComparison]::OrdinalIgnoreCase)) { return $true }
    return $right.StartsWith($left + '\', [StringComparison]::OrdinalIgnoreCase) -or
        $right.StartsWith($left + '/', [StringComparison]::OrdinalIgnoreCase)
}

function Add-DeliveryControl($Dialog, [string]$Kind, [string]$Id, [string]$Text, [int]$X, [int]$Y, [int]$Width, [int]$Height, [int]$Result = 0, [bool]$Multiline = $false, [bool]$Default = $false) {
    $options = $null
    if ($Default) { $options = @{ styleFlags = 1048576 } }
    $Dialog.AddControl($Kind, $Id, $Text, $false, $false, $Result, @{ x = $X; y = $Y; width = $Width; height = $Height }, $false, $Multiline, $options)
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
        $sourcePath = Add-DeliveryLongPrefix $Source
        $destinationPath = Add-DeliveryLongPrefix $Destination
        $inputStream = [System.IO.File]::Open($sourcePath, [System.IO.FileMode]::Open, [System.IO.FileAccess]::Read, [System.IO.FileShare]::ReadWrite)
        $directory = [System.IO.Path]::GetDirectoryName($destinationPath)
        if (-not [string]::IsNullOrEmpty($directory)) { [void][System.IO.Directory]::CreateDirectory($directory) }
        $outputStream = [System.IO.File]::Create($destinationPath)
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

function Get-DeliveryScope([string]$Root) {
    $limit = 20000
    $context = $Salamander.source_side.Context()
    $empty = New-Object System.Collections.Generic.List[string]
    if ([bool](Get-DeliveryProperty $context 'selectedItemsTruncated')) {
        return @{ Error = 'truncated'; Files = $empty }
    }
    $selected = @((Get-DeliveryProperty $context 'selectedItems')) | Where-Object { $null -ne $_ }
    $found = New-Object System.Collections.Generic.List[string]
    if ($selected.Count -eq 0) {
        foreach ($file in (Get-DeliveryFiles $Root $limit)) { $found.Add($file) }
    } else {
        foreach ($item in $selected) {
            $path = [string](Get-DeliveryProperty $item 'path')
            if ([string]::IsNullOrWhiteSpace($path)) { continue }
            if ([bool](Get-DeliveryProperty $item 'isDirectory')) {
                foreach ($file in (Get-DeliveryFiles $path $limit)) { $found.Add($file) }
            } elseif (Test-Path -LiteralPath $path -PathType Leaf) {
                $found.Add($path)
            }
        }
    }
    $files = New-Object System.Collections.Generic.List[string]
    $seen = @{}
    foreach ($file in $found) {
        $key = $file.ToLowerInvariant()
        if ($seen.ContainsKey($key)) { continue }
        $seen[$key] = $true
        $files.Add($file)
        if ($files.Count -gt $limit) { break }
    }
    $error = ''
    if ($files.Count -gt $limit) { $error = 'limit' }
    return @{ Error = $error; Files = $files }
}

function Get-DeliveryParent([string]$Source, $Strings) {
    $target = [string](Get-DeliveryProperty ($Salamander.target_side.Context()) 'path')
    if (-not [string]::IsNullOrWhiteSpace($target) -and
        (Test-Path -LiteralPath $target -PathType Container) -and
        -not (Test-DeliveryInside $Source $target) -and
        -not (Test-DeliveryInside $target $Source)) {
        return $target
    }
    $picked = $Salamander.ui.PickFolder($Strings.pickFolder, '')
    if (-not [bool](Get-DeliveryProperty $picked 'selected')) { return '' }
    return [string](Get-DeliveryProperty $picked 'path')
}

function Show-DeliveryReview($Strings, [string]$Heading, $Issues, [string[]]$Files, [bool]$OfferBuild) {
    $dialog = $Salamander.ui.Dialog($Strings.title, 420, 168, $false)
    Add-DeliveryControl $dialog 'label' 'intro' $Heading 7 6 406 32
    Add-DeliveryControl $dialog 'listview' 'findings' '' 7 40 406 100
    $dialog.AddColumn('findings', $Strings.scanTitle, 560)
    $count = 0
    foreach ($issue in $Issues) {
        if ($count -ge 160) { break }
        $label = [string]$issue.Text
        if ($issue.Code -eq 'missing') { $label = Format-DeliveryText $Strings.missing @($issue.Text) }
        elseif ($issue.Code -eq 'conflict') { $label = Format-DeliveryText $Strings.conflict @($issue.Text) }
        elseif ($issue.Code -eq 'name') { $label = Format-DeliveryText $Strings.nameRule @($issue.Text) }
        elseif ($issue.Code -eq 'format') { $label = Format-DeliveryText $Strings.formatRule @($issue.Text) }
        [void]$dialog.AddItem('findings', $label, -1)
        $count++
    }
    $listed = 0
    foreach ($file in $Files) {
        if ($count -ge 160) { break }
        if ($Files.Count -gt 30 -and $listed -ge 20) { break }
        [void]$dialog.AddItem('findings', $file, -1)
        $count++
        $listed++
    }
    if ($Files.Count -gt 30 -and $count -lt 180) {
        [void]$dialog.AddItem('findings', (Format-DeliveryText $Strings.moreItems @([string]$Files.Count)), -1)
    }
    if ($OfferBuild) {
        Add-DeliveryControl $dialog 'button' 'build' $Strings.build 267 146 70 14 1 $false $true
        Add-DeliveryControl $dialog 'button' 'close' $Strings.close 343 146 70 14 2
    } else {
        Add-DeliveryControl $dialog 'button' 'close' $Strings.close 343 146 70 14 2 $false $true
    }
    $result = [int]$dialog.Show()
    $dialog.Close()
    return $result
}

if (Test-Path variable:Salamander) {

$strings = Get-DeliveryStrings
if ($Salamander.command_handler -eq 'editSpec') {
    $current = [string]$Salamander.storage.Get('spec', '')
    if ([string]::IsNullOrWhiteSpace($current)) { $current = Get-DefaultDeliverySpec }
    $dialog = $Salamander.ui.Dialog($strings.title, 360, 152, $false)
    Add-DeliveryControl $dialog 'label' 'prompt' $strings.specPrompt 7 6 346 36
    Add-DeliveryControl $dialog 'textbox' 'spec' $current 7 44 346 72 0 $true
    Add-DeliveryControl $dialog 'button' 'save' $strings.save 207 130 70 14 1 $false $true
    Add-DeliveryControl $dialog 'button' 'close' $strings.close 283 130 70 14 2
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
        $stream = [System.IO.File]::OpenRead((Add-DeliveryLongPrefix $full))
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
$scope = Get-DeliveryScope $panel
if ($scope.Error -eq 'truncated') {
    $Salamander.ui.MessageBox($strings.selectionTruncated, $strings.title, 'OK', 'Warning')
    return
}
if ($scope.Error -eq 'limit') {
    $Salamander.ui.MessageBox((Format-DeliveryText $strings.tooMany @('20000')), $strings.title, 'OK', 'Warning')
    return
}
$relative = New-Object System.Collections.Generic.List[string]
foreach ($full in $scope.Files) { $relative.Add((Get-DeliveryRelative $panel $full)) }
$scan = Invoke-DeliveryScan $spec $relative.ToArray()
$blocking = @($scan.Issues | Where-Object { $_.Code -eq 'missing' -or $_.Code -eq 'conflict' -or $_.Code -eq 'name' -or $_.Code -eq 'format' })
if ($scan.Files.Count -eq 0 -and $blocking.Count -eq 0) {
    $Salamander.ui.MessageBox($strings.nothingToCopy, $strings.title, 'OK', 'Information')
    return
}
$counts = Format-DeliveryText $strings.scanSummary @([string]$scan.Files.Count, [string]$blocking.Count)
if ($Salamander.command_handler -eq 'scan' -or $blocking.Count -gt 0) {
    $heading = $counts
    if ($Salamander.command_handler -eq 'build') { $heading = $strings.buildRefused + "`n" + $counts }
    [void](Show-DeliveryReview $strings $heading $scan.Issues $scan.Files.ToArray() $false)
    return
}
$parent = Get-DeliveryParent $panel $strings
if ([string]::IsNullOrWhiteSpace($parent)) { return }
$destination = Join-Path $parent (([string]$spec.Output).Replace('/', '\'))
if (Test-Path -LiteralPath $destination) {
    $existing = @(Get-ChildItem -LiteralPath $destination -Force -ErrorAction SilentlyContinue)
    if ($existing.Count -gt 0) {
        $Salamander.ui.MessageBox($strings.destinationExists, $strings.title, 'OK', 'Warning')
        return
    }
}
$heading = Format-DeliveryText $strings.summary @($panel, $destination, [string]$scan.Files.Count, [string]$blocking.Count)
if ((Show-DeliveryReview $strings $heading $scan.Issues $scan.Files.ToArray() $true) -ne 1) { return }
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
        $length = (New-Object System.IO.FileInfo (Add-DeliveryLongPrefix $target)).Length
        $sourceLength = (New-Object System.IO.FileInfo (Add-DeliveryLongPrefix $source)).Length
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
