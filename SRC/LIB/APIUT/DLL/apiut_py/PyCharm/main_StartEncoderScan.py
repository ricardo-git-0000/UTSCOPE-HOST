#!/usr/bin/env python3
"""@package main_StartEncoderScan.py

"""
import msvcrt
import stfplib
import os

sitau = stfplib.C_STFPLIB()

if sitau.ST_OpenSys(".\\BIN\\", "192.168.2.10", 6002, 6008) < 0:
    sitau.ST_CloseSys()
    del sitau
    os._exit(1)

print("\r\nUT CONFIG.-")

n_ch = sitau.ST_GetChannelNumber();

sitau.ST_SetPulser(1, 100)
sitau.ST_SetPulserEnable(1)
print("\r\n Pulser Config:        {0:.0f} ns, {1:d} pulses".format(sitau.ST_GetPulseWidth(), sitau.ST_GetPulsesNumber()), end="", flush=True)
if sitau.ST_GetPulserEnable() == 1: print(" - ENABLED")
else: print(" - DISABLED")

sitau.ST_SetGain(2)
print("\r Gain:                 {0:.2f} dB".format(sitau.ST_GetGain()))

sitau.ST_SetSamplingFrequency(0)
print("\r Sampling Frequency:   {0:.2f} MHz".format(sitau.ST_GetSamplingFrequency()))

sitau.ST_SetMaterialVelocity(3200)
print("\r Material Velocity:    {0:.0f} m/s".format(sitau.ST_GetMaterialVelocity()))

sitau.ST_SetAcqDistance(20)
print("\r Acquisition Distance: {0:.2f} mm".format(sitau.ST_GetAcqDistance()))
print("\r Acquisition Time:     {0:.2f} us".format(sitau.ST_GetAcqTime()))
print("\r\n Acquisition Samples:  {0:d} samples".format(sitau.ST_GetAScanDataNumber()))

# Configura las leyes focales para realizar FMC (Full Matrix Capture)
sitau.ST_SetFullMatrixCapture()
n_focal_laws = sitau.ST_GetFocalLaw_Number()
print("\r Focal Laws Number:    {0:d} focal laws ({1:d} channels)".format(n_focal_laws, n_ch));
   
print("\r\nENCODER CONFIG.-")
id_trigger_encoder = 0
steps_mm_config = 10

# Selecciona el encoder con el que se realiza la adquisición.
sitau.ST_SetEncoderTrigger(id_trigger_encoder)
print("\r\n Encoder Trigger:      Encoder {0:d}".format(sitau.ST_GetEncoderTrigger()))

# Configura los pulsos por milímertros del encoder.
sitau.ST_SetEncoderCalibration(steps_mm_config, id_trigger_encoder)
print("\r Encoder Calibration:  {0:d} steps/mm".format(sitau.ST_GetEncoderCalibration(id_trigger_encoder)))

# Configura la longitud de barrido
sitau.ST_SetScanLengthTrigger(20)
print("\r Scan Length:          {0:.1f} mm".format(sitau.ST_GetScanLengthTrigger()))

# Configura la resolución de barrido
sitau.ST_SetScanResolutionTrigger(1)
print("\r Scan Resolution:      {0:.1f} mm ({1:d} steps)".format(sitau.ST_GetScanResolutionTrigger(), sitau.ST_GetScanResolutionStepsTrigger()))

# Inicializa el contador de todos los encoders a 0.
sitau.ST_SetAllEncoderZero()

# ----------------------------------------------------------------------------
# BUCLE DE ADQUISICION

print("\r\n   'e'/'E' Key: ENCODER ACQUIRE")
print("\r   Other key:   EXIT")

sitau.ST_ConfigTerminalLog()
    
end_app = False
while end_app == False:
    
    if msvcrt.kbhit():
        
        chr = ord(msvcrt.getch())
            
        if chr == ord('e') or chr == ord('E'):         
                        
            last_encoder_value = 0

            # Inicia la adquisicón por encoder
            print("\r\n   STARTING ENCODER TRIGGER...", end="", flush=True)
            result = sitau.ST_StartEncoderScan(id_trigger_encoder)
            if result < 0: end_app = True
            else: print("OK")

            print("\r\n   's'/'S' Key: STOP ENCODER ACQUIRE")
            print("\r   Other key:   EXIT")

            end_acquisition = False
            last_acq_counter = 0
            while end_acquisition == False and end_app == False:

                if msvcrt.kbhit():

                    chr = ord(msvcrt.getch())
                    if chr == ord('s') or chr == ord('S'):

                        # Detiene el proceso de adquisición.
                        sitau.ST_Stop()
                        end_acquisition = True

                        print("\r\n   'e'/'E' Key: ENCODER ACQUIRE")
                        print("\r   Other key:   EXIT")

                    else: end_app = True

                else:

                    # Lectura de datos
                    result, acq_counter = sitau.ST_FullAcquisition()
                  
                    if result == 1:

                        print("\r\n   READING DATA FOCAL LAW...")
                        # Recorre todas las leyes focales
                        for j in range(n_focal_laws):

                            print("\r   READING DATA FOCAL LAW {0:d}...".format(j), end="", flush=True)
                            result, data = sitau.ST_GetBuffer_LastImage(j)

                            # Muestra en pantalla los valor de la primera señal A-Scan
                            for k in range(sitau.ST_GetFocalLaw_AScanNumber(j)):
                                print(" {0:d}".format(data[k]), end="", flush=True)

                            if result < 0: end_app = True
                            else: print("OK")

                        print("\r\n   's'/'S' Key: STOP ENCODER ACQUIRE")
                        print("\r   Other key:   EXIT")

                    else:

                        encoder_value = sitau.ST_GetLastEncoderTriggerMilimiters()
                        if encoder_value != last_encoder_value: 
                            print (" {0:.1f} mm".format(encoder_value), end="", flush=True)

                        last_encoder_value = encoder_value

                        last_acq_counter = acq_counter

            else: end_app = True
 
# -----------------------------------------------------------------------------  
# CIERRA LA COMUNICACION CON EL EQUIPO 

print("\r\nClosing System... ")
sitau.ST_CloseSys()
print("OK")  
   
del sitau

