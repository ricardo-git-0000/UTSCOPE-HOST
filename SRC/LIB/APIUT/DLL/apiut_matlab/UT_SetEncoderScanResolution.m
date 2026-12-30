function [result] = UT_SetEncoderScanResolution(data, id_encoder)
%
% [result] = UT_SetEncoderScanResolution (data, id_encoder)
% =========================================================
%
% Configura la resolución con la que se realiza la adquisición por encoder.
% 
% Parámetros de entrada:
%
%    (data):       (mm) Resolución con la que se realiza la adquisición, es decir es la distancia que recorre el 
%                  encoder entre dos adquisiciones consecutivas para que se configure correctamente la resolución 
%                  del encoder, se debe haber configurado previamente el número de pasos que realiza el encoder por 
%                  milímetro. Ver UT_SetEncoderCalibration().
%                  El número de pasos entre dos adquisiciones consecutivas (scan_steps) se calcula del sigueinte modo:
%                                                scan_steps = data / steps_mm
%                  donde 'steps_mm' es el número de pasos por milimétro configurado con la función UT_SetEncoderCalibration().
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
    result = calllib(nlib,'UT_SetEncoderScanResolution', data, id_encoder);
    if result < 0
        errordlg(['   UT_SetEncoderScanResolution error: ' int2str(result)]);
    end    
end 