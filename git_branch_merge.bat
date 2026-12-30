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
set "OPT_PUSH=--push"
set "OPT_NO_PUSH=--no-push"
set "OPT_MAIN_BRANCH=--main-branch"
set "OPT_REMOTE=--remote"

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
if /I "%~1"=="%OPT_PUSH%" goto :push
if /I "%~1"=="%OPT_NO_PUSH%" goto :local
if /I "%~1"=="%OPT_MAIN_BRANCH%" goto :target
if /I "%~1"=="%OPT_REMOTE%" goto :remote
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
:push
set "SUBIR_RAMA=1"
shift /1
goto :parse
:local
set "SUBIR_RAMA=0"
shift /1
goto :parse
:target
if "%~2"=="" goto :invalid
set "FLOW_TARGET=%~2"
shift /1
shift /1
goto :parse
:remote
if "%~2"=="" goto :invalid
set "FLOW_REMOTE=%~2"
shift /1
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
echo Uso: %~nx0 [validated-branch] [%OPT_MAIN_BRANCH% name] [%OPT_PUSH% ^| %OPT_NO_PUSH%] [%OPT_REMOTE% name] [%OPT_SHOW_COMMANDS% ^| %OPT_HIDE_COMMANDS%]
echo Sin rama indicada usa la rama actual. Detecta main/master y pide confirmar la integracion.
echo Por defecto trabaja solo en local y oculta comandos; preguntas, resumen y errores son visibles.
echo %OPT_PUSH%: comprueba la principal de GitHub y pide otra confirmacion para subir el resultado.
echo %OPT_MAIN_BRANCH%: selecciona otra rama principal o resuelve una deteccion ambigua.
echo %OPT_REMOTE%: selecciona el remoto para %OPT_PUSH%. No depende del nombre origin.
echo Guarda antes los cambios versionados. Los archivos sin seguimiento se conservan; las colisiones bloquean.
echo Conserva la rama validada y crea un commit de merge salvo que ya este integrada.
echo Si hay conflictos se detiene: revisa git status, resuelve y confirma, o usa git merge --abort.
echo No ejecuta pruebas automaticamente. GitHub puede exigir integrar mediante una pull request.
echo Para publicar requiere GitHub CLI: winget install --id GitHub.cli --exact
echo Ejemplo: %~nx0 feature/mi-cambio %OPT_PUSH%
echo Ver ayuda: %~nx0 %OPT_HELP% ^| %OPT_HELP_SHORT%
echo Ejemplo en PowerShell: ^& ".\%~nx0" feature/mi-cambio %OPT_MAIN_BRANCH% main %OPT_PUSH%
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
    Push = $env:OPT_PUSH
    NoPush = $env:OPT_NO_PUSH
    MainBranch = $env:OPT_MAIN_BRANCH
    Remote = $env:OPT_REMOTE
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
function Invoke-Gh {
    param([string[]]$Arguments)
    $result = Run 'gh' $Arguments
    if ($result.Code -ne 0) { throw ("GitHub CLI ha fallado:`n" + $result.Text) }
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
function Select-Remote {
    param([string]$BranchName)
    $names = @((Invoke-Git @('remote')) -split "`r?`n" | Where-Object { $_ })
    if ($names.Count -eq 0) { throw ('No hay remotos configurados. Configura el repositorio GitHub o utiliza {0}.' -f $optionNames.NoPush) }
    foreach ($key in @("branch.$BranchName.pushRemote", 'remote.pushDefault', "branch.$BranchName.remote")) {
        $configured = Run 'git' @('config','--get',$key)
        if ($configured.Code -gt 1) { throw ('No se puede consultar ' + $key) }
        if ($configured.Code -eq 0 -and $names -ccontains $configured.Text.Trim()) { return $configured.Text.Trim() }
    }
    if ($names.Count -eq 1) { return $names[0] }
    Write-Host 'Elige el remoto de destino:'
    for ($i=0; $i -lt $names.Count; $i++) { Write-Host ('[{0}] {1}' -f ($i+1),$names[$i]) }
    $choice = Read-Host 'Numero (Intro para cancelar)'
    if (-not $choice) { throw [OperationCanceledException]::new('Seleccion de remoto cancelada.') }
    $number = 0
    if (-not [int]::TryParse($choice,[ref]$number) -or $number -lt 1 -or $number -gt $names.Count) {
        throw 'Seleccion de remoto no valida.'
    }
    return $names[$number-1]
}
function Get-GitHubRepo {
    param([string]$RemoteName)
    $urls = @((Invoke-Git @('remote','get-url','--push','--all',$RemoteName)) -split "`r?`n" | Where-Object { $_ })
    if ($urls.Count -ne 1) { throw 'El remoto debe tener una unica URL de subida.' }
    $url = $urls[0].Trim()
    if ($url -notmatch '^(?:https://github\.com/|git@github\.com:|ssh://git@github\.com/)([A-Za-z0-9_.-]+)/([A-Za-z0-9_.-]+)/?$') {
        throw 'Solo se admiten repositorios de github.com por HTTPS o SSH, sin credenciales en la URL.'
    }
    $owner = $Matches[1]
    $name = $Matches[2] -replace '\.git$',''
    if (-not $name -or $name -in @('.','..')) { throw 'URL GitHub no valida.' }
    return "$owner/$name"
}
function Get-CommitRangeRows {
    param([string]$Tip, [string]$BaseCommit)
    $logArgs = @('log','--reverse','--topo-order','--no-color','--no-decorate',
        '--no-show-signature','--abbrev=12','-z','--format=%h%x00%H%x00%s')
    if ($BaseCommit) { $logArgs += "${BaseCommit}..$Tip" }
    else { $logArgs += $Tip }
    $logArgs += '--'
    $text = Invoke-Git $logArgs
    if ($text) {
        $fields = @($text -split "`0")
        for ($i=0; $i -lt $fields.Count-1; $i+=3) {
            if ($i+2 -ge $fields.Count -or $fields[$i+1] -notmatch '^[0-9a-f]{40,64}$' -or
                $fields[$i] -notmatch '^[0-9a-f]{12,64}$') { throw 'No se puede interpretar la lista de commits.' }
            $subject = $fields[$i+2] -replace '[\x00-\x1F\x7F]', ' '
            [pscustomobject]@{ Id=$fields[$i]; Hash=$fields[$i+1]; Mensaje=$subject }
        }
    }
}
function Assert-LocalPathsSafeForIntegration {
    param([string]$RemoteTip)
    # Examinar solo rutas que el remoto podria escribir, sin recorrer carpetas ignoradas.
    $tree = Invoke-Git @('ls-tree','-r','--name-only','-z',$RemoteTip)
    $index = Invoke-Git @('ls-files','-z')
    $comparer = [StringComparer]::Ordinal
    if ([IO.Path]::DirectorySeparatorChar -eq [char]92) { $comparer = [StringComparer]::OrdinalIgnoreCase }
    $tracked = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($path in ($index -split "`0")) { if ($path) { [void]$tracked.Add($path) } }
    $collisions = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($remotePath in ($tree -split "`0")) {
        if (-not $remotePath -or $tracked.Contains($remotePath)) { continue }
        $parts = $remotePath -split '/'
        $candidate = ''
        for ($i=0; $i -lt $parts.Count; $i++) {
            if ($candidate) { $candidate += '/' }
            $candidate += $parts[$i]
            $diskPath = Join-Path $root $candidate
            if ($i -eq $parts.Count-1 -and [IO.Directory]::Exists($diskPath)) { [void]$collisions.Add($candidate) }
            if ([IO.File]::Exists($diskPath) -and -not $tracked.Contains($candidate)) { [void]$collisions.Add($candidate) }
        }
    }
    if ($collisions.Count -gt 0) {
        Write-Host 'Rutas locales que podrian quedar reemplazadas por el remoto:' -ForegroundColor Yellow
        $shown = 0
        foreach ($path in $collisions) {
            if ($shown -lt 20) { Write-Host ('  ' + (Join-Path $root $path)); $shown++ }
            Write-Log 'COLISION_LOCAL' $path
        }
        if ($collisions.Count -gt 20) { Write-Host 'La lista completa esta en el log.' }
        throw 'No se incorpora el remoto para proteger archivos nuevos, ignorados o carpetas locales. Revisa las rutas indicadas antes de repetir; no se ha borrado ni movido su contenido.'
    }
}

function Require-CleanTracked {
    Assert-NoGitOperation
    $status = Invoke-Git @('--no-optional-locks','status','--porcelain=v1','--untracked-files=no','--ignore-submodules=untracked')
    if ($status) {
        Write-Host $status -ForegroundColor Yellow
        throw 'Hay cambios versionados o preparados sin confirmar. Confirma o guarda esos cambios antes de integrar ramas. No se hace stash automaticamente.'
    }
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
function Show-CommitRows {
    param([object[]]$Rows,[string]$Kind)
    if ($Rows.Count -eq 0) { Write-Host '(ninguno)'; return }
    $width = 120
    try { $width = [Math]::Max(60,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    $columns = @(@{Expression='Id';Label='Commit';Width=16},@{Expression='Mensaje';Width=($width-20)})
    Write-Host (($Rows | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    foreach ($row in $Rows) { Write-Log $Kind ($row.Hash + ' | ' + $row.Mensaje) }
}
function Is-Ancestor {
    param([string]$Ancestor,[string]$Tip)
    $test = Run 'git' @('merge-base','--is-ancestor',$Ancestor,$Tip)
    if ($test.Code -notin @(0,1)) { throw ('No se puede comparar el historial: ' + $test.Text) }
    return $test.Code -eq 0
}

$phaseCount = 5
$pushEnabled = $env:SUBIR_RAMA -eq '1'
$source = $env:FLOW_BRANCH
$principal = $env:FLOW_TARGET
$remote = $env:FLOW_REMOTE
$temporaryRef = $null
$backupRoot = $null
$principalTouched = $false
$mergePending = $false
$finalTip = $null
$pushAttempted = $false
$pushVerified = $false
$env:GH_HOST = 'github.com'
function Remote-PrincipalTip {
    $text = Invoke-Git (@($credentialArgs) + @('ls-remote','--',$httpsUrl,"refs/heads/$principal"))
    if (-not $text) { return $null }
    if ($text -notmatch '^([0-9a-f]{40,64})\s+refs/heads/') { throw 'No se puede interpretar el commit de la principal remota.' }
    return $Matches[1]
}
function Choose-Principal {
    param([string]$RemoteDefault)
    if ($principal) { return $principal }
    if ($RemoteDefault) { return $RemoteDefault }
    $candidates = @('main','master' | Where-Object { Local-Tip $_ })
    if ($candidates.Count -eq 1) { return $candidates[0] }
    if ($candidates.Count -eq 0) { throw ('No se encuentra main/master. Indica {0} nombre.' -f $optionNames.MainBranch) }
    Write-Host 'Existen main y master. Elige la principal:'
    for ($i=0;$i -lt $candidates.Count;$i++) { Write-Host ('[{0}] {1}' -f ($i+1),$candidates[$i]) }
    $choice = Read-Host 'Numero (Intro para cancelar)'
    if (-not $choice) { throw [OperationCanceledException]::new('Principal no seleccionada.') }
    if ($choice -notmatch '^[12]$') { throw 'Seleccion no valida.' }
    return $candidates[([int]$choice-1)]
}
try {
    Phase 1 'Repositorio, ramas y destino'
    $repo = Start-Repository 'integrar_rama'; $root=$repo.Root; $logFile=$repo.Log
    Require-CleanTracked
    if ((Invoke-Git @('rev-parse','--is-shallow-repository')).Trim() -eq 'true') { throw 'Completa el historial del clon antes de integrar ramas (git fetch --unshallow).' }
    $active = (Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim()
    $activeTip = (Invoke-Git @('rev-parse','HEAD')).Trim()
    if (-not $source) { $source = $active }
    Check-BranchName $source
    $sourceTip = Local-Tip $source
    if (-not $sourceTip) { throw 'La rama validada no existe en local.' }
    $remoteDefault = $null
    $remoteOriginal = $null
    if ($pushEnabled) {
        if (-not $remote) { $remote = Select-Remote $(if ($principal) { $principal } else { $active }) }
        $knownRemotes = @((Invoke-Git @('remote')) -split "`r?`n")
        if ($knownRemotes -cnotcontains $remote) { throw 'El remoto indicado no existe.' }
        $repoName = Get-GitHubRepo $remote
        $httpsUrl = "https://github.com/$repoName.git"
        if (-not (Get-Command gh -ErrorAction SilentlyContinue)) { throw 'Falta GitHub CLI. Instala con: winget install --id GitHub.cli --exact ; abre otra consola y repite.' }
        $auth = Run 'gh' @('auth','status','--hostname','github.com') -Private
        if ($auth.Code -ne 0) {
            Write-Host 'Completa el inicio de sesion en GitHub desde el navegador.'
            Write-Log 'AUTH' 'Inicio web; no se guarda la salida privada.'
            $ErrorActionPreference='Continue'
            & gh auth login --hostname github.com --web --git-protocol https
            $login=$LASTEXITCODE
            $ErrorActionPreference='Stop'
            if ($login -ne 0) { throw 'No se ha completado la autenticacion en GitHub.' }
        }
        $credentialArgs = @('-c','credential.helper=','-c','credential.helper=!gh auth git-credential')
        if (-not $principal) {
            $symref = Invoke-Git (@($credentialArgs) + @('ls-remote','--symref','--',$httpsUrl,'HEAD'))
            foreach ($line in ($symref -split "`r?`n")) {
                if ($line -match '^ref: refs/heads/(.+)\s+HEAD$') { $remoteDefault=$Matches[1]; break }
            }
        }
    }
    $principal = Choose-Principal $remoteDefault
    Check-BranchName $principal
    if ($source -ceq $principal) { throw 'La rama origen es la principal. Indica como parametro la rama validada que quieres integrar.' }
    $localOriginal = Local-Tip $principal
    $baseTip = $localOriginal
    if ($pushEnabled) {
        $remoteOriginal = Remote-PrincipalTip
        if ($remoteOriginal) {
            $temporaryRef='refs/git-branch-review/' + [guid]::NewGuid().ToString('N')
            [void](Invoke-Git (@($credentialArgs) + @('fetch','--no-tags','--no-write-fetch-head','--no-recurse-submodules','--',$httpsUrl,"refs/heads/${principal}:$temporaryRef")))
            $observed = (Invoke-Git @('rev-parse',"${temporaryRef}^{commit}")).Trim()
            if ($observed -cne $remoteOriginal) { throw 'La principal remota ha cambiado durante la consulta. Repite el BAT.' }
            if (-not $localOriginal -or (Is-Ancestor $localOriginal $remoteOriginal)) { $baseTip=$remoteOriginal }
            elseif (-not (Is-Ancestor $remoteOriginal $localOriginal)) { throw 'La principal local y remota han divergido. Sincroniza primero esa rama; no se fuerza ni reescribe el historial.' }
        }
    }
    if (-not $baseTip) { throw 'La principal no existe en local ni en el remoto seleccionado. Creala antes de integrar.' }
    $common = Run 'git' @('merge-base',$baseTip,$sourceTip)
    if ($common.Code -eq 1) { throw 'Los historiales de la rama validada y la principal no estan relacionados.' }
    if ($common.Code -ne 0) { throw ('No se puede comprobar el historial comun: ' + $common.Text) }
    $alreadyIncluded = Is-Ancestor $sourceTip $baseTip
    if (-not $alreadyIncluded) { [void](Invoke-Git @('var','GIT_COMMITTER_IDENT')) }
    $newCommits = @(Get-CommitRangeRows -Tip $sourceTip -BaseCommit $baseTip)
    Assert-LocalPathsSafeForIntegration -RemoteTip $baseTip
    Assert-LocalPathsSafeForIntegration -RemoteTip $sourceTip
    Phase 2 'Resumen antes de confirmar'
    Write-Host "Repositorio local: $root"
    Write-Host "Rama actual: $active"
    Write-Host "Rama validada: $source; commit: $sourceTip"
    Write-Host "Principal: $principal"
    Write-Host ('Commit principal local: ' + $(if ($localOriginal) { $localOriginal } else { '(no existe; se creara)' }))
    Write-Host "Base efectiva de integracion: $baseTip"
    if ($pushEnabled) {
        Write-Host "Destino: https://github.com/$repoName; remoto: $remote"
        Write-Host ('Commit principal remoto: ' + $(if ($remoteOriginal) { $remoteOriginal } else { '(se creara la rama remota)' }))
        if ($localOriginal -and $remoteOriginal -and $localOriginal -cne $remoteOriginal -and $baseTip -ceq $remoteOriginal) {
            Write-Host 'La principal local se actualizara por avance directo antes de la fusion.'
        }
        if ($localOriginal -and (-not $remoteOriginal -or $baseTip -ceq $localOriginal)) {
            $mainPending = @(Get-CommitRangeRows -Tip $localOriginal -BaseCommit $remoteOriginal)
            if ($mainPending.Count -gt 0) {
                Write-Host ('Commits ya existentes en la principal local pendientes de subir: ' + $mainPending.Count)
                Show-CommitRows $mainPending 'PRINCIPAL_PENDIENTE'
            }
        }
        Write-Host 'La subida se confirmara de nuevo despues de integrar.'
    }
    else { Write-Host 'Modo solo local: GitHub no se consulta ni se modifica.' }
    Write-Host ('Commits de la rama validada por incorporar: ' + $newCommits.Count)
    Show-CommitRows $newCommits 'COMMIT_VALIDADO'
    if ($alreadyIncluded) { Write-Host 'La rama ya esta incorporada en la base principal. No se crea otro merge.' }
    else { Write-Host 'Se creara un commit de merge para conservar el registro de la integracion.' }
    Write-Host 'La rama validada se conserva. Los archivos sin seguimiento no se incorporan al commit.'
    Write-Log 'RESUMEN' ("Origen=$source ($sourceTip); principal=$principal; local=$localOriginal; remoto=$remoteOriginal; base=$baseTip; publicar=$pushEnabled")
    $answer=Read-Host 'Confirmas que la rama esta validada y quieres integrarla en esta principal? [s/N]'
    if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Integracion cancelada.') }
    Require-CleanTracked
    if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $active -or
        (Invoke-Git @('rev-parse','HEAD')).Trim() -cne $activeTip -or
        (Local-Tip $source) -cne $sourceTip -or (Local-Tip $principal) -cne $localOriginal) { throw 'Las ramas han cambiado durante la confirmacion. Repite el BAT.' }
    if ($pushEnabled) {
        if ((Get-GitHubRepo $remote) -cne $repoName -or (Remote-PrincipalTip) -cne $remoteOriginal) { throw 'El destino o la principal remota han cambiado. Repite el BAT.' }
    }
    Assert-LocalPathsSafeForIntegration -RemoteTip $baseTip
    Assert-LocalPathsSafeForIntegration -RemoteTip $sourceTip
    $backupRoot = 'refs/git-backup/' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N')
    [void](Invoke-Git @('update-ref',($backupRoot+'/rama-validada'),$sourceTip,('0' * $sourceTip.Length)))
    if ($localOriginal) { [void](Invoke-Git @('update-ref',($backupRoot+'/principal-anterior'),$localOriginal,('0' * $localOriginal.Length))) }
    Write-Log 'RECUPERACION' $backupRoot
    Phase 3 'Seleccion de principal e integracion'
    if ($localOriginal) { [void](Invoke-Git @('switch','--no-overwrite-ignore',$principal)) }
    else { [void](Invoke-Git @('switch','--no-overwrite-ignore','-c',$principal,$baseTip)) }
    $principalTouched=$true
    if ((Local-Tip $principal) -cne $baseTip) {
        Assert-LocalPathsSafeForIntegration -RemoteTip $baseTip
        [void](Invoke-Git @('-c','merge.autostash=false','merge','--no-autostash','--no-overwrite-ignore','--ff-only',$baseTip))
    }
    Require-CleanTracked
    if (-not $alreadyIncluded) {
        Assert-LocalPathsSafeForIntegration -RemoteTip $sourceTip
        $mergeResult=Run 'git' @('-c','merge.autostash=false','merge','--no-autostash','--no-overwrite-ignore','--no-ff','--no-edit','-m',"Merge validated branch $source into $principal",$sourceTip)
        if ($mergeResult.Code -ne 0) {
            $pending=Run 'git' @('rev-parse','--quiet','--verify','MERGE_HEAD')
            $mergePending=$pending.Code -eq 0
            throw ("La integracion no ha terminado. Revisa git status. No se subira la principal.`n"+$mergeResult.Text)
        }
    }
    $finalTip=Local-Tip $principal
    if (-not (Is-Ancestor $sourceTip $finalTip) -or -not (Is-Ancestor $baseTip $finalTip)) { throw 'No se puede verificar que la principal contenga los dos historiales.' }
    Require-CleanTracked
    Write-Host "Integracion local verificada: $principal en $finalTip" -ForegroundColor Green
    Phase 4 'Subida opcional'
    if ($pushEnabled) {
        Write-Host "Destino: https://github.com/$repoName"
        Write-Host "Rama: $principal; commit a subir: $finalTip"
        Write-Host 'Revisa o prueba la integracion antes de confirmar la subida.'
        $upload=Read-Host 'Subir ahora la principal a GitHub? [s/N]'
        if ($upload -match '^s(i|\u00ed)?$') {
            Require-CleanTracked
            if ((Invoke-Git @('symbolic-ref','--short','HEAD')).Trim() -cne $principal -or (Local-Tip $principal) -cne $finalTip) { throw 'La principal ha cambiado. No se sube; repite la revision.' }
            if ((Get-GitHubRepo $remote) -cne $repoName) { throw 'El repositorio de destino ha cambiado.' }
            $nowRemote=Remote-PrincipalTip
            if ($nowRemote -cne $remoteOriginal -and $nowRemote -cne $finalTip) { throw 'La principal remota ha cambiado. La integracion local se conserva; sincroniza y revisa antes de subir.' }
            if ($nowRemote -cne $finalTip) {
                $pushAttempted=$true
                [void](Invoke-Git (@($credentialArgs)+@('-c','push.followTags=false','push','--no-follow-tags','--recurse-submodules=no','--',$httpsUrl,"${finalTip}:refs/heads/$principal")))
            }
            if ((Remote-PrincipalTip) -cne $finalTip) { throw 'No se puede verificar la subida de la principal.' }
            $pushVerified=$true
            $outcome='Correcto: integracion local y subida verificadas'
        }
        else { $outcome='Correcto: integracion local conservada; subida no confirmada' }
    }
    else { $outcome='Correcto: integracion local verificada; sin subida a GitHub' }
    $exitCode=0
}
catch {
    if ($_.Exception -is [OperationCanceledException]) { $outcome='Cancelado por el usuario'; $exitCode=0 }
    else { $outcome='Error: '+$_.Exception.Message; Write-Host $outcome -ForegroundColor Red }
    Write-Log 'RESULTADO' $outcome
}
finally {
    if ($temporaryRef) {
        $exists=Run 'git' @('show-ref','--verify','--hash',$temporaryRef)
        if ($exists.Code -eq 0) {
            $clean=Run 'git' @('update-ref','-d',$temporaryRef,$exists.Text.Trim())
            if ($clean.Code -ne 0) { Write-Host ('Referencia temporal conservada: '+$temporaryRef) -ForegroundColor Yellow }
        }
    }
    Phase 5 'Resultado'
    Write-Host $outcome
    if ($principalTouched) { Write-Host ('Rama seleccionada: '+$principal) }
    if ($finalTip) { Write-Host ('Commit de la principal: '+$finalTip) }
    if ($source) { Write-Host ('Rama validada conservada: '+$source) }
    if ($mergePending) { Write-Host 'Fusion pendiente: resuelve y confirma los conflictos o cancela con git merge --abort. No se ha subido la principal.' -ForegroundColor Yellow }
    if ($backupRoot) { Write-Host ('Referencias de recuperacion: '+$backupRoot); Write-Log 'RECUPERACION' $backupRoot }
    if ($pushAttempted -and -not $pushVerified) { Write-Host 'Subida no verificada. La integracion local se conserva; revisa GitHub y el log. El servidor puede exigir una pull request.' -ForegroundColor Yellow }
    if ($logFile) { Write-Host ('Log: '+$logFile); Write-Log 'RESULTADO' $outcome }
}
exit $exitCode
