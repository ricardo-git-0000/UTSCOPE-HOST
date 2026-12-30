function [n_data n_trigger_lines n_auxiliar_lines data] = UT_GetBufferCScanHWGate_PeakADValue (id_gate, id_ch)
                    
n_trigger_lines = 0;
n_auxiliar_lines = 0;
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
    mem_size = calllib(nlib,'UT_GetCScanHWGatePeakADValue_DataNumber',id_gate, id_ch);
    ptr_short = libpointer('int16Ptr', 1:mem_size);      
    ptr_n_data = libpointer('uint32Ptr', 1:1);      
    [error data n_data] = calllib(nlib,'UT_GetBufferCScanHWGate_PeakADValue',ptr_short, mem_size, ptr_n_data, id_gate, id_ch);
    if (error < 0)
        errordlg(['   UT_GetBufferCScanHWGate_PeakADValue error:' int2str(error)])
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
        n_trigger_lines = calllib(nlib,'UT_GetScanLinesTrigger');
        n_auxiliar_lines = calllib(nlib,'UT_GetScanLinesAuxiliar');
    end
end

