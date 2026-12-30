function [result] = UT_SetPRF(data)
%
% [result] = UT_SetPRF (data)
% ===========================
%
% Configura la frecuencia de repetición de disparos para la adquisición. 
% Esta frecuencia establece el mínimo tiempo que se puede transcurrir entre dos disparos consecutivos, 
% si se produjera un evento de disparo (encoder, señal externa, etc) antes  de que transcurra este tiempo, 
% el disparo no se produciría. 
% La frecuencia de disparo nunca será mayor que la PRF, pero puede ser menor en función del tiempo de 
% adquisición o de la frecuencia a la que se generan los eventos de disparo  (encoder, señal externa, etc).
%                      
% Parámetros de entrada:
%
%    (data):    (Hz) Frecuencia máxima de repetición de disparos.
%               Rango -> [UT_RangeMinPRF() .. UT_RangeMaxPRF()]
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
    result = calllib(nlib,'UT_SetPRF', data);
    if result < 0
        errordlg(['   UT_SetPRF error: ' int2str(result)]);
    end    
end 