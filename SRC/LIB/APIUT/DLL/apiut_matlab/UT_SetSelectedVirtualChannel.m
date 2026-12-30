function [result] = UT_SetSelectedVirtualChannel (id_vch)
%
% [result] = UT_SetSelectedVirtualChannel (id_vch)
% ================================================
%
% Establece el índice de un canal virtual para considerarlo como seleccionado para el resto de las funciones.
% De este modo, si en cualquier función de la librería se pasa como parámetro id_vch el valor -1, 
% la función toma como canal virtual el seleccionado con la función UT_SetSelectedVirtualChannel().
% 
% Parámetros de entrada:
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
    result = calllib(nlib,'UT_SetSelectedVirtualChannel', id_vch);
    if result < 0
        errordlg(['   UT_SetSelectedVirtualChannel error: ' int2str(result)]);
    end    
end 