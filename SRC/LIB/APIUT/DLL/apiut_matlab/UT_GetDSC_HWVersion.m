function [result] = UT_GetDSC_HWVersion()
%
% [result] = UT_GetDSC_HWVersion ()
% =================================
%
% Devuelve la versión del software del firmware del equipo.
%                 
% Parametros de salida:
%
%    (result): Versión del software del firmware del equipo.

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
    ptr_branch = libpointer('int32Ptr', 1:1);      
    ptr_major = libpointer('int32Ptr', 1:1);      
    ptr_minor = libpointer('int32Ptr', 1:1);      
    [error branch major minor] = calllib(nlib,'UT_GetDSC_HWVersion',ptr_branch, ptr_major, ptr_minor);
    if (error < 0)
        errordlg(['   UT_GetDSC_HWVersion error:' int2str(error)])
    end
    result = repmat([' '], 1, 255);
    result = [int2str(branch) '.' int2str(major) '.' int2str(minor)];  
end 
