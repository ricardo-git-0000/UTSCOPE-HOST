function [error peak_ad_value position_sample start_sample peak_value position_time position_distance alarm] = UT_GetTriggerHWGate(id_gate, id_vch)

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
    ptr_peak_ad_value = libpointer('int16Ptr', 1:1);
    ptr_position_sample = libpointer('int16Ptr', 1:1);
    ptr_start_sample = libpointer('uint16Ptr', 1:1);
    ptr_peak_value = libpointer('singlePtr', 1:1);
    ptr_position_time = libpointer('singlePtr', 1:1);
    ptr_position_distance = libpointer('singlePtr', 1:1);
    ptr_alarm = libpointer('uint16Ptr', 1:1);
   
    [error peak_ad_value position_sample start_sample peak_value position_time position_distance alarm] = calllib(nlib,'UT_GetTriggerHWGate',ptr_peak_ad_value, ptr_position_sample, ptr_start_sample, ptr_peak_value, ptr_position_time, ptr_position_distance, ptr_alarm, id_gate, id_vch);
    
    if error < 0
        errordlg(['   UT_GetTriggerHWGate error: ' int2str(error)]);
    end    
%     peak_ad_value = typecast(ptr_peak_ad_value, 'int16');     
%     position_sample = typecast(ptr_position_sample, 'int16');     
%     start_sample = typecast(ptr_start_sample, 'uint16');     
%     peak_value = typecast(ptr_peak_percent, 'single');     
%     position_time = typecast(ptr_position_time, 'single');     
%     position_distance = typecast(ptr_position_time, 'single');     
%     alarm = typecast(ptr_alarm, 'uint16');     
end 