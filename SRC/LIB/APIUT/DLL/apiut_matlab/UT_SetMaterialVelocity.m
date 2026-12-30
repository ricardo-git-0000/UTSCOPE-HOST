function [result] = UT_SetMaterialVelocity(data, id_vch)
%
% [result] = UT_SetMaterialVelocity (data, id_vch)
% ================================================
%
% Configura la velocidad de propagación del sonido en el interior del material.
%  
% Parámetros de entrada:
%
%    (data):    (m/s) Velocidad de propagación del sonido en el interior del material.
%               Rango -> [UT_RangeMinVelocity() .. UT_RangeMaxVelocity()], en pasos de 1 m/s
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
    result = calllib(nlib,'UT_SetMaterialVelocity', data, id_vch);
    if result < 0
        errordlg(['   UT_SetMaterialVelocity error: ' int2str(result)]);
    end    
end 