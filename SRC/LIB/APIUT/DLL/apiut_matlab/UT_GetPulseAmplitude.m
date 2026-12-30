function [result] = UT_GetPulseAmplitude()
%
% [result] = UT_GetPulseAmplitude ()
% ==================================
%
% Devuelve la tensión del pulso de excitación.
% Este parámetro se configura con la función UT_SetPulseAmplitude().
%
% Parámetros de salida:
%
%    (result): (V) Tensión del pulso de excitación de los pulsers.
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
    result = calllib(nlib,'UT_GetPulseAmplitude');
    if result < 0
        errordlg(['   UT_GetPulseAmplitude error: ' int2str(result)]);
    end    
end 