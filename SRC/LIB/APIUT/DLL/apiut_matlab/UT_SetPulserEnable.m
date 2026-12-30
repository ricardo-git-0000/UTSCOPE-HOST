function [result] = UT_SetPulserEnable(data)
%
% [result] = UT_SetPulserEnable (data)
% ====================================
%
% Habilita o deshabilita la emisión del pulso de excitación.
%  
% Parámetros de entrada:
%
%    (data):    0 -> Deshabilita el pulso de excitación de alta tensión, cuando se 
%                    produce un evento de disparo no se genera el pulso.
%               1 -> Habilita el pulso de excitación de alta tensión.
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
    result = calllib(nlib,'UT_SetPulserEnable', data);
    if result < 0
        errordlg(['   UT_SetPulserEnable error: ' int2str(result)]);
    end    
end 