function [error] = UT_SaveFileConfig (file)
%
% [error] = UT_SaveFileConfig (file)
% ==================================================
%
% Guarda la configuración actual del equipo en un archivo.
% Esta configuración puede ser cargada posteriormente con la función UT_LoadConfig().
%
% Parámetros de entrada:
%
%    (file):  Cadena de caracteres con el nombre del fichero donde se guarda la configuración del equipo.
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
    [error] = calllib(nlib, 'UT_SaveFileConfig', file);
    if error < 0
        errordlg(['   UT_SaveFileConfig error: ' int2str(error)]);
    end
end