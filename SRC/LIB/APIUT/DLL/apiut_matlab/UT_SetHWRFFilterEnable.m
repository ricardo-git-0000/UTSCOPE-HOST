function [result] = UT_SetHWRFFilterEnable(data, id_vch)
% 
% [result] = UT_SetHWRFFilterEnable (data, id_vch)
% ================================================
%
% Habilita o deshabilita el filtro digital de la señal del canal 'id_vch'.
%                     
% Parámetros de entrada:
%
%    (data):    0 -> El filtro digital de la señal está deshabilitado, es el filtro unidad.
%               1 -> El filtro digital de la señal está habilitado, las frecuencias de corte son las 
%               configuradas con la función UT_SetHWRFFilter().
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
    result = calllib(nlib,'UT_SetHWRFFilterEnable', data, id_vch);
    if result < 0
        errordlg(['   UT_SetHWRFFilterEnable  error: ' int2str(result)]);
    end    
end 