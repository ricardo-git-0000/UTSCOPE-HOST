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

:default_options
rem Opciones por defecto: publicar en GitHub y ocultar comandos/salida informativa.
set "RELEASE_PUBLICAR=1"
set "RELEASE_COMANDOS=0"
set "RELEASE_VERSION="
set "RELEASE_FILE=%~f0"
:parse
if "%~1"=="" goto :run
if /I "%~1"=="%OPT_HELP%" goto :help
if /I "%~1"=="%OPT_HELP_SHORT%" goto :help
if /I "%~1"=="%OPT_NO_PUSH%" goto :local
if /I "%~1"=="%OPT_PUSH%" goto :publish
if /I "%~1"=="%OPT_SHOW_COMMANDS%" goto :show
if /I "%~1"=="%OPT_HIDE_COMMANDS%" goto :hide
if defined RELEASE_VERSION goto :invalid
set "RELEASE_VERSION=%~1"
shift /1
goto :parse
:local
set "RELEASE_PUBLICAR=0"
shift /1
goto :parse
:publish
set "RELEASE_PUBLICAR=1"
shift /1
goto :parse
:show
set "RELEASE_COMANDOS=1"
shift /1
goto :parse
:hide
set "RELEASE_COMANDOS=0"
shift /1
goto :parse
:run
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -Command "$s=[IO.File]::ReadAllText($env:RELEASE_FILE); & ([scriptblock]::Create(($s -split '(?m)^# POWERSHELL\r?$',2)[1]))"
set "RELEASE_EXIT=%ERRORLEVEL%"
goto :finish
:invalid
echo ERROR: Parametros incorrectos.
set "RELEASE_EXIT=1"
goto :usage
:help
set "RELEASE_EXIT=0"
:usage
echo Uso: %~nx0 [v1.2.3] [%OPT_NO_PUSH% ^| %OPT_PUSH%] [%OPT_SHOW_COMMANDS% ^| %OPT_HIDE_COMMANDS%]
echo Sin parametros: detecta ultima release y permite elegir incremento principal/secundario/correccion.
echo Intro acepta la propuesta; puedes escribir otra version; Q cancela.
echo Principal: X+1.0.0; secundaria: X.Y+1.0; correccion: X.Y.Z+1.
echo El menu muestra el resultado de cada opcion antes de pedir confirmacion. M = version manual.
echo El resumen compara los ultimos commits local/remoto con ID completo, mensaje y coincidencia.
echo Antes de confirmar se listan commits desde la ultima release, con ID y mensaje.
echo En modo local se usa la etiqueta previa mas cercana de esta rama, sin consultar GitHub.
echo Sin releases usa etiquetas; sin versiones anteriores propone v0.1.0.
echo %OPT_NO_PUSH%: propone segun etiquetas locales y crea la etiqueta; sin gh ni GitHub.
echo %OPT_PUSH%: publica etiqueta y release. Es el valor por defecto.
echo %OPT_SHOW_COMMANDS%: muestra comandos y resultados; el log siempre los registra.
echo Versiones admitidas: 1.2.3, v1.2.3, v1.2.3-rc.1. No modifica archivos de version.
echo Antes de publicar: confirma los cambios versionados con el script de commits.
echo Si faltan commits por subir, muestra la lista y pide permiso para subir esta rama.
echo La subida y la release tienen confirmaciones separadas. Si cancelas la release, la subida se conserva.
echo Si faltan commits remotos, pide permiso para incorporarlos. Avance directo si es posible.
echo Si hay commits en ambos lados, pide permiso para fusionar historiales relacionados.
echo Conflictos: detiene subida/release y conserva la fusion para revision. No une historiales independientes.
echo Guarda cambios con stash --include-untracked antes de integrar. Nunca incluye ignorados con --all.
echo Recupera con stash apply --index y conserva una copia. Si hay conflictos, detiene la release.
echo Cambios recuperados sin confirmar: se muestran y no se incluyen en la release; pide aceptacion expresa.
echo Guarda referencias de recuperacion antes de integrar; no sobrescribe archivos locales sin seguimiento.
echo Archivos sin seguimiento: no bloquean la release y no se incluyen en ella.
echo Requisitos: Git para Windows y, para publicar, GitHub CLI.
echo Instalar GitHub CLI: winget install --id GitHub.cli --exact
echo Tras instalar, abre una consola nueva. Autenticacion mediante navegador.
echo Se publica desde la rama actual, sin fusionar ni cambiar de rama.
echo No compila ni adjunta ejecutables. GitHub ofrece los archivos del codigo fuente.
echo Ver ayuda: %~nx0 %OPT_HELP% ^| %OPT_HELP_SHORT%
echo Ejemplo en PowerShell: ^& ".\%~nx0" v1.2.3 %OPT_NO_PUSH%
echo Nombres de los parametros editables en el bloque :option_names de este BAT.
echo Logs: directorio Git / git-logs. No se registran codigos de autenticacion.
:finish
pause
endlocal & exit /b %RELEASE_EXIT%
# POWERSHELL
$ErrorActionPreference = 'Stop'
$optionNames = @{
    Help = $env:OPT_HELP
    HelpShort = $env:OPT_HELP_SHORT
    ShowCommands = $env:OPT_SHOW_COMMANDS
    HideCommands = $env:OPT_HIDE_COMMANDS
    Push = $env:OPT_PUSH
    NoPush = $env:OPT_NO_PUSH
}
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$publish = $env:RELEASE_PUBLICAR -ne '0'
$showCommands = $env:RELEASE_COMANDOS -eq '1'
$version = $env:RELEASE_VERSION
$exitCode = 1
$logFile = $null
$logBuffer = New-Object 'System.Collections.Generic.List[string]'
$root = $null
$branch = $null
$commit = $null
$repoName = $null
$releaseUrl = $null
$localTagReady = $false
$remoteTagReady = $false
$branchComparison = $null
$branchUpload = @{ Attempted=$false; Verified=$false; Count=0 }
$branchIntegration = @{ Attempted=$false; Completed=$false; Changed=$false; PendingMerge=$false; Tip=$null; Original=$null; BackupRef=$null; RemoteBackupRef=$null; Count=0; Mode=$null }
$outcome = 'Interrumpido o incompleto'
$publishedHistory = @{ Loaded=$false; Latest=$null }
$releaseStash = @{ Attempted=$false; Hash=$null; BackupRef=$null; Marker=$null; OriginalTip=$null; Restored=$false; RestoreAttempted=$false; RestoreFailed=$false; RestoredStatus=$null }
# Las consultas y la autenticacion apuntan a github.com solo en este proceso.
$env:GH_HOST = 'github.com'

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
function Phase {
    param([int]$Number, [string]$Title)
    Write-Host "`n[$Number/5] $Title" -ForegroundColor Cyan
    Write-Log 'FASE' "$Number/5 $Title"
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
function Get-TrackedWorkStatus {
    Invoke-Git @('--no-optional-locks','status','--porcelain=v1','--untracked-files=no','--ignore-submodules=untracked')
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
function Assert-Clean {
    param([switch]$Strict)
    Assert-NoGitOperation
    $status = Get-TrackedWorkStatus
    if (-not $status) { return }
    # Solo se permite continuar con el estado que acabamos de restaurar, mostrandolo antes de publicar.
    if (-not $Strict -and $releaseStash.Restored -and -not $releaseStash.RestoreFailed -and
        $status -ceq $releaseStash.RestoredStatus) { return }
    Write-Host "`nCambios pendientes en archivos versionados o preparados:" -ForegroundColor Yellow
    Write-Host $status
    throw 'Hay cambios locales sin confirmar. El guardado temporal solo se realiza al incorporar commits de GitHub. Confirma los cambios antes de crear la release, o repite para revisar el estado recuperado.'
}
function Save-ReleaseLocalWork {
    param([string]$ExpectedTip)
    Assert-NoGitOperation
    $work = Invoke-Git @('--no-optional-locks','status','--porcelain=v1','-z','--untracked-files=all','--ignore-submodules=untracked')
    if (-not $work) { return }
    $releaseStash.OriginalTip = $ExpectedTip
    $releaseStash.Marker = 'git-release-' + [guid]::NewGuid().ToString('N')
    $before = Run 'git' @('rev-parse','--quiet','--verify','refs/stash')
    if ($before.Code -notin @(0,1)) { throw 'No se puede consultar el stash previo. No se integra el remoto.' }
    $releaseStash.Attempted = $true
    Write-Host 'Guardando cambios preparados, sin preparar y archivos nuevos. Los ignorados se quedan en su sitio.'
    Write-Log 'STASH' ('Guardado temporal: ' + $releaseStash.Marker + '; sin --all; los ignorados no se guardan ni se borran.')
    $saved = Run 'git' @('stash','push','--include-untracked','--message',$releaseStash.Marker)
    $after = Run 'git' @('rev-parse','--quiet','--verify','refs/stash')
    if ($after.Code -eq 0 -and $after.Text.Trim() -cne $before.Text.Trim()) {
        $hash = $after.Text.Trim()
        $label = Run 'git' @('show','-s','--format=%s',$hash,'--')
        if ($label.Code -eq 0 -and $label.Text.Contains($releaseStash.Marker)) { $releaseStash.Hash = $hash }
    }
    if ($releaseStash.Hash) {
        $ref = 'refs/git-backup/' + [guid]::NewGuid().ToString('N') + '/cambios-locales'
        [void](Invoke-Git @('update-ref',$ref,$releaseStash.Hash,('0' * $releaseStash.Hash.Length)))
        $releaseStash.BackupRef = $ref
        Write-Log 'RECUPERACION_STASH' ('Stash=' + $releaseStash.Hash + '; referencia=' + $ref)
    }
    if ($saved.Code -ne 0 -or -not $releaseStash.Hash) {
        throw ('No se pudo completar o identificar el guardado temporal. No se incorporaran commits remotos. Revisa git status y git stash list. ' + $saved.Text)
    }
    # Un .gitignore nuevo puede quedar en el stash: no recorrer los ignorados que ahora parezcan nuevos.
    Assert-Clean -Strict
}
function Restore-ReleaseLocalWork {
    if (-not $releaseStash.Hash -or $releaseStash.Restored) { return }
    if ($releaseStash.RestoreAttempted) { throw 'Ya se intento restaurar el stash. Revisa git status y el log antes de volver a aplicarlo.' }
    Assert-NoGitOperation
    if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $branch) {
        throw 'La rama ha cambiado: no se restaura el stash en otra rama. La copia temporal se conserva.'
    }
    $actualTip = (Invoke-Git @('rev-parse','--verify','HEAD')).Trim()
    $expectedTip = $releaseStash.OriginalTip
    if ($branchIntegration.Completed) { $expectedTip = $branchIntegration.Tip }
    if ($actualTip -cne $expectedTip) { throw 'HEAD no coincide con el estado esperado para recuperar tus cambios. El stash se conserva para revision.' }
    Assert-Clean -Strict
    Write-Host 'Recuperando cambios locales y su preparacion en el indice...'
    $releaseStash.RestoreAttempted = $true
    $restored = Run 'git' @('stash','apply','--index',$releaseStash.Hash)
    if ($restored.Code -ne 0) {
        $releaseStash.RestoreFailed = $true
        throw ("No se pudieron recuperar todos los cambios. La restauracion puede ser parcial o tener conflictos. Se conserva el stash y se detiene la release. No vuelvas a aplicarlo sin revisar git status.`n" + $restored.Text)
    }
    $unmerged = Run 'git' @('ls-files','--unmerged')
    if ($unmerged.Code -ne 0 -or $unmerged.Text) {
        $releaseStash.RestoreFailed = $true
        throw 'No se puede verificar la ausencia de conflictos tras recuperar los cambios. Revisa git status; el stash se conserva.'
    }
    $releaseStash.RestoredStatus = Get-TrackedWorkStatus
    $releaseStash.Restored = $true
    Write-Host 'Cambios locales recuperados. Siguen sin confirmar y no forman parte del commit de la release.' -ForegroundColor Green
    Write-Host 'El stash se conserva como copia adicional: no vuelvas a aplicarlo.'
    Write-Log 'STASH' ('Recuperacion completada con --index; copia conservada: ' + $releaseStash.Hash)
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
function Remote-Refs {
    # URL HTTPS canonica: reutiliza gh para autenticar solo esta invocacion de Git.
    $text = Invoke-Git (@($credentialArgs) + @('ls-remote','--',$httpsUrl,"refs/heads/$branch","refs/tags/$version","refs/tags/$version^{}"))
    $refs = @{}
    foreach ($line in ($text -split "`r?`n")) {
        if (-not $line) { continue }
        if ($line -notmatch '^([0-9a-f]{40,64})\s+(.+)$') { throw 'Respuesta de referencias remotas no valida.' }
        $refs[$Matches[2]] = $Matches[1]
    }
    return $refs
}
function Remote-TagCommit {
    param([hashtable]$Refs)
    if ($Refs.ContainsKey("refs/tags/$version^{}")) { return $Refs["refs/tags/$version^{}"] }
    if ($Refs.ContainsKey("refs/tags/$version")) { return $Refs["refs/tags/$version"] }
    return $null
}
function Get-BranchCommitComparison {
    param([hashtable]$Refs, [string]$LocalCommit = $commit)
    $localMessage = Invoke-Git @('show','-s','--encoding=UTF-8','--format=%B',$LocalCommit,'--')
    $localMessage = $localMessage -replace '[\r\n]+$',''
    $remoteHash = $null
    $remoteMessage = '(GitHub no consultado: modo solo local)'
    if ($publish) {
        $remoteMessage = '(La rama no existe en el repositorio de destino)'
        if ($Refs -and $Refs.ContainsKey("refs/heads/$branch")) {
            $remoteHash = $Refs["refs/heads/$branch"]
            if ($remoteHash -notmatch '^[0-9a-f]{40,64}$') { throw 'Identificador del commit remoto no valido.' }
            # Consultar el objeto exacto observado por ls-remote, no una copia origin/rama desactualizada.
            $json = Invoke-Gh @('api',"repos/$repoName/git/commits/$remoteHash")
            $data = ConvertFrom-Json -InputObject $json
            if ($data.sha -cne $remoteHash -or $null -eq $data.message) {
                throw 'GitHub no ha devuelto el commit remoto esperado para la comparacion.'
            }
            $remoteMessage = [string]$data.message -replace '[\r\n]+$',''
        }
    }
    # Mantener saltos de linea de mensajes largos y retirar otros controles de terminal.
    $localMessage = $localMessage -replace '[\x00-\x08\x0B\x0C\x0E-\x1F\x7F]',' '
    $remoteMessage = $remoteMessage -replace '[\x00-\x08\x0B\x0C\x0E-\x1F\x7F]',' '
    [pscustomobject]@{
        LocalHash=$LocalCommit; LocalMessage=$localMessage; RemoteHash=$remoteHash; RemoteMessage=$remoteMessage
        Consulted=$publish; Same=($publish -and $remoteHash -and $remoteHash -ceq $LocalCommit)
    }
}
function Show-BranchCommitComparison {
    param($Comparison)
    Write-Host "`nUltimo commit local y remoto:" -ForegroundColor Cyan
    $remoteId = if (-not $Comparison.Consulted) { '(no consultado)' } elseif (-not $Comparison.RemoteHash) { '(rama inexistente)' } else { $Comparison.RemoteHash }
    $rows = @(
        [pscustomobject]@{ Origen='Local'; Identificador=$Comparison.LocalHash; Mensaje=$Comparison.LocalMessage }
        [pscustomobject]@{ Origen='Remoto'; Identificador=$remoteId; Mensaje=$Comparison.RemoteMessage }
    )
    $width = 120
    try { $width = [Math]::Max(80,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    $idWidth = [Math]::Min(64,[Math]::Max(40,$Comparison.LocalHash.Length))
    $columns = @(@{Expression='Origen'; Width=8}, @{Expression='Identificador'; Width=$idWidth},
        @{Expression='Mensaje'; Width=($width-$idWidth-14)})
    Write-Host (($rows | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    if (-not $Comparison.Consulted) { $result = 'Coincidencia: no comprobada (modo solo local).' }
    elseif (-not $Comparison.RemoteHash) { $result = 'Coinciden: No. La rama remota no existe.' }
    elseif ($Comparison.Same) { $result = 'Coinciden: Si. Ambos apuntan al mismo commit.' }
    else { $result = 'Coinciden: No. Los identificadores de los commits son distintos.' }
    if ($Comparison.Consulted -and -not $Comparison.Same) { Write-Host $result -ForegroundColor Yellow }
    else { Write-Host $result -ForegroundColor Cyan }
    foreach ($row in $rows) {
        Write-Log 'COMPARACION_RAMA' ($row.Origen + ' | ' + $row.Identificador + ' | ' + $row.Mensaje)
    }
    Write-Log 'COMPARACION_RAMA' $result
}
function Assert-RemoteBranch {
    param([hashtable]$Refs)
    if (-not $Refs.ContainsKey("refs/heads/$branch") -or $Refs["refs/heads/$branch"] -cne $commit) {
        Write-Host "`nResumen de la rama antes de publicar:" -ForegroundColor Cyan
        Write-Host "Rama: $branch; destino: https://github.com/$repoName"
        Show-BranchCommitComparison (Get-BranchCommitComparison -Refs $Refs)
        throw 'La rama de GitHub no coincide con el commit local. Sube o sincroniza antes esta misma rama con el script de commits, activando su opcion de subida. No se ha forzado ni fusionado ninguna rama.'
    }
}
function Get-LatestPublishedRelease {
    if ($publishedHistory.Loaded) { return $publishedHistory.Latest }
    # Revisar todas las paginas: la marca "Latest" no siempre coincide con la ultima publicacion.
    $latest = $null
    $pageNumber = 1
    do {
        $json = Invoke-Gh @('api',"repos/$repoName/releases?per_page=100&page=$pageNumber")
        $decoded = ConvertFrom-Json -InputObject $json
        $items = @($decoded)
        foreach ($item in $items) {
            if (-not $item -or $item.draft -or -not $item.published_at) { continue }
            if (-not $latest -or [DateTimeOffset]$item.published_at -gt [DateTimeOffset]$latest.published_at -or
                ([DateTimeOffset]$item.published_at -eq [DateTimeOffset]$latest.published_at -and $item.id -gt $latest.id)) {
                $latest = $item
            }
        }
        $pageNumber++
    } while ($items.Count -eq 100)
    $publishedHistory.Latest = $latest
    $publishedHistory.Loaded = $true
    return $latest
}
function Get-VersionParts {
    param([string]$Tag)
    if ($Tag -notmatch '^v?(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(-[0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*)?$') { return $null }
    [pscustomobject]@{
        Major = [System.Numerics.BigInteger]::Parse($Matches[1])
        Minor = [System.Numerics.BigInteger]::Parse($Matches[2])
        Patch = [System.Numerics.BigInteger]::Parse($Matches[3])
        Preliminary = [bool]$Matches[4]
    }
}
function Get-IncrementedVersion {
    param($Base, [int]$Level, $Occupied)
    $major = $Base.Major; $minor = $Base.Minor; $patch = $Base.Patch
    switch ($Level) {
        1 { $major += [System.Numerics.BigInteger]::One; $minor = [System.Numerics.BigInteger]::Zero; $patch = [System.Numerics.BigInteger]::Zero }
        2 { $minor += [System.Numerics.BigInteger]::One; $patch = [System.Numerics.BigInteger]::Zero }
        3 { $patch += [System.Numerics.BigInteger]::One }
        default { throw 'Nivel de incremento no valido.' }
    }
    $candidate = "v$major.$minor.$patch"
    # Saltar versiones ocupadas manteniendo el nivel elegido y los reinicios a cero.
    while ($Occupied.Contains($candidate) -or $Occupied.Contains($candidate.Substring(1))) {
        switch ($Level) {
            1 { $major += [System.Numerics.BigInteger]::One }
            2 { $minor += [System.Numerics.BigInteger]::One }
            3 { $patch += [System.Numerics.BigInteger]::One }
        }
        $candidate = "v$major.$minor.$patch"
    }
    return $candidate
}
function Select-VersionIncrement {
    param($Proposal)
    Write-Host ('Base de numeracion: ' + $Proposal.BaseLabel)
    Write-Host 'Elige que parte de la version incrementar:'
    $rows = foreach ($option in $Proposal.Options) {
        [pscustomobject]@{ Opcion=$option.Number; Incremento=$option.Label; Resultado=$option.Suggested }
    }
    Write-Host (($rows | Format-Table -AutoSize | Out-String).TrimEnd())
    Write-Host 'La principal reinicia secundaria/correccion a cero; la secundaria reinicia correccion.'
    Write-Host 'Se muestran las siguientes versiones libres; se saltan las etiquetas ya ocupadas.'
    if ($Proposal.Preliminary) {
        Write-Host 'La base es preliminar: el incremento quita el sufijo. Para publicar la estable con el mismo numero, elige M.'
    }
    Write-Host 'M = escribir una version manualmente. Q = cancelar.'
    while ($true) {
        $answer = Read-Host ('Incremento [' + $Proposal.DefaultChoice + '] (Intro para aceptar)')
        if ([string]::IsNullOrWhiteSpace($answer)) { $answer = [string]$Proposal.DefaultChoice }
        $answer = $answer.Trim()
        if ($answer -ieq 'q') { throw [OperationCanceledException]::new('Eleccion de incremento cancelada.') }
        if ($answer -ieq 'm') { return [pscustomobject]@{ Label='Manual'; Suggested=$null } }
        if ($answer -match '^[123]$') { return $Proposal.Options[([int]$answer - 1)] }
        Write-Host 'Seleccion no valida. Elige 1, 2, 3, M o Q.' -ForegroundColor Yellow
    }
}
function Get-VersionProposal {
    Add-Type -AssemblyName System.Numerics
    $occupied = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::Ordinal)
    $tags = Invoke-Git @('tag','--list')
    foreach ($tag in ($tags -split "`r?`n")) { if ($tag) { [void]$occupied.Add($tag) } }
    $latest = $null
    if ($publish) {
        $latest = Get-LatestPublishedRelease
        $remoteTags = Invoke-Git (@($credentialArgs) + @('ls-remote','--tags','--refs','--',$httpsUrl))
        foreach ($line in ($remoteTags -split "`r?`n")) {
            if (-not $line) { continue }
            if ($line -notmatch '^[0-9a-f]{40,64}\s+refs/tags/(.+)$') { throw 'No se pueden interpretar las etiquetas remotas.' }
            [void]$occupied.Add($Matches[1])
        }
    }
    $base = $null
    $baseTag = $null
    $source = 'Sin versiones anteriores; base v0.0.0 y propuesta inicial v0.1.0'
    if ($latest) {
        $source = 'Release de GitHub mas reciente por fecha de publicacion (incluye preliminares)'
        $base = Get-VersionParts $latest.tag_name
        $baseTag = $latest.tag_name
        if (-not $base) {
            return [pscustomobject]@{ Suggested=$null; Source=$source; LatestTag=$latest.tag_name; PublishedAt=$latest.published_at; Options=@(); Increment='Manual'; BaseLabel=$latest.tag_name; DefaultChoice=3; Preliminary=$false }
        }
    }
    else {
        # Si no hay releases, buscar la mayor version entre etiquetas locales/remotas.
        foreach ($tag in $occupied) {
            $parts = Get-VersionParts $tag
            if (-not $parts) { continue }
            $greater = -not $base
            if ($base) {
                foreach ($field in @('Major','Minor','Patch')) {
                    if ($parts.$field -gt $base.$field) { $greater = $true; break }
                    if ($parts.$field -lt $base.$field) { break }
                }
                if ($parts.Major -eq $base.Major -and $parts.Minor -eq $base.Minor -and $parts.Patch -eq $base.Patch -and
                    $base.Preliminary -and -not $parts.Preliminary) { $greater = $true }
            }
            if ($greater) { $base = $parts; $baseTag = $tag }
        }
        if ($base) {
            if ($publish) { $source = 'Sin releases publicadas; mayor version de las etiquetas locales y remotas' }
            else { $source = 'Modo local; mayor version de las etiquetas locales, sin consultar GitHub' }
        }
        elseif (-not $publish) { $source = 'Modo local sin etiquetas de version; base v0.0.0 (GitHub no consultado)' }
    }
    $defaultChoice = 3
    if (-not $base) {
        $base = [pscustomobject]@{
            Major=[System.Numerics.BigInteger]::Zero
            Minor=[System.Numerics.BigInteger]::Zero
            Patch=[System.Numerics.BigInteger]::Zero
            Preliminary=$false
        }
        $baseTag = 'v0.0.0 (sin versiones anteriores)'
        $defaultChoice = 2
    }
    $options = @(
        [pscustomobject]@{ Number=1; Label='Principal'; Suggested=(Get-IncrementedVersion $base 1 $occupied) }
        [pscustomobject]@{ Number=2; Label='Secundaria'; Suggested=(Get-IncrementedVersion $base 2 $occupied) }
        [pscustomobject]@{ Number=3; Label='Correccion'; Suggested=(Get-IncrementedVersion $base 3 $occupied) }
    )
    [pscustomobject]@{
        Suggested = $options[$defaultChoice-1].Suggested
        Options = $options
        DefaultChoice = $defaultChoice
        Increment = $options[$defaultChoice-1].Label
        BaseLabel = $baseTag
        Preliminary = $base.Preliminary
        Source = $source
        LatestTag = $(if ($latest) { $latest.tag_name } else { $null })
        PublishedAt = $(if ($latest) { $latest.published_at } else { $null })
    }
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
function Confirm-RemoteIntegration {
    param([string]$LocalTip, [string]$RemoteTip, [bool]$FastForward)
    if ($localTagReady -or $remoteTagReady) {
        throw 'La version elegida ya tiene una etiqueta para el commit actual. Elige otra version antes de incorporar cambios remotos: no se movera ninguna etiqueta existente.'
    }
    if (-not $FastForward) {
        $common = Run 'git' @('merge-base',$LocalTip,$RemoteTip)
        if ($common.Code -eq 1) { throw 'Los historiales no estan relacionados. Este BAT no los unira automaticamente; revisalos antes de crear la release.' }
        if ($common.Code -ne 0) { throw ('No se puede comprobar el historial comun: ' + $common.Text) }
        [void](Invoke-Git @('var','GIT_COMMITTER_IDENT'))
    }
    $incoming = @(Get-CommitRangeRows -Tip $RemoteTip -BaseCommit $LocalTip)
    Write-Host "`nCommits de GitHub que faltan en local: $($incoming.Count)" -ForegroundColor Cyan
    $width = 120
    try { $width = [Math]::Max(60,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    $columns = @(@{Expression='Id'; Label='Commit'; Width=16}, @{Expression='Mensaje'; Width=($width-20)})
    if ($incoming.Count -gt 0) {
        Write-Host (($incoming | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    }
    foreach ($entry in $incoming) { Write-Log 'COMMIT_REMOTO_PENDIENTE' ($entry.Hash + ' | ' + $entry.Mensaje) }
    if ($FastForward) {
        $mode = 'Avance directo (fast-forward), sin crear un commit de fusion'
        $question = 'Incorporar estos commits de GitHub a la rama local y continuar? [s/N]'
    }
    else {
        $mode = 'Fusion de historiales relacionados; se creara un commit de merge si no hay conflictos'
        $question = 'Fusionar los commits de GitHub con los locales y continuar? [s/N]'
        Write-Host 'Hay commits exclusivos en ambos lados. Se conservaran ambas lineas de historial.' -ForegroundColor Yellow
        $outgoing = @(Get-CommitRangeRows -Tip $LocalTip -BaseCommit $RemoteTip)
        Write-Host ('Commits exclusivamente locales: ' + $outgoing.Count)
        foreach ($entry in $outgoing) { Write-Log 'COMMIT_LOCAL_ANTES_FUSION' ($entry.Hash + ' | ' + $entry.Mensaje) }
    }
    Write-Host ('Operacion: ' + $mode)
    Write-Host "Rama: $branch; origen: https://github.com/$repoName"
    Write-Host 'Si cancelas despues la subida o la release, la incorporacion ya realizada se conservara en local.'
    Write-Log 'INTEGRACION_PREVIA' ("Modo=$mode; rama=$branch; local=$LocalTip; remoto=$RemoteTip; pendientes=$($incoming.Count)")
    Assert-NoGitOperation
    Assert-LocalPathsSafeForIntegration -RemoteTip $RemoteTip
    Write-Host 'Los cambios locales se guardaran con stash, incluidos los nuevos sin seguimiento y excluidos los ignorados.'
    Write-Host 'Despues se intentara recuperarlos con su estado preparado. Si hay conflictos, se conserva la copia y se detiene la release.'
    $answer = Read-Host $question
    if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Incorporacion remota no confirmada; release cancelada.') }
    if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $branch -or
        (Invoke-Git @('rev-parse','--verify','HEAD')).Trim() -cne $LocalTip) { throw 'La rama o HEAD ha cambiado durante la confirmacion. Repite el BAT.' }
    if ((Get-GitHubRepo $remote) -cne $repoName) { throw 'Ha cambiado el repositorio de destino. Repite el BAT.' }
    $fresh = Remote-Refs
    if (-not $fresh.ContainsKey("refs/heads/$branch") -or $fresh["refs/heads/$branch"] -cne $RemoteTip) {
        throw 'La rama de GitHub ha cambiado durante la confirmacion. No se integra; vuelve a revisar el estado.'
    }
    Assert-NoGitOperation
    Assert-LocalPathsSafeForIntegration -RemoteTip $RemoteTip
    try {
        Save-ReleaseLocalWork -ExpectedTip $LocalTip
        Assert-Clean -Strict
        Assert-LocalPathsSafeForIntegration -RemoteTip $RemoteTip
        # Referencias persistentes para conservar los dos commits antes de modificar la rama.
        $backupRoot = 'refs/git-backup/' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N')
        $backupRef = $backupRoot + '/antes-integracion'
        [void](Invoke-Git @('update-ref',$backupRef,$LocalTip,('0' * $LocalTip.Length)))
        $branchIntegration.BackupRef = $backupRef
        $remoteBackupRef = $backupRoot + '/remoto'
        [void](Invoke-Git @('update-ref',$remoteBackupRef,$RemoteTip,('0' * $RemoteTip.Length)))
        $branchIntegration.RemoteBackupRef = $remoteBackupRef
        $branchIntegration.Original = $LocalTip
        $branchIntegration.Mode = $mode
        $branchIntegration.Count = $incoming.Count
        Write-Log 'RECUPERACION' ("Anterior=$backupRef ($LocalTip); remoto=$remoteBackupRef ($RemoteTip)")
        $mergeArgs = @('-c','merge.autostash=false','merge','--no-autostash','--no-overwrite-ignore')
        if ($FastForward) { $mergeArgs += '--ff-only' }
        else { $mergeArgs += @('--no-ff','--no-edit','-m',"Merge GitHub branch $branch before release $version") }
        $mergeArgs += $RemoteTip
        $branchIntegration.Attempted = $true
        $merged = Run 'git' $mergeArgs
        $actual = Run 'git' @('rev-parse','--verify','HEAD')
        if ($actual.Code -eq 0) {
            $branchIntegration.Tip = $actual.Text.Trim()
            $branchIntegration.Changed = $branchIntegration.Tip -cne $LocalTip
        }
        if ($merged.Code -ne 0) {
            $pending = Run 'git' @('rev-parse','--quiet','--verify','MERGE_HEAD')
            $branchIntegration.PendingMerge = $pending.Code -eq 0
            if ($branchIntegration.PendingMerge) {
                throw ("La fusion queda pendiente. No se subira ni se publicara la release. Revisa git status; resuelve y confirma los conflictos o cancela con git merge --abort.`n" + $merged.Text)
            }
            throw ("No se ha podido incorporar el remoto. No se continuara con la release; revisa git status y el log.`n" + $merged.Text)
        }
        if ($actual.Code -ne 0) { throw 'No se puede verificar HEAD despues de incorporar el remoto.' }
        $after = $branchIntegration.Tip
        $localAncestor = Run 'git' @('merge-base','--is-ancestor',$LocalTip,$after)
        $remoteAncestor = Run 'git' @('merge-base','--is-ancestor',$RemoteTip,$after)
        if ($localAncestor.Code -ne 0 -or $remoteAncestor.Code -ne 0) { throw 'La integracion no contiene los dos historiales esperados. Revisa la rama antes de continuar.' }
        $branchIntegration.Completed = $true
        Assert-Clean -Strict
        Restore-ReleaseLocalWork
        Write-Host ('Incorporacion verificada. Nuevo commit local: ' + $after) -ForegroundColor Green
        Write-Host ('Referencia de recuperacion: ' + $backupRef)
        Write-Log 'INTEGRACION_PREVIA' ('Incorporacion verificada: ' + $after)
        return $after
    }
    finally {
        if ($releaseStash.Hash -and -not $releaseStash.Restored -and -not $releaseStash.RestoreAttempted) {
            try { Restore-ReleaseLocalWork }
            catch {
                Write-Host ('AVISO: Los cambios permanecen en el stash: ' + $releaseStash.Hash + '. ' + $_.Exception.Message) -ForegroundColor Yellow
                Write-Log 'RECUPERACION_STASH' $_.Exception.Message
            }
        }
    }
}
function Confirm-BranchSyncIfNeeded {
    param([hashtable]$Refs)
    if (-not $publish) { throw 'Modo solo local: no se permite subir ramas.' }
    $localTip = $commit
    $branchRef = "refs/heads/$branch"
    $remoteTip = $null
    if ($Refs.ContainsKey($branchRef)) { $remoteTip = $Refs[$branchRef] }
    if ($remoteTip -ceq $localTip) { return $Refs }
    Write-Host "`nSincronizacion previa a la release:" -ForegroundColor Cyan
    Write-Host "Rama: $branch; repositorio: https://github.com/$repoName"
    Show-BranchCommitComparison (Get-BranchCommitComparison -Refs $Refs -LocalCommit $localTip)
    if ((Invoke-Git @('rev-parse','--is-shallow-repository')).Trim() -eq 'true') {
        throw 'El historial es superficial. Completalo antes de calcular y subir los commits pendientes (git fetch --unshallow).'
    }
    $temporaryRef = $null
    try {
        if ($remoteTip) {
            # Obtener el historial remoto real sin cambiar ramas, etiquetas ni FETCH_HEAD.
            $temporaryRef = 'refs/git-release-review/' + [guid]::NewGuid().ToString('N')
            [void](Invoke-Git (@($credentialArgs) + @('fetch','--no-tags','--no-write-fetch-head',
                '--no-recurse-submodules','--',$httpsUrl,"${branchRef}:$temporaryRef")))
            $observed = (Invoke-Git @('rev-parse','--verify',"${temporaryRef}^{commit}")).Trim()
            if ($observed -cne $remoteTip) { throw 'La rama de GitHub ha cambiado durante la consulta. Repite el BAT para revisar el estado actualizado.' }
            $forward = Run 'git' @('merge-base','--is-ancestor',$remoteTip,$localTip)
            if ($forward.Code -gt 1) { throw ('No se puede comparar el historial remoto: ' + $forward.Text) }
            if ($forward.Code -ne 0) {
                $behind = Run 'git' @('merge-base','--is-ancestor',$localTip,$remoteTip)
                if ($behind.Code -gt 1) { throw ('No se puede comparar el historial local: ' + $behind.Text) }
                $localTip = Confirm-RemoteIntegration -LocalTip $localTip -RemoteTip $remoteTip -FastForward ($behind.Code -eq 0)
                $currentRefs = Remote-Refs
                if (-not $currentRefs.ContainsKey($branchRef) -or $currentRefs[$branchRef] -cne $remoteTip) {
                    throw 'El remoto ha cambiado despues de incorporarlo. La integracion se conserva en local; repite el BAT para revisar el nuevo estado.'
                }
                if ($localTip -ceq $remoteTip) { return $currentRefs }
            }
        }
        $pending = @(Get-CommitRangeRows -Tip $localTip -BaseCommit $remoteTip)
        if ($pending.Count -eq 0) { throw 'No se puede identificar ningun commit pendiente. Repite la comprobacion antes de publicar.' }
        Write-Host ('Commits locales pendientes de subir: ' + $pending.Count)
        if (-not $remoteTip) { Write-Host 'La rama remota no existe. Se creara con el historial confirmado de esta rama.' }
        $width = 120
        try { $width = [Math]::Max(60,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
        $columns = @(@{Expression='Id'; Label='Commit'; Width=16}, @{Expression='Mensaje'; Width=($width-20)})
        Write-Host (($pending | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
        foreach ($entry in $pending) { Write-Log 'COMMIT_PENDIENTE_SUBIDA' ($entry.Hash + ' | ' + $entry.Mensaje) }
        Write-Log 'SUBIDA_PREVIA' ("Rama=$branch; destino=$repoName; remoto=$remoteTip; local=$localTip; pendientes=$($pending.Count)")
        Write-Host "Se subiran estos commits a $branch. La release se confirmara despues por separado."
        if ($releaseStash.Restored -and $releaseStash.RestoredStatus) {
            Write-Host 'Los cambios locales recuperados siguen sin confirmar: no se incluyen en esta subida.' -ForegroundColor Yellow
        }
        Write-Host 'Si cancelas la release posteriormente, los commits subidos permaneceran en GitHub.'
        $answer = Read-Host 'Subir estos commits a GitHub y continuar? [s/N]'
        if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Subida previa no confirmada; release cancelada.') }
        # La autorizacion solo cubre la rama, destino y commit que acabamos de mostrar.
        if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $branch -or
            (Invoke-Git @('rev-parse','--verify','HEAD')).Trim() -cne $localTip) { throw 'La rama o HEAD ha cambiado. Ejecuta de nuevo el BAT antes de subir.' }
        Assert-Clean
        if ((Get-GitHubRepo $remote) -cne $repoName) { throw 'Ha cambiado el repositorio de destino. Ejecuta de nuevo el BAT.' }
        $current = Remote-Refs
        $currentTip = $null
        if ($current.ContainsKey($branchRef)) { $currentTip = $current[$branchRef] }
        if ($currentTip -cne $remoteTip) { throw 'La rama remota ha cambiado mientras confirmabas. No se realiza la subida; vuelve a revisar el estado.' }
        $branchUpload.Attempted = $true
        $branchUpload.Count = $pending.Count
        # SHA fijo y referencia completa: solo esta rama, sin otras etiquetas ni submodulos.
        [void](Invoke-Git (@($credentialArgs) + @('-c','push.followTags=false','push','--no-follow-tags',
            '--recurse-submodules=no','--',$httpsUrl,"${localTip}:$branchRef")))
        $verified = Remote-Refs
        if (-not $verified.ContainsKey($branchRef) -or $verified[$branchRef] -cne $localTip) {
            throw 'No se ha podido verificar que la rama de GitHub coincida despues de la subida. La release no continuara; revisa GitHub.'
        }
        $branchUpload.Verified = $true
        Write-Host 'Subida de la rama verificada. Se continua con la preparacion de la release.' -ForegroundColor Green
        Write-Log 'SUBIDA_PREVIA' 'Subida de la rama verificada.'
        return $verified
    }
    finally {
        if ($temporaryRef) {
            $temporary = Run 'git' @('show-ref','--verify','--hash',$temporaryRef)
            if ($temporary.Code -eq 0) {
                $cleanup = Run 'git' @('update-ref','-d',$temporaryRef,$temporary.Text.Trim())
                if ($cleanup.Code -ne 0) {
                    Write-Host ('AVISO: Referencia temporal conservada: ' + $temporaryRef) -ForegroundColor Yellow
                    Write-Log 'AVISO' ('Referencia temporal conservada: ' + $temporaryRef)
                }
            }
        }
    }
}
function Get-ReleaseCommitReview {
    # Comparar conjuntos de commits: incluidos en el nuevo commit y ausentes de la referencia.
    if ((Invoke-Git @('rev-parse','--is-shallow-repository')).Trim() -eq 'true') {
        throw 'El clon tiene historial superficial. Completa su historial antes de revisar los commits de la release (git fetch --unshallow).'
    }
    $baseCommit = $null
    $baseLabel = $null
    $reviewRef = $null
    try {
        if ($publish) {
            # Tambien consultar si se indico una version por parametro, sin propuesta automatica.
            $latest = Get-LatestPublishedRelease
            if ($latest) {
                $baseLabel = $latest.tag_name
                [void](Invoke-Git @('check-ref-format',"refs/tags/$baseLabel"))
                # Ref temporal exclusiva: nunca actualizar etiquetas/ramas existentes ni FETCH_HEAD.
                $reviewRef = 'refs/git-release-review/' + [guid]::NewGuid().ToString('N')
                [void](Invoke-Git (@($credentialArgs) + @('fetch','--no-tags','--no-write-fetch-head',
                    '--no-recurse-submodules','--',$httpsUrl,"refs/tags/${baseLabel}:$reviewRef")))
                $baseCommit = (Invoke-Git @('rev-parse','--verify',"${reviewRef}^{commit}")).Trim()
            }
        }
        else {
            # En modo local no se puede afirmar que una etiqueta se haya publicado en GitHub.
            $possibleTags = Invoke-Git @('for-each-ref',"--merged=$commit",'--format=%(refname:strip=2)','refs/tags')
            $priorTags = @($possibleTags -split "`r?`n" | Where-Object {
                $_ -and $_ -cne $version -and $_ -cne $version.Substring(1)
            })
            if ($priorTags.Count -gt 0) {
                $baseLabel = (Invoke-Git @('describe','--tags','--abbrev=0',"--exclude=$version",
                    ('--exclude=' + $version.Substring(1)),$commit)).Trim()
                $baseCommit = (Invoke-Git @('rev-parse','--verify',"refs/tags/${baseLabel}^{commit}")).Trim()
            }
        }
        $ancestor = $true
        if ($baseCommit) {
            $ancestry = Run 'git' @('merge-base','--is-ancestor',$baseCommit,$commit)
            if ($ancestry.Code -gt 1) { throw ('No se puede comparar la ascendencia de la release: ' + $ancestry.Text) }
            $ancestor = $ancestry.Code -eq 0
        }
        $entries = @(Get-CommitRangeRows -Tip $commit -BaseCommit $baseCommit)
        return [pscustomobject]@{
            BaseLabel=$baseLabel; BaseCommit=$baseCommit; Tip=$commit; IsAncestor=$ancestor; Entries=$entries
        }
    }
    finally {
        if ($reviewRef) {
            # Eliminar solo nuestra referencia temporal. Los objetos descargados quedan en Git.
            $temporary = Run 'git' @('show-ref','--verify','--hash',$reviewRef)
            if ($temporary.Code -eq 0) {
                $cleanup = Run 'git' @('update-ref','-d',$reviewRef,$temporary.Text.Trim())
                if ($cleanup.Code -ne 0) {
                    Write-Host ('AVISO: No se pudo retirar la referencia temporal ' + $reviewRef) -ForegroundColor Yellow
                    Write-Log 'AVISO' ('Referencia temporal conservada: ' + $reviewRef)
                }
            }
        }
    }
}
function Show-ReleaseCommitReview {
    param($Review)
    Write-Host "`nCommits incluidos en la release:" -ForegroundColor Cyan
    if ($publish) {
        if ($Review.BaseCommit) { $basis = 'Ultima release publicada: ' + $Review.BaseLabel + ' (' + $Review.BaseCommit + ')' }
        else { $basis = 'Primera release publicada: se incluye todo el historial alcanzable desde el commit elegido.' }
    }
    else {
        if ($Review.BaseCommit) { $basis = 'Referencia local: ' + $Review.BaseLabel + ' (' + $Review.BaseCommit + '); GitHub no consultado.' }
        else { $basis = 'Sin etiquetas locales previas en esta rama: se muestra todo su historial. GitHub no consultado.' }
    }
    Write-Host $basis
    Write-Log 'COMMITS_RELEASE' $basis
    Write-Log 'COMMITS_RELEASE' ('Commit de destino: ' + $Review.Tip)
    if (-not $Review.IsAncestor) {
        $warning = 'La referencia no es antecesora de esta rama. La lista muestra los commits alcanzables desde la nueva version que no pertenecen al historial de la referencia.'
        Write-Host $warning -ForegroundColor Yellow
        Write-Log 'AVISO' $warning
    }
    Write-Host ('Numero de commits: ' + $Review.Entries.Count)
    Write-Log 'COMMITS_RELEASE' ('Numero de commits: ' + $Review.Entries.Count)
    if ($Review.Entries.Count -eq 0) {
        Write-Host 'No hay commits adicionales respecto a la referencia.'
        return
    }
    Write-Host 'Orden: del mas antiguo al mas reciente. Identificadores abreviados; completos en el log.'
    $width = 120
    try { $width = [Math]::Max(60,[Math]::Min(180,$Host.UI.RawUI.WindowSize.Width)) } catch {}
    $columns = @(@{Expression='Id'; Label='Commit'; Width=16}, @{Expression='Mensaje'; Width=($width-20)})
    Write-Host (($Review.Entries | Format-Table -Property $columns -Wrap | Out-String -Width $width).TrimEnd())
    foreach ($entry in $Review.Entries) {
        Write-Log 'COMMIT_RELEASE' ($entry.Hash + ' | ' + $entry.Mensaje)
    }
}
function Get-ExistingRelease {
    $result = Run 'gh' @('api',"repos/$repoName/releases/tags/$version")
    if ($result.Code -eq 0) { return ($result.Text | ConvertFrom-Json) }
    if ($result.Text -match '\(HTTP 404\)') { return $null }
    throw ('No se puede comprobar si la release existe: ' + $result.Text)
}
try {
    Phase 1 'Repositorio y requisitos'
    if (-not (Get-Command git -ErrorAction SilentlyContinue)) { throw 'No se encuentra Git para Windows en el PATH.' }
    Set-Location -LiteralPath ([IO.Path]::GetDirectoryName($env:RELEASE_FILE))
    if ((Invoke-Git @('rev-parse','--is-inside-work-tree')).Trim() -ne 'true') { throw 'Guarda el BAT dentro del repositorio Git.' }
    $root = (Invoke-Git @('rev-parse','--show-toplevel')).Trim()
    Set-Location -LiteralPath $root
    $gitDir = (Invoke-Git @('rev-parse','--absolute-git-dir')).Trim()
    $logDir = Join-Path $gitDir 'git-logs'
    [void][IO.Directory]::CreateDirectory($logDir)
    $logFile = Join-Path $logDir ('release_' + (Get-Date -Format 'yyyyMMdd_HHmmss_fff') + '_' + [guid]::NewGuid().ToString('N') + '.log')
    [IO.File]::WriteAllText($logFile, ($logBuffer -join ''), (New-Object Text.UTF8Encoding($false)))
    $logBuffer.Clear()
    Write-Log 'INICIO' ('Repositorio local: ' + $root)
    $branchResult = Run 'git' @('symbolic-ref','--quiet','--short','HEAD')
    if ($branchResult.Code -ne 0) { throw 'No hay una rama actual (HEAD separado). Cambia primero a la rama que quieres publicar.' }
    $branch = $branchResult.Text.Trim()
    $commit = (Invoke-Git @('rev-parse','--verify','HEAD^{commit}')).Trim()
    $subject = (Invoke-Git @('show','-s','--format=%s',$commit,'--')).Trim()
    Assert-NoGitOperation
    if (-not $publish) { Assert-Clean }
    Phase 2 'Destino, autenticacion y version'
    if ($publish) {
        $remote = Select-Remote $branch
        $repoName = Get-GitHubRepo $remote
        $httpsUrl = "https://github.com/$repoName.git"
        Write-Host "Remoto: $remote; repositorio: https://github.com/$repoName"
        if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
            throw 'Falta GitHub CLI. Instala con: winget install --id GitHub.cli --exact ; despues abre una consola nueva y repite. No se ha creado ninguna etiqueta nueva.'
        }
        $auth = Run 'gh' @('auth','status','--hostname','github.com') -Private
        if ($auth.Code -ne 0) {
            Write-Host 'Se requiere iniciar sesion en GitHub. Completa el acceso en el navegador.' -ForegroundColor Yellow
            Write-Log 'AUTH' 'Inicio de sesion web; la salida privada no se guarda en el log.'
            $ErrorActionPreference = 'Continue'
            & gh auth login --hostname github.com --web --git-protocol https
            $loginCode = $LASTEXITCODE
            $ErrorActionPreference = 'Stop'
            if ($loginCode -ne 0) { throw 'No se ha completado el inicio de sesion en GitHub.' }
            $auth = Run 'gh' @('auth','status','--hostname','github.com') -Private
            if ($auth.Code -ne 0) { throw 'La autenticacion de GitHub sigue sin ser valida.' }
        }
        $permission = (Invoke-Gh @('api',"repos/$repoName",'--jq','.permissions.push')).Trim()
        if ($permission -ne 'true') { throw 'La cuenta autenticada no tiene permiso de escritura en este repositorio.' }
        $credentialArgs = @('-c','credential.helper=','-c','credential.helper=!gh auth git-credential')
    }
    else { Write-Host 'Modo solo local: no se consulta GitHub.' }

    $proposal = $null
    if ([string]::IsNullOrWhiteSpace($version)) {
        $proposal = Get-VersionProposal
        Write-Host ("`nReferencia para la version: " + $proposal.Source)
        if ($proposal.LatestTag) { Write-Host ('Ultima release publicada: ' + $proposal.LatestTag + ' (' + $proposal.PublishedAt + ')') }
        if ($proposal.Options.Count -gt 0) {
            $selection = Select-VersionIncrement $proposal
            $proposal.Suggested = $selection.Suggested
            $proposal.Increment = $selection.Label
        }
        if ($proposal.Suggested) {
            Write-Host ('Version propuesta: ' + $proposal.Suggested) -ForegroundColor Green
            Write-Host 'Puedes aceptar con Intro o escribir otra version (por ejemplo, v2.0.0).'
        }
        elseif ($proposal.Options.Count -eq 0) { Write-Host 'La etiqueta de referencia no tiene formato vX.Y.Z. Escribe la version que deseas.' -ForegroundColor Yellow }
        else { Write-Host 'Escribe la version que deseas publicar (ejemplo: v1.2.3).' }
        while ([string]::IsNullOrWhiteSpace($version)) {
            $inputVersion = Read-Host ('Version' + $(if ($proposal.Suggested) { ' [' + $proposal.Suggested + ']' } else { '' }) + ' (Q para cancelar)')
            if ($inputVersion -and $inputVersion.Trim() -ieq 'q') { throw [OperationCanceledException]::new('Seleccion de version cancelada.') }
            if ([string]::IsNullOrWhiteSpace($inputVersion)) { $inputVersion = $proposal.Suggested }
            if ([string]::IsNullOrWhiteSpace($inputVersion)) { Write-Host 'Debes indicar una version.'; continue }
            if ($inputVersion.Trim() -notmatch '^v?(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(-[0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*)?$') {
                Write-Host 'Version no valida. Usa v1.2.3 o v1.2.3-rc.1.' -ForegroundColor Yellow
                continue
            }
            $version = $inputVersion.Trim()
        }
        Write-Log 'PROPUESTA' ('Referencia=' + $proposal.Source + '; incremento=' + $proposal.Increment + '; sugerida=' + $proposal.Suggested + '; elegida=' + $version)
    }
    $version = $version.Trim()
    if ($version -notmatch '^v?(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(-[0-9A-Za-z-]+(?:\.[0-9A-Za-z-]+)*)?$') {
        throw 'Version no valida. Usa v1.2.3 o v1.2.3-rc.1 (sin espacios).'
    }
    if (-not $version.StartsWith('v')) { $version = 'v' + $version }
    [void](Invoke-Git @('check-ref-format',"refs/tags/$version"))
    $localTag = Run 'git' @('show-ref','--verify','--quiet',"refs/tags/$version")
    if ($localTag.Code -gt 1) { throw 'No se puede consultar la etiqueta local.' }
    if ($localTag.Code -eq 0) {
        $tagCommit = (Invoke-Git @('rev-parse','--verify',"refs/tags/$version^{commit}")).Trim()
        if ($tagCommit -cne $commit) { throw 'Esta etiqueta local ya existe para otro commit. Elige otra version; nunca se sobrescribe una etiqueta.' }
        $localTagReady = $true
    }
    else { [void](Invoke-Git @('var','GIT_COMMITTER_IDENT')) }

    if ($publish) {
        $refs = Remote-Refs
        # Resolver conflictos conocidos de la version antes de ofrecer la subida de la rama.
        $remoteCommit = Remote-TagCommit $refs
        if ($remoteCommit -and $remoteCommit -cne $commit) { throw 'La etiqueta remota ya existe para otro commit. Elige otra version.' }
        $remoteTagReady = [bool]$remoteCommit
        $existing = Get-ExistingRelease
        if ($existing -and -not $remoteTagReady) { throw 'Existe una release sin la etiqueta esperada. Revisa GitHub antes de continuar.' }
        $refs = Confirm-BranchSyncIfNeeded -Refs $refs
        if ($branchIntegration.Completed) {
            $commit = $branchIntegration.Tip
            $subject = (Invoke-Git @('show','-s','--format=%s',$commit,'--')).Trim()
            # Nunca reutilizar una etiqueta ligada al commit anterior a la integracion.
            $tagAfter = Run 'git' @('show-ref','--verify','--quiet',"refs/tags/$version")
            if ($tagAfter.Code -gt 1) { throw 'No se puede volver a comprobar la etiqueta local.' }
            $localTagReady = $tagAfter.Code -eq 0
            if ($localTagReady -and (Invoke-Git @('rev-parse',"refs/tags/$version^{commit}")).Trim() -cne $commit) {
                throw 'La version elegida ha quedado vinculada a otro commit. Elige otra version; la integracion local se conserva.'
            }
        }
        Assert-RemoteBranch $refs
        $branchComparison = Get-BranchCommitComparison -Refs $refs
        $remoteCommit = Remote-TagCommit $refs
        if ($remoteCommit -and $remoteCommit -cne $commit) { throw 'La etiqueta remota ha cambiado y apunta a otro commit. Las sincronizaciones ya realizadas se conservan.' }
        $remoteTagReady = [bool]$remoteCommit
    }

    if (-not $publish) { $branchComparison = Get-BranchCommitComparison }
    Assert-Clean
    $commitReview = Get-ReleaseCommitReview

    Phase 3 'Resumen antes de confirmar'
    Write-Host "Repositorio local: $root"
    Write-Host "Rama actual: $branch"
    Show-BranchCommitComparison $branchComparison
    Write-Host 'La release contiene el commit confirmado. Los archivos sin seguimiento quedan fuera; no se anaden.'
    if ($releaseStash.Restored) {
        Write-Host 'Stash: cambios locales recuperados; la copia de seguridad se conserva.'
        if ($releaseStash.RestoredStatus) {
            Write-Host 'Cambios locales recuperados SIN incluir en la release:' -ForegroundColor Yellow
            Write-Host $releaseStash.RestoredStatus
        }
    }
    if ($proposal) {
        Write-Host ('Base de numeracion: ' + $proposal.BaseLabel)
        Write-Host ('Calculo de propuesta: ' + $proposal.Increment)
        if ($proposal.LatestTag) { Write-Host ('Ultima release publicada: ' + $proposal.LatestTag) }
        if ($proposal.Suggested) { Write-Host ('Version propuesta: ' + $proposal.Suggested) }
    }
    Write-Host "Version elegida: $version" -ForegroundColor Green
    if ($proposal -and $proposal.Suggested -and $version -cne $proposal.Suggested) {
        Write-Host 'La propuesta se ha cambiado manualmente por la version elegida.'
    }
    Write-Host ('Etiqueta local existente: ' + $(if ($localTagReady) { 'Si; se reutilizara' } else { 'No; se creara anotada' }))
    if ($publish) {
        Write-Host "Destino: https://github.com/$repoName"
        Write-Host ('Release existente: ' + $(if ($existing) { 'Si; se comprobara sin modificarla' } else { 'No; se publicara con notas automaticas' }))
        if ($version -match '-') { Write-Host 'Tipo: prerelease (version preliminar).' }
        else { Write-Host 'Tipo: release estable.' }
        if ($branchIntegration.Completed) { Write-Host ('Incorporacion previa del remoto: verificada. Commits incorporados: ' + $branchIntegration.Count) }
        if ($branchUpload.Verified) { Write-Host ('Subida previa de la rama: realizada y verificada; commits subidos: ' + $branchUpload.Count) }
        Write-Host 'La publicacion siguiente sube solo la etiqueta. No se crean commits, no se cambian ramas ni se adjuntan binarios.'
    }
    else { Write-Host 'Se creara o verificara solamente la etiqueta local.' }
    Write-Log 'RESUMEN' ("Rama=$branch; commit=$commit; version=$version; publicar=$(if ($publish) { 'Si' } else { 'No' }); destino=$repoName")
    Show-ReleaseCommitReview $commitReview
    if ($releaseStash.Restored -and $releaseStash.RestoredStatus) {
        $answer = Read-Host 'Publicar la release del commit indicado SIN incluir los cambios locales recuperados? [s/N]'
    }
    else { $answer = Read-Host 'Continuar? [s/N]' }
    if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Operacion no confirmada.') }
    # Revisar otra vez tras la espera; nunca etiquetar un HEAD distinto al confirmado.
    if ((Invoke-Git @('symbolic-ref','--quiet','--short','HEAD')).Trim() -cne $branch -or
        (Invoke-Git @('rev-parse','--verify','HEAD')).Trim() -cne $commit) { throw 'La rama o HEAD ha cambiado. Ejecuta de nuevo el BAT.' }
    Assert-Clean
    if ($publish) {
        if ((Get-GitHubRepo $remote) -cne $repoName) { throw 'Ha cambiado el repositorio de destino. Ejecuta de nuevo el BAT.' }
        $refs = Remote-Refs
        Assert-RemoteBranch $refs
        $remoteCommit = Remote-TagCommit $refs
        if ($remoteCommit -and $remoteCommit -cne $commit) { throw 'La etiqueta remota ha cambiado y apunta a otro commit.' }
    }

    Phase 4 'Etiqueta de version'
    if (-not $localTagReady) {
        [void](Invoke-Git @('tag','-a',$version,$commit,'-m',("Release $version - $subject")))
        $localTagReady = $true
        Write-Host "Etiqueta anotada creada: $version"
    }
    $tagCommit = (Invoke-Git @('rev-parse','--verify',"refs/tags/$version^{commit}")).Trim()
    if ($tagCommit -cne $commit) { throw 'La etiqueta local no coincide con el commit confirmado.' }
    if ($publish) {
        if (-not $remoteCommit) {
            # Ref completa y sin force: no enviar otros tags ni ramas por configuracion.
            [void](Invoke-Git (@($credentialArgs) + @('-c','push.followTags=false','push','--no-follow-tags','--',$httpsUrl,"refs/tags/${version}:refs/tags/$version")))
        }
        $verifiedRefs = Remote-Refs
        if ((Remote-TagCommit $verifiedRefs) -cne $commit) { throw 'No se ha podido verificar la etiqueta en GitHub.' }
        $remoteTagReady = $true
        Write-Host 'Etiqueta remota verificada.'
    }

    Phase 5 'Publicacion y verificacion'
    if ($publish) {
        # Reconsulta: permite reanudar despues de un fallo, sin duplicar la release.
        $existing = Get-ExistingRelease
        if (-not $existing) {
            $releaseArgs = @('release','create',$version,'--repo',"github.com/$repoName",'--verify-tag','--generate-notes','--title',$version)
            if ($version -match '-') { $releaseArgs += '--prerelease' }
            [void](Invoke-Gh $releaseArgs)
            $existing = Get-ExistingRelease
        }
        if (-not $existing -or $existing.tag_name -cne $version) { throw 'No se ha podido verificar la release publicada.' }
        if ((Remote-TagCommit (Remote-Refs)) -cne $commit) { throw 'La etiqueta remota ha cambiado durante la publicacion. Revisa GitHub.' }
        $releaseUrl = $existing.html_url
        if ($existing.draft) {
            throw 'La release existente es un borrador. Se ha conservado sin publicarlo automaticamente; revisalo en GitHub.'
        }
        if ([bool]$existing.prerelease -ne [bool]($version -match '-')) {
            throw 'El tipo de la release existente no coincide con esta version (estable o preliminar). Se conserva sin modificarla; revisa GitHub.'
        }
        $outcome = 'Correcto: etiqueta y release verificadas'
    }
    else { $outcome = 'Correcto: etiqueta local verificada; sin publicacion' }
    $exitCode = 0
}
catch {
    if ($_.Exception -is [OperationCanceledException]) {
        $outcome = 'Cancelado por el usuario'
        $exitCode = 0
        Write-Host $outcome -ForegroundColor Yellow
        Write-Log 'CANCELADO' $_.Exception.Message
    }
    else {
        $outcome = 'Error: ' + $_.Exception.Message
        Write-Host "`n$outcome" -ForegroundColor Red
        Write-Log 'ERROR' $_.Exception.Message
        if ($_.ScriptStackTrace) { Write-Log 'CONTEXTO' $_.ScriptStackTrace }
        if ($localTagReady) { Write-Host 'La etiqueta local se conserva. Puedes repetir la misma version si sigue apuntando a este commit.' }
        if ($remoteTagReady) { Write-Host 'La etiqueta remota se conserva. El reintento no la sobrescribe ni duplica una release existente.' }
        Write-Host 'No se elimina automaticamente ninguna etiqueta, release ni archivo para deshacer un fallo.'
    }
}
finally {
    Write-Host "`nResumen final" -ForegroundColor Cyan
    if ($releaseStash.Hash) {
        Write-Host ('Stash de esta ejecucion: ' + $releaseStash.Hash)
        if ($releaseStash.BackupRef) { Write-Host ('Referencia de recuperacion de cambios: ' + $releaseStash.BackupRef) }
        if ($releaseStash.Restored) {
            $stashResult = 'Cambios locales recuperados con su estado preparado. Copia adicional conservada; no vuelvas a aplicar el stash.'
        }
        elseif ($releaseStash.RestoreAttempted) {
            $stashResult = 'Se intento recuperar el stash y puede haber cambios parciales o conflictos. Revisa git status. No lo apliques de nuevo sin revisar.'
        }
        else {
            $stashResult = 'Los cambios siguen guardados en el stash. Finaliza o cancela la fusion, comprueba la rama y un estado limpio antes de recuperarlos.'
            Write-Host ('Despues de revisar: git stash apply --index ' + $releaseStash.Hash)
        }
        Write-Host $stashResult -ForegroundColor Yellow
        Write-Log 'RESUMEN_FINAL' ($stashResult + ' Stash=' + $releaseStash.Hash + '; referencia=' + $releaseStash.BackupRef)
    }
    elseif ($releaseStash.Attempted) {
        Write-Host 'El guardado temporal no se pudo identificar o completar. Revisa git status, git stash list y el log antes de continuar.' -ForegroundColor Yellow
        Write-Log 'RESUMEN_FINAL' 'Guardado temporal intentado sin stash identificable.'
    }
    if ($branchIntegration.Changed -and $branchIntegration.Tip) { $commit = $branchIntegration.Tip }
    if ($branchIntegration.Completed) {
        $integrationResult = 'Incorporacion previa del remoto: verificada. Los cambios se conservan en local aunque se cancele la subida o la release.'
        Write-Host $integrationResult
        Write-Log 'RESUMEN_FINAL' $integrationResult
    }
    elseif ($branchIntegration.Attempted) {
        Write-Host 'La incorporacion remota no se ha completado o verificado. Revisa git status y el log.' -ForegroundColor Yellow
        Write-Log 'RESUMEN_FINAL' 'Incorporacion remota intentada pero no verificada.'
    }
    if ($branchIntegration.PendingMerge) {
        Write-Host 'Fusion pendiente: resuelve los conflictos y haz commit, o cancela con git merge --abort. No se ha continuado con la release.' -ForegroundColor Yellow
    }
    if ($branchIntegration.BackupRef) {
        Write-Host ('Referencia local anterior a la incorporacion: ' + $branchIntegration.BackupRef)
        Write-Log 'RECUPERACION' ('Anterior=' + $branchIntegration.BackupRef + '; remoto=' + $branchIntegration.RemoteBackupRef)
    }
    if ($branchUpload.Verified) {
        $uploadResult = 'Subida previa de la rama: verificada. Commits subidos: ' + $branchUpload.Count + '. Los commits permanecen en GitHub aunque no se publique la release.'
        Write-Host $uploadResult
        Write-Log 'RESUMEN_FINAL' $uploadResult
    }
    elseif ($branchUpload.Attempted) {
        Write-Host 'Subida previa de la rama: no verificada. Comprueba el estado en GitHub antes de reintentar.' -ForegroundColor Yellow
        Write-Log 'RESUMEN_FINAL' 'Subida previa intentada pero no verificada.'
    }
    foreach ($line in @("Resultado: $outcome", "Rama: $branch", "Version: $version", "Commit: $commit")) {
        Write-Host $line
        Write-Log 'RESUMEN_FINAL' $line
    }
    if ($repoName) { Write-Host "Repositorio: https://github.com/$repoName" }
    if ($releaseUrl) { Write-Host "Release: $releaseUrl"; Write-Log 'RELEASE' $releaseUrl }
    if ($logFile) { Write-Host "Log: $logFile" }
}
exit $exitCode
