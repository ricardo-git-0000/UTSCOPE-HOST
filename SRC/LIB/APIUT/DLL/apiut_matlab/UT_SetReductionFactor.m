function [result] = UT_SetReductionFactor(data, id_vch)
%
% [result] = UT_SetReductionFactor (data, id_vch)
% ===============================================
%
% Configura el factor de reducción para la señal adquirida por el canal 'id_vch'.
%   
% Parámetros de entrada:
%
%    (data):    Factor de reducción:
%               La reducción es de (data+2) datos a 2 datos, ya que por cada intervalo de tamaño data+2 se generan 2 muestras. 
%               La cantidad de datos a la salida se calcula como: 
%               Si data = 0 --> N_SALIDA = N_ENTRADA
%               Si data > 0 --> N_SALIDA = 2 * |N_ENTRADA / (data + 1)|, redondeado al entero más pequeño.
%               N_ENTRADA: Número de datos original.
%               N_SALIDA: Número de datos después de la reducción
%
%               La cantidad de datos a la salida siempre es par, excepto en el caso 
%               data = 0 (sin reducción), donde puede ser par o impar.
%                  
%               Rango -> [UT_RangeMinReductionFactor()  .. UT_RangeMaxReductionFactor().], en pasos de 1.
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
    result = calllib(nlib,'UT_SetReductionFactor', data, id_vch);
    if result < 0
        errordlg(['   UT_SetReductionFactor error: ' int2str(result)]);
    end    
end 