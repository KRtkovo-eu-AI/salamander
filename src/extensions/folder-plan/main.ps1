# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-02 | Finish a folder plan in compact dialogs. | The review hugs its list, Enter edits rules, and every pending file moves before the window returns. | https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |
# | 2026-12-02 | Preview a folder plan before native moves. | Conflicts stay unmoved, and an interrupted move can be reconciled without deleting leftovers. | https://github.com/KRtkovo-eu-AI/salamander/issues/883 | Grok 4.7 |

Set-StrictMode -Version 2.0

function Get-PlanProperty($Object, [string]$Name) {
    if ($null -eq $Object) { return $null }
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) { return $null }
    return $property.Value
}

function Format-PlanText([string]$Template, [string[]]$Values) {
    $text = $Template
    for ($index = 0; $index -lt $Values.Count; $index++) {
        $text = $text.Replace('{' + $index + '}', [string]$Values[$index])
    }
    return $text
}

function Get-PlanStrings {
    $locale = ''
    try {
        $language = $Salamander.application.Language()
        $locale = [string](Get-PlanProperty $language 'locale')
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

function Get-DefaultPlanRules {
    return @"
*.jpg=Photos
*.jpeg=Photos
*.png=Photos
*.pdf=Documents
*.docx=Documents
"@
}

function Read-PlanRules([string]$Text) {
    $rules = New-Object System.Collections.Generic.List[object]
    $errorLine = ''
    $lineNumber = 0
    foreach ($raw in ($Text -split "`r`n|`n|`r")) {
        $lineNumber++
        $line = $raw.Trim()
        if ($line.Length -eq 0 -or $line.StartsWith('#')) { continue }
        $split = $line.IndexOf('=')
        if ($split -le 0) { $errorLine = [string]$lineNumber; break }
        $glob = $line.Substring(0, $split).Trim()
        $folder = $line.Substring($split + 1).Trim().Replace('\', '/').Trim('/')
        if ($glob.Length -eq 0 -or $folder.Length -eq 0 -or $folder.StartsWith('/') -or $folder.Contains('..')) {
            $errorLine = [string]$lineNumber
            break
        }
        foreach ($segment in $folder.Split('/')) {
            if ($segment.Length -eq 0 -or $segment -eq '.' -or $segment.IndexOfAny([char[]]@(':', '*', '?', '"', '<', '>', '|')) -ge 0) {
                $errorLine = [string]$lineNumber
                break
            }
        }
        if ($errorLine.Length -gt 0) { break }
        $rules.Add(@{ Glob = $glob; Folder = $folder })
    }
    return @{ Rules = $rules; Error = $errorLine }
}

function Test-PlanMatch([string]$Relative, [string]$Glob) {
    $normal = $Relative.Replace('\', '/')
    $name = [System.IO.Path]::GetFileName($normal)
    $pattern = New-Object System.Management.Automation.WildcardPattern($Glob, 'IgnoreCase')
    if ($Glob.IndexOf('/') -ge 0 -or $Glob.IndexOf('\') -ge 0) { return $pattern.IsMatch($normal) }
    return $pattern.IsMatch($name)
}

function Remove-PlanLongPrefix([string]$Path) {
    if ($Path.StartsWith('\\?\UNC\')) { return '\\' + $Path.Substring(8) }
    if ($Path.StartsWith('\\?\')) { return $Path.Substring(4) }
    return $Path
}

function Get-PlanFiles([string]$Root, [int]$Limit) {
    $files = New-Object System.Collections.Generic.List[string]
    $pending = New-Object System.Collections.Generic.Queue[string]
    $pending.Enqueue((Add-PlanLongPrefix $Root))
    while ($pending.Count -gt 0 -and $files.Count -le $Limit) {
        $directory = New-Object System.IO.DirectoryInfo($pending.Dequeue())
        foreach ($entry in $directory.EnumerateFileSystemInfos()) {
            if (($entry.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { continue }
            $fullName = Remove-PlanLongPrefix $entry.FullName
            $isDirectory = ($entry.Attributes -band [System.IO.FileAttributes]::Directory) -ne 0
            if ($isDirectory) { $pending.Enqueue((Add-PlanLongPrefix $fullName)) }
            elseif ($files.Count -le $Limit) { $files.Add($fullName) }
        }
    }
    return $files
}

function Add-PlanLongPrefix([string]$Path) {
    if ([string]::IsNullOrEmpty($Path) -or $Path.StartsWith('\\?\')) { return $Path }
    if ($Path.StartsWith('\\')) { return '\\?\UNC\' + $Path.Substring(2) }
    if ($Path.Length -ge 240) { return '\\?\' + $Path }
    return $Path
}

function Add-PlanControl($Dialog, [string]$Kind, [string]$Id, [string]$Text, [int]$X, [int]$Y, [int]$Width, [int]$Height, [int]$Result = 0, [bool]$Multiline = $false, [bool]$Default = $false) {
    $options = $null
    if ($Default) { $options = @{ styleFlags = 1048576 } }
    $Dialog.AddControl($Kind, $Id, $Text, $false, $false, $Result, @{ x = $X; y = $Y; width = $Width; height = $Height }, $false, $Multiline, $options)
}

function Get-PlanRelative([string]$Root, [string]$Path) {
    $prefix = $Root.TrimEnd('\', '/')
    if ($Path.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) {
        return $Path.Substring($prefix.Length).TrimStart('\', '/').Replace('\', '/')
    }
    return [System.IO.Path]::GetFileName($Path)
}

function Test-PlanInside([string]$Parent, [string]$Child) {
    $left = $Parent.TrimEnd('\', '/')
    $right = $Child.TrimEnd('\', '/')
    if ($right.Equals($left, [StringComparison]::OrdinalIgnoreCase)) { return $true }
    return $right.StartsWith($left + '\', [StringComparison]::OrdinalIgnoreCase) -or
        $right.StartsWith($left + '/', [StringComparison]::OrdinalIgnoreCase)
}

function Build-FolderPlan($Rules, [string]$Source, [string]$Destination, [string[]]$Files) {
    $items = New-Object System.Collections.Generic.List[object]
    $used = @{}
    foreach ($full in $Files) {
        $relative = Get-PlanRelative $Source $full
        if ([System.IO.Path]::GetFileName($relative) -eq 'folder-plan.json') { continue }
        $folder = ''
        foreach ($rule in $Rules) {
            if (Test-PlanMatch $relative $rule.Glob) { $folder = $rule.Folder; break }
        }
        if ($folder.Length -eq 0) { continue }
        $name = [System.IO.Path]::GetFileName($relative.Replace('/', '\'))
        $targetRelative = $folder + '/' + $name
        $target = Join-Path $Destination ($targetRelative.Replace('/', '\'))
        $state = 'pending'
        $reason = 'reversible'
        if ($used.ContainsKey($target.ToLowerInvariant()) -or (Test-Path -LiteralPath $target)) {
            $state = 'blocked'
            $reason = $(if ($used.ContainsKey($target.ToLowerInvariant())) { 'conflict' } else { 'exists' })
        }
        $used[$target.ToLowerInvariant()] = $true
        $items.Add(@{
            source = $full
            destination = $target
            relative = $relative
            targetRelative = $targetRelative
            state = $state
            reason = $reason
        })
    }
    return $items
}

function Write-FolderPlan([string]$Path, $Items) {
    $payload = @{ version = 1; items = @($Items) }
    $json = $payload | ConvertTo-Json -Depth 6
    $encoding = New-Object System.Text.UTF8Encoding $false
    [System.IO.File]::WriteAllText($Path, $json, $encoding)
}

function Read-FolderPlan([string]$Path) {
    $parsed = Get-Content -LiteralPath $Path -Raw -Encoding UTF8 | ConvertFrom-Json
    return @((Get-PlanProperty $parsed 'items'))
}

if (Test-Path variable:Salamander) {

function Move-PlanFile([string]$Source, [string]$Destination) {
    $sourcePath = Add-PlanLongPrefix $Source
    $destinationPath = Add-PlanLongPrefix $Destination
    $sourceExists = [System.IO.File]::Exists($sourcePath)
    $destinationExists = [System.IO.File]::Exists($destinationPath)
    if (-not $sourceExists -and $destinationExists) { return 'committed' }
    if (-not $sourceExists -and -not $destinationExists) { return 'missing' }
    if ($sourceExists -and $destinationExists) {
        $sourceInfo = New-Object System.IO.FileInfo $sourcePath
        $destinationInfo = New-Object System.IO.FileInfo $destinationPath
        if ($sourceInfo.Length -ne $destinationInfo.Length) { return 'blocked' }
        if ($sourceInfo.IsReadOnly) { $sourceInfo.IsReadOnly = $false }
        [System.IO.File]::Delete($sourcePath)
        if ([System.IO.File]::Exists($sourcePath)) { return 'failed' }
        return 'committed'
    }
    $directory = [System.IO.Path]::GetDirectoryName($destinationPath)
    if (-not [string]::IsNullOrEmpty($directory)) {
        [void][System.IO.Directory]::CreateDirectory($directory)
    }
    $sameVolume = [System.IO.Path]::GetPathRoot($sourcePath).Equals(
        [System.IO.Path]::GetPathRoot($destinationPath),
        [StringComparison]::OrdinalIgnoreCase)
    if ($sameVolume) {
        [System.IO.File]::Move($sourcePath, $destinationPath)
    } else {
        [System.IO.File]::Copy($sourcePath, $destinationPath, $false)
        $sourceInfo = New-Object System.IO.FileInfo $sourcePath
        $destinationInfo = New-Object System.IO.FileInfo $destinationPath
        if ($sourceInfo.Length -ne $destinationInfo.Length) {
            if ([System.IO.File]::Exists($destinationPath)) { [System.IO.File]::Delete($destinationPath) }
            return 'failed'
        }
        if ($sourceInfo.IsReadOnly) { $sourceInfo.IsReadOnly = $false }
        [System.IO.File]::Delete($sourcePath)
    }
    if ([System.IO.File]::Exists($destinationPath) -and -not [System.IO.File]::Exists($sourcePath)) {
        return 'committed'
    }
    return 'failed'
}

function Get-PlanScope([string]$Root) {
    $limit = 20000
    $context = $Salamander.source_side.Context()
    $files = New-Object System.Collections.Generic.List[string]
    $seen = @{}
    if ([bool](Get-PlanProperty $context 'selectedItemsTruncated')) {
        return @{ Error = 'truncated'; Files = $files }
    }
    $selected = @((Get-PlanProperty $context 'selectedItems')) | Where-Object { $null -ne $_ }
    $found = New-Object System.Collections.Generic.List[string]
    if ($selected.Count -eq 0) {
        foreach ($file in (Get-PlanFiles $Root $limit)) { $found.Add($file) }
    } else {
        foreach ($item in $selected) {
            $path = [string](Get-PlanProperty $item 'path')
            if ([string]::IsNullOrWhiteSpace($path)) { continue }
            if ([bool](Get-PlanProperty $item 'isDirectory')) {
                foreach ($file in (Get-PlanFiles $path $limit)) { $found.Add($file) }
            } elseif (Test-Path -LiteralPath $path -PathType Leaf) {
                $found.Add($path)
            }
        }
    }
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

function Get-PlanLines($Plan, $Strings) {
    $lines = New-Object System.Collections.Generic.List[string]
    $groups = @{}
    foreach ($item in $Plan) {
        if ($item.state -eq 'blocked') { continue }
        $folder = ([string]$item.targetRelative).Split('/')[0]
        if (-not $groups.ContainsKey($folder)) { $groups[$folder] = 0 }
        $groups[$folder] = [int]$groups[$folder] + 1
    }
    foreach ($folder in @($groups.Keys | Sort-Object)) {
        $lines.Add((Format-PlanText $Strings.groupLine @([string]$folder, [string]$groups[$folder])))
    }
    foreach ($item in $Plan) {
        if ($item.state -ne 'blocked' -or $lines.Count -ge 180) { continue }
        $reason = $Strings.exists
        if ($item.reason -eq 'conflict') { $reason = $Strings.conflict }
        $lines.Add([string]$item.relative + ' -> ' + [string]$item.targetRelative + '  ' + $reason)
    }
    return $lines
}

$strings = Get-PlanStrings
if ($Salamander.command_handler -eq 'editRules') {
    $current = [string]$Salamander.storage.Get('rules', '')
    if ([string]::IsNullOrWhiteSpace($current)) { $current = Get-DefaultPlanRules }
    $dialog = $Salamander.ui.Dialog($strings.title, 360, 152, $false)
    Add-PlanControl $dialog 'label' 'prompt' $strings.rulesPrompt 7 6 346 28
    Add-PlanControl $dialog 'textbox' 'rules' $current 7 36 346 88 0 $true
    Add-PlanControl $dialog 'button' 'save' $strings.save 207 130 70 14 1 $false $true
    Add-PlanControl $dialog 'button' 'close' $strings.close 283 130 70 14 2
    if ([int]$dialog.Show() -eq 1) {
        $text = [string](Get-PlanProperty ($dialog.Get('rules')) 'text')
        $parsed = Read-PlanRules $text
        $dialog.Close()
        if ($parsed.Error.Length -gt 0 -or $parsed.Rules.Count -eq 0) {
            $Salamander.ui.MessageBox((Format-PlanText $strings.rulesInvalid @($parsed.Error)), $strings.title, 'OK', 'Warning')
            return
        }
        $Salamander.storage.Set('rules', $text)
        $Salamander.ui.MessageBox($strings.rulesSaved, $strings.title, 'OK', 'Information')
        return
    }
    $dialog.Close()
    return
}

$sourceContext = $Salamander.source_side.Context()
$targetContext = $Salamander.target_side.Context()
$source = [string](Get-PlanProperty $sourceContext 'path')
$destination = [string](Get-PlanProperty $targetContext 'path')

if ($Salamander.command_handler -eq 'reconcile') {
    $planPath = [string]$Salamander.storage.Get('planPath', '')
    if ([string]::IsNullOrWhiteSpace($planPath) -or -not (Test-Path -LiteralPath $planPath -PathType Leaf)) {
        $candidate = ''
        if (-not [string]::IsNullOrWhiteSpace($destination)) { $candidate = Join-Path $destination 'folder-plan.json' }
        if (-not [string]::IsNullOrWhiteSpace($candidate) -and (Test-Path -LiteralPath $candidate -PathType Leaf)) { $planPath = $candidate }
    }
    if ([string]::IsNullOrWhiteSpace($planPath) -or -not (Test-Path -LiteralPath $planPath -PathType Leaf)) {
        $Salamander.ui.MessageBox($strings.planMissing, $strings.title, 'OK', 'Information')
        return
    }
    $items = Read-FolderPlan $planPath
    $committed = 0
    $pending = 0
    $missing = 0
    $updated = New-Object System.Collections.Generic.List[object]
    foreach ($item in $items) {
        if ($null -eq $item) { continue }
        $sourcePath = [string](Get-PlanProperty $item 'source')
        $targetPath = [string](Get-PlanProperty $item 'destination')
        $state = [string](Get-PlanProperty $item 'state')
        $sourceExists = Test-Path -LiteralPath $sourcePath
        $targetExists = Test-Path -LiteralPath $targetPath
        if ($state -ne 'blocked') {
            if (-not $sourceExists -and $targetExists) { $state = 'committed'; $committed++ }
            elseif (-not $sourceExists -and -not $targetExists) { $state = 'missing'; $missing++ }
            else { $state = 'pending'; $pending++ }
        }
        $updated.Add(@{
            source = $sourcePath
            destination = $targetPath
            relative = [string](Get-PlanProperty $item 'relative')
            targetRelative = [string](Get-PlanProperty $item 'targetRelative')
            state = $state
            reason = [string](Get-PlanProperty $item 'reason')
        })
    }
    Write-FolderPlan $planPath $updated
    $Salamander.ui.MessageBox(
        (Format-PlanText $strings.reconcileBody @([string]$committed, [string]$pending, [string]$missing)),
        $strings.title, 'OK', 'Information')
    return
}

if ($Salamander.command_handler -ne 'preview' -and $Salamander.command_handler -ne 'apply') { return }
if ([string]::IsNullOrWhiteSpace($source) -or [string]::IsNullOrWhiteSpace($destination) -or
    -not (Test-Path -LiteralPath $source -PathType Container) -or
    -not (Test-Path -LiteralPath $destination -PathType Container)) {
    $Salamander.ui.MessageBox($strings.needPanels, $strings.title, 'OK', 'Information')
    return
}
if ((Test-PlanInside $source $destination) -or (Test-PlanInside $destination $source)) {
    $Salamander.ui.MessageBox($strings.samePlace, $strings.title, 'OK', 'Warning')
    return
}
$ruleText = [string]$Salamander.storage.Get('rules', '')
if ([string]::IsNullOrWhiteSpace($ruleText)) { $ruleText = Get-DefaultPlanRules }
$parsedRules = Read-PlanRules $ruleText
if ($parsedRules.Error.Length -gt 0 -or $parsedRules.Rules.Count -eq 0) {
    $Salamander.ui.MessageBox($strings.noRules, $strings.title, 'OK', 'Warning')
    return
}
$scope = Get-PlanScope $source
if ($scope.Error -eq 'truncated') {
    $Salamander.ui.MessageBox($strings.selectionTruncated, $strings.title, 'OK', 'Warning')
    return
}
if ($scope.Error -eq 'limit') {
    $Salamander.ui.MessageBox((Format-PlanText $strings.tooMany @('20000')), $strings.title, 'OK', 'Warning')
    return
}
$plan = Build-FolderPlan $parsedRules.Rules $source $destination $scope.Files.ToArray()
if ($plan.Count -eq 0) {
    $Salamander.ui.MessageBox($strings.noMatches, $strings.title, 'OK', 'Information')
    return
}
$ready = @($plan | Where-Object { $_.state -eq 'pending' }).Count
$blocked = @($plan | Where-Object { $_.state -eq 'blocked' }).Count
$dialog = $Salamander.ui.Dialog($strings.title, 420, 168, $false)
Add-PlanControl $dialog 'label' 'intro' (Format-PlanText $strings.previewIntro @($source, $destination, [string]$ready, [string]$blocked)) 7 6 406 32
Add-PlanControl $dialog 'listview' 'plan' '' 7 40 406 100
$dialog.AddColumn('plan', $strings.keepName, 560)
$lineCount = 0
foreach ($line in (Get-PlanLines $plan $strings)) {
    if ($lineCount -ge 180) { break }
    [void]$dialog.AddItem('plan', $line, -1)
    $lineCount++
}
if ($Salamander.command_handler -eq 'apply') {
    Add-PlanControl $dialog 'button' 'apply' $strings.apply 267 146 70 14 1 $false $true
    Add-PlanControl $dialog 'button' 'close' $strings.close 343 146 70 14 2
} else {
    Add-PlanControl $dialog 'button' 'close' $strings.close 343 146 70 14 2 $false $true
}
$result = [int]$dialog.Show()
$dialog.Close()
if ($Salamander.command_handler -ne 'apply' -or $result -ne 1) { return }

$planPath = Join-Path $destination 'folder-plan.json'
if (Test-Path -LiteralPath $planPath -PathType Leaf) {
    $existing = Read-FolderPlan $planPath
    $unfinished = @($existing | Where-Object { $null -ne $_ -and [string](Get-PlanProperty $_ 'state') -eq 'submitted' })
    if ($unfinished.Count -gt 0) {
        $Salamander.ui.MessageBox($strings.planBusy, $strings.title, 'OK', 'Warning')
        return
    }
}
if ($ready -eq 0) {
    Write-FolderPlan $planPath $plan
    $Salamander.storage.Set('planPath', $planPath)
    $Salamander.ui.MessageBox(
        (Format-PlanText $strings.applyStarted @('0', [string]$plan.Count, '0')),
        $strings.title, 'OK', 'Information')
    return
}
try {
    Write-FolderPlan $planPath $plan
} catch {
    $Salamander.ui.MessageBox((Format-PlanText $strings.applyFailed @($_.Exception.Message)), $strings.title, 'OK', 'Error')
    return
}
$Salamander.storage.Set('planPath', $planPath)
$progress = $Salamander.ui.Progress($strings.title, $ready, $false, $true, $true, -1)
$index = 0
$movedCount = 0
$failedCount = 0
$cancelled = $false
try {
    foreach ($item in $plan) {
        if ($item.state -ne 'pending' -and $item.state -ne 'copied') { continue }
        if ($progress.IsCancelled() -eq $true) {
            $cancelled = $true
            $item.state = 'pending'
            break
        }
        $index++
        $continued = $progress.Update($index, $ready, [string]$item.relative)
        if ($continued -ne $true) {
            $cancelled = $true
            $item.state = 'pending'
            break
        }
        $outcome = 'failed'
        try { $outcome = Move-PlanFile ([string]$item.source) ([string]$item.destination) }
        catch { $outcome = 'failed' }
        if ($outcome -eq 'committed') { $item.state = 'committed' }
        else { $item.state = 'pending' }
        if ($item.state -eq 'committed') { $movedCount++ } else { $failedCount++ }
        Write-FolderPlan $planPath $plan
    }
} finally {
    $progress.Close()
}
$left = 0
foreach ($item in $plan) { if ($item.state -ne 'committed') { $left++ } }
if ($cancelled) {
    $Salamander.ui.MessageBox(
        (Format-PlanText $strings.cancelledMove @([string]$movedCount, [string]$left, [string]$failedCount)),
        $strings.title, 'OK', 'Warning')
} else {
    $Salamander.ui.MessageBox(
        (Format-PlanText $strings.applyStarted @([string]$movedCount, [string]$left, [string]$failedCount)),
        $strings.title, 'OK', 'Information')
}

}
