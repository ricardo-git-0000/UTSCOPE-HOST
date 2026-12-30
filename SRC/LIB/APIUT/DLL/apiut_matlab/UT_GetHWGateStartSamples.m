function [result] = UT_GetHWGateStartSamples(id_gate, id_vch)
%
% [result] = UT_GetHWGateStartSamples (id_gate, id_vch)
% =====================================================
%
% Devuelve el número de muestras configurado desde el inicio de la adquisición hasta el inicio de una puerta. 
% Este parámetro se configura con la función UT_SetHWGatetStartSamples().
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
%    (result): Número de muestras correspondientes al inicio de la puerta.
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
    result = calllib(nlib,'UT_GetHWGateStartSamples',id_gate, id_vch);
    if result < 0
        errordlg(['   UT_GetHWGateStartSamples error: ' int2str(result)]);
    end    
end 