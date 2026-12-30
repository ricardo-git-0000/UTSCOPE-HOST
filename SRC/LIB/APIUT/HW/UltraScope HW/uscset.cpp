/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "uscreg.h"
#include "usc.h"
#include "uscdat.h"
#include "errusc.h"
#include "log.h"
#include "usb1.h"
#include "define.h"
#include "uscreg.h"
#include "utils.h"
#include "define.h"
#include "usccalc.h"
#include <sys\timeb.h>

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X T E R N A S ---------------------------
   ====================================================================== */

int USC_Load_ConfigGates (int ch=-1);

/* ______________________________________________________________________
   ------ F U N C I O N E S   N O   E X P O R T A D A S -----------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   USC_SetAir
   ==========
Descripcion:
   Habilita / Desabilita el tipo de ultrascope en modo baja frecuencia
   (inspeccion en aire).

Parametros:
   data: 0 -> Ultrascope normal.
         1 -> Ultrascope baja frecuencia.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAir(WORD data) {return RLOG(HW_SetWINT0_AIR(data));}
/* ----------------------------------------------------------------------
   USC_SetDelayHighResolution
   ==========================
Descripcion:
   Habilita / Desabilita el modo alta resolución temporal

Parametros:
   data: 0 -> Baja resolución 100 ns.
         1 -> Alta resolucion 25 ns.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el tiempo máximo de adquisición.
   - Modifica el tiempo máximo de delay.
   ---------------------------------------------------------------------- */
int USC_SetDelayHighResolution(WORD data) {return RLOG(HW_SetWINT0_HIRES(data));}
/* ----------------------------------------------------------------------
   USC_SetPRFSave
   ==============
Descripcion:
   Habilita / Desabilita el guerdar los Ascan en el modo PRF.

Parametros:
   data: 0 -> En modo PRF, solo se almacena el ultimo Ascan adquirido.
         1 -> En modo PRF, se almacenan todos los Ascan adquiridos.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPRFSave(WORD data)
{
    if (data == 1) return RLOG(HW_SetWINT0_MAN(0));
    return RLOG(HW_SetWINT0_MAN(1));
}
/* ----------------------------------------------------------------------
   USC_FuenteOff
   =============
Descripcion:
   Habilita el apagado automático de la fuente de alta tensión durante el
   ciclo de adquisicion.

Parametros:
   data:   0 --> La fuente de alta tension NO se apaga de forma automatica.
           1 --> La fuente de alta tension se apaga de forma automatica.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_FuenteOff (WORD data) {return RLOG(HW_SetWINT0_HAPAG(data));}
/* ----------------------------------------------------------------------
   USC_Stop
   ========
Descripcion:
   Detinene el ciclo de adquisicion y espera haste uqe ha finalizado el ciclo.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_Stop (void)
{
int result = HW_STOP();

    HW_WaitEOP();
    return RLOG(result);
}
/* ----------------------------------------------------------------------
   USC_SetGananciaCAL
   ==================
Descripcion:
   Configura los parametros de ganancia de forma manual.

Parametros:
   gain (dB): Ganancia del amplificador. Puede tomar los valores 0 a 48 dB.
   high:      0 -> Alta ganancia deshabilitada
              1 -> Alta ganancia +12 dB
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetGananciaCAL (float gain, WORD high, int ch)
{
int result;

    if ((result = HW_SetWGAN_GAIN(dBToUSC(gain),ch)) < 0) return RLOG(result);
    if ((result = HW_SetWRCO_HIGAN(high,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

/* ----------------------------------------------------------------------
   USC_SetMeasure
   ==============
Descripcion:
   ---------------------------------------------------------------------- */
void USC_SetMeasure (float thr_detect, float thr_calc, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    CALC[ch].enable = 1;
    if (thr_detect > 100) thr_detect = 100;
    if (thr_detect >= 0)
    {
        CALC[ch].thr_detect_RF = Round32(thr_detect * USC_AMP_MAX_RF / 50.);
        CALC[ch].thr_detect_VID = Round32(thr_detect * USC_AMP_MAX_VID/ 50.);
    }
    else
    {
        CALC[ch].thr_detect_RF = Round32(thr_detect * USC_AMP_MIN_RF / 100.);
        CALC[ch].thr_detect_VID = 0;
    }
    if (thr_calc > 100) thr_calc = 100;
    CALC[ch].thr_calc = thr_calc;
}

/* ----------------------------------------------------------------------
   USC_SetMeasureEnable
   ====================
Descripcion:
   ---------------------------------------------------------------------- */
void USC_SetMeasureEnable (WORD data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    if (data > 0) CALC[ch].enable = 1;
    else CALC[ch].enable = 0;
}

/* ----------------------------------------------------------------------
   USC_SetEncoderXSign
   ===================
Descripcion:
   Cambia el signo del encoder X.
   ---------------------------------------------------------------------- */
int USC_SetEncoderXSign (void)
{
#ifdef _MOD_DISP_ENC
    if (USC_GetInfoEncoderTrigger())
    {
        if (COM._SignENCX != 1 && COM._SignENCX != -1) COM._SignENCX = -1;
        else COM._SignENCX *= -1;
        return EUSC_NONE;
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_SetEncoderYSign
   ===================
Descripcion:
   Cambia el signo del encoder Y.
   ---------------------------------------------------------------------- */
int USC_SetEncoderYSign (void)
{
#ifdef _MOD_DISP_ENC
    #ifdef _MOD_ENCODER_Y
    if (USC_GetInfoEncoderY() && USC_GetInfoEncoderTrigger())
    {
        if (COM._SignENCY != 1 && COM._SignENCY != -1) COM._SignENCY = -1;
        else COM._SignENCY *= -1;
        return EUSC_NONE;
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
    #else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
    #endif
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_SetMotorDCEnable
   ====================
Descripcion:
   Habilita / deshabilita el motor DC.

Parametros:
   data: 0 -> Deshabilita el motor DC.
         1 -> Habilita el motor DC.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorDCEnable (WORD data) {return RLOG(HW_SetWAX0_MENDC(data));}
/* ----------------------------------------------------------------------
   USC_SetMotorPAPEnable
   =====================
Descripcion:
   Habilita / deshabilita el motor Paso-A-Paso.

Parametros:
   data: 0 -> Deshabilita el motor Paso-A-Paso.
         1 -> Habilita el motor Paso-A-Paso.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorPAPEnable (WORD data) {return RLOG(HW_SetWAX0_MENPAP(data));}
/* ----------------------------------------------------------------------
   USC_SetMotorPAPDir
   ==================
Descripcion:
   Configura el sentido de giro del motor Paso-A-Paso.

Parametros:
   data: 0 -> Sentido de giro A.
         1 -> Sentido de giro B.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorPAPDir (WORD data) {return RLOG(HW_SetWAX0_MDIRPAP(data));}
/* ----------------------------------------------------------------------
   USC_SetMotorDCDir
   =================
Descripcion:
   Configura el sentido de giro del motor DC.

Parametros:
   data: 0 -> Sentido de giro A.
         1 -> Sentido de giro B.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorDCDir (WORD data) {return RLOG(HW_SetWAX0_MDIRDC(data));}
/* ----------------------------------------------------------------------
   USC_SetBASANSEL
   ===============
Descripcion:
   Establece el valor para la salida digital SEL.

Parametros:
   data: Valor de la salida. [0 .. 1]

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetBASANSEL (WORD data) {return RLOG(HW_SetWAX0_SEL(data));}
/* ----------------------------------------------------------------------
   USC_SetBASANDAT0
   ================
Descripcion:
   Establece el valor para la salida digital DAT0.

Parametros:
   data: Valor de la salida. [0 .. 1]

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetBASANDAT0 (WORD data) {return RLOG(HW_SetWAX0_DAT0(data));}
/* ----------------------------------------------------------------------
   USC_SetBASANDAT1
   ================
Descripcion:
   Establece el valor para la salida digital DAT1.

Parametros:
   data: Valor de la salida. [0 .. 1]

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetBASANDAT1 (WORD data) {return RLOG(HW_SetWAX0_DAT1(data));}
/* ----------------------------------------------------------------------
   USC_SetMotorDCSpeed
   ===================
Descripcion:
   Configura la velocidad del motor DC.

Parametros:
   data: Velocidad en tanto por ciento 0 (0%) .. 255 (100%)

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorDCSpeed (WORD data) {return RLOG(HW_SetWMOT_MVELDC(data));}
/* ----------------------------------------------------------------------
   USC_SetMotorNPAP
   ================
Descripcion:
   Configura el numero de pasos del motor Paso-A-Paso.

Parametros:
   data: Numero de pasos. [0 .. 255].

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetMotorNPAP (WORD data) {return RLOG(HW_SetWMOT_NPAP(data));}
/* ----------------------------------------------------------------------
   USC_SetPreAmpPWR
   ================
Descripcion:
   Activa / Desactiva la alimentación del pre-amplificador externo
   compatiple con Ultrascope.

Parametros:
   data: 0 -> Desactiva la alimentacion.
         1 -> Activa la alimentacion.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPreAmpPWR (WORD data) {return RLOG(HW_SetWAX0_HPWA(data));}
/* ----------------------------------------------------------------------
   USC_SetAscanNum
   ===============
Descripcion:
   Configura el modo de adquisicón de un numero de Ascan limitado,
   cuando se realiza un barrido.

Parametros:
   data: Numero de Ascan. [0 .. 65535], al llegar a este numero de trazas
         la adquisicion se detiene.
         0 -> Desactiva el modo de adquisicion limitada, y no se tiene en
         cuenta el numero de Ascan adquiridas.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAscanNum (WORD data)
{
int result;

    if (data == 0) HW_SetWINT1_NTRZ(0);
    if ((result = HW_SetWNTR(data)) < 0) return RLOG(result);
    return RLOG(HW_SetWINT1_NTRZ((data>0)));
}
/* ----------------------------------------------------------------------
   USC_SetAcqMode
   ==============
Descripcion:
   Configura el modo de adquisición.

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
int USC_SetAcqMode (WORD data, int ch)
{
int result;

#ifdef _MOD_VIDEO
    if (data == 1 || USC_GetInfoVIDEO())
    {
        if ((result = USC_LoadAcqMode(data,ch)) < 0) return RLOG(result);
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_SetOffset
   =============
Descripcion:
   Configura la correccion de offset del Ascan, valores
   independientes para muestras pares e impares en los conversores A/D.

Parametros:
   par:   Correccion de offset sobre muestras pares. Rango -128 a 127
   impar: Correccion de offset sobre muestras impares. Rango -128 a 127
   ch:    Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetOffset (short par, short impar, int ch)
{
int result;

    if ((result = USC_LoadOffset(par,impar,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetAttenuatorEnable
   =======================
Descripcion:
   Configura el valor para la habilitacion del atenuación.

Parametros:
   data: 0 -> Atenuador desactivado,
         1 -> Atenuador -20 dB.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAttenuatorEnable (WORD data, int ch)
{
int result;

    if ((result = USC_LoadAttenuatorEnable(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetReceive
   ==============
Descripcion:
   Configura el modo de recepcion en transmisión o en pulso-eco.

Parametros:
   data: 0 -> Modo pulso-eco.
         1 -> Modo transmisión.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetReceive (WORD data, int ch)
{
int result;

    if ((result = USC_LoadReceive(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetAscanEnable
   ==================
Descripcion:
   Configura el valor para habilitar / deshabilitar la trasferencia del
   Ascan a memoria principal.

Parametros:
   data: 0 -> La señal Ascan no se almacena, por lo tanto no se puede leer.
         1 -> La señal Ascan se almacena para poder leerla.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAscanEnable (WORD data)
{
int result;

    if ((result = USC_LoadAscanEnable(data)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetTrigLevelEnable
   ======================
Descripcion:
   Configura el valor programado para habilitar / deshabilitar el disparo
   por nivel.

Parametros:
   data: 0 -> Deshabilita el disparo por nivel.
         1 -> Habilita el disparo por nivel.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetTrigLevelEnable (WORD data)
{
int result;

#ifdef _MOD_TRG_LEVEL
    if (USC_GetInfoTriggerLevel())
    {
        HW_LoadWINT0_HPROT(0);
        if ((result = USC_LoadTrigLevelEnable(data)) < 0) return RLOG(result);
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#endif
}
/* ----------------------------------------------------------------------
   USC_SetTrigLevel
   ================
Descripcion:
   Configura el valor de nivel para el disparo por nivel

Parametros:
   data: Valor del umbral de disparo. Rango de 0 (0%) a 255 (100%). El hardware
         multiplica por 2 este valor para cubrir el rango [0, 510] y
	     considera unicamente el valor absoluto de la señal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetTrigLevel (WORD data)
{
int result;

#ifdef _MOD_TRG_LEVEL
    if (USC_GetInfoTriggerLevel())
    {
        if ((result = USC_LoadTrigLevel(data)) < 0) return RLOG(result);
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#endif
}
/* ----------------------------------------------------------------------
   USC_SetChannel
   ==============
Descripcion:
   Selecciona el canal activo en emision y recepcion (transmision o pulso-eco)

Parametros:
   ch: canal activo en emision y recepción.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetChannel (WORD ch) {return HW_SetWRCO_SCH(ch);}
/* ----------------------------------------------------------------------
   USC_SetPRF
   ==========
Descripcion:
   Configura la frecuencia de repeticion de pulsos PRF,
   esta frecuencia determina el tiempo minimo entre disparos.

Parametros:
   data (Hz): Frecuencia PRF. [20 Hz .. 20000 Hz]

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPRF (WORD data)
{
int result = USC_LoadPRF(data);

    if (result < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetGain
   ===========
Descripcion:
   Configura el valor de la ganancia.

Parametros:
   data (dB): Ganancia. [0 dB .. 80 dB]
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetGain (float data, int ch)
{
int result;

    if ((result = USC_LoadGain(data, ch)) < 0) return RLOG(result);
//    USC_SetAdjustOffset(&par, &impar, ch);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetAcqTime
   ==============
Descripcion:
   Configura el tiempo de adquisicion del AScan.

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
int USC_SetAcqTime (float data, int ch)
{
int result;

    if ((result = USC_LoadAcqTime(data, ch)) < 0) return RLOG(result);
    if ((result = USC_Load_ConfigGates()) < 0) return RLOG(result);
    if ((result = USC_PRG()) < 0) return RLOG(result);
    if ((result = USC_SetAdjustOffset(NULL, NULL)) < 0) {RLOG(result);}
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_SetReductionFactor
   ======================
Descripcion:
   Configura el factor de compresion.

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
int USC_SetReductionFactor (WORD data, int ch)
{
int result;

#ifdef _MOD_FACTOR_COMP
    if (data < 2 || USC_GetInfoCompressionFactor())
    {
        if ((result = USC_LoadReductionFactor(data,ch)) < 0) return RLOG(result);
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_SetSamplingFreq
   ===================
Descripcion:
   Configura la frecuencia de muestreo.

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
int USC_SetSamplingFreq (WORD data, int ch)
{
int result;

    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
#ifdef _MOD_FRECM_VAR
    if (USC_GetInfoSamplingFrequency())
    {
        if ((result = USC_LoadSamplingFreq(data, ch)) < 0) return RLOG(result);
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_SetDelay
   ============
Descripcion:
   Configura el retardo entre la emision del pulser y el inicio de la
   adquisicion.

Parametros:
   data (µs): Tiempo de retardo. [0 µs .. 1600 µs].
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetDelay (float data, int ch)
{
int result;

    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if ((result = USC_LoadDelay(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetTrigSource
   =================
Descripcion:
   Configura el valor de la fuente de disparo.

Parametros:
   data: 0 -> Disparo por Software.
         1 -> Fuente de disparo Externa.
         2 -> Disparo por Encoder.
         3 -> Disparo por PRF.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetTrigSource (WORD data)
{
int i, result;

    HW_STOP();
    USC_ClearMem();
    if ((result = USC_LoadTrigSource(data)) < 0) return RLOG(result);
// _____________________________________________________________________________
// CORRIGE UN PROBLEMA EN EL ULTRASCOPE: SI EL FILTRO EMI ESTA ACTIVO EL
// DISPARO POR ENCODER LO NO LO REALIZA EN EL NUMERO DE PASOS PROGRAMADO

   if (data == 2)
   {
      if (USC._FiltroEMI && USC._FiltroEMIHW)
      {
         for (i=0; i<HW_NUM_CHANNEL; i++)
            ChREG[i].WRCO.BIT.EMI = 0;
         ChangeWRCO = 1;
      }
   }
   else
   {
      if (USC._FiltroEMI && USC._FiltroEMIHW)
      {
         for (i=0; i<HW_NUM_CHANNEL; i++)
            ChREG[i].WRCO.BIT.EMI = 1;
         ChangeWRCO = 1;
      }
   }
// _____________________________________________________________________________
    if ((result = USC_PRG()) < 0) return RLOG(result);
    HW_ClearMem();
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_SetPulseWidth
   =================
Descripcion:
   Configura el valor del ancho del pulso de disparo.

Parametros:
   data (ns): Ancho de pulso de disparo. [40 ns .. 20000 ns].
   ch:        Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPulseWidth (float data, int ch)
{
int result;
//char str[50];

//    sprintf(str,"USC_SetPulseWidth(%f,%d)",data,ch);
//    ELOG(str,-1);

    if ((result = USC_LoadPulseWidth(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetPulseAmplitude
   =====================
Descripcion:
   Establece la tension del pulso de excitacion.

Parametros:
   data: Código de tension del pulso de excitacion.
            0  -> 20 V
            1  -> 30 V
            2  -> 50 V
            3  -> 75 V
            4  -> 100 V
            5  -> 125 V
            6  -> 150 V
            7  -> 200 V
            8  -> 250 V
            9  -> 300 V
            10 -> 350 V
            11 -> 400 V

   save: Indica si guarda la tension en memoria no volatil
            0 -> No guarda la tension en memoria
            1 -> Guarda la tension en memoria

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPulseAmplitude (WORD data, WORD save)
{
int apul;

    if (data < USC_APUL_NMAX)
    {
        switch(data)
        {
        case 0: apul = USC_APUL_20V; break;
        case 1: apul = USC_APUL_30V; break;
        case 2: apul = USC_APUL_50V; break;
        case 3: apul = USC_APUL_75V; break;
        case 4: apul = USC_APUL_100V; break;
        case 5: apul = USC_APUL_125V; break;
        case 6: apul = USC_APUL_150V; break;
        case 7: apul = USC_APUL_200V; break;
        case 8: apul = USC_APUL_250V; break;
        case 9: apul = USC_APUL_300V; break;
        case 10: apul = USC_APUL_350V; break;
        case 11: apul = USC_APUL_400V; break;
        default:
            return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
            break;
        }
//        if (COM._AmpP != apul)
        {
           COM._AmpP = apul;
           return RLOG(HW_SetVoltageAT(COM._AmpP, save));
        }
    }
    else return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
}
/* ----------------------------------------------------------------------
   USC_SetPulserEnable
   ===================
Descripcion:
   Configura el valor para habilitar / deshabilitar el disparo
   de los pulsers.

Parametros:
   data: 0 -> Deshabilita el disparo de los pulsers.
         1 -> Habilita el disparo de los pulsers.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPulserEnable (WORD data)
{
int result;

    if ((result = USC_LoadPulserEnable(data)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetPulsesNum
   ================
Descripcion:
   Configura el numero de pulsos del pulser.

Parametros:
   data: Numero de pulsos. [1 .. 16].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetPulsesNum (WORD data, int ch)
{
int result;

    if ((result = USC_LoadPulsesNum(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetTransducerFreq
   ======================
Descripcion:
   Configura la frecuancia del transductor.

Parametros:
   data (KHz): Frecuencia del transductor. [300 KHz y 30000 KHz].
   ch:         Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el filtro de video (Escala y numero de filtro).
   ---------------------------------------------------------------------- */
int USC_SetTransducerFreq (WORD data, int ch)
{
int result;

    if ((result = USC_LoadTransducerFreq(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetEMIFilterEnable
   ======================
Descripcion:
   Configura el valor programado para habilitar / deshabilitar
   el filtro EMI.

Parametros:
   data: 0 -> deshabilita el filtro EMI.
         1 -> habilita el filtro EMI.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEMIFilterEnable (WORD data, int ch)
{
int result;

    if ((result = USC_LoadEMIFilterEnable(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetEMIFilterNum
   ===================
Descripcion:
   Configura el número de Ascan sobre las se realiza el filtro
   EMI por software.

Parametros:
   data: Numero de AScan a las que se la aplica el filtro EMI software. [2..10].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEMIFilterNum (WORD data, int ch)
{
int result;

    if ((result = USC_LoadEMIFilterNum(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetRFFilterEnable
   =====================
Descripcion:
   Habilita / deshabilita el filtro digital RF.

Parametros:
   data: 0 -> deshabilita el filtro RF.
         1 -> habilita el filtro RF.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetRFFilterEnable(WORD data, int ch)
{
int result;

    if ((result = USC_LoadRFFilterEnable(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetRFLowFreq
   ================
Descripcion:
   Configura la frecuencia de corte inferior del filtro digital RF.

Parametros:
   data (KHz): Frecuencia de corte inferior del filtro. [0 KHz .. 40000 KHz].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetRFLowFreq(WORD data, int ch)
{
int result;

    if ((result = USC_LoadRFLowFreq(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
    USC_SetRFHighFreq
    =================
Descripcion:
   Configura la frecuencia de corte superior del filtro digital RF.

Parametros:
   data (KHz): Frecuencia de corte superior del filtro. [0 KHz .. 40000 KHz].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetRFHighFreq(WORD data, int ch)
{
int result;

    if ((result = USC_LoadRFHighFreq(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetAverageEnable
   ====================
Descripcion:
   Habilita / desabilita el promediador software.

Parametros:
   data: 0 -> deshabilita el promediador software.
         1 -> habilita el promediador software.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAverageEnable (WORD data, int ch)
{
int result;

    if ((result = USC_LoadAverageEnable(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetAverageNum
   =================
Descripcion:
   Configura el numero de promediados software.

Parametros:
   data: Número de promediados. [2..20].
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetAverageNum(WORD data, int ch)
{
int result;

    if ((result = USC_LoadAverageNum(data,ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetReject
   =============
Descripcion:
   Configura el nivel de 'reject', a partir del cual se considera la señal
   del AScan. La señal por debajo de este nivel se considera nula.

Parametros:
   data: nivel de 'reject', entre 0 % y 100 %.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetReject (int data, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > USC_MAX_REJECT || data < USC_MIN_REJECT) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._Reject = data;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_SetGateEnable
   =================
Descripcion:
   Habilita / deshabilita una puerta.

Parametros:
   g:     puerta [0..2]
   data:  0 --> deshabilita la puerta.
          1 --> habilita la puerta.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetGateEnable (WORD data, int g, int ch)
{
    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (g<0 || g>=USC_NUM_GATES) g = 0;
    if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    Ch[ch]._Gate[g].Enable = data;
    return RLOG(USC_SetConfigGates());
}
/* ----------------------------------------------------------------------
   USC_SetLinkedGate
   =================
Descripcion:
   Habilita / deshabilita las puertas enlazadas.
   Cuando las puertas estan enlazadas el valor inicial de la puerta 2
   comenzará a contar a partir del pico detectado en la puerta 1.
   Tiempo inicial Puerta 2 (Real) = Tiempo Pico Puerta 1 + Tiempo inicial Puerta 2 (Configurado)

Parametros:
   data: 0 --> deshabilita las puertas enlazadas.
         1 --> habilita las puertas enlazadas.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetLinkedGate (WORD data, int ch)
{
int result;

    if (ch < 0) ch = HW_GetChannel();
    else if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);
    if (data > 1) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EUSC_RANGO);
    if (USC_GetInfoGateLinked())
    {
        if ((result = HW_SetWCOW_LIGA(data,ch)) < 0) return RLOG(result);
        return RLOG(USC_SetConfigGates(ch));
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
}
/* ----------------------------------------------------------------------
   USC_SetStartGate
   =================
Descripcion:
   Configura en el ultrascope el tiempo inicial en µs de una puerta.

Parametros:
   ini (µs): Tiempo inicial de la puerta, valor comprendido entre 0 y el tiempo
             de adquisición.
   g:        Puerta. [0..2]
   ch:       Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetStartGate(float data, int g, int ch)
{
int result;

    if ((result = USC_LoadStartGate(data,g,ch)) < 0) return RLOG(result);
    return RLOG(USC_SetConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_SetEndGate
   ==============
Descripcion:
   Configura en el ultrascope el tiempo final en µs de una puerta.

Parametros:
   fin (µs): Tiempo final de la puerta, valor comprendido entre 0 y el tiempo
             de adquisición.
   g:        Puerta [0..2]
   ch:       Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEndGate(float data, int g, int ch)
{
int result;

    if ((result = USC_LoadEndGate(data,g,ch)) < 0) return RLOG(result);
    return RLOG(USC_SetConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_SetThrGate
   ==============
Descripcion:
   Configura en el ultrascope el umbral de una puerta.

Parametros:
   umbral: Umbral de la puerta, valor comprendido entre 0 y 100 % de pantalla.
   g:      Puerta [0..2]
   ch:     Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetThrGate (int data, int g, int ch)
{
int result;

    if ((result = USC_LoadThrGate(data,g,ch)) < 0) return RLOG(result);
    return RLOG(USC_SetConfigGates(ch));
}
/* ----------------------------------------------------------------------
   USC_SetTypeGate
   ===============
Descripcion:
   Configura en el ultrascope el tipo de una puerta.

Parametros:
   data: 0 -> En la puerta g se captura el MINIMO de la señal en la puerta.
         1 -> En la puerta g se captura el MAXIMO de la señal en la puerta.
   g:    Puerta [0..2]
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetTypeGate (WORD data, int g, int ch)
{
int result;

    if ((result = USC_LoadTypeGate(data,g,ch)) < 0) return RLOG(result);
    return RLOG(USC_SetConfigGates(ch));
}
/* ----------------------------------------------------------------------
    USC_SetConfigGates
    ==================
Descripcion:
    Configura en el Ultrascope, las puertas según los valores almacenados
    previamente con las funciones:
        USC_LoadStartGate();
        USC_LoadEndGate();
        USC_LoadThrGate();
        USC_LoadTypeGate();

Parametros:
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetConfigGates (int ch)
{
int result;;
int g;

    if (ch < 0) ch = HW_GetChannel();
    if (ch >= USC_NUM_CHANNEL) return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EUSC_CANAL);

    if ((result = USC_Load_ConfigGates(ch)) < 0) return RLOG(result);
    if ((result = HW_PRG()) < 0) return RLOG(result);

    for (g=0; g<USC_NUM_GATES; g++)
        USC._Gate[g] = Ch[ch]._Gate[g];

    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_SetEncoderConfig
   ====================
Descripcion:
   Establece el numero incremental de pasos de encoder para que se produzca
   el disparo.

Parametros:
   data: Numero de pasos, rango 0 a 8191 (13 bits).

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEncoderConfig (WORD data)
{
#ifdef _MOD_DISP_ENC
    if (USC_GetInfoEncoderTrigger()) {return RLOG(HW_SetWINT1_IE(data));}
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}

/* ----------------------------------------------------------------------
   USC_SetEncoderConfig
   ====================
Descripcion:
   Establece el encoder con el que se realiza el disparo.

Parametros:
   data:  Encoder de disparo, es el encoder con el que se inicia la adquisición.
         0 --> Encoder X
         1 --> Encoder Y

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEncoderTrigger (WORD data)
{
#ifdef _MOD_DISP_ENC
    if (USC_GetInfoEncoderTrigger())
    {
        if (data == 1)
        {
    #ifdef _MOD_ENCODER_Y
            if (USC_GetInfoEncoderY()) {return RLOG(HW_SetWAX0_ENCXY(0));} // Encoder Y
            else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
    #else
            return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
    #endif
        }
        else return RLOG(HW_SetWAX0_ENCXY(1)); // Encoder X
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}

/* ----------------------------------------------------------------------
   USC_SetMulticanal
   =================
Descripcion:
    Configura el Ultrascope para que se dispare por un solo canal o por
    los 8 canales multiplexados.

Parametros:
    data:   0 --> Disparo y adquisicion Monocanal.
            1 --> Disparo y Adquisicion por los 8 canales multiplexados.
   ---------------------------------------------------------------------- */
/*void USC_SetMulticanal(int data)
{
int i;
int numchannel = USC_NUM_CHANNEL;

    if (numchannel == 8)
    {
        if (data < 0) data = 0;
        if (data > 0) data = 1;
        COM._Multicanal = data;
        if (COM._Multicanal) {HW_SetWRCO_SCH(0); HW_SetWRCO_RONDA(1);}
        else {HW_SetWRCO_RONDA(0); USC_SetChannel(HW_GetChannel());}
//        if (_AUTOFactorCompresion)
        {
            for (i=0; i<USC_NUM_CHANNEL; i++)
                USC_SetAUTOReductionFactor(i);
        }
    }
    else COM._Multicanal = 0;
} */

/* ----------------------------------------------------------------------
   USC_SetTrigLevelTimeout
   =======================
Descripcion:
   Configura el tiempo maximo de espera por el nivel de disparo.

Parametros:
   data (µs): Tiempo maximo de espera por el nivel de disparo.
              Puede tomar los valores. [0 µs.. 6.553 µs].

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetTrigLevelTimeout (float data)
{
int result;

#ifdef _MOD_TRG_LEVEL
    if (USC_GetInfoTriggerLevel())
    {
        if (data < 0) HW_LoadWINT0_HPROT(0);
        else
        {
            HW_LoadWINT0_HPROT(1);
            if ((result = USC_LoadTrigLevelTimeout(data)) < 0) return RLOG(result);
        }
        return RLOG(USC_PRG());
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED)
#endif
}
/* ----------------------------------------------------------------------
   USC_SetSamplesNumMAX
   ====================
Descripcion:
   Establece el numero de muestras maximos a adquirir en cada Ascan,
   independientemente del tiempo de adquisicion.
   Automáticamente se configura el factor de compresion necesario
   para que esto ocurra.

Parametros:
   data: Numero maximo de muestras a adquirir.
         si data = 0, no se establece ningun maximo y por lo tanto
         no se realiza compresion del Ascan, el factor de compresion sera
         el necesario para que el numero de muestras no supere los 65 KB.
   ---------------------------------------------------------------------- */
int USC_SetSamplesNumMAX (WORD data) {COM._NumDatosAScan = data; return RLOG(USC_SetAUTOReductionFactor());}
/* ----------------------------------------------------------------------
   USC_SetAUTOReductionFactor
   ==========================
Descripcion:
   Configura el valor optimo calculado automaticamente para el factor
   de compresion.
   En el caso de limitar el numero de muestras con la funcion
   USC_SetSamplesNumMAX(), se calcula el factor de compresion necesario para
   obtener ese numero de muestras. Si no se ha limitado el numero de muestras,
   entonces se calcula el factor de compresion para que el numero de muestras
   no exceda de 64 KB.

Parametros:
   ch: Canal.

Devuelve: (Ver codigos de error en 'return.h')

Dependencias:
   - Modifica el número de muestras.
   ---------------------------------------------------------------------- */
int USC_SetAUTOReductionFactor (int ch)
{
int result = USC_LoadAUTOReductionFactor(ch);

    if (result < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetGainRFEnable
   ===================
Descripcion:
   Habilita / deshabilita la ganancia adicional del filtro digital RF.

Parametros:
   data: 0 -> Deshabilita la ganancia adicional del filtro digital RF.
         1 -> Habilita la ganancia adicional del filtro digital RF.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetGainRFEnable (WORD data, int ch)
{
int result;

    if ((result = USC_LoadGainRFEnable(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_SetCAT
   ==========
Descripcion:
   Programa el numero de puntos y el intervalo temporal entre los mismos,
   para la curva CAT.

Parametros:
   cat:  Puntero a un array que contiene los puntos de la curva CAT.
         El número máximo de puntos es 512 de 8 bit.
   ncat: Numero de puntos de la curva. Puede tomar los valores 1 a 512.
   icat: Intervalo temporal entre puntos CAT (1..16), corresponden a 100..1600 ns
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetCAT (BYTE *cat, WORD ncat, WORD icat, int ch)
{
int result;

    if ((result = HW_SetWNCAT_NCAT(WORD(ncat-1), ch)) < 0) return RLOG(result);
    if ((result = HW_SetWNCAT_ICAT(WORD(icat-1), ch)) < 0) return RLOG(result);
    return RLOG(HW_SetWCAT(cat, ncat, ch));
}
/* ----------------------------------------------------------------------
   USC_SetCATEnable
   ============Ç===
Descripcion:
   Habilita / Deshabilita la curva CAT.

Parametros:
   data:   0 --> deshabilita la curva CAT.
           1 --> habilita la curva CAT.
   ch:   Canal.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetCATEnable (WORD data, int ch)
{
int result;

    if ((result = HW_SetWNCAT_ENCAT(data, ch)) < 0) return RLOG(result);
    return RLOG(USC_PRG());
}
/* ----------------------------------------------------------------------
   USC_PRG
   =======
Descripcion:
   Configura en el Ultrascope los parametros cargados en la memoria del PC
   mediante las funiones del tipo 'LOAD'.
   Solo se cargan los parametros que han sido modificados.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_PRG (void)
{
int ch = HW_GetChannel();
int result;

    if ((result = HW_PRG()) < 0) return RLOG(result);
    USC = Ch[ch];
    COM.USC_AmpP = COM._AmpP;
    COM.USC_GainRFdB = COM._GainRFdB;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_PRGAll
   ==========
Descripcion:
   Configura en el Ultrascope los parametros cargados en la memoria del PC
   mediante las funiones del tipo 'LOAD'.
   Se configuran todos los parametros.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_PRGAll (void)
{
int ch = HW_GetChannel();
int result;

    if ((result = HW_PRGAll()) < 0) return RLOG(result);
    USC = Ch[ch];
    COM.USC_AmpP = COM._AmpP;
    COM.USC_GainRFdB = COM._GainRFdB;
    return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_Run
   =======
Descripcion:
   Inicia el ciclo de adquisicion y procesamiento y espera a que este
   ciclo finalice o sale por timeout.

Devuelve:
    La palabra de estado (ver formato de la palabra de estado rgRDPE
    en 'uscreg.h').
   ---------------------------------------------------------------------- */
int USC_Run (void)
{
int i, result;
bool fin;
struct timeb start, t;
unsigned int timeout = 3000;
unsigned int m;

   if (HW_GetWRCO_NIVEL())
   {
      HW_SetWRCO_RUN(1);
      if ((result = USC_ErrorCheck_WR()) < 0) return RLOG(result);
   }
   else
   {
      fin = false;
      ftime(&start);
      while (!fin)
      {
         ftime(&t);
         m = (t.time - start.time) * 1000 + t.millitm;
         if (m > timeout) fin = true;
         HW_WaitEOP();
         if (HW_WaitHTRG())
         {
            HW_SetWINT0_HAPAG(INI_FuenteOff);
            HW_WaitEOP();
            HW_SetWRCO_RUN(1);
            HW_WaitEOP();
            fin = true;
         }
      }
      if (!fin) return ELOG(charEUSC_SW_HTRG,EUSC_SW_HTRG);
   }
   return EUSC_NONE;
}
/* ----------------------------------------------------------------------
   USC_SetEncoderZero
   ==================
Descripcion:
   Inicializa el valor del contador del encoder a 0.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_SetEncoderZero (void)
{
int result, ntrz;
#ifdef _MOD_DISP_ENC
    if (USC_GetInfoEncoderTrigger())
    {
        ntrz = HW_GetWINT1_NTRZ();
        if (!ntrz) {if ((result = HW_SetWINT1_NTRZ(1)) < 0) return RLOG(result);}
        if ((result = HW_SetWINT1_ZPOS()) < 0) return RLOG(result);
        if ((result = HW_SetWINT1_NTRZ(ntrz)) < 0) return RLOG(result);
        USC_AscanCounterIni();
        return EUSC_NONE;
    }
    else return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#else
    return ELOG(charEUSC_DISABLED,EUSC_DISABLED);
#endif
}
/* ----------------------------------------------------------------------
   USC_ReloadAscanNum
   ==================
Descripcion:
   Re-carga el numero de Ascan a adquirir cuando se realiza un barrido con
   el numero de Ascan limitadas.
   Esta operacion es necesaria para poder reanudar la adquisicion cuando se
   detecta, mediante la palabra de estado, que se ha adquirido el numero de
   Ascan programado con la funcion 'USC_SetAscanNum'. Por ejemplo cuando estamos
   realizando un barrido Cscan y se llega al final de una linea.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_ReloadAscanNum (void) {return RLOG(HW_ReloadWNTR());}

void USC_SetUSBId (int data) {ID_USB = data;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void USC_SetLowFrequencySystem (void)
{
   gb_usc_low_frequency_system = 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void USC_SetStandardFrequencySystem (void)
{
   gb_usc_low_frequency_system = 0;
}
// -----------------------------------------------------------------------------
/**
KHz
*/
// -----------------------------------------------------------------------------
int USC_SetRFFilterLimitLow (int data)
{
//#ifdef _USC_AIR
   if (USC_InfoLowFrequencySystem() == 1) // Low Frequency System
   {
      gb_usc_rf_filter_limit_low = 0;
      if (data != 0) return ELOG(charEUSC_DISABLED, EUSC_DISABLED);
      return EUSC_NONE;
   }
   else
   {
//#else
      gb_usc_rf_filter_limit_low = data;
      return EUSC_NONE;
   }
//#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_SetConfig_ (void)
{
int i, j, result;
unsigned long n_samples;

   if (usc_gb_no_hw)
   {
      USCInfo = gb_usc_cfg.USCInfo;
      gb_usc_eeprom.n_data = gb_usc_cfg.eeprom.n_data;
      gb_usc_eeprom.data.assign(gb_usc_cfg.eeprom.data.begin(),gb_usc_cfg.eeprom.data.end());
   }

   if (gb_usc_cfg.USC._TAdq <= 0 || gb_usc_cfg.USC._USCNMu <= 0)
   {
      gb_usc_cfg.USC._TAdq = INI_AcqTime;
      gb_usc_cfg.USC._USCNMu = USC_AcqTimeToSamplesNum(USC._TAdq,0);
   }
   USC = gb_usc_cfg.USC;

   if (!USC._FiltroEMI)
   {
      USC._FiltroEMIHW = 0;
      USC._FiltroEMISW = 0;
   }
   if (USC._NFiltroEMI > USC_MAX_NEMI) USC._NFiltroEMI = USC_MAX_NEMI;
   if (USC._NFiltroEMI < USC_MIN_NEMI) USC._NFiltroEMI = USC_MIN_NEMI;

   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
      Ch[i] = gb_usc_cfg.USC;
      if (!Ch[i]._FiltroEMI)
      {
         Ch[i]._FiltroEMIHW = 0;
         Ch[i]._FiltroEMISW = 0;
      }

      if (Ch[i]._NFiltroEMI > USC_MAX_NEMI) Ch[i]._NFiltroEMI = USC_MAX_NEMI;
      if (Ch[i]._NFiltroEMI < USC_MIN_NEMI) Ch[i]._NFiltroEMI = USC_MIN_NEMI;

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
   COM._GainRFdB = gb_usc_cfg.COM._GainRFdB;
   COM.USC_GainRFdB = gb_usc_cfg.COM.USC_GainRFdB;
   COM._AmpP = gb_usc_cfg.COM._AmpP;
   COM.USC_AmpP = gb_usc_cfg.COM.USC_AmpP;
   COM._NumDatosAScan = gb_usc_cfg.COM._NumDatosAScan;
   COM._Multicanal = gb_usc_cfg.COM._Multicanal;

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

   USC_SetEncoderTrigger(0);
   HW_SetWRCO_SCH(0);

   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
      USC_CalculaFactorDiezmado(i);

//      if (Ch[i]._FiltroEMI)
//      {
         n_samples = Ch[i]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(i);
         if (n_samples < FIFO_SYS) {Ch[i]._FiltroEMIHW = 1; Ch[i]._FiltroEMISW = 0;}
         else {Ch[i]._FiltroEMIHW = 0; Ch[i]._FiltroEMISW = 1;}
//      }
//      else {Ch[i]._FiltroEMIHW = 0; Ch[i]._FiltroEMISW = 0;}
   }
//   if (USC._FiltroEMI)
//   {
      n_samples = Ch[0]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(0);
      if (n_samples < FIFO_SYS) {USC._FiltroEMIHW = 1; USC._FiltroEMISW = 0;}
      else {USC._FiltroEMIHW = 0; USC._FiltroEMISW = 1;}
//   }
//   else {USC._FiltroEMIHW = 0; USC._FiltroEMISW = 0;}

   return EUSC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_SetConfig (void)
{
int i, j, result;
unsigned long n_samples;

   if (usc_gb_no_hw)
   {
      USCInfo = gb_usc_cfg.USCInfo;
//      gb_usc_eeprom.ok = gb_usc_cfg.eeprom.ok;
      gb_usc_eeprom.n_data = gb_usc_cfg.eeprom.n_data;
      gb_usc_eeprom.data.assign(gb_usc_cfg.eeprom.data.begin(),gb_usc_cfg.eeprom.data.end());
   }

   if (gb_usc_cfg.USC._TAdq <= 0 || gb_usc_cfg.USC._USCNMu <= 0)
   {
      gb_usc_cfg.USC._TAdq = INI_AcqTime;
      gb_usc_cfg.USC._USCNMu = USC_AcqTimeToSamplesNum(USC._TAdq,0);
   }
   USC = gb_usc_cfg.USC;

   if (!USC._FiltroEMI)
   {
      USC._FiltroEMIHW = 0;
      USC._FiltroEMISW = 0;
   }
   if (USC._NFiltroEMI > USC_MAX_NEMI) USC._NFiltroEMI = USC_MAX_NEMI;
   if (USC._NFiltroEMI < USC_MIN_NEMI) USC._NFiltroEMI = USC_MIN_NEMI;

   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
      Ch[i] = gb_usc_cfg.USC;
      if (!Ch[i]._FiltroEMI)
      {
         Ch[i]._FiltroEMIHW = 0;
         Ch[i]._FiltroEMISW = 0;
      }

      if (Ch[i]._NFiltroEMI > USC_MAX_NEMI) Ch[i]._NFiltroEMI = USC_MAX_NEMI;
      if (Ch[i]._NFiltroEMI < USC_MIN_NEMI) Ch[i]._NFiltroEMI = USC_MIN_NEMI;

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
   COM._GainRFdB = gb_usc_cfg.COM._GainRFdB;
   COM.USC_GainRFdB = gb_usc_cfg.COM.USC_GainRFdB;
   COM._AmpP = gb_usc_cfg.COM._AmpP;
   COM.USC_AmpP = gb_usc_cfg.COM.USC_AmpP;
   COM._NumDatosAScan = gb_usc_cfg.COM._NumDatosAScan;
   COM._Multicanal = gb_usc_cfg.COM._Multicanal;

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

   HW_SetWRCO_SCH(0);

   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
     USC_CalculaFactorDiezmado(i);
     n_samples = Ch[i]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(i);
     if (n_samples < FIFO_SYS) {Ch[i]._FiltroEMIHW = 1; Ch[i]._FiltroEMISW = 0;}
     else {Ch[i]._FiltroEMIHW = 0; Ch[i]._FiltroEMISW = 1;}
   }
   n_samples = Ch[0]._TAdq * USC_RangeMaxSamplingFrequency() / (float)HW_GetWTS_D(0);
   if (n_samples < FIFO_SYS) {USC._FiltroEMIHW = 1; USC._FiltroEMISW = 0;}
   else {USC._FiltroEMIHW = 0; USC._FiltroEMISW = 1;}

   if ((result = HWUSC_SetConfig()) < 0) return RLOG(result);

   if ((result = USC_SetSamplesNumMAX (COM._NumDatosAScan)) < 0) return RLOG(result);
   for (i=0; i<USC_NUM_CHANNEL; i++)
   {
      if ((result = USC_LoadAcqMode (USC._acqMode, i)) < 0) return RLOG(result);
      if ((result = USC_LoadGain (USC._Ganancia, i)) < 0) return RLOG(result);
      if ((result = USC_LoadAcqTime (USC._TAdq, i)) < 0) return RLOG(result);
      if ((result = USC_LoadDelay (USC._Delay, i)) < 0) return RLOG(result);
      if ((result = USC_LoadEMIFilterEnable (USC._FiltroEMI, i)) < 0) return RLOG(result);
      if ((result = USC_LoadRFFilterEnable (USC._FiltroRF, i)) < 0) return RLOG(result);

      if ((result = USC_LoadRFLowFreq (USC._Frec_B, i)) < 0) return RLOG(result);
      if ((result = USC_LoadRFHighFreq (USC._Frec_A, i)) < 0) return RLOG(result);
      if ((result = USC_LoadTransducerFreq (USC._Frec_P, i)) < 0) return RLOG(result);

      if ((result = USC_LoadEMIFilterNum (USC._NFiltroEMI, i)) < 0) return RLOG(result);
      if ((result = USC_LoadGainRFEnable (USC._GainRF, i)) < 0) return RLOG(result);
      if ((result = USC_LoadAverageEnable (USC._Promedio, i)) < 0) return RLOG(result);
      if ((result = USC_LoadAverageNum (USC._NPromedio, i)) < 0) return RLOG(result);
      if ((result = USC_SetReject (USC._Reject, i)) < 0) return RLOG(result);

      for (j=0; j<USC_NUM_GATES; j++)
    	{
         if ((result = USC_SetGateEnable (USC._Gate[j].Enable, j, i)) < 0) return RLOG(result);
         if ((result = USC_LoadStartGate (USC._Gate[j].TIni, j, i)) < 0) return RLOG(result);
         if ((result = USC_LoadEndGate (USC._Gate[j].TFin, j, i)) < 0) return RLOG(result);
         if ((result = USC_LoadThrGate (USC._Gate[j].Umbral, j, i)) < 0) return RLOG(result);
         if ((result = USC_LoadTypeGate (USC._Gate[j].Tipo, j, i)) < 0) return RLOG(result);
      }
   }
   USC_PRGAll();
   return EUSC_NONE;
}





