/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "usc.h"
#include "hw\hw_v1.h"
#include "uscreg.h"
#include "usccalc.h"
#include "uscdat.h"
#include "uscbuffer.h"
#include "errusc.h"
#include "log.h"
#include "hwreg_v1.h"
#include "define.h"
#include "utils.h"

/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
   ====================================================================== */
#include <math.h>

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_Reload_FiltroRF
   ===================
Descripcion:
   Recalcula el filtro digital RF, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Reload_FiltroRF (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return RLOG(USC_LoadRFFilterEnable(Ch[ch]._FiltroRF,ch));
}
/* ----------------------------------------------------------------------
   USC_Load_ConfigGates
   ====================
Descripcion:
   Carga en memoria los valores de configuración de las puertas según los
   valores almacenados previamente con las funciones:
        USC_LoadStartGate();
        USC_LoadEndGate();
        USC_LoadThrGate();
        USC_LoadTypeGate();
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Load_ConfigGates (int ch)
{
int i, result, ini, fin;
short umbral;

    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    for (i=0; i<USC_NUM_GATES; i++)
    {
        if ((ini = USC_GateNMPeak(Ch[ch]._Gate[i].TIni,ch)) < 0) return RLOG(ini);
        if ((fin = USC_GateNMPeak(Ch[ch]._Gate[i].TFin,ch)) < 0) return RLOG(fin);
        Ch[ch]._Gate[i].NMIni = (WORD)ini;
        Ch[ch]._Gate[i].NMFin = (WORD)fin;

        if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID && Ch[ch]._EscalaVID)
            umbral = (Ch[ch]._Gate[i].Umbral * 1023./100.) / Ch[ch]._EscalaVID;
        else umbral = -512 + Ch[ch]._Gate[i].Umbral * 1023. / 100.;

        if (Ch[ch]._Gate[i].Enable)
        {
            switch(i)
            {
            case 0:
                if ((result = HW_LoadWINI1(Ch[ch]._Gate[i].NMIni, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWFIN1(Ch[ch]._Gate[i].NMFin, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW1_EN(Ch[ch]._Gate[i].Enable, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW1_UMB(umbral, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW1_TIPO(Ch[ch]._Gate[i].Tipo, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWCOW_TIPO1(Ch[ch]._Gate[i].Tipo, ch)) < 0) return RLOG(result);
                break;
            case 1:
                if ((result = HW_LoadWINI2(Ch[ch]._Gate[i].NMIni, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWFIN2(Ch[ch]._Gate[i].NMFin, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW2_EN(Ch[ch]._Gate[i].Enable, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW2_UMB(umbral, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWUW2_TIPO(Ch[ch]._Gate[i].Tipo, ch)) < 0) return RLOG(result);
                if ((result = HW_LoadWCOW_TIPO2(Ch[ch]._Gate[i].Tipo, ch)) < 0) return RLOG(result);
                break;
            }
        }
    }
    return EUSC_NONE;
}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_LoadAcqMode
   ===============
Descripcion:
   Carga en memoria el modo de adquisición, pero no lo configura en
   el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Modo VIDEO,
         1 -> Modo RF (Radiofrecuencia),
         2 -> Modo TEST (Señal diente de sierra),
         3 -> CAL (RF con muestreo simultáneo de los A/Ds).
         4 -> Modo VIDEO con la onda rectificada completa
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica la frecuencia de muestreo.
   - Modifica el filtro de Video (Escala, Numero de filtro).
   - Modifica el filtro digital RF (Escala, coeficientes).
   - Modifica el numero de muestras.
   ---------------------------------------------------------------------- */
int USC_LoadAcqMode(WORD data, int ch)
{
int result;
WORD hw_data;
WORD nfilvid;
float sampling_frequency;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_MAX_ADQMODE) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

    if (data == USC_ADQMODE_RF) hw_data = USC_ADQMODE_RF;
    else if (data == USC_ADQMODE_TST) hw_data = USC_ADQMODE_TST;
    else hw_data = USC_ADQMODE_VID;

    if ((result = HW_LoadWRCO_MODO(hw_data,ch)) < 0) return RLOG(result);
    if (Ch[ch]._acqMode != 2) gb_acq_mode_ant = Ch[ch]._acqMode;
    Ch[ch]._acqMode = data;

//#ifndef _USC_AIR
   if (USC_InfoLowFrequencySystem() == 0) // Standard Frequency System
   {
      if ((result = USC_LoadAUTOSamplingFreq(ch)) < 0) return RLOG(result);
   }
//#endif

   if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID)
   {
      if (Ch[ch]._acqMode == USC_ADQMODE_VIDFULL)
      {
         Ch[ch]._EscalaVID = 2;
         nfilvid = 1;
      }
      else
      {
         if ((sampling_frequency = USC_GetSamplingFreq(ch)) < 0) return RLOG(sampling_frequency);
         nfilvid = CalculaFilVideo(Ch[ch]._Frec_P, sampling_frequency, &Ch[ch]._EscalaVID);
      }
      USC._EscalaVID = Ch[ch]._EscalaVID;
      USC._acqMode = Ch[ch]._acqMode;
      if ((result = HW_LoadWTS_NE(nfilvid,ch)) < 0) return RLOG(result);
   }
   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadOffset
   ==============
Descripcion:
   Carga en memoria la correccion de offset del Ascan, valores
   independientes para muestras pares e impares en los conversores A/D.
   Estos valores no se configuran en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   par:   Correccion de offset sobre muestras pares. Rango -128 a 127
   impar: Correccion de offset sobre muestras impares. Rango -128 a 127
   ch:    Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadOffset(short par, short impar, int ch) {return RLOG(HW_LoadWOFF(par, impar, ch));}
/* ----------------------------------------------------------------------
   USC_LoadAttenuatorEnable
   ========================
Descripcion:
   Carga en memoria el valor para la habilitacion del atenuación, pero no
   lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Atenuador desactivado,
         1 -> Atenuador -20 dB.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadAttenuatorEnable (WORD data, int ch) {return RLOG(HW_LoadWGAN_ATEN(data, ch));}
/* ----------------------------------------------------------------------
   USC_LoadReceive
   ===============
Descripcion:
   Carga en memoria el modo de recepcion en transmisión o en pulso-eco,
   pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Modo pulso-eco.
         1 -> Modo transmisión.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadReceive (WORD data, int ch) {return RLOG(HW_LoadWRCO_TR(data, ch));}
/* ----------------------------------------------------------------------
   USC_LoadAscanEnable
   ===================
Descripcion:
   Carga en memoria el valor para habilitar / deshabilitar la trasferencia del
   Ascan a memoria principal, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> La señal Ascan no se almacena, por lo tanto no se puede leer.
         1 -> La señal Ascan se almacena para poder leerla.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadAscanEnable (WORD data) {return RLOG(HW_LoadWRCO_ASCAN(data));}
/* ----------------------------------------------------------------------
   USC_LoadTrigLevelEnable
   =======================
Descripcion:
   Carga en memoria el valor programado para habilitar / deshabilitar el disparo
   por nivel, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Deshabilita el disparo por nivel.
         1 -> Habilita el disparo por nivel.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadTrigLevelEnable (WORD data)
{
#ifdef _MOD_TRG_LEVEL
    if (data == 0 || USC_GetInfoTriggerLevel()) {return RLOG(HW_LoadWRCO_NIVEL(data));}
    else {return ELOG(charEUSC_DISABLED,EUSC_DISABLED);}
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_LoadTrigLevel
   =================
Descripcion:
   Carga en memoria el valor de nivel para el disparo por nivel, pero
   no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: Valor del umbral de disparo. Rango de 0 (0%) a 255 (100%). El hardware
         multiplica por 2 este valor para cubrir el rango [0, 510] y
	     considera unicamente el valor absoluto de la señal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadTrigLevel (WORD data) {return RLOG(HW_LoadWINT0_UMB(data));}
/* ----------------------------------------------------------------------
   USC_LoadPRF
   ===========
Descripcion:
   Carga en memoria la frecuencia de repeticion de pulsos PRF,
   esta frecuencia determina el tiempo minimo entre disparos,
   pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (Hz): Frecuencia PRF. [20 Hz .. 20000 Hz]

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadPRF (WORD data)
{
WORD aux;

    if (data < USC_MIN_PRF || data > USC_MAX_PRF) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    aux = Round16u(1000000. / (float)data);
    return RLOG(HW_LoadWHOLD(aux));
}
/* ----------------------------------------------------------------------
   USC_LoadGain
   ============
Descripcion:
   Carga en memoria el valor de la ganancia, pero no lo configura en
   el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (dB): Ganancia. [0 dB .. 80 dB]
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadGain (float data, int ch)
{
BYTE higain;
float factorgan = 1;
WORD da;
float gaincat;
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data < USC_MIN_GAIN || data > USC_MAX_GAIN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    if (CalGain[ch].ok)
    {
        da = (WORD)USC_GetCurvaGanancia (   data*10,
                                            &factorgan,
                                            &higain,
                                            &gaincat,
                                            ch);
    }
    else
    {
        // Rango dinamico: 0 < Ganancia <= 48
        if (data <= 48) gaincat = data;
        // Rango dinamico: 48 < Ganancia <= 60
        else if (data > 48 && data <= 60) gaincat = data - 12;
        // Rango dinamico: 60 < Ganancia
        else gaincat = 48;

        da = dBToUSC(gaincat);

        // Alta Ganancia
        if (data <= 48) higain = 0;
        else if (data > 48 && data <= 60) higain = 1;
        // Ganancia Digital
        else
        {
            factorgan = exp(log(10.)*(data-60)/20);
            higain = 1;
        }
    }
    if ((result = HW_LoadWGAN_GAIN(da,ch)) < 0) return RLOG(result);
    if ((result = HW_LoadWRCO_HIGAN((WORD)higain, ch)) < 0) return RLOG(result);
    Ch[ch]._FactorGAN = factorgan;
    Ch[ch]._Ganancia = data;
    if (data > 48.) Ch[ch]._GananciaCAT = 48.;
    else Ch[ch]._GananciaCAT = gaincat;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadAcqTime
   ===============
Descripcion:
   Carga en memoria el tiempo de adquisicion del AScan, pero no lo
   configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (µs): Tiempo de adquisicion. [0 µs .. 1600 µs].
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica la frecuencia de muestreo.
   - Modifica el filtro de Video (Escala, Numero de filtro).
   - Modifica el filtro digital RF (Escala, coeficientes).
   - Modifica el numero de muestras.
   - Modifica el factor de compresion.
   - Modifica el filtro EMI (software o hardware).
   ---------------------------------------------------------------------- */
int USC_LoadAcqTime (float data, int ch)
{
/*
ntics(100ns) = 10 * nmu * fc / (fs * 2) = 10 * nmu * fc / (fmax * 2 / srate)
ntics(100ns) = t(us) * 10 = 10 * (nmu * fc / 2) / fs
*/
unsigned long n_samples;
WORD ntic;
long sizebuf = (long)SIZE_BUFFER;
int result;
float tadq;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (data > USC_MAX_TADQ) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

   n_samples = USC_AcqTimeToSamplesNum(data,ch);
   if ((long)n_samples < sizebuf)
   {
      tadq = Ch[ch]._TAdq;
      Ch[ch]._TAdq = data;
      Ch[ch]._USCNMu = n_samples;

      // Optimizacion de la frecuencia de muestreo
      if (USC_InfoLowFrequencySystem() == 0) // Standard Frequency System
      {
         if ((result = USC_LoadAUTOSamplingFreq(ch)) < 0) return RLOG(result);
      }

      // Optimizacion del factor de compresion.
      USC_LoadAUTOReductionFactor(ch);

      ntic = (WORD)(NMuestrasToNTic(Ch[ch]._USCNMu+NMUESTRAS_MAS));

      if ((result = HW_LoadWTADQ(ntic, ch)) < 0)
      {
         Ch[ch]._TAdq = tadq;
         return RLOG(result);
      }
//      if (Ch[ch]._FiltroEMI)
//      {
         n_samples = Ch[ch]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(ch);
         if (n_samples < FIFO_SYS) {Ch[ch]._FiltroEMIHW = 1; Ch[ch]._FiltroEMISW = 0;}
         else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 1;}
//      }
//      else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 0;}

      if (Ch[ch]._FiltroEMI)
      {
         if ((result = HW_LoadWRCO_EMI(Ch[ch]._FiltroEMIHW, ch)) < 0)
            {RLOG(result);}
      }
      else
      {
         if ((result = HW_LoadWRCO_EMI(0, ch)) < 0)
            {RLOG(result);}
      }
      return EUSC_NONE;
   }
   else
      return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
}
/* ----------------------------------------------------------------------
   USC_LoadReductionFactor
   =======================
Descripcion:
   Carga en memoria el factor de compresion, pero no lo configura
   en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: Factor de compresion. [1 .. 128].
         0 -> carga el factor de compresion calculado automáticamente.
         En el caso de limitar el numero de muestras con la función
         USC_SetSamplesNumMAX(), se calcula el factor de compresión necesario
         para obtener ese numero de muestras. Si no se ha limitado el número de
         muestras, entonces se calcula el factor de compresión para que el
         número de muestras no exceda de 64 KB.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el numero de muestras.
   ---------------------------------------------------------------------- */
int USC_LoadReductionFactor (WORD data, int ch)
{
int result;
WORD factorc;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = USC_CalculaFactorCompresion(ch)) < 0) return RLOG(result);
    factorc = (WORD)result;
    if (data == 0 && HW_GetWTS_R(ch) > factorc) return EUSC_NONE;
    if (data == 0 || data < factorc) data = factorc;
    if ((result = HW_LoadWTS_R(data,ch)) < 0) return RLOG(result);
    Ch[ch]._USCNMu = USC_AcqTimeToSamplesNum(Ch[ch]._TAdq,ch);
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadSamplingFreq
   ====================
Descripcion:
   Carga en memoria la frecuencia de muestreo, pero no lo configura en
   el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: (D) Factor de Diezmado, valor comprendido entre 1 y 16.
         Frecuencia de Muestreo = 80 MHz / D
         data = 1  --> fMuestreo = 80 MHz
         data = 2  --> fMuestreo = 40 MHz
         data = 3  --> fMuestreo = 26,67 MHz
         data = 4  --> fMuestreo = 20 MHz
         data = 5  --> fMuestreo = 16 MHz
         data = 6  --> fMuestreo = 13,33 MHz
         data = 7  --> fMuestreo = 11,43 MHz
         data = 8  --> fMuestreo = 10 MHz
         data = 9  --> fMuestreo = 8,89 MHz
         data = 10 --> fMuestreo = 8 MHz
         data = 11 --> fMuestreo = 7,27 MHz
         data = 12 --> fMuestreo = 6,67 MHz
         data = 13 --> fMuestreo = 6,15 MHz
         data = 14 --> fMuestreo = 5,71 MHz
         data = 15 --> fMuestreo = 5,33 MHz
         data = 16 --> fMuestreo = 5 MHz
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el filtro de Video (Escala, Numero de filtro).
   - Modifica el filtro digital RF (Escala, coeficientes).
   - Modifica el numero de muestras.
   ---------------------------------------------------------------------- */
int USC_LoadSamplingFreq(WORD data, int ch)
{
WORD srate, NFilVid;
int result, usc_srate;
float sampling_frequency;
unsigned long n_samples;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (data > USC_MAX_SRATE) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
   if ((usc_srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);

   if ((result = USC_CalculaFactorDiezmado(ch)) < 0) return RLOG(result);
   srate = (WORD)result;

   if (data == 0)
   {
      if (srate > usc_srate) data = srate;
      else data = usc_srate;
   }
   else if (srate > data) data = srate;
   if (data > USC_MAX_SRATE) data = USC_MAX_SRATE;
   if (data < USC_MIN_SRATE) data = USC_MIN_SRATE;

    // Frecuencia de Muestreo
    if ((result = HW_LoadWTS_D(data,ch)) < 0) return RLOG(result);

    // Numero de muestras
    Ch[ch]._USCNMu = USC_AcqTimeToSamplesNum(Ch[ch]._TAdq,ch);

   if (HW_GetWRCO_MODO(ch) != USC_ADQMODE_RF)
   {
      if (Ch[ch]._acqMode == USC_ADQMODE_VIDFULL)
      {
         Ch[ch]._EscalaVID = 2;
         NFilVid = 1;
      }
      else
      {
         if ((sampling_frequency = USC_GetSamplingFreq(ch)) < 0) return RLOG(sampling_frequency);
         NFilVid = (WORD)CalculaFilVideo(Ch[ch]._Frec_P, sampling_frequency, &Ch[ch]._EscalaVID);
      }
      if ((result = HW_LoadWTS_NE(NFilVid, ch)) < 0) return RLOG(result);
   }

   if ((result = USC_LoadRFFilterEnable(Ch[ch]._FiltroRF, ch)) < 0) return RLOG(result);

    // Actualiza las puertas
    if ((result = USC_Load_ConfigGates(ch)) < 0) return RLOG(result);

//    if (Ch[ch]._FiltroEMI)
//    {
      n_samples = Ch[ch]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(ch);
      if (n_samples < FIFO_SYS) {Ch[ch]._FiltroEMIHW = 1; Ch[ch]._FiltroEMISW = 0;}
      else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 1;}
//    }
//    else {Ch[ch]._FiltroEMIHW = 0; Ch[ch]._FiltroEMISW = 0;}

   if (Ch[ch]._FiltroEMI)
   {
      if ((result = HW_LoadWRCO_EMI(Ch[ch]._FiltroEMIHW, ch)) < 0)
         {RLOG(result);}
   }
   else
   {
      if ((result = HW_LoadWRCO_EMI(0, ch)) < 0)
         {RLOG(result);}
   }
   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadDelay
   =============
Descripcion:
   Carga en memoria el retardo entre la emision del pulser y el inicio de la
   adquisicion, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (µs): Tiempo de retardo. [0 µs .. 1600 µs].
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadDelay (float data, int ch)
{
WORD aux;
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_MAX_TADQ) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

    if (data == Ch[ch]._Delay) return EUSC_NONE;

    if (HW_GetWINT0_HIRES())
        aux = (WORD)(TAdqToNTic(data));
    else
        aux = (WORD)(TAdqToNTic(data) / 4);

    if ((result = HW_LoadWTINH(aux)) < 0) return RLOG(result);
//    RegDif[rWTINH] = aux;

    Ch[ch]._Delay = data;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadTrigSource
   ==================
Descripcion:
   Carga en memoria el valor de la fuente de disparo, pero no lo configura
   en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Disparo por Software.
         1 -> Fuente de disparo Externa.
         2 -> Disparo por Encoder.
         3 -> Disparo por PRF.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadTrigSource (WORD data)
{
    switch(data)
    {
    case 0: return RLOG(HW_LoadWRCO_DISP(data)); break;
    case 1:
#ifdef _MOD_DISP_EXT
        if (USC_GetInfoExternalTrigger()) {return RLOG(HW_LoadWRCO_DISP(data));}
        else {return ELOG(charEUSC_DISABLED,EUSC_DISABLED);}
#else
        return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
        break;
    case 2:
#ifdef _MOD_DISP_ENC
        if (USC_GetInfoEncoderTrigger()) {return RLOG(HW_LoadWRCO_DISP(data));}
        else {return ELOG(charEUSC_DISABLED,EUSC_DISABLED);}
#else
        return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
        break;
    case 3:
#ifdef _MOD_DISP_PRF
        if (USC_GetInfoPRFTrigger()) {return RLOG(HW_LoadWRCO_DISP(data));}
        else {return ELOG(charEUSC_DISABLED,EUSC_DISABLED);}
#else
        return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
        break;
    }
    return ELOG(charEUSC_RANGO,EUSC_RANGO);
}
/* ----------------------------------------------------------------------
   USC_LoadPulseWidth
   ==================
Descripcion:
   Carga en memoria el valor del ancho del pulso de disparo, pero no lo
   configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (ns): Ancho de pulso de disparo. [40 ns .. 20000 ns].
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadPulseWidth (float data, int ch)
{
   if (ch < 0) ch = HW_GetChannel();
   if (ch >= USC_NUM_CHANNEL)
      return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (data < USC_MIN_WPULSE || data > USC_RangeMaxWidthPulse())
      return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
   return RLOG(HW_LoadWPUL_TPUL(HW_TimeToWPulse(data),ch));
}
/* ----------------------------------------------------------------------
   USC_LoadPulserEnable
   ====================
Descripcion:
   Carga en memoria el valor para habilitar / deshabilitar el disparo
   de los pulsers, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Deshabilita el disparo de los pulsers.
         1 -> Habilita el disparo de los pulsers.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadPulserEnable(WORD data) {return RLOG(HW_LoadWRCO_HPUL(data));}
/* ----------------------------------------------------------------------
   USC_LoadPulsesNum
   =================
Descripcion:
   Carga en memoria el numero de pulsos del pulser.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: Numero de pulsos. [1 .. 16].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadPulsesNum (WORD data, int ch)
{
int result;
WORD msb;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data < USC_MIN_NPULSES || data > USC_MAX_NPULSES) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

#ifdef _MOD_NPULSOS
    if (data < 2 || USC_GetInfoPulseBurst())
    {
        data--;
        msb = (data & 0x30)>>4;
        if ((result = HW_LoadWGAN_NPUL(msb, ch)) < 0) return RLOG(result);
        if (msb == 0)
            {return RLOG(HW_LoadWPUL_NPUL(data, ch));}
        else
            {return RLOG(HW_LoadWPUL_NPUL((data & 0xF), ch));}
    }
    else
        return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif

}
/* ----------------------------------------------------------------------
   USC_LoadEMIFilterEnable
   =======================
Descripcion:
   Carga en memoria el valor programado para habilitar / deshabilitar
   el filtro EMI, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> deshabilita el filtro EMI.
         1 -> habilita el filtro EMI.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadEMIFilterEnable (WORD data, int ch)
{
int result, i;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

#ifdef _MOD_FILTRO_EMI
   if (data == 0 || USC_GetInfoEMIFilter())
   {
      Ch[ch]._FiltroEMI = data;
//        if (!Ch[ch]._FiltroEMI) {Ch[ch]._FiltroEMIHW = Ch[ch]._FiltroEMISW = 0;}

      for (i=0; i<USC_NUM_CHANNEL; i++)
      {
         if ((result = USC_LoadAUTOSamplingFreq(i)) < 0) return RLOG(result);
         USC_LoadAUTOReductionFactor(i);
      }
      if (data == 0)
         {return RLOG(HW_LoadWRCO_EMI(0, ch));}
      else
         {return RLOG(HW_LoadWRCO_EMI(Ch[ch]._FiltroEMIHW, ch));}
   }
   else
      return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
   return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_LoadRFFilterEnable
   ======================
Descripcion:
   Carga en memoria el valor programado para habilitar / deshabilitar el
   filtro digital RF, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> deshabilita el filtro RF.
         1 -> habilita el filtro RF.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadRFFilterEnable(WORD data, int ch)
{
short coef[NFIL+1];
WORD escalaRF;
int result;
float sampling_frequency;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

   if ((sampling_frequency = USC_GetSamplingFreq(ch)) < 0) return RLOG(sampling_frequency);
   if (data) escalaRF = CalculaFiltro(Ch[ch]._Frec_B, Ch[ch]._Frec_A, sampling_frequency, coef);
   else escalaRF = CalculaFiltro(USC_MIN_RF_FREC, USC_RangeMaxRFFilterFrequency(), sampling_frequency, coef); //MAX_FREC_RATE

   if (Ch[ch]._GainRF) escalaRF = 1023;
   if ((result = HW_LoadWMC(coef, ch)) < 0) return RLOG(result);
   if ((result = HW_LoadWAX1_ESC(escalaRF, ch)) < 0) return RLOG(result);
   Ch[ch]._FiltroRF = data;

   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadRFLowFreq
   =================
Descripcion:
   Carga en memoria el valor de la frecuencia de corte inferior del filtro
   digital RF, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (KHz): Frecuencia de corte inferior del filtro. [0 KHz .. 40000 KHz].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadRFLowFreq(WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_RangeMaxRFFilterFrequency() || data < USC_MIN_RF_FREC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._Frec_B = data;
    return RLOG(USC_Reload_FiltroRF(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadRFHighFreq
   ==================
Descripcion:
   Carga en memoria el valor de la frecuencia de corte superior del filtro
   digital RF, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (KHz): Frecuencia de corte superior del filtro. [0 KHz .. 40000 KHz].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadRFHighFreq(WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_RangeMaxRFFilterFrequency() || data < USC_RangeMinRFFilterFreq()) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._Frec_A = data;
    return RLOG(USC_Reload_FiltroRF(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadStartGate
   =================
Descripcion:
   Carga en memoria el valor de configuración del tiempo inicial en µs de una
   puerta, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_SetConfigGates();

Parametros:
   ini (µs): Tiempo inicial de la puerta, valor comprendido entre 0 y el tiempo
             de adquisición.
   g:        Puerta. [0..2]
   ch:       Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadStartGate(float ini, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g<0 || g>=USC_NUM_GATES) g = 0;
    if (ini < 0) ini = 0;
    Ch[ch]._Gate[g].TIni = ini;
    return RLOG(USC_Load_ConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadEndGate
   ===============
Descripcion:
   Carga en memoria el valor de configuración del tiempo final en µs de una
   puerta, pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_SetConfigGates();

Parametros:
   fin (µs): Tiempo final de la puerta, valor comprendido entre 0 y el tiempo
             de adquisición.
   g:        Puerta [0..2]
   ch:       Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadEndGate(float fin, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g<0 || g>=USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (fin < 0) fin = 0;
    Ch[ch]._Gate[g].TFin = fin;
    return RLOG(USC_Load_ConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadThrGate
   ===============
Descripcion:
   Carga en memoria el valor de configuración del umbral de una puerta, pero
   no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_SetConfigGates();

Parametros:
   umbral: Umbral de la puerta, valor comprendido entre 0 y 100 % de pantalla.
   g:      Puerta [0..2]
   ch:     Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadThrGate(int umbral, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g<0 || g>=USC_NUM_GATES) g = 0;
    Ch[ch]._Gate[g].Umbral = umbral;
    return RLOG(USC_Load_ConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadTypeGate
   ================
Descripcion:
   Carga en memoria el valor de configuración del tipo de una puerta,
   pero no lo configura en el Ultrascope.
   Para configurar el Ultrascope es necesario ejecutar después la
   funcion USC_SetConfigGates();

Parametros:
   data: 0 -> En la puerta g se captura el MINIMO de la señal en la puerta.
         1 -> En la puerta g se captura el MAXIMO de la señal en la puerta.
   g:    Puerta [0..2]
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadTypeGate(WORD data, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g<0 || g>=USC_NUM_GATES) g = 0;

    if (USC_GetInfoGateMinimum())
    {
        Ch[ch]._Gate[g].Tipo = data;
        return RLOG(USC_Load_ConfigGates(ch));
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
}
/* ----------------------------------------------------------------------
   USC_LoadTrigLevelTimeout
   ========================
Descripcion:
   Carga en memoria el tiempo maximo de espera por el nivel de disparo,
   pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (µs): Tiempo maximo de espera por el nivel de disparo.
              Puede tomar los valores. [0 µs.. 6.553 µs].

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadTrigLevelTimeout (float data)
{
    data *= 10;
    return RLOG(HW_LoadWTRG(data));
}
/* ----------------------------------------------------------------------
   USC_LoadAUTOReductionFactor
   ===========================
Descripcion:
   Carga en memoria el valor optimo calculado automaticamente para el factor
   de compresion, pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();
   En el caso de limitar el numero de muestras con la funcion
   USC_SetSamplesNumMAX(), se calcula el factor de compresion necesario para
   obtener ese numero de muestras. Si no se ha limitado el numero de muestras,
   entonces se calcula el factor de compresion para que el numero de muestras
   no exceda de 64 KB.

Parametros:
   ch: Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadAUTOReductionFactor (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return RLOG(USC_LoadReductionFactor(0, ch));
}
/* ----------------------------------------------------------------------
   USC_LoadAUTOSamplingFreq
   ========================
Descripcion:
   Carga en memoria el valor optimo calculado automaticamente para la frecuencia
   de muestreo, pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();
   Busca la frecuencia de muestreo adecuada para que no se produzca un
   desbordamiento de la memoria FIFO del Ultrascope.

Parametros:
   ch: Canal.

Devuelve:
   El valor maximo de la frecuencia de muestreo, en MHz.
   (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_LoadAUTOSamplingFreq (int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = USC_LoadSamplingFreq(0, ch)) < 0) return RLOG(result);
    return USC_GetSamplingFreq(ch);
}
/* ----------------------------------------------------------------------
   USC_LoadTransducerFreq
   ======================
Descripcion:
   Carga en memoria la frecuancia del transductor, pero no lo configura
   en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data (KHz): Frecuencia del transductor. [300 KHz y 30000 KHz].
   ch:         Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el filtro de video (Escala y numero de filtro).
   ---------------------------------------------------------------------- */
int USC_LoadTransducerFreq (WORD data, int ch)
{
int result;
WORD nfilvid;
WORD bak_frect;
float sampling_frequency;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if (  data > USC_RangeMaxTransducerFrequency() ||
         data < USC_RangeMinTransducerFrequency())
      return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
   bak_frect = Ch[ch]._Frec_P;
   Ch[ch]._Frec_P = data;

//#ifndef _USC_AIR
   if (USC_InfoLowFrequencySystem() == 0) // Standard Frequency System
   {
      if ((result = USC_LoadAUTOSamplingFreq(ch)) < 0) {Ch[ch]._Frec_P = bak_frect; return RLOG(result);}
   }
//#endif
   if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID)
   {
      if (Ch[ch]._acqMode == USC_ADQMODE_VIDFULL)
      {
         Ch[ch]._EscalaVID = 2;
         nfilvid = 1;
      }
      else
      {
         if ((sampling_frequency = USC_GetSamplingFreq(ch)) < 0) return RLOG(sampling_frequency);
         nfilvid = CalculaFilVideo(Ch[ch]._Frec_P, sampling_frequency, &Ch[ch]._EscalaVID);
      }
      USC._EscalaVID = Ch[ch]._EscalaVID;
      USC._acqMode = Ch[ch]._acqMode;
      if ((result = HW_LoadWTS_NE(nfilvid,ch)) < 0)
      {
         Ch[ch]._Frec_P = bak_frect;
         return RLOG(result);
      }
   }
   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadEMIFilterNum
   ====================
Descripcion:
   Carga en memoria el número de Ascan sobre las se realiza el filtro EMI
   por software, pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: Numero de AScan a las que se la aplica el filtro EMI software. [2..10].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadEMIFilterNum (WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_MAX_NEMI || data < USC_MIN_NEMI) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._NFiltroEMI = data;
    USC_LoadAUTOReductionFactor(ch);
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_LoadGainRFEnable
   ====================
Descripcion:
   Carga en memoria el valor para habilitar / deshabilitar la ganancia
   adicional del filtro digital RF, pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> Deshabilita la ganancia adicional del filtro digital RF.
         1 -> Habilita la ganancia adicional del filtro digital RF.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadGainRFEnable (WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);

    if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._GainRF = data;
    return RLOG(USC_Reload_FiltroRF(ch));
}
/* ----------------------------------------------------------------------
   USC_LoadAverageEnable
   =====================
Descripcion:
   Carga en memoria el valor programado para habilitar / desabilitar
   el promediador software, pero no lo configura en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: 0 -> deshabilita el promediador software.
         1 -> habilita el promediador software.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadAverageEnable (WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);

#ifdef _MOD_PROMEDIO
    if (data == 0 || USC_GetInfoAverage())
    {
      Ch[ch]._Promedio = data;
      USC_LoadAUTOReductionFactor(ch);
      return EUSC_NONE;
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif

}
/* ----------------------------------------------------------------------
   USC_LoadAverageNum
   ==================
Descripcion:
   Carga en memoria el numero de promediados software, pero no lo configura
   en el Ultrascope.
   Para Configurar el Ultrascope es necesario ejecutar después la
   funcion USC_PRG();

Parametros:
   data: Número de promediados. [2..20].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LoadAverageNum(WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_MAX_NAVR || data < USC_MIN_NAVR) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._NPromedio = data;
    return RLOG(USC_LoadAUTOReductionFactor(ch));
}

