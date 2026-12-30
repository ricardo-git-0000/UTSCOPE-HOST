function [result] = UT_RangeMinSamplingFrequency()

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
    result = calllib(nlib,'UT_RangeMinSamplingFrequency');
    if result < 0
        errordlg(['   UT_RangeMinSamplingFrequency error: ' int2str(result)]);
    end    
end 