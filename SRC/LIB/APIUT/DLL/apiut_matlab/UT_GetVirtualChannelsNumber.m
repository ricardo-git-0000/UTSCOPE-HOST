function [result] =UT_GetVirtualChannelsNumber()
%
% [result] = UT_GetVirtualChannelsNumber()
% ========================================
%
% Devuelve el número de canales virtuales creados.
% 
% Parámetros de salida:
%
%    (result): Número de canales virtuales configurados.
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
    result = calllib(nlib,'UT_GetVirtualChannelsNumber');
    if result < 0
        errordlg(['   UT_GetVirtualChannelsNumber error: ' int2str(result)]);
    end    
end 