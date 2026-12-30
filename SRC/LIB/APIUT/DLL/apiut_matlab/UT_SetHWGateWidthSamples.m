function [result] = UT_SetHWGateWidthSamples (id_gate, data, id_vch)
%
% [result] = UT_SetHWGateWidthSamples (id_gate, data, id_vch)
% ===========================================================
%
% Configura el número de muestras correspondiente al ancho de una puerta.
%                       
% Parámetros de entrada:
%
%    (data):     Número de muestras correspondiente al ancho de la puerta.
%
%    (id_vch):   Identificador del canal virtual.
%                - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%                - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                  Ver UT_GetSelectedVirtualChannel()
% 
%    (id_gate):  Identificador de la puerta.
%                Rango ->[0 .. (Nº de puertas del equipo - 1)] Ver UT_RangeHWGatesNumber().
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
    result = calllib(nlib,'UT_SetHWGateWidthSamples', id_gate, data, id_vch);
    if result < 0
        errordlg(['   UT_SetHWGateWidthSamples  error: ' int2str(result)]);
    end    
end 