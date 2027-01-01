@echo off
setlocal EnableExtensions DisableDelayedExpansion
set "PY="
for /d %%D in ("%LOCALAPPDATA%\Programs\Python\Python3*") do if exist "%%~fD\python.exe" set "PY=%%~fD\python.exe"
if not defined PY set "PY=py.exe"
"%PY%" -I -X utf8 -c "import sys; f=sys.argv.pop(1); exec(compile(open(f,encoding='utf-8-sig').read().split('# BEGIN_PYTHON'+chr(10),1)[1],f,'exec'))" "%~f0" "%~1" "%~2"
set "RC=%errorlevel%"
if "%~1"=="" pause
exit /b %RC%
# BEGIN_PYTHON
# Windows / Git / Python 3.9+ / TortoiseSVN. Only local SVN operations.
import sys, os, pathlib, sqlite3, subprocess, ctypes as c, stat, contextlib, json, tempfile
Path=pathlib.Path
mode,folder=sys.argv[1:]
HELP="""git_to_svn.bat [opcion] [carpeta raiz comun de Git y SVN]
  --preview   Resumen sin cambios (predeterminado).
  --check     Lista diferencias de seguimiento y exclusiones. Codigo 2 si pendientes.
  --add       Solo prepara altas de archivos del indice Git.
  --ignore    Ajusta svn:ignore en carpetas SVN existentes.
  --sync      Altas, bajas conocidas y exclusiones. Conserva los archivos locales.
  --help      Muestra esta ayuda. Codigo 1 si hay errores.
Requiere Git, Python 3.9+ y TortoiseSVN (misma arquitectura).
Las altas usan el contenido del disco. Las bajas se detectan desde la primera
ejecucion de --sync o --add en esta copia. Los archivos exclusivos de SVN se
informan y se conservan. Se mantienen los directorios vacios y las reglas ajenas.
Las exclusiones reflejan nombres ignorados actualmente por Git, no patrones futuros.
Ejecutar otra vez al cambiar archivos o reglas. No hace commit, update ni push.
--check compara rutas, no el contenido. Revisa las modificaciones en TortoiseSVN."""
def check(ok,msg):
    if not ok: raise RuntimeError(msg)
def git(*args):
    return subprocess.check_output(['git','--no-optional-locks',*args]).decode('utf-8')
def inspect():
    with contextlib.closing(sqlite3.connect(wc.as_uri()+'?mode=ro',uri=True)) as db:
        check(not db.execute('select 1 from wc_lock').fetchone(),'SVN ocupado. Cierra las operaciones pendientes.')
        check(not db.execute('select 1 from actual_node where conflict_data is not null').fetchone(),'Resuelve los conflictos SVN.')
        url,base=db.execute("select r.root,n.repos_path from nodes n join repository r on n.repos_id=r.id where n.local_relpath='' and n.op_depth=0").fetchone()
        nodes={}
        for path,kind,state in db.execute('select local_relpath,kind,presence from nodes order by op_depth'):
            nodes[path.casefold()]=(path,kind,state)
        return url.rstrip('/')+'/'+base,nodes

def validate(path):
    f=Path(path)
    check(f.parts and not f.anchor and f.as_posix()==path and ':' not in path and
          not {'..','.git','.svn'}.intersection(x.casefold() for x in f.parts),'Ruta excluida: '+path)
    for q in reversed([f,*f.parents]):
        if q==Path('.') or q in seen: continue
        try: attrs=q.lstat().st_file_attributes
        except FileNotFoundError: continue
        check(not attrs & stat.FILE_ATTRIBUTE_REPARSE_POINT,'Enlace o punto de montaje: '+str(q))
        if q.is_dir(): check(not (q/'.svn').exists() and not (q/'.git').exists(),'Repositorio anidado: '+str(q))
        seen.add(q)
    return f

def index():
    files=set()
    for entry in git('ls-files','--stage','-z').split('\0'):
        if not entry: continue
        meta,path=entry.split('\t',1)
        perm,oid,stage=meta.split()
        check(stage=='0' and perm in ('100644','100755'),'Conflicto, enlace o submodulo: '+path)
        f=validate(path)
        check(f.is_file(),'Falta el archivo local. Revisa git status: '+path)
        files.add(path)
    check(len({x.casefold() for x in files})==len(files),'Rutas duplicadas en Windows')
    return files

def plan(files,nodes,known):
    active={path for path,kind,state in nodes.values() if kind=='file' and state=='normal'}
    dirs={path for path,kind,state in nodes.values() if kind=='dir' and state=='normal'}
    required=set()
    for path in files:
        f=Path(path)
        for q in (f,*f.parents):
            if q==Path('.'): continue
            key=q.as_posix()
            kind='file' if q==f else 'dir'
            if kind=='dir': required.add(key)
            item=nodes.get(key.casefold())
            if item and item[2]!='not-present':
                check(item==(key,kind,'normal'),'Revisar baja pendiente, estado o mayusculas SVN: '+key)
    removed=(active-files)&known
    for path in removed:
        check(not validate(path).is_dir(),'Se ha convertido en directorio: '+path)
    return files-active,removed,active-files-removed,dirs,required

def exclusions(dirs):
    # Ask Git, so nested rules, negations and global ignores follow Git semantics.
    wanted={'':{'.git'}}
    skipped={}
    for item in git('ls-files','-oi','--directory','--exclude-standard','-z').split('\0'):
        if not item: continue
        f=Path(item.rstrip('/'))
        if f.parts[0].lower() in ('.svn','.git'): continue
        parent='' if f.parent==Path('.') else f.parent.as_posix()
        if parent not in dirs or f.name.strip()!=f.name:
            q=f.parent
            while q.parent!=Path('.') and q.parent.as_posix() not in dirs: q=q.parent
            key=q.as_posix()
            skipped[key]=skipped.get(key,0)+1
            continue
        # Escape literal bracket for SVN glob matching.
        wanted.setdefault(parent,set()).add(f.name.replace('[','[[]'))
    return wanted,skipped

@contextlib.contextmanager
def client():
    # API oficial de Subversion incluida con TortoiseSVN. Solo agrega rutas explicitas.
    dll=Path(os.environ['ProgramFiles'])/'TortoiseSVN'/'bin'
    check((dll/'libsvn_tsvn.dll').is_file(),'Instala TortoiseSVN en su ruta predeterminada.')
    keep=os.add_dll_directory(str(dll))
    apr=c.CDLL(str(dll/'libapr_tsvn.dll'))
    svn=c.CDLL(str(dll/'libsvn_tsvn.dll'))
    P,I=c.c_void_p,c.c_int
    def call(fn,types,*args):
        fn.argtypes=types
        fn.restype=P
        err=fn(*args)
        if err:
            msg=c.c_char_p.from_address(err+c.sizeof(P)).value
            raise RuntimeError('SVN %d: %s'%(I.from_address(err).value,(msg or b'Error SVN').decode('utf8','replace')))
    check(apr.apr_initialize()==0,'Error APR')
    pool=P()
    try:
        call(svn.svn_dso_initialize2,[])
        check(apr.apr_pool_create_ex(c.byref(pool),None,None,None)==0,'Error pool')
        ctx=P()
        call(svn.svn_client_create_context2,[P,P,P],c.byref(ctx),None,pool)
        tmp=P()
        check(apr.apr_pool_create_ex(c.byref(tmp),pool,None,None)==0,'Error pool temporal')
        wctx=P()
        call(svn.svn_wc_context_create,[P,P,P,P],c.byref(wctx),None,pool,tmp)
        apr.apr_array_make.restype=P
        apr.apr_array_make.argtypes=[P,I,I]
        apr.apr_array_push.restype=P
        apr.apr_array_push.argtypes=[P]
        svn.svn_string_create.restype=P
        svn.svn_string_create.argtypes=[c.c_char_p,P]
        def op(action,path,value=None):
            apr.apr_pool_clear(tmp)
            data=(root/path).as_posix().encode()
            if action=='get':
                prop=P()
                call(svn.svn_wc_prop_get2,[P,P,c.c_char_p,c.c_char_p,P,P],
                     c.byref(prop),wctx,data,b'svn:ignore',tmp,tmp)
                return c.cast(prop,c.POINTER(c.c_char_p))[0].decode() if prop else ''
            if action=='add':
                call(svn.svn_client_add5,[c.c_char_p,I,I,I,I,I,P,P],data,0,0,1,1,1,ctx,tmp)
                return
            arr=apr.apr_array_make(tmp,1,c.sizeof(P))
            slot=c.c_char_p.from_address(apr.apr_array_push(arr))
            slot.value=data
            if action=='remove':
                # keep_local=1. Never delete working files or directories.
                call(svn.svn_client_delete4,[P,I,I,P,P,P,P,P],arr,0,1,None,None,None,ctx,tmp)
            elif action=='set':
                prop=svn.svn_string_create(value.encode(),tmp) if value else None
                call(svn.svn_client_propset_local,[c.c_char_p,P,P,I,I,P,P,P],
                     b'svn:ignore',prop,arr,0,0,None,ctx,tmp)
        yield op
    finally:
        if pool: apr.apr_pool_destroy(pool)
        apr.apr_terminate()

def rules(op,dirs,old,wanted):
    changes={}
    managed={}
    for folder in sorted(set(old)|set(wanted)):
        if folder and folder not in dirs: continue
        if folder:
            validate(folder)
            if folder in existing_dirs and not Path(folder).is_dir():
                if folder in old: managed[folder]=old[folder]
                continue
        current=op('get',folder) if folder in existing_dirs else ''
        previous=set(old.get(folder,[]))
        lines=current.splitlines()
        desired=wanted.get(folder,set())
        keep=[x for x in lines if x not in previous or x in desired]
        extra=sorted(desired-set(keep))
        owned=(previous&desired&set(keep))|set(extra)
        if owned: managed[folder]=sorted(owned)
        if keep+extra!=lines:
            changes[folder]=(current,''.join(x+'\n' for x in keep+extra))
    return managed,changes

def save():
    with tempfile.NamedTemporaryFile(mode='w',encoding='utf8',dir=state.parent,delete=False) as out:
        json.dump(record,out,ensure_ascii=False,indent=1)
    os.replace(out.name,state)

def main():
    global wc,root,seen,state,record,existing_dirs
    if mode in ('--help','-h','/?'):
        print(HELP)
        return 0
    check(mode in ('','--preview','--check','--add','--ignore','--sync'),'Usa --help.')
    if folder: os.chdir(folder)
    root=Path.cwd().resolve()
    wc=root/'.svn'/'wc.db'
    check(wc.is_file() and Path(git('rev-parse','--show-toplevel').rstrip()).resolve()==root,'Selecciona la raiz comun de Git y SVN.')
    seen=set()
    files=index()
    if subprocess.run(['git','check-ignore','-q','.svn/wc.db']).returncode!=0:
        print('AVISO: incluye /.svn/ en el .gitignore del proyecto antes de usar git add .')
    url,nodes=inspect()
    state=Path(git('rev-parse','--absolute-git-dir').strip())/'git-to-svn-v2.json'
    record=json.loads(state.read_text(encoding='utf8')) if state.exists() else {'url':url}
    check(record['url']==url,'El destino SVN ha cambiado. Revisa '+str(state))
    known=set(record.get('files',[]))
    add,remove,other,existing_dirs,required=plan(files,nodes,known)
    doadd=mode in ('--add','--sync')
    doignore=mode in ('--ignore','--sync')
    dirs=existing_dirs if mode=='--ignore' else existing_dirs|required
    wanted,skip=exclusions(dirs)
    with client() as op:
        managed,changes=rules(op,dirs,record.get('ignores',{}),wanted)
        print('Proyecto:',root,'\nDestino SVN:',url)
        print('Git:',len(files),'| Altas:',len(add),'| Bajas conocidas:',len(remove),
              '| Exclusivos SVN:',len(other),'| Carpetas con cambios svn:ignore:',len(changes))
        if skip:
            print('Ignorados sin padre SVN aplicable o nombre incompatible:',sum(skip.values()))
            for d,n in list(sorted(skip.items()))[:10]: print(' ',d,n)
        if 'files' not in record: print('Primera ejecucion: --sync o --add registrara la lista inicial para futuras bajas.')
        for symbol,items in [('+',add),('-',remove),('Solo SVN',other),('svn:ignore',changes)]:
            for path in sorted(items)[:None if mode=='--check' or symbol=='-' else 8]:
                print(symbol,path or '.')
                if mode=='--check' and symbol=='svn:ignore':
                    a,b=changes[path]
                    for line in sorted(set(a.splitlines())^set(b.splitlines())):
                        print('  +' if line in b.splitlines() else '  -',line)
        if mode=='--check': return 2 if add or remove or changes or other else 0
        if not (doadd or doignore):
            print('Vista previa. Sin cambios. Usa --help para ver las opciones.')
            return 0
        drop=remove if mode=='--sync' else set()
        print('Preparar:',len(add) if doadd else 0,'altas,',len(drop),'bajas,',
              len(changes) if doignore else 0,'propiedades. Sin commit. Se conserva el contenido local.')
        if other: print('Los exclusivos SVN no se tocan. Revisa los ausentes antes del commit.')
        if not drop and not (doadd and add) and not (doignore and changes) and (not doadd or files<=known):
            print('Nada pendiente para esta opcion.')
            return 0
        if input('Escribe SI para continuar: ').strip()!='SI': return 1
        seen.clear()
        check(index()==files and inspect()==(url,nodes),'Cambio concurrente. Repite la comprobacion.')
        if doadd:
            for i,path in enumerate(sorted(add),1):
                if i%100==0: print('Altas:',i,'/',len(add),flush=True)
                op('add',path)
            record['files']=sorted(files|(known&remove))
            save()
        if doignore:
            for foldername,(before,after) in changes.items():
                check(op('get',foldername)==before,'Cambio de propiedad: '+foldername)
                op('set',foldername,after)
                check(op('get',foldername)==after,'No se pudo verificar svn:ignore '+foldername)
            record['ignores']=managed
            save()
        for path in sorted(drop):
            op('remove',path)
        left,obsolete,*_=plan(files,inspect()[1],set(record.get('files',[])))
        check(not doadd or not left,'Quedan altas pendientes')
        check(not drop or not obsolete,'Quedan bajas pendientes')

        print('Verificado. Revisa TortoiseSVN > Check for modifications antes de confirmar.')
    return 0

try:
    sys.exit(main())
except Exception as exc:
    print('ERROR:',exc,'\nPuede haber cambios parciales. Revisa el estado antes de reintentar.',file=sys.stderr)
    sys.exit(1)

