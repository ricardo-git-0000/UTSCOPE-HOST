function [result] = UT_GetPRF()
%
% [result] = UT_GetPRF ()
% =======================
%
% Devuelve el valor de la frecuencia PRF configurado en un canal.
% Este parámetro se configura con la función UT_SetPRF().
% 
% Parámetros de salida:
%
%    (result): (Hz) Frecuencia de repetición de pulsos.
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
    result = calllib(nlib,'UT_GetPRF');
    if result < 0
        errordlg(['   UT_GetPRF error: ' int2str(result)]);
    end    
end 