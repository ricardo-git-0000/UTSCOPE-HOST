function [result] = UT_SetEncoderCalibration(data, id_encoder)
%
% [result] = UT_SetEncoderCalibration (data, id_encoder)
% ======================================================
%
% Configura el número de pasos que realiza el encoder por cada milímetro que recorre.
%  
% Parámetros de entrada:
%
%    (data):       Número de pasos que se cuentan en el encoder por cada milímetro que se desplaza.
%
%    (id_encoder): Identificador del encoder.
%                  Rango -> [0 .. (Nº de encoders del equipo - 1)] Ver UT_RangeMaxEncodersNumber().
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
    result = calllib(nlib,'UT_SetEncoderCalibration', data, id_encoder);
    if result < 0
        errordlg(['   UT_SetEncoderCalibration error: ' int2str(result)]);
    end    
end 