@echo off
setlocal EnableExtensions DisableDelayedExpansion
:option_names
set "OPT_HELP=--help"
set "OPT_HELP_SHORT=-h"
set "OPT_REPO=--repo"
set "OPT_STASH=--stash"
set "OPT_DESTINATION=--destination"
set "OPT_UNTRACKED_ONLY=--untracked-only"
set "OPT_ALL_SNAPSHOTS=--all-snapshots"
set "OPT_SHOW_COMMANDS=--show-commands"
set "OPT_HIDE_COMMANDS=--hide-commands"
set "OPT_LIST_STASHES=--list-stashes"
set "OPT_DELETE_STASH=--delete-stash"
set "OPT_RECOVERY_FOLDER=--recovery-folder"
set "OPT_GC=--gc"
set "OPT_NO_GC=--no-gc"
:default_options
rem Datos del log de la incidencia. Sin parametros: menu; con parametros: accion solicitada.
set "RECOVERY_REPO=C:\WORK\UTSCOPE\HOST\trunk"
set "RECOVERY_STASH=944c1d6eb445924a7e75196e316a79d283ac7cbf"
set "RECOVERY_DESTINATION="
set "RECOVERY_ACTION=recover"
rem 1 ofrece limpieza Git tras borrar; 0 la omite. Siempre requiere otra confirmacion.
set "RECOVERY_GC=0"
set "RECOVERY_FOLDER="
set "RECOVERY_STASH_EXPLICIT=0"
set "RECOVERY_SCOPE=all"
set "RECOVERY_SHOW_COMMANDS=0"
set "RECOVERY_FILE=%~f0"
set "RECOVERY_INTERACTIVE=0"
rem Solo se evalua antes de procesar parametros: los SHIFT no vuelven a abrir el menu.
if "%~1"=="" goto :interactive_menu
goto :parse
:interactive_menu
set "RECOVERY_INTERACTIVE=1"
goto :menu
:menu
rem Cada operacion lanza un PowerShell nuevo: no se reutilizan permisos ni verificaciones.
set "RECOVERY_ACTION=recover"
set "RECOVERY_GC=0"
set "RECOVERY_STASH_EXPLICIT=0"
set "RECOVERY_EXIT=0"
echo.
echo ============================================================
echo   RECUPERACION Y GESTION DE STASHES
echo ============================================================
echo Repositorio configurado: "%RECOVERY_REPO%"
echo.
echo   1. Recuperar archivos desde un stash
echo   2. Listar stashes y sus referencias de respaldo
echo   3. Eliminar un stash verificado, con limpieza Git opcional
echo   0. Salir
echo.
choice /C 1230 /N /M "Elige una opcion [1/2/3/0]: "
if errorlevel 255 goto :menu_error
if errorlevel 4 goto :menu_exit
if errorlevel 3 goto :menu_delete
if errorlevel 2 goto :menu_list
if errorlevel 1 goto :menu_recover
goto :menu_exit
:menu_recover
set "RECOVERY_ACTION=recover"
set "RECOVERY_GC=0"
echo.
echo Se comprobara el stash configurado y se elegira una carpeta en otra unidad.
goto :run
:menu_list
set "RECOVERY_ACTION=list"
set "RECOVERY_GC=0"
goto :run
:menu_delete
set "RECOVERY_ACTION=delete"
set "RECOVERY_GC=0"
echo.
echo Elegiras el stash por numero y la carpeta de su recuperacion completa.
echo El borrado requiere verificar los archivos y confirmar el hash exacto.
echo Si eliges limpieza, se pedira OTRA confirmacion despues del borrado.
echo.
choice /C NS0 /N /M "Ofrecer limpieza git gc al finalizar? [N/S/0 volver]: "
if errorlevel 255 goto :menu_error
if errorlevel 3 goto :menu
if errorlevel 2 goto :menu_delete_gc
if errorlevel 1 goto :run
goto :menu_exit
:menu_delete_gc
set "RECOVERY_GC=1"
goto :run
:menu_exit
echo.
echo Fin de la sesion.
set "RECOVERY_EXIT=0"
goto :exit_script
:menu_error
echo ERROR: No se ha podido leer la opcion del menu. No se ejecuta Git.
set "RECOVERY_EXIT=1"
goto :finish
:parse
if "%~1"=="" goto :run
if /I "%~1"=="%OPT_HELP%" goto :help
if /I "%~1"=="%OPT_HELP_SHORT%" goto :help
if /I "%~1"=="%OPT_REPO%" goto :repo
if /I "%~1"=="%OPT_STASH%" goto :stash
if /I "%~1"=="%OPT_DESTINATION%" goto :destination
if /I "%~1"=="%OPT_UNTRACKED_ONLY%" goto :untracked
if /I "%~1"=="%OPT_ALL_SNAPSHOTS%" goto :all
if /I "%~1"=="%OPT_SHOW_COMMANDS%" goto :show
if /I "%~1"=="%OPT_HIDE_COMMANDS%" goto :hide
if /I "%~1"=="%OPT_LIST_STASHES%" goto :list_stashes
if /I "%~1"=="%OPT_DELETE_STASH%" goto :delete_stash
if /I "%~1"=="%OPT_RECOVERY_FOLDER%" goto :recovery_folder
if /I "%~1"=="%OPT_GC%" goto :enable_gc
if /I "%~1"=="%OPT_NO_GC%" goto :disable_gc
goto :invalid
:repo
if "%~2"=="" goto :invalid
set "RECOVERY_REPO=%~2"
shift /1
shift /1
goto :parse
:stash
if "%~2"=="" goto :invalid
set "RECOVERY_STASH=%~2"
set "RECOVERY_STASH_EXPLICIT=1"
shift /1
shift /1
goto :parse
:destination
if "%~2"=="" goto :invalid
set "RECOVERY_DESTINATION=%~2"
shift /1
shift /1
goto :parse
:untracked
set "RECOVERY_SCOPE=untracked"
shift /1
goto :parse
:all
set "RECOVERY_SCOPE=all"
shift /1
goto :parse
:show
set "RECOVERY_SHOW_COMMANDS=1"
shift /1
goto :parse
:hide
set "RECOVERY_SHOW_COMMANDS=0"
shift /1
goto :parse
:list_stashes
if not "%RECOVERY_ACTION%"=="recover" goto :invalid
set "RECOVERY_ACTION=list"
shift /1
goto :parse
:delete_stash
if not "%RECOVERY_ACTION%"=="recover" goto :invalid
set "RECOVERY_ACTION=delete"
shift /1
goto :parse
:recovery_folder
if "%~2"=="" goto :invalid
set "RECOVERY_FOLDER=%~2"
shift /1
shift /1
goto :parse
:enable_gc
set "RECOVERY_GC=1"
shift /1
goto :parse
:disable_gc
set "RECOVERY_GC=0"
shift /1
goto :parse
:run
if "%RECOVERY_GC%"=="1" if not "%RECOVERY_ACTION%"=="delete" goto :invalid
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -STA -ExecutionPolicy Bypass -Command "$s=[IO.File]::ReadAllText($env:RECOVERY_FILE); & ([scriptblock]::Create(($s -split '(?m)^# POWERSHELL\r?$',2)[1]))"
set "RECOVERY_EXIT=%ERRORLEVEL%"
if "%RECOVERY_INTERACTIVE%"=="1" goto :return_to_menu
goto :finish
:return_to_menu
echo.
if "%RECOVERY_EXIT%"=="0" echo Operacion finalizada. Puedes consultar el resultado anterior.
if not "%RECOVERY_EXIT%"=="0" echo La operacion ha terminado con errores. Revisa los mensajes anteriores. Codigo: %RECOVERY_EXIT%
echo Pulsa una tecla para volver al menu principal.
pause >nul
goto :menu
:invalid
echo ERROR: Parametros incorrectos.
set "RECOVERY_EXIT=1"
goto :usage
:help
set "RECOVERY_EXIT=0"
:usage
echo Menu interactivo: %~nx0
echo Uso: %~nx0 [%OPT_REPO% path] [%OPT_STASH% hash-or-ref] [%OPT_DESTINATION% folder] [%OPT_UNTRACKED_ONLY% ^| %OPT_ALL_SNAPSHOTS%] [%OPT_SHOW_COMMANDS% ^| %OPT_HIDE_COMMANDS%]
echo Consulta: %~nx0 %OPT_LIST_STASHES% [%OPT_REPO% path]
echo Borrado: %~nx0 %OPT_DELETE_STASH% [%OPT_RECOVERY_FOLDER% folder] [%OPT_REPO% path] [%OPT_STASH% hash-or-ref] [%OPT_GC% ^| %OPT_NO_GC%]
echo Sin parametros o con doble clic: menu para recuperar, listar, eliminar o salir.
echo Tras cada operacion, tambien con errores o cancelacion, pulsa una tecla para volver al menu.
echo Cada nueva operacion repite las comprobaciones y confirmaciones. Opcion 0 para salir.
echo Al eliminar se permite ofrecer git gc opcional; borrar y limpiar requieren confirmaciones separadas.
echo La recuperacion usa el stash configurado y abre el selector de carpeta en otra unidad.
echo Con parametros se ejecuta la accion indicada directamente, sin mostrar el menu.
echo Elige una carpeta EXISTENTE en otro volumen local o USB con espacio suficiente.
echo Se crea una subcarpeta nueva. Nunca se escribe sobre archivos ya existentes.
echo %OPT_ALL_SNAPSHOTS%: copia worktree, index y untracked en carpetas separadas. Predeterminado.
echo %OPT_UNTRACKED_ONLY%: copia solo los archivos nuevos guardados en el tercer padre del stash.
echo El destino debe tener espacio para datos sin comprimir y margen de seguridad.
echo Verifica el hash Git del contenido original y vuelve a comprobar cada archivo escrito.
echo Incluye plan CSV, verificacion CSV y resumen; los informes se escriben solo en el destino.
echo En recuperacion normal no aplica ni borra stashes, ni cambia ramas, indice o archivos.
echo %OPT_LIST_STASHES%: tabla numerada de stashes y respaldos de archivos locales.
echo %OPT_DELETE_STASH%: elige uno por numero; verifica su copia COMPLETA antes de pedir confirmacion.
echo %OPT_RECOVERY_FOLDER% folder: carpeta stash_... ya recuperada, con sus informes originales.
echo El borrado exige worktree, index y untracked completos; no admite copias untracked-only.
echo Solo borra el stash elegido y referencias git-backup/sitau-backup de archivos locales con su hash.
echo Conserva los respaldos local/remoto. La limpieza Git esta desactivada por defecto.
echo %OPT_GC%: tras borrar correctamente, pide OTRA confirmacion para ejecutar git gc normal.
echo %OPT_NO_GC%: no ejecutar limpieza Git. Tambien configurable con RECOVERY_GC=0.
echo Solo se admite %OPT_GC% junto a %OPT_DELETE_STASH%; nunca limpia tras un borrado fallido.
echo Muestra tamano logico Git y espacio libre de la unidad antes/despues; guarda el resultado en el log.
echo No usa --prune=now, --aggressive ni --force. La limpieza puede liberar cero bytes o necesitar espacio temporal.
echo Cierra otras herramientas Git durante el borrado. Si falla conserva una referencia de seguridad.
echo No descarga objetos ni crea temporales en C:; no utiliza archivos ZIP intermedios.
echo Requisitos: Windows 10/11, Windows PowerShell 5.1, Git y Get-Volume del modulo Storage.
echo Enlaces simbolicos: guarda su contenido como texto; no activa enlaces. Submodulos: solo registra referencias.
echo Solo se recupera lo que Git haya guardado en el stash; los ignorados no incluidos no estan en esta copia.
echo Se leen objetos sin filtros de checkout; los textos pueden tener finales de linea LF.
echo Ejemplo menu: ^& ".\%~nx0"
echo Ejemplo: ^& ".\%~nx0" %OPT_DESTINATION% "E:\Rescate" %OPT_UNTRACKED_ONLY%
echo Ejemplo: ^& ".\%~nx0" %OPT_LIST_STASHES%
echo Ejemplo: ^& ".\%~nx0" %OPT_DELETE_STASH% %OPT_RECOVERY_FOLDER% "E:\Rescate\stash_..." %OPT_GC%
echo Nombres editables en :option_names. Ejecuta este BAT desde una unidad con espacio.
:finish
pause
:exit_script
endlocal & exit /b %RECOVERY_EXIT%
# POWERSHELL
$ErrorActionPreference='Stop'
[Console]::OutputEncoding=New-Object Text.UTF8Encoding($false)
[AppContext]::SetSwitch('Switch.System.IO.UseLegacyPathHandling',$false)
[AppContext]::SetSwitch('Switch.System.IO.BlockLongPaths',$false)
$optionNames=@{ Repo=$env:OPT_REPO; Stash=$env:OPT_STASH; Destination=$env:OPT_DESTINATION; UntrackedOnly=$env:OPT_UNTRACKED_ONLY }
$repoInput=$env:RECOVERY_REPO
$stashInput=$env:RECOVERY_STASH
$destination=$env:RECOVERY_DESTINATION
$action=$env:RECOVERY_ACTION
$cleanupFolder=$env:RECOVERY_FOLDER
$cleanupAuthorized=$false
$cleanupDone=$false
$gcState=@{ Requested=($env:RECOVERY_GC -eq '1'); Confirmed=$false; Attempted=$false; Succeeded=$false; Status='No solicitada'; Before=$null; After=$null; Error=$null; MeasureError=$null }
$cleanupLog=$null
$safetyRef=$null
$showCommands=$env:RECOVERY_SHOW_COMMANDS -eq '1'
$root=$null
$outputRoot=$null
$logWriter=$null
$verification=$null
$exitCode=1
$state=@{ Verified=0; Bytes=0L; Total=0; Complete=$false; Current=$null; Error=$null; LfsPointers=0 }
$utf8=New-Object Text.UTF8Encoding($true)
$commands=New-Object 'System.Collections.Generic.List[string]'
function Phase([int]$Number,[string]$Title) { Write-Host "`n[$Number/5] $Title" -ForegroundColor Cyan }
function Long-Path([string]$Path) {
    if ($Path.StartsWith('\\?\')) { return $Path }
    if ($Path.StartsWith('\\')) { return '\\?\UNC\'+$Path.Substring(2) }
    return '\\?\'+$Path
}
function Quote-Argument([string]$Value) {
    $sb=New-Object Text.StringBuilder
    [void]$sb.Append([char]34); $slashes=0
    foreach ($c in $Value.ToCharArray()) {
        if ($c -eq [char]92) { $slashes++; continue }
        if ($c -eq [char]34) { [void]$sb.Append(('\' * (2*$slashes+1))); [void]$sb.Append($c); $slashes=0; continue }
        if ($slashes) { [void]$sb.Append(('\' * $slashes)); $slashes=0 }
        [void]$sb.Append($c)
    }
    if ($slashes) { [void]$sb.Append(('\' * (2*$slashes))) }
    [void]$sb.Append([char]34)
    return $sb.ToString()
}
function Start-SourceGit([string[]]$Arguments) {
    $readAllowed=$Arguments[0] -in @('rev-parse','cat-file','ls-tree','config','for-each-ref')
    $listAllowed=$Arguments.Count -eq 3 -and $Arguments[0] -eq 'stash' -and $Arguments[1] -eq 'list' -and $Arguments[2] -eq '--format=%gd%x09%H%x09%gs'
    $writeAllowed=$action -eq 'delete' -and $cleanupAuthorized -and (
        ($Arguments.Count -eq 3 -and $Arguments[0] -eq 'stash' -and $Arguments[1] -eq 'drop' -and $Arguments[2] -match '^stash@\{[0-9]+\}$') -or
        ($Arguments.Count -eq 4 -and $Arguments[0] -eq 'update-ref' -and $Arguments[1] -ceq $safetyRef -and $Arguments[2] -ceq $stashHash -and $Arguments[3] -match '^0{40}$|^0{64}$') -or
        ($Arguments.Count -eq 2 -and $Arguments[0] -eq 'update-ref' -and $Arguments[1] -eq '--stdin'))
    $gcAllowed=$action -eq 'delete' -and $cleanupDone -and $gcState.Requested -and $gcState.Confirmed -and
        $Arguments.Count -eq 3 -and $Arguments[0] -ceq '-c' -and $Arguments[1] -ceq 'gc.autoDetach=false' -and $Arguments[2] -ceq 'gc'
    if (-not ($readAllowed -or $listAllowed -or $writeAllowed -or $gcAllowed)) { throw 'Operacion Git no autorizada para este modo.' }
    $all=@('--no-pager','-C',$repoInput)+$Arguments
    $display='git '+(($all | ForEach-Object { Quote-Argument $_ }) -join ' ')
    [void]$commands.Add($display)
    if ($showCommands) { Write-Host ('> '+$display) -ForegroundColor DarkGray }
    if ($logWriter) { $logWriter.WriteLine($display); $logWriter.Flush() }
    $info=New-Object Diagnostics.ProcessStartInfo
    $info.FileName=$gitPath
    $info.Arguments=($all | ForEach-Object { Quote-Argument $_ }) -join ' '
    $info.UseShellExecute=$false; $info.CreateNoWindow=$true
    $info.RedirectStandardInput=$true; $info.RedirectStandardOutput=$true; $info.RedirectStandardError=$true
    $info.StandardOutputEncoding=New-Object Text.UTF8Encoding($false,$true)
    $info.StandardErrorEncoding=New-Object Text.UTF8Encoding($false)
    foreach ($key in @('GIT_DIR','GIT_WORK_TREE','GIT_INDEX_FILE','GIT_COMMON_DIR','GIT_OBJECT_DIRECTORY','GIT_ALTERNATE_OBJECT_DIRECTORIES')) { $info.EnvironmentVariables.Remove($key) }
    foreach ($key in @($info.EnvironmentVariables.Keys)) { if ($key.StartsWith('GIT_TRACE')) { $info.EnvironmentVariables[$key]='0' } }
    foreach ($key in @('GIT_TRACE','GIT_TRACE2','GIT_TRACE2_EVENT','GIT_TRACE2_PERF')) { $info.EnvironmentVariables[$key]='0' }
    $info.EnvironmentVariables['GIT_OPTIONAL_LOCKS']='0'
    $info.EnvironmentVariables['GIT_NO_REPLACE_OBJECTS']='1'
    $info.EnvironmentVariables['GIT_NO_LAZY_FETCH']='1'
    $info.EnvironmentVariables['GIT_TERMINAL_PROMPT']='0'
    $p=New-Object Diagnostics.Process; $p.StartInfo=$info
    [void]$p.Start()
    $p.StandardInput.NewLine="`n"; $p.StandardInput.AutoFlush=$true
    $errors=$p.StandardError.ReadToEndAsync()
    return [pscustomobject]@{ Process=$p; Errors=$errors }
}
function Read-Git([string[]]$Arguments,[string]$InputText=$null) {
    $session=Start-SourceGit $Arguments; $p=$session.Process
    try {
        if ($InputText) { $p.StandardInput.Write($InputText) }
        $p.StandardInput.Close()
        $text=$p.StandardOutput.ReadToEnd()
        $p.WaitForExit()
        $err=$session.Errors.GetAwaiter().GetResult()
        if ($logWriter) { $logWriter.WriteLine($text); $logWriter.WriteLine($err); $logWriter.WriteLine('ExitCode='+$p.ExitCode); $logWriter.Flush() }
        if ($p.ExitCode -ne 0) { throw ('Git no pudo completar la operacion: '+$err) }
        return $text
    }
    finally { if (-not $p.HasExited) { $p.Kill(); $p.WaitForExit() }; $p.Dispose() }
}
function Commit-Info([string]$Hash) {
    $text=Read-Git @('cat-file','-p',$Hash)
    $header=($text -split "`n`n",2)[0]
    $tree=$null; $parents=New-Object 'System.Collections.Generic.List[string]'
    foreach ($line in ($header -split "`n")) {
        if ($line -match '^tree ([0-9a-f]{40,64})$') { $tree=$Matches[1] }
        if ($line -match '^parent ([0-9a-f]{40,64})$') { [void]$parents.Add($Matches[1]) }
    }
    if (-not $tree) { throw 'No se puede interpretar la estructura del commit del stash.' }
    return [pscustomobject]@{ Hash=$Hash; Tree=$tree; Parents=$parents.ToArray() }
}
function Check-RelativePath([string]$Relative) {
    if ([string]::IsNullOrWhiteSpace($Relative) -or $Relative.Contains('\')) { throw ('Ruta de Git no representable: '+$Relative) }
    foreach ($part in $Relative.Split('/')) {
        if (-not $part -or $part -in @('.','..','.git') -or $part.TrimEnd([char[]]@(' ','.')) -cne $part -or
            $part.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -ge 0 -or
            $part -match '^(?i:CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(?:\..*)?$') {
            throw ('Nombre de archivo no seguro o no representable en Windows: '+$Relative)
        }
    }
}
function Folder-Volume([string]$Path) {
    $v=@(Get-Volume -FilePath $Path -ErrorAction Stop)
    if ($v.Count -ne 1 -or -not $v[0].UniqueId -or [long]$v[0].AllocationUnitSize -le 0) { throw 'No se puede verificar el volumen o el tamano de sus unidades de asignacion.' }
    return $v[0]
}
function New-TextWriter([string]$Path) {
    $stream=[IO.FileStream]::new((Long-Path $Path),[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::Read)
    return [IO.StreamWriter]::new($stream,$utf8)
}
function Csv-Line([object[]]$Values) { return (($Values | ForEach-Object { '"'+([string]$_).Replace('"','""')+'"' }) -join ';') }
function Read-BatchHeader([IO.Stream]$Stream) {
    $sb=New-Object Text.StringBuilder
    while ($true) {
        $value=$Stream.ReadByte()
        if ($value -lt 0) { throw 'Git termino antes de entregar el objeto completo.' }
        if ($value -eq 10) { return $sb.ToString() }
        if ($value -lt 32 -or $value -gt 126 -or $sb.Length -gt 256) { throw 'Cabecera binaria de Git no valida.' }
        [void]$sb.Append([char]$value)
    }
}
function New-BlobHasher([long]$Length) {
    $h=if ($objectFormat -eq 'sha256') { [Security.Cryptography.SHA256]::Create() } else { [Security.Cryptography.SHA1]::Create() }
    $header=[Text.Encoding]::ASCII.GetBytes('blob '+$Length.ToString([Globalization.CultureInfo]::InvariantCulture)+[char]0)
    [void]$h.TransformBlock($header,0,$header.Length,$header,0)
    return $h
}
function Finish-Hash($Hasher) {
    [void]$Hasher.TransformFinalBlock([byte[]]@(),0,0)
    return [BitConverter]::ToString($Hasher.Hash).Replace('-','').ToLowerInvariant()
}
function Verify-WrittenFile([string]$Path,[long]$Length,[string]$Expected) {
    $file=[IO.FileStream]::new((Long-Path $Path),[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::Read)
    $h=New-BlobHasher $Length
    try {
        if ($file.Length -ne $Length) { throw 'Tamano de archivo recuperado distinto al original.' }
        $buffer=New-Object byte[] 1048576
        while (($n=$file.Read($buffer,0,$buffer.Length)) -gt 0) { [void]$h.TransformBlock($buffer,0,$n,$buffer,0) }
        if ((Finish-Hash $h) -cne $Expected) { throw 'El hash del archivo recuperado no coincide con el objeto Git.' }
    }
    finally { $file.Dispose(); $h.Dispose() }
}
function Safe-Parent([string]$FilePath) {
    $prefix=$outputRoot.TrimEnd('\')+'\'
    $dir=[IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($FilePath))
    if ($dir -cne $outputRoot -and -not $dir.StartsWith($prefix,[StringComparison]::OrdinalIgnoreCase)) { throw 'Carpeta fuera del destino.' }
    $walk=$outputRoot
    if (([IO.File]::GetAttributes((Long-Path $walk)) -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'La carpeta de recuperacion se ha convertido en un enlace.' }
    if ($dir -ceq $outputRoot) { return }
    foreach ($component in $dir.Substring($prefix.Length).Split('\')) {
        $walk=Join-Path $walk $component
        if (-not [IO.Directory]::Exists((Long-Path $walk))) { [void][IO.Directory]::CreateDirectory((Long-Path $walk)) }
        if (([IO.File]::GetAttributes((Long-Path $walk)) -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'Hay un enlace o punto de montaje dentro de la carpeta de recuperacion.' }
    }
}


function Backup-Refs {
    $text=Read-Git @('for-each-ref','--format=%(refname)%09%(objectname)','refs/git-backup/','refs/sitau-backup/')
    foreach ($line in ($text -split "`n")) {
        if ($line.TrimEnd("`r") -match '^(refs/(?:git-backup|sitau-backup)/[^\s]+/(?:archivos-locales|cambios-locales|stash))\t([0-9a-f]{40,64})$') {
            [pscustomobject]@{ Ref=$Matches[1]; Hash=$Matches[2] }
        }
    }
}
function Stash-ListText { return (Read-Git @('stash','list','--format=%gd%x09%H%x09%gs')) }
function Stash-Rows([string]$Text) {
    foreach ($line in ($Text -split "`n")) {
        if (-not $line) { continue }
        $fields=$line.TrimEnd("`r") -split "`t",3
        if ($fields.Count -ne 3 -or $fields[0] -notmatch '^stash@\{[0-9]+\}$' -or $fields[1] -notmatch '^[0-9a-f]{40,64}$') { throw 'No se puede interpretar la lista de stashes.' }
        [pscustomobject]@{ Selector=$fields[0]; Hash=$fields[1]; Message=$fields[2] }
    }
}
function Stash-Inventory {
    $text=Stash-ListText
    $rows=@(Stash-Rows $text)
    $backups=@(Backup-Refs)
    $result=New-Object 'System.Collections.Generic.List[object]'
    foreach ($row in $rows) {
        [void]$result.Add([pscustomobject]@{ Number=$result.Count+1; Selector=$row.Selector; Hash=$row.Hash; Message=$row.Message; Backups=@($backups | Where-Object { $_.Hash -ceq $row.Hash }) })
    }
    foreach ($hash in @($backups | Select-Object -ExpandProperty Hash -Unique)) {
        if (@($rows | Where-Object { $_.Hash -ceq $hash }).Count) { continue }
        [void]$result.Add([pscustomobject]@{ Number=$result.Count+1; Selector=''; Hash=$hash; Message='Solo referencia de respaldo (sin entrada en stash list)'; Backups=@($backups | Where-Object { $_.Hash -ceq $hash }) })
    }
    return $result.ToArray()
}
function Show-Stashes($Items) {
    if (-not $Items.Count) { Write-Host 'No hay stashes ni respaldos de archivos locales reconocidos.'; return }
    $Items | Select-Object @{n='N';e={$_.Number}},@{n='Stash';e={if ($_.Selector) {$_.Selector} else {'Solo respaldo'}}},@{n='Hash';e={$_.Hash}},@{n='Respaldos';e={$_.Backups.Count}},@{n='Mensaje';e={$_.Message}} | Format-Table -Wrap -AutoSize | Out-Host
    foreach ($item in $Items) { foreach ($ref in $item.Backups) { Write-Host ('  ['+$item.Number+'] '+$ref.Ref) } }
}
function Assert-PlainPath([string]$Path) {
    $walk=[IO.Path]::GetFullPath($Path)
    while ($walk) {
        if (([IO.File]::GetAttributes((Long-Path $walk)) -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw ('La copia contiene un enlace o punto de montaje: '+$walk) }
        $parent=[IO.Path]::GetDirectoryName($walk)
        if ($parent -eq $walk) { break }
        $walk=$parent
    }
}
function Verify-CleanupCopy {
    Assert-PlainPath $cleanupFolder
    $metadata=Join-Path $cleanupFolder 'session.json'
    $summaryPath=Join-Path $cleanupFolder 'recovery_summary.txt'
    foreach ($path in @($metadata,$summaryPath,(Join-Path $cleanupFolder 'planned_files.csv'),(Join-Path $cleanupFolder 'verification.csv'))) { Assert-PlainPath $path }
    $session=[IO.File]::ReadAllText((Long-Path $metadata)) | ConvertFrom-Json
    $summaryText=[IO.File]::ReadAllText((Long-Path $summaryPath))
    if ($session.Stash -cne $stashHash -or $session.Base -cne $base.Hash -or $session.Index -cne $index.Hash) { throw 'La copia de recuperacion pertenece a otro stash o no tiene metadatos completos.' }
    if (-not ([IO.Path]::GetFullPath([string]$session.Repository)).Equals($root,[StringComparison]::OrdinalIgnoreCase)) { throw 'La copia pertenece a otro repositorio.' }
    if ($session.Scope -cne 'all') { throw ('Copia parcial: se requiere una recuperacion '+$env:OPT_ALL_SNAPSHOTS+' antes de borrar el stash.') }
    if ($summaryText -notmatch '(?m)^Complete=True\r?$' -or $summaryText -notmatch ('(?m)^Stash='+[regex]::Escape($stashHash)+'\r?$')) { throw 'El informe original no indica recuperacion completa de este stash.' }
    # El informe no basta: el inventario se reconstruye desde los arboles Git originales.
    $plan=@([IO.File]::ReadAllText((Long-Path (Join-Path $cleanupFolder 'planned_files.csv'))) | ConvertFrom-Csv -Delimiter ';')
    $verified=@([IO.File]::ReadAllText((Long-Path (Join-Path $cleanupFolder 'verification.csv'))) | ConvertFrom-Csv -Delimiter ';')
    if ($plan.Count -ne $entries.Count -or $verified.Count -ne $entries.Count) { throw 'Los informes no contienen todas las entradas originales.' }
    $plans=@{}; $checks=@{}
    foreach ($row in $plan) {
        $key=$row.Snapshot+'/'+$row.Path
        if ($plans.ContainsKey($key)) { throw 'Entrada duplicada en el plan.' }; $plans[$key]=$row
    }
    foreach ($row in $verified) {
        $key=$row.Snapshot+'/'+$row.Path
        if ($checks.ContainsKey($key)) { throw 'Entrada duplicada en la verificacion.' }; $checks[$key]=$row
    }
    $count=0
    foreach ($entry in $entries) {
        $key=$entry.Snapshot+'/'+$entry.Relative
        $p=$plans[$key]; $v=$checks[$key]
        if (-not $p -or -not $v -or $p.GitObject -cne $entry.Oid -or $p.Mode -cne $entry.Mode -or $p.Type -cne $entry.Type -or [string]$p.Bytes -cne [string]$entry.Size -or $v.GitObject -cne $entry.Oid) { throw ('Los informes no corresponden al inventario original: '+$key) }
        if ($entry.Type -eq 'blob') {
            if ($v.Result -notin @('VERIFIED','VERIFIED_LINK_AS_TEXT','VERIFIED_LFS_POINTER_ONLY') -or [string]$v.Bytes -cne [string]$entry.Size) { throw ('Entrada no recuperada completamente: '+$key) }
            $path=Join-Path $cleanupFolder ($key.Replace('/','\'))
            Assert-PlainPath $path
            Verify-WrittenFile $path $entry.Size $entry.Oid
            $count++
            Write-Progress -Activity 'Verificando de nuevo antes de borrar' -Status $key -PercentComplete ([int](100*$count/[Math]::Max(1,$fileCount)))
        }
        elseif ($v.Result -cne 'SUBMODULE_REFERENCE_ONLY') { throw ('Falta referencia de submodulo: '+$key) }
    }
    Write-Progress -Activity 'Verificando de nuevo antes de borrar' -Completed
    if ($count -ne $fileCount) { throw 'Faltan archivos en la recuperacion.' }
    Write-Host ('Copia completa comprobada de nuevo: '+$count+' archivos; hashes y tamanos correctos.') -ForegroundColor Green
}
function Delete-SelectedStash {
    Phase 3 'Verificacion completa de la carpeta recuperada'
    if (-not $cleanupFolder) { Set-Variable -Scope 1 -Name cleanupFolder -Value (Read-Host 'Carpeta stash_... de la recuperacion completa (Intro cancela)') }
    if (-not $cleanupFolder) { throw [OperationCanceledException]::new('Borrado cancelado.') }
    Set-Variable -Scope 1 -Name cleanupFolder -Value ([IO.Path]::GetFullPath($cleanupFolder))
    foreach ($source in @($root,$common)) {
        if ($cleanupFolder.Equals($source,[StringComparison]::OrdinalIgnoreCase) -or $cleanupFolder.StartsWith($source.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)) { throw 'La copia debe estar fuera del repositorio y de sus metadatos.' }
    }
    Verify-CleanupCopy
    $volume=Folder-Volume $cleanupFolder
    if ($volume.UniqueId -eq (Folder-Volume $root).UniqueId -or $volume.UniqueId -eq (Folder-Volume $common).UniqueId) { throw 'La copia debe estar en otro volumen antes de eliminar el stash.' }
    Set-Variable -Scope 1 -Name cleanupLog -Value (Join-Path $cleanupFolder ('cleanup_'+[DateTime]::Now.ToString('yyyyMMdd_HHmmss')+'_'+[guid]::NewGuid().ToString('N')+'.log'))
    Set-Variable -Scope 1 -Name logWriter -Value (New-TextWriter $cleanupLog)
    foreach ($cmd in $commands) { $logWriter.WriteLine($cmd) }
    $logWriter.WriteLine('Stash='+$stashHash+'; Repository='+$root+'; VerifiedCopy='+$cleanupFolder)
    $before=Stash-ListText
    $rows=@(Stash-Rows $before)
    if ($selected.Selector -and @($rows | Where-Object { $_.Selector -ceq $selected.Selector -and $_.Hash -ceq $stashHash }).Count -ne 1) { throw 'La lista de stashes ha cambiado. Vuelve a seleccionar el stash.' }
    if (-not $selected.Selector -and @($rows | Where-Object { $_.Hash -ceq $stashHash }).Count) { throw 'El stash ahora figura en la lista. Repite la seleccion.' }
    $refs=@(Backup-Refs | Where-Object { $_.Hash -ceq $stashHash })
    if (-not $selected.Selector -and -not $refs.Count) { throw 'No queda ninguna referencia reconocida que eliminar.' }
    Phase 4 'Confirmacion de borrado'
    Write-Host ('Repositorio: '+$root)
    Write-Host ('Copia verificada: '+$cleanupFolder)
    Write-Host ('Stash: '+$selected.Selector+'  '+$stashHash)
    Write-Host ('Mensaje: '+$selected.Message)
    Write-Host 'Se borraran exclusivamente estas referencias:' -ForegroundColor Yellow
    if ($selected.Selector) { Write-Host ('  '+$selected.Selector+' (una entrada de la lista)') }
    foreach ($ref in $refs) { Write-Host ('  '+$ref.Ref) }
    Write-Host 'Conserva esta carpeta de recuperacion. No se cambian ramas ni archivos del repositorio.'
    Write-Host 'Cierra otras herramientas Git durante el borrado y la posible limpieza.'
    if ($gcState.Requested) { Write-Host 'Limpieza git gc solicitada: se pedira una SEGUNDA confirmacion despues del borrado.' }
    else { Write-Host 'Limpieza Git desactivada; el espacio puede seguir ocupado.' }
    Write-Host 'Los enlaces son texto y los submodulos/LFS solo incluyen lo almacenado en el stash.'
    $confirmation='DELETE '+$stashHash
    $answer=Read-Host ('Para confirmar, escribe exactamente: '+$confirmation)
    if ($answer -cne $confirmation) { throw [OperationCanceledException]::new('Borrado no confirmado.') }
    # Releer tambien los archivos tras la confirmacion: un informe antiguo no autoriza el borrado.
    Verify-CleanupCopy
    if ((Stash-ListText) -cne $before) { throw 'La lista de stashes ha cambiado durante la confirmacion. No se borra nada.' }
    $nowRefs=@(Backup-Refs | Where-Object { $_.Hash -ceq $stashHash })
    if ((($nowRefs.Ref | Sort-Object) -join "`n") -cne (($refs.Ref | Sort-Object) -join "`n")) { throw 'Las referencias de respaldo han cambiado. No se borra nada.' }
    Set-Variable -Scope 1 -Name safetyRef -Value ('refs/git-recovery-cleanup/'+[guid]::NewGuid().ToString('N'))
    Set-Variable -Scope 1 -Name cleanupAuthorized -Value $true
    [void](Read-Git @('update-ref',$safetyRef,$stashHash,('0'*$stashHash.Length)))
    $logWriter.WriteLine('SafetyRef='+$safetyRef); $logWriter.Flush()
    if ($selected.Selector) {
        if ((Stash-ListText) -cne $before) { throw 'Cambio concurrente de stashes. Se conserva la referencia de seguridad.' }
        [void](Read-Git @('stash','drop',$selected.Selector))
        $expected=@($rows | Where-Object { $_.Selector -cne $selected.Selector } | Select-Object -ExpandProperty Hash)
        $after=@(Stash-Rows (Stash-ListText) | Select-Object -ExpandProperty Hash)
        if (($expected -join ',') -cne ($after -join ',')) { throw 'La lista final no es la esperada. Se conserva la referencia de seguridad.' }
    }
    # Una sola transaccion: si un respaldo cambio, ninguno de estos refs se elimina.
    $transaction="start`n"
    foreach ($ref in $refs) { $transaction+='delete '+$ref.Ref+' '+$stashHash+"`n" }
    $transaction+='delete '+$safetyRef+' '+$stashHash+"`nprepare`ncommit`n"
    $logWriter.WriteLine($transaction); $logWriter.Flush()
    [void](Read-Git @('update-ref','--stdin') $transaction)
    Set-Variable -Scope 1 -Name safetyRef -Value $null
    Set-Variable -Scope 1 -Name cleanupDone -Value $true
    $logWriter.WriteLine('Result=DELETED; VerifiedFiles='+$fileCount+'; Copy='+$cleanupFolder); $logWriter.Flush()
    $remaining=Read-Git @('for-each-ref',('--points-at='+$stashHash),'--format=%(refname)')
    if ($remaining.Trim()) { Write-Host ('Otras referencias conservan este objeto: '+$remaining.Trim()) -ForegroundColor Yellow }
    if (@(Stash-Rows (Stash-ListText) | Where-Object { $_.Hash -ceq $stashHash }).Count) { Write-Host 'Otra entrada del stash conserva el mismo objeto; no se ha borrado.' -ForegroundColor Yellow }
}


function Git-StorageSnapshot {
    # Medir el directorio comun real (.git, tambien con worktrees vinculados).
    # No seguir enlaces: ni duplicar datos ni medir fuera del almacenamiento Git.
    Assert-PlainPath $common
    $pending=New-Object 'System.Collections.Generic.Stack[string]'
    $pending.Push($common)
    $bytes=[decimal]0; $files=0L
    while ($pending.Count -gt 0) {
        $directory=$pending.Pop()
        foreach ($path in [IO.Directory]::EnumerateFileSystemEntries((Long-Path $directory))) {
            $attributes=[IO.File]::GetAttributes($path)
            if (($attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw ('No se puede medir sin seguir un enlace dentro del almacenamiento Git: '+$path) }
            if (($attributes -band [IO.FileAttributes]::Directory) -ne 0) { $pending.Push($path) }
            else { $bytes += [decimal]([IO.FileInfo]::new($path).Length); $files++ }
        }
    }
    if ($bytes -gt [long]::MaxValue) { throw 'El tamano Git excede el limite de medicion.' }
    $volume=Folder-Volume $common
    return [pscustomobject]@{ Time=[DateTimeOffset]::Now.ToString('o'); GitDirectory=$common; LogicalBytes=[long]$bytes; Files=$files; Volume=[string]$volume.UniqueId; FreeBytes=[long]$volume.SizeRemaining }
}
function Show-GcResult {
    if (-not $gcState.Requested) { return }
    Write-Host ('Limpieza Git: '+$gcState.Status)
    if ($gcState.Before -and $gcState.After) {
        $before=$gcState.Before; $after=$gcState.After
        $reduction=$before.LogicalBytes-$after.LogicalBytes
        $freeChange=$after.FreeBytes-$before.FreeBytes
        @(
            [pscustomobject]@{ Medida='Tamano logico Git'; Antes=('{0:N2} MiB' -f ($before.LogicalBytes/1MB)); Despues=('{0:N2} MiB' -f ($after.LogicalBytes/1MB)) },
            [pscustomobject]@{ Medida='Espacio libre unidad Git'; Antes=('{0:N2} MiB' -f ($before.FreeBytes/1MB)); Despues=('{0:N2} MiB' -f ($after.FreeBytes/1MB)) }
        ) | Format-Table -AutoSize | Out-Host
        Write-Host ('Reduccion del tamano logico Git: {0:N2} MiB ({1:N0} bytes).' -f ($reduction/1MB),$reduction)
        if ($reduction -lt 0) { Write-Host 'El almacenamiento Git ha aumentado; el reempaquetado tambien puede conservar objetos recientes.' -ForegroundColor Yellow }
        if ($before.Volume -ceq $after.Volume) {
            Write-Host ('Variacion del espacio libre de la unidad: {0:+0.00;-0.00;0.00} MiB ({1:+0;-0;0} bytes).' -f ($freeChange/1MB),$freeChange)
        }
        else { Write-Host 'El volumen ha cambiado: no se puede comparar su espacio libre.' -ForegroundColor Yellow }
        Write-Host 'El tamano logico no equivale al espacio fisico asignado. La variacion libre tambien incluye otros procesos.'
        if ($reduction -eq 0) { Write-Host 'Sin reduccion del tamano Git: otros objetos o referencias y los plazos de seguridad pueden conservar los datos.' }
    }
    elseif ($gcState.Attempted) { Write-Host 'No se ha podido calcular el espacio liberado; consulta el error de medicion en el log.' -ForegroundColor Yellow }
    if ($gcState.Error) { Write-Host ('Error de git gc: '+$gcState.Error) -ForegroundColor Red }
    if ($gcState.MeasureError) { Write-Host ('Error de medicion: '+$gcState.MeasureError) -ForegroundColor Yellow }
}
function Invoke-PostDeleteGc {
    if (-not $gcState.Requested) { return }
    if (-not $cleanupDone -or $safetyRef) { throw 'No se permite gc: el borrado del stash no se ha completado.' }
    Write-Host "`nLimpieza opcional despues de eliminar el stash" -ForegroundColor Cyan
    $gcState.Status='Pendiente de confirmacion'
    Write-Host ('Datos Git: '+$common)
    Write-Host 'Se ejecutara git gc normal sobre TODO el repositorio. Puede necesitar espacio temporal y liberar cero bytes.'
    Write-Host 'Se respetan las referencias y la configuracion de Git; no se usan --prune=now, --aggressive ni --force.'
    Write-Host 'Conserva la copia recuperada y cierra las demas herramientas Git mientras dure la limpieza.'
    try { $preview=Git-StorageSnapshot }
    catch { $gcState.Status='Omitida: no se pudo medir el almacenamiento Git'; $gcState.MeasureError=$_.Exception.Message; throw }
    Write-Host ('Tamano logico Git: {0:N2} MiB; espacio libre de la unidad: {1:N2} MiB.' -f ($preview.LogicalBytes/1MB),($preview.FreeBytes/1MB))
    $answer=Read-Host 'El stash ya se ha eliminado. Ejecutar ahora git gc? [s/N]'
    if ($answer -notmatch '^s(i|\u00ed)?$') {
        $gcState.Status='Omitida por el usuario; stash ya eliminado'
        $logWriter.WriteLine('GC=DECLINED'); $logWriter.Flush()
        return
    }
    # La espera de confirmacion no se incluye en el intervalo medido.
    try { $gcState.Before=Git-StorageSnapshot }
    catch { $gcState.Status='Omitida: fallo de la medicion previa'; $gcState.MeasureError=$_.Exception.Message; throw }
    $logWriter.WriteLine('GC BEFORE '+($gcState.Before | ConvertTo-Json -Compress)); $logWriter.Flush()
    $gcState.Confirmed=$true
    $gcState.Attempted=$true
    $gcState.Status='En ejecucion'
    Write-Host 'Ejecutando git gc. Espera a que termine; el comando puede tardar varios minutos.' -ForegroundColor Cyan
    try {
        # Una invocacion explicita, sin --auto; sin separar el proceso en segundo plano.
        [void](Read-Git @('-c','gc.autoDetach=false','gc'))
        $gcState.Succeeded=$true
        $gcState.Status='Completada'
    }
    catch {
        $gcState.Status='Fallida; el stash ya se habia eliminado y la copia recuperada se conserva'
        $gcState.Error=$_.Exception.Message
        throw
    }
    finally {
        $gcState.Confirmed=$false
        try {
            $gcState.After=Git-StorageSnapshot
            $logWriter.WriteLine('GC AFTER '+($gcState.After | ConvertTo-Json -Compress))
            if ($gcState.Before.Volume -ceq $gcState.After.Volume) {
                $logWriter.WriteLine('GC LogicalReductionBytes='+($gcState.Before.LogicalBytes-$gcState.After.LogicalBytes)+'; VolumeFreeChangeBytes='+($gcState.After.FreeBytes-$gcState.Before.FreeBytes))
            }
        }
        catch { $gcState.MeasureError=$_.Exception.Message }
        try { $logWriter.WriteLine('GC RESULT '+($gcState | ConvertTo-Json -Depth 4 -Compress)); $logWriter.Flush() }
        catch { $gcState.MeasureError='No se pudo guardar el resultado GC: '+$_.Exception.Message }
    }
}

:main do {
try {
    Phase 1 'Comprobacion del repositorio y del stash'
    $git=Get-Command git -CommandType Application -ErrorAction Stop
    $gitPath=$git.Source
    if (-not [IO.Directory]::Exists($repoInput)) { $repoInput=Read-Host ('Carpeta del repositorio (por defecto no encontrada: '+$repoInput+')') }
    if (-not [IO.Directory]::Exists($repoInput)) { throw 'Repositorio no encontrado.' }
    $repoInput=[IO.Path]::GetFullPath($repoInput)
    if ((Read-Git @('rev-parse','--is-inside-work-tree')).Trim() -ne 'true') { throw 'La carpeta elegida no es un repositorio con directorio de trabajo.' }
    $root=[IO.Path]::GetFullPath((Read-Git @('rev-parse','--show-toplevel')).Trim())
    $common=(Read-Git @('rev-parse','--git-common-dir')).Trim()
    if (-not [IO.Path]::IsPathRooted($common)) { $common=Join-Path $repoInput $common }
    $common=[IO.Path]::GetFullPath($common)
    # No permitir que una lectura dispare descargas de un clon parcial.
    $config=Read-Git @('config','--local','--list')
    if ($config -match '(?im)^(extensions\.partialclone=|remote\..*\.promisor=(?!false\s*$|no\s*$|off\s*$|0\s*$))') { throw 'Este repositorio es un clon parcial. Se detiene para evitar descargas o escrituras automaticas en el origen.' }
    if ($action -notin @('recover','list','delete')) { throw 'Modo no valido.' }
    if ($action -in @('list','delete')) {
        $items=@(Stash-Inventory)
        Show-Stashes $items
        if ($action -eq 'list') { $exitCode=0; break main }
        if (-not $items.Count) { throw 'No hay stashes ni referencias de respaldo que eliminar.' }
        if ($env:RECOVERY_STASH_EXPLICIT -eq '1') {
            if ([string]::IsNullOrWhiteSpace($stashInput) -or $stashInput.StartsWith('-')) { throw 'Identificador de stash no valido.' }
            $target=(Read-Git @('rev-parse','--verify','--end-of-options',"${stashInput}^{commit}")).Trim()
            $matchesItems=@($items | Where-Object { $_.Hash -ceq $target -and (-not $stashInput.StartsWith('stash@{') -or $_.Selector -ceq $stashInput) })
            if ($matchesItems.Count -ne 1) { throw ('Stash ambiguo o no disponible. Elige por numero sin '+$env:OPT_STASH+'.') }
            $selected=$matchesItems[0]
        }
        else {
            $choice=Read-Host 'Numero del stash que quieres eliminar (Intro cancela)'
            if (-not $choice) { throw [OperationCanceledException]::new('Borrado cancelado.') }
            $number=0
            if (-not [int]::TryParse($choice,[ref]$number) -or $number -lt 1 -or $number -gt $items.Count) { throw 'Numero de stash no valido.' }
            $selected=$items[$number-1]
        }
        $stashInput=$selected.Hash
        $env:RECOVERY_SCOPE='all'
    }
    if ([string]::IsNullOrWhiteSpace($stashInput) -or $stashInput.StartsWith('-')) { throw 'Identificador de stash no valido.' }
    $stashHash=(Read-Git @('rev-parse','--verify','--end-of-options',"${stashInput}^{commit}")).Trim()
    if ($stashHash -notmatch '^[0-9a-f]{40,64}$') { throw 'No se ha podido resolver el stash.' }
    $objectFormat=if ($stashHash.Length -eq 64) { 'sha256' } else { 'sha1' }
    $stash=Commit-Info $stashHash
    if ($stash.Parents.Count -notin @(2,3)) { throw 'El objeto no tiene la estructura esperada de un stash.' }
    $base=Commit-Info $stash.Parents[0]
    $index=Commit-Info $stash.Parents[1]
    if ($index.Parents.Count -ne 1 -or $index.Parents[0] -cne $base.Hash) { throw 'El segundo padre no es el indice de este stash. No se extrae un objeto ambiguo.' }
    $untracked=$null
    if ($stash.Parents.Count -eq 3) {
        $untracked=Commit-Info $stash.Parents[2]
        if ($untracked.Parents.Count -ne 0) { throw 'La copia de archivos sin seguimiento tiene una estructura inesperada.' }
    }
    $snapshots=New-Object 'System.Collections.Generic.List[object]'
    if ($env:RECOVERY_SCOPE -eq 'all') {
        [void]$snapshots.Add([pscustomobject]@{ Name='worktree'; Tree=$stash.Tree; Description='Version de archivos seguidos en el momento del stash' })
        [void]$snapshots.Add([pscustomobject]@{ Name='index'; Tree=$index.Tree; Description='Version preparada de archivos seguidos' })
    }
    elseif ($env:RECOVERY_SCOPE -ne 'untracked') { throw 'Alcance de recuperacion no valido.' }
    if ($untracked) { [void]$snapshots.Add([pscustomobject]@{ Name='untracked'; Tree=$untracked.Tree; Description='Archivos nuevos sin seguimiento guardados por Git' }) }
    elseif ($env:RECOVERY_SCOPE -eq 'untracked') { throw 'Este stash no tiene un tercer padre con archivos sin seguimiento.' }
    Write-Host "Repositorio: $root"
    Write-Host "Stash verificado: $stashHash"
    if ($action -eq 'recover') { Write-Host 'Se mantiene la copia original y no se modifica el repositorio.' }

    Phase 2 'Inventario y tamano sin comprimir'
    $entries=New-Object 'System.Collections.Generic.List[object]'
    $seen=New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::OrdinalIgnoreCase)
    $directories=New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::OrdinalIgnoreCase)
    $rawBytes=[decimal]0; $fileCount=0; $references=0; $links=0
    foreach ($snapshot in $snapshots) {
        $treeText=Read-Git @('ls-tree','-r','-l','-z','--full-tree',$snapshot.Tree)
        foreach ($record in ($treeText -split "`0")) {
            if (-not $record) { continue }
            if ($record -notmatch '^([0-7]{6}) (blob|commit) ([0-9a-f]{40,64}) +([0-9]+|-)\t(.+)$') { throw 'No se puede interpretar una entrada del stash.' }
            $mode=$Matches[1];$type=$Matches[2];$oid=$Matches[3];$sizeText=$Matches[4];$relative=$Matches[5]
            Check-RelativePath $relative
            if ($oid.Length -ne $stashHash.Length) { throw 'Formato de objeto no consistente con el repositorio.' }
            if (-not $seen.Add($snapshot.Name+'/'+$relative)) { throw ('Dos rutas coinciden en Windows: '+$relative) }
            $parts=($snapshot.Name+'/'+$relative).Split('/')
            for ($n=1; $n -lt $parts.Count; $n++) { [void]$directories.Add(($parts[0..($n-1)] -join '/')) }
            $size=0L
            if ($type -eq 'blob') {
                if ($mode -notin @('100644','100755','120000') -or -not [long]::TryParse($sizeText,[ref]$size)) { throw 'Tipo o tamano de archivo no valido.' }
                $rawBytes += [decimal]$size; $fileCount++
                if ($mode -eq '120000') { $links++ }
            }
            elseif ($mode -eq '160000') { $references++ }
            else { throw 'Tipo de referencia no admitido.' }
            [void]$entries.Add([pscustomobject]@{ Snapshot=$snapshot.Name; Relative=$relative; Mode=$mode; Type=$type; Oid=$oid; Size=$size })
        }
    }
    if ($rawBytes -gt [long]::MaxValue) { throw 'El inventario excede el tamano admitido.' }
    $state.Total=$fileCount
    Write-Host ('Archivos: {0}; tamano total: {1:N2} GiB' -f $fileCount,($rawBytes/1GB))
    foreach ($snapshot in $snapshots) { Write-Host ($snapshot.Name+': '+$snapshot.Description) }
    if ($links) { Write-Host ('Enlaces simbolicos guardados como archivos de texto, sin activarlos: '+$links) -ForegroundColor Yellow }
    if ($references) { Write-Host ('Submodulos: se registran '+$references+' punteros; su contenido no esta incluido en estos objetos.') -ForegroundColor Yellow }
    Write-Host 'Cada snapshot ocupa su propio espacio. Solo se recupera lo que conste en el stash.'

    if ($action -eq 'delete') { Delete-SelectedStash; Invoke-PostDeleteGc; $exitCode=0; break main }

    Phase 3 'Carpeta en otro volumen y espacio disponible'
    if (-not (Get-Command Get-Volume -ErrorAction SilentlyContinue)) { throw 'No se encuentra Get-Volume del modulo Storage. No se puede verificar que el destino sea otro volumen.' }
    $sourceVolume=Folder-Volume $root
    $objectVolume=Folder-Volume $common
    $providedDestination=-not [string]::IsNullOrWhiteSpace($destination)
    while ($true) {
        if (-not $destination) {
            try {
                Add-Type -AssemblyName System.Windows.Forms
                $dialog=New-Object System.Windows.Forms.FolderBrowserDialog
                $dialog.Description='Elige una carpeta existente en OTRO volumen local o USB. Se creara una subcarpeta nueva.'
                $dialog.ShowNewFolderButton=$true
                try {
                    if ($dialog.ShowDialog() -ne [System.Windows.Forms.DialogResult]::OK) { throw [OperationCanceledException]::new('Seleccion de destino cancelada.') }
                    $destination=$dialog.SelectedPath
                }
                finally { $dialog.Dispose() }
            }
            catch {
                if ($_.Exception -is [OperationCanceledException]) { throw }
                $destination=Read-Host 'Carpeta destino existente, en otra unidad (Intro cancela)'
                if (-not $destination) { throw [OperationCanceledException]::new('No se indico destino.') }
            }
        }
        try {
            if (-not [IO.Directory]::Exists($destination)) { throw 'La carpeta base de destino debe existir.' }
            $destination=[IO.Path]::GetFullPath($destination)
            foreach ($sourcePath in @($root,$common)) {
                if ($destination.Equals($sourcePath,[StringComparison]::OrdinalIgnoreCase) -or $destination.StartsWith($sourcePath.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)) { throw 'La carpeta de destino esta dentro del repositorio o de sus metadatos Git.' }
            }
            $volume=Folder-Volume $destination
            if ($volume.UniqueId -eq $sourceVolume.UniqueId -or $volume.UniqueId -eq $objectVolume.UniqueId) { throw 'El destino esta en el mismo volumen que el repositorio o sus objetos Git. Elige otra unidad.' }
            $cluster=[decimal]$volume.AllocationUnitSize
            $allocated=[decimal]0
            foreach ($entry in $entries) {
                if ($entry.Type -eq 'blob') {
                    if ($volume.FileSystem -eq 'FAT32' -and $entry.Size -gt 4294967295L) { throw 'Hay un archivo mayor de 4 GiB. Elige un destino NTFS o exFAT.' }
                    $allocated += [Math]::Ceiling(([decimal]$entry.Size)/$cluster)*$cluster
                }
            }
            $metadata=[decimal]($entries.Count+$directories.Count+20)*8192 + [decimal]$directories.Count*$cluster
            $reserve=[Math]::Max([double]1GB,[double](($allocated+$metadata)*[decimal]0.20))
            $required=[decimal]$allocated+$metadata+[decimal]$reserve
            if ($required -gt [long]::MaxValue) { throw 'Espacio requerido fuera de rango.' }
            if ([decimal]$volume.SizeRemaining -lt $required) { throw ('Espacio insuficiente: hacen falta {0:N2} GiB con margen; disponibles {1:N2} GiB.' -f ($required/1GB),($volume.SizeRemaining/1GB)) }
            break
        }
        catch {
            if ($providedDestination) { throw }
            Write-Host $_.Exception.Message -ForegroundColor Yellow
            $destination=$null
        }
    }
    $leaf='stash_'+$stashHash.Substring(0,8)+'_'+[guid]::NewGuid().ToString('N').Substring(0,12)
    $plannedRoot=Join-Path $destination $leaf
    Write-Host "Destino NUEVO: $plannedRoot"
    Write-Host ('Datos: {0:N2} GiB; requerido con margen: {1:N2} GiB; libre: {2:N2} GiB' -f ($rawBytes/1GB),($required/1GB),($volume.SizeRemaining/1GB))
    Write-Host 'Los archivos ya restaurados en el repositorio y los existentes en el destino no se sobrescriben.'
    $answer=Read-Host 'Crear esta copia de recuperacion y verificar sus archivos? [s/N]'
    if ($answer -notmatch '^s(i|\u00ed)?$') { throw [OperationCanceledException]::new('Recuperacion no confirmada.') }
    $fresh=Folder-Volume $destination
    if ($fresh.UniqueId -ne $volume.UniqueId -or [decimal]$fresh.SizeRemaining -lt $required) { throw 'El volumen o su espacio disponible han cambiado. Repite la comprobacion.' }
    if ([IO.Directory]::Exists($plannedRoot) -or [IO.File]::Exists($plannedRoot)) { throw 'La carpeta de recuperacion ya existe. No se reutiliza.' }
    [void][IO.Directory]::CreateDirectory((Long-Path $plannedRoot))
    $outputRoot=$plannedRoot
    Safe-Parent (Join-Path $outputRoot 'session.json')
    $logWriter=New-TextWriter (Join-Path $outputRoot 'recovery.log')
    foreach ($cmd in $commands) { $logWriter.WriteLine($cmd) }; $logWriter.Flush()
    $sessionFile=New-TextWriter (Join-Path $outputRoot 'session.json')
    try { $sessionFile.WriteLine((@{ Repository=$root; Stash=$stashHash; Base=$base.Hash; Index=$index.Hash; Scope=$env:RECOVERY_SCOPE; Destination=$outputRoot; Volume=$volume.UniqueId; Bytes=[long]$rawBytes; RequiredBytes=[long]$required; SourceUntouched=$true } | ConvertTo-Json -Depth 4)) }
    finally { $sessionFile.Dispose() }
    $plan=New-TextWriter (Join-Path $outputRoot 'planned_files.csv')
    try {
        $plan.WriteLine('Snapshot;Path;Mode;Type;GitObject;Bytes')
        foreach ($entry in $entries) { $plan.WriteLine((Csv-Line @($entry.Snapshot,$entry.Relative,$entry.Mode,$entry.Type,$entry.Oid,$entry.Size))) }
    }
    finally { $plan.Dispose() }
    $verification=New-TextWriter (Join-Path $outputRoot 'verification.csv')
    $verification.WriteLine('Snapshot;Path;GitObject;Bytes;Result'); $verification.Flush()

    Phase 4 'Extraccion binaria y verificacion'
    $batch=Start-SourceGit @('cat-file','--batch')
    $process=$batch.Process; $binary=$process.StandardOutput.BaseStream
    $timer=[Diagnostics.Stopwatch]::StartNew(); $spaceTimer=[Diagnostics.Stopwatch]::StartNew()
    try {
        $buffer=New-Object byte[] 1048576
        foreach ($entry in $entries) {
            $state.Current=$entry.Snapshot+'/'+$entry.Relative
            if ($entry.Type -ne 'blob') { $verification.WriteLine((Csv-Line @($entry.Snapshot,$entry.Relative,$entry.Oid,0,'SUBMODULE_REFERENCE_ONLY'))); $verification.Flush(); continue }
            if ($spaceTimer.ElapsedMilliseconds -gt 5000) {
                $available=Folder-Volume $outputRoot
                if ($available.UniqueId -ne $volume.UniqueId -or [decimal]$available.SizeRemaining -lt ([decimal]$entry.Size+64MB)) { throw 'El volumen ha cambiado o ya no queda espacio suficiente para el siguiente archivo. La copia parcial se conserva.' }
                $spaceTimer.Restart()
            }
            $process.StandardInput.WriteLine($entry.Oid)
            $header=Read-BatchHeader $binary
            if ($header -notmatch '^([0-9a-f]{40,64}) blob ([0-9]+)$' -or $Matches[1] -cne $entry.Oid -or [long]$Matches[2] -ne $entry.Size) { throw ('Objeto Git ausente, corrupto o inesperado: '+$entry.Oid) }
            $filePath=Join-Path $outputRoot ($entry.Snapshot+'/'+$entry.Relative)
            $full=[IO.Path]::GetFullPath($filePath)
            if (-not $full.StartsWith($outputRoot.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)) { throw 'Ruta de salida fuera de la carpeta de recuperacion.' }
            Safe-Parent $full
            $file=[IO.FileStream]::new((Long-Path $full),[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::None)
            $hash=New-BlobHasher $entry.Size
            try {
                $remaining=$entry.Size
                while ($remaining -gt 0) {
                    $want=[int][Math]::Min([long]$buffer.Length,$remaining)
                    $n=$binary.Read($buffer,0,$want)
                    if ($n -le 0) { throw 'Contenido de objeto Git incompleto.' }
                    $file.Write($buffer,0,$n)
                    [void]$hash.TransformBlock($buffer,0,$n,$buffer,0)
                    $remaining-=$n
                    if ($timer.ElapsedMilliseconds -gt 500) {
                        Write-Progress -Activity 'Recuperando archivos del stash' -Status ($state.Current+'; verificados '+$state.Verified+'/'+$fileCount) -PercentComplete ([Math]::Min(99,[int](100*$state.Verified/[Math]::Max(1,$fileCount))))
                        $timer.Restart()
                    }
                }
                if ($binary.ReadByte() -ne 10) { throw 'Final de objeto Git no valido.' }
                if ((Finish-Hash $hash) -cne $entry.Oid) { throw 'El contenido leido no coincide con el identificador Git: posible objeto corrupto.' }
                $file.Flush($true)
            }
            finally { $file.Dispose(); $hash.Dispose() }
            Write-Progress -Activity 'Verificando archivo escrito' -Status $state.Current -PercentComplete ([Math]::Min(99,[int](100*$state.Verified/[Math]::Max(1,$fileCount))))
            Verify-WrittenFile $full $entry.Size $entry.Oid
            $state.Verified++; $state.Bytes+=$entry.Size
            $result=if ($entry.Mode -eq '120000') { 'VERIFIED_LINK_AS_TEXT' } else { 'VERIFIED' }
            if ($entry.Mode -ne '120000' -and $entry.Size -le 2048) {
                $small=[Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Long-Path $full)))
                if ($small.StartsWith('version https://git-lfs.github.com/spec/v1')) { $state.LfsPointers++; $result='VERIFIED_LFS_POINTER_ONLY' }
            }
            $verification.WriteLine((Csv-Line @($entry.Snapshot,$entry.Relative,$entry.Oid,$entry.Size,$result))); $verification.Flush()
        }
        $process.StandardInput.Close()
        if (-not $process.WaitForExit(30000)) { throw 'Git no ha terminado la lectura en el tiempo esperado.' }
        $err=$batch.Errors.GetAwaiter().GetResult()
        if ($process.ExitCode -ne 0) { throw ('Git termino con un error: '+$err) }
        if ($state.Verified -ne $fileCount) { throw 'El numero de archivos verificados no coincide con el inventario.' }
        $state.Complete=$true; $exitCode=0
    }
    finally {
        Write-Progress -Activity 'Recuperando archivos del stash' -Completed
        if (-not $process.HasExited) { $process.Kill(); $process.WaitForExit() }
        try {
            $batchError=$batch.Errors.GetAwaiter().GetResult()
            if ($batchError -and $logWriter) { try { $logWriter.WriteLine($batchError); $logWriter.Flush() } catch {} }
        } catch {}
        $process.Dispose()
    }
}
catch {
    if ($_.Exception -is [OperationCanceledException]) { Write-Host $_.Exception.Message -ForegroundColor Yellow; $exitCode=0 }
    else {
        $state.Error=$_.Exception.Message
        Write-Host ('ERROR: '+$state.Error) -ForegroundColor Red
        if ($verification) { try { $verification.WriteLine((Csv-Line @('', $state.Current,'',0,('ERROR: '+$state.Error)))); $verification.Flush() } catch {} }
        if ($logWriter) { try { $logWriter.WriteLine($_.Exception.ToString()); $logWriter.Flush() } catch {} }
    }
}
finally {
    if ($verification) { try { $verification.Dispose() } catch { $state.Complete=$false; $exitCode=1; $state.Error='No se pudo cerrar el informe: '+$_.Exception.Message } }
    if ($logWriter) { try { $logWriter.Dispose() } catch { $state.Complete=$false; $exitCode=1; $state.Error='No se pudo cerrar el log: '+$_.Exception.Message } }
    Phase 5 'Resultado'
    if ($action -ne 'recover') {
        if ($action -eq 'list') { Write-Host 'Consulta terminada. No se han modificado stashes ni referencias.' }
        elseif ($cleanupDone) { Write-Host 'Stash seleccionado y referencias de respaldo indicadas eliminados. Copia recuperada conservada.' -ForegroundColor Green }
        else { Write-Host 'Borrado no completado. Revisa el error o la cancelacion anterior.' -ForegroundColor Yellow }
        if ($safetyRef) { Write-Host ('Referencia de seguridad de esta operacion (comprueba si existe): '+$safetyRef) -ForegroundColor Yellow }
        if ($cleanupLog) { Write-Host ('Log: '+$cleanupLog) }
        if ($state.Error) { Write-Host ('Detalle: '+$state.Error) -ForegroundColor Red }
        Show-GcResult
        if (-not $gcState.Attempted) { Write-Host 'No se ha ejecutado limpieza de objetos.' }
        Write-Host 'No se ha vaciado la lista de otros stashes.'
    }
    else {
    if ($state.Complete) { Write-Host 'Copia completada y todos los archivos almacenados seleccionados verificados.' -ForegroundColor Green }
    elseif ($outputRoot) { Write-Host 'COPIA INCOMPLETA: conserva los archivos ya extraidos y revisa los informes. No reemplaces tu repositorio con una copia parcial.' -ForegroundColor Yellow }
    else { Write-Host 'No se ha creado ninguna copia de archivos.' }
    if ($state.LfsPointers) { Write-Host ('Punteros Git LFS recuperados: '+$state.LfsPointers+'. Son referencias; los datos LFS no forman parte del blob guardado.') -ForegroundColor Yellow }
    Write-Host ('Archivos verificados: '+$state.Verified+' / '+$state.Total)
    Write-Host 'El repositorio original y el stash no se han modificado ni eliminado.'
    if ($outputRoot) {
        Write-Host ('Carpeta de recuperacion: '+$outputRoot)
        try {
            $summary=New-TextWriter (Join-Path $outputRoot 'recovery_summary.txt')
            try {
                $summary.WriteLine('Complete='+$state.Complete)
                $summary.WriteLine('Stash='+$stashHash)
                $summary.WriteLine('VerifiedFiles='+$state.Verified+'/'+$state.Total)
                $summary.WriteLine('VerifiedBytes='+$state.Bytes)
                $summary.WriteLine('LfsPointersOnly='+$state.LfsPointers)
                $summary.WriteLine('SourceRepository='+$root)
                $summary.WriteLine('Error='+$state.Error)
                $summary.WriteLine('No se ha aplicado ni borrado el stash. Las copias worktree/index/untracked son snapshots separados.')
                $summary.WriteLine('Los textos se recuperan como estan almacenados en Git, sin filtros de checkout; pueden tener finales LF.')
                $summary.WriteLine('Los repositorios anidados ignorados al guardar el stash no estan incluidos.')
                $summary.WriteLine('Los enlaces se guardan como texto. Los punteros de submodulos no incluyen sus archivos. Solo se recupera contenido presente en el stash.')
            }
            finally { $summary.Dispose() }
        }
        catch { Write-Host 'No se pudo escribir el resumen; revisa el espacio del destino.' -ForegroundColor Yellow }
    }
    }
}
} while ($false)
exit $exitCode
