# Extraer una librería existente con Git Subtree y TortoiseGit

El proyecto sigue conteniendo todos los archivos de la librería. La rama extraída tiene los archivos en su raíz y un historial filtrado por carpeta. Los identificadores de esos commits pueden cambiar. El historial previo de UTSCOPE se conserva.

## 1. Preparar una librería nueva

1. Coloca `git_subtree.bat` en la raíz del proyecto. Abre PowerShell allí. Usa Git para Windows con Subtree y Windows PowerShell. Este procedimiento presupone GitHub por HTTPS, `origin/master` para el proyecto y `master` para la librería.
2. En TortoiseGit, revisa los cambios y completa la publicación anterior del proyecto. El BAT exige que el commit local coincida con el de GitHub al comenzar. Revisa también los archivos ignorados. Solo se extrae lo versionado bajo la ruta indicada, sin seguir automáticamente rutas antiguas si moviste la carpeta.
3. Revisa el historial de la carpeta antes de compartirlo. Los archivos eliminados en el pasado y los mensajes originales pueden quedar visibles. Crea en GitHub un repositorio privado vacío, sin README, licencia ni .gitignore.
4. Ejecuta el BAT una sola vez. Sustituye WinControl y la URL por los de la nueva librería. Si WinControl ya está preparada, pasa al paso 2 de esta guía.

```powershell
.\git_subtree.bat WinControl https://github.com/ricardo-git-0000/WinControl.git
```

Por defecto busca `SRC/LIB/WinControl`. Para otra carpeta, indica como tercer argumento su ruta relativa a la raíz, respetando las mayúsculas.

```powershell
.\git_subtree.bat MiLib https://github.com/MI_USUARIO/MiLib.git "Componentes/Mi libreria"
```

El BAT registra el remoto, crea la rama local, integra el historial y compara los árboles de archivos. Guarda la referencia inicial en el directorio interno de Git mediante `git rev-parse --git-path subtree-WinControl.json`. No realiza push. Si falla después de crear una rama, revisa el log antes de repetir. No borres ramas ni fuerces un push para resolverlo.

### Equivalente manual, solo si no utilizaste el BAT

En TortoiseGit → Settings → Git → Remote añade `lib-WinControl` con la URL del repositorio vacío. Anota el resultado de la primera consulta y ejecuta lo siguiente desde la raíz.

```powershell
git ls-remote origin refs/heads/master
git subtree split --prefix=SRC/LIB/WinControl --branch=split-WinControl --rejoin
git diff --exit-code HEAD:SRC/LIB/WinControl split-WinControl
git diff --exit-code HEAD^1 HEAD
```

Ambas comparaciones deben terminar sin diferencias. La opción manual no genera el JSON de comprobación.

## 2. Publicar exclusivamente la librería

En la raíz abre TortoiseGit → Push. Comprueba los campos después de seleccionar el destino.

| Campo | Valor para WinControl |
|---|---|
| Destination → Remote | lib-WinControl |
| Local | split-WinControl |
| Remote (rama) | master |
| All branches, Tags, Force, Set upstream | Desmarcados |

Confirma una sola vez. Guarda el texto de la ventana de progreso con el comando y la hora. Evita cualquier segundo push hasta terminar las comprobaciones. Es normal que el proyecto figure dos commits por delante si se añadió un commit extraído y otro de integración.

## 3. Comprobar si también cambió UTSCOPE

Ejecuta inmediatamente y repite unos dos minutos después, sin hacer otras publicaciones entre ambas lecturas.

```powershell
.\git_subtree.bat WinControl --check
```

El BAT consulta GitHub directamente. El resultado esperado es que la librería coincida con el split y que el proyecto remoto siga en el commit inicial. Código 0 indica ese resultado, 1 indica comprobación incompleta o error y 2 indica que la librería coincide pero origin cambió. Esta comparación sirve para la publicación inicial, no para revisiones futuras.

Si realizaste el procedimiento manual, utiliza estas consultas.

```powershell
git rev-parse split-WinControl
git ls-remote lib-WinControl refs/heads/master
git ls-remote origin refs/heads/master
git reflog show -3 --date=iso origin/master
git reflog show -3 --date=iso lib-WinControl/master
```

Los dos primeros identificadores deben coincidir. Compara el tercero con el valor anterior a la integración. Si origin cambió, revisa la ventana de progreso y los reflogs. Un cambio remoto por sí solo no identifica qué programa lo causó.

## 4. Publicar el proyecto por separado

Una vez terminada la prueba, si origin sigue igual, abre TortoiseGit → Push y cambia el destino a `origin`, la rama local a `master` y la remota a `master`. Mantén las demás opciones desmarcadas. Si origin cambió, revisa primero las diferencias. Los archivos sin seguimiento, incluidos scripts y documentos nuevos, requieren su propio commit para quedar publicados.

## 5. Trabajo diario

Haz commit y push del proyecto normalmente. La rama inicial split-WinControl no se actualiza sola. Para compartir cambios posteriores ya confirmados desde master usa el primer comando. Para recibir cambios de la librería con el árbol limpio usa el segundo cuando corresponda.

```powershell
git subtree push --prefix=SRC/LIB/WinControl lib-WinControl master
git subtree pull --prefix=SRC/LIB/WinControl lib-WinControl master
```

Mantén el historial completo, sin --squash. Si el push se rechaza por divergencia, revisa los cambios remotos antes de integrarlos. Tras un pull, valida la compilación y publica el proyecto cuando proceda.

En otro ordenador el clon de UTSCOPE ya trae las fuentes. Para volver a sincronizar añade el remoto de la librería en Settings → Git → Remote. No repitas la extracción inicial.
