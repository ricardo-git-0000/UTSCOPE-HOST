// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "uscconfig.h"
#include "fileformat.h"
#include "uscconfig_v1.h"
#include "usccalgain.h"

#include "errusc.h"
#include "usc.h"
#include "uscreg.h"
#include "log.h"
#include "hw_v1.h"
#include "hwreg_v1.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

TUSC_ConfigData gb_usc_cfg;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

int USC_SetConfig (void);

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void USC_ClearConfigData (void)
{
   gb_usc_cfg.eeprom.data.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_UpdateConfigData_v1 (void)
{
int i, n_data;

   USC_ClearConfigData();

// .............................................................................
   gb_usc_cfg.USCInfo.VelUSB = gb_usc_cfg_v1.USCInfo.VelUSB;
   gb_usc_cfg.USCInfo.NumChannel = gb_usc_cfg_v1.USCInfo.NumChannel;
   gb_usc_cfg.USCInfo.NumGates = gb_usc_cfg_v1.USCInfo.NumGates;
   gb_usc_cfg.USCInfo.Interface = gb_usc_cfg_v1.USCInfo.Interface;
   gb_usc_cfg.USCInfo.OS = gb_usc_cfg_v1.USCInfo.OS;
   gb_usc_cfg.USCInfo.NBits = gb_usc_cfg_v1.USCInfo.NBits;
   gb_usc_cfg.USCInfo.CriticalSection = gb_usc_cfg_v1.USCInfo.CriticalSection;
   gb_usc_cfg.USCInfo.CodeDLL = gb_usc_cfg_v1.USCInfo.CodeDLL;
   gb_usc_cfg.USCInfo.emi_filter = gb_usc_cfg_v1.USCInfo.emi_filter;
   gb_usc_cfg.USCInfo.average = gb_usc_cfg_v1.USCInfo.average;
   gb_usc_cfg.USCInfo.cat = gb_usc_cfg_v1.USCInfo.cat;
   gb_usc_cfg.USCInfo.n_pulses = gb_usc_cfg_v1.USCInfo.n_pulses;
   gb_usc_cfg.USCInfo.sampling_frequency = gb_usc_cfg_v1.USCInfo.sampling_frequency;
   gb_usc_cfg.USCInfo.encoder_trigger = gb_usc_cfg_v1.USCInfo.encoder_trigger;
   gb_usc_cfg.USCInfo.external_trigger = gb_usc_cfg_v1.USCInfo.external_trigger;
   gb_usc_cfg.USCInfo.prf_trigger = gb_usc_cfg_v1.USCInfo.prf_trigger;
   gb_usc_cfg.USCInfo.trigger_level = gb_usc_cfg_v1.USCInfo.trigger_level;
   gb_usc_cfg.USCInfo.factor_comp = gb_usc_cfg_v1.USCInfo.factor_comp;
   gb_usc_cfg.USCInfo.video = gb_usc_cfg_v1.USCInfo.video;
   gb_usc_cfg.USCInfo.encoder_y = gb_usc_cfg_v1.USCInfo.encoder_y;
   gb_usc_cfg.USCInfo.factor_comp = gb_usc_cfg_v1.USCInfo.factor_comp;

   if (sizeof(gb_usc_cfg.USCInfo.VersionDLL) < sizeof(gb_usc_cfg_v1.USCInfo.VersionDLL))
      n_data = sizeof(gb_usc_cfg.USCInfo.VersionDLL);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.VersionDLL);
   memcpy(gb_usc_cfg.USCInfo.VersionDLL, gb_usc_cfg_v1.USCInfo.VersionDLL, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.VersionUSBDLL) < sizeof(gb_usc_cfg_v1.USCInfo.VersionUSBDLL))
      n_data = sizeof(gb_usc_cfg.USCInfo.VersionUSBDLL);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.VersionUSBDLL);
   memcpy(gb_usc_cfg.USCInfo.VersionUSBDLL, gb_usc_cfg_v1.USCInfo.VersionUSBDLL, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.SpeedUSBDLL) < sizeof(gb_usc_cfg_v1.USCInfo.SpeedUSBDLL))
      n_data = sizeof(gb_usc_cfg.USCInfo.SpeedUSBDLL);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.SpeedUSBDLL);
   memcpy(gb_usc_cfg.USCInfo.SpeedUSBDLL, gb_usc_cfg_v1.USCInfo.SpeedUSBDLL, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.NameBIT) < sizeof(gb_usc_cfg_v1.USCInfo.NameBIT))
      n_data = sizeof(gb_usc_cfg.USCInfo.NameBIT);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.NameBIT);
   memcpy(gb_usc_cfg.USCInfo.NameBIT, gb_usc_cfg_v1.USCInfo.NameBIT, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.FPGABIT) < sizeof(gb_usc_cfg_v1.USCInfo.FPGABIT))
      n_data = sizeof(gb_usc_cfg.USCInfo.FPGABIT);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.FPGABIT);
   memcpy(gb_usc_cfg.USCInfo.FPGABIT, gb_usc_cfg_v1.USCInfo.FPGABIT, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.DateBIT) < sizeof(gb_usc_cfg_v1.USCInfo.DateBIT))
      n_data = sizeof(gb_usc_cfg.USCInfo.DateBIT);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.DateBIT);
   memcpy(gb_usc_cfg.USCInfo.DateBIT, gb_usc_cfg_v1.USCInfo.DateBIT, n_data);

   if (sizeof(gb_usc_cfg.USCInfo.TimeBIT) < sizeof(gb_usc_cfg_v1.USCInfo.TimeBIT))
      n_data = sizeof(gb_usc_cfg.USCInfo.TimeBIT);
   else n_data = sizeof(gb_usc_cfg_v1.USCInfo.TimeBIT);
   memcpy(gb_usc_cfg.USCInfo.TimeBIT, gb_usc_cfg_v1.USCInfo.TimeBIT, n_data);

// .............................................................................
   gb_usc_cfg.USC._Delay = gb_usc_cfg_v1.USC._Delay;
   gb_usc_cfg.USC._GainRF = gb_usc_cfg_v1.USC._GainRF;
   gb_usc_cfg.USC._TAdq = gb_usc_cfg_v1.USC._TAdq;
   gb_usc_cfg.USC._USCNMu = gb_usc_cfg_v1.USC._USCNMu;
   gb_usc_cfg.USC._Ganancia = gb_usc_cfg_v1.USC._Ganancia;
   gb_usc_cfg.USC._GananciaCAT = gb_usc_cfg_v1.USC._GananciaCAT;
   gb_usc_cfg.USC._FactorGAN = gb_usc_cfg_v1.USC._FactorGAN;
   gb_usc_cfg.USC._Frec_P = gb_usc_cfg_v1.USC._Frec_P;
   gb_usc_cfg.USC._Frec_B = gb_usc_cfg_v1.USC._Frec_B;
   gb_usc_cfg.USC._Frec_A = gb_usc_cfg_v1.USC._Frec_A;
   gb_usc_cfg.USC._USCSRate = gb_usc_cfg_v1.USC._USCSRate;
   gb_usc_cfg.USC._EscalaVID = gb_usc_cfg_v1.USC._EscalaVID;
   gb_usc_cfg.USC._acqMode = gb_usc_cfg_v1.USC._acqMode;
   gb_usc_cfg.USC._FiltroRF = gb_usc_cfg_v1.USC._FiltroRF;
   gb_usc_cfg.USC._FiltroEMI = gb_usc_cfg_v1.USC._FiltroEMI;
   gb_usc_cfg.USC._FiltroEMIHW = gb_usc_cfg_v1.USC._FiltroEMIHW;
   gb_usc_cfg.USC._FiltroEMISW = gb_usc_cfg_v1.USC._FiltroEMISW;
   gb_usc_cfg.USC._NFiltroEMI = gb_usc_cfg_v1.USC._NFiltroEMI;
   gb_usc_cfg.USC._Promedio = gb_usc_cfg_v1.USC._Promedio;
   gb_usc_cfg.USC._NPromedio = gb_usc_cfg_v1.USC._NPromedio;
   gb_usc_cfg.USC._NumDatos = gb_usc_cfg_v1.USC._NumDatos;
   gb_usc_cfg.USC._Reject = gb_usc_cfg_v1.USC._Reject;
   gb_usc_cfg.USC._PES = gb_usc_cfg_v1.USC._PES;
   gb_usc_cfg.USC._GateEnlaza_NMuIni = gb_usc_cfg_v1.USC._GateEnlaza_NMuIni;
   gb_usc_cfg.USC._EncoderAScanX = gb_usc_cfg_v1.USC._EncoderAScanX;
   gb_usc_cfg.USC._EncoderAScanY = gb_usc_cfg_v1.USC._EncoderAScanY;
   gb_usc_cfg.USC._AScan_Count = gb_usc_cfg_v1.USC._AScan_Count;
   gb_usc_cfg.USC._DataUpdate = gb_usc_cfg_v1.USC._DataUpdate;
   if (sizeof(gb_usc_cfg.USC._Gate) < sizeof(gb_usc_cfg_v1.USC._Gate))
      n_data = sizeof(gb_usc_cfg.USC._Gate);
   else n_data = sizeof(gb_usc_cfg_v1.USC._Gate);
   for (i=0; i<n_data; i++)
   {
      gb_usc_cfg.USC._Gate[i].TIni = gb_usc_cfg_v1.USC._Gate[i].TIni;
      gb_usc_cfg.USC._Gate[i].TFin = gb_usc_cfg_v1.USC._Gate[i].TFin;
      gb_usc_cfg.USC._Gate[i].NMIni = gb_usc_cfg_v1.USC._Gate[i].NMIni;
      gb_usc_cfg.USC._Gate[i].NMFin = gb_usc_cfg_v1.USC._Gate[i].NMFin;
      gb_usc_cfg.USC._Gate[i].Apk_App = gb_usc_cfg_v1.USC._Gate[i].Apk_App;
      gb_usc_cfg.USC._Gate[i].Umbral = gb_usc_cfg_v1.USC._Gate[i].Umbral;
      gb_usc_cfg.USC._Gate[i].Tipo = gb_usc_cfg_v1.USC._Gate[i].Tipo;
      gb_usc_cfg.USC._Gate[i].Enable = gb_usc_cfg_v1.USC._Gate[i].Enable;
      gb_usc_cfg.USC._Gate[i].peak = gb_usc_cfg_v1.USC._Gate[i].peak;
      gb_usc_cfg.USC._Gate[i].Apk = gb_usc_cfg_v1.USC._Gate[i].Apk;
      gb_usc_cfg.USC._Gate[i].NMpk = gb_usc_cfg_v1.USC._Gate[i].NMpk;
      gb_usc_cfg.USC._Gate[i].Tpk = gb_usc_cfg_v1.USC._Gate[i].Tpk;
   }

// .............................................................................
   gb_usc_cfg.COM._USCOpen = gb_usc_cfg_v1.COM._USCOpen;
   gb_usc_cfg.COM.USC_GainRFdB = gb_usc_cfg_v1.COM.USC_GainRFdB;
   gb_usc_cfg.COM._GainRFdB = gb_usc_cfg_v1.COM._GainRFdB;
   gb_usc_cfg.COM._AScanCounter = gb_usc_cfg_v1.COM._AScanCounter;
   gb_usc_cfg.COM._IniAScanCounter = gb_usc_cfg_v1.COM._IniAScanCounter;
   gb_usc_cfg.COM._AScanPerdidas = gb_usc_cfg_v1.COM._AScanPerdidas;
   gb_usc_cfg.COM._Multicanal = gb_usc_cfg_v1.COM._Multicanal;
   gb_usc_cfg.COM._NumDatosAScan = gb_usc_cfg_v1.COM._NumDatosAScan;
   gb_usc_cfg.COM._AmpP = gb_usc_cfg_v1.COM._AmpP;
   gb_usc_cfg.COM.USC_AmpP = gb_usc_cfg_v1.COM.USC_AmpP;
   gb_usc_cfg.COM._SignENCX = gb_usc_cfg_v1.COM._SignENCX;
   gb_usc_cfg.COM._SignENCY = gb_usc_cfg_v1.COM._SignENCY;

// .............................................................................
   if (sizeof(gb_usc_cfg.CalGain.curva) < sizeof(gb_usc_cfg_v1.CalGain[0].curva))
      n_data = sizeof(gb_usc_cfg.CalGain.curva);
   else n_data = sizeof(gb_usc_cfg_v1.CalGain[0].curva);
   for (i=0; i<n_data; i++)
   {
      gb_usc_cfg.CalGain.curva[i].high = gb_usc_cfg_v1.CalGain[0].curva[i].high;
      gb_usc_cfg.CalGain.curva[i].da = gb_usc_cfg_v1.CalGain[0].curva[i].da;
      gb_usc_cfg.CalGain.curva[i].gainCAT = gb_usc_cfg_v1.CalGain[0].curva[i].gainCAT;
      gb_usc_cfg.CalGain.curva[i].factor = gb_usc_cfg_v1.CalGain[0].curva[i].factor;
   }
   gb_usc_cfg.CalGain.ok = gb_usc_cfg_v1.CalGain[0].ok;
   gb_usc_cfg.CalGain.GainAD = gb_usc_cfg_v1.CalGain[0].GainAD;
   gb_usc_cfg.CalGain.tg = gb_usc_cfg_v1.CalGain[0].tg;

// .............................................................................
   gb_usc_cfg.eeprom.ok = gb_usc_cfg_v1.eeprom.ok;
   gb_usc_cfg.eeprom.n_data = gb_usc_cfg_v1.eeprom.n_data;
   gb_usc_cfg.eeprom.data = gb_usc_cfg_v1.eeprom.data;

// .............................................................................
   gb_usc_cfg_v1.eeprom.data.clear();

   return EUSC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
INT64 USC_LoadConfigData (TFileStream *f)
{
unsigned char data;
//unsigned short data_ushort;
int data_int;
char str[50];
int i, j, result;
INT64 n_bytes;

	if (f == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- DATE, TIME

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- USC library Version

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

// Datos de informacion Ultrascope
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.VelUSB)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.NumChannel)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.NumGates)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.Interface)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.OS)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.CriticalSection)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.CodeDLL)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.n_pulses)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.emi_filter)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.average)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.cat)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.sampling_frequency)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.encoder_trigger)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.external_trigger)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.prf_trigger)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.trigger_level)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.factor_comp)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.video)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USCInfo.encoder_y)) < 0) return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.VersionDLL, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.VersionUSBDLL, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.SpeedUSBDLL, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.NameBIT, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.FPGABIT, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.DateBIT, 255)) < 0)
      return RLOG(result);
   if ((result = ReadField (f, gb_usc_cfg.USCInfo.TimeBIT, 255)) < 0)
      return RLOG(result);

// Registros HW Ultrascope
   if ((result = ReadField (f, &gb_usc_cfg.USC._Delay)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._GainRF)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._TAdq)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._USCNMu)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Ganancia)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._GananciaCAT)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._FactorGAN)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Frec_P)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Frec_B)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Frec_A)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._USCSRate)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._EscalaVID)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._acqMode)) < 0) return RLOG(result);

   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
   if (data_int > USC_NUM_GATES) return ELOG(charEUSC_FILE,EUSC_FILE);
   for (i=0; i<data_int; i++)
   {
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].TIni)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].TFin)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].NMIni)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].NMFin)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Apk_App)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Umbral)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Tipo)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Enable)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].peak)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Apk)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].NMpk)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.USC._Gate[i].Tpk)) < 0) return RLOG(result);
   }

   if ((result = ReadField (f, &gb_usc_cfg.USC._FiltroRF)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._FiltroEMI)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._FiltroEMIHW)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._FiltroEMISW)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._NFiltroEMI)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Promedio)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._NPromedio)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._NumDatos)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._Reject)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._PES)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._GateEnlaza_NMuIni)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._EncoderAScanX)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._EncoderAScanY)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._AScan_Count)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.USC._DataUpdate)) < 0) return RLOG(result);

// Registros Load Ultrascope comunes a los canales
   if ((result = ReadField (f, &gb_usc_cfg.COM._USCOpen)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM.USC_GainRFdB)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._GainRFdB)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._AScanCounter)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._IniAScanCounter)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._AScanPerdidas)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._Multicanal)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._NumDatosAScan)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._AmpP)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM.USC_AmpP)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._SignENCX)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.COM._SignENCY)) < 0) return RLOG(result);

// Curva de ganancia
   if ((result = ReadField (f, &gb_usc_cfg.CalGain.ok)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.CalGain.GainAD)) < 0) return RLOG(result);
   if ((result = ReadField (f, &gb_usc_cfg.CalGain.tg)) < 0) return RLOG(result);
   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
   if (data_int > NUM_CURVA_GAIN) return ELOG(charEUSC_FILE,EUSC_FILE);
   for (i=0; i<data_int; i++)
   {
      if ((result = ReadField (f, &gb_usc_cfg.CalGain.curva[i].high)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.CalGain.curva[i].da)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.CalGain.curva[i].gainCAT)) < 0) return RLOG(result);
      if ((result = ReadField (f, &gb_usc_cfg.CalGain.curva[i].factor)) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = USCCFG_SIZE + 1;
   memset(str, 0, n_bytes);
   if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = sizeof(data);
   if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (data != USCCFG_fCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

// EEPROM ______________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_iCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = USCCFG_EEP_SIZE + 1;
	memset(str, 0, n_bytes);
	if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (strcmp(str,USCCFG_EEP) != 0) return EUSC_NONE;

// EEPROM ______________________________________________________________________
// ----- Config Data

   if ((result = ReadField (f, &gb_usc_cfg.eeprom.n_data)) < 0) return RLOG(result);
//   if (gb_usc_eeprom.ok && gb_usc_cfg.eeprom.n_data > 0)
   if (gb_usc_cfg.eeprom.n_data > 0)
   {
//      if ((result = ReadField (f, &data_ushort)) < 0) return RLOG(result);
      gb_usc_cfg.eeprom.data.resize(gb_usc_cfg.eeprom.n_data);
//      gb_usc_cfg.eeprom.n_data = data_ushort;
      if ((result = ReadField (f, &gb_usc_cfg.eeprom.data[0], (unsigned long)gb_usc_cfg.eeprom.n_data)) < 0)
         return RLOG(result);
   }

// EEPROM ______________________________________________________________________
// ----- Mark File End

   n_bytes = USCCFG_EEP_SIZE + 1;
   memset(str, 0, n_bytes);
   if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (strcmp(str,USCCFG_EEP) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = sizeof(data);
   if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (data != USCCFG_fCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

   return f->Position;
}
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
INT64 USC_LoadConfig (char *file, INT64 file_position)
{
INT64 new_file_position;
int id_version = -1, result;
char data;
TFileStream *f = NULL;
char str[255];
INT64 n_bytes;

	if (file == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);
   if (!FileExists(AnsiString(file))) return ELOG(charEUSC_FILE,EUSC_FILE);

   if ((f = OpenFileStream(file, FS_OpenRead)) == NULL) return ELOG(charEUSC_FILE, EUSC_FILE);

try
{
//   if ((f = new TFileStream(file, FS_OpenRead)) == NULL) return ELOG(charEUSC_FILE, EUSC_FILE);

	if (file_position >= 0)
   {
      if (f->Seek(file_position, soBeginning) != file_position) return ELOG(charEUSC_FILE,EUSC_FILE);
   }
   else
   {
      if (f->Seek((INT64)0, soEnd) != f->Size) return ELOG(charEUSC_FILE,EUSC_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (f->Read((char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (data != USCCFG_iCFG) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = USCCFG_SIZE + 1;
	memset(str, 0, n_bytes);
	if (f->Read((char*)str, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);
	if (strcmp(str,USCCFG) != 0) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if ((result = ReadField (f, str, 255)) < 0)
   {
      if (f != NULL)
      {
         FlushFileBuffers((HANDLE)f);
         delete f;
      }
      f = NULL;
	   if ((new_file_position = USC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0)
         return RLOG((int)new_file_position);
   }

// ----- Format File

   if (id_version == -1)
   {
      if (str[15] == '2')
      {
         if ((new_file_position = USC_LoadConfigData(f)) < 0)
            return RLOG((int)new_file_position);

         if (f != NULL)
         {
            FlushFileBuffers((HANDLE)f);
            delete f;
         }
         f = NULL;
         if ((new_file_position = HW_LoadConfig(file, new_file_position)) < 0)
            return (int)RLOG((int)new_file_position);

         id_version = 2;
      }
      else
      {
         if (f != NULL)
         {
            FlushFileBuffers((HANDLE)f);
            delete f;
         }
         f = NULL;
         if ((new_file_position = USC_LoadConfig_v1(file, &id_version, (long)file_position)) < 0)
            return RLOG((int)new_file_position);
      }
   }

   switch(id_version)
   {
   case 0: break;
   case 1:
      if ((result = USC_UpdateConfigData_v1()) < 0) return RLOG(result);
      break;
   case 2: break;
   default: return ELOG(charEUSC_FILE,EUSC_FILE); break;
   }

//   if ((result = USC_SetConfig()) < 0) return RLOG(result);
}
__finally
{
   if (f != NULL)
   {
      FlushFileBuffers((HANDLE)f);
      delete f;
   }
   f = NULL;
}
   return new_file_position;
}
/* ----------------------------------------------------------------------
   USC_SaveConfig
   ==============
Descripcion:
   Salva la configuracion actual en una archivo.

Parametros:
   (*file): Nombre del archivo

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
//INT64 USC_SaveConfig (char *file, INT64 file_position)
INT64 USC_SaveConfig (TFileStream *f, INT64 file_position)
{
//TFileStream *f = NULL;
INT64 n_bytes, new_file_position;
uint8 data;
unsigned short data_ushort;
int i, j, result, data_int;
float data_float;
unsigned short aux_us;
int aux_i, n_encoder;
time_t fh;
char str[255];

	if (f == NULL) return ELOG(charEUSC_FILE,EUSC_FILE);

   if (file_position > 0)
   {
      if (f->Seek(file_position, soBeginning) != file_position)
         return ELOG(charEUSC_FILE,EUSC_FILE);
   }
   else
   {
      if (f->Seek((INT64)0, soEnd) != f->Size) return ELOG(charEUSC_FILE,EUSC_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   data = USCCFG_iCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = USCCFG_SIZE + 1;
	if (FS_Write(f,(char*)USCCFG, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   strcpy(str,(char*)USCCFG_VERSION);
   if ((result = WriteField (f, str, strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, USCCFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (f, str, strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- USC library Version

   strcpy(str,"USC v");
   strcat(str, _USC_VERSION_DLL);
	if ((result = WriteField (f, str, strlen(str)+1)) < 0) return ELOG(charEUSC_FILE,EUSC_FILE);

// _____________________________________________________________________________
// ----- Config Data

// Datos de informacion Ultrascope
   if ((result = WriteField (f, USCInfo.VelUSB)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.NumChannel)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.NumGates)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.Interface)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.OS)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.CriticalSection)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.CodeDLL)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.n_pulses)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.emi_filter)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.average)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.cat)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.sampling_frequency)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.encoder_trigger)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.external_trigger)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.prf_trigger)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.trigger_level)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.factor_comp)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.video)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.encoder_y)) < 0) return RLOG(result);
   if ((result = WriteField (f, USCInfo.VersionDLL, strlen(USCInfo.VersionDLL)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.VersionUSBDLL, strlen(USCInfo.VersionUSBDLL)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.SpeedUSBDLL, strlen(USCInfo.SpeedUSBDLL)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.NameBIT, strlen(USCInfo.NameBIT)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.FPGABIT, strlen(USCInfo.FPGABIT)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.DateBIT, strlen(USCInfo.DateBIT)+1)) < 0)
      return RLOG(result);
   if ((result = WriteField (f, USCInfo.TimeBIT, strlen(USCInfo.TimeBIT)+1)) < 0)
      return RLOG(result);

// Registros HW Ultrascope
   if ((result = WriteField (f, USC._Delay)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._GainRF)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._TAdq)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._USCNMu)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Ganancia)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._GananciaCAT)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._FactorGAN)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Frec_P)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Frec_B)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Frec_A)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._USCSRate)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._EscalaVID)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._acqMode)) < 0) return RLOG(result);

   if ((result = WriteField (f, (int)USC_NUM_GATES)) < 0) return RLOG(result);
   for (i=0; i<USC_NUM_GATES; i++)
   {
      if ((result = WriteField (f, USC._Gate[i].TIni)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].TFin)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].NMIni)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].NMFin)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Apk_App)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Umbral)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Tipo)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Enable)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].peak)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Apk)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].NMpk)) < 0) return RLOG(result);
      if ((result = WriteField (f, USC._Gate[i].Tpk)) < 0) return RLOG(result);
   }

   if ((result = WriteField (f, USC._FiltroRF)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._FiltroEMI)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._FiltroEMIHW)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._FiltroEMISW)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._NFiltroEMI)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Promedio)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._NPromedio)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._NumDatos)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._Reject)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._PES)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._GateEnlaza_NMuIni)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._EncoderAScanX)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._EncoderAScanY)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._AScan_Count)) < 0) return RLOG(result);
   if ((result = WriteField (f, USC._DataUpdate)) < 0) return RLOG(result);

// Registros Load Ultrascope comunes a los canales
   if ((result = WriteField (f, COM._USCOpen)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM.USC_GainRFdB)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._GainRFdB)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._AScanCounter)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._IniAScanCounter)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._AScanPerdidas)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._Multicanal)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._NumDatosAScan)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._AmpP)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM.USC_AmpP)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._SignENCX)) < 0) return RLOG(result);
   if ((result = WriteField (f, COM._SignENCY)) < 0) return RLOG(result);

// Curva de ganancia
   if ((result = WriteField (f, CalGain[0].ok)) < 0) return RLOG(result);
   if ((result = WriteField (f, CalGain[0].GainAD)) < 0) return RLOG(result);
   if ((result = WriteField (f, CalGain[0].tg)) < 0) return RLOG(result);
   if ((result = WriteField (f, (int)NUM_CURVA_GAIN)) < 0) return RLOG(result);
   for (i=0; i<NUM_CURVA_GAIN; i++)
   {
      if ((result = WriteField (f, CalGain[0].curva[i].high)) < 0) return RLOG(result);
      if ((result = WriteField (f, CalGain[0].curva[i].da)) < 0) return RLOG(result);
      if ((result = WriteField (f, CalGain[0].curva[i].gainCAT)) < 0) return RLOG(result);
      if ((result = WriteField (f, CalGain[0].curva[i].factor)) < 0) return RLOG(result);
   }

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = USCCFG_SIZE + 1;
	if (FS_Write(f,(char*)USCCFG, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

	data = USCCFG_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

// EEPROM ______________________________________________________________________
// ----- Mark File Start

   data = USCCFG_iCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

   n_bytes = USCCFG_EEP_SIZE + 1;
	if (FS_Write(f,(char*)USCCFG_EEP, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

// EEPROM ______________________________________________________________________
// ----- Config Data

//   if (gb_usc_eeprom.ok && gb_usc_eeprom.n_data > 0)
   if (gb_usc_eeprom.n_data > 0)
   {
      data_ushort = gb_usc_eeprom.n_data;
      if ((result = WriteField (f, gb_usc_eeprom.n_data)) < 0) return RLOG(result);
      if ((result = WriteField (f, &gb_usc_eeprom.data[0], (unsigned long)gb_usc_eeprom.n_data)) < 0)
         return RLOG(result);
   }
   else
   {
      data_ushort = 0;
      if ((result = WriteField (f, data_ushort)) < 0) return RLOG(result);
   }

// EEPROM ______________________________________________________________________
// ----- Mark File End

   n_bytes = USCCFG_EEP_SIZE + 1;
	if (FS_Write(f,(char*)USCCFG_EEP, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

	data = USCCFG_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUSC_FILE,EUSC_FILE);

	new_file_position = f->Position;
//   if (f != NULL)
//   {
//      FlushFileBuffers((HANDLE)f);
//      delete f;
//   }
//   f = NULL;

// ===> PARAMETROS HARDWARE

   if ((new_file_position = HW_SaveConfig(f, new_file_position)) < 0)
      return (int)RLOG((int)new_file_position)
//}
//__finally
//{
//   if (f != NULL)
//   {
//      FlushFileBuffers((HANDLE)f);
//      delete f;
//   }
//   f = NULL;
//}
	return new_file_position;
}

