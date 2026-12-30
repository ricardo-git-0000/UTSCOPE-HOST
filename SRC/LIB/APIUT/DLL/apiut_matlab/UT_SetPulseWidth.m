function [result] = UT_SetPulseWidth(data, id_vch)
%
% [result] = UT_SetPulseWidth (data, id_vch)
% ==========================================
%
% Configura el ancho del pulso de excitación.
%  
% Parámetros de entrada:
%
%    (data):    (ns) Ancho del pulso de excitación.
%               Rango -> [UT_RangeMinPulseWidth() .. UT_RangeMaxPulseWidth().], en pasos de 5 ns
%
%    (id_vch):  Identificador del canal virtual.
%               - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%               - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                 Ver UT_GetSelectedVirtualChannel()
% 
% Parámetros de salida:
%
%    (result): Ver códigos de error.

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
    result = calllib(nlib,'UT_SetPulseWidth', data, id_vch);
    if result < 0
        errordlg(['   UT_SetPulseWidth error: ' int2str(result)]);
    end    
end 