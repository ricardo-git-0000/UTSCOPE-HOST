function [result] = UT_SetTriggerLevel(data, id_vch)
%
% [result] = UT_SetTriggerLevel (data, id_vch)
% ============================================
%
% Configura el nivel de la señal a partir del cual se inicia la adquisición, 
% cuando está configurado el disparo por nivel o umbral UT_SetTriggerLevelEnable().
%  
% Parámetros de entrada:
%
%    (data):    Umbral de la señal para que se inicie la adquisición.
%               Rango -> [0 .. 8191 (100 %)]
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
    result = calllib(nlib,'UT_SetTriggerLevel', data, id_vch);
    if result < 0
        errordlg(['   UT_SetTriggerLevel error: ' int2str(result)]);
    end    
end 