function [error] = UT_Start ()
%
% [error] = UT_Start ()
% =====================
% 
% Inicia el proceso de adquisición con la fuente de disparo programada por última vez (encoder, prf, trigger externo, etc).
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
    error = calllib(nlib,'UT_Start');

    if error < 0
        errordlg(['   UT_Start error: ' int2str(error)]);
    end
end

