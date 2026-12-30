function  demo_apiut ()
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

%  trigger_source = 1; % Disparo por encoder
% trigger_source = 2; % Disparo por PRF interna (Hardware)
trigger_source = 3; % Disparo por PRF (Software)

% I. ABRE EL SISTEMA
% ------------------

result = UT_OpenSys ('192.168.2.10', 5001, 6008);
if (result < 0)
   UT_CloseSys();
   return;
end

% II. CONFIGURACION DEL SISTEMA
% -----------------------------

result = UT_LoadFileConfig('UTView_UT.utc');
if (result < 0)
    UT_CloseSys();
    return;
end 

% II. CONFIGURACION DEL BARRIDO
% -----------------------------

UT_SetEncoderScanResolution(1, 0);
UT_SetEncoderScanLength(1000, 0);

result = UT_PrintFileConfig('config.txt');
if (result < 0)
	UT_CloseSys();
    return;
end

n_virtual_channels = UT_GetVirtualChannelsNumber;
if UT_GetScanLinesTrigger() > 1
    if UT_GetScanLinesAuxiliar() > 1
        n_images = 3;
    else
        n_images = 2;
    end
else
    n_images = 1;
end

n_auxiliay_lines = UT_GetScanLinesAuxiliar();
n_trigger_lines = UT_GetScanLinesTrigger();

% II. INICIO DE ADQUISICION
% -------------------------
        
if trigger_source == 1
    result = UT_StartEncoderScan(id_encoder_trigger);
    if (result < 0)
        UT_CloseSys();
        return;
    end
elseif trigger_source == 2
    result = UT_StartPRFScan();
    if (result < 0)
        UT_CloseSys();
        return;
    end
else
    if UT_GetScanLinesTrigger() > 1
        UT_SetLeftShift(0);
    else
        UT_SetLeftShift(1);
    end
    result = UT_StartSwPRFScan(20);
    if (result < 0)
        UT_CloseSys();
        return;
    end
end   

% III. BUCLE DE ADQUISICION
% -------------------------
global seguir;
seguir = 1;
figure('CloseRequestFcn',@DemoFin);
 
while (seguir == 1);
    
    UT_GetAcquisitionsToEndLine();

% III.b LEE LOS DATOS DE LA ULTIMA ADQUISICION DEL BUFFER
% -------------------------------------------------------

    for i=1:(n_virtual_channels)   

        signal_min_amplitude = UT_RangeMinSignalAmplitude(i-1);
        signal_max_amplitude = UT_RangeMaxSignalAmplitude(i-1);
        n_samples = UT_GetAScanDataNumber(i-1);

        % A-Scan signal
        subplot(n_images, n_virtual_channels, i);
        [n_data index_trigger index_auxiliar ascan_data] = UT_GetBufferAScanLastData (i-1);        
        if (n_data > 0)
            plot(ascan_data)
            axis([0 length(ascan_data) signal_min_amplitude signal_max_amplitude])
            drawnow;
        end
    end
    
    for i=1:(n_virtual_channels)

        signal_min_amplitude = UT_RangeMinSignalAmplitude(i-1);
        signal_max_amplitude = UT_RangeMaxSignalAmplitude(i-1);

        % B-Scan image
        subplot(n_images, n_virtual_channels, n_virtual_channels + i)        
        [n_data n_samples n_trigger_lines idx_auxiliar bscan_data] = UT_GetBufferBScanLastData (i-1);
        if (n_data > 0)
            if (n_samples > 0) && (n_trigger_lines > 0)
                if length(bscan_data) == n_samples * n_trigger_lines
                    bscan_img = reshape(bscan_data, n_samples, n_trigger_lines);    
                    imagesc(bscan_img, [signal_min_amplitude signal_max_amplitude]);
                    drawnow;
                end
            end
        end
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


