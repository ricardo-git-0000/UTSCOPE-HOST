function  demo_apiut_scan ()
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
load_config_file = 0;

if load_config_file == 1
    result = UT_LoadFileConfig('UTView_UT.utc');
    if (result < 0)
        UT_CloseSys();
        return;
    end 
else
   
    % Agregamos los canales virtuales (por defecto siempre se crea uno)
    % Canal Virtual 1 (por defecto): TX (conector 1), RX (conector 1)

    % Se crea el canal virtual 2: TX (conector 2), RX (conector 2)
    % result = UT_AddVirtualChannel(2,2);
    % if (result < 0)
    %     UT_CloseSys();
    %     return;
    % end

    % Configuramos la velocidad de propagación
    result = UT_SetMaterialVelocity(6200, 0);
    if (result < 0)
        UT_CloseSys();
        return;
    end

    % Configuramos el tiempo de adquisición para cada canal virtual
    result = UT_SetAcqDistance(100,0);
    if (result < 0)
        UT_CloseSys();
        return;
    end

    % Configuramos el tiempo de adquisición para cada canal virtual
    % result = UT_SetAcqDistance(50,1);
    % if (result < 0)
    %     UT_CloseSys();
    %     return;
    % end

    % result = UT_SetAcqTime(75,1);
    % if (result < 0)
    %     UT_CloseSys();
    %     return;
    % end

    % Configuramos la ganancia para cada canal virtual
    result = UT_SetAcqDelayTime(0,0);
    if (result < 0)
        UT_CloseSys();
        return;
    end

    result = UT_SetGain(80,0);
    if (result < 0)
        UT_CloseSys();
        return;
    end
end

% result = UT_SetGain(70,0);
% if (result < 0)
% 	UT_CloseSys();
%     return;
% end

% result = UT_SetAcqMode(0,0);
% if (result < 0)
% 	UT_CloseSys();
%     return;
% end

% II. CONFIGURACION DEL BARRIDO
% -----------------------------

id_encoder_trigger = 0;
id_encoder_auxiliar = 1;

result = UT_SetEncoderTrigger(id_encoder_trigger);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetEncoderCalibration(40, id_encoder_trigger);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetEncoderScanResolution(1, id_encoder_trigger);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetEncoderScanLength(100, id_encoder_trigger);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetEncoderScanResolution(1, id_encoder_auxiliar);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetEncoderScanLength(5, id_encoder_auxiliar);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetPRF(50);
if (result < 0)
    UT_CloseSys();
    return;
end

result = UT_SetHWGateEnable(0,1,0);
if (result < 0)
    UT_CloseSys();
    return;
end

% result = UT_SetLogDynamicRange(-75,0);
% if (result < 0)
%     UT_CloseSys();
%     return;
% end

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
    result = UT_StartSwPRFScan(20);
    if (result < 0)
        UT_CloseSys();
        return;
    end
end
    

result = UT_PrintFileConfig('config.txt');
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
    
    UT_GetAcquisitionsToEndLine()

% III.b LEE LOS DATOS DE LA ULTIMA ADQUISICION DEL BUFFER
% -------------------------------------------------------

    for i=1:(n_virtual_channels)   

        signal_min_amplitude = UT_RangeMinSignalAmplitude(i-1);
        signal_max_amplitude = UT_RangeMaxSignalAmplitude(i-1);

        % A-Scan signal
        subplot(3, n_virtual_channels, i)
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
        subplot(3, n_virtual_channels, n_virtual_channels + i)
        [n_data n_samples n_trigger_lines bscan_data] = UT_GetBufferBScanData (i-1, -1);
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
       
    for i=1:(n_virtual_channels)   

        signal_min_amplitude = UT_RangeMinSignalAmplitude(i-1);
        signal_max_amplitude = UT_RangeMaxSignalAmplitude(i-1);

        % C-Scan image
        subplot(3, n_virtual_channels, 2 * n_virtual_channels + i)
        [n_data n_trigger_lines n_auxiliar_lines cscan_data] = UT_GetBufferCScanHWGate_PeakADValue (0, i-1);
        if (n_data > 0)
            if (n_auxiliar_lines > 0) && (n_trigger_lines > 0)
                if length(cscan_data) == n_auxiliar_lines * n_trigger_lines
                    cscan_img = reshape(cscan_data, n_trigger_lines, n_auxiliar_lines)';    
                    imagesc(cscan_img, [signal_min_amplitude signal_max_amplitude]);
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


