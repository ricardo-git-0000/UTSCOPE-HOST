function [result] = UT_GetMaterialVelocity(id_vch)
%
% [result] = UT_GetMaterialVelocity (id_vch)
% ==========================================
%
% Devuelve la velocidad de propagación del sonido en material configurada para un canal.
% Este parámetro se configura con la función UT_SetMaterialVelocity().
% 
% Parámetros de entrada:
%
%    (id_vch):   Identificador del canal virtual.
%                - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%                - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                  Ver UT_GetSelectedVirtualChannel()
% 
% Parámetros de salida:
%
%    (result): (m/s) Velocidad de propagación del sonido en el material.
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
    result = calllib(nlib,'UT_GetMaterialVelocity', id_vch);
    if result < 0
        errordlg(['   UT_GetMaterialVelocity error: ' int2str(result)]);
    end    
end 