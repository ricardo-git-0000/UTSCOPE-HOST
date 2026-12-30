function [result] = UT_StartEncoderScan(id_encoder)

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
    result = calllib(nlib,'UT_StartEncoderScan', id_encoder);
    if result < 0
        errordlg(['   UT_StartEncoderScan error: ' int2str(result)]);
    end    
end 