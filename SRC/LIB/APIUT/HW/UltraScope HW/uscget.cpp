/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "usc.h"
#include "uscreg.h"
#include "hw\hw_v1.h"
#include "uscdat.h"
#include "uscbuffer.h"
#include "errusc.h"
#include "log.h"
#include "usb1.h"
#include "hwreg_v1.h"
#include "define.h"
#include "utils.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   USC_GetPRFSave
   ==============
Descripcion:
   Lee el valor programado para la habilitacion del modo seguro PRF, en el
   que se almacenan los Ascan en el modo PRF.

Devuelve: 0 -> En modo PRF, solo se almacena el ultimo Ascan adquirido.
          1 -> En modo PRF, se almacenan todos los Ascan adquiridos.
   ---------------------------------------------------------------------- */
WORD USC_GetPRFSave (void) {return HW_GetWINT0_MAN();}
/* ----------------------------------------------------------------------
   USC_GetAir
   ==========
Descripcion:
   Lee el valor programado del parametro que define si el sistema esta
   configurado para baja frecuencia (inspeccion en aire) o no.

Devuelve: 0 -> Ultrascope configurado para baja frecuencia.
          1 -> Ultrascope configurado para frecuencias altas.
   ---------------------------------------------------------------------- */
WORD USC_GetAir (void) {return HW_GetWINT0_AIR();}
/* ----------------------------------------------------------------------
   USC_GetDelayHighResolution
   ==========================
Descripcion:
   Lee el valor programado para la habilitacion del modo alta resolución
   temporal.

Devuelve: 0 -> Baja resolución 100 ns.
          1 -> Alta resolucion 25 ns.
   ---------------------------------------------------------------------- */
int USC_GetDelayHighResolution (void) {return HW_GetWINT0_HIRES();}
/* ----------------------------------------------------------------------
   USC_GetFactorEscalaGanancia
   ===========================
Descripcion:
   Lee el factor de escala de ganancia, debemos multiplicar todo el Ascan
   por este factor.

Parametros:
   ch: Canal.

Devuelve: - Factor de escala de ganancia.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetFactorEscalaGanancia (int ch)
{
    if (ch < 0) return USC._FactorGAN;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._FactorGAN;
}
/* ----------------------------------------------------------------------
   USC_GetNMuestrasMAX
   ===================
Descripcion:
   Lee el numero de muestras maximo a adquirir en cada Ascan,
   independientemente del tiempo de adquisicion.
   Automáticamente se configura el factor de compresion necesario
   para que esto ocurra.

   si devuelve 0, no se establece ningun maximo y por lo tanto
   no se realiza compresion del Ascan, el factor de compresion sera el
   necesario para el numero de muestras no supere los 65 KB.

Devuelve: El numero de muestras maximo.
   ---------------------------------------------------------------------- */
WORD USC_GetNMuestrasMAX (void) {return COM._NumDatosAScan;}
/* ----------------------------------------------------------------------
   USC_GetAnchoPulsoUSC
   ====================
Descripcion:
   Lee el valor programado del ancho del pulso en el registro del
   Ultrascope, entre 0 y 63.

Devuelve: Valor del registro del ultrascope que define el ancho de pulso.
   ---------------------------------------------------------------------- */
int USC_GetAnchoPulsoUSC (void) {return HW_GetWPUL_TPUL();}


/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_GetMeasure
   ==============
Descripcion:
Devuelve:
   ---------------------------------------------------------------------- */
WORD USC_GetMeasure (WORD *nmu, short *ad, float *a, float *t, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (CALC[ch].found)
    {
        *nmu = CALC[ch].data_calc.nmu;
        *ad = CALC[ch].data_calc.ad;
        *a = CALC[ch].data_calc.a;
        *t = CALC[ch].data_calc.t;
    }
    else
    {
        *nmu = 0;
        *ad = 0;
        *a = 0;
        *t = 0;
    }
    return CALC[ch].found;
}
/* ----------------------------------------------------------------------
   USC_GetMeasure
   ==============
Descripcion:
Devuelve:
   ---------------------------------------------------------------------- */
WORD USC_GetMeasureDetect (WORD *nmu, short *ad, float *a, float *t, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (CALC[ch].found)
    {
        *nmu = CALC[ch].data_detect.nmu;
        *ad = CALC[ch].data_detect.ad;
        *a = CALC[ch].data_detect.a;
        *t = CALC[ch].data_detect.t;
    }
    else
    {
        *nmu = 0;
        *ad = 0;
        *a = 0;
        *t = 0;
    }
    return CALC[ch].found;
}
/* ----------------------------------------------------------------------
   USC_GetAscanNum
   ===============
Descripcion:
   Lee el numero de trazas programado en un barrido con numero de
   trazas limitado.

Devuelve: Numero de trazas a adquirir. [0 .. 65535]
   ---------------------------------------------------------------------- */
WORD USC_GetAscanNum(void) {return HW_GetWNTR();}
/* ----------------------------------------------------------------------
   USC_GetAcqMode
   ==============
Descripcion:
   Lee el modo de adquisición configurado.

Parametros:
   ch:   Canal.

Devuelve: - Modo de adquisicion.
            0 -> Modo VIDEO,
            1 -> Modo RF (Radiofrecuencia),
            2 -> Modo TEST (Señal diente de sierra),
            3 -> CAL (RF con muestreo simultáneo de los A/Ds).
            4 -> Modo VIDEO con la onda rectificada completa
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetAcqMode (int ch)
{
int result = HW_GetWRCO_MODO(ch);

    if (ch < 0) ch = HW_GetChannel();
    if (result < 0) RLOG(result);
    if (result == USC_ADQMODE_VID)
    {
        if (Ch[ch]._acqMode == USC_ADQMODE_RF) Ch[ch]._acqMode = USC_ADQMODE_VID;
    }
    else if (Ch[ch]._acqMode != USC_ADQMODE_RF) Ch[ch]._acqMode = USC_ADQMODE_RF;
    return Ch[ch]._acqMode;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetAcqModeAnt (void) {return gb_acq_mode_ant;}
/* ----------------------------------------------------------------------
   USC_GetVideoFullRect
   ====================
Descripcion:
   Comprueba si el modo de visualizacion es VIDEO con la onda rectificada
   completa.

Parametros:
   ch:   Canal.

Devuelve: 0 -> Modo VIDEO, onda rectificada completa NO ACTIVADO
          1 -> Modo VIDEO, onda rectificada completa ACTIVADO
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
/*int USC_GetVideoFullRect (int ch)
{
    if (ch < 0) return USC._VIDFullRect;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._VIDFullRect;
} */
/* ----------------------------------------------------------------------
   USC_GetOffset
   =============
Descripcion:
   Lee los valores programados que ajustan el Offset en las muestras pares
   e impares.

Parametros:
   (*par):   Devuelve el valor programado para el offset de las muestras pares.
   (*impar): Devuelve el valor programado para el offset de las muestras
             impares.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetOffset (short *par, short *impar, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    *par = HW_GetWOFF_PAR(ch);
    *impar = HW_GetWOFF_IMPAR(ch);
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_GetAttenuatorEnable
   =======================
Descripcion:
   Lee el valor programado para la activacion del atenuador.

Parametros:
   ch:   Canal.

Devuelve: - El valor programado para la atenuación.
            0 --> Atenuador 0 dB,
            1 --> Atenuador 20 dB.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetAttenuatorEnable (int ch) {return RLOG(HW_GetWGAN_ATEN(ch));}
/* ----------------------------------------------------------------------
   USC_GetReceive
   ==============
Descripcion:
   Lee el valor programado para el modo de recepcion.

Parametros:
   ch:   Canal.

Devuelve: - el valor programado del modo de adquisicíón
            1 -> modo transmisión
            0 -> modo pulso-eco.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetReceive (int ch) {return RLOG(HW_GetWRCO_TR(ch));}
/* ----------------------------------------------------------------------
   USC_GetAscanEnable
   ==================
Descripcion:
   Lee el valor prgramado para habilitar / deshabilitar la trasferencia del
   Ascan a memoria principal.

Devuelve: 0 -> La señal Ascan no se almacena, por lo tanto no se puede leer.
          1 -> La señal Ascan se almacena para poder leerla.
   ---------------------------------------------------------------------- */
WORD USC_GetAscanEnable (void) {return HW_GetWRCO_ASCAN();}
/* ----------------------------------------------------------------------
   USC_GetTrigLevelEnable
   ======================
Descripcion:
   Lee el valor programado para habilitar / deshabilitar el disparo
   por nivel.

Devuelve: 0 -> Deshabilita el disparo por nivel.
          1 -> Habilita el disparo por nivel.
   ---------------------------------------------------------------------- */
WORD USC_GetTrigLevelEnable (void) {return HW_GetWRCO_NIVEL();}
/* ----------------------------------------------------------------------
   USC_GetTrigLevel
   ================
Descripcion:
   Lee el valor programado del umbral para el disparo por nivel.

Devuelve: Valor del umbral de disparo. Rango de 0 (0%) a 255 (100%).
          El hardware multiplica por 2 este valor para cubrir el rango
          [0, 510] y considera unicamente el valor absoluto de la señal.
   ---------------------------------------------------------------------- */
WORD USC_GetTrigLevel (void) {return HW_GetWINT0_UMB();}
/* ----------------------------------------------------------------------
   USC_GetChannel
   ==============
Descripcion:
   Lee el canal activo en emision y recepcion (transmision o pulso-eco)

Devuelve: Canal activo.
   ---------------------------------------------------------------------- */
WORD USC_GetChannel (void) {return HW_GetChannel();}
/* ----------------------------------------------------------------------
   USC_GetPRF
   ==========
Descripcion:
   Lee la frecuencia de repeticion de pulsos PRF, esta frecuencia determina
   el tiempo minimo entre disparos.

Devuelve (Hz): Frecuencia de PRF.
   ---------------------------------------------------------------------- */
int USC_GetPRF (void) {return Round32(1000000. / (float)(HW_GetWHOLD()+1));}
/* ----------------------------------------------------------------------
   USC_GetGain
   ===========
Descripcion:
   Lee el valor de la ganancia.

Parametros:
   ch:        Canal.

Devuelve (dB): - Ganancia.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetGain (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Ganancia;
}
/* ----------------------------------------------------------------------
   USC_GetVideoScale
   =================
Descripcion:
   Lee el factor de escalado obtendo al aplicar el filtro de video.
   Cuando el modo de adquision es 'video', debemos multiplicar todo el AScan
   por el factor de escalado.

Parametros:
   ch:        Canal.

Devuelve: - Factor de escalado
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetVideoScale (int ch)
{
    if (ch < 0) return USC._EscalaVID;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._EscalaVID;
}
/* ----------------------------------------------------------------------
    USC_GetAcqTime
    ==============
Descripcion:
   Lee el tiempo de adquisicion del AScan.

Parametros:
   ch:        Canal.

Devuelve (µs): - Tiempo de adquisicion.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetAcqTime (int ch)
{
    if (ch < 0) return USC._TAdq;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._TAdq;
}
/* ----------------------------------------------------------------------
   USC_GetSamplesNum
   =================
Descripcion:
   Lee el numero de muestras correspondientes al tiempo de adquisición
   programado.

Parametros:
   ch:    Canal.

Devuelve: - Numero de muestras.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetSamplesNum (int ch)
{
    if (ch < 0) return USC._USCNMu;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._USCNMu;
}
/* ----------------------------------------------------------------------
   USC_GetReductionFactor
   ======================
Descripcion:
   Lee el factor de compresion programado.

Parametros:
   ch:    Canal.

Devuelve: - El factor de compresion programado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetReductionFactor (int ch) {return RLOG(HW_GetWTS_R(ch));}
/* ----------------------------------------------------------------------
   USC_GetDownSamplingFactor
   =========================
Descripcion:
   Lee el factor de diezmado programado. Este factor define la frecuencia
   de muestreo.

   (D) Factor de Diezmado, valor comprendido entre 1 y 16.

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

Parametros:
   ch:    Canal.

Devuelve: - El factor de diezmado programado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetDownSamplingFactor (int ch) {return RLOG(HW_GetWTS_D(ch));}
/* ----------------------------------------------------------------------
   USC_GetSamplingFreq
   ===================
Descripcion:
   Lee la frecuencia de muestreo programada.

Parametros:
   ch:    Canal.

Devuelve (MHz): - Frecuencia de muestreo
                - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetSamplingFreq (int ch)
{
int srate;

    if (ch < 0) ch = 0;//return (float)USC._FrecM;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((srate = HW_GetWTS_D(ch)) < 0) return RLOG(srate);
    return USC_RangeMaxSamplingFrequency() / (float)srate;
}
/* ----------------------------------------------------------------------
   USC_GetDelay
   ============
Descripcion:
   Lee el valor programado del retardo entre la emision del pulser y el
   inicio de la adquisicion.

Parametros:
   ch:    Canal.

Devuelve (µs): - Tiempo de retardo programado.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetDelay (int ch)
{
    if (ch < 0) return USC._Delay;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Delay;
}
/* ----------------------------------------------------------------------
   USC_GetTrigSource
   =================
Descripcion:
   Lee el valor programado de la fuente de disparo.

Devuelve: 0 -> Disparo por Software.
          1 -> Fuente de disparo Externa.
          2 -> Disparo por Encoder.
          3 -> Disparo por PRF.
   ---------------------------------------------------------------------- */
WORD USC_GetTrigSource (void) {return HW_GetWRCO_DISP();}
/* ----------------------------------------------------------------------
   USC_GetPulseWidth
   =================
Descripcion:
   Lee el valor programado del ancho del pulso de disparo.

Parametros:
   ch:    Canal.

Devuelve (ns): - Ancho del pulso.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetPulseWidth (int ch)
{
int result;

    if ((result = HW_GetWPUL_TPUL(ch)) < 0) return RLOG(result);
    return (float)HW_WPulseToTime((WORD)result);
}
/* ----------------------------------------------------------------------
   USC_GetPulseAmplitude
   =====================
Descripcion:
   Lee el valor programado de la tension del pulso de excitacion.

Devuelve (V): - Tension del pulso.
   ---------------------------------------------------------------------- */
float USC_GetPulseAmplitude (void)
{
//   return USC_CalPulseAmplitude (COM._AmpP);
float result;

    switch(COM._AmpP)
    {
    case USC_APUL_20V: result = 20; break;
    case USC_APUL_30V: result = 30; break;
    case USC_APUL_50V: result = 50; break;
    case USC_APUL_75V: result = 75; break;
    case USC_APUL_100V: result = 100; break;
    case USC_APUL_125V: result = 125; break;
    case USC_APUL_150V: result = 150; break;
    case USC_APUL_200V: result = 200; break;
    case USC_APUL_250V: result = 250; break;
    case USC_APUL_300V: result = 300; break;
    case USC_APUL_350V: result = 350; break;
    case USC_APUL_400V: result = 400; break;
    default:
        result = ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
        break;
    }
    return result;
}
/* ----------------------------------------------------------------------
   USC_GetPulserEnable
   ===================
Descripcion:
   Lee el valor programado para habilitar / deshabilitar el disparo
   de los pulsers.

Devuelve: 0 -> Los pulser no estan habilitados. No se produce disparo.
          1 -> Los pulser estan habilitados.
   ---------------------------------------------------------------------- */
WORD USC_GetPulserEnable (void) {return HW_GetWRCO_HPUL();}
/* ----------------------------------------------------------------------
   USC_GetPulsesNum
   ================
Descripcion:
    Lee el numero de pulsos programado del pulser.

Devuelve: Numero de pulsos.
   ---------------------------------------------------------------------- */
int USC_GetPulsesNum (void) {return HW_GetWPUL_NPUL();}
/* ----------------------------------------------------------------------
   USC_GetTransducerFreq
   =====================
Descripcion:
   Lee el valor de la frecuencia del transductor.

Parametros:
   ch:    Canal.

Devuelve (KHz): - Frecuencia del transductor.
                - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetTransducerFreq (int ch)
{
    if (ch < 0) return USC._Frec_P;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Frec_P;
}
/* ----------------------------------------------------------------------
   USC_GetEMIFilterEnable
   ======================
Descripcion:
   Lee el valor programado para la habilitación del filtro EMI.

Parametros:
   ch:    Canal.

Devuelve: 0 -> filtro EMI no esta programado.
          1 -> el filtro EMI está programado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetEMIFilterEnable (int ch)
{
    if (ch < 0) return USC._FiltroEMI;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._FiltroEMI;
}
/* ----------------------------------------------------------------------
    USC_GetEMIFilterSW
    ==================
Descripcion:
   Lee si el tipo de filtro EMI que se esta aplicando es por software.

Parametros:
   ch:    Canal.

Devuelve: 0 -> el filtro EMI programado no es por software.
          1 -> el filtro EMI programado es por software.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetEMIFilterSW (int ch)
{
    if (ch < 0) return USC._FiltroEMISW;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._FiltroEMISW;
}
/* ----------------------------------------------------------------------
   USC_GetEMIFilterHW
   ==================
Descripcion:
   Lee si el tipo de filtro EMI que se esta aplicando es por hardware.

Parametros:
   ch:    Canal.

Devuelve: 0 -> el filtro EMI programado no es por hardware.
          1 -> el filtro EMI programado es por hardware.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetEMIFilterHW (int ch)
{
    if (ch < 0) return USC._FiltroEMIHW;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._FiltroEMIHW;
}
/* ----------------------------------------------------------------------
   USC_GetEMIFilterNum
   ===================
Descripcion:
   Lee el numero de Ascan utilizados por el filtro EMI.

Parametros:
   ch:    Canal.

Devuelve: - Numero de Ascan utilizadas para realizar el filtrado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetEMIFilterNum (int ch)
{
    if (ch < 0)
    {
        if (USC._FiltroEMISW) return USC._NFiltroEMI;
        return USC_HW_NEMI;
    }
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (Ch[ch]._FiltroEMISW) return Ch[ch]._NFiltroEMI;
    return USC_HW_NEMI;
}
/* ----------------------------------------------------------------------
   USC_GetRFFilterEnable
   =====================
Descripcion:
   Lee el valor programado para la habilitacion del filtro digital RF.

Parametros:
   ch:    Canal.

Devuelve: 0 -> el filtro digital no está activado.
          1 -> el filtro digital está activado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetRFFilterEnable (int ch)
{
    if (ch < 0) return USC._FiltroRF;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._FiltroRF;
}
/* ----------------------------------------------------------------------
   USC_GetRFLowFreq
   ================
Descripcion:
   Lee el valor programado del frecuencia de corte inferior del filtro
   digital RF.

Parametros:
   ch:    Canal.

Devuelve (KHz): - Frecuencia de corte inferior.
                - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetRFLowFreq (int ch)
{
    if (ch < 0) return USC._Frec_B;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Frec_B;
}
/* ----------------------------------------------------------------------
   USC_GetRFHighFreq
   =================
Descripcion:
   Lee el valor programado del frecuancia de corte superior del filtro
   digital RF.

Parametros:
   ch:    Canal.

Devuelve (KHz): - Frecuencia de corte superior.
                - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetRFHighFreq (int ch)
{
    if (ch < 0) return USC._Frec_A;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Frec_A;
}
/* ----------------------------------------------------------------------
   USC_GetAverageEnable
   ====================
Descripcion:
   Lee el valor programado para la habilitacion del promediador.

Parametros:
   ch:    Canal.

Devuelve: 0 -> el promediador está deshabilitado.
          1 -> el promediador está habilitado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetAverageEnable (int ch)
{
    if (ch < 0) return USC._Promedio;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Promedio;
}
/* ----------------------------------------------------------------------
   USC_GetAverageNum
   =================
Descripcion:
   Lee el numero de Ascan utilizado por el promediador.

Parametros:
   ch:    Canal.

Devuelve: - Numero de Ascan promediadas.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetAverageNum (int ch)
{
    if (ch < 0) return USC._NPromedio;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._NPromedio;
}
/* ----------------------------------------------------------------------
   USC_GetReject
   =============
Descripcion:
   Lee el valor programado del nivel de 'reject', a partir del cual se
   considera la señal del AScan. La señal por debajo de este nivel se
   considera nula.

Parametros:
   ch:    Canal.

Devuelve: - (%) El valor de 'reject' programado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetReject (int ch)
{
    if (ch < 0) return USC._Reject;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Reject;
}
/* ----------------------------------------------------------------------
   USC_GetStartGate
   ================
Descripcion:
   Lee el valor programado de tiempo inicial de una puerta.

Parametros:
   g:  Puerta [0..2]
   ch: Canal.

Devuelve: - (µs) El tiempo inicial programado.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetStartGate (WORD g, int ch)
{
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (ch < 0) return USC._Gate[g].TIni;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Gate[g].TIni;
}
/* ----------------------------------------------------------------------
   USC_ReadStartTimeLinkedGate
   ===========================
Descripcion:
   Lee el tiempo inicial de la puerta 2 cuando esta enlazada.
   Cuando las puertas estan enlazadas ('USC_SetLinkedGate') el valor inicial de
   la puerta 2 comenzará a contar a partir del pico detectado en la puerta 1,
   Tiempo inicial Puerta 2 (Real) = Tiempo Pico Puerta 1 +
      + Tiempo inicial Puerta 2 (Configurado)

Parametros:
   ch: Canal.

Devuelve: - (µs) Tiempo inicial en el que comienza la puerta 2.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_ReadStartTimeLinkedGate (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return RLOG(USC_SamplesNumToAcqTime(Ch[ch]._GateEnlaza_NMuIni));
}
/* ----------------------------------------------------------------------
   USC_GetEndGate
   ==============
Descripcion:
   Lee el valor programado de tiempo final de una puerta.

Parametros:
   g:  Puerta [0..2]
   ch: Canal.

Devuelve (µs): - El tiempo final programado.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetEndGate (WORD g, int ch)
{
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (ch < 0) return USC._Gate[g].TFin;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Gate[g].TFin;
}
/* ----------------------------------------------------------------------
   USC_GetThrGate
   ==============
Descripcion:
   Lee el valor programado del umbral de una puerta.

Parametros:
   g: puerta [0..2]
   ch: Canal.

Devuelve (% de pantalla): - Umbral programado en % de pantalla.
                          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetThrGate (WORD g, int ch)
{
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (ch < 0) return USC._Gate[g].Umbral;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Gate[g].Umbral;
}
/* ----------------------------------------------------------------------
   USC_GetTypeGate
   ===============
Descripcion:
   Lee el valor programado del tipo de puerta.

Parametros:
   g: puerta [0..2]
   ch: Canal.

Devuelve: 0 -> en la puerta g se captura el minimo de la señal en la puerta.
          1 -> en la puerta g se captura el maximo de la señal en la puerta.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetTypeGate (WORD g, int ch)
{
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (ch < 0) return USC._Gate[g].Tipo;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Gate[g].Tipo;
}
/* ----------------------------------------------------------------------
   USC_GetGateEnable
   =================
Descripcion:
   Devuelve el valor programado de habilitacion de una puerta.

Parametros:
   g: puerta [0..2]
   ch: Canal.

Devuelve: 0 -> la puerta está deshabilitada.
          1 -> la puerta esta habilitada.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetGateEnable (WORD g, int ch)
{
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    if (ch < 0) return USC._Gate[g].Enable;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._Gate[g].Enable;
}
/* ----------------------------------------------------------------------
   USC_GetLinkedGate
   =================
Descripcion:
   Lee el valor programado de habilitacion de las puertas enlazadas.

Parametros:
   ch: Canal.

Devuelve: 0 -> las puertas enlazadas estan deshabilitadas.
          1 -> las puertas enlazadas estan habilitadas.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetLinkedGate (int ch) {return RLOG(HW_GetWCOW_LIGA(ch));}
/* ----------------------------------------------------------------------
   USC_GetEncoderConfig
   ====================
Descripcion:
   Lee el numero incremental de pasos de encoder programado para que se produzca
   el disparo.

Devuelve: Numero de pasos programado para el disparo.
   ---------------------------------------------------------------------- */
WORD USC_GetEncoderConfig (void) {return HW_GetWINT1_IE();}
/* ----------------------------------------------------------------------
   USC_GetEncoderTrigger
   =====================
Descripcion:
   Devuelve el encoder de disparo, encoder con el que se inicia la
   adquisición según el número de pasos configurado con la función
   USC_SetEncoderConfig()

Devuelve: Encoder seleccionado para realizar el disparo.
          0 -> Encoder X
          1 -> Encoder Y
   ---------------------------------------------------------------------- */
WORD USC_GetEncoderTrigger (void)
{
int result = HW_GetWAX0_ENCXY();

    if (result == 0) return 1;
    else if (result == 1) return 0;
    else return result;
}
/* ----------------------------------------------------------------------
   USC_GetCATEnable
   ================
Descripcion:
   Lee el valor programado de habilitacion de la curva CAT.

Parametros:
   ch: Canal.

Devuelve: 0 -> Curva CAT desactivada.
          1 -> Curva CAT activada.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetCATEnable (int ch) {return RLOG(HW_GetWNCAT_ENCAT(ch));}
/* ----------------------------------------------------------------------
   USC_ReadAscanCount
   ==================
Descripcion:
   Lee el numero de AScan correspondiente a la ultima adquicion.

Parametros:
   ch: Canal.

Devuelve: - Nuemro de Ascan.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadAscanCount (int ch)
{
    if (ch < 0) return USC._AScan_Count;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    Ch[ch]._DataUpdate = 0;
    return Ch[ch]._AScan_Count;
}
/* ----------------------------------------------------------------------
   USC_ReadAscanStatus
   ===================
Descripcion:
   Lee la palabra de estado correspondiente a la ultima adquicion.

Parametros:
   ch: Canal.

Devuelve: - Palabra de estado (ver formato de la palabra de estado rgRDPE
          en 'uscreg.h').
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadAscanStatus (int ch)
{
    if (ch < 0) return USC._PES;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    Ch[ch]._DataUpdate = 0;
    return Ch[ch]._PES;
}
/* ----------------------------------------------------------------------
   USC_ReadAscanEncoder
   ====================
Descripcion:
   Lee el valor de los encoders correspondiente a la ultima adquicion.

Parametros:
   ch: Canal.
   (*encx): Lectura del encoder X.
   (*ency): Lectura del encoder Y.

Devuelve: Ver codigos de error en 'return.h'
   ---------------------------------------------------------------------- */
int USC_ReadAscanEncoder (long *encx, long *ency, int ch)
{
    *encx = *ency = 0;
#ifdef _MOD_DISP_ENC
    if (USC_GetInfoEncoderTrigger())
    {
        if (ch < 0) ch = HW_GetChannel();
        if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
        Ch[ch]._DataUpdate = 0;
        (*encx) = Ch[ch]._EncoderAScanY * COM._SignENCY;
    #ifdef _MOD_ENCODER_Y
        if (USC_GetInfoEncoderY()) (*ency) = Ch[ch]._EncoderAScanX * COM._SignENCX;
    #endif
        return EUSC_NONE;
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif

}
/* ----------------------------------------------------------------------
   USC_ReadStartTimeLinkedGate
   ===========================
Descripcion:
   Lee la muestra inicial de la puerta 2 cuando esta enlazada.
   Cuando las puertas estan enlazadas ('USC_SetLinkedGate') el valor inicial de
   la puerta 2 comenzará a contar a partir del pico detectado en la puerta 1,
   Muestra inicial Puerta 2 (Real) = Muestra Pico Puerta 1 +
      + Muestra inicial Puerta 2 (Configurado)

Parametros:
   ch: Canal.

Devuelve: - Numero de muestra en la que comienza la puerta 2.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadStartSampleLinkedGate (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL)
      return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._GateEnlaza_NMuIni;
}
/* ----------------------------------------------------------------------
   USC_GetMulticanal
   =================
Descripcion:
   Lee el valor programado para el tipo de disparo monocanal o multicanal.

Devuelve: 0 -> Disparo y adquisicion Monocanal.
          1 -> Disparo y Adquisicion por los 8 canales multiplexados.
   ---------------------------------------------------------------------- */
int USC_GetMulticanal (void) {return COM._Multicanal;}
/* ----------------------------------------------------------------------
   USC_GetFirmwareProgress
   =======================
Descripcion:
   Lee el proceso, en numero bytes, de la carga del archivo de firmware cargado
   con la función USC_LoadFirmware();

Devuelve: Progreso de la carga del firmware.
   ---------------------------------------------------------------------- */
//int USC_GetFirmwareProgress (void) {return COM._FirmwareProgress;}
/* ----------------------------------------------------------------------
   USC_GetNumChannels
   ==================
Descripcion:
   Lee el numero de canales de que dispone el Ultrascope.

Devuelve: Numero de canales habilitados.
   ---------------------------------------------------------------------- */
int USC_GetNumChannels (void) {return USC_NUM_CHANNEL;}
/* ----------------------------------------------------------------------
   USC_GetHighGain
   ===============
Descripcion:
   Lee el valor programado para la alta ganancia del amplificador.

Parametros:
   ch: Canal.

Devuelve: 0 -> Alta ganancia no está activada.
          1 -> Alta ganancia está activada.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetHighGain (int ch) {return RLOG(HW_GetWRCO_HIGAN(ch));}
/* ----------------------------------------------------------------------
   USC_SetTrigLevelTimeout
   =======================
Descripcion:
   Lee el valor programado del tiempo maximo de espera por nivel de disparo.

Devuelve (µs): Tiempo maximo de espera por nivel de disparo.
   ---------------------------------------------------------------------- */
float USC_GetTrigLevelTimeout (void) {return (float)HW_GetWTRG() / 10.;}
/* ----------------------------------------------------------------------
   USC_GetGananciaCAT
   ==================
Descripcion:
   Lee el valor de ganancia programada del amplificador (0..48 dB).

Parametros:
   ch: Canal.

Devuelve (dB): - Ganancia del amplificador.
               - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
float USC_GetGananciaCAT (int ch)
{
    if (ch < 0) return USC._GananciaCAT;
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._GananciaCAT;
}
/* ----------------------------------------------------------------------
   USC_GetGainRFEnable
   ===================
Descripcion:
   Lee el valor programado para la habilitacion de la ganancia adicional del
   filtro digital RF.

Parametros:
   ch: Canal.

Devuelve: 0 -> Habilitada la ganancia adicional del filtro RF.
          1 -> Deshabilitada la ganancia adicional del filtro RF.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetGainRFEnable (int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    return Ch[ch]._GainRF;
}
/* ----------------------------------------------------------------------
   USC_GetBuffer
   =============
Descripcion:
   Obtiene desde el buffer interno del PC (utilizado por la funcion 'USC_Acq'),
   los datos correspondiente al ultimo disparo no leido, para su lectura
   posterior con las funciones USC_ReadAscan() y USC_ReadGates().

Parámetros:
   (*numdat): Numero de muestras del último Ascan preparado para ser leido con
              la funcion 'USC_ReadAscan()'

Devuelve: - Numero de datos correspondiente a la ultima adquisicion,
          este numero incluye el numero muestras del ascan y el resto de datos
          de la adquisicion: picos, lectura de encoder, puertas enlazadas,
          palabra de estado, etc.
          - (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_GetBuffer (unsigned long *numdat)
{
int result = EUSC_NONE;
BYTE i;
unsigned long ndat = 0;

    *numdat = 0;
    for (i=0; i<USC_NUM_CHANNEL; i++)
    {
        if (!Ch[i]._DataUpdate)
        {
            if ((USC_ReadNumDatosBuffer(i)) > 0)
            {
                if (Ch[i]._AScan != NULL) {free (Ch[i]._AScan); Ch[i]._AScan = NULL;}
                if ((ndat = USC_ReadNumMuestrasBuffer(i)) > 0)
                {
                    if ((Ch[i]._AScan = (short *)calloc(1,sizeof(short)*ndat+10)) == NULL)
                    {
                        BUFFER[i].Clear();
                        return ELOG("Error de memoria (malloc), reserva de memoria dinamica incorrecta.",EUSC_MEM);
                    }
                }
                if ((result = BUFFER[i].Read(Ch[i]._AScan, numdat, &ndat)) < 0)
                  return RLOG(result);
    //            if (ndat > 0)
                Ch[i]._DataUpdate = 1;
            }
        }
    }
    return ndat;
}
/* ----------------------------------------------------------------------
   USC_GetAscanLost
   ================
Descripcion:
   Lee el numero de AScan perdidas.

Devuelve: Numero de AScan perdidas.
   ---------------------------------------------------------------------- */
unsigned long USC_GetAscanLost (void) {return COM._AScanPerdidas;}
/* ----------------------------------------------------------------------
   USC_ReadAscan
   =============
Descripcion:
   Lee el AScan capturado, con la funcion 'USC_Acq', mas antiguo que aun no
   ha sido leido.
   Antes de ejecutar esta funcion, es necesario llamar a la funcion
   USC_GetBuffer(), para poder actualizar los datos del ultimo disparo no
   leido.

Parametros:
   (*ascan): Devuelve el AScan capturado, debe ser un puntero a la zona de
             memoria donde se va a copiar el Ascan, por lo tanto debe tener
             el tamaño adecuado, el tamaño del Ascan se puede conocer con la
             funcion 'USC_ReadAscanSamples'.
   (*ndat):  Devuelve el numero de muestras adquiridas.
   ch:       Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadAscan (short *ascan, unsigned long *ndat, int ch)
{
//    try
//    {
        *ndat = 0;
        if (ch < 0) ch = HW_GetChannel();
        if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
        if (ascan != NULL)
        {
            if (Ch[ch]._AScan != NULL && Ch[ch]._NumDatos > 0)
            {
               if (Ch[ch]._NumDatos >= Ch[ch]._USCNMu)
                  memcpy((short *)ascan, (short *)Ch[ch]._AScan, Ch[ch]._USCNMu*2);
               else
                  memcpy((short *)ascan, (short *)Ch[ch]._AScan, Ch[ch]._NumDatos*2);
                free(Ch[ch]._AScan);
                Ch[ch]._AScan = NULL;
                *ndat = Ch[ch]._USCNMu;
            }
        }
        else return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
        Ch[ch]._NumDatos = 0;
        Ch[ch]._DataUpdate = 0;
//    }
//    catch (Exception &E)
//    {
//        EELOG(&E);
//        throw;
//    }
//    catch (exception &e)
//    {
//        EeLOG(&e);
//        throw;
//    }
//    catch (...)
//    {
//        NEELOG();
//        throw;
//    }
	return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_ReadAscanSamples
   ====================
Descripcion:
   Lee el numero de muestars del ultimo AScan capturado con la funcion 'USC_Acq'.

Parametros:
   (*ndat) : Devuelve el numero de muestras adquiridas.
   ch      : Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadAscanSamples (unsigned long *ndat, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (Ch[ch]._NumDatos == 0) *ndat = 0;
    else *ndat = Ch[ch]._USCNMu;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_ReadGates
   =============
Descripcion:
   Lee los picos de una puerta correspondiente a la adquisicion (con la funcion
   'USC_Acq')mas antigua aun no leida.
   Antes de ejucutar esta funcion, es necesario llamar a la funcion
   USC_GetBuffer(), para poder actualizar los datos del ultimo disparo no
   leido.

Parametros:
   (*alarm)   : Devuelve si se ha superado el umbral.
                0 -> No se ha superado el umbral programado
                1 -> Se ha superado el umbral programado
   (*nmpk)    : Devuelve el numero de muestra a la que corresponde el pico.
   (*apk)     : Devuelve la amplitud del pico.
   (*apk_app) : Devuelve la amplitud del pico, en % de pantalla.
   (*tpk) (µs): Devuelve el valor temporal (en µs) del pico.
   g          : Indice de la puerta.
   ch         : Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReadGates (WORD *alarm, WORD *nmpk, short *apk, float *apk_app, float *tpk, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g >= USC_NUM_GATES) return ELOG("Error de numero de puerta, la puerta a la que se desea acceder esta fuera de rango.",EUSC_GATE);
    {
        if (Ch[ch]._Gate[g].Enable)
        {
            if (nmpk != NULL) *nmpk = Ch[ch]._Gate[g].NMpk;
            if (apk != NULL) *apk = Ch[ch]._Gate[g].Apk;
            if (apk_app != NULL) *apk_app = Ch[ch]._Gate[g].Apk_App;
            if (tpk != NULL) *tpk = Ch[ch]._Gate[g].Tpk;
            if (alarm != NULL) *alarm = Ch[ch]._Gate[g].peak;
        }
        else
        {
            if (nmpk != NULL) *nmpk = 0;
            if (apk != NULL) *apk = 0;
            if (apk_app != NULL) *apk_app = 0;
            if (tpk != NULL) *tpk = 0;
            if (alarm != NULL) *alarm = 0;
        }
    }
    Ch[ch]._DataUpdate = 0;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_RangeMinAcqTime
   ===================
Descripcion:
   Lee el valor minimo valido para el tiempo de adquisicion.

Devuelve (µs): Valor minimo del tiempo de adquisicion.
   ---------------------------------------------------------------------- */
int USC_RangeMinAcqTime (void) {return USC_MIN_TADQ;}
/* ----------------------------------------------------------------------
   USC_RangeMaxAcqTime
   ===================
Descripcion:
   Lee el valor maximo valido para el tiempo de adquisicion.

Devuelve (µs): Valor maximo del tiempo de adquisicion.
   ---------------------------------------------------------------------- */
int USC_RangeMaxAcqTime (void) {return USC_MAX_TADQ;}
/* ----------------------------------------------------------------------
   USC_RangeMinGain
   ================
Descripcion:
   Lee el valor minimo valido para la ganancia.

Devuelve (dB): Valor minimo de la ganancia.
   ---------------------------------------------------------------------- */
int USC_RangeMinGain (void) {return USC_MIN_GAIN;}
/* ----------------------------------------------------------------------
   USC_RangeMaxGain
   ================
Descripcion:
   Lee el valor maximo valido para la ganancia.

Devuelve (dB): Valor maximo de la ganancia.
   ---------------------------------------------------------------------- */
int USC_RangeMaxGain (void) {return USC_MAX_GAIN;}
/* ----------------------------------------------------------------------
   USC_RangeMinDelay
   =================
Descripcion:
   Lee el valor minimo valido para el tiempo de retardo.

Devuelve (µs): Valor minimo del tiempo de retardo
   ---------------------------------------------------------------------- */
int USC_RangeMinDelay (void) {return USC_MIN_DELAY;}
/* ----------------------------------------------------------------------
   USC_RangeMaxDelay
   =================
Descripcion:
   Lee el valor maximo valido para el tiempo de retardo.

Devuelve (µs): Valor maximo del tiempo de retardo
   ---------------------------------------------------------------------- */
int USC_RangeMaxDelay (void)
{
    if (HW_GetWINT0_HIRES()) return USC_MAX_DELAY_25;
    else return USC_MAX_DELAY_100;
}
/* ----------------------------------------------------------------------
   USC_RangeMinWidthPulse
   ======================
Descripcion:
   Lee el valor minimo valido para el ancho de pulso de disparo

Devuelve (ns): Valor minimo del ancho de pulso de disparo.
   ---------------------------------------------------------------------- */
int USC_RangeMinWidthPulse (void) {return USC_MIN_WPULSE;}
/* ----------------------------------------------------------------------
   USC_RangeMaxWidthPulse
   ======================
Descripcion:
   Lee el valor maximo valido para el ancho de pulso de disparo

Devuelve (ns): Valor maximo del ancho de pulso de disparo.
   ---------------------------------------------------------------------- */
int USC_RangeMaxWidthPulse (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return HW_WPulseToTime(HW_MAX_WPUL_TPUL);
   else // Standard Frequency
      return HW_WPulseToTime(320);
}
/* ----------------------------------------------------------------------
   USC_RangeMinPulseAmplitude
   ==========================
Descripcion:
   Lee el valor minimo valido para la amplitud del pulso de disparo

Devuelve (V): Valor minimo de la amplitud del pulso de disparo.
   ---------------------------------------------------------------------- */
int USC_RangeMinPulseAmplitude (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return USC_MIN_PulseAmplitude_LF;
   else // Standard Frequency
      return USC_MIN_PulseAmplitude_ST;
}
/* ----------------------------------------------------------------------
   USC_RangeMaxAmplitudePulse
   ==========================
Descripcion:
   Lee el valor maximo valido para la amplitud del pulso de disparo

Devuelve (V): Valor maximo de la amplitud del pulso de disparo.
   ---------------------------------------------------------------------- */
int USC_RangeMaxAmplitudePulse (void) {return USC_MAX_APULSE;}
/* ----------------------------------------------------------------------
   USC_RangeMinPulsesNum
   =====================
Descripcion:
   Lee el valor minimo valido para el numero de pulsos.

Devuelve: Numero minimo de pulsos.
   ---------------------------------------------------------------------- */
int USC_RangeMinPulsesNum (void) {return USC_MIN_NPULSES;}
/* ----------------------------------------------------------------------
   USC_RangeMaxPulsesNum
   =====================
Descripcion:
   Lee el valor maximo valido para el numero de pulsos.

Devuelve: Numero maximo de pulsos.
   ---------------------------------------------------------------------- */
int USC_RangeMaxPulsesNum (void) {return USC_MAX_NPULSES;}
/* ----------------------------------------------------------------------
   USC_RangeMinRFFilterFreq
   ========================
Descripcion:
   Lee el valor minimo valido para la frecuencia de corte del filtro digital RF.

Devuelve (KHz): Valor minimo para la frecuencia de corte del filtro digital RF.
   ---------------------------------------------------------------------- */
int USC_RangeMinRFFilterFreq (void)
{
int ch = HW_GetChannel();

    //return MIN_RF_FREC;
    return 0;
//    return round (Ch[ch]._FrecM * 1000. / NFIL);
}
/* ----------------------------------------------------------------------
   USC_RangeMaxRFFilterFrequency
   ========================
Descripcion:
   Lee el valor maximo valido para la frecuencia de corte del filtro digital RF.

Devuelve (KHz): Valor maximo para la frecuencia de corte del filtro digital RF.
   ---------------------------------------------------------------------- */
int USC_RangeMaxRFFilterFrequency (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return USC_MAX_RFFilterFrequency_LF;
   else // Standard Frequency
      return USC_MAX_RFFilterFrequency_ST;
}
/* ----------------------------------------------------------------------
   USC_RangeMinPRF
   ===============
Descripcion:
   Lee el valor minimo valido para la frecuencia de repeticion de pulsos.

Devuelve (KHz): Minima frecuencia de repeticion de pulsos (PRF).
   ---------------------------------------------------------------------- */
int USC_RangeMinPRF (void) {return USC_MIN_PRF;}
/* ----------------------------------------------------------------------
   USC_RangeMaxPRF
   ===============
Descripcion:
   Lee el valor maximo valido para la frecuencia de repeticion de pulsos.

Devuelve (KHz): Maxima frecuencia de repeticion de pulsos (PRF).
   ---------------------------------------------------------------------- */
int USC_RangeMaxPRF (void) {return USC_MAX_PRF;}
/* ----------------------------------------------------------------------
   USC_RangeMinTransducerFreq
   ==========================
Descripcion:
   Lee el valor minimo valido para la frecuencia del transductor.

Devuelve (KHz): Minima frecuencia del transductor.
   ---------------------------------------------------------------------- */
int USC_RangeMinTransducerFrequency (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return USC_MIN_TransducerFrequency_LF;
   else // Standard Frequency
      return USC_MIN_TransducerFrequency_ST;
}
/* ----------------------------------------------------------------------
   USC_RangeMaxTransducerFreq
   ==========================
Descripcion:
   Lee el valor maximo valido para la frecuencia del transductor.

Devuelve (KHz): Maxima frecuencia del transductor.
   ---------------------------------------------------------------------- */
int USC_RangeMaxTransducerFrequency (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return USC_MAX_TransducerFrequency_LF;
   else // Standard Frequency
      return USC_MAX_TransducerFrequency_ST;
}
/* ----------------------------------------------------------------------
   USC_RangeMinAverageNum
   ======================
Descripcion:
   Lee el valor minimo valido para el numero de promediados software.

Devuelve: Numero minimo de promediados software.
   ---------------------------------------------------------------------- */
int USC_RangeMinAverageNum (void) {return USC_MIN_NAVR;}
/* ----------------------------------------------------------------------
   USC_RangeMaxAverageNum
   ======================
Descripcion:
   Lee el valor maximo valido para el numero de promediados software.

Devuelve: Numero maximo de promediados software.
   ---------------------------------------------------------------------- */
int USC_RangeMaxAverageNum (void) {return USC_MAX_NAVR;}
/* ----------------------------------------------------------------------
   USC_RangeMinEMIFilterNum
   ========================
Descripcion:
   Lee el valor minimo valido para el numero de Ascan utilizadas en el
   procesamiento del filtro EMI.

Devuelve: Numero minimo de Ascan utilizadas en el procesamiento del filtro EMI.
   ---------------------------------------------------------------------- */
int USC_RangeMinEMIFilterNum (void) {return USC_MIN_NEMI;}
/* ----------------------------------------------------------------------
   USC_RangeMaxEMIFilterNum
   ========================
Descripcion:
   Lee el valor maximo valido para el numero de Ascan utilizadas en el
   procesamiento del filtro EMI.

Devuelve: Numero maximo de Ascan utilizadas en el procesamiento del filtro EMI.
   ---------------------------------------------------------------------- */
int USC_RangeMaxEMIFilterNum (void) {return USC_MAX_NEMI;}
/* ----------------------------------------------------------------------
   USC_RangeMinReductionFactor
   ===========================
Descripcion:
   Lee el valor minimo valido para el factor de comprsion.

Devuelve: Minimo factor de compresion.
   ---------------------------------------------------------------------- */
int USC_RangeMinReductionFactor (void) {return USC_MIN_FACTOR_R;}
/* ----------------------------------------------------------------------
   USC_RangeMaxReductionFactor
   ===========================
Descripcion:
   Lee el valor maximo valido para el factor de comprsion.

Devuelve: Maximo factor de compresion.
   ---------------------------------------------------------------------- */
int USC_RangeMaxReductionFactor (void) {return USC_MAX_FACTOR_R;}
/* ----------------------------------------------------------------------
   USC_RangeMinCATPointNum
   =======================
Descripcion:
   Lee el valor minimo valido para el numero de puntos de la curva CAT.

Devuelve: Minimo numero de puntos de la curva CAT.
   ---------------------------------------------------------------------- */
int USC_RangeMinCATPointNum (void) {return USC_MIN_NCAT;}
/* ----------------------------------------------------------------------
   USC_RangeMaxCATPointNum
   =======================
Descripcion:
   Lee el valor maximo valido para el numero de puntos de la curva CAT.

Devuelve: Maximo numero de puntos de la curva CAT.
   ---------------------------------------------------------------------- */
int USC_RangeMaxCATPointNum (void) {return USC_MAX_NCAT;}
/* ----------------------------------------------------------------------
   USC_RangeMaxSamplingFreq
   ========================
Descripcion:
   Lee la frecuencia maxima de muestreo.

Devuelve (MHz): Maxima frecuencia de muestreo.
   ---------------------------------------------------------------------- */
float USC_RangeMaxSamplingFrequency (void)
{
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency
      return (float)USC_MAX_Samplingfrequency_LF;
   else // Standard Frequency
      return (float)USC_MAX_Samplingfrequency_ST;
}
/* ----------------------------------------------------------------------
   USC_RangeMinSamplingRate
   ========================
Descripcion:
   Lee el valor minimo valido para el factor de diezmado, que define la
   frecuencia de muestreo.

Devuelve: Valor minimo del factor de diezmado.
   ---------------------------------------------------------------------- */
int USC_RangeMinSamplingRate (void) {return USC_MIN_SRATE;}
/* ----------------------------------------------------------------------
   USC_RangeMaxSamplingRate
   ========================
Descripcion:
   Lee el valor maximo valido para el factor de diezmado, que define la
   frecuencia de muestreo.

Devuelve: Valor maximo del factor de diezmado.
   ---------------------------------------------------------------------- */
int USC_RangeMaxSamplingRate (void) {return USC_MAX_SRATE;}
/* ----------------------------------------------------------------------
   USC_RangeMaxAmplitudeVideo
   ==========================
Descripcion:
   Lee la amplitud maxima del Ascan en modo video, segun la resolucion del
   conversor A/D.

Devuelve: Maxima amplitud del Ascan en modo video.
   ---------------------------------------------------------------------- */
int USC_RangeMaxAmplitudeVideo (void) {return USC_AMP_MAX_VID;}
/* ----------------------------------------------------------------------
   USC_RangeMinAmplitudeRF
   =======================
Descripcion:
   Lee la amplitud minima del Ascan en modo RF, segun la resolucion del
   conversor A/D.

Devuelve: Minima amplitud del Ascan en modo RF.
   ---------------------------------------------------------------------- */
int USC_RangeMinAmplitudeRF (void) {return USC_AMP_MIN_RF;}
/* ----------------------------------------------------------------------
   USC_RangeMaxAmplitudeRF
   =======================
Descripcion:
   Lee la amplitud maxima del Ascan en modo RF, segun la resolucion del
   conversor A/D.

Devuelve: Maxima amplitud del Ascan en modo RF.
   ---------------------------------------------------------------------- */
int USC_RangeMaxAmplitudeRF (void) {return USC_AMP_MAX_RF;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetUSBId (void) {return ID_USB;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetPulseAmplitudeCode (void)
{
int result;

   switch(COM._AmpP)
   {
   case USC_APUL_20V: result = 0; break;
   case USC_APUL_30V: result = 1; break;
   case USC_APUL_50V: result = 2; break;
   case USC_APUL_75V: result = 3; break;
   case USC_APUL_100V: result = 4; break;
   case USC_APUL_125V: result = 5; break;
   case USC_APUL_150V: result = 6; break;
   case USC_APUL_200V: result = 7; break;
   case USC_APUL_250V: result = 8; break;
   case USC_APUL_300V: result = 9; break;
   case USC_APUL_350V: result = 10; break;
   default: result = 11; break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetRFFilterLimitLow (void)
{
   if (gb_usc_low_frequency_system == 1) return 0;
   else return gb_usc_rf_filter_limit_low;
}
