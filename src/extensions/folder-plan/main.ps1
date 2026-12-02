# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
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

function Get-PlanFiles([string]$Root) {
    $files = New-Object System.Collections.Generic.List[string]
    $pending = New-Object System.Collections.Generic.Queue[string]
    $pending.Enqueue($Root)
    while ($pending.Count -gt 0 -and $files.Count -le 1024) {
        $directory = New-Object System.IO.DirectoryInfo($pending.Dequeue())
        foreach ($entry in $directory.EnumerateFileSystemInfos()) {
            if (($entry.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) { continue }
            $isDirectory = ($entry.Attributes -band [System.IO.FileAttributes]::Directory) -ne 0
            if ($isDirectory) { $pending.Enqueue($entry.FullName) }
            elseif ($files.Count -le 1024) { $files.Add($entry.FullName) }
        }
    }
    return $files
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

$strings = Get-PlanStrings
if ($Salamander.command_handler -eq 'editRules') {
    $current = [string]$Salamander.storage.Get('rules', '')
    if ([string]::IsNullOrWhiteSpace($current)) { $current = Get-DefaultPlanRules }
    $dialog = $Salamander.ui.Dialog($strings.title, 520, 360, $true)
    $dialog.AddLabel('prompt', $strings.rulesPrompt)
    $dialog.AddTextBox('rules', $current, $false, $true)
    $dialog.AddButton('save', $strings.save, 1, $false)
    $dialog.AddButton('close', $strings.close, 2, $false)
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
$files = Get-PlanFiles $source
if ($files.Count -gt 1024) {
    $Salamander.ui.MessageBox($strings.tooMany, $strings.title, 'OK', 'Warning')
    return
}
$plan = Build-FolderPlan $parsedRules.Rules $source $destination $files.ToArray()
if ($plan.Count -eq 0) {
    $Salamander.ui.MessageBox($strings.noMatches, $strings.title, 'OK', 'Information')
    return
}
$dialog = $Salamander.ui.Dialog($strings.title, 640, 420, $true)
$dialog.AddLabel('intro', $strings.previewIntro)
$dialog.AddListView('plan')
$dialog.AddColumn('plan', $strings.keepName, 600)
foreach ($item in $plan) {
    $reason = $strings.reversible
    if ($item.reason -eq 'conflict') { $reason = $strings.conflict }
    elseif ($item.reason -eq 'exists') { $reason = $strings.exists }
    [void]$dialog.AddItem('plan', ($item.relative + ' -> ' + $item.targetRelative + '  ' + $reason), -1)
}
$dialog.AddButton('close', $strings.close, 2, $false)
if ($Salamander.command_handler -eq 'apply') { $dialog.AddButton('apply', $strings.apply, 1, $false) }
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
$pending = @($plan | Where-Object { $_.state -eq 'pending' })
if ($pending.Count -eq 0) {
    Write-FolderPlan $planPath $plan
    $Salamander.storage.Set('planPath', $planPath)
    $Salamander.ui.MessageBox($strings.noMatches, $strings.title, 'OK', 'Information')
    return
}
$groups = @{}
foreach ($item in $pending) {
    $directory = [System.IO.Path]::GetDirectoryName([string]$item.destination)
    if (-not $groups.ContainsKey($directory)) { $groups[$directory] = New-Object System.Collections.Generic.List[object] }
    $groups[$directory].Add($item)
}
foreach ($directory in @($groups.Keys)) {
    if (Test-Path -LiteralPath $directory -PathType Container) { continue }
    $created = $Salamander.file_operations.CreateDirectoryPath($directory)
    if ([string](Get-PlanProperty $created 'result') -ne 'ok') {
        $Salamander.ui.MessageBox($strings.dirsFailed, $strings.title, 'OK', 'Error')
        return
    }
}
$firstDirectory = @($groups.Keys)[0]
$batch = $groups[$firstDirectory]
foreach ($item in $plan) {
    if ($batch.Contains($item)) { $item.state = 'submitted' }
}
Write-FolderPlan $planPath $plan
$Salamander.storage.Set('planPath', $planPath)
$sources = New-Object System.Collections.Generic.List[string]
foreach ($item in $batch) { $sources.Add([string]$item.source) }
$moved = $Salamander.file_operations.MovePaths($sources.ToArray(), $firstDirectory)
if ([string](Get-PlanProperty $moved 'result') -ne 'ok') {
    foreach ($item in $plan) {
        if ($item.state -eq 'submitted') { $item.state = 'pending' }
    }
    Write-FolderPlan $planPath $plan
    $detail = [string](Get-PlanProperty $moved 'result')
    $Salamander.ui.MessageBox((Format-PlanText $strings.applyFailed @($detail)), $strings.title, 'OK', 'Error')
    return
}
$Salamander.ui.MessageBox((Format-PlanText $strings.applyStarted @([string]$batch.Count, [string]$groups.Count)), $strings.title, 'OK', 'Information')

}
