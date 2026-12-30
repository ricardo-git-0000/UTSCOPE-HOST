function [result] = UT_GetPulsesNumber(id_vch)
%
% [result] = UT_GetPulsesNumber (id_vch)
% ======================================
%
% Devuelve el número de pulsos de excitación configurados en un canal cuando se utiliza el modo de disparo por ráfagas. 
% Este parámetro se configura con la función UT_SetPulsesNumber().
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
%    (result): Número de pulsos de excitación.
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
    result = calllib(nlib,'UT_GetPulsesNumber',id_vch);
    if result < 0
        errordlg(['   UT_GetPulsesNumber error: ' int2str(result)]);
    end    
end 