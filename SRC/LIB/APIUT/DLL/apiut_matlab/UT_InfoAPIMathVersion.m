function [result] = UT_InfoAPIMathVersion()
%
% [result] = UT_InfoAPIMathVersion ()
% ===================================
%
% Devuelve la versión de la interfaz de librería matemática.
%                 
% Parametros de salida:
%
%    (result): Versión de la interfaz de librería matemática.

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
    result = repmat([' '], 1, 255);
    [error result] = calllib(nlib,'UT_InfoAPIMathVersion', result, 255);
    if error < 0
        errordlg(['   UT_InfoAPIMathVersion error: ' int2str(error)]);
    end    
end 
