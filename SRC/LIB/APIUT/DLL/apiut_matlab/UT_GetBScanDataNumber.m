function [result] = UT_GetBScanDataNumber(id_vch)
%
% [result] = UT_GetBScanDataNumber (id_vch)
% =========================================
%
% Devuelve el número de datos de la imagen B-Scan.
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
%    (result): Número de datos de la imagen B-Scan.
%              El valor devuelto debe ser igual al producto del NUMERO_DE_MUESTRAS (UT_GetAScanDataNumber()) y 
%              el NUMERO_DE_LINEAS_DE_DISPARO_DEL_BARRIDO (UT_GetScanLinesTrigger())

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
    result = calllib(nlib,'UT_GetBScanDataNumber', id_vch);
    if result < 0
        errordlg(['   UT_GetBScanDataNumber error: ' int2str(result)]);
    end    
end 