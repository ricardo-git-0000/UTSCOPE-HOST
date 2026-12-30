function [n_data index_trigger index_auxiliar data] = UT_GetBufferAScanLastData (id_vch)
%
% [n_data index_trigger index_auxiliar data] = UT_GetBufferAScanLastData (id_ch)
% ==============================================================================
%
% Lee del buffer interno del PC los datos de la señal A-Scan de un canal de la última adquisición no leída.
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
%    (n_data):         Numero de datos de la señal A-Scan.
%
%    (index_trigger):  Posición de barrido en la dirección de disparo, correspondiente a los datos devueltos.
%
%    (index_auxiliar): Posición de barrido en la dirección auxiliar, correspondiente a los datos devueltos. 
%                      Este valor tiene sentido en el caso de realizar barrido C-Scan, donde el barrido se realiza en 
%                      dos direcciones X (trigger) e Y (auxiliar).
%
%    (data):           Señal A-Scan de la última adquisición no leída.
%                      Rango -> [VALOR_MINIMO_SEÑAL_UT .. VALOR_MAXIMO_SEÑAL_UT] 
%                      Ver UT_RangeMinSignalAmplitude() y UT_RangeMaxSignalAmplitude().
                    
n_data = 0;
index_trigger = 0;
index_auxiliar = 0;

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
    mem_size = UT_GetAScanDataNumber(id_vch);   
    ptr_short = libpointer('int16Ptr', 1:mem_size);      
    ptr_n_data = libpointer('uint32Ptr', 1:1);      
    ptr_index_trigger = libpointer('uint32Ptr', 1:1);      
    ptr_index_auxiliar = libpointer('uint32Ptr', 1:1);      
    [error data n_data, index_trigger, index_auxiliar] = calllib(nlib,'UT_GetBufferAScanLastData', ptr_short, ...
        mem_size, ptr_n_data, ptr_index_trigger, ptr_index_auxiliar, id_vch);
    if (error < 0)
        errordlg(['   UT_GetBufferAScanLastData error:' int2str(error)])
    else
%         log_dynamic_range_enable = calllib(nlib,'UT_GetLogarithmicRepresentation',id_vch);
%         if log_dynamic_range_enable == 1
%             data = typecast(data, 'uint16');   
%         else
            acq_mode = calllib(nlib,'UT_GetAcqMode',id_vch);
            if acq_mode ~= 0
                data = typecast(data, 'uint16');   
            end
%         end      
    end
end

