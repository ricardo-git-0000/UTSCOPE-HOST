function [result] = UT_GetProcessingType(id_vch)
%
% [result] = UT_GetProcessingType (id_vch)
% ========================================
%
% Devuelve el tipo de procesamiento digital de la señal configurado para un canal.
% Este parámetro se configura con la función UT_SetProcessingType().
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
%    (result): 0 -> No se realiza ningún procesamiento digital.
% 			      1 -> Se realiza el promediado de la señal.
% 			      2 -> Se realiza un filtrado EMI de la señal.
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
    result = calllib(nlib,'UT_GetProcessingType', id_vch);
    if result < 0
        errordlg(['   UT_GetProcessingType error: ' int2str(result)]);
    end    
end 