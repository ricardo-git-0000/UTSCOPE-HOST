/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "tad.h"
#include "uscreg.h"
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "uscconfig.h"
#include "return.h"
#include "usc.h"
#include "log.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */
int USC_IOSpeed (void) {return RLOG(HW_IOSpeed());}
int USC_IOVersion (char *data) {return RLOG(HW_IOVersion(data));}
BYTE USC_GetInfoCodeDLL (void) {return USCInfo.CodeDLL;}
BYTE USC_GetInfoCriticalSection (void) {return USCInfo.CriticalSection;}
void USC_GetInfoUSBTypeString (char *data) {strcpy(data, USCInfo.SpeedUSBDLL);}
BYTE USC_GetInfoOS (void) {return USCInfo.OS;}
BYTE USC_GetInfoCAT (void) {return USCInfo.cat;}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   USC_GetInfoUSBTypeCode
   ======================
Descripcion:
   Lee el tipo del interface USB.

Devuelve: Tipo del interface USB
   0 -> USB 1.1
   1 -> USB 2.0
   (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
BYTE USC_GetInfoUSBTypeCode (void) {return USCInfo.VelUSB;}
/* ----------------------------------------------------------------------
   USC_GetInfoNumChannels
   ======================
Descripcion:
   Lee el numero de canales que soporta la librería.

Devuelve: Numero de canales.
   ---------------------------------------------------------------------- */
BYTE USC_GetInfoNumChannels (void) {return USCInfo.NumChannel;}
/* ----------------------------------------------------------------------
   USC_GetInfoNumGates
   ===================
Descripcion:
   Lee el numero de puertas que soporta la librería.

Devuelve: Numero de puertas.
   ---------------------------------------------------------------------- */
BYTE USC_GetInfoNumGates (void) {return USCInfo.NumGates;}
/* ----------------------------------------------------------------------
   USC_GetInfoInterface
   ====================
Descripcion:
   Lee el tipo de interface que soprta la librería.

Devuelve:
   1 -> USB
   2 -> PC104
   ---------------------------------------------------------------------- */
BYTE USC_GetInfoInterface (void) {return USCInfo.Interface;}
/* ----------------------------------------------------------------------
   USC_GetInfoBW
   =============
Descripcion:
   Lee el ancho de banda que soporta la librería.

Devuelve:
   0 -> Alta frecuencia (300 KHz .. 30 MHz)
   1 -> Baja frecuencia (40 KHz .. 3 MHz) [Aire]
   ---------------------------------------------------------------------- */
int USC_InfoLowFrequencySystem (void) {return gb_usc_low_frequency_system;}
/* ----------------------------------------------------------------------
   USC_GetInfoADResolution
   =======================
Descripcion:
   Lee la resolución del conversior A/D.

Devuelve: El número de bits del conversor A/D.
   ---------------------------------------------------------------------- */
BYTE USC_GetInfoADResolution (void) {return USCInfo.NBits;}

BYTE USC_GetInfoPulseBurst (void) {return USCInfo.n_pulses;}

BYTE USC_GetInfoEMIFilter (void) {return USCInfo.emi_filter;}

BYTE USC_GetInfoAverage (void) {return USCInfo.average;}

BYTE USC_GetInfoSamplingFrequency (void) {return USCInfo.sampling_frequency;}

BYTE USC_GetInfoEncoderTrigger (void) {return USCInfo.encoder_trigger;}

BYTE USC_GetInfoExternalTrigger (void) {return USCInfo.external_trigger;}

BYTE USC_GetInfoPRFTrigger (void) {return USCInfo.prf_trigger;}

BYTE USC_GetInfoTriggerLevel (void) {return USCInfo.trigger_level;}

BYTE USC_GetInfoCompressionFactor (void) {return USCInfo.factor_comp;}

BYTE USC_GetInfoVIDEO (void) {return USCInfo.video;}

BYTE USC_GetInfoEncoderY (void) {return USCInfo.encoder_y;}

int USC_GetInfoGateLinked (void) {return USCInfo_gate_linked;}

BYTE USC_GetInfoGateMinimum (void) {return USCInfo_gate_min;}

/* ----------------------------------------------------------------------
   USC_GetInfoDLLVersion
   =====================
Descripcion:
   Lee la versión de la librería.

Parámetros:
   (*data): Versión de la librería.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoDLLVersion (char *data) {strcpy(data, _USC_VERSION_DLL);}
/* ----------------------------------------------------------------------
   USC_GetInfoUSBDLLVersion
   ========================
Descripcion:
   Lee la versión de la librería de acceso USB.

Parámetros:
   (*data): Versión de la librería USB.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoUSBDLLVersion (char *data) {strcpy(data, USCInfo.VersionUSBDLL);}
/* ----------------------------------------------------------------------
   USC_GetInfoFirmwareName
   =======================
Descripcion:
   Lee el nombre del firmware.

Parámetros:
   (*data): Nombre del firmware.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoFirmwareName (char *data) {strcpy(data, USCInfo.NameBIT);}
/* ----------------------------------------------------------------------
   USC_GetInfoFirmwareFPGA
   =======================
Descripcion:
   Lee el tipo del dispositivo que contiene el firmware.

Parámetros:
   (*data): Tipo del dispositivo que contiene el firmware.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoFirmwareFPGA (char *data) {strcpy(data, USCInfo.FPGABIT);}
/* ----------------------------------------------------------------------
   USC_GetInfoFirmwareDate
   =======================
Descripcion:
   Lee la fecha del firmware.

Parámetros:
   (*data): Fecha del firmware.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoFirmwareDate (char *data) {strcpy(data, USCInfo.DateBIT);}
/* ----------------------------------------------------------------------
   USC_GetInfoFirmwareHora
   =======================
Descripcion:
   Lee la hora del firmware.

Parámetros:
   (*data): Hora del firmware.
            Se debe pasar como parámetro una cadena de 20 caracteres.
   ---------------------------------------------------------------------- */
void USC_GetInfoFirmwareTime (char *data) {strcpy(data, USCInfo.TimeBIT);}

