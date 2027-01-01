@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "ST_FILE=%~f0"
set "ST_ARG=%~1"
set "ST_URL=%~2"
set "ST_PATH=%~3"
powershell.exe -NoProfile -Command "$s=[IO.File]::ReadAllText($env:ST_FILE); & ([scriptblock]::Create($s.Substring($s.LastIndexOf('# POWERSHELL BODY'))))"
set "rc=%errorlevel%"
if not defined ST_ARG pause
exit /b %rc%
# POWERSHELL BODY
$ErrorActionPreference='Stop'
function RunGit {
    $out = & git @args
    if ($LASTEXITCODE -ne 0) { throw "Fallo git $($args -join ' ')" }
    $out
}
function ReadMaster($remote) {
    $line = RunGit ls-remote $remote refs/heads/master
    if (!$line) { return 'VACIO' }
    ($line -split '\s+')[0]
}
try {
    $name=$env:ST_ARG
    if (!$name) { $name=Read-Host 'Nombre de la libreria (ej. WinControl)' }
    if ($name -in @('--help','/?','-h')) {
        'git_subtree.bat Nombre [URL_GitHub [ruta/relativa]]'
        'git_subtree.bat Nombre --check'
        'Por defecto SRC/LIB/Nombre. Nunca ejecuta push.'
        exit 0
    }
    if ($name -notmatch '^[A-Za-z0-9][A-Za-z0-9_.-]*$') { throw 'Nombre no valido' }
    $branch="split-$name"
    $remote="lib-$name"
    Set-Location -LiteralPath (Split-Path -Parent $env:ST_FILE)
    $root=RunGit rev-parse --show-toplevel
    Set-Location -LiteralPath $root
    $state=RunGit rev-parse --git-path "subtree-$name.json"
    if ($env:ST_URL -eq '--check') {
        $saved=Get-Content -LiteralPath $state -Raw | ConvertFrom-Json
        $now=ReadMaster origin
        $lib=ReadMaster $remote
        "Origin inicial   $($saved.origin)"
        "Origin actual    $now"
        "Proyecto local   $($saved.join)"
        "Split esperado   $($saved.split)"
        "Libreria remota  $lib"
        RunGit reflog show -3 --date=iso --format='%gd %gs' refs/remotes/origin/master
        if ($now -eq $saved.origin) { 'OK: origin/master sigue igual.' }
        elseif ($now -eq $saved.join) { 'ATENCION: la integracion ya esta publicada en origin/master.' }
        else { 'ATENCION: origin/master ha cambiado a otro commit.' }
        if ($lib -ne $saved.split) { throw 'La libreria aun no coincide con el split.' }
        'OK: la libreria coincide con el split.'
        if ($now -ne $saved.origin) { exit 2 }
        exit 0
    }
    $prefix=$env:ST_PATH
    if (!$prefix) { $prefix="SRC/LIB/$name" }
    $prefix=$prefix.Replace('\','/').TrimEnd('/')
    if ($prefix -notmatch '^[\p{L}0-9_][\p{L}0-9_ ./+-]*$' -or $prefix -match '(^|/)\.{1,2}(/|$)|//') { throw 'Ruta relativa no valida' }
    $url=$env:ST_URL
    if (!$url) { $url=Read-Host 'URL HTTPS del repositorio GitHub vacio' }
    if ($url -notmatch '^https://github\.com/[a-z0-9-]+/[a-z0-9_.-]+(?:\.git)?$') { throw 'Usa una URL HTTPS de GitHub sin credenciales' }
    RunGit check-ref-format "refs/heads/$branch"
    if ((RunGit branch --show-current) -cne 'master') { throw 'Situa el proyecto en master' }
    if ((RunGit rev-parse --is-shallow-repository) -ne 'false') { throw 'Se requiere el historial completo' }
    if (RunGit status --porcelain --untracked-files=no) { throw 'Hay cambios pendientes en archivos versionados' }
    if (RunGit ls-files --others --exclude-standard -- $prefix) { throw 'Hay archivos sin seguimiento en la libreria' }
    if ((Test-Path -LiteralPath $state) -or (RunGit branch --list $branch)) { throw 'Ya existe la preparacion. Usa --check.' }
    if (RunGit log -1 --format=%H --fixed-strings "--grep=git-subtree-dir: $prefix") {
        $markers=RunGit log --format=%B --fixed-strings "--grep=git-subtree-dir: $prefix"
        if ($markers -contains "git-subtree-dir: $prefix") { throw 'Carpeta ya integrada' }
    }
    $before=RunGit rev-parse HEAD
    $origin=ReadMaster origin
    if ($origin -ne $before) { throw 'HEAD y origin/master difieren. Revisa antes de integrar otra libreria.' }
    $tree=RunGit rev-parse --verify "HEAD:$prefix"
    if ((RunGit cat-file -t $tree) -ne 'tree') { throw 'Se requiere una carpeta versionada' }
    if (RunGit ls-tree -r $tree | Select-String '^160000 ') { throw 'Hay submodulos anidados' }
    if (RunGit ls-remote $url) { throw 'El destino debe estar vacio' }
    if ((RunGit remote) -notcontains $remote) { RunGit remote add $remote $url }
    foreach ($opt in @(@('get-url','--all'),@('get-url','--push','--all'))) {
        if ((@(RunGit remote @opt $remote) -join ',') -cne $url) { throw 'URL del remoto distinta de la indicada' }
    }
    "Inicio $(Get-Date -Format o) | origin/master $origin"
    RunGit subtree split "--prefix=$prefix" "--branch=$branch" --rejoin
    $split=RunGit rev-parse "refs/heads/$branch"
    $join=RunGit rev-parse HEAD
    if ((RunGit rev-parse "$split^{tree}") -ne $tree -or
        (RunGit rev-parse 'HEAD^{tree}') -ne (RunGit rev-parse "$before^{tree}") -or
        (RunGit rev-parse 'HEAD^2') -ne $split) { throw 'Revisar manualmente las ramas y los arboles' }
    @{origin=$origin; join=$join; split=$split; path=$prefix; date=(Get-Date -Format o)} |
        ConvertTo-Json | Set-Content -LiteralPath $state -Encoding UTF8
    "OK: fuentes identicas. Integracion local $join"
    "TortoiseGit Push: Local=$branch | Remote branch=master | Destination=$remote"
    "Despues: git_subtree.bat $name --check"
    'No se ha ejecutado ningun push.'
} catch { Write-Host $_.Exception.Message -ForegroundColor Red; exit 1 }

