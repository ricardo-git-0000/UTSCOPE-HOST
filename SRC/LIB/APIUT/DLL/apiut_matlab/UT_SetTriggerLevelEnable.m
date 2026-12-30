function [result] = UT_SetTriggerLevelEnable(data, id_vch)
%
% [result] = UT_SetTriggerLevelEnable (data, id_vch)
% ==================================================
%
% Habilita o deshabilita el inicio de la adquisición cuando la señal supera un determinado umbral.
%  
% Parámetros de entrada:
%
%    (data):    0 -> Deshabilita la adquisición por umbral.
%               1 -> Habilita la adquisición por umbral, el umbral de la señal para que se inicie la 
%               adquisición se configura con la fiunción UT_SetTriggerLevel().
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
    result = calllib(nlib,'UT_SetTriggerLevelEnable', data, id_vch);
    if result < 0
        errordlg(['   UT_SetTriggerLevelEnable error: ' int2str(result)]);
    end    
end 