function [n_data data] = UT_GetTriggerAScanData (id_vch)
%
% [n_data data] = UT_GetTriggerAScanData (id_vch)
% ===============================================
%
% Lee del buffer interno del PC los datos de la señal A-Scan de un canal adquirida al ejecutar la función UT_Trigger().
%  
% Parámetros de entrada:
%
%    (id_vch):  Identificador del canal virtual.
%               - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%               - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                 Ver UT_GetSelectedVirtualChannel()
% 
% Parámetros de salida:
%
%    (data):   Señal A-Scan.
%              Rango -> [VALOR_MINIMO_SEÑAL_UT .. VALOR_MAXIMO_SEÑAL_UT] 
%              Ver UT_RangeMinSignalAmplitude() y UT_RangeMaxSignalAmplitude().
%
%    (n_data): Número de muestras de la señal A-Scan devuelta en el parámetro 'data'.
                    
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
    mem_size = UT_GetAScanDataNumber(id_vch);   
    ptr_short = libpointer('int16Ptr', 1:mem_size);      
    [n_data data] = calllib(nlib,'UT_GetTriggerAScanData',ptr_short, mem_size, id_vch);
    if (n_data < 0)
        errordlg(['   UT_GetTriggerAScanData error:' int2str(n_data)])
    end
    data = double(data);
end

