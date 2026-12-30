function [result] = UT_GetScanLinesAuxiliar()
%
% [result] = UT_GetScanLinesTrigger ()
% ====================================
%
% Devuelve el número de líneas del barrido en la dirección en la que se realiza el disparo.
%
% Parámetros de salida:
%
%    (result): Número de líneas del barrido en la dirección en la que se realiza el disparo. 
%              Ver códigos de error.

nlib = 'apiut';
matlab_type = computer;
if strcmp(matlab_type,'PCWIN64') == 1
    nlib = [nlib '_x64'];
else
    nlib = [nlib '_x86'];
end
result = libisloaded (nlib);

if result ~= 1
    errordlg(['   Error: "' nlib '" library was not loaded']);    
else
    result = calllib(nlib,'UT_GetScanLinesAuxiliar');
    if result < 0
        errordlg(['   UT_GetScanLinesAuxiliar error: ' int2str(result)]);
    end    
end 