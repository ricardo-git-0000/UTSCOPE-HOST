function [error] = UT_LoadFileConfig (file)
%
% [error] = UT_LoadFileConfig (file)
% ==================================
%
% Carga en el sistema una configuración que ha sido guardada previamente con la función ST_SaveConfig().
%
% Parámetros de entrada:
%
%    (file):  Cadena de caracteres con el nombre del fichero de configuración que se desea cargar en el equipo.
%
% Parámetros de salida:
%
%    (error): Ver códigos de error

nlib = 'apiut';
matlab_type = computer;
if strcmp(matlab_type,'PCWIN64') == 1
    nlib = [nlib '_x64'];
else
    nlib = [nlib '_x86'];
end
error = libisloaded (nlib);

if error ~= 1
    errordlg(['   Error: "' nlib '" library was not loaded']);    
else
    [error] = calllib(nlib, 'UT_LoadFileConfig', file);
    if error < 0
        errordlg(['   UT_LoadFileConfig error: ' int2str(error)]);
    end
end