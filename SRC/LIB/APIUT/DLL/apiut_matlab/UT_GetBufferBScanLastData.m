function [n_data n_samples n_trigger_lines idx_auxiliar data] = UT_GetBufferBScanData (id_vch)
                    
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
    n_trigger_lines = calllib(nlib,'UT_GetScanLinesTrigger');
    n_samples = calllib(nlib,'UT_GetAScanDataNumber', id_vch);        
    mem_size = n_trigger_lines * n_samples;%UT_GetBScanDataNumber(id_vch);   
    ptr_short = libpointer('int16Ptr', 1:mem_size);      
    ptr_n_data = libpointer('uint32Ptr', 1:1);      
    ptr_idx_auxiliar = libpointer('uint32Ptr', 1:1);     
    
    [error data n_data idx_auxiliar] = calllib(nlib,'UT_GetBufferBScanLastData',ptr_short, mem_size, ptr_n_data, ptr_idx_auxiliar, id_vch);
    if (error < 0)
        errordlg(['   UT_GetBufferBScanData error:' int2str(error)])
    else
%         log_dynamic_range_enable = calllib(nlib,'UT_GetLogarithmicRepresentation',id_ch);
%         if log_dynamic_range_enable == 1
%             data = typecast(data, 'uint16');   
%         else
            acq_mode = calllib(nlib,'UT_GetAcqMode',id_vch);
            if acq_mode ~= 0
                data = typecast(data, 'uint16');   
            end
%         end
%         n_trigger_lines = calllib(nlib,'UT_GetScanLinesTrigger');
%         n_samples = calllib(nlib,'UT_GetAScanDataNumber', id_vch);        
    end
end

