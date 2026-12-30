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
set "OPT_ADD=--add"
set "OPT_NO_ADD=--no-add"
set "OPT_PUSH=--push"
set "OPT_NO_PUSH=--no-push"
set "OPT_SHOW_SUMMARY=--show-summary"
set "OPT_HIDE_SUMMARY=--hide-summary"

:default_options
rem 1 = mostrar comandos y salida informativa de Git; 0 = ocultar ambos.
rem Preguntas, listas para decidir y errores siguen visibles; el log registra comandos y resultados.
set "MOSTRAR_COMANDOS_GIT=0"
rem 1 = listar y elegir archivos, incluidos nuevos; 0 = actualizar automaticamente solo los ya versionados en HEAD.
set "ANADIR_ARCHIVOS=0"
rem 1 = trabajar con el remoto y subir la rama; 0 = trabajar solo en local.
set "SUBIR_RAMA=0"
rem 1 = mostrar tambien el resumen final en consola; 0 = guardarlo solo en el log.
set "MOSTRAR_RESUMEN_FINAL=1"
set "COMMIT_MESSAGE="
set "COMMIT_MESSAGE_SET="
set "USAGE_EXIT_CODE=1"
set "COMMIT_FILE=%~f0"
:parse_parameters
if "%~1"=="" goto :parameters_done
if /I "%~1"=="%OPT_HELP%" goto :show_help
if /I "%~1"=="%OPT_HELP_SHORT%" goto :show_help
if /I "%~1"=="%OPT_HIDE_COMMANDS%" goto :hide_commands
if /I "%~1"=="%OPT_SHOW_COMMANDS%" goto :show_commands
if /I "%~1"=="%OPT_NO_ADD%" goto :skip_add
if /I "%~1"=="%OPT_ADD%" goto :enable_add
if /I "%~1"=="%OPT_NO_PUSH%" goto :skip_push
if /I "%~1"=="%OPT_PUSH%" goto :enable_push
if /I "%~1"=="%OPT_SHOW_SUMMARY%" goto :show_summary
if /I "%~1"=="%OPT_HIDE_SUMMARY%" goto :hide_summary
set "ARGUMENT=%~1"
if "%ARGUMENT:~0,2%"=="--" goto :usage
if defined COMMIT_MESSAGE_SET goto :usage
set "COMMIT_MESSAGE=%~1"
set "COMMIT_MESSAGE_SET=1"
shift /1
goto :parse_parameters
:hide_commands
set "MOSTRAR_COMANDOS_GIT=0"
shift /1
goto :parse_parameters
:show_commands
set "MOSTRAR_COMANDOS_GIT=1"
shift /1
goto :parse_parameters
:skip_add
set "ANADIR_ARCHIVOS=0"
shift /1
goto :parse_parameters
:enable_add
set "ANADIR_ARCHIVOS=1"
shift /1
goto :parse_parameters
:skip_push
set "SUBIR_RAMA=0"
shift /1
goto :parse_parameters
:enable_push
set "SUBIR_RAMA=1"
shift /1
goto :parse_parameters
:show_summary
set "MOSTRAR_RESUMEN_FINAL=1"
shift /1
goto :parse_parameters
:hide_summary
set "MOSTRAR_RESUMEN_FINAL=0"
shift /1
goto :parse_parameters
:parameters_done
if not "%~2"=="" goto :usage
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -Command "$s=[IO.File]::ReadAllText($env:COMMIT_FILE); & ([scriptblock]::Create(($s -split '(?m)^# POWERSHELL\r?$',2)[1]))"
set "EXIT_CODE=%ERRORLEVEL%"
goto :finish
:show_help
set "USAGE_EXIT_CODE=0"
goto :usage
:usage
echo Uso: %~nx0 ["Commit message"] [%OPT_HIDE_COMMANDS% ^| %OPT_SHOW_COMMANDS%] [%OPT_NO_ADD% ^| %OPT_ADD%] [%OPT_NO_PUSH% ^| %OPT_PUSH%] [%OPT_SHOW_SUMMARY% ^| %OPT_HIDE_SUMMARY%]
echo Sin parametros: %~nx0
echo Sin parametros se usan las variables al principio del archivo.
echo Valores actuales ^(0=no, 1=si^): comandos=%MOSTRAR_COMANDOS_GIT% add=%ANADIR_ARCHIVOS% push=%SUBIR_RAMA% resumen=%MOSTRAR_RESUMEN_FINAL%
echo Con mensaje: %~nx0 "Corrige la lectura de adquisiciones"
echo Ocultar comandos y resultados informativos: %~nx0 %OPT_HIDE_COMMANDS%
echo Con mensaje y sin comandos: %~nx0 "Corrige la lectura" %OPT_HIDE_COMMANDS%
echo Mostrar comandos y resultados informativos: %~nx0 %OPT_SHOW_COMMANDS%
echo Preparar archivos elegidos: %~nx0 %OPT_ADD%
echo Commit automatico de modificados/eliminados ya versionados, sin archivos nuevos: %~nx0 %OPT_NO_ADD%
echo Solo local aunque haya remotos: %~nx0 %OPT_NO_PUSH%
echo Consultar GitHub y subir la rama: %~nx0 %OPT_PUSH%
echo Mostrar resumen final tambien en consola: %~nx0 %OPT_SHOW_SUMMARY%
echo Resumen final solo en el log: %~nx0 %OPT_HIDE_SUMMARY%
echo Ver esta ayuda sin ejecutar Git: %~nx0 %OPT_HELP%
echo Los parametros tienen prioridad sobre los valores internos. Si se repiten, prevalece el ultimo.
echo Ver ayuda: %~nx0 %OPT_HELP% ^| %OPT_HELP_SHORT%
echo Ejemplo en PowerShell: ^& ".\%~nx0" "Corrige la lectura" %OPT_ADD% %OPT_PUSH%
echo Nombres de los parametros editables en el bloque :option_names de este BAT.
echo Se pide confirmar la rama, el repositorio y los archivos seleccionados.
echo Solo se solicita un mensaje si hay cambios nuevos y no se ha indicado.
echo Permite elegir archivos y crear el commit; si no hay remoto, permite configurar GitHub o trabajar solo en local.
set "EXIT_CODE=%USAGE_EXIT_CODE%"
:finish
pause
endlocal & exit /b %EXIT_CODE%
# POWERSHELL
# Permite seleccionar archivos, crea un commit si procede y publica la rama actual.
$ErrorActionPreference = 'Stop'
$optionNames = @{
    Help = $env:OPT_HELP
    HelpShort = $env:OPT_HELP_SHORT
    ShowCommands = $env:OPT_SHOW_COMMANDS
    HideCommands = $env:OPT_HIDE_COMMANDS
    Add = $env:OPT_ADD
    NoAdd = $env:OPT_NO_ADD
    Push = $env:OPT_PUSH
    NoPush = $env:OPT_NO_PUSH
    ShowSummary = $env:OPT_SHOW_SUMMARY
    HideSummary = $env:OPT_HIDE_SUMMARY
}
$showGitCommands = $env:MOSTRAR_COMANDOS_GIT -ne '0'
$addSelectedFiles = $env:ANADIR_ARCHIVOS -ne '0'
$pushEnabled = $env:SUBIR_RAMA -ne '0'
$showPendingSummary = $env:MOSTRAR_RESUMEN_FINAL -ne '0'
$messageFile = $null
$pathspecFile = $null
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$resultCode = 1
$commitCreated = $false
$integrationState = @{ Completed = $false; MergeCommitCreated = $false }
$stashState = @{ Hash = $null; Restored = $false; RestoreAttempted = $false }
$recoveryState = @{ Directory = $null; Manifest = $null; LocalRef = $null; RemoteRef = $null; StashRef = $null }
$reportState = @{ Csv = $null; Txt = $null; Count = 0; Branch = $null }
$pendingState = @{ Root = $null; DecisionReached = $false; Paths = @(); AddAttempted = $false; AddSucceeded = $false; CommitAttempted = $false; Error = $null; Csv = $null }
$remoteState = @{ Name = $null; LocalOnly = (-not $pushEnabled); Synchronized = $false; PushAttempted = $false; PushPerformed = $false; PushSkipped = $false }
$executionState = @{ NoPending = $false }
$runInfo = @{ Branch = $null; Remote = $null; Destination = $null; Created = $null; Uploaded = $null; Merged = $null; LastLocal = $null }
$logState = @{ Path = $null; Pending = (New-Object 'System.Collections.Generic.List[string]'); WriteFailed = $false; Outcome = 'Interrumpido o incompleto' }
function Protect-LogText {
    param([string]$Text)
    if ($null -eq $Text) { return '' }
    $safe = $Text -replace '(?i)(https?://)[^/\s@]+@','$1<credenciales>@'
    $safe = $safe -replace '(?i)\b(?:gh[pousr]_[A-Za-z0-9_]+|github_pat_[A-Za-z0-9_]+)\b','<token oculto>'
    $safe = $safe -replace '(?i)(authorization:\s*(?:bearer|basic)\s+)\S+','$1<oculto>'
    # Git usa NUL para separar rutas. Representarlo de forma legible en el log.
    return $safe.Replace([string][char]0,' <NUL> ')
}

function Write-RunLog {
    param([string]$Kind, [string]$Text)
    $safe = Protect-LogText -Text $Text
    $stamp = [DateTimeOffset]::Now.ToString('yyyy-MM-dd HH:mm:ss.fff zzz')
    $rows = foreach ($line in ($safe -split '\r\n|\n|\r')) {
        '[{0}] [{1}] {2}' -f $stamp,$Kind,$line
    }
    $entry = ($rows -join [Environment]::NewLine) + [Environment]::NewLine
    if (-not $logState.Path) {
        [void]$logState.Pending.Add($entry)
        return
    }
    try {
        [IO.File]::AppendAllText($logState.Path,$entry,(New-Object System.Text.UTF8Encoding($false)))
    }
    catch {
        if (-not $logState.WriteFailed) {
            Write-Host 'AVISO: No se puede escribir el log; puede quedar incompleto.' -ForegroundColor Yellow
        }
        $logState.WriteFailed = $true
    }
}

function Initialize-RunLog {
    param([string]$Directory)
    [void][IO.Directory]::CreateDirectory($Directory)
    $name = 'hacer_commit_' + [DateTime]::Now.ToString('yyyyMMdd_HHmmss_fff') + '_' + [guid]::NewGuid().ToString('N') + '.log'
    $path = Join-Path $Directory $name
    [IO.File]::WriteAllText($path,($logState.Pending -join ''),(New-Object System.Text.UTF8Encoding($false)))
    $logState.Path = $path
    $logState.Pending.Clear()
    Write-Host "Log de esta ejecucion: $path" -ForegroundColor Cyan
}

function Write-GitResultLog {
    param([int]$Code, [string]$Text)
    if ([string]::IsNullOrEmpty($Text)) { Write-RunLog -Kind 'SALIDA' -Text '(sin salida)' }
    else { Write-RunLog -Kind 'SALIDA' -Text $Text }
    Write-RunLog -Kind 'EXIT' -Text ([string]$Code)
}

function Show-GitOutput {
    param($Result, [switch]$Essential)
    if (-not $Result.Text) { return }
    if ($showGitCommands -or $Essential -or $Result.Code -ne 0) {
        Write-Host $Result.Text
    }
    else {
        # No ocultar avisos o errores emitidos por comandos que terminan con codigo 0.
        foreach ($line in ($Result.Text -split '\r?\n')) {
            if ($line -match '(?i)^\s*(fatal:|error:|CONFLICT\b|warning:)') { Write-Host $line }
        }
    }
}

function Invoke-GitLive {
    param([string[]]$GitArgs, [switch]$PrivateOutput, [switch]$HideInformationalOutput)
    $ErrorActionPreference = 'Continue'
    Show-GitCommand -GitArgs $GitArgs
    if ($PrivateOutput) {
        Write-RunLog -Kind 'SALIDA' -Text '(salida de autenticacion visible solo en consola; codigos y credenciales no se guardan)'
    }
    $hiddenLines = New-Object 'System.Collections.Generic.List[string]'
    $displayInfo = $showGitCommands -and -not $HideInformationalOutput
    # El login debe seguir mostrando el codigo y las instrucciones incluso en modo silencioso.
    & git @GitArgs 2>&1 | ForEach-Object {
        $line = $_.ToString()
        $important = $line -match '(?i)^\s*(fatal:|error:|CONFLICT\b|warning:)|(?:password|passphrase|\bPIN\b)[^:\r\n]*:\s*$|^\s*(?:enter|type|provide|please enter).*(?:password|passphrase|\bPIN\b|code)|press (?:enter|return)|\?\s*(?:\[[^\]]+\])?\s*:?\s*$'
        if ($displayInfo -or $PrivateOutput -or $important) {
            Write-Host $line
        }
        else { [void]$hiddenLines.Add($line) }
        if (-not $PrivateOutput) { Write-RunLog -Kind 'SALIDA' -Text $line }
    }
    $code = $LASTEXITCODE
    # Si falla, mostrar tambien el contexto que se habia ocultado, incluidos mensajes de hooks.
    if ($code -ne 0 -and -not $displayInfo -and -not $PrivateOutput) {
        foreach ($line in $hiddenLines) { Write-Host $line }
    }
    Write-RunLog -Kind 'EXIT' -Text ([string]$code)
    return $code
}

function Show-GitCommand {
    param([string[]]$GitArgs)
    # Formatear sin evaluar el texto. El log conserva siempre el comando.
    $displayArgs = foreach ($argument in $GitArgs) {
        if ($argument -match '^[A-Za-z0-9_./:=@,+-]+$') {
            $argument
        }
        else {
            "'" + $argument.Replace("'", "''") + "'"
        }
    }
    $command = 'git ' + ($displayArgs -join ' ')
    if ($showGitCommands) { Write-Host ('> ' + $command) -ForegroundColor DarkCyan }
    Write-RunLog -Kind 'CMD' -Text $command
}

function Invoke-GitResult {
    param([string[]]$GitArgs)
    $ErrorActionPreference = 'Continue'
    Show-GitCommand -GitArgs $GitArgs
    $lines = @(& git @GitArgs 2>&1)
    $code = $LASTEXITCODE
    Write-GitResultLog -Code $code -Text (($lines | ForEach-Object { $_.ToString() }) -join "`n")
    [pscustomobject]@{
        Code = $code
        Text = (($lines | ForEach-Object { $_.ToString() }) -join "`n")
    }
}
function Select-GitRemote {
    param([string]$BranchName)
    $configured = Invoke-GitResult -GitArgs @('remote')
    if ($configured.Code -ne 0) { throw 'No se pueden consultar los remotos del repositorio.' }
    $remotes = @($configured.Text -split '\r?\n' | ForEach-Object { $_.Trim() } | Where-Object { $_ })
    if ($remotes.Count -eq 0) {
        Write-Host "`nNo hay ningun remoto configurado." -ForegroundColor Yellow
        Write-Host 'Introduce la URL HTTPS de un repositorio existente de GitHub para configurar la conexion.'
        Write-Host 'Ejemplo: https://github.com/usuario/repositorio.git'
        Write-Host 'Si pulsas Intro sin escribir nada, esta ejecucion trabajara solo en local.'
        while ($true) {
            $urlInput = Read-Host 'URL de GitHub (Intro = solo local)'
            if ([string]::IsNullOrWhiteSpace($urlInput)) {
                $remoteState.LocalOnly = $true
                Write-RunLog -Kind 'MODO' -Text 'Solo local: no se configura remoto ni se consulta o sube a GitHub.'
                Write-Host 'Modo solo local. Podras seleccionar archivos y crear el commit sin subirlo.' -ForegroundColor Cyan
                return $null
            }
            $urlInput = $urlInput.Trim().TrimEnd('/')
            if ($urlInput -notmatch '^https://github\.com/[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+$') {
                Write-Host 'URL no valida. Usa https://github.com/usuario/repositorio.git, sin credenciales ni paginas /tree/ o /blob/.' -ForegroundColor Yellow
                continue
            }
            # No sobrescribir una configuracion creada externamente mientras se esperaba la URL.
            $remotesNow = Invoke-GitResult -GitArgs @('remote')
            if ($remotesNow.Code -ne 0 -or $remotesNow.Text.Trim()) {
                throw 'La configuracion de remotos ha cambiado o no se puede comprobar. Ejecuta de nuevo el BAT para detectarla.'
            }
            $createdName = 'origin'
            $added = Invoke-GitResult -GitArgs @('remote','add',$createdName,$urlInput)
            Show-GitOutput -Result $added
            if ($added.Code -ne 0) { throw 'No se ha podido configurar el remoto. No se prepararan archivos ni se creara el commit.' }
            Write-Host "Remoto '$createdName' configurado: $urlInput" -ForegroundColor Green
            Write-Host 'La conexion queda guardada para las siguientes ejecuciones.'
            return $createdName
        }
    }
    # Respetar primero el destino de push configurado y despues el seguimiento de la rama.
    $mustChoose = $false
    foreach ($key in @("branch.$BranchName.pushRemote",'remote.pushDefault',"branch.$BranchName.remote")) {
        $setting = Invoke-GitResult -GitArgs @('config','--get',$key)
        if ($setting.Code -eq 1) { continue }
        if ($setting.Code -ne 0) { throw "No se puede consultar la configuracion $key." }
        $preferred = $setting.Text.Trim()
        $remoteMatches = @($remotes | Where-Object { $_ -ceq $preferred })
        if ($remoteMatches.Count -eq 1) {
            Write-Host "Remoto detectado para esta rama: $preferred" -ForegroundColor Cyan
            return $preferred
        }
        Write-Host "AVISO: La configuracion $key no apunta a un remoto disponible para subir." -ForegroundColor Yellow
        $mustChoose = $true
        break
    }
    if ($remotes.Count -eq 1 -and -not $mustChoose) {
        Write-Host "Unico remoto detectado: $($remotes[0])" -ForegroundColor Cyan
        return $remotes[0]
    }
    Write-Host "`nElige el remoto al que quieres subir esta rama:" -ForegroundColor Cyan
    for ($i = 0; $i -lt $remotes.Count; $i++) {
        Write-Host ('[{0}] {1}' -f ($i+1),$remotes[$i])
    }
    while ($true) {
        $answer = Read-Host 'Numero del remoto (Intro para cancelar)'
        if ([string]::IsNullOrWhiteSpace($answer)) {
            Write-Host 'Operacion cancelada antes de preparar cambios o subir commits.' -ForegroundColor Yellow
            $logState.Outcome = 'Cancelado por el usuario'
            exit 0
        }
        $number = 0
        if ([int]::TryParse($answer.Trim(),[ref]$number) -and $number -ge 1 -and $number -le $remotes.Count) {
            return $remotes[$number-1]
        }
        Write-Host 'Seleccion no valida. Introduce uno de los numeros mostrados.' -ForegroundColor Yellow
    }
}

function ConvertTo-YesNo {
    param([bool]$Value)
    if ($Value) { return ('S' + [char]0x00ED) }
    return 'No'
}

function Write-Phase {
    param([int]$Number, [string]$Title)
    Write-Host ("`n[{0}/6] {1}" -f $Number,$Title) -ForegroundColor Cyan
    Write-RunLog -Kind 'FASE' -Text ("{0}/6 - {1}" -f $Number,$Title)
}

function Write-Step {
    param([string]$State, [string]$Text)
    $color = 'White'
    if ($State -in @('OK','SIN PENDIENTES')) { $color = 'Green' }
    elseif ($State -in @('OMITIDO','INFO')) { $color = 'Gray' }
    elseif ($State -in @('CANCELADO','REVISION NECESARIA','INTERRUMPIDO')) { $color = 'Yellow' }
    elseif ($State -eq 'ERROR') { $color = 'Red' }
    Write-Host ('[{0}] {1}' -f $State,$Text) -ForegroundColor $color
    Write-RunLog -Kind $State -Text $Text
}

function Get-PushDestination {
    param([string]$RemoteName)
    if ([string]::IsNullOrWhiteSpace($RemoteName)) { throw 'No se ha seleccionado un remoto para subir.' }
    $urls = Invoke-GitResult -GitArgs @('remote','get-url','--push','--all',$RemoteName)
    if ($urls.Code -ne 0) { throw "El remoto '$RemoteName' no existe o no tiene URL de subida. Puede haber cambiado durante la ejecucion." }
    $pushUrls = @($urls.Text -split '\r?\n' | Where-Object { $_.Trim() })
    if ($pushUrls.Count -ne 1) { throw "Se requiere una unica URL de subida en el remoto '$RemoteName'." }
    $url = $pushUrls[0].Trim()
    if ($url -notmatch '^https://github\.com/[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+/?$') {
        throw "El remoto '$RemoteName' debe usar HTTPS en github.com, sin credenciales en la URL."
    }
    return $url
}

function Invoke-PreviewGit {
    param([string[]]$GitArgs)
    if ($remoteState.LocalOnly) { throw 'Modo solo local: no se permite consultar el remoto.' }
    # Consultas autenticadas, sin abrir automaticamente un flujo web que pueda quedarse esperando.
    $env:GIT_TERMINAL_PROMPT = '0'
    $env:GCM_INTERACTIVE = 'false'
    $prefix = @('-c','credential.helper=','-c','credential.helper=manager',
        '-c','credential.interactive=false')
    $result = Invoke-GitResult -GitArgs ($prefix + $GitArgs)
    $authError = $result.Text -match '(?i)authentication failed|invalid username|invalid.*token|could not read (username|password)|terminal prompts disabled|interactiv(e|ity).*disabled|cannot prompt|authentication required|requires.*interaction|cannot.*interact|no credentials|HTTP[^\r\n]*401|user interactivity.*disabled'
    if ($result.Code -ne 0 -and $authError) {
        $gcm = Invoke-GitResult -GitArgs @('credential-manager','--version')
        if ($gcm.Code -ne 0) { throw 'Instala Git Credential Manager para consultar y subir a GitHub.' }
        Write-Host 'Se necesita iniciar sesion para consultar los commits remotos.'
        Write-Host 'Introduce en https://github.com/login/device el codigo que aparezca a continuacion.'
        Write-Host 'Esta autenticacion todavia no crea commits ni realiza ninguna subida.'
        try { Start-Process 'https://github.com/login/device' }
        catch { Write-Host 'Abre manualmente https://github.com/login/device.' }
        $env:GCM_INTERACTIVE = 'true'
        $ErrorActionPreference = 'Continue'
        # Enviar la salida a la consola sin contaminar el objeto devuelto por la funcion.
        $loginCode = Invoke-GitLive -GitArgs @('credential-manager','github','login','--force','--device') -PrivateOutput
        $ErrorActionPreference = 'Stop'
        if ($loginCode -ne 0) { throw 'No se ha completado el inicio de sesion. No se prepararan cambios ni se subiran commits.' }
        $env:GCM_INTERACTIVE = 'false'
        $result = Invoke-GitResult -GitArgs ($prefix + $GitArgs)
    }
    return $result
}

function Assert-IntegrationReady {
    foreach ($operation in @('MERGE_HEAD','CHERRY_PICK_HEAD','REVERT_HEAD','rebase-merge','rebase-apply')) {
        $operationPath = Invoke-GitResult -GitArgs @('rev-parse','--git-path',$operation)
        if ($operationPath.Code -ne 0) { throw 'No se pueden comprobar las operaciones Git pendientes.' }
        if (Test-Path -LiteralPath $operationPath.Text.Trim()) {
            throw 'Hay una operacion Git pendiente. Finalizala o cancelala antes de continuar con el BAT.'
        }
    }
    $unmerged = Invoke-GitResult -GitArgs @('ls-files','--unmerged')
    if ($unmerged.Code -ne 0 -or $unmerged.Text) {
        throw 'Hay conflictos pendientes o no se pueden comprobar. No se creara un stash ni se incorporaran commits remotos.'
    }
}

function Get-LocalWorkState {
    $stateArgs = @('--no-optional-locks','status','--porcelain','--untracked-files=all')
    $state = Invoke-GitResult -GitArgs $stateArgs
    if ($state.Code -ne 0) { throw 'No se puede comprobar el estado de los cambios locales.' }
    return $state.Text
}

function Write-RecoveryManifest {
    if (-not $recoveryState.Directory) { return }
    $text = @(
        'Copia previa a la union de historiales independientes.',
        ('Fecha: ' + [DateTimeOffset]::Now.ToString('o')),
        ('Rama original: ' + $recoveryState.Branch),
        ('Repositorio: ' + $recoveryState.Destination),
        ('Referencia del commit local original: ' + $recoveryState.LocalRef),
        ('Referencia del commit remoto original: ' + $recoveryState.RemoteRef),
        ('Referencia de cambios y archivos locales guardados: ' + $recoveryState.StashRef),
        ('Copia del lanzador utilizado: ' + (Join-Path $recoveryState.Directory 'lanzador-original.bat')),
        '',
        'Las referencias refs/git-backup/ mantienen accesibles los objetos guardados.',
        'Para revisar los puntos de partida: git show --stat <referencia>',
        'Si Git muestra una fusion pendiente, finalizala o usa git merge --abort antes de restaurar cambios.',
        'Si ya se intento aplicar el stash, revisa git status y resuelve el estado parcial antes de volver a aplicarlo.',
        'Desde la rama correcta y un directorio limpio, restaurar un stash aun no aplicado: git stash apply --index <referencia-del-stash>',
        'Para extraer archivos nuevos no ignorados sin sobrescribir los del proyecto: git archive --format=zip --output=<ruta-nueva.zip> "<referencia-del-stash>^3"',
        'No uses reset --hard ni elimines estas referencias hasta comprobar que has recuperado todo.'
    ) -join [Environment]::NewLine
    $manifest = Join-Path $recoveryState.Directory 'recuperacion.txt'
    [IO.File]::WriteAllText($manifest,$text,(New-Object System.Text.UTF8Encoding($false)))
    $recoveryState.Manifest = $manifest
}

function New-UnrelatedRecovery {
    param([string]$LocalHash, [string]$RemoteHash, [string]$BranchName, [string]$Destination)
    $gitDirectory = Invoke-GitResult -GitArgs @('rev-parse','--absolute-git-dir')
    if ($gitDirectory.Code -ne 0) { throw 'No se puede localizar el directorio Git para crear la copia de recuperacion.' }
    $id = [DateTime]::Now.ToString('yyyyMMdd_HHmmss_fff') + '-' + [guid]::NewGuid().ToString('N')
    $directory = Join-Path (Join-Path $gitDirectory.Text.Trim() 'git-recovery') $id
    [void][IO.Directory]::CreateDirectory($directory)
    $recoveryState.Directory = $directory
    [IO.File]::Copy($env:COMMIT_FILE,(Join-Path $directory 'lanzador-original.bat'),$true)
    $recoveryState.Branch = $BranchName
    $recoveryState.Destination = $Destination
    $prefix = 'refs/git-backup/' + $id
    $localRef = $prefix + '/local'
    $remoteRef = $prefix + '/remoto'
    $localSaved = Invoke-GitResult -GitArgs @('update-ref','--create-reflog',$localRef,$LocalHash)
    if ($localSaved.Code -ne 0) { throw 'No se puede guardar el punto de partida local. No se uniran los historiales.' }
    $recoveryState.LocalRef = $localRef
    $remoteSaved = Invoke-GitResult -GitArgs @('update-ref','--create-reflog',$remoteRef,$RemoteHash)
    if ($remoteSaved.Code -ne 0) { throw 'No se puede guardar el punto de partida remoto. No se uniran los historiales.' }
    $recoveryState.RemoteRef = $remoteRef
    Write-RecoveryManifest
    Write-Host "Copia de recuperacion: $($recoveryState.Manifest)" -ForegroundColor Cyan
    Write-RunLog -Kind 'RECUPERACION' -Text ("Local: $localRef; remoto: $remoteRef; instrucciones: $($recoveryState.Manifest)")
}

function Pin-RecoveryStash {
    if (-not $recoveryState.LocalRef -or -not $stashState.Hash) { return }
    $prefix = $recoveryState.LocalRef.Substring(0,$recoveryState.LocalRef.Length - '/local'.Length)
    $stashRef = $prefix + '/archivos-locales'
    $saved = Invoke-GitResult -GitArgs @('update-ref','--create-reflog',$stashRef,$stashState.Hash)
    if ($saved.Code -ne 0) { throw 'El stash existe, pero no se pudo fijar su referencia de recuperacion. No se uniran los historiales.' }
    $recoveryState.StashRef = $stashRef
    Write-RecoveryManifest
    Write-Host "Referencia de tus cambios y archivos locales: $stashRef" -ForegroundColor Cyan
    Write-RunLog -Kind 'RECUPERACION' -Text ("Stash fijado: $stashRef; objeto: $($stashState.Hash)")
}

function Save-LocalWork {
    if (-not (Get-LocalWorkState)) { return }
    $label = 'git-auto-' + [guid]::NewGuid().ToString('N')
    Write-Host "`nGuardando cambios y archivos nuevos no ignorados en un stash temporal..."
    $stashArgs = @('stash','push','--include-untracked','-m',$label)
    $saved = Invoke-GitResult -GitArgs $stashArgs
    # Identificar solo el stash creado por esta ejecucion, incluso si Git devuelve un error parcial.
    $top = Invoke-GitResult -GitArgs @('rev-parse','--verify','refs/stash')
    if ($top.Code -eq 0) {
        $subject = Invoke-GitResult -GitArgs @('log','-1','--format=%s',$top.Text.Trim(),'--')
        if ($subject.Code -eq 0 -and $subject.Text.Contains($label)) {
            $stashState.Hash = $top.Text.Trim()
            Write-Host "Stash de esta ejecucion: $($stashState.Hash)"
        }
    }
    Show-GitOutput -Result $saved
    if ($saved.Code -ne 0 -or -not $stashState.Hash) {
        throw 'No se pudo completar o identificar el guardado temporal. Revisa git status y git stash list. No se incorporaran commits remotos.'
    }
    # Un .gitignore no seguido puede haberse guardado en el stash: sus carpetas
    # ignoradas pueden aparecer temporalmente como no seguidas. No moverlas ni
    # recorrerlas; la fusion --no-overwrite-ignore impide sobrescribir archivos locales.
    $trackedState = Invoke-GitResult -GitArgs @('--no-optional-locks','status','--porcelain','--untracked-files=no')
    if ($trackedState.Code -ne 0 -or $trackedState.Text) {
        throw 'Quedan cambios en archivos seguidos o submodulos, o no se pueden comprobar. No se incorporaran commits remotos. El stash creado se conserva.'
    }
}

function Restore-LocalWork {
    if (-not $stashState.Hash) { return }
    $stashState.RestoreAttempted = $true
    Write-Host "`nRecuperando los cambios locales y su estado de preparacion original..."
    # apply por identificador estable: nunca hacer pop sobre un stash anterior del usuario.
    $restored = Invoke-GitResult -GitArgs @('stash','apply','--index',$stashState.Hash)
    Show-GitOutput -Result $restored
    if ($restored.Code -ne 0) {
        throw 'No se ha podido restaurar completamente el stash. Puede haber conflictos o una restauracion parcial. El stash se conserva; no se hara commit adicional ni push.'
    }
    $stashState.Restored = $true
    # Eliminar exclusivamente la entrada propia despues de confirmar que apply ha terminado bien.
    $entries = Invoke-GitResult -GitArgs @('stash','list','--format=%gd%x09%H')
    $ownEntry = $null
    if ($entries.Code -eq 0) {
        foreach ($line in ($entries.Text -split '\r?\n')) {
            $fields = $line -split "`t"
            if ($fields.Count -eq 2 -and $fields[1] -eq $stashState.Hash) {
                $ownEntry = $fields[0]
                break
            }
        }
    }
    if ($ownEntry) {
        $entryNow = Invoke-GitResult -GitArgs @('rev-parse','--verify',$ownEntry)
        if ($entryNow.Code -eq 0 -and $entryNow.Text.Trim() -eq $stashState.Hash) {
            $dropped = Invoke-GitResult -GitArgs @('stash','drop',$ownEntry)
            if ($dropped.Code -eq 0) {
                $stashState.Hash = $null
            }
        }
    }
    if ($stashState.Hash) {
        Write-Host "AVISO: Cambios restaurados; la copia temporal no se ha eliminado automaticamente: $($stashState.Hash)" -ForegroundColor Yellow
    }
    Write-Host 'Cambios locales recuperados.' -ForegroundColor Green
}

function Invoke-CheckIgnoreBatch {
    param([string[]]$Paths)
    if ($Paths.Count -eq 0) { return [pscustomobject]@{ Code = 1; Text = '' } }
    # Un solo proceso y entrada NUL: evita un comando por archivo y el limite de longitud de Windows.
    $argsToShow = @('check-ignore','--no-index','--verbose','-z','--stdin')
    Show-GitCommand -GitArgs $argsToShow
    Write-RunLog -Kind 'ENTRADA' -Text ("Rutas consultadas por stdin: $($Paths.Count); sin leer sus contenidos")
    $process = New-Object System.Diagnostics.Process
    $info = New-Object System.Diagnostics.ProcessStartInfo
    $gitCommand = Get-Command git -CommandType Application -ErrorAction Stop | Select-Object -First 1
    $info.FileName = $gitCommand.Source
    $info.Arguments = 'check-ignore --no-index --verbose -z --stdin'
    $info.WorkingDirectory = (Get-Location).Path
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardInput = $true
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.StandardOutputEncoding = New-Object System.Text.UTF8Encoding($false)
    $info.StandardErrorEncoding = New-Object System.Text.UTF8Encoding($false)
    $process.StartInfo = $info
    $started = $false
    try {
        [void]$process.Start()
        $started = $true
        $stdoutTask = $process.StandardOutput.ReadToEndAsync()
        $stderrTask = $process.StandardError.ReadToEndAsync()
        $bytes = (New-Object System.Text.UTF8Encoding($false)).GetBytes(($Paths -join "`0") + "`0")
        $inputStream = $process.StandardInput.BaseStream
        $inputStream.Write($bytes,0,$bytes.Length)
        $inputStream.Close()
        $process.WaitForExit()
        $stdout = $stdoutTask.GetAwaiter().GetResult()
        $stderr = $stderrTask.GetAwaiter().GetResult()
        $code = $process.ExitCode
        Write-GitResultLog -Code $code -Text $stdout
        if ($stderr) { Write-RunLog -Kind 'STDERR' -Text $stderr }
        if ($code -ne 0 -and $code -ne 1 -and $stderr) { Write-Host $stderr }
        return [pscustomobject]@{ Code = $code; Text = $stdout }
    }
    finally {
        if ($started -and -not $process.HasExited) { $process.Kill(); $process.WaitForExit() }
        $process.Dispose()
    }
}

function Assert-NoIgnoredFilesInRemote {
    param([string]$RemoteHash)
    $remoteTree = Invoke-GitResult -GitArgs @('ls-tree','-r','--name-only','-z',$RemoteHash)
    if ($remoteTree.Code -ne 0) { throw 'No se pueden consultar las rutas del remoto para revisar los ignorados.' }
    $paths = @($remoteTree.Text -split "`0" | Where-Object { $_ })
    $checked = Invoke-CheckIgnoreBatch -Paths $paths
    if ($checked.Code -ne 0 -and $checked.Code -ne 1) {
        throw 'No se pueden comprobar las reglas de ignorados. No se prepararan archivos ni se fusionara o subira nada.'
    }
    if (-not $checked.Text) { return }
    $records = @($checked.Text -split "`0")
    if ($records[-1] -ne '' -or (($records.Count-1) % 4) -ne 0) {
        throw 'No se puede interpretar la respuesta de las reglas de ignorados. Se detiene la operacion.'
    }
    $matchesToReport = @(
        for ($i = 0; $i + 3 -lt $records.Count; $i += 4) {
            # Una regla ! reincluye la ruta; no es una coincidencia ignorada.
            if ($records[$i+2].StartsWith('!')) { continue }
            [pscustomobject]@{ Path = $records[$i+3]; Source = $records[$i]; Line = $records[$i+1]; Pattern = $records[$i+2] }
        }
    )
    if ($matchesToReport.Count -eq 0) { return }
    $rootResult = Invoke-GitResult -GitArgs @('rev-parse','--show-toplevel')
    $gitDirectory = Invoke-GitResult -GitArgs @('rev-parse','--absolute-git-dir')
    $localIndex = Invoke-GitResult -GitArgs @('ls-files','-z')
    if ($rootResult.Code -ne 0 -or $gitDirectory.Code -ne 0 -or $localIndex.Code -ne 0) {
        throw 'No se puede preparar el informe de archivos ignorados del remoto. Se detiene la operacion.'
    }
    $comparer = [StringComparer]::Ordinal
    if ([IO.Path]::DirectorySeparatorChar -eq [char]92) { $comparer = [StringComparer]::OrdinalIgnoreCase }
    $tracked = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($path in ($localIndex.Text -split "`0")) { if ($path) { [void]$tracked.Add($path) } }
    $rows = @(
        foreach ($match in ($matchesToReport | Sort-Object -Property Path)) {
            $diskPath = Join-Path $rootResult.Text.Trim() $match.Path
            $localState = 'No'
            if ([IO.File]::Exists($diskPath)) { $localState = 'Archivo' }
            elseif ([IO.Directory]::Exists($diskPath)) { $localState = 'Carpeta' }
            $versioned = if ($tracked.Contains($match.Path)) { 'Si' } else { 'No' }
            [pscustomobject]@{
                Remoto = $remoteState.Name
                Rama = $reportState.Branch
                CommitRemoto = $RemoteHash
                Ruta = $match.Path
                ArchivoReglas = $match.Source
                Linea = $match.Line
                Patron = $match.Pattern
                ExisteLocal = $localState
                VersionadoLocal = $versioned
            }
        }
    )
    $directory = Join-Path $gitDirectory.Text.Trim() 'git-reports'
    [void][IO.Directory]::CreateDirectory($directory)
    $id = [DateTime]::Now.ToString('yyyyMMdd_HHmmss_fff') + '_' + [guid]::NewGuid().ToString('N')
    $csv = Join-Path $directory ('ignorados-en-remoto_' + $id + '.csv')
    $txt = Join-Path $directory ('ignorados-en-remoto_' + $id + '.txt')
    $rows | Export-Csv -LiteralPath $csv -NoTypeInformation -Encoding UTF8
    [IO.File]::WriteAllLines($txt,[string[]]@($rows | ForEach-Object { $_.Ruta }),(New-Object System.Text.UTF8Encoding($false)))
    $reportState.Csv = $csv
    $reportState.Txt = $txt
    $reportState.Count = $rows.Count
    Write-Host "`nREVISION POR LOTES: $($rows.Count) archivos del remoto coinciden con tus reglas locales de ignorados." -ForegroundColor Yellow
    Write-Host "Informe con reglas y detalles: $csv"
    Write-Host "Lista de rutas: $txt"
    Write-Host 'No se decidira archivo por archivo ni se eliminaran archivos automaticamente.'
    Write-Host 'Revisa la lista fuera del BAT y corrige el seguimiento en la rama correspondiente o ajusta tus reglas de .gitignore.'
    Write-Host 'Modificar la lista no cambia el repositorio. Quitar seguimiento no equivale a borrar tus copias locales.'
    Write-RunLog -Kind 'INFORME' -Text ("Ignorados en remoto: $($rows.Count); CSV: $csv; TXT: $txt")
    throw 'Informe exportado. No se ejecutara stash, fusion, commit ni push. Resuelve la lista externamente y vuelve a ejecutar el BAT.'
}

function Assert-IgnoredFilesSafe {
    param([string]$RemoteHash)
    Assert-NoIgnoredFilesInRemote -RemoteHash $RemoteHash
    # Examinar solo rutas versionadas por el remoto; no recorrer ni copiar carpetas ignoradas.
    $rootResult = Invoke-GitResult -GitArgs @('rev-parse','--show-toplevel')
    $remoteTree = Invoke-GitResult -GitArgs @('ls-tree','-r','--name-only','-z',$RemoteHash)
    $localIndex = Invoke-GitResult -GitArgs @('ls-files','-z')
    if ($rootResult.Code -ne 0 -or $remoteTree.Code -ne 0 -or $localIndex.Code -ne 0) {
        throw 'No se puede comprobar si la integracion afectaria a archivos ignorados. No se guardaran cambios ni se fusionara.'
    }
    $comparer = [StringComparer]::Ordinal
    if ([IO.Path]::DirectorySeparatorChar -eq [char]92) { $comparer = [StringComparer]::OrdinalIgnoreCase }
    $tracked = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($path in ($localIndex.Text -split "`0")) {
        if ($path) { [void]$tracked.Add($path) }
    }
    $checked = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($remotePath in ($remoteTree.Text -split "`0")) {
        if (-not $remotePath -or $tracked.Contains($remotePath)) { continue }
        $parts = $remotePath -split '/'
        $candidate = ''
        for ($i = 0; $i -lt $parts.Count; $i++) {
            if ($candidate) { $candidate += '/' }
            $candidate += $parts[$i]
            $diskPath = Join-Path $rootResult.Text.Trim() $candidate
            if ($i -eq $parts.Count-1 -and [IO.Directory]::Exists($diskPath)) {
                Write-Host "Colision: el remoto contiene un archivo en '$candidate', donde tienes una carpeta local." -ForegroundColor Yellow
                throw 'No se fusionara para evitar reemplazar contenido local. Revisa esa ruta antes de continuar.'
            }
            if (-not [IO.File]::Exists($diskPath) -or $tracked.Contains($candidate) -or $checked.Contains($candidate)) { continue }
            [void]$checked.Add($candidate)
            $ignored = Invoke-GitResult -GitArgs @('check-ignore','-q','--',$candidate)
            if ($ignored.Code -eq 0) {
                Write-Host "Colision con archivo local ignorado: $candidate" -ForegroundColor Yellow
                Write-RunLog -Kind 'PROTECCION' -Text ("La integracion se detiene antes del stash/merge para no sobrescribir: $candidate")
                throw 'El remoto coincide con un archivo ignorado existente. Se conserva en su sitio y no se fusiona ni se sube nada.'
            }
            if ($ignored.Code -ne 1) { throw 'No se pueden comprobar las reglas de ignorados para una ruta local. No se fusionara.' }
        }
    }
}

function Integrate-RemoteCommits {
    param([string]$Destination, [string]$BranchName, [string]$LocalHash,
        [string]$RemoteHash, [long]$Ahead, [long]$Behind)
    Write-Host "`nGitHub tiene $Behind commits que faltan en local." -ForegroundColor Yellow
    Write-Host "Rama: $BranchName"
    Write-Host "Remoto seleccionado: $($remoteState.Name)"
    Write-Host "Repositorio: $Destination"
    Write-Host 'Commits remotos que se incorporaran:'
    $remoteLog = Invoke-GitResult -GitArgs @('--no-pager','log','--reverse','--format=%h %s',"${LocalHash}..${RemoteHash}",'--')
    if ($remoteLog.Code -ne 0) { throw 'No se puede mostrar la lista de commits remotos.' }
    Write-Host $remoteLog.Text
    if ($Ahead -gt 0) {
        Write-Host "`nTambien hay $Ahead commits locales pendientes de subir:"
        $localLog = Invoke-GitResult -GitArgs @('--no-pager','log','--reverse','--format=%h %s',"${RemoteHash}..${LocalHash}",'--')
        if ($localLog.Code -ne 0) { throw 'No se puede mostrar la lista de commits locales.' }
        Write-Host $localLog.Text
    }
    Assert-IntegrationReady
    $base = Invoke-GitResult -GitArgs @('merge-base',$LocalHash,$RemoteHash)
    if ($base.Code -ne 0 -and $base.Code -ne 1) {
        Show-GitOutput -Result $base
        throw 'No se puede comprobar si los historiales comparten un ancestro. No se intentara una fusion.'
    }
    $unrelated = $base.Code -eq 1
    Assert-IgnoredFilesSafe -RemoteHash $RemoteHash
    $workBeforeConfirmation = Get-LocalWorkState
    if ($unrelated) {
        Write-Host "`nHISTORIALES INDEPENDIENTES: no hay ningun commit de origen comun." -ForegroundColor Yellow
        Write-Host "Commit local original:  $LocalHash"
        Write-Host "Commit remoto original: $RemoteHash"
        Write-Host 'Comprueba que el repositorio y la rama mostrados son los que quieres unir.'
        Write-Host ('Se creara un commit de fusion que conserve ambos historiales, incluso con {0}.' -f $optionNames.NoAdd)
        Write-Host 'Antes se guardaran puntos de recuperacion y un stash con --include-untracked si hay cambios locales.'
        Write-Host 'El stash respeta .gitignore: incluye cambios preparados, sin preparar y archivos nuevos no ignorados.'
        Write-Host 'Los ignorados permanecen en su sitio. Se comprueba antes si alguna ruta remota coincide con ellos.'
        Write-Host 'Si hay conflictos al fusionar o restaurar, se detendra sin subir nada y la copia se conservara.'
        Write-Host 'La subida a GitHub se confirmara despues de la integracion y la recuperacion de cambios.'
        $answer = Read-Host 'Escribe UNIR para unir estos historiales (Intro para cancelar)'
        $integrationApproved = $answer -and $answer.Trim() -ieq 'UNIR'
    }
    else {
        if ($workBeforeConfirmation) {
            Write-Host 'Tus cambios locales se guardaran con git stash --include-untracked y se recuperaran despues de la integracion.' -ForegroundColor Yellow
            Write-Host 'Se intentara conservar tambien cuales estaban preparados para commit. Los archivos ignorados no se guardan en el stash.'
        }
        if ($Ahead -eq 0) {
            Write-Host "`nSe actualizara la rama por avance directo (fast-forward), sin crear un commit de fusion."
        }
        else {
            Write-Host "`nSe fusionaran ambos historiales y se creara un commit de fusion si no hay conflictos."
            Write-Host 'Los commits locales existentes se conservaran.'
        }
        Write-Host 'El historial remoto ya se ha descargado para compararlo. Ahora se pide permiso para incorporarlo.'
        Write-Host 'Esta confirmacion actualiza archivos locales; la subida se confirmara despues.'
        $answer = Read-Host 'Incorporar estos commits remotos y continuar? [s/N]'
        $integrationApproved = $answer -and $answer.Trim() -match '^s(i|\u00ed)?$'
    }
    if (-not $integrationApproved) {
        Write-Host 'Operacion cancelada. No se han incorporado commits remotos ni se ha realizado ninguna subida.' -ForegroundColor Yellow
        $logState.Outcome = 'Cancelado por el usuario'
        exit 0
    }
    if ((Get-PushDestination -RemoteName $remoteState.Name) -cne $Destination) { throw 'El destino ha cambiado. Ejecuta de nuevo el BAT para confirmar el repositorio.' }
    $branchNow = Invoke-GitResult -GitArgs @('symbolic-ref','--quiet','--short','HEAD')
    $headNow = Invoke-GitResult -GitArgs @('rev-parse','--verify','HEAD')
    if ($branchNow.Code -ne 0 -or $branchNow.Text.Trim() -cne $BranchName -or
        $headNow.Code -ne 0 -or $headNow.Text.Trim() -ne $LocalHash) {
        throw 'La rama o los commits locales han cambiado durante la confirmacion. Ejecuta de nuevo el BAT.'
    }
    $remoteNow = Invoke-PreviewGit -GitArgs @('ls-remote','--exit-code','--heads',$Destination,"refs/heads/$BranchName")
    $confirmedRemoteHash = $null
    foreach ($line in ($remoteNow.Text -split '\r?\n')) {
        $fields = $line -split '\s+'
        if ($fields.Count -eq 2 -and $fields[1] -ceq "refs/heads/$BranchName") { $confirmedRemoteHash = $fields[0] }
    }
    if ($remoteNow.Code -ne 0 -or $confirmedRemoteHash -ne $RemoteHash) {
        throw 'La rama de GitHub ha cambiado o no se puede comprobar. Ejecuta de nuevo el BAT para revisar los commits.'
    }
    Assert-IntegrationReady
    if ((Get-LocalWorkState) -cne $workBeforeConfirmation) {
        throw 'La lista de cambios locales ha cambiado durante la confirmacion. Ejecuta de nuevo el BAT para revisarla.'
    }
    Assert-IgnoredFilesSafe -RemoteHash $RemoteHash
    if ($unrelated) {
        New-UnrelatedRecovery -LocalHash $LocalHash -RemoteHash $RemoteHash -BranchName $BranchName -Destination $Destination
    }
    Save-LocalWork
    if ($unrelated) { Pin-RecoveryStash }
    $mergeArgs = @('-c','merge.autostash=false','merge','--no-autostash','--no-overwrite-ignore')
    if ($unrelated) {
        $mergeArgs += @('--allow-unrelated-histories','--no-ff','--no-edit','-m',"Merge independent GitHub history for $BranchName")
    }
    elseif ($Ahead -eq 0) { $mergeArgs += '--ff-only' }
    else { $mergeArgs += @('--no-ff','--no-edit','-m',"Merge GitHub branch $BranchName") }
    $mergeArgs += $RemoteHash
    Write-Host "`nIncorporando los commits remotos..."
    $ErrorActionPreference = 'Continue'
    $mergeCode = Invoke-GitLive -GitArgs $mergeArgs
    $ErrorActionPreference = 'Stop'
    if ($mergeCode -ne 0) {
        $conflicts = Invoke-GitResult -GitArgs @('ls-files','--unmerged')
        if ($conflicts.Code -eq 0 -and $conflicts.Text) {
            Write-Host 'La fusion tiene conflictos. No se hara commit adicional ni push.' -ForegroundColor Yellow
            Write-Host 'Resuelve los conflictos, prepara los archivos con git add y finaliza la fusion con git commit.'
            Write-Host 'Si prefieres cancelar esta fusion, ejecuta: git merge --abort'
        }
        throw 'Git no ha completado la integracion. Revisa git status y el error anterior antes de continuar.'
    }
    $integrated = Invoke-GitResult -GitArgs @('rev-parse','--verify','HEAD')
    if ($integrated.Code -ne 0) { throw 'La integracion termino, pero no se pudo verificar HEAD. Revisa git status.' }
    $ancestor = Invoke-GitResult -GitArgs @('merge-base','--is-ancestor',$RemoteHash,$integrated.Text.Trim())
    if ($ancestor.Code -ne 0) { throw 'No se ha podido verificar que la rama local incorpore los commits remotos.' }
    $localAncestor = Invoke-GitResult -GitArgs @('merge-base','--is-ancestor',$LocalHash,$integrated.Text.Trim())
    if ($localAncestor.Code -ne 0) { throw 'No se ha podido verificar que la fusion conserve tambien el historial local.' }
    $integrationState.Completed = $true
    $integrationState.MergeCommitCreated = $unrelated -or $Ahead -gt 0
    $runInfo.LastLocal = Get-CommitRecord -Revision $integrated.Text.Trim()
    if ($integrationState.MergeCommitCreated) { $runInfo.Merged = $runInfo.LastLocal }
    Restore-LocalWork
    Write-Host 'Commits remotos incorporados. Se actualizara la lista antes de confirmar la subida.' -ForegroundColor Green
    return $integrated.Text.Trim()
}

function Show-PendingCommits {
    param([string]$Destination, [string]$BranchName)
    $ref = "refs/heads/$BranchName"
    $reportState.Branch = $BranchName
    Write-Host "`nConsultando la rama de destino en GitHub..."
    $remote = Invoke-PreviewGit -GitArgs @('ls-remote','--exit-code','--heads',$Destination,$ref)
    if ($remote.Code -ne 0 -and $remote.Code -ne 2) {
        if ($remote.Text) { Write-Host $remote.Text }
        throw 'No se pueden consultar los commits de GitHub. No se pedira confirmar una lista sin verificar.'
    }
    $local = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',$ref)
    if ($local.Code -ne 0) {
        $headExists = Invoke-GitResult -GitArgs @('rev-parse','--verify','HEAD')
        if ($headExists.Code -eq 0) { throw 'No se puede consultar el commit de la rama local.' }
        Write-Host "`nCommits locales pendientes: ninguno; la rama local aun no tiene commits." -ForegroundColor Cyan
        return ''
    }
    $localHash = $local.Text.Trim()
    $shallow = Invoke-GitResult -GitArgs @('rev-parse','--is-shallow-repository')
    if ($shallow.Code -ne 0 -or $shallow.Text.Trim() -ne 'false') {
        throw 'Se necesita el historial Git completo para comparar los commits. Este repositorio puede ser superficial (shallow).'
    }
    if ($remote.Code -eq 2) {
        Write-Host "`nLa rama no existe todavia en GitHub. Se creara al subirla." -ForegroundColor Yellow
        $range = $localHash
        $count = Invoke-GitResult -GitArgs @('rev-list','--count',$range)
        if ($count.Code -ne 0) { throw 'No se pueden contar los commits locales.' }
        Write-Host "Commits del historial local de la nueva rama: $($count.Text.Trim())" -ForegroundColor Cyan
    }
    else {
        $remoteHash = $null
        foreach ($line in ($remote.Text -split '\r?\n')) {
            $fields = $line -split '\s+'
            if ($fields.Count -eq 2 -and $fields[1] -ceq $ref) { $remoteHash = $fields[0] }
        }
        if (-not $remoteHash) { throw 'La respuesta de GitHub no contiene el commit de la rama solicitada.' }
        if ($remoteHash -eq $localHash) {
            Assert-NoIgnoredFilesInRemote -RemoteHash $remoteHash
            $remoteState.Synchronized = $true
            Write-Step -State 'OK' -Text 'La rama local y GitHub tienen el mismo commit. No hace falta descargar historial ni subir commits existentes.'
            return $localHash
        }
        # Descargar solo objetos, sin cambiar ramas, indice, archivos ni FETCH_HEAD.
        $fetch = Invoke-PreviewGit -GitArgs @('fetch','--no-tags','--no-write-fetch-head',
            '--recurse-submodules=no',$Destination,$ref)
        if ($fetch.Code -ne 0) {
            if ($fetch.Text) { Write-Host $fetch.Text }
            throw 'No se pudo descargar el historial necesario para comparar los commits.'
        }
        $object = Invoke-GitResult -GitArgs @('cat-file','-e',"${remoteHash}^{commit}")
        if ($object.Code -ne 0) {
            throw 'El historial remoto ha cambiado durante la consulta. Ejecuta de nuevo el BAT para actualizar la lista.'
        }
        Assert-NoIgnoredFilesInRemote -RemoteHash $remoteHash
        $counts = Invoke-GitResult -GitArgs @('rev-list','--left-right','--count',"${remoteHash}...${localHash}")
        if ($counts.Code -ne 0) { throw 'No se pueden comparar los historiales local y remoto.' }
        $numbers = $counts.Text.Trim() -split '\s+'
        if ($numbers.Count -ne 2) { throw 'No se pueden interpretar los contadores de commits.' }
        $behind = [long]$numbers[0]
        $ahead = [long]$numbers[1]
        Write-Host "`nCommits locales pendientes de subir: $ahead" -ForegroundColor Cyan
        if ($behind -gt 0) {
            $localHash = Integrate-RemoteCommits -Destination $Destination -BranchName $BranchName -LocalHash $localHash -RemoteHash $remoteHash -Ahead $ahead -Behind $behind
            $after = Invoke-GitResult -GitArgs @('rev-list','--left-right','--count',"${remoteHash}...${localHash}")
            if ($after.Code -ne 0) { throw 'No se pueden actualizar los contadores despues de incorporar los commits remotos.' }
            $updatedNumbers = $after.Text.Trim() -split '\s+'
            if ($updatedNumbers.Count -ne 2 -or [long]$updatedNumbers[0] -ne 0) {
                throw 'No se ha podido verificar que todos los commits remotos esten incorporados.'
            }
            $ahead = [long]$updatedNumbers[1]
            Write-Host "`nCommits locales pendientes de subir tras incorporar los remotos: $ahead" -ForegroundColor Cyan
        }
        if ($ahead -eq 0) {
            $remoteState.Synchronized = $localHash -eq $remoteHash
            Write-Step -State 'OK' -Text 'No quedan commits locales pendientes de subir.'
            return $localHash
        }
        $range = "${remoteHash}..${localHash}"
    }
    $log = Invoke-GitResult -GitArgs @('--no-pager','log','--reverse','--format=%h %s',$range,'--')
    if ($log.Code -ne 0) { throw 'No se puede mostrar la lista de commits locales.' }
    Write-Host $log.Text
    Write-Host 'Cada linea muestra el identificador corto y el mensaje del commit.'
    return $localHash
}

function Get-CommitCandidates {
    # NUL separa rutas con espacios, tildes o caracteres especiales. No agrupar directorios nuevos.
    $status = Invoke-GitResult -GitArgs @('--no-optional-locks','status','--porcelain=v1',
        '-z','--untracked-files=all','--no-renames')
    if ($status.Code -ne 0) { throw 'No se puede obtener la lista de archivos para elegir.' }
    foreach ($record in ($status.Text -split "`0")) {
        if (-not $record) { continue }
        if ($record.Length -lt 4) { throw 'No se puede interpretar una ruta del estado de Git.' }
        $state = $record.Substring(0,2)
        [pscustomobject]@{ State = $state; Path = $record.Substring(3) }
    }
}

function Select-CommitFiles {
    param([object[]]$Candidates)
    if ($Candidates.Count -eq 0) { return }
    Write-Host "`nElige los archivos que incluiras en el nuevo commit:" -ForegroundColor Cyan
    for ($i = 0; $i -lt $Candidates.Count; $i++) {
        Write-Host ('[{0}] {1} {2}' -f ($i+1),$Candidates[$i].State,$Candidates[$i].Path)
    }
    Write-Host 'Introduce numeros separados por comas o espacios (ejemplo: 1,3,5).'
    Write-Host 'T = todos. Intro o N = ninguno.'
    if ($remoteState.LocalOnly) { Write-Host 'Si no eliges archivos, no se creara un commit nuevo y no se subira nada.' }
    else { Write-Host 'Si no eliges archivos, solo se subiran los commits existentes.' }
    Write-Host 'Los archivos que no elijas quedaran fuera del nuevo commit, aunque ya estuvieran preparados.'
    while ($true) {
        $answer = Read-Host 'Archivos para el commit'
        if ([string]::IsNullOrWhiteSpace($answer) -or $answer.Trim() -match '^(n|ninguno|0)$') { return }
        if ($answer.Trim() -match '^(t|todos|all|a|\*)$') { return $Candidates }
        $numbers = New-Object 'System.Collections.Generic.SortedSet[int]'
        $valid = $true
        foreach ($token in ($answer.Trim() -split '[,;\s]+')) {
            $number = 0
            if (-not [int]::TryParse($token,[ref]$number) -or $number -lt 1 -or $number -gt $Candidates.Count) {
                $valid = $false
                break
            }
            [void]$numbers.Add($number)
        }
        if ($valid -and $numbers.Count -gt 0) {
            foreach ($number in $numbers) { $Candidates[$number-1] }
            return
        }
        Write-Host 'Seleccion no valida. Usa numeros de la lista, T para todos o Intro para ninguno.' -ForegroundColor Yellow
    }
}

function Get-StatusDescription {
    param([string]$Code)
    switch ($Code) {
        'A' { return 'Nuevo' }
        'M' { return 'Modificado' }
        'D' { return 'Eliminado' }
        'T' { return 'Tipo de archivo cambiado' }
        'R' { return 'Renombrado' }
        'C' { return 'Copiado' }
        'U' { return 'Conflicto' }
        '?' { return 'Nuevo sin seguimiento' }
        ' ' { return 'Sin cambios' }
        default { return ('Estado ' + $Code) }
    }
}

function Get-PendingReason {
    param([string]$State, [string]$Path, [bool]$WasSelected)
    $conflict = $State -in @('DD','AU','UD','UA','DU','AA','UU') -or $State.Contains('U')
    if ($conflict) { return 'Hay conflictos pendientes que deben resolverse antes de crear el commit.' }
    if ($addSelectedFiles -and $pendingState.DecisionReached -and -not $WasSelected) {
        return 'No se selecciono para este commit. Se conserva localmente con su estado actual.'
    }
    if (-not $addSelectedFiles -and ($State -eq '??' -or $State[0] -eq 'A')) {
        $reason = ('Opcion {0}: archivo nuevo respecto al ultimo commit; queda fuera aunque ya estuviera preparado.' -f $optionNames.NoAdd)
        if ($State -eq '??') {
            $reason = ('Opcion {0}: archivo nuevo sin seguimiento; solo se actualizan los archivos ya presentes en el ultimo commit.' -f $optionNames.NoAdd)
        }
        if (-not $commitCreated) {
            if ($logState.Outcome -eq 'Cancelado por el usuario') { $reason += ' Ademas, la ejecucion fue cancelada.' }
            elseif ($pendingState.CommitAttempted) { $reason += ' Ademas, el intento de commit no termino correctamente.' }
            elseif ($pendingState.Error) { $reason += ' La ejecucion tambien se detuvo por el error indicado en el resumen.' }
        }
        return $reason
    }
    if (-not $commitCreated) {
        if ($logState.Outcome -eq 'Cancelado por el usuario') {
            return 'La ejecucion se cancelo antes de crear un nuevo commit de estos archivos.'
        }
        if ($pendingState.CommitAttempted) {
            return 'Git no completo el commit. Revisa el error del comando commit en este log.'
        }
        if ($pendingState.Error) {
            if ($pendingState.AddAttempted -and -not $pendingState.AddSucceeded) {
                return 'No se completo la preparacion de los archivos; no se intento crear el commit. Consulta el resumen del error.'
            }
            return 'El proceso se detuvo antes del nuevo commit. Consulta el resultado y el error del resumen.'
        }
    }
    if (-not $addSelectedFiles -and $pendingState.DecisionReached -and -not $WasSelected) {
        $diskPath = Join-Path $pendingState.Root $Path
        if ($State[0] -eq 'D' -and [IO.File]::Exists($diskPath)) {
            return 'Se conserva la retirada del seguimiento ya preparada sin reanadir la copia local. Confirma esa retirada con Git o TortoiseGit si la deseas.'
        }
        if ([IO.Directory]::Exists($diskPath)) {
            return 'La ruta es ahora una carpeta o submodulo. Requiere revision manual para evitar incorporar archivos nuevos o cambios internos no confirmados.'
        }
        return 'No formaba parte de los cambios actuales de archivos ya versionados detectados para este commit. Se conserva su estado preparado/sin preparar.'
    }
    if ($commitCreated) {
        return 'El commit termino, pero estos cambios siguen pendientes. Su origen no se puede atribuir automaticamente; pueden intervenir cambios concurrentes o hooks.'
    }
    if (-not $pendingState.DecisionReached) {
        return 'No se llego al paso de decidir que cambios confirmar; no se incluyo en un nuevo commit.'
    }
    return 'No se creo un commit de estos cambios. El estado preparado/sin preparar indicado es el observado al finalizar.'
}

function Write-PendingSummaryLine {
    param([string]$Kind, [string]$Text, [switch]$LogOnly)
    # El log es incondicional. Las filas detalladas se muestran como tabla aparte.
    Write-RunLog -Kind $Kind -Text $Text
    if ($showPendingSummary -and -not $LogOnly) { Write-Host $Text }
}

function Write-PendingTable {
    param([object[]]$Rows)
    $tableRows = @(
        foreach ($row in $Rows) {
            $stateText = $row.Type
            if ($row.State -eq '??') { $stateText = 'Nuevo sin seguimiento' }
            elseif ($row.Type -eq 'Conflicto') { $stateText = 'Conflicto pendiente' }
            elseif ($row.State[0] -ne ' ' -and $row.State[1] -ne ' ') {
                if ($row.State[0] -eq $row.State[1]) { $stateText += ' (preparado y sin preparar)' }
                else {
                    $stateText = (Get-StatusDescription -Code ([string]$row.State[0])) + ' (preparado); ' +
                        (Get-StatusDescription -Code ([string]$row.State[1])) + ' (sin preparar)'
                }
            }
            elseif ($row.State[0] -ne ' ') { $stateText += ' (preparado)' }
            else { $stateText += ' (sin preparar)' }
            [pscustomobject]@{ Archivo = $row.Path; Estado = $stateText; Motivo = $row.Reason }
        }
    )
    if ($tableRows.Count -eq 0) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Informe CSV: no se genera porque no hay archivos pendientes.'
        return
    }
    $exportPath = $null
    try {
        $gitDirectory = Invoke-GitResult -GitArgs @('-C',$pendingState.Root,'rev-parse','--absolute-git-dir')
        if ($gitDirectory.Code -ne 0) { throw 'No se puede localizar el directorio Git para exportar la tabla.' }
        $directory = Join-Path $gitDirectory.Text.Trim() 'git-reports'
        [void][IO.Directory]::CreateDirectory($directory)
        $id = [DateTime]::Now.ToString('yyyyMMdd_HHmmss_fff') + '_' + [guid]::NewGuid().ToString('N')
        if ($logState.Path) { $id = [IO.Path]::GetFileNameWithoutExtension($logState.Path) }
        $path = Join-Path $directory ('pendientes_' + $id + '.csv')
        if ($tableRows.Count -gt 0) {
            # Tratar datos como texto al abrir Excel, aunque una ruta empiece por =, +, - o @.
            $csvRows = @(
                foreach ($entry in $tableRows) {
                    $fields = @{}
                    foreach ($name in @('Archivo','Estado','Motivo')) {
                        $value = [string]$entry.$name
                        if ($value -match '^\s*[=+\-@]') { $value = "'" + $value }
                        $fields[$name] = $value
                    }
                    [pscustomobject]@{ Archivo = $fields.Archivo; Estado = $fields.Estado; Motivo = $fields.Motivo }
                }
            )
            $csvRows | Export-Csv -LiteralPath $path -NoTypeInformation -UseCulture -Encoding UTF8
        }
        $pendingState.Csv = $path
        $exportPath = $path
    }
    catch {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ('No se pudo guardar la tabla CSV: ' + $_.Exception.Message)
    }
    if ($showPendingSummary) {
        if ($tableRows.Count -eq 0) { Write-Host 'No quedan archivos pendientes en el directorio de trabajo.' -ForegroundColor Green }
        else {
            $width = 120
            try { $width = [Math]::Max(60,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch { }
            $available = $width - 4
            $fileWidth = [int][Math]::Max(16,[Math]::Floor($available * 0.32))
            $stateWidth = [int][Math]::Max(15,[Math]::Floor($available * 0.22))
            $reasonWidth = $available - $fileWidth - $stateWidth
            $columns = @(
                @{ Label = 'Archivo'; Expression = { $_.Archivo }; Width = $fileWidth },
                @{ Label = 'Estado'; Expression = { $_.Estado }; Width = $stateWidth },
                @{ Label = 'Motivo'; Expression = { $_.Motivo }; Width = $reasonWidth }
            )
            # Ajustar texto a varias lineas: no recortar rutas ni explicaciones largas.
            $formatted = $tableRows | Format-Table -Property $columns -Wrap | Out-String -Width $width
            Write-Host $formatted
        }
    }
    if ($exportPath) { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Informe de archivos pendientes (CSV): $exportPath") }
}

function Get-CommitRecord {
    param([string]$Revision)
    if ([string]::IsNullOrWhiteSpace($Revision)) { return $null }
    $fallback = [pscustomobject]@{ Hash = $Revision; Message = 'No se pudo consultar el mensaje; revisa el log.' }
    if (-not $pendingState.Root) { return $fallback }
    $record = Invoke-GitResult -GitArgs @('--no-pager','-C',$pendingState.Root,'show','-s','--format=%H%x00%B',$Revision,'--')
    if ($record.Code -eq 0) {
        $parts = @($record.Text -split "`0",2)
        if ($parts.Count -eq 2 -and $parts[0] -match '^[0-9a-f]{40,64}$') {
            return [pscustomobject]@{ Hash = $parts[0]; Message = $parts[1].TrimEnd() }
        }
    }
    Write-RunLog -Kind 'AVISO' -Text ("No se pudieron leer todos los datos del commit $Revision; esto no modifica el resultado de las operaciones Git.")
    return $fallback
}

function Write-CommitRecord {
    param([string]$Label, $Record)
    if (-not $Record) { return }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("${Label}: $($Record.Hash)")
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ('Mensaje del commit: ' + $Record.Message)
}

function Write-RunContext {
    $branchName = $runInfo.Branch
    if (-not $branchName) { $branchName = 'No identificada antes de detenerse la ejecucion' }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Rama de trabajo: $branchName")
    if ($pendingState.Root) { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Repositorio local: $($pendingState.Root)") }
    if ($remoteState.LocalOnly) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Destino de subida: ninguno en esta ejecucion; modo solo local. No se consultaron los remotos configurados.'
    }
    elseif ($runInfo.Destination) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Destino de subida: $($runInfo.Remote) - $($runInfo.Destination)")
    }
    else { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Destino de subida: no se pudo determinar o validar antes de detenerse el proceso.' }
    $shown = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal)
    if ($runInfo.Created) {
        $label = 'Commit creado'
        if ($runInfo.Uploaded -and $runInfo.Uploaded.Hash -eq $runInfo.Created.Hash) { $label = 'Commit creado y enviado a GitHub' }
        Write-CommitRecord -Label $label -Record $runInfo.Created
        [void]$shown.Add($runInfo.Created.Hash)
    }
    if ($runInfo.Merged -and -not $shown.Contains($runInfo.Merged.Hash)) {
        $label = 'Commit de fusion creado'
        if ($runInfo.Uploaded -and $runInfo.Uploaded.Hash -eq $runInfo.Merged.Hash) { $label = 'Commit de fusion creado y enviado a GitHub' }
        Write-CommitRecord -Label $label -Record $runInfo.Merged
        [void]$shown.Add($runInfo.Merged.Hash)
    }
    if ($runInfo.Uploaded -and -not $shown.Contains($runInfo.Uploaded.Hash)) {
        Write-CommitRecord -Label 'Commit enviado a GitHub (ya existia localmente)' -Record $runInfo.Uploaded
        [void]$shown.Add($runInfo.Uploaded.Hash)
    }
    if ($shown.Count -eq 0 -and $pendingState.Root -and $runInfo.Branch) {
        if (-not $runInfo.LastLocal) {
            $tip = Invoke-GitResult -GitArgs @('-C',$pendingState.Root,'rev-parse','--verify','--quiet',"refs/heads/$($runInfo.Branch)")
            if ($tip.Code -eq 0) { $runInfo.LastLocal = Get-CommitRecord -Revision $tip.Text.Trim() }
            elseif ($tip.Code -eq 1) {
                Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Commit actual: esta rama todavia no tiene ningun commit.'
            }
            else { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'No se pudo consultar el commit actual de la rama; revisa el error en el log.' }
        }
        if ($runInfo.LastLocal) {
            $label = 'Commit actual local (no se creo otro)'
            if ($remoteState.Synchronized -and -not $remoteState.LocalOnly) { $label = 'Commit verificado en local y GitHub (no se creo otro)' }
            Write-CommitRecord -Label $label -Record $runInfo.LastLocal
        }
    }
}

function Write-FinalPendingSummary {
    # Diagnostico de solo lectura: no preparar ni cambiar archivos para elaborar el resumen.
    if ($showPendingSummary) { Write-Host "`nResumen final de archivos pendientes" -ForegroundColor Cyan }
    $resultText = 'Operaciones completadas correctamente.'
    if ($reportState.Csv) { $resultText = 'Se necesita una revision manual del informe antes de continuar.' }
    elseif ($logState.Outcome -eq 'Error') { $resultText = 'El proceso se detuvo por un error. Revisa el detalle indicado abajo.' }
    elseif ($logState.Outcome -eq 'Cancelado por el usuario') { $resultText = 'Operacion cancelada por el usuario.' }
    elseif ($executionState.NoPending) { $resultText = 'Sin tareas pendientes en el modo elegido.' }
    elseif ($logState.Outcome -eq 'Interrumpido o incompleto') { $resultText = 'La ejecucion no termino normalmente; revisa el estado del repositorio.' }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ('Resultado: ' + $resultText)
    Write-RunContext
    $commitText = 'No se necesitaba un nuevo commit de archivos locales.'
    if ($commitCreated) {
        if ($addSelectedFiles) { $commitText = 'Se guardaron los cambios de los archivos que seleccionaste.' }
        else { $commitText = 'Se guardaron automaticamente los cambios de los archivos ya versionados; los archivos nuevos quedaron fuera.' }
    }
    elseif ($pendingState.CommitAttempted) { $commitText = 'Git no pudo completar el commit. Revisa el error del comando commit.' }
    elseif ($logState.Outcome -eq 'Cancelado por el usuario') { $commitText = 'Se cancelo antes de crear un nuevo commit de estos archivos.' }
    elseif ($pendingState.Error) { $commitText = 'El proceso se detuvo antes de crear un nuevo commit de archivos locales.' }
    elseif ($pendingState.DecisionReached -and $pendingState.Paths.Count -eq 0) {
        if ($addSelectedFiles) { $commitText = 'No seleccionaste archivos para crear un commit.' }
        else { $commitText = 'No se detectaron modificaciones actuales de archivos ya versionados para confirmar en este modo.' }
    }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Commit local creado: $(ConvertTo-YesNo $commitCreated). $commitText")
    $pushText = 'No se llego a enviar commits al remoto.'
    if ($remoteState.PushPerformed -and $remoteState.Synchronized) { $pushText = 'GitHub contiene el mismo commit que tu rama local; la subida esta verificada.' }
    elseif ($remoteState.PushPerformed) { $pushText = 'Git termino la subida, pero no se pudo completar su verificacion. Revisa el error antes de repetirla.' }
    elseif ($remoteState.LocalOnly) { $pushText = 'Elegiste trabajar solo en local; no se consulto ni actualizo GitHub.' }
    elseif ($remoteState.PushSkipped) { $pushText = 'No era necesaria: la rama local y GitHub ya tenian el mismo commit.' }
    elseif ($remoteState.PushAttempted) { $pushText = 'No se pudo confirmar una subida correcta. Revisa el error y comprueba el remoto antes de repetirla.' }
    elseif ($logState.Outcome -eq 'Cancelado por el usuario') { $pushText = 'La ejecucion se cancelo antes de enviar commits.' }
    elseif ($pendingState.Error) { $pushText = 'El proceso se detuvo antes de la subida.' }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Subida completada: $(ConvertTo-YesNo $remoteState.PushPerformed). $pushText")
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -LogOnly -Text ("Detalle: seleccion manual de archivos: $(ConvertTo-YesNo $addSelectedFiles); comando de commit ejecutado: $(ConvertTo-YesNo $pendingState.CommitAttempted); intento de push: $(ConvertTo-YesNo $remoteState.PushAttempted); push innecesario omitido: $(ConvertTo-YesNo $remoteState.PushSkipped).")
    if ($pendingState.Error) { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ('Detalle del error: ' + $pendingState.Error) }
    if ($integrationState.Completed) {
        if ($integrationState.MergeCommitCreated) {
            Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Sincronizacion: se incorporaron los commits remotos mediante un commit de fusion, aparte del commit de archivos locales indicado arriba.'
        }
        else { Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'Sincronizacion: se incorporaron los commits remotos por avance directo, sin crear un commit de fusion.' }
    }
    if (-not $pendingState.Root) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'No se identifico un repositorio valido; no se puede consultar la lista de pendientes.'
        return
    }
    $status = Invoke-GitResult -GitArgs @('--no-optional-locks','-C',$pendingState.Root,
        'status','--porcelain=v1','-z','--untracked-files=all','--no-renames')
    if ($status.Code -ne 0) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text 'No se pudo consultar el estado final. La lista de pendientes no se ha podido determinar.'
        return
    }
    $comparer = [StringComparer]::Ordinal
    if ([IO.Path]::DirectorySeparatorChar -eq [char]92) { $comparer = [StringComparer]::OrdinalIgnoreCase }
    $selected = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    foreach ($path in $pendingState.Paths) { [void]$selected.Add($path) }
    $unique = New-Object 'System.Collections.Generic.HashSet[string]' ($comparer)
    $rows = @(
        foreach ($record in ($status.Text -split "`0")) {
            if (-not $record) { continue }
            if ($record.Length -lt 4) { throw 'No se puede interpretar una entrada del estado final.' }
            $state = $record.Substring(0,2)
            $path = $record.Substring(3)
            [void]$unique.Add($path)
            $type = 'Modificado'
            if ($state -eq '??') { $type = 'Nuevo' }
            elseif ($state -in @('DD','AU','UD','UA','DU','AA','UU') -or $state.Contains('U')) { $type = 'Conflicto' }
            elseif ($state[0] -eq 'A') { $type = 'Nuevo' }
            elseif ($state.Contains('D')) { $type = 'Eliminado' }
            $prepared = 'No'
            $working = 'No'
            if ($state -eq '??') { $working = (ConvertTo-YesNo $true) + ' (nuevo sin seguimiento)' }
            else {
                if ($state[0] -ne ' ') { $prepared = (ConvertTo-YesNo $true) + ' (' + (Get-StatusDescription -Code ([string]$state[0])) + ')' }
                if ($state[1] -ne ' ') { $working = (ConvertTo-YesNo $true) + ' (' + (Get-StatusDescription -Code ([string]$state[1])) + ')' }
            }
            [pscustomobject]@{
                Path = $path; State = $state; Type = $type; Prepared = $prepared; Working = $working
                Reason = (Get-PendingReason -State $state -Path $path -WasSelected $selected.Contains($path))
            }
        }
    )
    $newCount = @($rows | Where-Object { $_.Type -eq 'Nuevo' }).Count
    $modifiedCount = @($rows | Where-Object { $_.Type -eq 'Modificado' }).Count
    $deletedCount = @($rows | Where-Object { $_.Type -eq 'Eliminado' }).Count
    $conflictCount = @($rows | Where-Object { $_.Type -eq 'Conflicto' }).Count
    $hasPendingFiles = $rows.Count -gt 0
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Archivos pendientes: $(ConvertTo-YesNo $hasPendingFiles) ($($unique.Count)).")
    if ($hasPendingFiles) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Tipos de cambios: nuevos $newCount; modificados $modifiedCount; eliminados $deletedCount; conflictos $conflictCount. Consulta la tabla para conocer cada motivo.")
    }
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -LogOnly -Text ("Entradas de estado Git: $($rows.Count); archivos distintos: $($unique.Count).")
    foreach ($row in $rows) {
        Write-PendingSummaryLine -Kind 'PENDIENTE' -LogOnly -Text ('Ruta: {0} | Tipo: {1} | Codigo Git: [{2}] | Preparado: {3} | Sin preparar: {4} | Motivo: {5}' -f
            $row.Path,$row.Type,$row.State,$row.Prepared,$row.Working,$row.Reason)
    }
    Write-PendingTable -Rows $rows
    Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -LogOnly -Text 'La lista describe el directorio de trabajo al finalizar; se respetan las reglas de ignorados. Los dos caracteres del codigo Git indican indice y directorio de trabajo.'
    if ($stashState.Hash -and -not $stashState.Restored) {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ("Ademas hay una copia de cambios en el stash $($stashState.Hash) aun no restaurada por completo; sus archivos pueden no aparecer en la lista del directorio de trabajo. Consulta RECUPERACION antes de volver a aplicarla.")
    }
}

function Show-StartupOptions {
    $commandsState = if ($showGitCommands) { 'ACTIVADO' } else { 'DESACTIVADO' }
    $addState = if ($addSelectedFiles) { 'ACTIVADO (seleccion manual)' } else { 'DESACTIVADO (automatico: versionados)' }
    $pushState = if ($pushEnabled) { 'ACTIVADO' } else { 'DESACTIVADO (solo local)' }
    $summaryState = if ($showPendingSummary) { 'ACTIVADO' } else { 'DESACTIVADO (solo en el log)' }
    Write-Host "`nOpciones de esta ejecucion" -ForegroundColor Cyan
    Write-Host "  Mostrar comandos y resultados Git: $commandsState"
    Write-Host "  Seleccionar y anadir nuevos:       $addState"
    Write-Host "  Consultar y subir a GitHub:        $pushState"
    Write-Host "  Resumen final en el terminal:      $summaryState"
    Write-Host "`nAyuda de opciones" -ForegroundColor Cyan
    Write-Host ('  {0} / {1}: mostrar u ocultar comandos y salida Git.' -f $optionNames.ShowCommands,$optionNames.HideCommands)
    Write-Host ('  {0} / {1}: elegir archivos, incluidos nuevos, o actualizar solo los ya versionados.' -f $optionNames.Add,$optionNames.NoAdd)
    Write-Host ('  {0} / {1}: trabajar con GitHub o trabajar solo en local.' -f $optionNames.Push,$optionNames.NoPush)
    Write-Host ('  {0} / {1}: mostrar u ocultar el resumen final en consola; se guarda siempre en el log.' -f $optionNames.ShowSummary,$optionNames.HideSummary)
    Write-Host '  "Mensaje del commit": mensaje opcional; si falta, se propone el titulo del ultimo commit para editarlo.'
    Write-Host ('  {0} o {1}: mostrar ayuda sin ejecutar operaciones Git.' -f $optionNames.Help,$optionNames.HelpShort)
    Write-Host 'Los parametros tienen prioridad sobre las variables al principio del BAT.'
    Write-Host 'Nombres de opciones editables en :option_names al principio del BAT.'
    Write-Host 'El resumen identifica rama, repositorio de destino y commits creados o enviados, con su identificador y mensaje.'
    if (-not $addSelectedFiles) {
        Write-Host 'Sin add: sin selector manual; se confirman los modificados/eliminados ya presentes en HEAD y se muestran sus rutas antes de confirmar. Los nuevos quedan fuera.'
    }
    else {
        Write-Host 'Seleccion: numeros separados por comas, T para todos o Intro para ninguno.'
    }
    Write-Host 'En las confirmaciones: S para continuar; Intro o N para cancelar.'
    Write-Host 'El log se guarda siempre, aunque no se muestren los comandos en consola.'
    Write-Host 'Si hay archivos pendientes se muestran en tabla y se exportan a CSV. Si no hay, no se crea un CSV vacio.'
    Write-Host 'Historiales independientes: solo se unen al escribir UNIR, con una copia de recuperacion previa.'
    Write-Host 'Ignorados en remoto: se exporta una lista CSV/TXT y se detiene el BAT para revisarla fuera del lanzador.'
    $launcherName = [IO.Path]::GetFileName($env:COMMIT_FILE)
    Write-Host ('Ejemplo en PowerShell: & ".\{0}" {1} {2}' -f $launcherName,$optionNames.Add,$optionNames.Push)
    Write-Host ('Ejemplo con mensaje: & ".\{0}" "Corrige la lectura" {1} {2}' -f $launcherName,$optionNames.ShowCommands,$optionNames.Push)
    Write-Host ''
    Write-RunLog -Kind 'OPCIONES' -Text ("Mostrar comandos: $commandsState; anadir archivos: $addState; subir a GitHub: $pushState; resumen final en consola: $summaryState")
}

function Show-CommitPreviewTable {
    param([object[]]$Files)
    $rows = foreach ($file in $Files) {
        $code = $file.State
        if ($code -match 'U|^(DD|AA)$') { $label = 'Conflicto' }
        elseif ($code -match 'D') { $label = 'Eliminado' }
        elseif ($code -eq '??' -or $code -match 'A') { $label = 'Nuevo' }
        else { $label = 'Modificado' }
        $fullPath = Join-Path $pendingState.Root $file.Path
        Write-RunLog -Kind 'ARCHIVO_COMMIT' -Text ($label + ': ' + $fullPath)
        [pscustomobject]@{ Ruta = $fullPath; Estado = $label }
    }
    $width = 120
    try { $width = [Math]::Max(60, [Math]::Min(180, $Host.UI.RawUI.WindowSize.Width)) } catch {}
    $columns = @(@{Expression='Ruta'; Width=($width-18)}, @{Expression='Estado'; Width=14})
    Write-Host (($rows | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
}

function Get-PreviousCommitSubject {
    $head = Invoke-GitResult -GitArgs @('rev-parse','--verify','--quiet','HEAD')
    if ($head.Code -eq 1) { return '' }
    if ($head.Code -ne 0) { throw 'No se puede consultar el ultimo commit.' }
    $last = Invoke-GitResult -GitArgs @('log','-1','--format=%s',$head.Text.Trim(),'--')
    if ($last.Code -ne 0) { throw 'No se puede consultar el mensaje del ultimo commit.' }
    # El campo es de una linea. Nunca introducir controles del historial en la consola.
    return ($last.Text.TrimEnd("`r","`n") -replace '[\x00-\x1F\x7F]', ' ')
}

function Read-EditableCommitMessage {
    param([string]$InitialText)
    $prompt = 'Mensaje del commit (Ctrl+C para cancelar): '
    $interactive = $false
    try {
        $interactive = -not [Console]::IsInputRedirected -and -not [Console]::IsOutputRedirected -and [Console]::WindowWidth -gt 20
    } catch {}
    if (-not $interactive) {
        # Hosts sin consola no permiten colocar texto editable en la linea de entrada.
        if ($InitialText) { Write-Host ('Mensaje sugerido (Intro para usarlo): ' + $InitialText) }
        $value = Read-Host ($prompt.TrimEnd(':',' '))
        if ($value -eq '' -and $InitialText) { return $InitialText }
        return $value
    }
    Write-Host 'Intro: aceptar; flechas/Inicio/Fin: mover; Retroceso/Supr: borrar; Ctrl+U: vaciar.'
    Write-Host $prompt -NoNewline
    $start = [Console]::CursorLeft
    if ([Console]::WindowWidth - $start -lt 16) {
        [Console]::WriteLine()
        $start = 0
    }
    $text = $InitialText
    $cursor = $text.Length
    $view = 0
    $oldControlC = [Console]::TreatControlCAsInput
    try {
        [Console]::TreatControlCAsInput = $true
        while ($true) {
            # Una ventana horizontal evita envolver mensajes largos en varias lineas.
            if ([Console]::WindowWidth - $start -lt 4) {
                [Console]::WriteLine()
                $start = 0
            }
            $width = [Math]::Max(1, [Console]::WindowWidth - $start - 1)
            if ($cursor -lt $view) { $view = $cursor }
            if ($cursor -ge $view + $width) { $view = $cursor - $width + 1 }
            $visible = $text.Substring($view, [Math]::Min($width, $text.Length - $view))
            $row = [Console]::CursorTop
            [Console]::SetCursorPosition($start, $row)
            [Console]::Write($visible.PadRight($width))
            [Console]::SetCursorPosition($start + $cursor - $view, $row)
            $key = [Console]::ReadKey($true)
            $ctrl = ($key.Modifiers -band [ConsoleModifiers]::Control) -ne 0
            if (($ctrl -and $key.Key -eq [ConsoleKey]::C) -or [int]$key.KeyChar -eq 3) {
                [Console]::WriteLine()
                throw [OperationCanceledException]::new('Entrada del mensaje cancelada por el usuario.')
            }
            if ($key.Key -eq [ConsoleKey]::Enter) {
                [Console]::WriteLine()
                return $text
            }
            if ($ctrl -and $key.Key -eq [ConsoleKey]::U) { $text = ''; $cursor = 0; $view = 0; continue }
            if ($key.Key -eq [ConsoleKey]::Home) { $cursor = 0; continue }
            if ($key.Key -eq [ConsoleKey]::End) { $cursor = $text.Length; continue }
            if ($key.Key -eq [ConsoleKey]::LeftArrow) { if ($cursor -gt 0) { $cursor-- }; continue }
            if ($key.Key -eq [ConsoleKey]::RightArrow) { if ($cursor -lt $text.Length) { $cursor++ }; continue }
            if ($key.Key -eq [ConsoleKey]::Backspace) {
                if ($cursor -gt 0) { $text = $text.Remove($cursor-1,1); $cursor-- }
                continue
            }
            if ($key.Key -eq [ConsoleKey]::Delete) {
                if ($cursor -lt $text.Length) { $text = $text.Remove($cursor,1) }
                continue
            }
            if (-not [char]::IsControl($key.KeyChar)) {
                $text = $text.Insert($cursor, [string]$key.KeyChar)
                $cursor++
            }
        }
    }
    finally { [Console]::TreatControlCAsInput = $oldControlC }
}

function Get-TrackedChangeSnapshot {
    # HEAD define los archivos ya versionados: un archivo nuevo preparado sigue excluido.
    $head = Invoke-GitResult -GitArgs @('rev-parse','--verify','--quiet','HEAD')
    if ($head.Code -eq 1) { return [pscustomobject]@{ Signature = 'Sin commit previo'; Paths = @(); States = @{} } }
    if ($head.Code -ne 0) { throw 'No se puede consultar el ultimo commit para identificar los archivos ya versionados.' }
    $headHash = $head.Text.Trim()
    $tree = Invoke-GitResult -GitArgs @('ls-tree','-r','--name-only','-z',$headHash)
    $raw = Invoke-GitResult -GitArgs @('diff',$headHash,'--raw','--no-abbrev','-z',
        '--no-renames','--no-ext-diff','--no-textconv')
    if ($tree.Code -ne 0 -or $raw.Code -ne 0) { throw 'No se pueden consultar los cambios actuales de los archivos versionados.' }
    $versioned = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal)
    foreach ($path in ($tree.Text -split "`0")) { if ($path) { [void]$versioned.Add($path) } }
    $paths = New-Object 'System.Collections.Generic.List[string]'
    $states = New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal)
    $signature = New-Object 'System.Collections.Generic.List[string]'
    [void]$signature.Add($headHash)
    if ($raw.Text) {
        $records = @($raw.Text -split "`0")
        for ($i = 0; $i + 1 -lt $records.Count; $i += 2) {
            if (-not $records[$i].StartsWith(':') -or -not $records[$i+1]) {
                throw 'No se puede interpretar el estado de los archivos versionados.'
            }
            $path = $records[$i+1]
            if (-not $versioned.Contains($path)) { continue }
            $diskPath = Join-Path (Get-Location).Path $path
            # No reanadir una ruta retirada del indice si su copia local sigue presente.
            # Tampoco recorrer una carpeta nueva en el lugar de un archivo o submodulo.
            if ([IO.Directory]::Exists($diskPath)) { continue }
            if ($records[$i] -match ' D$' -and [IO.File]::Exists($diskPath)) { continue }
            [void]$paths.Add($path)
            $states[$path] = ($records[$i] -split ' ')[-1]
            [void]$signature.Add($records[$i])
            [void]$signature.Add($path)
        }
    }
    [pscustomobject]@{ Signature = ($signature -join "`0"); Paths = $paths.ToArray(); States = $states }
}

function Publish-CurrentBranch {
    param([string]$ConfirmedDestination)
    if ($remoteState.LocalOnly -or -not $pushEnabled) { throw 'Modo solo local: no se permite realizar una subida.' }
    # Script PowerShell integrado: guardar el BAT en la raiz del repositorio.
    # Solo publica commits existentes; no crea commits, no fusiona y no fuerza push.
    $ErrorActionPreference = 'Stop'
    
    function Invoke-GitResult {
        param([string[]]$GitArgs)
        # Windows PowerShell convierte stderr nativo en ErrorRecord al redirigirlo.
        $ErrorActionPreference = 'Continue'
        Show-GitCommand -GitArgs $GitArgs
        $lines = @(& git @GitArgs 2>&1)
        $code = $LASTEXITCODE
        Write-GitResultLog -Code $code -Text (($lines | ForEach-Object { $_.ToString() }) -join "`n")
        [pscustomobject]@{
            Code = $code
            Text = (($lines | ForEach-Object { $_.ToString() }) -join "`n")
        }
    }
    function Show-Result($result) {
        Show-GitOutput -Result $result
    }
    function Push-Branch {
        if ((Get-PushDestination -RemoteName $remoteState.Name) -cne $ConfirmedDestination) {
            throw 'El destino de subida ha cambiado. Ejecuta de nuevo el BAT para confirmar el repositorio.'
        }
        # GCM se utiliza solo en este proceso, sin cambiar la configuracion del usuario.
        # Evitar la espera del navegador durante el primer intento.
        $env:GCM_INTERACTIVE = 'false'
        $remoteState.PushAttempted = $true
        Invoke-GitResult -GitArgs @('-c','credential.helper=',
            '-c','credential.helper=manager','-c','credential.interactive=false',
            'push','--porcelain','--set-upstream',$remoteState.Name,"${ref}:${ref}")
    }
    
    try {
        if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
            throw 'No se encuentra Git en el PATH. Instala Git para Windows.'
        }
        Set-Location -LiteralPath ([IO.Path]::GetDirectoryName($env:COMMIT_FILE))
        $repo = Invoke-GitResult -GitArgs @('rev-parse','--is-inside-work-tree')
        if ($repo.Code -ne 0 -or $repo.Text.Trim() -ne 'true') {
            throw 'Guarda este BAT dentro del repositorio Git, junto al otro lanzador.'
        }
        $branch = $env:PUSH_BRANCH
        if ($branch.StartsWith('-')) { throw 'El nombre de rama no puede comenzar por guion.' }
        $ref = "refs/heads/$branch"
        $valid = Invoke-GitResult -GitArgs @('check-ref-format',$ref)
        if ($valid.Code -ne 0) { throw "Nombre de rama no valido: $branch" }
        $local = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',$ref)
        if ($local.Code -ne 0) {
            Write-Host 'Ramas locales disponibles:'
            Show-GitOutput -Result (Invoke-GitResult -GitArgs @('branch','--list')) -Essential
            throw "La rama '$branch' no existe localmente. Revisa guiones y guiones bajos."
        }
        $localHash = $local.Text.Trim()
        $pushUrl = Get-PushDestination -RemoteName $remoteState.Name
        if ($pushUrl -cne $ConfirmedDestination) {
            throw 'El destino de subida ha cambiado. Ejecuta de nuevo el BAT para confirmar el repositorio.'
        }
        $remoteBeforePush = Invoke-PreviewGit -GitArgs @('ls-remote','--exit-code','--heads',$pushUrl,$ref)
        if ($remoteBeforePush.Code -ne 0 -and $remoteBeforePush.Code -ne 2) {
            Show-Result $remoteBeforePush
            throw 'No se puede comprobar si hay commits pendientes de subir. No se intentara el push.'
        }
        if ($remoteBeforePush.Code -eq 0) {
            $tipAtDestination = $null
            foreach ($line in ($remoteBeforePush.Text -split '\r?\n')) {
                $fields = $line -split '\s+'
                if ($fields.Count -eq 2 -and $fields[1] -ceq $ref) { $tipAtDestination = $fields[0] }
            }
            if (-not $tipAtDestination) { throw 'No se puede interpretar el commit actual del remoto. No se intentara el push.' }
            if ($tipAtDestination -eq $localHash) {
                $localStill = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',$ref)
                if ($localStill.Code -ne 0 -or $localStill.Text.Trim() -ne $localHash) {
                    throw 'La rama local cambio durante la comprobacion. Ejecuta de nuevo el BAT.'
                }
                $remoteState.PushSkipped = $true
                $remoteState.Synchronized = $true
                Write-Step -State 'OMITIDO' -Text 'Push innecesario: el commit local ya coincide con el de GitHub.'
                return
            }
        }
        # La consulta previa ya demostro que aun no coinciden; solo la comprobacion final vuelve a marcarlo.
        $remoteState.Synchronized = $false
        $gcm = Invoke-GitResult -GitArgs @('credential-manager','--version')
        if ($gcm.Code -ne 0) {
            throw 'No se encuentra Git Credential Manager. Instala o actualiza Git para Windows con ese componente.'
        }
        Write-Host "Rama:    $branch"
        Write-Host "Destino: $pushUrl"
        Write-Host "Commit:  $localHash"
        $dirty = Invoke-GitResult -GitArgs @('status','--porcelain')
        if ($dirty.Code -ne 0) { throw 'No se puede comprobar el estado del repositorio.' }
        if ($dirty.Text) {
            Write-Host 'AVISO: Hay cambios sin commit. Solo se subiran los commits de la rama indicada.' -ForegroundColor Yellow
        }
        $env:GIT_TERMINAL_PROMPT = '0'
        Write-Host "`nSubiendo con las credenciales guardadas..."
        $push = Push-Branch
        Show-Result $push
        if ($push.Code -ne 0) {
            $authError = $push.Text -match '(?i)authentication failed|invalid username|invalid.*token|could not read (username|password)|terminal prompts disabled|interactiv(e|ity).*disabled|cannot prompt|authentication required|requires.*interaction|cannot.*interact|no credentials|HTTP[^\r\n]*401|user interactivity.*disabled'
            if (-not $authError) {
                throw 'Push rechazado. Revisa el error anterior: puede ser red, permisos, proteccion de rama o commits remotos pendientes. No se fuerza la subida.'
            }
            Write-Host "`nEs necesario iniciar sesion de nuevo en GitHub."
            Write-Host 'Se abrira https://github.com/login/device.'
            Write-Host 'Introduce alli el codigo que aparezca a continuacion y autoriza Git Credential Manager.'
            Write-Host 'Usa una cuenta con permiso de escritura. Mantien esta consola abierta.'
            try { Start-Process 'https://github.com/login/device' }
            catch { Write-Host 'Abre manualmente https://github.com/login/device en tu navegador.' }
            $env:GCM_INTERACTIVE = 'true'
            # Autenticacion en directo para mostrar el codigo mientras espera.
            $ErrorActionPreference = 'Continue'
            $loginCode = Invoke-GitLive -GitArgs @('credential-manager','github','login','--force','--device') -PrivateOutput
            $ErrorActionPreference = 'Stop'
            if ($loginCode -ne 0) { throw 'No se ha completado el inicio de sesion. No se reintenta el push.' }
            Write-Host "`nReintentando la subida una sola vez..."
            $push = Push-Branch
            Show-Result $push
            if ($push.Code -ne 0) {
                throw 'El push sigue fallando. Revisa la cuenta, sus permisos y el error anterior.'
            }
        }
        $remoteState.PushPerformed = $true
        $runInfo.Uploaded = Get-CommitRecord -Revision $localHash
        Write-Host "`nComprobando el commit en GitHub..."
        # Consultar la URL real de subida: puede diferir de la URL de descarga.
        $remote = Invoke-GitResult -GitArgs @('-c','credential.helper=',
            '-c','credential.helper=manager','-c','credential.interactive=false',
            'ls-remote','--exit-code','--heads',$pushUrl,$ref)
        if ($remote.Code -ne 0) {
            Show-Result $remote
            throw 'El push termino, pero no se pudo verificar la rama remota. No se confirma el resultado.'
        }
        $remoteHash = $null
        foreach ($line in ($remote.Text -split '\r?\n')) {
            $fields = $line -split '\s+'
            if ($fields.Count -eq 2 -and $fields[1] -ceq $ref) { $remoteHash = $fields[0] }
        }
        $localNow = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',$ref)
        if ($localNow.Code -ne 0 -or $localNow.Text.Trim() -ne $localHash) {
            throw 'La rama local ha cambiado durante la operacion. Ejecuta de nuevo el lanzador para verificar el nuevo estado.'
        }
        if (-not $remoteHash -or $remoteHash -ne $localHash) {
            throw 'El commit remoto no coincide con el local. Puede haber otra subida simultanea; revisa ambas ramas.'
        }
        $remoteState.Synchronized = $true
        Write-Host "`nCORRECTO: Rama '$branch' subida y verificada en GitHub." -ForegroundColor Green
        Write-Host "Commit local y remoto: $localHash"
        Write-Host "Seguimiento del remoto '$($remoteState.Name)' configurado correctamente."
        return
    }
    catch {
        throw
    }
}

try {
    Write-Phase -Number 1 -Title 'Configuracion y ayuda'
    Show-StartupOptions
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
        throw 'No se encuentra Git en el PATH.'
    }
    Write-Phase -Number 2 -Title 'Repositorio, rama y archivos locales'
    Set-Location -LiteralPath ([IO.Path]::GetDirectoryName($env:COMMIT_FILE))
    $repo = Invoke-GitResult -GitArgs @('rev-parse','--is-inside-work-tree')
    if ($repo.Code -ne 0 -or $repo.Text.Trim() -ne 'true') {
        throw 'Guarda el BAT dentro del repositorio Git, junto a los otros lanzadores.'
    }
    $gitDirectory = Invoke-GitResult -GitArgs @('rev-parse','--absolute-git-dir')
    if ($gitDirectory.Code -ne 0) { throw 'No se puede localizar el directorio Git para guardar el log.' }
    Initialize-RunLog -Directory (Join-Path $gitDirectory.Text.Trim() 'git-logs')
    Write-RunLog -Kind 'INICIO' -Text ('Directorio del lanzador: ' + [IO.Path]::GetDirectoryName($env:COMMIT_FILE))
    Write-RunLog -Kind 'CONFIG' -Text ('Mostrar comandos y resultados informativos de Git en consola: ' + (ConvertTo-YesNo $showGitCommands))
    Write-RunLog -Kind 'CONFIG' -Text ('Preparar archivos elegidos con git add: ' + (ConvertTo-YesNo $addSelectedFiles))
    Write-RunLog -Kind 'CONFIG' -Text ('Trabajar con remotos y subir la rama: ' + (ConvertTo-YesNo $pushEnabled))
    Write-RunLog -Kind 'CONFIG' -Text ('Mostrar resumen final en consola, independiente de comandos: ' + (ConvertTo-YesNo $showPendingSummary))
    $root = Invoke-GitResult -GitArgs @('rev-parse','--show-toplevel')
    if ($root.Code -ne 0) { throw 'No se puede localizar la raiz del repositorio.' }
    Set-Location -LiteralPath $root.Text.Trim()
    $pendingState.Root = $root.Text.Trim()
    $branch = Invoke-GitResult -GitArgs @('symbolic-ref','--quiet','--short','HEAD')
    if ($branch.Code -ne 0) {
        throw 'HEAD no apunta a una rama. Cambia a una rama antes de hacer el commit.'
    }
    $runInfo.Branch = $branch.Text.Trim()
    if ($pushEnabled) {
        $remoteState.Name = Select-GitRemote -BranchName $branch.Text.Trim()
    }
    else {
        Write-RunLog -Kind 'MODO' -Text 'Solo local por variable o parametro: se omiten deteccion/configuracion de remotos, consultas, autenticacion, integracion y push.'
    }
    $destinationUrl = $null
    Write-Host "`nRama actual: $($branch.Text.Trim())" -ForegroundColor Cyan
    Write-Host "Repositorio local: $($root.Text.Trim())" -ForegroundColor Cyan
    if ($remoteState.LocalOnly) {
        Write-Host 'Modo: solo local. Se creara un commit con los archivos elegidos; no se consultara ni subira nada a GitHub.' -ForegroundColor Cyan
    }
    else {
        $destinationUrl = Get-PushDestination -RemoteName $remoteState.Name
        $runInfo.Remote = $remoteState.Name
        $runInfo.Destination = $destinationUrl
        Write-RunLog -Kind 'REMOTO' -Text ("Nombre: $($remoteState.Name); URL de subida: $destinationUrl")
        Write-Host "Remoto seleccionado: $($remoteState.Name)" -ForegroundColor Cyan
        Write-Host "Repositorio GitHub: $destinationUrl" -ForegroundColor Cyan
        Write-Host 'Si eliges archivos con cambios, se creara un commit con ellos y se subira esta rama a GitHub.'
        Write-Host 'Solo se ejecutara el push si hay commits que el remoto todavia no contiene.'
    }
    if ($addSelectedFiles) { Write-Host 'Modo con git add: se prepararan los archivos que elijas.' }
    else { Write-Host 'Modo sin-add: se actualizan los archivos ya versionados sin selector manual ni archivos nuevos; sus rutas se mostraran antes de confirmar.' }
    if ($addSelectedFiles) { Write-Host 'Podras elegir que archivos incluir en el nuevo commit.' }
    # Vista previa de todo el repositorio, incluidos archivos nuevos en subdirectorios.
    # --no-optional-locks evita refrescar el indice durante esta consulta.
    $previewArgs = @('--no-optional-locks','-c','core.quotePath=false',
        '-c','status.relativePaths=false','status','--short','--untracked-files=all','--no-renames')
    $preview = Invoke-GitResult -GitArgs $previewArgs
    if ($preview.Code -ne 0) {
        if ($preview.Text) { Write-Host $preview.Text }
        throw 'No se puede obtener la lista de archivos. No se prepararan cambios ni se subiran commits.'
    }
    if ($addSelectedFiles) {
        Write-Host "`nArchivos con cambios disponibles para seleccionar:" -ForegroundColor Cyan
        if ($preview.Text) {
            Write-Host $preview.Text
            Write-Host 'Leyenda: M = modificado, A = nuevo preparado, D = eliminado, ?? = nuevo sin preparar.'
            Write-Host 'Las dos columnas indican el estado del indice y del directorio de trabajo.'
        }
        else {
            Write-Host 'No hay archivos con cambios nuevos.'
        }
    }
    Write-Phase -Number 3 -Title 'Comparacion e incorporacion de commits remotos'
    if ($remoteState.LocalOnly) {
        Write-Step -State 'OMITIDO' -Text 'Modo solo local: no se consulta GitHub.'
        $localTip = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',"refs/heads/$($branch.Text.Trim())")
        if ($localTip.Code -eq 0) { $previewCommit = $localTip.Text.Trim() }
        else {
            $anyHead = Invoke-GitResult -GitArgs @('rev-parse','--verify','HEAD')
            if ($anyHead.Code -eq 0) { throw 'No se puede consultar el commit actual de la rama local.' }
            $previewCommit = ''
        }
        Write-Host 'Modo local: no se consulta la lista de commits pendientes en GitHub.'
    }
    else {
        $previewCommit = Show-PendingCommits -Destination $destinationUrl -BranchName $branch.Text.Trim()
    }
    if ($integrationState.Completed) {
        $preview = Invoke-GitResult -GitArgs $previewArgs
        if ($preview.Code -ne 0) { throw 'No se puede actualizar la lista de cambios despues de restaurarlos.' }
        if ($addSelectedFiles) {
            Write-Host "`nArchivos locales tras incorporar GitHub y recuperar tus cambios:" -ForegroundColor Cyan
            if ($preview.Text) { Write-Host $preview.Text }
            else { Write-Host 'No hay cambios nuevos para commit.' }
        }
    }
    # Revalidar cambios y commit antes de finalizar sin operaciones.
    $freshState = Invoke-GitResult -GitArgs $previewArgs
    if ($freshState.Code -ne 0) { throw 'No se puede comprobar si quedan cambios locales pendientes.' }
    $preview = $freshState
    $freshTip = Invoke-GitResult -GitArgs @('rev-parse','--verify','--quiet',"refs/heads/$($branch.Text.Trim())")
    if ($freshTip.Code -ne 0 -and $freshTip.Code -ne 1) { throw 'No se puede comprobar el commit local actual.' }
    $tipUnchanged = $false
    if ($previewCommit) { $tipUnchanged = $freshTip.Code -eq 0 -and $freshTip.Text.Trim() -eq $previewCommit }
    else { $tipUnchanged = $freshTip.Code -eq 1 }
    if (-not $preview.Text -and $tipUnchanged -and ($remoteState.LocalOnly -or $remoteState.Synchronized)) {
        $executionState.NoPending = $true
        if ($freshTip.Code -eq 0) { $runInfo.LastLocal = Get-CommitRecord -Revision $freshTip.Text.Trim() }
        Write-Phase -Number 4 -Title 'Seleccion y commit local'
        Write-Step -State 'OMITIDO' -Text 'No hay archivos pendientes. No se pide mensaje ni confirmacion para un commit nuevo.'
        Write-Phase -Number 5 -Title 'Publicacion en GitHub'
        if ($remoteState.LocalOnly) {
            Write-Step -State 'OMITIDO' -Text 'Modo solo local: no se realiza ninguna subida.'
            $logState.Outcome = 'Sin pendientes locales; GitHub no consultado por modo local'
        }
        else {
            $remoteState.PushSkipped = $true
            Write-Step -State 'OMITIDO' -Text 'Local y remoto coinciden. No se ejecuta git push.'
            if ($integrationState.Completed) { $logState.Outcome = 'Sin pendientes tras incorporar los commits remotos; push innecesario' }
            else { $logState.Outcome = 'Sin pendientes: local y remoto coinciden; push omitido' }
        }
        $resultCode = 0
        exit 0
    }
    Write-Phase -Number 4 -Title 'Seleccion y commit local'
    $trackedSnapshot = $null
    $selected = @()
    if ($addSelectedFiles) {
        $candidates = @(Get-CommitCandidates)
        $selected = @(Select-CommitFiles -Candidates $candidates)
        $selectedPaths = @($selected | ForEach-Object { $_.Path })
        $previewFiles = @($selected)
    }
    else {
        $trackedSnapshot = Get-TrackedChangeSnapshot
        $selectedPaths = @($trackedSnapshot.Paths)
        $previewFiles = @(foreach ($path in $selectedPaths) {
            [pscustomobject]@{ Path=$path; State=$trackedSnapshot.States[$path] }
        })
    }
    $pendingState.DecisionReached = $true
    $pendingState.Paths = @($selectedPaths)
    Write-Host "`nResumen antes de confirmar:" -ForegroundColor Cyan
    Write-Host "Rama: $($branch.Text.Trim())"
    if ($remoteState.LocalOnly) { Write-Host 'Modo: solo local, sin subida a GitHub.' }
    else {
        Write-Host "Remoto seleccionado: $($remoteState.Name)"
        Write-Host "Repositorio GitHub: $destinationUrl"
    }
    if ($addSelectedFiles) { Write-Host 'Preparacion: se ejecutara git add solo para los archivos elegidos.' }
    else { Write-Host 'Preparacion: automatica para archivos ya versionados; se incluye su version actual y sus eliminaciones. Los archivos nuevos quedan fuera.' }
    if ($addSelectedFiles) { Write-Host "Archivos elegidos: $($selectedPaths.Count)" }
    else { Write-Host "Archivos versionados con cambios: $($selectedPaths.Count)" }
    Write-RunLog -Kind 'SELECCION' -Text ("Archivos elegidos: $($selectedPaths.Count)`n" + ($selectedPaths -join "`n"))
    if ($selectedPaths.Count -gt 0) {
        Show-CommitPreviewTable -Files $previewFiles
        if ($remoteState.LocalOnly) { Write-Host 'Se creara un commit local solo con estos archivos.' }
        else { Write-Host 'El commit con estos archivos se sumara a los commits pendientes de subir.' }
    }
    elseif ($remoteState.LocalOnly) { Write-Host 'No se creara ningun commit nuevo. Los cambios locales se conservaran.' }
    else { Write-Host 'No se creara un commit nuevo. Se subiran los commits locales existentes.' }
    Write-Host ''
    if ($addSelectedFiles) { $confirmation = Read-Host 'Continuar con esta rama, repositorio y seleccion? [s/N]' }
    else { $confirmation = Read-Host 'Confirmar los cambios actuales de los archivos ya versionados en esta rama? [s/N]' }
    if (-not $confirmation -or $confirmation.Trim() -notmatch '^s(i|\u00ed)?$') {
        if ($integrationState.Completed) {
            Write-Host 'Subida cancelada. La integracion remota ya realizada se conserva en local.' -ForegroundColor Yellow
        }
        else {
            Write-Host 'Operacion cancelada. No se ha ejecutado git add, commit ni push.' -ForegroundColor Yellow
        }
        $logState.Outcome = 'Cancelado por el usuario'
        exit 0
    }
    # Detectar un cambio de rama externo mientras se esperaba la confirmacion.
    $confirmedBranch = Invoke-GitResult -GitArgs @('symbolic-ref','--quiet','--short','HEAD')
    if ($confirmedBranch.Code -ne 0 -or $confirmedBranch.Text.Trim() -cne $branch.Text.Trim()) {
        throw 'La rama activa ha cambiado. Ejecuta de nuevo el BAT para confirmar la nueva rama.'
    }
    if (-not $remoteState.LocalOnly) {
        if ((Get-PushDestination -RemoteName $remoteState.Name) -cne $destinationUrl) {
            throw 'El destino de subida ha cambiado durante la confirmacion. Ejecuta de nuevo el BAT para revisarlo.'
        }
    }
    $previewNow = Invoke-GitResult -GitArgs $previewArgs
    if ($previewNow.Code -ne 0 -or $previewNow.Text -cne $preview.Text) {
        throw 'La lista de archivos ha cambiado durante la confirmacion. Ejecuta de nuevo el BAT para revisarla.'
    }
    $localAfterConfirmation = Invoke-GitResult -GitArgs @('show-ref','--verify','--hash',"refs/heads/$($branch.Text.Trim())")
    if ($previewCommit) {
        if ($localAfterConfirmation.Code -ne 0 -or $localAfterConfirmation.Text.Trim() -ne $previewCommit) {
            throw 'Los commits locales han cambiado durante la confirmacion. Ejecuta de nuevo el BAT para revisar la lista.'
        }
    }
    elseif ($localAfterConfirmation.Code -eq 0) {
        throw 'Se ha creado un commit durante la confirmacion. Ejecuta de nuevo el BAT para revisar la lista.'
    }
    if (-not $addSelectedFiles) {
        $trackedNow = Get-TrackedChangeSnapshot
        if ($trackedNow.Signature -cne $trackedSnapshot.Signature) {
            throw 'El estado de los archivos versionados ha cambiado durante la confirmacion. Ejecuta de nuevo el BAT para revisarlo.'
        }
    }
    $message = $env:COMMIT_MESSAGE
    $unmerged = Invoke-GitResult -GitArgs @('ls-files','--unmerged')
    if ($unmerged.Code -ne 0) { throw 'No se puede comprobar si hay conflictos.' }
    if ($unmerged.Text) {
        throw 'Hay conflictos pendientes. Resuelvelos y marcalos con git add antes de ejecutar el BAT.'
    }
    $hasSelectedChanges = $false
    if ($selectedPaths.Count -gt 0) {
        $pathspecFile = [IO.Path]::GetTempFileName()
        [IO.File]::WriteAllText($pathspecFile, ($selectedPaths -join "`0") + "`0", (New-Object System.Text.UTF8Encoding($false)))
        if ($addSelectedFiles) {
            Write-Host 'Preparando solo los archivos seleccionados...'
            $pendingState.AddAttempted = $true
            $add = Invoke-GitResult -GitArgs @('--literal-pathspecs','add','-A',
                '--pathspec-from-file',$pathspecFile,'--pathspec-file-nul')
            Show-GitOutput -Result $add
            if ($add.Code -ne 0) {
                throw 'No se han podido preparar los archivos seleccionados. Revisa git status. No se creara el commit ni se subira la rama.'
            }
            $pendingState.AddSucceeded = $true
            $staged = Invoke-GitResult -GitArgs @('diff','--cached','--name-only','-z','--no-renames')
            if ($staged.Code -ne 0) { throw 'No se pueden comprobar los archivos seleccionados preparados.' }
            $stagedNames = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal)
            foreach ($name in ($staged.Text -split "`0")) {
                if ($name) { [void]$stagedNames.Add($name) }
            }
            foreach ($path in $selectedPaths) {
                if ($stagedNames.Contains($path)) { $hasSelectedChanges = $true; break }
            }
        }
        else {
            Write-Host 'Se confirmaran automaticamente las modificaciones/eliminaciones de archivos ya versionados. Los nuevos se conservan fuera.'
            $hasSelectedChanges = $true
        }
    }
    if ($hasSelectedChanges) {
        Write-Host "Rama: $($branch.Text.Trim())"
        if ($addSelectedFiles) { Write-Host 'Se creara el commit solo con los archivos seleccionados.' }
        else {
            Assert-IntegrationReady
            Write-Host 'Se creara el commit con la version actual de los archivos ya versionados modificados o eliminados.'
        }
        $suggestedMessage = ''
        if ([string]::IsNullOrWhiteSpace($message)) { $suggestedMessage = Get-PreviousCommitSubject }
        while ([string]::IsNullOrWhiteSpace($message)) {
            $message = Read-EditableCommitMessage -InitialText $suggestedMessage
            $suggestedMessage = ''
            if ([string]::IsNullOrWhiteSpace($message)) {
                Write-Host 'El mensaje no puede estar vacio.' -ForegroundColor Yellow
            }
        }
        Write-Host "Mensaje: $message"
        # Archivo temporal UTF-8: conserva tildes y evita pasar el mensaje como codigo.
        $messageFile = [IO.Path]::GetTempFileName()
        [IO.File]::WriteAllText($messageFile, $message, (New-Object System.Text.UTF8Encoding($false)))
        Write-Host "`nCreando el commit..."
        $pendingState.CommitAttempted = $true
        # Salida en directo para mostrar los hooks y posibles solicitudes de firma.
        $ErrorActionPreference = 'Continue'
        if ($addSelectedFiles) {
            $commitArgs = @('--literal-pathspecs','-c','i18n.commitEncoding=UTF-8','commit','--only',
                '--cleanup=verbatim','--file',$messageFile,'--pathspec-from-file',$pathspecFile,'--pathspec-file-nul')
            $commitCode = Invoke-GitLive -GitArgs $commitArgs
        }
        else {
            $commitArgs = @('--literal-pathspecs','-c','i18n.commitEncoding=UTF-8','commit','--only',
                '--cleanup=verbatim','--file',$messageFile,'--pathspec-from-file',$pathspecFile,'--pathspec-file-nul')
            $commitCode = Invoke-GitLive -GitArgs $commitArgs -HideInformationalOutput
        }
        $ErrorActionPreference = 'Stop'
        if ($commitCode -ne 0) {
            throw 'Git no ha completado el commit. Revisa el error anterior (identidad, hooks, firma o conflictos).'
        }
        $commitCreated = $true
        $remoteState.Synchronized = $false
    }
    else {
        Write-Host 'No hay cambios seleccionados para un nuevo commit.' -ForegroundColor Yellow
    }
    $head = Invoke-GitResult -GitArgs @('rev-parse','--verify','HEAD')
    if ($head.Code -ne 0 -and -not $remoteState.LocalOnly) { throw 'La rama no tiene un commit valido para subir. Revisa git log -1.' }
    if ($head.Code -ne 0 -and ($commitCreated -or $previewCommit)) { throw 'No se puede verificar el commit local en HEAD. Revisa git log -1.' }
    if ($head.Code -eq 0) { $runInfo.LastLocal = Get-CommitRecord -Revision $head.Text.Trim() }
    if ($commitCreated) {
        $runInfo.Created = $runInfo.LastLocal
        Write-Host "`nCORRECTO: Commit creado en '$($branch.Text.Trim())'." -ForegroundColor Green
    }
    if ($head.Code -eq 0) { Write-Host "Commit local: $($head.Text.Trim())" }
    else { Write-Host 'La rama todavia no tiene commits.' }
    $currentBranch = Invoke-GitResult -GitArgs @('symbolic-ref','--quiet','--short','HEAD')
    if ($currentBranch.Code -ne 0 -or $currentBranch.Text.Trim() -cne $branch.Text.Trim()) {
        throw 'La rama activa ha cambiado durante la operacion. Revisa git status antes de subir.'
    }
    Write-Phase -Number 5 -Title 'Publicacion en GitHub'
    if ($remoteState.LocalOnly) {
        Write-Step -State 'OMITIDO' -Text 'Trabajo local finalizado. No se consulta ni actualiza ningun remoto.'
    }
    else {
        $env:PUSH_BRANCH = $currentBranch.Text.Trim()
        Write-Host "`nComprobando si es necesario subir la rama actual..."
        Publish-CurrentBranch -ConfirmedDestination $destinationUrl
    }
    $status = Invoke-GitResult -GitArgs @('status','--short')
    if ($status.Code -eq 0 -and $status.Text) {
        if ($addSelectedFiles) {
            Write-Host "`nQuedan cambios locales fuera del commit:"
            Write-Host $status.Text
        }
        else { Write-Host 'Quedan cambios locales sin incluir en el commit. Puedes revisarlos con git status.' }
    }
    $resultCode = 0
    if ($remoteState.LocalOnly) {
        if ($commitCreated) { $logState.Outcome = 'Correcto: commit local creado; sin consultas ni subida a remotos' }
        else { $logState.Outcome = 'Correcto: ejecucion local sin nuevo commit; sin consultas ni subida a remotos' }
    }
    elseif ($remoteState.PushSkipped) { $logState.Outcome = 'Correcto: GitHub ya esta al dia; push omitido' }
    else { $logState.Outcome = 'Correcto: subida verificada' }
}
catch {
    if ($_.Exception -is [OperationCanceledException]) {
        $logState.Outcome = 'Cancelado por el usuario'
        $resultCode = 0
        Write-RunLog -Kind 'CANCELADO' -Text $_.Exception.Message
        Write-Host "`nOperacion cancelada. No se crea el commit ni se realiza la subida." -ForegroundColor Yellow
    }
    else {
        $logState.Outcome = 'Error'
        $pendingState.Error = $_.Exception.Message
        Write-RunLog -Kind 'ERROR' -Text $_.Exception.Message
        if ($_.ScriptStackTrace) { Write-RunLog -Kind 'CONTEXTO' -Text $_.ScriptStackTrace }
        Write-Host "`nERROR: $($_.Exception.Message)" -ForegroundColor Red
    }
    if ($commitCreated) {
        Write-Host 'El commit local ya esta creado y se conserva.' -ForegroundColor Yellow
        if (-not $remoteState.LocalOnly) {
            Write-Host 'No repitas el commit: revisa el error y reintenta la subida desde este lanzador sin elegir archivos.'
        }
    }
    elseif ($integrationState.Completed) {
        Write-Host 'La integracion de commits remotos ya realizada se conserva en local. Revisa git status antes de reintentar.' -ForegroundColor Yellow
    }
    if ($stashState.Hash) {
        Write-Host "Stash de esta ejecucion: $($stashState.Hash)" -ForegroundColor Yellow
        if ($stashState.Restored) {
            Write-Host 'Tus cambios ya estan restaurados; queda una copia temporal adicional. No vuelvas a aplicarla.'
        }
        elseif ($stashState.RestoreAttempted) {
            Write-Host 'Ya se intento restaurar el stash. Revisa git status: puede haber cambios aplicados parcialmente o conflictos.'
            Write-Host 'No vuelvas a aplicarlo sin revisar y resolver primero el estado actual. La copia temporal se conserva.'
        }
        else {
            Write-Host 'Tus cambios siguen guardados en el stash. Finaliza o cancela primero cualquier fusion pendiente.'
            Write-Host 'Para cancelar una fusion pendiente: git merge --abort'
            Write-Host 'Despues, desde la rama correcta y con el directorio limpio, recupera tus cambios con:'
            Write-Host ('git stash apply --index ' + $stashState.Hash)
        }
    }
}
finally {
    Write-Phase -Number 6 -Title 'Resultado y archivos generados'
    if ($reportState.Csv) { Write-Step -State 'REVISION NECESARIA' -Text 'Se ha exportado un informe para resolver incidencias fuera del BAT.' }
    elseif ($logState.Outcome -eq 'Error') { Write-Step -State 'ERROR' -Text 'Ejecucion detenida. Revisa el detalle y el log.' }
    elseif ($logState.Outcome -eq 'Cancelado por el usuario') { Write-Step -State 'CANCELADO' -Text 'Operacion cancelada por el usuario.' }
    elseif ($executionState.NoPending) { Write-Step -State 'SIN PENDIENTES' -Text 'No quedan operaciones de commit o subida por realizar en el modo elegido.' }
    elseif ($logState.Outcome -eq 'Interrumpido o incompleto') { Write-Step -State 'INTERRUMPIDO' -Text 'La ejecucion no ha terminado normalmente; revisa su estado.' }
    else { Write-Step -State 'OK' -Text 'Procesamiento completado. El resumen indica si quedan archivos locales pendientes.' }
    if ($pathspecFile -and [IO.File]::Exists($pathspecFile)) {
        try { [IO.File]::Delete($pathspecFile) }
        catch { Write-Host 'AVISO: No se pudo eliminar el archivo temporal de seleccion.' -ForegroundColor Yellow }
    }
    if ($messageFile -and [IO.File]::Exists($messageFile)) {
        try { [IO.File]::Delete($messageFile) }
        catch { Write-Host 'AVISO: No se pudo eliminar el archivo temporal del mensaje.' -ForegroundColor Yellow }
    }
    if ($stashState.Hash) {
        Write-RunLog -Kind 'RECUPERACION' -Text ("Stash de esta ejecucion: $($stashState.Hash); restaurado: $(ConvertTo-YesNo $stashState.Restored); restauracion intentada: $(ConvertTo-YesNo $stashState.RestoreAttempted)")
    }
    if ($recoveryState.Directory) {
        Write-RunLog -Kind 'RECUPERACION' -Text ("Directorio: $($recoveryState.Directory); local: $($recoveryState.LocalRef); remoto: $($recoveryState.RemoteRef); archivos: $($recoveryState.StashRef)")
        if ($recoveryState.Manifest) {
            Write-Host "`nInstrucciones y referencias de recuperacion: $($recoveryState.Manifest)" -ForegroundColor Cyan
        }
        else { Write-Host "`nDirectorio de recuperacion: $($recoveryState.Directory)" -ForegroundColor Cyan }
    }
    if ($reportState.Csv) {
        Write-RunLog -Kind 'INFORME' -Text ("Informe pendiente de revisar: $($reportState.Csv); rutas: $($reportState.Txt)")
    }
    try { Write-FinalPendingSummary }
    catch {
        Write-PendingSummaryLine -Kind 'RESUMEN_FINAL' -Text ('No se pudo completar el resumen de pendientes: ' + $_.Exception.Message)
    }
    Write-RunLog -Kind 'FIN' -Text $logState.Outcome
    if (-not $logState.Path) {
        try { Initialize-RunLog -Directory (Join-Path ([IO.Path]::GetTempPath()) 'git-logs') }
        catch { Write-Host 'No se ha podido guardar el log ni siquiera en el directorio temporal.' -ForegroundColor Yellow }
    }
    if ($logState.Path) {
        Write-Host "`nLog guardado en: $($logState.Path)" -ForegroundColor Cyan
        if ($logState.WriteFailed) { Write-Host 'AVISO: El log puede estar incompleto por un error de escritura.' -ForegroundColor Yellow }
    }
}
exit $resultCode
