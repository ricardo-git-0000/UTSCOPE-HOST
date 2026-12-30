@echo off
setlocal EnableExtensions DisableDelayedExpansion
rem Nombres de los parametros: edita solo los valores de este bloque.
rem Se reutilizan en el analizador, la ayuda, los ejemplos y los mensajes.
rem Usa nombres unicos, sin espacios, comillas ni caracteres especiales de CMD.
rem Conserva -- en opciones largas y - en la ayuda corta.
:option_names
set "OPT_HELP=--help"
set "OPT_HELP_SHORT=-h"
set "OPT_SHOW_COMMANDS=--show-commands"
set "OPT_HIDE_COMMANDS=--hide-commands"

:default_options
rem Valores por defecto editables: 0 = No; 1 = Si.
set "MOSTRAR_COMANDOS_GIT=0"
set "SUBIR_RAMA=0"
set "FLOW_BRANCH="
set "FLOW_TARGET="
set "FLOW_REMOTE="
set "FLOW_FILE=%~f0"
:parse
if "%~1"=="" goto :run
if /I "%~1"=="%OPT_HELP%" goto :help
if /I "%~1"=="%OPT_HELP_SHORT%" goto :help
if /I "%~1"=="%OPT_SHOW_COMMANDS%" goto :show
if /I "%~1"=="%OPT_HIDE_COMMANDS%" goto :hide
if defined FLOW_BRANCH goto :invalid
set "FLOW_BRANCH=%~1"
shift /1
goto :parse
:show
set "MOSTRAR_COMANDOS_GIT=1"
shift /1
goto :parse
:hide
set "MOSTRAR_COMANDOS_GIT=0"
shift /1
goto :parse
:run
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -Command "$s=[IO.File]::ReadAllText($env:FLOW_FILE); & ([scriptblock]::Create(($s -split '(?m)^# POWERSHELL\r?$',2)[1]))"
set "FLOW_EXIT=%ERRORLEVEL%"
goto :finish
:invalid
echo ERROR: Parametros incorrectos.
set "FLOW_EXIT=1"
goto :usage
:help
set "FLOW_EXIT=0"
:usage
echo Uso: %~nx0 [branch-name] [%OPT_SHOW_COMMANDS% ^| %OPT_HIDE_COMMANDS%]
echo Sin parametros pide el nombre. Crea y selecciona la rama desde el commit actual, tras confirmar.
echo Conserva los cambios locales sin confirmarlos. No sube la rama ni crea commits.
echo No sustituye una rama existente. Git debe estar instalado y accesible en el PATH.
echo Ejemplo: %~nx0 feature/mi-cambio
echo Ver ayuda: %~nx0 %OPT_HELP% ^| %OPT_HELP_SHORT%
echo Ejemplo en PowerShell: ^& ".\%~nx0" feature/mi-cambio %OPT_SHOW_COMMANDS%
echo Nombres de los parametros editables en el bloque :option_names de este BAT.
echo Logs: directorio Git / git-logs.
:finish
pause
endlocal & exit /b %FLOW_EXIT%
# POWERSHELL
$ErrorActionPreference = 'Stop'
$optionNames = @{
    Help = $env:OPT_HELP
    HelpShort = $env:OPT_HELP_SHORT
    ShowCommands = $env:OPT_SHOW_COMMANDS
    HideCommands = $env:OPT_HIDE_COMMANDS
}
[Console]::OutputEncoding = New-Object Text.UTF8Encoding($false)
$showCommands = $env:MOSTRAR_COMANDOS_GIT -eq '1'
$logFile = $null
$logBuffer = New-Object 'System.Collections.Generic.List[string]'
$root = $null
$exitCode = 1
$outcome = 'Interrumpido o incompleto'
function Write-Log {
    param([string]$Kind, [string]$Text)
    # No conservar tokens ni credenciales incrustadas en URLs.
    $safe = $Text -replace '(https?://)[^/\s@]+@','$1[oculto]@'
    $safe = $safe.Replace("`0", '<NUL>')
    $safe = $safe -replace '(?i)\b(gh[pousr]_[A-Za-z0-9_]+|github_pat_[A-Za-z0-9_]+)\b','[token oculto]'
    $stamp = [DateTimeOffset]::Now.ToString('yyyy-MM-dd HH:mm:ss.fff zzz')
    $entry = "[$stamp] [$Kind] $safe`r`n"
    if (-not $logFile) { [void]$logBuffer.Add($entry); return }
    [IO.File]::AppendAllText($logFile, $entry, (New-Object Text.UTF8Encoding($false)))
}
function Run {
    param([string]$Program, [string[]]$Arguments, [switch]$Private)
    $display = $Program + ' ' + (($Arguments | ForEach-Object {
        if ($_ -match '[\s"]') { '"' + ($_ -replace '"','\"') + '"' } else { $_ }
    }) -join ' ')
    Write-Log 'CMD' $display
    if ($showCommands) { Write-Host ('> ' + $display) -ForegroundColor DarkGray }
    $ErrorActionPreference = 'Continue'
    $lines = @(& $Program @Arguments 2>&1)
    $code = $LASTEXITCODE
    $text = ($lines | ForEach-Object { $_.ToString() }) -join "`n"
    if ($Private) { Write-Log 'SALIDA' '[Salida de autenticacion omitida para proteger credenciales]' }
    else {
        Write-Log 'SALIDA' $text
        if ($showCommands -and $text) { Write-Host $text }
    }
    Write-Log 'EXIT' ([string]$code)
    [pscustomobject]@{ Code=$code; Text=$text }
}
function Invoke-Git {
    param([string[]]$Arguments)
    $result = Run 'git' $Arguments
    if ($result.Code -ne 0) { throw ("Git ha fallado:`n" + $result.Text) }
    return $result.Text
}
function Assert-NoGitOperation {
    $gitDir = Invoke-Git @('rev-parse','--absolute-git-dir')
    foreach ($marker in @('MERGE_HEAD','CHERRY_PICK_HEAD','REVERT_HEAD','rebase-merge','rebase-apply','BISECT_LOG','sequencer')) {
        if (Test-Path -LiteralPath (Join-Path $gitDir.Trim() $marker)) {
            throw 'Hay una fusion, rebase u otra operacion Git pendiente. Finalizala antes de crear la version.'
        }
    }
    if (Invoke-Git @('ls-files','--unmerged')) { throw 'Hay conflictos sin resolver en el indice. Revisa git status antes de crear la release.' }
}
function Local-Tip {
    param([string]$Name)
    $exists = Run 'git' @('show-ref','--verify','--quiet',"refs/heads/$Name")
    if ($exists.Code -eq 1) { return $null }
    if ($exists.Code -ne 0) { throw ('No se puede consultar la rama local: ' + $Name) }
    return (Invoke-Git @('rev-parse','--verify',"refs/heads/${Name}^{commit}")).Trim()
}
function Check-BranchName {
    param([string]$Name)
    if ([string]::IsNullOrWhiteSpace($Name) -or $Name.StartsWith('-') -or $Name -ceq 'HEAD') { throw 'Nombre de rama no valido.' }
    [void](Invoke-Git @('check-ref-format',"refs/heads/$Name"))
    [void](Invoke-Git @('check-ref-format','--branch',$Name))
}
function Phase {
    param([int]$Number,[string]$Title)
    Write-Host "`n[$Number/$phaseCount] $Title" -ForegroundColor Cyan
    Write-Log 'FASE' "$Number/$phaseCount $Title"
}
function Start-Repository {
    param([string]$LogPrefix)
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) { throw 'No se encuentra Git para Windows en el PATH.' }
    Set-Location -LiteralPath ([IO.Path]::GetDirectoryName($env:FLOW_FILE))
    if ((Invoke-Git @('rev-parse','--is-inside-work-tree')).Trim() -ne 'true') { throw 'Guarda el BAT dentro del repositorio Git.' }
    $repoRoot = (Invoke-Git @('rev-parse','--show-toplevel')).Trim()
    Set-Location -LiteralPath $repoRoot
    $gitDir = (Invoke-Git @('rev-parse','--absolute-git-dir')).Trim()
    $logDir = Join-Path $gitDir 'git-logs'
    [void][IO.Directory]::CreateDirectory($logDir)
    $path = Join-Path $logDir ($LogPrefix + '_' + (Get-Date -Format 'yyyyMMdd_HHmmss_fff') + '_' + [guid]::NewGuid().ToString('N') + '.log')
    [IO.File]::WriteAllText($path,($logBuffer -join ''),(New-Object Text.UTF8Encoding($false)))
    $logBuffer.Clear()
    return [pscustomobject]@{ Root=$repoRoot; Log=$path }
}

$phaseCount = 3
$newName = $env:FLOW_BRANCH
$created = $false
try {
    Phase 1 'Repositorio y rama de partida'
    $repo = Start-Repository 'crear_rama'; $root=$repo.Root; $logFile=$repo.Log
    Assert-NoGitOperation
    $current = (Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim()
    $head = (Invoke-Git @('rev-parse','--verify','HEAD^{commit}')).Trim()
    $subject = (Invoke-Git @('show','-s','--format=%s',$head,'--')).Trim()
    if (-not $newName) {
        $newName = Read-Host 'Nombre de la nueva rama (ejemplo: feature/mi-cambio; Intro para cancelar)'
        if (-not $newName) { throw [OperationCanceledException]::new('No se indico una rama.') }
    }
    $newName = $newName.Trim()
    Check-BranchName $newName
    if (Local-Tip $newName) { throw 'La rama ya existe. No se modifica ni se sustituye.' }
    Phase 2 'Resumen antes de confirmar'
    Write-Host "Repositorio: $root"
    Write-Host "Rama de partida: $current"
    Write-Host "Commit: $head"
    Write-Host "Mensaje: $subject"
    Write-Host "Nueva rama: $newName"
    $pending = Invoke-Git @('--no-optional-locks','status','--porcelain=v1','--untracked-files=no')
    if ($pending) { Write-Host 'Los cambios locales se conservan en la nueva rama, sin confirmar:'; Write-Host $pending }
    Write-Host 'Se crea y selecciona la rama local desde este commit.'
    Write-Log 'RESUMEN' ("Origen=$current; commit=$head; nueva=$newName")
    $answer = Read-Host 'Crear y seleccionar esta rama? [s/N]'
    if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Creacion cancelada.') }
    if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $current -or
        (Invoke-Git @('rev-parse','HEAD')).Trim() -cne $head) { throw 'La rama de partida ha cambiado. Repite el BAT.' }
    Assert-NoGitOperation
    [void](Invoke-Git @('switch','-c',$newName,$head))
    $created = $true
    if ((Invoke-Git @('symbolic-ref','--short','HEAD')).Trim() -cne $newName -or
        (Local-Tip $newName) -cne $head) { throw 'No se puede verificar la rama creada.' }
    $outcome = 'Correcto: rama creada y seleccionada'
    $exitCode = 0
}
catch {
    if ($_.Exception -is [OperationCanceledException]) { $outcome='Cancelado por el usuario'; $exitCode=0 }
    else { $outcome='Error: ' + $_.Exception.Message; Write-Host $outcome -ForegroundColor Red }
    Write-Log 'RESULTADO' $outcome
}
finally {
    Phase 3 'Resultado'
    Write-Host $outcome
    if ($created) { Write-Host ("Rama: $newName; commit: $head") }
    if ($logFile) { Write-Host ("Log: $logFile"); Write-Log 'RESULTADO' $outcome }
}
exit $exitCode
