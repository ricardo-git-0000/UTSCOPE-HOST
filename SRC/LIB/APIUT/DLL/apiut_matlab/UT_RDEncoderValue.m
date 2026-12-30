function [error encoder_value] = UT_RDEncoderValue(id_encoder)
%
% [error encoder_value] = UT_RDEncoderValue (id_encoder)
% ======================================================
%
% Lee la posición actual de un encoder.
% 
% Parámetros de entrada:
% 
%    (id_encoder): Identificador del encoder.
%                  Rango ->[0 .. (Nº de encoders del equipo - 1)] Ver UT_RangeMaxEncodersNumber().
%
% Parámetros de salida:
%
%    (encoder_value): Posición del encoder.
%
%    (error):         Ver códigos de error.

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
    ptr_encoder_value = libpointer('int32Ptr', 1:1);
    [error encoder_value] = calllib(nlib,'UT_RDEncoderValue',ptr_encoder_value, id_encoder);
    encoder_value = typecast(ptr_encoder_value, 'int16');   
end 