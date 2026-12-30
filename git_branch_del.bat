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
set "OPT_LOCAL=--local"
set "OPT_REMOTE_ONLY=--remote-only"
set "OPT_BOTH=--both"
set "OPT_MAIN_BRANCH=--main-branch"
set "OPT_REMOTE=--remote"
set "OPT_ALLOW_UNMERGED=--allow-unmerged"
set "OPT_NO_GITHUB_QUERY=--no-github-query"
set "OPT_QUERY_GITHUB=--query-github"

:default_options
rem Valores por defecto editables. Borrado: local, remota o ambas.
set "MOSTRAR_COMANDOS_GIT=0"
set "BORRADO=local"
set "ALCANCE_EXPLICITO=0"
set "CONSULTAR_GITHUB=1"
set "PERMITIR_NO_INTEGRADA=0"
set "FLOW_BRANCH="
set "FLOW_TARGET="
set "FLOW_REMOTE="
set "FLOW_FILE=%~f0"
:parse
if "%~1"=="" goto :run
if /I "%~1"=="%OPT_HELP%" goto :help
if /I "%~1"=="%OPT_HELP_SHORT%" goto :help
if /I "%~1"=="%OPT_LOCAL%" goto :local
if /I "%~1"=="%OPT_REMOTE_ONLY%" goto :remote_only
if /I "%~1"=="%OPT_BOTH%" goto :both
if /I "%~1"=="%OPT_MAIN_BRANCH%" goto :target
if /I "%~1"=="%OPT_REMOTE%" goto :remote
if /I "%~1"=="%OPT_ALLOW_UNMERGED%" goto :unmerged
if /I "%~1"=="%OPT_NO_GITHUB_QUERY%" goto :offline
if /I "%~1"=="%OPT_QUERY_GITHUB%" goto :online
if /I "%~1"=="%OPT_SHOW_COMMANDS%" goto :show
if /I "%~1"=="%OPT_HIDE_COMMANDS%" goto :hide
if defined FLOW_BRANCH goto :invalid
set "FLOW_BRANCH=%~1"
shift /1
goto :parse
:local
set "BORRADO=local"
set "ALCANCE_EXPLICITO=1"
shift /1
goto :parse
:remote_only
set "BORRADO=remota"
set "ALCANCE_EXPLICITO=1"
shift /1
goto :parse
:both
set "BORRADO=ambas"
set "ALCANCE_EXPLICITO=1"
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
:unmerged
set "PERMITIR_NO_INTEGRADA=1"
shift /1
goto :parse
:offline
set "CONSULTAR_GITHUB=0"
shift /1
goto :parse
:online
set "CONSULTAR_GITHUB=1"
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
echo Uso: %~nx0 [branch] [%OPT_LOCAL% ^| %OPT_REMOTE_ONLY% ^| %OPT_BOTH%] [%OPT_MAIN_BRANCH% name] [%OPT_REMOTE% name] [%OPT_ALLOW_UNMERGED%] [%OPT_QUERY_GITHUB% ^| %OPT_NO_GITHUB_QUERY%] [%OPT_SHOW_COMMANDS% ^| %OPT_HIDE_COMMANDS%]
echo Por defecto consulta GitHub para el listado y borra solo en local, tras confirmar.
echo Consultar GitHub no autoriza su borrado; el alcance se elige o indica por parametro.
echo Sin parametros muestra una tabla numerada de ramas y permite elegir por numero.
echo Indica ubicacion e integracion en la principal local y de GitHub, por separado.
echo Si = contenida en la principal; No = commits exclusivos; No comprobado = no verificable.
echo Descarga referencias temporales para comprobar GitHub sin cambiar ramas ni archivos.
echo Marca ramas protegidas o abiertas; la integracion se vuelve a revisar antes de borrar.
echo Al elegir una rama en ambos sitios, permite escoger el alcance; por defecto solo local.
echo %OPT_QUERY_GITHUB%: habilitar la consulta de ramas de GitHub para el listado.
echo %OPT_NO_GITHUB_QUERY%: listado y borrado exclusivamente locales, sin red ni gh.
echo Sin acceso a GitHub, marca su estado como no consultado; no usa referencias remotas obsoletas.
echo Protege main, master, la principal indicada y cualquier rama abierta en un worktree.
echo %OPT_REMOTE_ONLY%: borra solo en GitHub. %OPT_BOTH%: GitHub primero y despues local.
echo %OPT_ALLOW_UNMERGED%: permite borrar commits exclusivos tras mostrarlos y exigir confirmacion reforzada.
echo Guarda referencias de recuperacion antes de borrar. Nunca borra archivos del directorio de trabajo.
echo %OPT_MAIN_BRANCH%: rama en la que se comprobara que estan integrados los commits.
echo %OPT_REMOTE%: selecciona el repositorio de GitHub sin depender del nombre origin.
echo %OPT_SHOW_COMMANDS%: muestra comandos y resultados; el log siempre los registra.
echo Para GitHub requiere GitHub CLI: winget install --id GitHub.cli --exact
echo Ejemplos: %~nx0 feature/mi-cambio
echo           %~nx0 feature/mi-cambio %OPT_BOTH%
echo Ver ayuda: %~nx0 %OPT_HELP% ^| %OPT_HELP_SHORT%
echo Ejemplo en PowerShell: ^& ".\%~nx0" feature/mi-cambio %OPT_BOTH%
echo Nombres de los parametros editables en el bloque :option_names de este BAT.
echo Logs: directorio Git / git-logs. Las referencias de recuperacion no se suben a GitHub.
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
    Local = $env:OPT_LOCAL
    RemoteOnly = $env:OPT_REMOTE_ONLY
    Both = $env:OPT_BOTH
    MainBranch = $env:OPT_MAIN_BRANCH
    Remote = $env:OPT_REMOTE
    AllowUnmerged = $env:OPT_ALLOW_UNMERGED
    NoGitHubQuery = $env:OPT_NO_GITHUB_QUERY
    QueryGitHub = $env:OPT_QUERY_GITHUB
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
    if ($names.Count -eq 0) { throw ('No hay remotos configurados. Configura el repositorio GitHub o utiliza {0}.' -f $optionNames.NoGitHubQuery) }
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
function Local-Tip {
    param([string]$Name)
    $exists = Run 'git' @('show-ref','--verify','--quiet',"refs/heads/$Name")
    if ($exists.Code -eq 1) { return $null }
    if ($exists.Code -ne 0) { throw ('No se puede consultar la rama local: ' + $Name) }
    return (Invoke-Git @('rev-parse','--verify',"refs/heads/${Name}^{commit}")).Trim()
}
function Check-BranchName {
    param([string]$Name)
    if ([string]::IsNullOrWhiteSpace($Name) -or $Name.StartsWith('-') -or $Name -ceq 'HEAD' -or $Name.Contains([char]34)) { throw 'Nombre de rama no valido o con comillas no admitidas.' }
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


$phaseCount = 4
$name = $env:FLOW_BRANCH
$principal = $env:FLOW_TARGET
$remote = $env:FLOW_REMOTE
$mode = $env:BORRADO
$scopeExplicit = $env:ALCANCE_EXPLICITO -eq '1'
$queryGitHub = $env:CONSULTAR_GITHUB -ne '0'
$catalogRemote = @{ Available=$false; Reason=$null; Heads=$null }
$catalogReviewPrefix=$null
$catalogIntegration=@{
    LocalReady=$false; RemoteReady=$false; LocalBase=$null; RemoteBase=$null; LocalReason=$null; RemoteReason=$null
    LocalMerged=(New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal))
    RemoteMerged=(New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal))
    LocalCache=(New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal))
    RemoteCache=(New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal))
    RemoteSnapshot=(New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal))
}
$allowUnmerged = $env:PERMITIR_NO_INTEGRADA -eq '1'
$deleteLocal = $mode -in @('local','ambas')
$deleteRemote = $mode -in @('remota','ambas')
$localDeleted = $false
$remoteDeleted = $false
$remoteAttempted = $false
$backupRoot = $null
$localBackup = $null
$remoteBackup = $null
$tempRefs = New-Object 'System.Collections.Generic.List[string]'
$env:GH_HOST = 'github.com'
function Remote-Tip {
    param([string]$BranchName)
    $text = Invoke-Git (@($credentialArgs) + @('ls-remote','--',$httpsUrl,"refs/heads/$BranchName"))
    if (-not $text) { return $null }
    if ($text -notmatch '^([0-9a-f]{40,64})\s+refs/heads/') { throw 'No se puede interpretar la referencia remota.' }
    return $Matches[1]
}
function Remote-Default {
    $text = Invoke-Git (@($credentialArgs) + @('ls-remote','--symref','--',$httpsUrl,'HEAD'))
    foreach ($line in ($text -split "`r?`n")) {
        if ($line -match '^ref: refs/heads/(.+)\s+HEAD$') { return $Matches[1] }
    }
    return $null
}
function Fetch-ReviewTip {
    param([string]$BranchName,[string]$Expected)
    $ref = 'refs/git-delete-review/' + [guid]::NewGuid().ToString('N')
    [void]$tempRefs.Add($ref)
    [void](Invoke-Git (@($credentialArgs) + @('fetch','--no-tags','--no-write-fetch-head','--no-recurse-submodules','--',$httpsUrl,"refs/heads/${BranchName}:$ref")))
    if ((Invoke-Git @('rev-parse',"${ref}^{commit}")).Trim() -cne $Expected) { throw 'El remoto ha cambiado durante la consulta. Repite el BAT.' }
}
function Assert-NotCheckedOut {
    $text = Invoke-Git @('worktree','list','--porcelain','-z')
    $path = ''
    foreach ($record in ($text -split "`0")) {
        if ($record.StartsWith('worktree ')) { $path=$record.Substring(9) }
        if ($record -ceq "branch refs/heads/$name") { throw ('La rama esta seleccionada en un worktree: ' + $path + '. Cambia de rama antes de borrarla.') }
    }
}
function Choose-Principal {
    if ($principal) { return $principal }
    if ($remoteDefault) { return $remoteDefault }
    $candidates = @('main','master' | Where-Object { Local-Tip $_ })
    if ($candidates.Count -eq 1) { return $candidates[0] }
    if ($candidates.Count -eq 0) { throw ('Indica la principal mediante {0} nombre para comprobar la integracion.' -f $optionNames.MainBranch) }
    Write-Host 'Elige la principal para comprobar la integracion:'
    Write-Host '[1] main'; Write-Host '[2] master'
    $choice=Read-Host 'Numero (Intro para cancelar)'
    if (-not $choice) { throw [OperationCanceledException]::new('Principal no indicada.') }
    if ($choice -notmatch '^[12]$') { throw 'Seleccion no valida.' }
    return $candidates[([int]$choice-1)]
}
function Initialize-CatalogIntegration {
    $catalogIntegration.LocalBase=Local-Tip $principal
    if ($catalogRemote.Available -and $catalogRemote.Heads.ContainsKey($principal)) {
        $catalogIntegration.RemoteBase=$catalogRemote.Heads[$principal]
    }
    if ((Invoke-Git @('rev-parse','--is-shallow-repository')).Trim() -eq 'true') {
        $catalogIntegration.LocalReason='Historial superficial; no se puede comprobar la integracion completa.'
        $catalogIntegration.RemoteReason=$catalogIntegration.LocalReason
        return
    }
    if ($catalogIntegration.LocalBase) {
        try {
            # Un solo recorrido clasifica las ramas ya integradas. Se conserva el SHA, no solo el nombre.
            $merged=Invoke-Git @('for-each-ref',('--merged='+$catalogIntegration.LocalBase),'--format=%(objectname)','refs/heads')
            foreach ($hash in ($merged -split "`r?`n")) { if ($hash) { [void]$catalogIntegration.LocalMerged.Add($hash) } }
            $catalogIntegration.LocalReady=$true
        }
        catch { $catalogIntegration.LocalReason=$_.Exception.Message; Write-Log 'INTEGRACION_LISTADO_NO_DISPONIBLE' $_.Exception.Message }
    }
    else { $catalogIntegration.LocalReason='La principal seleccionada no existe en local.' }
    if (-not $catalogRemote.Available) { $catalogIntegration.RemoteReason='GitHub no consultado.'; return }
    if (-not $catalogIntegration.RemoteBase) { $catalogIntegration.RemoteReason='La principal seleccionada no existe en GitHub.'; return }
    try {
        Write-Host 'Comprobando la integracion de las ramas de GitHub...'
        # Una descarga por lotes; no actualizar ramas locales, referencias de seguimiento ni FETCH_HEAD.
        [void](Invoke-Git (@($credentialArgs)+@('fetch','--no-tags','--no-write-fetch-head','--no-recurse-submodules',
            '--',$httpsUrl,('refs/heads/*:'+ $catalogReviewPrefix +'*'))))
        $fetched=Invoke-Git @('for-each-ref','--format=%(objectname)%09%(refname)',$catalogReviewPrefix)
        foreach ($line in ($fetched -split "`r?`n")) {
            if (-not $line) { continue }
            if ($line -notmatch '^([0-9a-f]{40,64})\t(.+)$') { throw 'No se pueden interpretar las referencias temporales de GitHub.' }
            $hash=$Matches[1]; $ref=$Matches[2]
            if (-not $ref.StartsWith($catalogReviewPrefix,[StringComparison]::Ordinal)) { throw 'Referencia temporal inesperada.' }
            $catalogIntegration.RemoteSnapshot.Add($ref.Substring($catalogReviewPrefix.Length),$hash)
        }
        if (-not $catalogIntegration.RemoteSnapshot.ContainsKey($principal) -or
            $catalogIntegration.RemoteSnapshot[$principal] -cne $catalogIntegration.RemoteBase) {
            throw 'La principal de GitHub ha cambiado durante la consulta; su integracion queda sin comprobar.'
        }
        $merged=Invoke-Git @('for-each-ref',('--merged='+$catalogIntegration.RemoteBase),'--format=%(objectname)',$catalogReviewPrefix)
        foreach ($hash in ($merged -split "`r?`n")) { if ($hash) { [void]$catalogIntegration.RemoteMerged.Add($hash) } }
        $catalogIntegration.RemoteReady=$true
    }
    catch {
        $catalogIntegration.RemoteReason=$_.Exception.Message
        Write-Log 'INTEGRACION_LISTADO_NO_DISPONIBLE' $_.Exception.Message
        Write-Host 'No se pudo comprobar toda la integracion remota; se indicara No comprobado.' -ForegroundColor Yellow
    }
}
function Catalog-IntegrationLabel {
    param([string]$Tip,[string]$Side)
    if ($Side -eq 'Local') {
        if (-not $catalogIntegration.LocalReady) { return 'No comprobado' }
        $base=$catalogIntegration.LocalBase; $merged=$catalogIntegration.LocalMerged; $cache=$catalogIntegration.LocalCache
    }
    else {
        if (-not $catalogIntegration.RemoteReady) { return 'No comprobado' }
        $base=$catalogIntegration.RemoteBase; $merged=$catalogIntegration.RemoteMerged; $cache=$catalogIntegration.RemoteCache
    }
    if ($merged.Contains($Tip)) { return 'Si' }
    if ($cache.ContainsKey($Tip)) { return $cache[$Tip] }
    try {
        # Comparar SHAs fijos evita confundir cambios concurrentes de nombres de rama.
        $label=if (Is-Ancestor $Tip $base) { 'Si' } else { 'No' }
    }
    catch { $label='No comprobado'; Write-Log 'INTEGRACION_LISTADO_NO_DISPONIBLE' $_.Exception.Message }
    $cache[$Tip]=$label
    return $label
}
function Get-BranchCatalog {
    $localHeads = New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal)
    $text = Invoke-Git @('for-each-ref','--format=%(objectname)%09%(refname:strip=2)','refs/heads')
    foreach ($line in ($text -split "`r?`n")) {
        if (-not $line) { continue }
        if ($line -notmatch '^([0-9a-f]{40,64})\t(.+)$') { throw 'No se puede interpretar una rama local del listado.' }
        $localHeads.Add($Matches[2],$Matches[1])
    }
    $opened = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal)
    $trees = Invoke-Git @('worktree','list','--porcelain','-z')
    foreach ($record in ($trees -split "`0")) {
        if ($record.StartsWith('branch refs/heads/')) { [void]$opened.Add($record.Substring(18)) }
    }
    $names = New-Object 'System.Collections.Generic.SortedSet[string]' ([StringComparer]::Ordinal)
    foreach ($key in $localHeads.Keys) { [void]$names.Add($key) }
    if ($catalogRemote.Available) { foreach ($key in $catalogRemote.Heads.Keys) { [void]$names.Add($key) } }
    $number = 0
    foreach ($branchName in $names) {
        $number++
        $inLocal = $localHeads.ContainsKey($branchName)
        $inGitHub = $catalogRemote.Available -and $catalogRemote.Heads.ContainsKey($branchName)
        if ($inLocal -and $inGitHub) { $location='Local y GitHub' }
        elseif ($inGitHub) { $location='Solo GitHub' }
        elseif ($catalogRemote.Available) { $location='Solo local' }
        else { $location='Local; GitHub sin consultar' }
        $blocked = $null
        if ($branchName -in @('main','master') -or ($principal -and $branchName -ceq $principal) -or
            ($remoteDefault -and $branchName -ceq $remoteDefault)) { $blocked='Protegida: principal' }
        if ($opened.Contains($branchName)) { $blocked='Protegida: en uso en worktree' }
        if ($branchName -ceq $active) { $blocked='Protegida: rama actual' }
        if ($branchName.Contains([char]34)) { $blocked='Nombre con comillas no admitido' }
        $localStatus='No existe'
        $localTip=$null
        if ($inLocal) { $localTip=$localHeads[$branchName]; $localStatus=Catalog-IntegrationLabel $localTip 'Local' }
        $remoteStatus='No comprobado'
        $remoteTip=$null
        if ($catalogRemote.Available) {
            $remoteStatus='No existe'
            if ($inGitHub) {
                $remoteTip=$catalogRemote.Heads[$branchName]
                if ($catalogIntegration.RemoteSnapshot.ContainsKey($branchName) -and
                    $catalogIntegration.RemoteSnapshot[$branchName] -ceq $remoteTip) { $remoteStatus=Catalog-IntegrationLabel $remoteTip 'GitHub' }
                else { $remoteStatus='No comprobado' }
            }
        }
        [pscustomobject]@{
            Numero=$number; Rama=$branchName; Ubicacion=$location; Estado=$(if ($blocked) { $blocked } else { 'Disponible para revisar' })
            IntegradaLocal=$localStatus; IntegradaGitHub=$remoteStatus; TipLocal=$localTip; TipGitHub=$remoteTip
            EnLocal=$inLocal; EnGitHub=$inGitHub; Bloqueada=[bool]$blocked
        }
    }
}
function Show-BranchCatalog {
    param([object[]]$Rows)
    Write-Host "`nRamas disponibles:" -ForegroundColor Cyan
    if ($catalogRemote.Available) { Write-Host "GitHub consultado: https://github.com/$repoName; remoto: $remote" }
    else { Write-Host ('GitHub sin consultar: ' + $catalogRemote.Reason) -ForegroundColor Yellow }
    $width=120
    try { $width=[Math]::Max(90,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    Write-Host ('Principal de referencia: '+$principal)
    Write-Host ('Principal local: '+$(if ($catalogIntegration.LocalBase) { $catalogIntegration.LocalBase } else { '(no disponible)' }))
    Write-Host ('Principal GitHub: '+$(if ($catalogIntegration.RemoteBase) { $catalogIntegration.RemoteBase } else { '(no disponible o no consultada)' }))
    if ($catalogIntegration.LocalReason) { Write-Host ('Integracion local no comprobada: '+$catalogIntegration.LocalReason) -ForegroundColor Yellow }
    if ($catalogIntegration.RemoteReason) { Write-Host ('Integracion GitHub no comprobada: '+$catalogIntegration.RemoteReason) -ForegroundColor Yellow }
    Write-Log 'BASES_LISTADO' ("Principal=$principal; local=$($catalogIntegration.LocalBase); GitHub=$($catalogIntegration.RemoteBase)")
    $nameWidth=[Math]::Max(16,[int](($width-60)/2))
    $columns=@(@{Expression='Numero';Label='N';Width=3},@{Expression='Rama';Width=$nameWidth},
        @{Expression='Ubicacion';Width=19},@{Expression='IntegradaLocal';Label='Integrada local';Width=16},
        @{Expression='IntegradaGitHub';Label='Integrada GitHub';Width=16},@{Expression='Estado';Width=($width-$nameWidth-61)})
    Write-Host (($Rows | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    foreach ($row in $Rows) { Write-Log 'LISTADO_RAMAS' ($row.Numero.ToString()+' | '+$row.Rama+' | '+$row.Ubicacion+' | Local='+$row.IntegradaLocal+' ('+$row.TipLocal+') | GitHub='+$row.IntegradaGitHub+' ('+$row.TipGitHub+') | '+$row.Estado) }
    Write-Host 'Si = todos sus commits estan contenidos en la principal de ese mismo sitio. No = tiene commits fuera de esa principal.'
    Write-Host 'No comprobado = falta informacion; No existe = no hay copia de la rama en ese sitio.'
    Write-Host 'La comprobacion usa el historial: un squash o rebase puede mostrar No aunque se hayan copiado los cambios.'
    Write-Host 'Una rama integrada puede seguir protegida o en uso. Antes de borrar se volvera a comprobar su estado.'
}
function Choose-DeleteScope {
    param($Row)
    if ($Row.EnLocal -and -not $Row.EnGitHub) { return 'local' }
    if (-not $Row.EnLocal) {
        Write-Host 'Esta rama solo esta en GitHub.'
        Write-Host '[1] Eliminar en GitHub; [0] Volver al listado (predeterminado).'
        while ($true) {
            $value=Read-Host 'Alcance [0]'
            if ([string]::IsNullOrWhiteSpace($value) -or $value.Trim() -eq '0') { return $null }
            if ($value.Trim() -eq '1') { return 'remota' }
            Write-Host 'Elige 1 o 0.' -ForegroundColor Yellow
        }
    }
    Write-Host 'La rama existe en ambos sitios. Elige donde eliminarla:'
    Write-Host '[1] Solo local; [2] Solo GitHub; [3] Ambos; [0] Volver al listado.'
    $default=1
    if ($mode -eq 'remota') { $default=2 } elseif ($mode -eq 'ambas') { $default=3 }
    while ($true) {
        $value=Read-Host ('Alcance ['+$default+']')
        if ([string]::IsNullOrWhiteSpace($value)) { $value=[string]$default }
        switch ($value.Trim()) {
            '0' { return $null }
            '1' { return 'local' }
            '2' { return 'remota' }
            '3' { return 'ambas' }
            default { Write-Host 'Elige 0, 1, 2 o 3.' -ForegroundColor Yellow }
        }
    }
}
try {
    Phase 1 'Rama y alcance del borrado'
    $repo = Start-Repository 'eliminar_rama'; $root=$repo.Root; $logFile=$repo.Log
    Assert-NoGitOperation
    if ($mode -notin @('local','remota','ambas')) { throw 'Alcance de borrado no valido.' }
    $active = (Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim()
    if (-not $queryGitHub -and $deleteRemote) { throw ('{0} solo se puede usar para borrar en local.' -f $optionNames.NoGitHubQuery) }
    $remoteDefault=$null
    $remoteOriginal=$null
    $remotePrincipal=$null
    if ($queryGitHub) {
        try {
            $remotes=@((Invoke-Git @('remote')) -split "`r?`n" | Where-Object { $_ })
            if ($remotes.Count -eq 0) { throw 'No hay ningun remoto configurado.' }
            if (-not $remote) { $remote=Select-Remote $(if ($principal) { $principal } else { $active }) }
            if ($remotes -cnotcontains $remote) { throw 'El remoto indicado no existe.' }
            $repoName=Get-GitHubRepo $remote
            $httpsUrl="https://github.com/$repoName.git"
            if (-not (Get-Command gh -ErrorAction SilentlyContinue)) { throw ('Falta GitHub CLI (gh). Instala: winget install --id GitHub.cli --exact ; o usa {0}.' -f $optionNames.NoGitHubQuery) }
            $auth=Run 'gh' @('auth','status','--hostname','github.com') -Private
            if ($auth.Code -ne 0) {
                Write-Host 'Para consultar las ramas de GitHub, completa el inicio de sesion en el navegador.'
                Write-Log 'AUTH' 'Inicio web; no se guarda la salida privada.'
                $ErrorActionPreference='Continue'
                & gh auth login --hostname github.com --web --git-protocol https
                $login=$LASTEXITCODE
                $ErrorActionPreference='Stop'
                if ($login -ne 0) { throw 'No se ha completado la autenticacion en GitHub.' }
            }
            $credentialArgs=@('-c','credential.helper=','-c','credential.helper=!gh auth git-credential')
            $heads=New-Object 'System.Collections.Generic.Dictionary[string,string]' ([StringComparer]::Ordinal)
            $remoteText=Invoke-Git (@($credentialArgs)+@('ls-remote','--heads','--',$httpsUrl))
            foreach ($line in ($remoteText -split "`r?`n")) {
                if (-not $line) { continue }
                if ($line -notmatch '^([0-9a-f]{40,64})\s+refs/heads/(.+)$') { throw 'No se puede interpretar la lista de ramas de GitHub.' }
                $heads.Add($Matches[2],$Matches[1])
            }
            $remoteDefault=Remote-Default
            $catalogRemote.Heads=$heads
            $catalogRemote.Available=$true
        }
        catch {
            if ($_.Exception -is [OperationCanceledException] -or $deleteRemote) { throw }
            $catalogRemote.Reason=$_.Exception.Message
            Write-Log 'LISTADO_GITHUB_NO_DISPONIBLE' $_.Exception.Message
            Write-Host 'No se pudo consultar GitHub. Se mostraran solo ramas locales, con el remoto marcado como no consultado.' -ForegroundColor Yellow
        }
    }
    else { $catalogRemote.Reason=('Consulta desactivada mediante {0} o la variable interna.' -f $optionNames.NoGitHubQuery) }
    $principal=Choose-Principal
    Check-BranchName $principal
    $catalogReviewPrefix='refs/git-delete-review/catalog-'+[guid]::NewGuid().ToString('N')+'/'
    Initialize-CatalogIntegration
    $catalog=@(Get-BranchCatalog)
    if ($catalog.Count -eq 0) { throw 'No hay ramas disponibles en el alcance consultado.' }
    Show-BranchCatalog $catalog
    if ([string]::IsNullOrWhiteSpace($name)) {
        while ($true) {
            $choice=Read-Host 'Numero de la rama a eliminar (Intro o Q para cancelar)'
            if ([string]::IsNullOrWhiteSpace($choice) -or $choice.Trim() -ieq 'q') { throw [OperationCanceledException]::new('Seleccion de rama cancelada.') }
            $number=0
            if (-not [int]::TryParse($choice.Trim(),[ref]$number) -or $number -lt 1 -or $number -gt $catalog.Count) {
                Write-Host 'Numero no valido. Elige uno de la tabla.' -ForegroundColor Yellow
                continue
            }
            $row=$catalog[$number-1]
            if ($row.Bloqueada) { Write-Host $row.Estado -ForegroundColor Yellow; continue }
            if ($scopeExplicit) {
                if (($mode -eq 'local' -and -not $row.EnLocal) -or ($mode -eq 'remota' -and -not $row.EnGitHub)) {
                    Write-Host ('La rama no existe en el alcance indicado por parametro. Elige otra rama o cambia {0}/{1}.' -f $optionNames.Local,$optionNames.RemoteOnly) -ForegroundColor Yellow
                    continue
                }
            }
            else {
                $selectedMode=Choose-DeleteScope $row
                if (-not $selectedMode) { continue }
                $mode=$selectedMode
            }
            $name=$row.Rama
            break
        }
    }
    else { $name=$name.Trim(); Write-Host ('Rama indicada por parametro: '+$name) }
    $deleteLocal=$mode -in @('local','ambas')
    $deleteRemote=$mode -in @('remota','ambas')
    Check-BranchName $name
    if ($name -in @('main','master') -or $name -ceq $active) { throw 'No se permite eliminar main, master ni la rama actualmente seleccionada.' }
    Assert-NotCheckedOut
    if ($remoteDefault -and $name -ceq $remoteDefault) { throw 'La rama es la predeterminada de GitHub. No se permite borrarla.' }
    if ((Invoke-Git @('rev-parse','--is-shallow-repository')).Trim() -eq 'true') { throw 'Completa el historial del clon antes de comprobar la integracion y borrar ramas.' }
    if ($deleteRemote) {
        if (-not $catalogRemote.Available) { throw 'No se puede borrar en GitHub sin consultar sus ramas.' }
        $remoteOriginal=Remote-Tip $name
    }
    if ($name -ceq $principal) { throw 'No se permite eliminar la rama principal.' }
    $localOriginal=Local-Tip $name
    $localPrincipal=Local-Tip $principal
    $doLocal=$deleteLocal -and [bool]$localOriginal
    $doRemote=$deleteRemote -and [bool]$remoteOriginal
    if (-not $doLocal -and -not $doRemote) { throw 'La rama no existe en el alcance seleccionado.' }
    $localMerged=$true
    $remoteMerged=$true
    $localPending=@()
    $remotePending=@()
    if ($doLocal) {
        if (-not $localPrincipal) { throw ('La principal local no existe. Actualizala o indica {0} nombre antes de borrar la rama local.' -f $optionNames.MainBranch) }
        $localMerged=Is-Ancestor $localOriginal $localPrincipal
        if (-not $localMerged) { $localPending=@(Get-CommitRangeRows -Tip $localOriginal -BaseCommit $localPrincipal) }
    }
    if ($doRemote) {
        $remotePrincipal=Remote-Tip $principal
        if (-not $remotePrincipal) { throw 'La principal no existe en el remoto seleccionado. No se puede verificar la integracion remota.' }
        Fetch-ReviewTip $name $remoteOriginal
        Fetch-ReviewTip $principal $remotePrincipal
        $remoteMerged=Is-Ancestor $remoteOriginal $remotePrincipal
        if (-not $remoteMerged) { $remotePending=@(Get-CommitRangeRows -Tip $remoteOriginal -BaseCommit $remotePrincipal) }
    }
    Phase 2 'Resumen antes de confirmar'
    Write-Host "Repositorio local: $root"
    Write-Host "Rama a eliminar: $name"
    Write-Host "Alcance: $mode; principal de referencia: $principal"
    if ($deleteRemote) { Write-Host "GitHub: https://github.com/$repoName; remoto: $remote" }
    $rows=@()
    if ($doLocal) {
        $message=(Invoke-Git @('show','-s','--format=%s',$localOriginal,'--')).Trim()
        $rows += [pscustomobject]@{ Origen='Local'; Commit=$localOriginal; Mensaje=$message; Integrada=$(if ($localMerged) { 'Si' } else { 'No' }) }
        Write-Log 'BORRADO_PREVIO' ("Local=$localOriginal; principal=$localPrincipal; mensaje=$message; integrada=$localMerged")
    }
    elseif ($deleteLocal) { Write-Host 'La rama local no existe; no se borra ninguna referencia local.' }
    if ($doRemote) {
        $message=(Invoke-Git @('show','-s','--format=%s',$remoteOriginal,'--')).Trim()
        $rows += [pscustomobject]@{ Origen='GitHub'; Commit=$remoteOriginal; Mensaje=$message; Integrada=$(if ($remoteMerged) { 'Si' } else { 'No' }) }
        Write-Log 'BORRADO_PREVIO' ("Remota=$remoteOriginal; principal=$remotePrincipal; mensaje=$message; integrada=$remoteMerged")
    }
    elseif ($deleteRemote) { Write-Host 'La rama remota no existe; no se envia ninguna orden de borrado a GitHub.' }
    $width=120
    try { $width=[Math]::Max(90,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    $columns=@(@{Expression='Origen';Width=7},@{Expression='Commit';Width=40},@{Expression='Mensaje';Width=($width-63)},@{Expression='Integrada';Width=10})
    Write-Host (($rows | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    if ($localPending.Count -gt 0) { Write-Host 'Commits locales ausentes de la principal:' -ForegroundColor Yellow; Show-CommitRows $localPending 'LOCAL_NO_INTEGRADO' }
    if ($remotePending.Count -gt 0) { Write-Host 'Commits de la rama remota ausentes de la principal de GitHub:' -ForegroundColor Yellow; Show-CommitRows $remotePending 'REMOTO_NO_INTEGRADO' }
    $unmerged=-not $localMerged -or -not $remoteMerged
    if ($unmerged -and -not $allowUnmerged) { throw ('La rama contiene commits no integrados en la principal. Integra primero la rama o usa explicitamente {0} para descartarla con confirmacion reforzada.' -f $optionNames.AllowUnmerged) }
    Write-Host 'Se guardara una referencia de recuperacion antes del borrado. Los archivos del directorio de trabajo se conservan.'
    if ($mode -eq 'ambas') { Write-Host 'El borrado se hace primero en GitHub y despues en local. Si falla un paso, el resumen indica que se ha eliminado.' }
    $expected=$name
    if ($unmerged) { $expected='ELIMINAR '+$name; Write-Host 'ATENCION: se borrara una rama con commits exclusivos. La copia de recuperacion quedara solo en este repositorio local.' -ForegroundColor Yellow }
    $answer=Read-Host ('Escribe exactamente "'+$expected+'" para confirmar (Intro cancela)')
    if ($answer -cne $expected) { throw [OperationCanceledException]::new('Borrado no confirmado.') }
    Assert-NoGitOperation
    Assert-NotCheckedOut
    if ($doLocal -and ((Local-Tip $name) -cne $localOriginal -or (Local-Tip $principal) -cne $localPrincipal)) { throw 'La rama local o la principal han cambiado durante la confirmacion. No se borra; repite la revision.' }
    if ($doRemote) {
        if ((Get-GitHubRepo $remote) -cne $repoName -or (Remote-Default) -ceq $name -or
            (Remote-Tip $name) -cne $remoteOriginal -or (Remote-Tip $principal) -cne $remotePrincipal) { throw 'El repositorio o las ramas de GitHub han cambiado. No se borra; repite la revision.' }
    }
    $backupRoot='refs/git-backup/'+(Get-Date -Format 'yyyyMMdd-HHmmss')+'-'+[guid]::NewGuid().ToString('N')
    if ($doLocal) {
        $localBackup=$backupRoot+'/rama-local'
        [void](Invoke-Git @('update-ref',$localBackup,$localOriginal,('0' * $localOriginal.Length)))
    }
    if ($doRemote) {
        $remoteBackup=$backupRoot+'/rama-remota'
        [void](Invoke-Git @('update-ref',$remoteBackup,$remoteOriginal,('0' * $remoteOriginal.Length)))
    }
    Write-Log 'RECUPERACION' ("Local=$localBackup; remota=$remoteBackup")
    Phase 3 'Borrado y verificacion'
    if ($doRemote) {
        $remoteAttempted=$true
        # La lease limita el borrado al SHA aprobado: si llegan commits nuevos, Git lo rechaza.
        [void](Invoke-Git (@($credentialArgs)+@('-c','push.followTags=false','push','--no-follow-tags','--recurse-submodules=no',
            "--force-with-lease=refs/heads/${name}:$remoteOriginal",'--delete','--',$httpsUrl,"refs/heads/$name")))
        if (Remote-Tip $name) { throw 'No se puede verificar el borrado remoto. La copia de recuperacion se conserva.' }
        $remoteDeleted=$true
    }
    if ($doLocal) {
        Assert-NotCheckedOut
        # Borrado condicionado al SHA confirmado para no eliminar avances concurrentes.
        [void](Invoke-Git @('update-ref','-d',"refs/heads/$name",$localOriginal))
        $localDeleted=$true
        if (Local-Tip $name) { $localDeleted=$false; throw 'La rama local ha reaparecido o no se puede verificar su borrado. Revisa antes de repetir.' }
        # Limpiar solo la seccion de configuracion de la rama eliminada, como hace git branch -d.
        $pattern='^branch\.'+[regex]::Escape($name)+'\.'
        $config=Run 'git' @('config','--local','--get-regexp',$pattern)
        if ($config.Code -eq 0) {
            $cleanup=Run 'git' @('config','--local','--remove-section',('branch.'+$name))
            if ($cleanup.Code -ne 0) { Write-Host 'La rama esta eliminada; no se pudo retirar su configuracion local opcional. Revisa el log.' -ForegroundColor Yellow }
        }
    }
    $outcome='Correcto: borrado verificado en el alcance solicitado'
    $exitCode=0
}
catch {
    if ($_.Exception -is [OperationCanceledException]) { $outcome='Cancelado por el usuario'; $exitCode=0 }
    else { $outcome='Error: '+$_.Exception.Message; Write-Host $outcome -ForegroundColor Red }
    Write-Log 'RESULTADO' $outcome
}
finally {
    if ($catalogReviewPrefix) {
        $catalogRefs=Run 'git' @('for-each-ref','--format=%(refname)',$catalogReviewPrefix)
        if ($catalogRefs.Code -eq 0) {
            foreach ($ref in ($catalogRefs.Text -split "`r?`n")) {
                if ($ref -and $ref.StartsWith($catalogReviewPrefix,[StringComparison]::Ordinal) -and -not $tempRefs.Contains($ref)) { [void]$tempRefs.Add($ref) }
            }
        }
    }
    foreach ($ref in $tempRefs) {
        $existing=Run 'git' @('show-ref','--verify','--hash',$ref)
        if ($existing.Code -eq 0) {
            $cleanup=Run 'git' @('update-ref','-d',$ref,$existing.Text.Trim())
            if ($cleanup.Code -ne 0) { Write-Host ('Referencia temporal conservada: '+$ref) -ForegroundColor Yellow }
        }
    }
    Phase 4 'Resultado'
    Write-Host $outcome
    if ($name) { Write-Host ('Rama: '+$name) }
    Write-Host ('Eliminada en local: '+$(if ($localDeleted) { 'Si' } else { 'No' }))
    Write-Host ('Eliminada en GitHub: '+$(if ($remoteDeleted) { 'Si' } else { 'No' }))
    if ($remoteAttempted -and -not $remoteDeleted) { Write-Host 'Borrado remoto no verificado: revisa GitHub antes de repetir. La rama local no se ha borrado en esta ejecucion.' -ForegroundColor Yellow }
    if ($localBackup) { Write-Host ('Recuperacion local: git branch "'+$name+'" '+$localBackup) }
    if ($remoteBackup) { Write-Host ('Copia local del commit remoto: '+$remoteBackup) }
    if ($backupRoot) { Write-Log 'RECUPERACION' $backupRoot }
    Write-Log 'BORRADO_FINAL' ('Local='+$(if ($localDeleted) { 'Si' } else { 'No' })+'; GitHub='+$(if ($remoteDeleted) { 'Si' } else { 'No' }))
    if ($logFile) { Write-Host ('Log: '+$logFile); Write-Log 'RESULTADO' $outcome }
}
exit $exitCode
