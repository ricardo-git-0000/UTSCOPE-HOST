function [result] = UT_GetHWGateStartDistance (id_gate, id_vch)
%
% [result] = UT_GetHWGateStartDistance  (id_gate, id_vch)
% =======================================================
%
% Devuelve la distancia configurada desde el inicio de la adquisición hasta el inicio de una puerta. 
% Este parámetro se configura con la función UT_SetHWGatetStartDistance().
% 
% Parámetros de entrada:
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
%    (result): (mm) Distancia de inicio de la puerta.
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
    result = calllib(nlib,'UT_GetHWGateStartDistance',id_gate, id_vch);
    if result < 0
        errordlg(['   UT_GetHWGateStartDistance  error: ' int2str(result)]);
    end    
end 