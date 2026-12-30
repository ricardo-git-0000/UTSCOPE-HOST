function [result] = UT_GetEncoderSign(id_encoder)
%
% [result] = UT_GetEncoderSign (id_encoder)
% =========================================
%
% Devuelve el valor del signo del encoder.
% Este parámetro se configura con la función UT_SetEncoderSign().
% 
% Parámetros de entrada:
% 
%    (id_encoder): Identificador del encoder.
%                  Rango ->[0 .. (Nº de encoders del equipo - 1)] Ver UT_RangeMaxEncodersNumber().
%
% Parámetros de salida:
%
%    (result): Signo del encoder (0 ó 1)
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
    result = calllib(nlib,'UT_GetEncoderSign', id_encoder);
    if result < 0
        errordlg(['   UT_GetEncoderSign error: ' int2str(result)]);
    end    
end 