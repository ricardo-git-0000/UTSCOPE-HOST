function [n_data n_samples data] = UT_GetBufferAScanData (index_trigger, index_auxiliar, id_ch)
                    
n_trigger_lines = 0;
n_samples = 0;
n_data = 0;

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
    n_samples = calllib(nlib,'UT_GetAScanDataNumber', id_ch);  
    ptr_short = libpointer('int16Ptr', 1:n_samples);      
    ptr_n_data = libpointer('uint32Ptr', 1:1);      
    [error data n_data] = calllib(nlib,'UT_GetBufferAScanData',ptr_short, n_samples, ptr_n_data, index_trigger, index_auxiliar, id_ch);
    if (error < 0)
        errordlg(['   UT_GetBufferAScanData error:' int2str(error)])
    else
%         log_dynamic_range_enable = calllib(nlib,'UT_GetLogarithmicRepresentation',id_ch);
%         if log_dynamic_range_enable == 1
%             data = typecast(data, 'uint16');   
%         else
            acq_mode = calllib(nlib,'UT_GetAcqMode',id_ch);
            if acq_mode ~= 0
                data = typecast(data, 'uint16');   
            end
%         end              
    end
end

