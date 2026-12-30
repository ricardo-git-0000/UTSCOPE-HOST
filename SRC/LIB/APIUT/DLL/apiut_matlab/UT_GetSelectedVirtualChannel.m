function [result] = UT_GetSelectedVirtualChannel()
%
% [result] = UT_GetSelectedVirtualChannel ()
% ==========================================
%
% Devuelve el índice de un canal virtual para considerarlo como seleccionado para el resto de las funciones.
% 
% Parámetros de salida:
%
%    (result): Índice del canal configurado como canal por defecto, cuando el parámetro ‘id_vch’ del resto de las funciones es -1.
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
    result = calllib(nlib,'UT_GetSelectedVirtualChannel');
    if result < 0
        errordlg(['   UT_GetSelectedVirtualChannel error: ' int2str(result)]);
    end    
end 