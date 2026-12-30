function [result] = UT_GetDownSamplingFactor (id_vch)
%
% [result] = UT_GetDownSamplingFactor (id_vch)
% ============================================
%
% Devuelve el factor de diezmado configurado en un canal. 
% Frecuencia de Muestreo = 100 MHz / Factor de diezmado
% Este parámetro se configura con la función UT_SetSamplingFrequency().
% 
% Parámetros de entrada:
%
%    (id_vch):  Identificador del canal virtual.
%               - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%               - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                 Ver UT_GetSelectedVirtualChannel()
% 
% Parámetros de salida:
%
%    (result): Factor de diezmado.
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
    result = calllib(nlib,'UT_GetDownSamplingFactor', id_vch);
    if result < 0
        errordlg(['   UT_GetDownSamplingFactor error: ' int2str(result)]);
    end    
end 