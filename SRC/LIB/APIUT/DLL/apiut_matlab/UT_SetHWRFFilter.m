function [result] = UT_SetHWRFFilter( low_frequency, high_frequency, id_vch)
%
% [result] = UT_SetHWRFFilter (low_frequency, high_frequency, id_vch)
% ===================================================================
%
% Configura el filtro digital pasa-banda de la señal del canal 'id_vch'.                      
%                     
% Parámetros de entrada:
%
%    (low_frequency):  (MHz) Frecuencia inferior del filtro.
%                      Rango -> [UT_RangeMinRFFilter() .. UT_RangeMaxRFFilter()] 
%
%    (high_frequency): (MHz) Frecuencia inferior del filtro.
%                      Rango -> [UT_RangeMinRFFilter() .. UT_RangeMaxRFFilter()]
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
    result = calllib(nlib,'UT_SetHWRFFilter', low_frequency, high_frequency, id_vch);
    if result < 0
        errordlg(['   UT_SetHWRFFilter  error: ' int2str(result)]);
    end    
end 