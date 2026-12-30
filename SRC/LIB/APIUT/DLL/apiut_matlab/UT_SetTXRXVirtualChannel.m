function [error] = UT_SetTXRXVirtualChannel(tx, rx, pe_tr, id_vch)
%
% [error] = UT_SetTXRXVirtualChannel(tx, rx, pe_tr, id_vch)
% =========================================================
%
% Configura los conectores por los se emite el pulso de excitación y se recibe la señal ultrasónica.
% 
% Parámetros de entrada:
%
%    (id_vch):   Identificador del canal virtual.
%                - Rango -> [0 .. (Nº de canales virtuales del equipo - 1)] Ver UT_InfoVirtualChannelsNumber().
%                - Si el valor es -1, se toma el canal por defecto, configurado con la función UT_SetSelectedVirtualChannel(), 
%                  Ver UT_GetSelectedVirtualChannel()
% 
%    (tx):       Identificador del canal de ultrasonido (conector) por el que se emite la señal de excitación del pulser. 
%                Rango -> [0 .. (Nº de canales UT del equipo - 1)] Ver UT_RangeUTChannelsNumber().
%
%    (rx):       Identificador del canal de ultrasonido (conector) por el que se recibe la señal ultrasónica. 
%                Rango -> [0 .. (Nº de canales UT del equipo - 1)] Ver UT_RangeUTChannelsNumber().
%
%    (pe_tr): Indica si la inspección se realiza en pulso-eco o en transmisión:
%             1: La inspección se realiza en transmisión, por lo tanto, cuando se configura una rango de inspección 
%                en distancias, el tiempo de adquisición programado en el equipo será el equivalente a la distancia 
%                programada según la velocidad de programación configurada con UT_SetMaterialVelocity()
%             0: La inspección se realiza en pulso-echo, por lo tanto, cuando se configura una rango de inspección 
%                en distancias, el tiempo de adquisición programado en el equipo será el doble para tener en cuenta 
%                el tiempo de la ida y la vuelta del sonido.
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
    error = calllib(nlib,'UT_SetTXRXVirtualChannel', tx, rx, pe_tr, id_vch);
    if error < 0
        errordlg(['   UT_SetTXRXVirtualChannel error: ' int2str(result)]);
    end    
end 