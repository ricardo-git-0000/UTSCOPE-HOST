function [error] = UT_CloseSys ()
%
% [error] = UT_CloseSys ()
% ========================
% 
% Cierra la comunicación con el sistema y libera los recursos reservados 
% por la librería.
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
    error = calllib(nlib,'UT_CloseSys');

    if error < 0
        errordlg(['   UT_CloseSys error: ' int2str(error)]);
    end
    
    unloadlibrary(nlib);
end

