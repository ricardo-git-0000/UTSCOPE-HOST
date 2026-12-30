function [result] = UT_GetEncoderScanLength(id_encoder)
%
% [result] = UT_GetEncoderScanLength (id_encoder)
% ========================================================
%
% Devuelve la longitud del barrido.
% Este parámetro se configura con la función UT_SetEncoderScanLength().
% 
% Parámetros de entrada:
% 
%    (id_encoder): Identificador del encoder.
%                  Rango ->[0 .. (Nº de encoders del equipo - 1)] Ver UT_RangeMaxEncodersNumber().
%
% Parámetros de salida:
%
%    (result): (mm) Longitud del barrido.
%              Ver códigos de error.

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
    result = calllib(nlib,'UT_GetEncoderScanLength', id_encoder);
    if result < 0
        errordlg(['   UT_GetEncoderScanLength error: ' int2str(result)]);
    end    
end 