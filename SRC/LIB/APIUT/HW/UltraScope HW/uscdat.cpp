/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "uscdat.h"
#include "usc.h"
#include "hw\hw_v1.h"
#include "uscreg.h"
#include "errusc.h"
#include "log.h"
#include "utils.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int RoundSup_F(float x)
{
int result, i;

    result = i = (int)x;
    if (i < x) result = i+1;
    return result;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
WORD USC_GateNMPeak (float data, int ch)
{
int srate;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
   return Round16u(data * USC_RangeMaxSamplingFrequency() / (float)srate);
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
long TAdqToNTic(float data) {return (data / CLOCK_SYS);}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
long NMuestrasToNTic(int data, int ch)
{
int srate;

   if (ch < 0) ch = HW_GetChannel();
   else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
   return data * 10. * (float)srate * (float)HW_GetWTS_R(ch) / USC_RangeMaxSamplingFrequency();
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
float USCTodB(WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return (float)data * 48. / (float)CalGain[ch].GainAD;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
WORD dBToUSC(float data) {return Round16u((data+2.) * 255. / 50.);}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   USC_ADToATP
   ===========
Descripcion:
   Convierte el valor del conversior A/D a % de altura en pantalla.

Parametros:
   data: Valor del conversor A/D.

Devuelve:
   - % de altura en pantalla.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_ADToATP (short data, int ch)
{
float result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (HW_GetWRCO_MODO(ch) == USC_ADQMODE_VID)
    {
//        apk *= Ch[ch]._EscalaVID;
        if (data > 1023.) data = USC_AMP_MAX_VID;
//        result = (float)apk * Ch[ch]._FactorGAN * 100. / 1023.;
        result = (float)data * 100. / USC_AMP_MAX_VID;
        if (result < 0) result = 0;
        if (result > 100) result = 100;
    }
    else
	{
//        if (apk>=0) result = (float)apk  * Ch[ch]._FactorGAN * 50. / 509. + 50.;
        result = (float)data  * 50. / USC_AMP_MAX_RF;
//		else result = (float)apk * Ch[ch]._FactorGAN * 50. / 512. + 50.;
//		else result = (float)apk * 50. / 512. + 50.;
        if (result < -50) result = -50;
        if (result > 50) result = 50;
    }
    return result;
}
/* ----------------------------------------------------------------------
   USC_SamplesNumToAcqTime
   =======================
Descripcion:
   Convierte un número de muestra al tiempo de adquisición correspondiente.

Parametros:
   data: Número de muestra.

Devuelve:
   - (µs) Tiempo de adquisición.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_SamplesNumToAcqTime (unsigned int data, int ch)
{
float aux;
int srate;

   if (ch < 0) ch = HW_GetChannel();
   else if(ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
   aux = (float)srate * (float)HW_GetWTS_R(ch);
   return data * aux / USC_RangeMaxSamplingFrequency();
}
/* ----------------------------------------------------------------------
   USC_AcqTimeToSamplesNum
   =======================
Descripcion:
   Convierte un tiempo de adquisición al número de muestra correspondiente.

Parametros:
   data (µs): Tiempo de adquisición.

Devuelve:
   - Número de muestra.
   - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
LWORD USC_AcqTimeToSamplesNum(float data, int ch)
{
int srate;

   if (ch < 0) ch = HW_GetChannel();
   else if(ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
   if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
   return (LWORD)(data * USC_RangeMaxSamplingFrequency() /
            ((float)srate * (float)HW_GetWTS_R(ch)));
}

