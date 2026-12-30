function [result] = UT_SetProcessingType(type, n_signals, id_vch)
%
% [result] = UT_SetProcessingType (type, n_signals, id_vch)
% =========================================================
%
% Configura el tipo de procesamiento digital que se realiza.
% 
% Parámetros de entrada:
%
%    (type):    Tipo de procesamiento:
% 								0 -> No se realiza ningún procesamiento digital de la señal.
% 								1 -> Promediado.
% 								2 -> Filtro EMI.
%
%    (n_signals): Número de señales con el que se realiza el procesamiento seleccionado en el parámetro 'type'. 
%                 Si no se realiza ningún procesamiento (type = 0) este parámetro no tiene efecto.
%                 Nº señales promediado = 2^(N + 1)
%                 Nº señales EMI = N + 2
%                 Rango (Promediado) -> [[UT_RangeMinAverageNumber()  .. UT_RangeMaxAverageNumber()], en pasos de 1
%                 Rango (Filtro EMI) -> [UT_RangeMinEMINumber() .. UT_RangeMaxEMINumber()], en pasos de 1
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
    result = calllib(nlib,'UT_SetProcessingType', type, n_signals, id_vch);
    if result < 0
        errordlg(['   UT_SetProcessingType error: ' int2str(result)]);
    end    
end 