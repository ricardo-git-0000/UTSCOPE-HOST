// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "uscconfig_v0.h"
#include "usccalgain.h"

#include "errusc.h"
#include "usc.h"
#include "uscreg.h"
#include "log.h"
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "hwusc_config_v1.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================
/* ----------------------------------------------------------------------
   USC_LoadConfig
   ==============
Descripcion:
   Carga la configuracion desde un archivo. El archivo debe haber sido creado
   previamente con la funcion 'USC_SaveConfig'.

Parametros:
   (*file): Nombre del archivo.
   (*date): Devuelve la fecha y hora en la que la configuracion fue salvada.
            El formato es una cadena de caracteres (dd/mm/YYYY HH:MM:SS).
            El tamaño de esta cadena debe ser de 20 caracteres.

Devuelve:
   - La última posición leida en el archivo.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
long USC_LoadConfig_v0 (char *file, char *date, long filepos)
{
FILE *f;
BYTE data;
ULONG data_ulong;
char str[50];
long result;
TUSCInfo_v0 tUSCInfo;
TChannel_v0 tUSC, tCh[USC_NUM_CHANNEL];
TCommon_v0 tCOM;
TCalGain tCalGain[USC_NUM_CHANNEL];
int i, j;

    if (file == NULL) return ELOG("Error abriendo archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);
   if (!FileExists(AnsiString(file))) return ELOG("Error abriendo archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);
    if ((result = HW_LoadConfig_v1(file, date, filepos)) < 0) return (int)RLOG((int)result);
    if ((f = fopen(file,"rb")) == NULL) return ELOG("Error abriendo archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);
    if (fseek(f, result, SEEK_SET) != 0) return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);

// Versión
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCFG) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((char*)str,USCVERSION_v0_SIZE,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Inicio de configuracion
   memset(str,0,30);
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCFG) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((char*)str,USCCFG_v0_SIZE,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (strcmp(str,USCCFG_v0) != 0) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Datos de informacion Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data_ulong != sizeof(TUSCInfo_v0)) {fclose(f); ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);}
    if (fread((TUSCInfo_v0*)&tUSCInfo,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Registros HW Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data_ulong != sizeof(TChannel_v0)) {fclose(f); ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);}
    if (fread((TChannel_v0*)&tUSC,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Registros Load Ultrascope
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data_ulong != sizeof(TChannel_v0)*USC_NUM_CHANNEL) {fclose(f); ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);}
    if (fread((TChannel_v0*)&tCh,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Registros Load Ultrascope comunes a los canales
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data_ulong != sizeof(TCommon_v0)) {fclose(f); ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);}
    if (fread((TCommon_v0*)&tCOM,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Curva de ganancia
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_iCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((ULONG*)&data_ulong,sizeof(ULONG),1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data_ulong != sizeof(TCalGain)*USC_NUM_CHANNEL) {fclose(f); ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);}
    if (fread((TCalGain*)&tCalGain,data_ulong,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCAMPO) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

// Fin de configuracion
    if (fread((BYTE*)&data,1,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (data != USCCFG_v0_fCFG) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (fread((char*)str,USCCFG_v0_SIZE,1,f) != 1) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}
    if (strcmp(str,USCCFG) != 0) {fclose(f); return ELOG("Error formato de archivo de configuracion (.CFG), acceso al archivo incorrecto.",EUSC_FILE);}

    fgetpos(f,(fpos_t*)&result);

    fclose(f);

   if (usc_gb_no_hw)
   {
      USCInfo.VelUSB = tUSCInfo.VelUSB;
      USCInfo.NumChannel = tUSCInfo.NumChannel;
      USCInfo.NumGates = tUSCInfo.NumGates;
      USCInfo.Interface = tUSCInfo.Interface;
      USCInfo.OS = tUSCInfo.OS;
//    unsigned char LowBW;
      USCInfo.NBits = tUSCInfo.NBits;
      USCInfo.CriticalSection = tUSCInfo.CriticalSection;
      USCInfo.CodeDLL = tUSCInfo.CodeDLL;
      USCInfo.n_pulses = tUSCInfo.n_pulses;
      USCInfo.emi_filter = tUSCInfo.emi_filter;
      USCInfo.average = tUSCInfo.average;
      USCInfo.cat = tUSCInfo.cat;
      USCInfo.sampling_frequency = tUSCInfo.sampling_frequency;
      USCInfo.encoder_trigger = tUSCInfo.encoder_trigger;
      USCInfo.external_trigger = tUSCInfo.external_trigger;
      USCInfo.prf_trigger = tUSCInfo.prf_trigger;
      USCInfo.trigger_level = tUSCInfo.trigger_level;
      USCInfo.factor_comp = tUSCInfo.factor_comp;
      USCInfo.video = tUSCInfo.video;
      USCInfo.encoder_y = tUSCInfo.encoder_y;
      memcpy(USCInfo.VersionDLL, tUSCInfo.VersionDLL, 255);
      memcpy(USCInfo.VersionUSBDLL, tUSCInfo.VersionUSBDLL, 255);
      memcpy(USCInfo.SpeedUSBDLL, tUSCInfo.SpeedUSBDLL, 255);
      memcpy(USCInfo.NameBIT, tUSCInfo.NameBIT, 255);
      memcpy(USCInfo.FPGABIT, tUSCInfo.FPGABIT, 255);
      memcpy(USCInfo.DateBIT, tUSCInfo.DateBIT, 255);
      memcpy(USCInfo.TimeBIT, tUSCInfo.TimeBIT, 255);
    }

   USC._Delay = tUSC._Delay;    // ms
   USC._GainRF = tUSC._GainRF;
   USC._TAdq = tUSC._TAdq;     // µs
   USC._USCNMu = tUSC._USCNMu;
   USC._Ganancia = tUSC._Ganancia;
   USC._GananciaCAT = tUSC._GananciaCAT;
   USC._FactorGAN = tUSC._FactorGAN;
   USC._Frec_P = tUSC._Frec_P;    // MHz
   USC._Frec_B = tUSC._Frec_A;    // MHz
   USC._Frec_A = tUSC._Delay;    // MHz
//   USC._FrecM = tUSC._FrecM;
   USC._USCSRate = tUSC._USCSRate;
   USC._EscalaVID = tUSC._EscalaVID;
   USC._acqMode = tUSC._acqMode;
   for (j=0; j<USC_NUM_GATES && j<USC_v0_NUM_GATES; j++)
   {
      USC._Gate[j].TIni = tUSC._Gate[j].TIni; // microsec
      USC._Gate[j].TFin = tUSC._Gate[j].TIni;
      USC._Gate[j].NMIni = tUSC._Gate[j].TIni;
      USC._Gate[j].NMFin = tUSC._Gate[j].TIni;
      USC._Gate[j].Apk_App = tUSC._Gate[j].TIni;
      USC._Gate[j].Umbral = tUSC._Gate[j].TIni;
      USC._Gate[j].Tipo = tUSC._Gate[j].TIni;      // true : maximo; false: minimo
      USC._Gate[j].Enable = tUSC._Gate[j].TIni;
      USC._Gate[j].peak = tUSC._Gate[j].TIni;
      USC._Gate[j].Apk = tUSC._Gate[j].TIni;              //amplitud pico ventanas
      USC._Gate[j].NMpk = tUSC._Gate[j].TIni;              //tiempo pico ventanas
      USC._Gate[j].Tpk = tUSC._Gate[j].TIni;
   }
   USC._FiltroRF = tUSC._FiltroRF;
   USC._FiltroEMI = tUSC._FiltroEMI;
   if (tUSC._FiltroEMI)
   {
      USC._FiltroEMIHW = tUSC._FiltroEMIHW;
      USC._FiltroEMISW = tUSC._FiltroEMISW;
   }
   else
   {
      USC._FiltroEMIHW = 0;
      USC._FiltroEMISW = 0;
   }
   if (tUSC._NFiltroEMI > USC_MAX_NEMI) tUSC._NFiltroEMI = USC_MAX_NEMI;
   if (tUSC._NFiltroEMI < USC_MIN_NEMI) tUSC._NFiltroEMI = USC_MIN_NEMI;
   USC._NFiltroEMI = tUSC._NFiltroEMI;
   USC._Promedio = tUSC._Promedio;
   USC._NPromedio = tUSC._NPromedio;
   USC._NumDatos = tUSC._NumDatos;
   USC._Reject = tUSC._Reject;
   USC._PES = tUSC._PES;
   USC._GateEnlaza_NMuIni = tUSC._GateEnlaza_NMuIni;
   USC._EncoderAScanX = tUSC._EncoderAScanX;
   USC._EncoderAScanY = tUSC._EncoderAScanY;
   USC._AScan_Count = tUSC._AScan_Count;
   USC._AScan = tUSC._AScan;
   USC._DataUpdate = tUSC._DataUpdate;

    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
      Ch[i]._Delay = tCh[i]._Delay;    // ms
      Ch[i]._GainRF = tCh[i]._GainRF;
      Ch[i]._TAdq = tCh[i]._TAdq;     // µs
      Ch[i]._USCNMu = tCh[i]._USCNMu;
      Ch[i]._Ganancia = tCh[i]._Ganancia;
      Ch[i]._GananciaCAT = tCh[i]._GananciaCAT;
      Ch[i]._FactorGAN = tCh[i]._FactorGAN;
      Ch[i]._Frec_P = tCh[i]._Frec_P;    // MHz
      Ch[i]._Frec_B = tCh[i]._Frec_A;    // MHz
      Ch[i]._Frec_A = tCh[i]._Delay;    // MHz
//      Ch[i]._FrecM = tCh[i]._FrecM;
      Ch[i]._USCSRate = tCh[i]._USCSRate;
      Ch[i]._EscalaVID = tCh[i]._EscalaVID;
      Ch[i]._acqMode = tCh[i]._acqMode;
      for (j=0; j<USC_NUM_GATES && j<USC_v0_NUM_GATES; j++)
      {
         Ch[i]._Gate[j].TIni = tCh[i]._Gate[j].TIni; // microsec
         Ch[i]._Gate[j].TFin = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].NMIni = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].NMFin = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].Apk_App = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].Umbral = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].Tipo = tCh[i]._Gate[j].TIni;      // true : maximo; false: minimo
         Ch[i]._Gate[j].Enable = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].peak = tCh[i]._Gate[j].TIni;
         Ch[i]._Gate[j].Apk = tCh[i]._Gate[j].TIni;              //amplitud pico ventanas
         Ch[i]._Gate[j].NMpk = tCh[i]._Gate[j].TIni;              //tiempo pico ventanas
         Ch[i]._Gate[j].Tpk = tCh[i]._Gate[j].TIni;
      }
      Ch[i]._FiltroRF = tCh[i]._FiltroRF;
      Ch[i]._FiltroEMI = tCh[i]._FiltroEMI;
      if (tCh[i]._FiltroEMI)
      {
         Ch[i]._FiltroEMIHW = tCh[i]._FiltroEMIHW;
         Ch[i]._FiltroEMISW = tCh[i]._FiltroEMISW;
      }
      else
      {
         Ch[i]._FiltroEMIHW = 0;
         Ch[i]._FiltroEMISW = 0;
      }
      if (tUSC._NFiltroEMI > USC_MAX_NEMI) tUSC._NFiltroEMI = USC_MAX_NEMI;
      if (tUSC._NFiltroEMI < USC_MIN_NEMI) tUSC._NFiltroEMI = USC_MIN_NEMI;
      Ch[i]._NFiltroEMI = tCh[i]._NFiltroEMI;
      Ch[i]._Promedio = tCh[i]._Promedio;
      Ch[i]._NPromedio = tCh[i]._NPromedio;
      Ch[i]._NumDatos = tCh[i]._NumDatos;
      Ch[i]._Reject = tCh[i]._Reject;
      Ch[i]._PES = tCh[i]._PES;
      Ch[i]._GateEnlaza_NMuIni = tCh[i]._GateEnlaza_NMuIni;
      Ch[i]._EncoderAScanX = tCh[i]._EncoderAScanX;
      Ch[i]._EncoderAScanY = tCh[i]._EncoderAScanY;
      Ch[i]._AScan_Count = tCh[i]._AScan_Count;
      Ch[i]._AScan = tCh[i]._AScan;
      Ch[i]._DataUpdate = tCh[i]._DataUpdate;

        // Variables que deben inicializarse
        for (j=0; j<USC_NUM_GATES; j++)
        {
            Ch[i]._Gate[j].Apk_App = 0;
            Ch[i]._Gate[j].peak = 0;
            Ch[i]._Gate[j].Apk = 0;
            Ch[i]._Gate[j].NMpk = 0;
            Ch[i]._Gate[j].Tpk = 0;
        }
        Ch[i]._NumDatos = 0;
        Ch[i]._PES = 0;
        Ch[i]._GateEnlaza_NMuIni = 0;
        Ch[i]._EncoderAScanX = 0;
        Ch[i]._EncoderAScanY = 0;
        Ch[i]._AScan_Count = 0;
        Ch[i]._AScan = NULL;
        Ch[i]._DataUpdate = 0;
    }
    COM._GainRFdB = tCOM._GainRFdB;
    COM.USC_GainRFdB = tCOM.USC_GainRFdB;
    COM._AmpP = tCOM._AmpP;
    COM.USC_AmpP = tCOM.USC_AmpP;
    COM._NumDatosAScan = tCOM._NumDatosAScan;
    COM._Multicanal = tCOM._Multicanal;

// Características limitadas ...................................................
    if (!USCInfo.n_pulses)
    {
        hwREG.WMM.REG.WPUL.BIT.NPUL = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WMM.REG.WPUL.BIT.NPUL = 0;
    }
    if (!USCInfo.emi_filter)
    {
        USC._FiltroEMI = USC._FiltroEMIHW = USC._FiltroEMISW = 0;
        for (i=0; i<USC_NUM_CHANNEL; i++)
            Ch[i]._FiltroEMI = Ch[i]._FiltroEMIHW = Ch[i]._FiltroEMISW = 0;
        hwREG.WRCO.BIT.EMI = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.EMI = 0;
    }

    if (!USCInfo.average) USC._Promedio = 0;
    if (!USCInfo.cat)
    {
        hwREG.WMM.REG.WNCAT.BIT.ENCAT = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WMM.REG.WNCAT.BIT.ENCAT = 0;
    }
    if (!USCInfo.sampling_frequency)
    {
        for (i=0; i<HW_NUM_CHANNEL; i++) HW_LoadWTS_D(1,i);
    }
    if (!USCInfo.trigger_level)
    {
        hwREG.WRCO.BIT.NIVEL = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.NIVEL = 0;
    }
    if (!USCInfo.factor_comp)
    {
        hwREG.WTS.BIT.R = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WTS.BIT.R = 0;
    }
    if (!USCInfo.video)
    {
        hwREG.WRCO.BIT.MODO = 1;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.MODO = 1;
        USC._acqMode = USC_ADQMODE_RF;
        for (i=0; i<USC_NUM_CHANNEL; i++) Ch[i]._acqMode = USC_ADQMODE_RF;
        gb_acq_mode_ant = USC_ADQMODE_RF;
    }
    if (!USCInfo_gate_linked)
    {
        hwREG.WMM.REG.WCOW.BIT.LIGA = 0;
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WMM.REG.WCOW.BIT.LIGA = 0;
    }

    hwREG.WRCO.BIT.DISP = 0;
    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.DISP = 0;
    
// Características limitadas ...................................................

//    USC_SetEncoderTrigger(0);

    return result;
}

