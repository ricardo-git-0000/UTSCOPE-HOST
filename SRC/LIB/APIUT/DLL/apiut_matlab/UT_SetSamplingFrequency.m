function [result] = UT_SetSamplingFrequency(data, id_vch)
%
% [result] = UT_SetSamplingFrequency (data, id_vch)
% =================================================
%
% Configura la frecuencia de muestreo para la adquisición.
% 
% Parámetros de entrada:
%
%    (data):    (D) El valor del parámetro es el factor de diezmado (D).
%               Frecuencia de Muestreo = 100 MHz / D                    
%               Rango -> [1 .. 16], en pasos de 1. Ver UT_RangeMinDecimationFactor() y UT_RangeMaxDecimationFactor().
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
    result = calllib(nlib,'UT_SetSamplingFrequency', data, id_vch);
    if result < 0
        errordlg(['   UT_SetSamplingFrequency error: ' int2str(result)]);
    end    
end 