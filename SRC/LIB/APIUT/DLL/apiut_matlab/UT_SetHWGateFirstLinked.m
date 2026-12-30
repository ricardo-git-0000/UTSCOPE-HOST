function [result] = UT_SetHWGateFirstLinked (id_gate, data, id_vch)
%
% [result] = UT_SetHWGateFirstLinked (id_gate, data, id_vch)
% ==========================================================
%
% Liga o desliga una puerta de detección hardware a la primera puerta hardware.
% Cuando una puerta está ligada a la primera puerta, el inicio de la puerta será el inicio configurado con 
% la función UT_SetHWGateStart…(), pero a partir del pico o del flanco detectado por la primera puerta.
%                       
% Parámetros de entrada:
%
%    (data):     0 -> La puerta está ligada a la primera.
%                1 -> La puerta es independiente, no está ligada.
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
    result = calllib(nlib,'UT_SetHWGateFirstLinked', id_gate, data, id_vch);
    if result < 0
        errordlg(['   UT_SetHWGateFirstLinked  error: ' int2str(result)]);
    end    
end 