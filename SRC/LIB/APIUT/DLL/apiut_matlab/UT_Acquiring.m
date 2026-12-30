function [error] = UT_Acquiring()
%
% [error] = UT_Acquiring ()
% =========================
%
% Comprueba si el equipo está en el modo de adquisición de datos.
%
% Parámetros de salida:
%
%    (error): Ver códigos de error.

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
    error = calllib(nlib,'UT_Acquiring');
    if error < 0
        errordlg(['   UT_Acquiring error: ' int2str(error)]);
    end    
end 