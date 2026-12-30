function [result] = UT_SetAcqDistance(data, id_vch)
%
% [result] = UT_SetAcqDistance (data, id_vch)
% ===========================================
%
% Configura la distancia correspondiente al tiempo de adquisición es decir, el rango de un canal.
%           
% Parámetros de entrada:
%
%    (data):    (mm) Rango de la adquisición, es la distancia que el sonido recorre durante el tiempo de 
%               adquisición del canal 'id_vch'. Para el cálculo del tiempo de adquisición se tiene en cuanta 
%               si el canal está configurado en pulso-eco (emite y recibe por el mismo transductor), ó en 
%               transmisión (emite por un transductor y recibe por otro).                 
%               - En pulso-eco, el tiempo de adquisición es acquisition_time = data * 2. / material_velocity;
%               - En transmisión, el tiempo de adquisición es acquisition_time = data / material_velocity;                  
%
%    (id_vch):  Identificador del canal virtual.
%               - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%               - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                 Ver UT_GetSelectedVirtualChannel()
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
    result = calllib(nlib,'UT_SetAcqDistance', data, id_vch);
    if result < 0
        errordlg(['   UT_SetAcqDistance error: ' int2str(result)]);
    end    
end 