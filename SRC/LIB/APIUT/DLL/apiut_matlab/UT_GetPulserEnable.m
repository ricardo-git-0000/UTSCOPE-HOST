function [result] = UT_GetPulserEnable()
%
% [result] = UT_GetPulserEnable ()
% ================================
%
% Devuelve el valor de configuración de la habilitación del pulser. 
% Este parámetro se configura con la función UT_SetPulserEnable().
% 
% Parámetros de salida:
%
%    (result): 0 -> El pulser está deshabilitado.
% 			      1 -> El pulser está habilitado.
%              (Ver códigos de error).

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
    result = calllib(nlib,'UT_GetPulserEnable');
    if result < 0
        errordlg(['   UT_GetPulserEnable error: ' int2str(result)]);
    end    
end 