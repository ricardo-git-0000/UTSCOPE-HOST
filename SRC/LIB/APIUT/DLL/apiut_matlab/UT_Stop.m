function [error] = UT_Stop ()
%
% [error] = UT_Stop ()
% ========================
% 
% Detiene el proceso de adquisición.
%
% Parametros de salida:
%
%    (error): Ver códigos de error.

nlib = 'apiut';
matlab_type = computer;
if strcmp(matlab_type,'PCWIN64') == 1
    nlib = [nlib '_x64'];
else
    nlib = [nlib '_x86'];
end
error = libisloaded (nlib);

if error ~= 1
    errordlg(['   Error: "' nlib '" library was not loaded']);    
else
    error = calllib(nlib,'UT_Stop');

    if error < 0
        errordlg(['   UT_Stop error: ' int2str(error)]);
    end
end

