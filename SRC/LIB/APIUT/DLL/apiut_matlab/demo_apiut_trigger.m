function  demo_apiut_trigger ()
% 
%**************************************************************************
%*                      APIUT.DLL TEST MODE                              *
%* Version    : 1.0                                                       *
%* Author     : Ricardo González.                                        *
%* Copyright  : DASEL                                                     * 
%*                                                                        *
%**************************************************************************
%*    EJEMPLO DE USO DE LA TOOLBOX GENERADA DE LIBRERÍA APIUT.DLL         *
%*                                                                        *
%* En este ejemplo, se muestra el uso de las funciones de la toolbox      *
%* de MatLab, necesarias para realizar la adquisición.                    *
%*                                                                        *
%**************************************************************************

clc

% I. ABRE EL SISTEMA
% ------------------

result = UT_OpenSys ('192.168.2.10', 5001, 6008);
if (result < 0)
   UT_CloseSys()
   errordlg(['   UT_OpenSys error: ' int2str(result)]);
   return;
end

% II. CONFIGURACION DEL SISTEMA
% -----------------------------

% Agregamos los canales virtuales (por defecto siempre se crea uno)
% Canal Virtual 1 (por defecto): TX (conector 1), RX (conector 1)

% Se crea el canal virtual 2: TX (conector 2), RX (conector 2)
result = UT_AddVirtualChannel(2,2,0);
if (result < 0)
    UT_CloseSys();
    return;
end

% Se cambian los conectores por los que se emite / recibe
% canal emisor: 2, 3
% canal receptor: 0, 1 
result = UT_SetTXRXVirtualChannel(2,0,0);
if (result < 0)
    UT_CloseSys();
    return;
end

% Configura la velocidad de propagación
result = UT_SetMaterialVelocity(340, 0);
if (result < 0)
    UT_CloseSys();
    return;
end

% Configura el tiempo de adquisición para cada canal virtual
result = UT_SetAcqDistance(100,0);
if (result < 0)
    UT_CloseSys();
    return;
end
result = UT_SetAcqTime(300,0);
if (result < 0)
    UT_CloseSys();
    return;
end

% Configura el retardo inicial
result = UT_SetAcqDelayTime(0,0);
if (result < 0)
    UT_CloseSys();
    return;
end

% Configura la ganancia
result = UT_SetGain(15,0);
if (result < 0)
    UT_CloseSys();
    return;
end

n_virtual_channels = UT_GetVirtualChannelsNumber;

% III. BUCLE DE ADQUISICION
% -------------------------
global seguir;
seguir = 1;
figure('CloseRequestFcn',@DemoFin);
 
while (seguir == 1);

% III.a. INICIA EL CICLO DE ADQUISICION
% -------------------------------------

    result = UT_Trigger();
    if (result < 0)
        seguir = 0;
    end

% III.b LEE LOS DATOS DE LA ULTIMA ADQUISICION DEL BUFFER
% -------------------------------------------------------

    for i=1:(n_virtual_channels)   
        [n_data data] = UT_GetTriggerAScanData (i-1);
        if (n_data > 0)
            subplot(n_virtual_channels,1,i);
            plot(data)
            ymin = UT_RangeMinSignalAmplitude(i-1);
            ymax = UT_RangeMaxSignalAmplitude(i-1);
            xmin = 0;            
            axis([xmin n_data ymin ymax]);
        end        
        drawnow();
    end
end    

% V. CIERRA LA CONEXION CON EL EQUIPO
% -----------------------------------
UT_CloseSys();

clear seguir;
delete(gcf)
end

function DemoFin(src,eventdata)
global seguir;
seguir = 0;
end


