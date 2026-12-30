function [result] = UT_SetHWGateThresholdValue (id_gate, data, id_vch)
%
% [result] = UT_SetHWGateThresholdValue (id_gate, data, id_vch)
% =============================================================
%
% Configura el umbral de una puerta.
%                       
% Parámetros de entrada:
%
%    (data):     (%) Umbral de la puerta, tanto por ciento de altura en pantalla.
%                El rango depende del modo de adquisición configurado con la función UT_SetAcqMode()
%                - Si el modo de adquisición es VIDEO (Ver UT_GetAcqMode())
%                Rango -> [0 % .. 100 %], en pasos de 0.1 %
%                - Si el modo de adquisición es RADIOFRECUENCIA (Ver UT_GetAcqMode())
%                Rango -> [-50 % .. 50 %], en pasos de 0.1 %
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
    result = calllib(nlib,'UT_SetHWGateThresholdValue', id_gate, data, id_vch);
    if result < 0
        errordlg(['   UT_SetHWGateThresholdValue error: ' int2str(result)]);
    end    
end 