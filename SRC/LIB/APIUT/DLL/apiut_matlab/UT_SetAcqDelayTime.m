function [error] = UT_SetAcqDelayTime (data, id_vch)
%
% [error] = UT_SetAcqDelayTime (data, id_vch)
% ===========================================
%
% Configura el tiempo de retardo inicial que transcurre desde que se produce el disparo hasta que comienza la adquisición.
%                    
% Parámetros de entrada:
%
%    (data):    (µs) Tiempo de retardo de la adquisicción del canal 'id_vch'. 
%               Rango -> [UT_RangeMinAcqDelay() … UT_RangeMaxAcqDelay()]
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
    error = calllib(nlib,'UT_SetAcqDelayTime', data, id_vch);
    if error < 0
        errordlg(['   UT_SetAcqDelayTime error: ' int2str(result)]);
    end    
end 