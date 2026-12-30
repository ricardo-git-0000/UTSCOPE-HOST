function [result] = UT_GetEncoderTrigger()
%
% [result] = UT_GetEncoderTrigger ()
% ==================================
%
% Devuelve el índice del encoder con el que se realizará la adquisición.
% Este parámetro se configura con la función UT_SetEncoderTrigger().
% 
% Parámetros de salida:
%
%    (result): Índice del encoder con el que se realiza la adquisición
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
    result = calllib(nlib,'UT_GetEncoderTrigger');
    if result < 0
        errordlg(['   UT_GetEncoderTrigger error: ' int2str(result)]);
    end    
end 