function [result] = UT_SetPulseAmplitude( data)
% 
% [result] = UT_SetPulseAmplitude (data)
% ======================================
%
% Configura la amplitud del pulso de excitación de alta tensión.
%   
% Parámetros de entrada:
%
%    (data):    Valor de la tensión del pulso de excitación.
%               data = 0  -> Amplitud = -20 V
%               data = 1  -> Amplitud = -30 V
%               data = 2  -> Amplitud = -50 V
%               data = 3  -> Amplitud = -75 V
%               data = 4  -> Amplitud = -100 V
%               data = 5  -> Amplitud = -125 V
%               data = 6  -> Amplitud = -150 V
%               data = 7  -> Amplitud = -200 V
%               data = 8  -> Amplitud = -300 V
%               data = 9  -> Amplitud = -400 V   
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
    result = calllib(nlib,'UT_SetPulseAmplitude', data);
    if result < 0
        errordlg(['   UT_SetPulseAmplitude  error: ' int2str(result)]);
    end    
end 