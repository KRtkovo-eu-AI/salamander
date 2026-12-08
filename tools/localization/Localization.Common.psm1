# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-08 | Attach the translator quiet log to headless failures. | A quiet skeleton export can exit before the script explains which resource stopped it. | | Grok 4.7 |
Set-StrictMode -Version Latest
function Get-TranslatorQuietDetail {
    $path = Join-Path $env:TEMP "translator_quiet.log"
    if (-not (Test-Path -LiteralPath $path)) { return "" }
    $lines = @(Get-Content -LiteralPath $path -Tail 12 -ErrorAction SilentlyContinue | Where-Object { $_ })
    if ($lines.Count -eq 0) { return "" }
    return " Translator: $($lines -join ' | ')."
}
function Invoke-SalamanderTranslatorQuiet {
    [CmdletBinding()] param([Parameter(Mandatory)][string]$TranslatorExe,[Parameter(Mandatory)][string[]]$Arguments,[Parameter(Mandatory)][string]$FailureMessage,[Parameter(Mandatory)][string]$DiagnosticLog,[int[]]$ExpectedExitCodes=@(1),[int]$TimeoutSeconds=120,[int]$WindowGraceSeconds=5)
    $info=[Diagnostics.ProcessStartInfo]::new(); $info.FileName=$TranslatorExe; $info.WorkingDirectory=Split-Path $TranslatorExe -Parent; $info.UseShellExecute=$false; $info.CreateNoWindow=$true
    $info.Arguments=($Arguments|ForEach-Object{if($_ -match '\s'){'"'+$_+'"'}else{$_}})-join ' '
    $process=[Diagnostics.Process]::Start($info)
    $deadline=[DateTime]::UtcNow.AddSeconds($TimeoutSeconds)
    $windowDeadline=if($WindowGraceSeconds -gt 0){[DateTime]::UtcNow.AddSeconds($WindowGraceSeconds)}else{[DateTime]::MaxValue}
    while(-not $process.HasExited){
        if([DateTime]::UtcNow -ge $deadline){
            $process.Kill()
            throw "$FailureMessage Translator timed out after $TimeoutSeconds seconds and was terminated.$(Get-TranslatorQuietDetail) Diagnostika: $DiagnosticLog"
        }
        if($WindowGraceSeconds -gt 0 -and [DateTime]::UtcNow -ge $windowDeadline){
            $process.Refresh()
            if($process.MainWindowHandle -ne [IntPtr]::Zero){
                $title=$process.MainWindowTitle
                $process.Kill()
                throw "$FailureMessage Translator opened an interactive window instead of finishing quiet mode$(if($title){" ('$title')"}). The process was terminated.$(Get-TranslatorQuietDetail) Diagnostika: $DiagnosticLog"
            }
        }
        Start-Sleep -Milliseconds 250
    }
    $quietDetail=Get-TranslatorQuietDetail
    @("Timestamp: $([DateTime]::Now.ToString('s'))","Command: $TranslatorExe $($Arguments -join ' ')","Exit code: $($process.ExitCode)",$(if($quietDetail){$quietDetail.Trim()}else{$null}),"") | Where-Object { $_ -ne $null } | Add-Content -LiteralPath $DiagnosticLog -Encoding UTF8
    if($ExpectedExitCodes -notcontains $process.ExitCode){throw "$FailureMessage$quietDetail Diagnostika: $DiagnosticLog"}
}
Export-ModuleMember -Function Invoke-SalamanderTranslatorQuiet
