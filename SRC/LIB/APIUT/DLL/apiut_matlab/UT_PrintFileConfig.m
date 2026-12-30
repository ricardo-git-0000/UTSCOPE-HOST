function [error] = UT_PrintFileConfig (file)
%
% [error] = UT_LoadFileConfig (file)
% ==================================================
%
% Imprime en un archivo texto la configuración cargada actualmente en el equipo.
%
% Parámetros de entrada:
%
%    (file):  Cadena de caracteres con el nombre del fichero texto que se crea con la configuración del equipo.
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
    [error] = calllib(nlib, 'UT_PrintFileConfig', file);
    if error < 0
        errordlg(['   UT_PrintFileConfig error: ' int2str(error)]);
    end
end