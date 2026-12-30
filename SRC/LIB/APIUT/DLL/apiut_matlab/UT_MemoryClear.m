function UT_MemoryClear ()
%
% UT_MemoryClear ()
% =================
%
% Borra la memoria donde se almacenan los datos de adquisición.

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
    calllib(nlib, 'UT_MemoryClear');
end