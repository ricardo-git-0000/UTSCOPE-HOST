// -----------------------------------------------------------------------------
/**
 @file ut_set.cpp

 @brief Este archivo contiene la implementación de las funciones de de configuración del tipo UT_SetXXX()
 
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>
//#include <winsock2.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "ut_set.h"
#include "ut_reg.h"
#include "ut_load.h"
#include "ut_calc.h"
#include "ut_get.h"
#include "ut_config.h"
#include "ut_range.h"
#include "log.h"
#include "tad.h"
#include "utils.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "hwdsc.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscreg.h"
#endif
#include "hwdsc_reg_gb.h"
#include "cfg_hw.h"
#include "c_buffer_scan_hw_ut.h"
#include "hwdsc_comm.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_load.h"
#include "fileformat.h"
#include "ut_alog.h"
#include "eth_global.h"
#include "ut_error_code.h"
#include "buffer_data.h"
#include "mathlib.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//int gb_nmp_n_pulses = 1;
//uint32 gb_nmp_reg_thold = 0;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetADBits (int data)
{
	gb_ad_bits = data;
   gb_max_signed_signal = Round32((float)pow((float)2,(float)(gb_ad_bits - 1))) - 1;
   gb_min_signed_signal = Round32((float)pow((float)2,(float)(gb_ad_bits - 1))) * (-1);
   gb_max_unsigned_signal = Round32((float)pow((float)2,(float)gb_ad_bits)) - 1;
   gb_min_unsigned_signal = 0;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectedVirtualChannel (int id_vch)
{
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
	gb_selected_virtual_channel = id_vch;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Re-dimeniona los vectores y el tamaño de la memoria asignada a las distintos
 parámetros internos de la clase \c CFL_Aperture, para un barrido en el que los
 tamaños de las aperuras son diferentes.
 
 @param[in] encoder  Identificador del encoder cuyo contador se pondrá a cero.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderZero(int encoder)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (!UT_CfgEncoder(encoder)) return ELOG(charEUT_ENCODER, EUT_ENCODER);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_SetEncoderZero();
#endif
   }
   else 
   {
     if ((result = DSC_SetEncoderZero(encoder)) < 0)  return RLOG(result);
   }
   if (encoder == gb_encoder_trigger)
   {
      gb_no_hw_acq_encoder_value = 0;
      gb_no_hw_acq_encoder_index = 0;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAllEncoderZero(void)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_SetEncoderZero();
#endif
   }
   else
   {
     if ((result = DSC_SetAllEncoderZero()) < 0)  return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Cambia el signo de la cuenta de un encoder.
 
 @param[in] encoder  Identificador del encoder cuyo contador cambiará el signo.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderSign (int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0 || encoder >= gb_encoder_sign.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (!UT_CfgEncoder(encoder))
      return ELOG(charEUT_ENCODER, EUT_ENCODER);
	if (  gb_encoder_sign[encoder] != 1 &&
         gb_encoder_sign[encoder] != -1)
            gb_encoder_sign[encoder] = 1;
	else gb_encoder_sign[encoder] *= -1;
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el encoder con el que se realizará la adquisición.

 @param[in] encoder  Identificador del encoder con el que se dispara la adquisición.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderTrigger (int encoder)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (encoder < 0 || encoder >= UT_RangeEncodersNumber())
      return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (!UT_CfgEncoder(encoder))
      return ELOG(charEUT_ENCODER, EUT_ENCODER);
   if (!UT_CfgEncoderTrigger())
      return ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   gb_encoder_trigger = encoder;
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetEncoderTrigger(encoder)) < 0)
         return RLOG(result);
      if ((result = UT_SetEncoderScanResolution (  gb_encoder_scan_resolution[gb_encoder_trigger],
                                                   gb_encoder_trigger)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetEncoderTrigger(encoder)) < 0)
         return RLOG(result);
   }
   if (gb_trigger_source == TRG_SCAN_ENC && UT_RangeEncodersNumber() > 1 && gb_encoder_auxiliar == gb_encoder_trigger)
   {
      if (gb_encoder_trigger != 0) gb_encoder_auxiliar = 0;
      else gb_encoder_auxiliar = 1;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el encoder con el que se realizará la adquisición.

 @param[in] encoder  Identificador del encoder con el que se dispara la adquisición.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderValueAuxiliar (int encoder)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (UT_RangeEncodersNumber() <= 1) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= UT_RangeEncodersNumber())
      return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (!UT_CfgEncoder(encoder))
      return ELOG(charEUT_ENCODER, EUT_ENCODER);
   gb_encoder_auxiliar = encoder;
   gb_encoder_auxiliar_type = 0;
   if (gb_trigger_source == TRG_SCAN_ENC && UT_RangeEncodersNumber() > 1 && gb_encoder_auxiliar == gb_encoder_trigger)
   {
      if (gb_encoder_auxiliar != 0)
      {
         if ((result = UT_SetEncoderTrigger(0)) < 0)
            return RLOG(result);
      }
      else
      {
         if ((result = UT_SetEncoderTrigger(1)) < 0)
            return RLOG(result);
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderIndexAuxiliar (int id_encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (UT_RangeEncodersNumber() <= 1) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (id_encoder < 0 || id_encoder >= UT_RangeEncodersNumber()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (!UT_CfgEncoder(id_encoder)) return ELOG(charEUT_ENCODER, EUT_ENCODER);
   gb_encoder_index_auxiliar = id_encoder;
   gb_encoder_auxiliar_type = 1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza la adquisición por encoder.

 @param[in] data     (mm) Resolución con la que se realiza la adquisición, es decir
                     es la distancia que recorre el encoder entre dos adquisiciones consecutivas.
                     para que se configure corectamente la resolución del encoder, se debe haber
                     configurado previamente el número de pasos que realiza el encoder por milímitro.
                     Ver \c UT_SetEncoderCalibration().
                     El número de pasos entre dos adquisiciones consecutivas (scan_steps) se calcula
                     del sigueinte modo:

                     scan_steps = data / steps_mm

                     donde 'steps_mm' es el número de pasos por milimétro configurado con la
                     función \c UT_SetEncoderCalibration().

 @param[in] encoder  Identificador del encoder con el que se dispara la adquisición.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderScanResolution (float data, int encoder)
{
int result, trigger_steps;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (data <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);

   trigger_steps = Round32((float)gb_encoder_steps_mm[encoder] * data);
   if (trigger_steps <= 0) trigger_steps = 1;
   if ((result = UT_SetEncoderTriggerSteps(trigger_steps, encoder)) < 0)
      return RLOG(result);
   gb_encoder_scan_resolution[encoder] = data;
   gb_encoder_scan_resolution_steps[encoder] = trigger_steps;
   //UT_MemoryResize();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderIndexScanResolution (float data, int encoder)
{
int trigger_steps;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_index_auxiliar;
   if (encoder < 0 || encoder >= gb_encoder_index_steps_rev.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_index_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (data <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);

   trigger_steps = Round32((float)gb_encoder_index_steps_rev[encoder] * data);
   if (trigger_steps <= 0) trigger_steps = 1;
   gb_encoder_index_scan_resolution[encoder] = data;
   gb_encoder_index_scan_resolution_steps[encoder] = trigger_steps;
   //UT_MemoryResize();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderScanResolutionValue (float data, int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (data <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_encoder_scan_resolution[encoder] = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza la adquisición por encoder.

 @param[in] data     (mm) Longitud del barrido en el eje correspondiente a un encoder.

 @param[in] encoder  Identificador del encoder corespondiente.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderScanLength (float data, int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   gb_encoder_scan_length[encoder] = data;
   //UT_MemoryResize();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza la adquisición por encoder.

 @param[in] data     (mm) Longitud del barrido en el eje correspondiente a un encoder.

 @param[in] encoder  Identificador del encoder corespondiente.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderIndexScanLength (float data, int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_index_auxiliar;
   if (encoder < 0 || encoder >= gb_encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (encoder < 0 || encoder >= gb_encoder_index_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   gb_encoder_index_scan_length[encoder] = data;
   //UT_MemoryResize();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el número de pasos que realiza el encoder por cada milímetro que recorre.

 @param[in] data     Número de pasos que se cuentan en el encoder por cada milímetro que se desplaza.

 @param[in] encoder  Identificador del encoder con el que se dispara la adquisición.
                     Rango -> [0 .. (Nº de encoders del equipo - 1)]
                     Ver \c UT_InfoMaxEncodersNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetEncoderCalibration (int data, int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (data <= 0) return ELOG(charEUT_RANGE,EUT_RANGE);
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (!UT_CfgEncoder(encoder))
      return ELOG(charEUT_ENCODER, EUT_ENCODER);
   gb_encoder_steps_mm[encoder] = data;

   if (encoder < gb_encoder_scan_resolution_steps.size() && encoder < gb_encoder_scan_resolution.size())
       gb_encoder_scan_resolution_steps[encoder] = Round32(gb_encoder_scan_resolution[encoder] * gb_encoder_steps_mm[encoder]);

   return RLOG(UT_SetEncoderTriggerSteps(gb_encoder_scan_resolution_steps[encoder], encoder));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UT_SetScanAuxiliarEnabled (int data)
//{
//   gb_auxiliar_scan_enabled = data;
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderTriggerSteps (int data, int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0) encoder = gb_encoder_trigger;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if (encoder == gb_encoder_trigger) return RLOG(USC_SetEncoderConfig(data));
      return EUT_NONE;
#endif
   }
   else {return RLOG(DSC_SetEncoderTriggerSteps(data, encoder));}
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza el barrdio en el eje de disparo.

 @param[in] data     (mm) Resolución del barrido en el eje en el que se dispara la
                     adquisición, es decir, el correspondiente al encoder
                     de disparo configurado con la función UT_SetEncoderTrigger()

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetScanResolutionTrigger (float data)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if ((result = UT_SetEncoderScanResolution(data, gb_encoder_trigger)) < 0)
      return RLOG(result);
   gb_scan_trigger_resolution = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza el barrdio en el eje distinto al de disparo.

 @param[in] data     (mm) Resolución del barrido en el eje en el que se cambia la linea
                     de barrido de disparo, es decir, el correspondiente al encoder
                     de disparo configurado con la función UT_SetEncoderTrigger()

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetScanResolutionAuxiliar (float data)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if ((result = UT_SetEncoderScanResolution(data, gb_encoder_auxiliar)) < 0)
      return RLOG(result);
   if ((result = UT_SetEncoderIndexScanResolution(data, gb_encoder_index_auxiliar)) < 0)
      return RLOG(result);
   gb_scan_auxiliar_resolution = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la resolución con la que se realiza el barrdio en el eje distinto al de disparo.

 @param[in] data     (mm) Resolución del barrido en el eje en el que se cambia la linea
                     de barrido de disparo, es decir, el correspondiente al encoder
                     de disparo configurado con la función UT_SetEncoderTrigger()

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetScanResolutionAuxiliarValue (float data)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if ((result = UT_SetEncoderScanResolutionValue(data, gb_encoder_auxiliar)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la longitud de barrido en el eje de disparo.

 @param[in] data     (mm) Longitud del barrido en el eje en el que se dispara la
                     adquisición, es decir, el correspondiente al encoder
                     de disparo configurado con la función UT_SetEncoderTrigger()

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetScanLengthTrigger (float data)
{
int result;

   if ((result = UT_SetEncoderScanLength(data, gb_encoder_trigger)) < 0)
      return RLOG(result);
   gb_scan_trigger_length = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la longitud de barrido en el eje distinto al de disparo.

 @param[in] data     (mm) Longitud del barrido en el eje en el que se cambia la linea
                     de barrido de disparo, es decir, el correspondiente al encoder
                     auxiliar configurado con la función UT_SetEncoderValueAuxiliar()

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetScanLengthAuxiliar (float data)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if ((result = UT_SetEncoderScanLength(data, gb_encoder_auxiliar)) < 0)
      return RLOG(result);
   if ((result = UT_SetEncoderIndexScanLength(data, gb_encoder_index_auxiliar)) < 0)
      return RLOG(result);
   gb_scan_auxiliar_length = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetScanLinesView (int data)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   gb_scan_lines_view = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el modo de adquisicón de la señal.

 @param[in] data  Modo de adquisición de la señal.
                  1 -> VIDEO, modo de adquisición de la señal en envolvente.
                  0 -> RF, modo de adquisición de la señal en radiofrecuencia.
                  2 -> Full Rectified.
                  3 -> Half Positive Rectified.
                  4 -> Half Negative Rectified.
				  5 -> SW Hilbert, modo de adquisición de la señal en envolvente mediante el algoritmo de Hilbert.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetAcqMode (int data, int id_vch)
{
int g, result, processing_type, hw_config;
float value_thr, value, sampling_frequency, data_float;
bool sign;
bool locked = UT_AcquisitionProcessIsLocked();

try
{
    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    if (gb_no_hw == 1 && data == ACQ_MODE_VIDEO) data = ACQ_MODE_SW_HILBERT;

    if (!locked) UT_AcquisitionProcessLocked(true);

    switch (data)
    {
    case ACQ_MODE_RF:
        gb_virtual_channel[id_vch]->HilbertEnabled(false);
        gb_virtual_channel[id_vch]->HilbertHardware(false);
        gb_virtual_channel[id_vch]->cfg_.rectified = 0;
        gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;
        hw_config = ACQ_MODE_RF;
        sign = true;
        break;

    case ACQ_MODE_VIDEO:
        gb_virtual_channel[id_vch]->HilbertEnabled(true);
        gb_virtual_channel[id_vch]->HilbertSoftware(false);
        gb_virtual_channel[id_vch]->HilbertHardware(true);
        if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
        if ((sampling_frequency = DSC_GetSamplingFrequency(id_vch)) < 0) return RLOG((int)sampling_frequency);
        if ((data_float = UT_GetMaxAcqTime(1, sampling_frequency, processing_type, NULL)) < 0) return (int)RLOG(data_float);
        if (gb_virtual_channel[id_vch]->acq_time > data_float) return ELOG(charEUT_RANGE, EUT_RANGE);
        if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL && gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled() == 1)
            gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = true;
        gb_virtual_channel[id_vch]->cfg_.rectified = 0;
        hw_config = ACQ_MODE_VIDEO;
        sign = false;
        break;

    case ACQ_MODE_FWR:
        gb_virtual_channel[id_vch]->HilbertEnabled(false);
        gb_virtual_channel[id_vch]->HilbertSoftware(false);
        gb_virtual_channel[id_vch]->HilbertHardware(false);
        gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;
        gb_virtual_channel[id_vch]->cfg_.rectified = data;
        hw_config = ACQ_MODE_RF;
        sign = false;
        break;

    case ACQ_MODE_HWR_POSITIVE:
        gb_virtual_channel[id_vch]->HilbertEnabled(false);
        gb_virtual_channel[id_vch]->HilbertSoftware(false);
        gb_virtual_channel[id_vch]->HilbertHardware(false);
        gb_virtual_channel[id_vch]->cfg_.rectified = data;
        gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;
        hw_config = ACQ_MODE_RF;
        sign = false;
        break;

    case ACQ_MODE_HWR_NEGATIVE:
        gb_virtual_channel[id_vch]->HilbertEnabled(false);
        gb_virtual_channel[id_vch]->HilbertSoftware(false);
        gb_virtual_channel[id_vch]->HilbertHardware(false);
        gb_virtual_channel[id_vch]->cfg_.rectified = data;
        gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;
        hw_config = ACQ_MODE_RF;
        sign = false;
        break;

    case ACQ_MODE_SW_HILBERT:
        gb_virtual_channel[id_vch]->HilbertEnabled(true);
        gb_virtual_channel[id_vch]->HilbertSoftware(true);
        if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL && gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled() == 1)
            gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = true;
        gb_virtual_channel[id_vch]->cfg_.rectified = 0;
        hw_config = ACQ_MODE_RF;
        sign = false;
        break;

    default:
        return ELOG(charEUT_RANGE, EUT_RANGE);
        break;
    }

    if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return EUT_NONE;

    gb_virtual_channel[id_vch]->cfg_.acq_mode = data;
    //if (gb_no_hw == 1)
    //{
    //    if ((result = DSC_SetAcqMode(0, id_vch)) < 0) return RLOG(result);
    //}
    //else 
    if ((result = DSC_SetAcqMode(hw_config, id_vch)) < 0) return RLOG(result);
    if ((result = UT_PRG()) < 0) return RLOG(result);


   //if (data > 1 && gb_virtual_channel[id_vch]->cfg_.rectified == data) return EUT_NONE;      
   //else if (    data == 0 && 
   //             gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && 
   //             gb_virtual_channel[id_vch]->cfg_.rectified == 0 && 
   //             !gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert &&
   //             !gb_virtual_channel[id_vch]->cfg_.sw_hilbert) 
   //    return EUT_NONE;
   //else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == data && gb_virtual_channel[id_vch]->cfg_.rectified == 0) return EUT_NONE;

   //if (!locked) UT_AcquisitionProcessLocked(true);

   //sign = gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0;
   //hw_rf = gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 || gb_virtual_channel[id_vch]->cfg_.rectified > 0;

   //if (data > 1)
   //{
   //   gb_virtual_channel[id_vch]->cfg_.rectified = data;
   //   data = 0;
   //}
   //else gb_virtual_channel[id_vch]->cfg_.rectified = 0;

   //if (data == 1 && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL && gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled() == 1)
   //{
   //    gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = true;
   //    data = 0;
   //}
   //else gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;

   //gb_virtual_channel[id_vch]->cfg_.acq_mode = data;
   //if (gb_hw_type == HW_TYPE_ULTRASCOPE) { return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
   //else
   //{
   //    if (gb_no_hw == 1)
   //    {
		 //  if ((result = DSC_SetAcqMode(0, id_vch)) < 0) return RLOG(result);
   //    }
   //    else if ((result = DSC_SetAcqMode(data, id_vch)) < 0) return RLOG(result);
   //}
   //if ((result = UT_PRG()) < 0) return RLOG(result);

    for (g = 0; g < DSCHW_N_GATES; g++)
    {
        value_thr = gb_virtual_channel[id_vch]->cfg_.hw_gate[g].threshold;
        if (sign)
        {
            if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || gb_virtual_channel[id_vch]->cfg_.rectified > 0) value = 0;
            else value = value_thr;
        }
        else
        {
            if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0) value = -50;
            else value = value_thr;
        }
        if ((result = UT_SetHWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);

        if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1 || gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 2)
        {
            if ((result = DSC_SetGateEnable(g, 0, id_vch)) < 0) return RLOG(result);
        }
        else if ((result = DSC_SetGateEnable(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].enable, id_vch)) < 0) return RLOG(result);

        if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
        {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_alog, id_vch)) < 0) return RLOG(result);
        }
        else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 3)
        {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwp, id_vch)) < 0) return RLOG(result);
        }
        else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 4)
        {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwn, id_vch)) < 0) return RLOG(result);
        }
        else
        {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_rf_vid, id_vch)) < 0) return RLOG(result);
        }
    }

    for (g = 0; g < SW_N_GATES; g++)
    {
        value_thr = gb_virtual_channel[id_vch]->cfg_.sw_gate[g].threshold;
        if (sign)
        {
            if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || gb_virtual_channel[id_vch]->cfg_.rectified > 0) value = 0;
            else value = value_thr;
        }
        else
        {
            if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0) value = -50;
            else value = value_thr;
        }
        if ((result = UT_SetSWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);
    }
    gb_virtual_channel[id_vch]->SetAScanAlignmentThreshold(gb_virtual_channel[id_vch]->cfg_.ascan_alignment_threshold);
}
__finally
{
    if (!locked) UT_AcquisitionProcessLocked(false);
}
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el modo de adquisicón de la señal.

 @param[in] data  Modo de adquisición de la señal.
                  1 -> VIDEO, modo de adquisición de la señal en envolvente.
                  0 -> RF, modo de adquisición de la señal en radiofrecuencia.
                  2 -> Full Rectified.
                  3 -> Half Positive Rectified.
                  4 -> Half Negative Rectified.
                  5 -> SW Hilbert, modo de adquisición de la señal en envolvente mediante el algoritmo de Hilbert.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales del equipo - 1)]
                        Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int _UT_SetAcqMode(int data, int id_vch)
{
    int g, result, processing_type;
    float value_thr, value, sampling_frequency, data_float;
    bool sign, hw_rf;
    bool locked = UT_AcquisitionProcessIsLocked();

    try
    {
        if (data < 0 || data > 5) return ELOG(charEUT_RANGE, EUT_RANGE);
        if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);
        if (id_vch < 0) id_vch = gb_selected_virtual_channel;
        if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

        gb_virtual_channel[id_vch]->HilbertEnabled(data == 1);
        if (gb_no_hw == 1 || UT_Acquiring() != 1) gb_virtual_channel[id_vch]->HilbertSoftware(data == 1);
        else gb_virtual_channel[id_vch]->HilbertHardware(data == 1);

        gb_virtual_channel[id_vch]->HilbertSoftware(data == 1);

        if (data == 1)
        {
            if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
            if ((sampling_frequency = DSC_GetSamplingFrequency(id_vch)) < 0) return RLOG((int)sampling_frequency);
            if ((data_float = UT_GetMaxAcqTime(1, sampling_frequency, processing_type, NULL)) < 0) return (int)RLOG(data_float);
            if (gb_virtual_channel[id_vch]->acq_time > data_float) return ELOG(charEUT_RANGE, EUT_RANGE);
        }

        if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return EUT_NONE;
        if (data > 1 && gb_virtual_channel[id_vch]->cfg_.rectified == data) return EUT_NONE;
        else if (data == 0 &&
            gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 &&
            gb_virtual_channel[id_vch]->cfg_.rectified == 0 &&
            !gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert &&
            !gb_virtual_channel[id_vch]->cfg_.sw_hilbert)
            return EUT_NONE;
        else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == data && gb_virtual_channel[id_vch]->cfg_.rectified == 0) return EUT_NONE;

        if (!locked) UT_AcquisitionProcessLocked(true);

        sign = gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0;
        hw_rf = gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 || gb_virtual_channel[id_vch]->cfg_.rectified > 0;

        if (data > 1)
        {
            gb_virtual_channel[id_vch]->cfg_.rectified = data;
            data = 0;
        }
        else gb_virtual_channel[id_vch]->cfg_.rectified = 0;

        if (data == 1 && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL && gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled() == 1)
        {
            gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = true;
            data = 0;
        }
        else gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert = false;

        gb_virtual_channel[id_vch]->cfg_.acq_mode = data;
        if (gb_hw_type == HW_TYPE_ULTRASCOPE) { return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
        else
        {
            if (gb_no_hw == 1)
            {
                if ((result = DSC_SetAcqMode(0, id_vch)) < 0) return RLOG(result);
            }
            else if ((result = DSC_SetAcqMode(data, id_vch)) < 0) return RLOG(result);
        }
        if ((result = UT_PRG()) < 0) return RLOG(result);

        for (g = 0; g < DSCHW_N_GATES; g++)
        {
            value_thr = gb_virtual_channel[id_vch]->cfg_.hw_gate[g].threshold;
            if (sign)
            {
                if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || gb_virtual_channel[id_vch]->cfg_.rectified > 0) value = 0;
                else value = value_thr;
            }
            else
            {
                if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0) value = -50;
                else value = value_thr;
            }
            if ((result = UT_SetHWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);

            if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1 || gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 2)
            {
                if ((result = DSC_SetGateEnable(g, 0, id_vch)) < 0) return RLOG(result);
            }
            else if ((result = DSC_SetGateEnable(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].enable, id_vch)) < 0) return RLOG(result);

            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
            {
                if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_alog, id_vch)) < 0) return RLOG(result);
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 3)
            {
                if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwp, id_vch)) < 0) return RLOG(result);
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 4)
            {
                if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwn, id_vch)) < 0) return RLOG(result);
            }
            else if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_rf_vid, id_vch)) < 0) return RLOG(result);
        }

        for (g = 0; g < SW_N_GATES; g++)
        {
            value_thr = gb_virtual_channel[id_vch]->cfg_.sw_gate[g].threshold;
            if (sign)
            {
                if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || gb_virtual_channel[id_vch]->cfg_.rectified > 0) value = 0;
                else value = value_thr;
            }
            else
            {
                if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0) value = -50;
                else value = value_thr;
            }
            if ((result = UT_SetSWGateThresholdValue(g, value, id_vch)) < 0) return RLOG(result);
        }
        gb_virtual_channel[id_vch]->SetAScanAlignmentThreshold(gb_virtual_channel[id_vch]->cfg_.ascan_alignment_threshold);
    }
    __finally
    {
        if (!locked) UT_AcquisitionProcessLocked(false);
    }
    //if (acquiring == 1) UT_Start();
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetVirtualChannelMode (int data, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   gb_virtual_channel[id_vch]->cfg_.pe_tr = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el atenuador de la entrada.
 
 @param[in] data  0 -> Deshabilita el atenuador de.
                  1 -> Habilita el atenuador de -20 dB.
                  
 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
                  Ver \c UT_InfoVirtualChannelsNumber().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetAttenuator (int data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetAttenuatorEnable(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetAttenuator(data, id_vch)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el la fuente de disparo de la adquisición.
 
 @param[in] data  Fuente de disparo.
                  0 -> (SW) Disparo por software, la adquisicón se realiza cuando
                       se ejecuta la función UT_Run().
                  1 -> (EXT) Disparo por una señal externa, la adquisición se realiza con una señál externa.
                  2 -> (PRF) Disparo por PRF, la adquisición se realiza con un timer interno del equiupo.
                       La configuración de este timer se realiza con la función \c UT_SetPRF().
                  3 -> (ENC) Disparo por encoder, la adquisición se realiza por encoder cuando este se desplaza 
                       la distancia configurada con la función \c UT_SetEncoderScanResolution().
                       El encoder de disparo se configura con la función UT_SetEncoderTrigger().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetTriggerSource (int data)
{
// #define TRG_SW			0
// #define TRG_SCAN_EXT	1
// #define TRG_SCAN_PRF	2
// #define TRG_SCAN_ENC	3
// #define TRG_SCAN_SW	4
int result;

   if (data == TRG_SCAN_EXT && !cfg_hw->GetSW_ExternalTrigger())
      ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   if (data == TRG_SCAN_ENC && !cfg_hw->GetSW_EncoderTrigger())
      ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   if (data == TRG_SCAN_PRF && !cfg_hw->GetSW_PRFTrigger())
      ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);

   if (data == TRG_SCAN_ENC && !UT_CfgEncoderTrigger())
      return ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   if (data == TRG_SCAN_EXT && !UT_CfgExternalTrigger())
      return ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   if (data == TRG_SCAN_PRF && !UT_CfgPRFTrigger())
      return ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);

   gb_trigger_source = data;
   gb_trigger_source_user = gb_trigger_source;

   if (gb_trigger_source == 0)
   {
      if (gb_hw_type == HW_TYPE_ULTRASCOPE)
      {
#if defined(_MSC_VER)
         return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
         if ((result = USC_SetTrigSource(0)) < 0)
               return RLOG(result);
#endif
      }
      else
      {
         if ((result = DSC_SetTriggerSource(0)) < 0)
            return RLOG(result);
      }
   }
    if ((result = UT_SetEncoderTrigger(gb_encoder_trigger)) < 0) return RLOG(result);
    if (gb_buffer_acq != NULL && gb_buffer_acq->GetAuxiliarEncoderEnabled())
    {
        if ((result = UT_SetEncoderValueAuxiliar(gb_encoder_auxiliar)) < 0) return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el inicio de la adquisición por umbral de la señal.
 
 @param[in] data  0 -> Deshabilita la adquisición por umbral.
                  1 -> Habilita la adquisición por umbral, el umbral de la señal para que 
                       se inicie la adquisicón se configura con la fiunción UT_SetTriggerLevel().
                  
 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetTriggerLevelEnable (int data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_SetTrigLevelEnable(data))
#endif
   }
   else
   {
      if ((result = DSC_SetTriggerLevelEnable(data,id_vch)) < 0) return RLOG(result);
//      UT_ClearMemory();
      return EUT_NONE;
   }
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el inicio de la adquisición por umbral de la señal.

 @param[in] data  0 -> Deshabilita la adquisición por umbral.
                  1 -> Habilita la adquisición por umbral, el umbral de la señal para que
                       se inicie la adquisicón se configura con la fiunción UT_SetTriggerLevel().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetTriggerLevel (float data, int id_vch)
{
   int result , acquiring = UT_Acquiring();
bool trigger_level = false;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);

   if (acquiring == 1) UT_Stop();

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_SetTrigLevel(data))
#endif
   }
   else
   {
//      if (DSC_GetTriggerLevelEnable(id_vch) == 1)
//      {
//         trigger_level = true;
//         if ((result = DSC_SetTriggerLevelEnable(0,id_vch)) < 0) return RLOG(result);
//      }
      if ((result = DSC_SetTriggerLevel(0, id_vch)) < 0) return RLOG(result);
//      if (trigger_level)
//      {
//         if ((result = DSC_SetTriggerLevelEnable(1, id_vch)) < 0) return RLOG(result);
//         if ((result = DSC_SetTriggerLevelEnable(0,id_vch)) < 0) return RLOG(result);
//      }
      if (acquiring == 1)
      {
         UT_Start();
         Delay(100, MILISECONDS);
         UT_Stop();
      }
      if ((result = DSC_SetTriggerLevel(data, id_vch)) < 0) return RLOG(result);
//      UT_ClearMemory();
   }
   if (acquiring == 1) UT_Start();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSignalTest (int data)
{
int result;//n_samples

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if (data == 1)
      {
         if ((result = USC_SetAcqMode(2)) < 0) return RLOG(result);
      }
      else
      {
         if ((result = USC_SetAcqMode(USC_GetAcqModeAnt())) < 0) return RLOG(result);
      }
      GetSamplesIncrement(0);
#endif
   }
   else
   {
      if ((result = DSC_SetSignalTest(data)) < 0) return RLOG(result);
   }
   return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**
 Configura la velocidad de propagación del sonido en el interior del material.
 
 @param[in] data  (m/s) Velocidad de propagación del sonido en el interopr del material.
                  Rango -> [1000 m/s .. 10000 n/s], en pasos de 1 m/s
                  Ver \c UT_RangeMinVelocity() y \c UT_RangeMaxVelocity()

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetMaterialVelocity (float data, int id_vch)
{
float data_float;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < UT_MIN_VELOCITY || data > UT_MAX_VELOCITY) return ELOG(charEUT_RANGE,EUT_RANGE);

	gb_virtual_channel[id_vch]->cfg_.material_velocity = data / (float)1000.;

	if ((data_float = UT_SetAcqDistance(gb_virtual_channel[id_vch]->acq_distance, id_vch)) < 0)
      return RLOG((int)data_float);
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetMaterialVelocityType (char *material, int material_velocity_type, int id_vch)
{
//int i, result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (material_velocity_type < 0 || material_velocity_type > 1) return ELOG(charEUT_RANGE,EUT_RANGE);

	gb_virtual_channel[id_vch]->material_velocity_type = material_velocity_type;
	if (material != NULL) gb_virtual_channel[id_vch]->material = AnsiString(material);
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetMaterial (char *material, int id_vch)
{
//int i, result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);

	if (material != NULL) gb_virtual_channel[id_vch]->material = AnsiString(material);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el tipo de procesamiento digital que se realiza.
 
 @param[in] type  		Tipo de procesamiento:
								0 -> No se realiza ningún procesamiento digital de la señal.
								1 -> Promediado.
								2 -> Filtro EMI.

 @param[in] n_signals  	Número de señales con el que se realiza el procesamiento 
								seleccionado en el parámetro 'type'.
								Si no se realiza ningún procesameinto (type = 0) este parámetro
								no tiene efecto.
								- Equipo Ethernet DifraScope:
									Nº señales promediado = 2^(N + 1)
									Nº señales EMI = N + 2
									Rango (Promediado) -> [0 .. 7], en pasos de 1
									Rango (Filtro EMI) -> [0 .. 3], en pasos de 1
								- Equipo USB UltraScope:
									Nº señales promediado = N
									Nº señales EMI = N
									Rango (Promediado) -> [2 .. 32], en pasos de 1
									Rango (Filtro EMI) -> [2 .. 5], en pasos de 1
								Ver \c UT_RangeMinAverageNumber() y \c UT_RangeMaxAverageNumber()
								Ver \c UT_RangeMinEMINumber() y \c UT_RangeMaxEMINumber()

 @param[in] id_vch    		Identificador del canal.
								Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
								Ver \c UT_InfoVirtualChannelsNumber().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetProcessingType (int type, int n_signals, int id_vch)
{
   int result;// , start = UT_Acquiring();
   float sampling_frequency, data_float;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   //UT_StopAcquisitionProcess();
try
{
   if (type != 0)
   {
      if ((sampling_frequency = DSC_GetSamplingFrequency(id_vch)) < 0) return RLOG((int)sampling_frequency);
      if ((data_float = UT_GetMaxAcqTime(gb_virtual_channel[id_vch]->cfg_.acq_mode, sampling_frequency, type, NULL)) < 0) return (int)RLOG(data_float);
      if (gb_virtual_channel[id_vch]->acq_time > data_float) return ELOG(charEUT_RANGE, EUT_RANGE);
   }

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      switch(type)
      {
      case 0:
         if((result = USC_SetEMIFilterEnable(0, id_vch)) < 0)
            return RLOG(result);
         if((result = USC_SetAverageEnable(0, id_vch)) < 0)
            return RLOG(result);
         break;
      case 1:  // Promediado
         n_signals = Round32(pow((float)2.,(float)(n_signals + 1)));
         if((result = USC_SetEMIFilterEnable(0, id_vch)) < 0)
            return RLOG(result);
         if((result = USC_SetAverageNum(n_signals, id_vch)) < 0)
            return RLOG(result);
         if((result = USC_SetAverageEnable(1, id_vch)) < 0)
            return RLOG(result);
         break;
      case 2:  // Filtro EMI
//         n_signals += 2;
         if((result = USC_SetAverageEnable(0, id_vch)) < 0)
            return RLOG(result);
         if((result = USC_SetEMIFilterNum(n_signals, id_vch)) < 0)
            return RLOG(result);
         if((result = USC_SetEMIFilterEnable(1, id_vch)) < 0)
            return RLOG(result);
         break;
      }
      GetSamplesIncrement(id_vch);
#endif
   }
   else
   {
      if ((result = DSC_SetProcessingType(type, n_signals, id_vch)) < 0) return RLOG(result);
   }
   if ((result = UT_PRG()) < 0) return RLOG(result);
}
__finally
{
   //if (start) UT_Start();
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la frecuencia de repetición de disparos para la adquisición.
 Esta frecuencia establece el mínimo tiempo que se puede transcurrir entre dos disparos 
 consecutivos, si se produjera un evento de disparo (encoder, señal externa, etc) antes 
 de que transcurra este tiempo, el diaparo no se produciría.
 
 La frecuencia de disparo nunca será mayor que la PRF, pero puede ser menor en función 
 del tiempo de adquisición o de la frecuencia a la que se generan los eventos de disparo 
 (encoder, señal externa, etc).
 
 @param[in] data  (Hz) Frecuencia máxima de repetición de disparos.
                  - Equipo Ethernet DifraScope:
                    Rango -> [1 Hz .. 20000 Hz], en pasos de 1 Hz
                  - Equipo USB UltraScope:
                    Rango -> [100 Hz .. 20000 Hz], en pasos de 1 Hz
                  Ver \c UT_RangeMinPRF() y \c UT_RangeMaxPRF().
                     
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetPRF (float data)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (data < 1 && data > UT_MAX_PRF) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetPRF(Round16u(data))) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetPRF(data)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la frecuencia de muestreo mínima para la adquisición.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetMinSamplingFrequency (int id_vch)
{
int result;

   if ((result = UT_SetSamplingFrequency(UT_RangeMaxDecimationFactor(), id_vch)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la frecuencia de muestreo máxima para la adquisición.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetMaxSamplingFrequency (int id_vch)
{
int result;

   if ((result = UT_SetSamplingFrequency(UT_RangeMinDecimationFactor(), id_vch)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la frecuencia de muestreo para la adquisición.

 @param[in] data  (D) El valor del parámetro es el factor de diezmado (D).
                  - Equipo Ethernet DifraScope:
                    Frecuencia de Muestreo = 100 MHz / D
                  - Equipo USB UltraScope:
                    Frecuencia de Muestreo = 80 MHz / D
                  Rango -> [1 .. 16], en pasos de 1
                  Ver \c UT_RangeMinDecimationFactor() y \c UT_RangeMaxDecimationFactor().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetSamplingFrequency (int data, int id_vch)
{
int i, result, n_hw_gates, n_sw_gates, processing_type;//i, n_samples
int start = UT_Acquiring();
vector<float> hw_gate_start, sw_gate_start;
vector<float> hw_gate_width, sw_gate_width;
float data_float;

	UT_StopAcquisitionProcess();
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if ((processing_type = DSC_GetProcessingType(id_vch)) < 0) return RLOG(processing_type);
   if (processing_type > 0 || gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || data < 4)
   {
      if ((data_float = UT_GetMaxAcqTime(gb_virtual_channel[id_vch]->cfg_.acq_mode, (float)100 / (float)data, processing_type, NULL)) < 0) return (int)RLOG(data_float);
      if (gb_virtual_channel[id_vch]->acq_time > data_float) 
         return ELOG(charEUT_RANGE, EUT_RANGE);
   }

   // Guarda la configuración de las puertas SW y HW
   n_hw_gates = UT_RangeHWGatesNumber();
   hw_gate_start.resize(n_hw_gates);
   hw_gate_width.resize(n_hw_gates);
   for (i=0; i<n_hw_gates; i++)
   {
      hw_gate_start[i] = UT_GetHWGateStartTime(i, id_vch);
      hw_gate_width[i] = UT_GetHWGateWidthTime(i, id_vch);
   }
   n_sw_gates = UT_RangeSWGatesNumber();
   sw_gate_start.resize(n_hw_gates);
   sw_gate_width.resize(n_hw_gates);
   for (i=0; i<n_sw_gates; i++)
   {
      sw_gate_start[i] = UT_GetSWGateStartTime(i, id_vch);
      sw_gate_width[i] = UT_GetSWGateWidthTime(i, id_vch);
   }

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetSamplingFreq(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetSamplingFrequency(data, id_vch)) < 0) return RLOG(result);
   }

   // RE-configura el filtro
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {
      gb_virtual_channel[id_vch]->cfg_.alog_down_sampling_frequency = data;
      if (gb_virtual_channel[id_vch]->cfg_.alog_fir_enable)
      {
         gb_virtual_channel[id_vch]->fir_update = 1;
         if ((result = UT_SetHWRFFilter ( gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency,
                                          gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency,
                                          id_vch)) < 0)
            {RLOG(result);}
      }
   }
   else
   {
      gb_virtual_channel[id_vch]->cfg_.down_sampling_frequency = data;
      if (gb_virtual_channel[id_vch]->fir_enable)
      {
         gb_virtual_channel[id_vch]->fir_update = 1;
         if ((result = UT_SetHWRFFilter ( gb_virtual_channel[id_vch]->fir_low_frequency,
                                          gb_virtual_channel[id_vch]->fir_high_frequency,
                                          id_vch)) < 0)
            {RLOG(result);}
      }
   }

   // RE-configura el rango de adquisición
   if ((data_float = UT_SetAcqTime(gb_virtual_channel[id_vch]->acq_time, id_vch)) < 0)
   	{RLOG((int)data_float);}

   // RE-configura las puertas
   for (i=0; i<n_hw_gates; i++)
   {
      if ((result = UT_SetHWGateStartTime(i, hw_gate_start[i], id_vch)) < 0)
      	{RLOG(result);}
      if ((result = UT_SetHWGateWidthTime(i, hw_gate_width[i], id_vch)) < 0)
      	{RLOG(result);}
   }
   for (i=0; i<n_sw_gates; i++)
   {
      if ((result = UT_SetSWGateStartTime(i, sw_gate_start[i], id_vch)) < 0)
      	{RLOG(result);}
      if ((result = UT_SetSWGateWidthTime(i, sw_gate_width[i], id_vch)) < 0)
      	{RLOG(result);}
   }

   //if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL && UT_Acquiring() == 1) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();

   if (start) UT_Start();//-1);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el ancho del pulso de excitación.

 @param[in] data  (ns) Ancho del pulso de excitación.
                  - Equipo Ethernet DifraScope:
                    Rango -> [25 ns .. 2000 ns], en pasos de 5 ns
                  - Equipo USB UltraScope:
                    Rango -> [40 ns .. 2000 ns], en pasos de 6.25 ns
                  Ver \c UT_RangeMinPulseWidth() y \c UT_RangeMaxPulseWidth().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetPulseWidth (float pulse_width, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (pulse_width < UT_RangeMinPulseWidth()) pulse_width = UT_RangeMinPulseWidth();
   if (pulse_width > UT_RangeMaxPulseWidth()) pulse_width = UT_RangeMaxPulseWidth();
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetPulseWidth(pulse_width, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetPulseWidth(pulse_width, id_vch)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el número de pulsos de excitación, cuando se utiliza un tren de pulsos.
 
 @param[in] data  Número de pulsos.
                  - Equipo Ethernet DifraScope:
                    Rango -> [1 .. 255], en pasos de 1
                  - Equipo USB UltraScope:
                    Rango -> [1 .. 64], en pasos de 1
                  Ver \c UT_RangeMinPulsesNumber() y \c UT_RangeMaxPulsesNumber().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().
                  
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetPulsesNumber (int n_pulses, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetPulsesNum(n_pulses, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetPulsesNumber(n_pulses, id_vch)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la frecuencia del transductor.
 
 @param[in] data  (MHz) Frecuencia del transductor conectado al canal 'id_vch'.
                  Rango -> [0.1 MHz .. 30 MHz], en pasos de 0.1 MHz
                  Ver \c UT_RangeMinTransducerFrequency() y \c UT_RangeMaxTransducerFrequency().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().
                  
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetTransducerFrequency (float data, int id_vch)
{
float pulse_width, data_float, low_frequency, high_frequency;
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   data_float = UT_RangeMinTransducerFrequency();
   if (data < data_float)
   	return ELOG(charEUT_RANGE,EUT_RANGE);
   data_float = UT_RangeMaxTransducerFrequency();
   if (data > data_float)
   	return ELOG(charEUT_RANGE,EUT_RANGE);

   gb_virtual_channel[id_vch]->probe_frequency = data;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetTransducerFreq(Round16u(data * 1000.), id_vch)) < 0)
         return RLOG(result);
      GetSamplesIncrement(id_vch);
#endif
   }

   if (gb_auto_pulse_width == 1 || gb_virtual_channel[id_vch]->auto_pulse_width == 1)
   {
      pulse_width = (float)1000. / ((float)2. * gb_virtual_channel[id_vch]->probe_frequency);
      if (pulse_width > UT_RangeMaxPulseWidth()) pulse_width = UT_RangeMaxPulseWidth();
      if ((result = UT_SetPulseWidth(pulse_width, id_vch)) < 0)
      	return RLOG(result);
   }
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {

   }
   else if (gb_auto_sampling_frequency || gb_virtual_channel[id_vch]->auto_sampling_frequency)
   {
      if ((result = UT_AutoSamplingFrequency(gb_virtual_channel[id_vch]->probe_frequency)) < 0)
         return RLOG(result);

      if ((result = UT_SetSamplingFrequency(result, id_vch)) < 0)
         return RLOG(result);
   }
   if (gb_auto_rf_filter || gb_virtual_channel[id_vch]->auto_rf_filter)
   {
      if ((result = UT_AutoRFFilter (  gb_virtual_channel[id_vch]->probe_frequency,
                                       &low_frequency,
                                       &high_frequency)) < 0)
         return RLOG(result);

      if ((result = UT_SetHWRFFilter(low_frequency, high_frequency, id_vch)) < 0)
         return RLOG(result);
   }
   return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**
 Configura el ángulo de incidencia en el material del haz emitido por el transductor de ultrasonidos.
 
 @param[in] data  (º) Angulo de incidencia del transductor conectado al canal 'id_vch'.
                  Rango -> [0º .. 90º], en pasos de 0.1º
                  Ver \c UT_RangeMinTransducerAngle() y \c UT_RangeMaxTransducerAngle().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().
                  
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetProbeAngle (float data, int id_vch)
{
//int j;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < UT_MIN_TRANSDUCER_ANGLE || data > UT_MAX_TRANSDUCER_ANGLE)
   	return ELOG(charEUT_RANGE,EUT_RANGE);

   gb_virtual_channel[id_vch]->probe_angle = data;
   return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo de retardo del haz ultrasónico en la suela desde que se emite el disparo 
 hasta que entra en el material.
 
 @param[in] data  (µs) Delay de la suela

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetProbeDelay (float data, int id_vch)
{
//int j;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < UT_MIN_DELAY_PROBE || data > UT_MAX_DELAY_PROBE)
   	return ELOG(charEUT_RANGE,EUT_RANGE);

   gb_virtual_channel[id_vch]->delay_probe = data;
   return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**
 Configura la distancia correspondiente al tiempo de adquisicíon es decir,
 el rango de un canal.

 @param[in] data  (mm) Rango de la adquisisición, es la distancia que el sonido recorre 
                  durante el tiempo de adquisición del canal 'id_vch'.
                  Para el cálculo del tiempo de adquisición se tiene en cuanta si el canal 
                  está configurado en pulso-eco (emite y recibe por el mismo transductor),
                  ó en transmisión (emite por un transductor y recibe por otro).

                  - En pulso-eco, el tiempo de adquisición es
                    acquisition_time = data * 2. / material_velocity;

                  - En transmisión, el tiempo de adquisición es
                    acquisition_time = data / material_velocity;

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_SetAcqDistance (float data, int id_vch)
{
int result, start = UT_Acquiring();
float limit_data;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) 
      return (float)ELOG(charEUT_CH, EUT_CH);

   if ((limit_data = UT_RangeMinAcqDistance(id_vch)) < 0) return (float)RLOG((int)limit_data);
   if (data < limit_data)
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      data = limit_data;
   }
   if ((limit_data = UT_RangeMaxAcqDistance(id_vch)) < 0) return (float)RLOG((int)limit_data);
   if (data > limit_data)
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      data = limit_data;
   }

   UT_StopAcquisitionProcess();
   if ((result = gb_virtual_channel[id_vch]->LOAD_AcqDistance(data)) < 0) return (float)RLOG(result);
   if ((result = UT_PRG()) < 0) return (float)RLOG(result);
   if (start) UT_Start();//-1);
   return gb_virtual_channel[id_vch]->acq_distance;
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo de adquisición de un canal.

 @param[in] data  (µs) tiempo de adquisisición.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_SetAcqTime (float data, int id_vch)
{
int result, start = UT_Acquiring();
float limit_data;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);

   if ((limit_data = UT_RangeMinAcqTime(id_vch)) < 0) return(float)RLOG(limit_data);
   if (data < limit_data)
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      data = limit_data;
   }
   if ((limit_data = UT_RangeMaxAcqTime(id_vch)) < 0) return RLOG(limit_data);
   if (data > limit_data)
   {
      ELOG(charEUT_RANGE, EUT_RANGE);
      data = limit_data;
   }

   UT_StopAcquisitionProcess();
	if ((result = gb_virtual_channel[id_vch]->LOAD_AcqTime(data)) < 0) return (float)RLOG(result);
	if ((result = UT_PRG()) < 0) return (float)RLOG(result);
   if (start) UT_Start();//-1);
   return gb_virtual_channel[id_vch]->acq_time;
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo de retardo inicial que transcurre desde que se produce el disparo
 hasta que comienza la adquisición.

 @param[in] data  (µs) Tiempo de retardo de la adquisicción del canal 'id_vch'.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 µs .. 26214 µs] en pasos de 0.1 µs
                  - Equipo USB UltraScope:
                    Rango -> [0 µs .. 6400 µs] en pasos de 0.025 µs
                  Ver \c UT_RangeMinAcqDelay() y \c UT_RangeMaxAcqDelay()

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetAcqDelayTime (float data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_SetDelay(data, id_vch));
#endif
   }
	if ((result = DSC_SetAcqDelay(data, id_vch)) < 0) return RLOG(result);
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo de retardo inicial que transcurre desde que se produce el disparo
 hasta que comienza la adquisición.

 @param[in] data  (µs) Tiempo de retardo de la adquisicción del canal 'id_vch'.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 µs .. 26214 µs] en pasos de 0.1 µs
                  - Equipo USB UltraScope:
                    Rango -> [0 µs .. 6400 µs] en pasos de 0.025 µs
                  Ver \c UT_RangeMinAcqDelay() y \c UT_RangeMaxAcqDelay()

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetAcqDelayDistance (float data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_SetDelay(data, id_vch));
#endif
   }
	if ((result = DSC_SetAcqDelay(UT_DistanceToTime(data, id_vch), id_vch)) < 0) return RLOG(result);
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita la emisión del pulso de excitación.

 @param[in] data  0 -> Deshabilita el pulso de excitación de alta tensión, cuando se
                       produce un evento de disparo no se genera el pulso.
                  1 -> Habilita el pulso de excitación de alta tensión.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetPulserEnable (int data)
{
//int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_SetPulserEnable(data));
#endif
   }
   else {return RLOG(DSC_SetPulserEnable(data));}
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita la emisión del pulso de excitación.

 @param[in] data  0 -> Deshabilita el pulso de excitación de alta tensión, cuando se
                       produce un evento de disparo no se genera el pulso.
                  1 -> Habilita el pulso de excitación de alta tensión.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetExternalTriggerMask(int data)
{
   if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);
   return RLOG(DSC_SetExternalTriggerMask(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAutoPulseWidthChannel (int data, int id_vch)
{
//uint32 data_reg;
float pulse_width;
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_virtual_channel[id_vch]->auto_pulse_width = data;

   if (gb_virtual_channel[id_vch]->probe_frequency < 0.001)
      return ELOG(charEUT_ProbeFrequency,EUT_ProbeFrequency);

   pulse_width = (float)1000. / ((float)2. * gb_virtual_channel[id_vch]->probe_frequency);
   if (pulse_width > UT_RangeMaxPulseWidth()) pulse_width = UT_RangeMaxPulseWidth();
   if ((result = UT_SetPulseWidth(pulse_width, id_vch)) < 0) return RLOG(result);
   return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAutoPulseWidth (int data)
{
float pulse_width;
int i, result;

   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_auto_pulse_width = data;
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      gb_virtual_channel[i]->auto_pulse_width = data;

      if (data == 1)
      {
         if (gb_virtual_channel[i]->probe_frequency < 0.001)
         {
            ELOG(charEUT_ProbeFrequency, EUT_ProbeFrequency);
         }

         pulse_width = (float)1000. / ((float)2. * gb_virtual_channel[i]->probe_frequency);
         if (pulse_width > UT_RangeMaxPulseWidth()) pulse_width = UT_RangeMaxPulseWidth();
         if ((result = UT_SetPulseWidth(pulse_width, i)) < 0) { RLOG(result); }
      }
   }
   if (data == 1 && (result = UT_PRG()) < 1) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el factor de reducción para la señal adquisida por el canal 'id_vch'.

 @param[in] data  Factor de reducción.
                  La reducción es de (data+2) datos a 2 datos, ya que por cada intervalo
                  de tamaño data+2 se generan 2 muestras.
                  La cantidad de datos a la salida se calcula como:

                  Si data = 0 --> N_SALIDA = N_ENTRADA
                  Si data > 0 --> N_SALIDA = 2 * |N_ENTRADA / (data + 1)|, redondeado al entero más pequeño.
                  N_ENTRADA: Número de datos original.
                  N_SALIDA: Número de datos despues de la reducción

                  La cantidad de datos a la salida siempre es par, excepto en el caso
                  data = 0 (sin reducción), donde puede ser par o impar.

                  Rango -> [1 .. 255], en pasos de 1.
                  Ver \c UT_RangeMinReductionFactor() y \c UT_RangeMaxReductionFactor().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetReductionFactor (int data, int id_vch)
{
int i, result, n_sw_gates;
int start = UT_Acquiring();
vector<float> hw_gate_start, sw_gate_start;
vector<float> hw_gate_width, sw_gate_width;
float data_float;

	UT_StopAcquisitionProcess();
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetReductionFactor(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetReductionFactor(data, id_vch)) < 0) return RLOG(result);
   }
   if ((result = GetSamplesIncrement(id_vch)) < 0) return RLOG(result);

   if ((result = UT_PRG()) < 0) return RLOG(result);

   // Guarda la configuración de las puertas SW y HW
//   n_hw_gates = UT_RangeHWGatesNumber();
//   hw_gate_start.resize(n_hw_gates);
//   hw_gate_width.resize(n_hw_gates);
//   for (i=0; i<n_hw_gates; i++)
//   {
//      hw_gate_start[i] = UT_GetHWGateStartTime(i, id_vch);
//      hw_gate_width[i] = UT_GetHWGateWidthTime(i, id_vch);
//   }
   n_sw_gates = UT_RangeSWGatesNumber();
   sw_gate_start.resize(n_sw_gates);
   sw_gate_width.resize(n_sw_gates);
   for (i=0; i<n_sw_gates; i++)
   {
      sw_gate_start[i] = UT_GetSWGateStartTime(i, id_vch);
      sw_gate_width[i] = UT_GetSWGateWidthTime(i, id_vch);
   }

   // RE-configura el rango de adquisición
   if ((data_float = UT_SetAcqTime(gb_virtual_channel[id_vch]->acq_time, id_vch)) < 0)
   	{RLOG((int)data_float);}

   // RE-configura las puertas
//   for (i=0; i<n_hw_gates; i++)
//   {
//      if ((result = UT_SetHWGateStartTime(i, hw_gate_start[i], id_vch)) < 0)
//      	{RLOG(result);}
//      if ((result = UT_SetHWGateWidthTime(i, hw_gate_width[i], id_vch)) < 0)
//      	{RLOG(result);}
//   }
   for (i=0; i<n_sw_gates; i++)
   {
      if ((result = UT_SetSWGateStartTime(i, sw_gate_start[i], id_vch)) < 0)
      	{RLOG(result);}
      if ((result = UT_SetSWGateWidthTime(i, sw_gate_width[i], id_vch)) < 0)
      	{RLOG(result);}
   }
   //if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();

   if (start) UT_Start();//-1);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita una puerta de detección hardware.

 @param[in] gate  Identificador de la puerta de la que se leen los datos.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  0 -> La puerta está deshabilitada.
                  1 -> La puerta está habilitada.
                      
 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateEnable (int gate, int data, int id_vch)
{
   int result;// , start = UT_Acquiring();;
   bool locked = UT_AcquisitionProcessIsLocked();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   //UT_StopAcquisitionProcess();
   if (!locked) UT_AcquisitionProcessLocked(true);

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetGateEnable(data, gate, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetGateEnable(gate, data, id_vch)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].enable = data;
   }
   if ((result = BufHWUT_ResizeMemory_HWGate(gate, id_vch)) < 0) return RLOG(result);
   //if (start) UT_Start();
   if (!locked) UT_AcquisitionProcessLocked(false);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateEnable (int gate, int data, int id_vch)
{
   bool locked = UT_AcquisitionProcessIsLocked();

   if (!locked) UT_AcquisitionProcessLocked(true);
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].enable != data)
   {
      gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].enable = data;
      if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig_SWGate(gate);
   }
   if (!locked) UT_AcquisitionProcessLocked(false);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Liga o desliga una puerta de detección hardware a la primera puerta hardware.
 Cuando una puerta está ligada a la primera puerta, el inicio de la puerta será el inicio
 configurado con la función \c UT_SetHWGateStart(), pero a partir del pico o del flanco detectado
 por la primera puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  0 -> La puerta está ligada a la primera.
                  1 -> La puerta es independiente, no esta ligada.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateFirstLinked(int gate, int data, int id_vch)
{
int result;//, start = UT_Acquiring();
int dsc_linked_gate;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   //UT_StopAcquisitionProcess();

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if (data > 0) {return RLOG(USC_SetLinkedGate(1, id_vch));}
      else {return RLOG(USC_SetLinkedGate(0, id_vch));}
#endif
   }
   else
   {
      if (gate <= 0) return ELOG(charEUT_NO_GATE, EUT_NO_GATE);
      dsc_linked_gate = DSC_GetLinkedGate(id_vch);

      if (data == 1) // Linked gate activate
      {
         if (DSC_GetGateType(0, id_vch) < 2) DSC_SetGateType(0, 2, id_vch);
         if (gate == 1) // Gate linked: 2
         {
            switch(dsc_linked_gate)
            {
            // No gate linked
            case 0: if ((result = DSC_SetLinkedGate(1, id_vch)) < 0) return RLOG(result); break;
            // Gate linked: 2
            case 2: if ((result = DSC_SetLinkedGate(3, id_vch)) < 0) return RLOG(result); break;
            }
         }
         else if (gate == 2) // Gate linked: 3
         {
            switch(dsc_linked_gate)
            {
            // No gate linked
            case 0: if ((result = DSC_SetLinkedGate(2, id_vch)) < 0) return RLOG(result); break;
            // Gate linked: 1
            case 1: if ((result = DSC_SetLinkedGate(3, id_vch)) < 0) return RLOG(result); break;
            }
         }
      }
      else // Linked gate not activate
      {
         if (gate == 1) // Gate linked: 2
         {
            switch(dsc_linked_gate)
            {
            // Gate linked: 1
            case 1: if ((result = DSC_SetLinkedGate(0, id_vch)) < 0) return RLOG(result); break;
            // Gate linked: 2 and 3
            case 3: if ((result = DSC_SetLinkedGate(2, id_vch)) < 0) return RLOG(result); break;
            }
         }
         else if (gate == 2) // Gate linked: 3
         {
            switch(dsc_linked_gate)
            {
            // Gate linked: 2
            case 2: if ((result = DSC_SetLinkedGate(0, id_vch)) < 0) return RLOG(result); break;
            // Gate linked: 2 and 3
            case 3: if ((result = DSC_SetLinkedGate(1, id_vch)) < 0) return RLOG(result); break;
            }
         }
      }
   }
   //if (start) UT_Start();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el tipo de detección que se realiza en una puerta.
  
 @param[in] gate  Identificador de la puerta de la que se leen los datos.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  0 -> La puerta detecta el mínimo.
                  1 -> La puerta detecta el máximo.
                  2 -> La puerta detecta el flanco positivo.
                  3 -> La puerta detecta el flanco negativo.
                      
 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateType (int gate, int data, int id_vch)
{
   int result;// , start = UT_Acquiring();;
   bool locked = UT_AcquisitionProcessIsLocked();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   //UT_StopAcquisitionProcess();
   if (!locked) UT_AcquisitionProcessLocked(true);


   if (UT_ALOG_GetEnabled(id_vch))
      data = data > 1 ? 1 : data;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetTypeGate(data, gate, id_vch)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         if (  gb_virtual_channel[id_vch]->cfg_.alog_enabled ||
               (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 0 && // LOG: NONE
               (gb_virtual_channel[id_vch]->cfg_.acq_mode != 0 || gb_virtual_channel[id_vch]->cfg_.rectified != 2))) // FW: NONE
         {
            if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) // ALOG: MIN, MAX
            {
               if (data > 1) data = 1;
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type_alog = data;
               if ((result = DSC_SetGateType(gate, data, id_vch)) < 0) return RLOG(result);
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type = data;
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 3) // +HW: MAX,EDGEp
            {
               if (data != 1 && data != 2) data = 1;
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type_hwp = data;
               if ((result = DSC_SetGateType(gate, data, id_vch)) < 0) return RLOG(result);
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type = data;
            }
            else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 4) // -HW
            {
               if (data != 1) data = 1;
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type_hwn = data;
               if ((result = DSC_SetGateType(gate, 0, id_vch)) < 0) return RLOG(result);
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type = data;
            }
            else
            {
               if ((result = DSC_SetGateType(gate, data, id_vch)) < 0) return RLOG(result);
               gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type = data;
            }
         }
      }
   }
   //if (start) UT_Start();
   if (!locked) UT_AcquisitionProcessLocked(false);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el tipo de alarma que se genera cuando se detecta un pico o un flanco
 en una puerta.

 @param[in] gate  Identificador de la puerta de la que se leen los datos.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  0 -> La alarma es negativa, es decir se activa si no se detecta
                       ningún pico o flanco en la puerta.
                  1 -> La alarma es positiva, es decir se activa si se detecta
                       algún pico o flanco en la puerta.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateAlarm (int gate, int data, int id_vch)
{
int result;//, start = UT_Acquiring();;
bool locked = UT_AcquisitionProcessIsLocked();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   //UT_StopAcquisitionProcess();
   if (!locked) UT_AcquisitionProcessLocked(true);

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return 0;
#endif
   }
   else
   {
      if ((result = DSC_SetGateAlarm(gate, data, id_vch)) < 0)
         return RLOG(result);
   }
   if (!locked) UT_AcquisitionProcessLocked(false);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
0 --> Mínimo
1 --> Máximo
2 --> Flanco Positivo
3 --> Flanco Negativo
4 --> primer Máximo mayor o igual al umbral
*/
// -----------------------------------------------------------------------------
int UT_SetSWGateType (int gate, int data, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
	gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].type = data;
   if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la distancia desde el inicio de la adquisición hasta el inicio de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  (mm) Distancia de inicio de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateStartDistance (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) 
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateStartDistance(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo desde el inicio de la adquisicón hasta el inicio de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  (µs) Tiempo de inicio de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateStartTime (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateStartTime(gate, data);

//   int start_sample, result;//, start = UT_Acquiring();
//
//	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
//   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
//   //UT_StopAcquisitionProcess();
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//float start_time, width_time;
//int result;
//
//      width_time = USC_GetEndGate(gate, id_vch) - USC_GetStartGate(gate, id_vch);
//      if ((result = USC_SetEndGate(width_time + data, gate, id_vch)) < 0)
//         return RLOG(result);
//      if ((result = USC_SetStartGate(data, gate, id_vch)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      start_sample = UT_TimeToSamples_HWGate(data,id_vch);
//      if ((result = DSC_SetGateStartSamples(gate, start_sample, id_vch)) < 0) return RLOG(result);
//      if ((result = UT_SamplesToDistance_HWGate(start_sample, id_vch)) < 0) return (float)RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start = result;
//   }
//   //if (start) UT_Start();
//   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el número de muestras desde el inicio de la adquisicón hasta el inicio
 de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  Número de muestras correspondientes al inicio de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateStartSamples (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateStartSamples(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateStartDistance (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateStartDistance(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateStartTime (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateStartTime(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateStartSamples (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateStartSamples(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura la distancia correspondiente al ancho de una puerta.
  
 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  (mm) Distancia correspondiente al ancho de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateWidthDistance (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateWidthDistance(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura el tiempo correspondiente al ancho de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  (µs) Tiempo correspondiente al ancho de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateWidthTime (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateWidthTime(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura el número de muestras correspondiente al ancho de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  Número de muestras correspondiente al ancho de la puerta.

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateWidthSamples (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateWidthSamples(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateWidthDistance (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateWidthDistance(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateWidthTime (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateWidthTime(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateWidthSamples (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateWidthSamples(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura el umbral de una puerta.
  
 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  (%) Umbral de la puerta, tanto por ciento de altura en pantalla.
                  El rango depende del modo de adquisición configurado con la función \c UT_SetAcqMode()
                  - Si el modo de adquisición es VIDEO (Ver \c UT_GetAcqMode())
                  Rango -> [0 % .. 100 %], en pasos de 0.1 %
                  - Si el modo de adquisición es RADIOFRECUENCIA (Ver \c UT_GetAcqMode())
                  Rango -> [-50 % .. 50 %], en pasos de 0.1 %
                      
 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateThresholdValue (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateThresholdValue(gate, data);
}
// -----------------------------------------------------------------------------
/**
 Configura el umbral de una puerta.

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] data  Umbral de la puerta, expresado en el valor de la señal leída desde
                  el equipo.
                  El rango depende del modo de adquisición configurado con la función
                  \c UT_SetAcqMode() y se puede consultar con las funciones
                  \c UT_RangeMinSignalAmplitude() y \c UT_RangeMaxSignalAmplitude().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWGateThresholdAD (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_HWGateThresholdAD(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateThresholdValue (int gate, float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateThresholdValue(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateThresholdAD (int gate, int data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->SET_SWGateThresholdAD(gate, data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetCATEnable (int data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetCATEnable(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetCATEnable(data, id_vch)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la ganancia del canal 'id_vch'.

 @param[in] data  (dB) Ganancia.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 dB .. 100 dB] en pasos de 0.2 dB
                  - Equipo USB UltraScope:
                    Rango -> [0 dB .. 80 dB] en pasos de 0.2 dB

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetSWGain (float data, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   gb_virtual_channel[id_vch]->sw_gain = data;
   //if (id_vch < gb_buffer_scan_dsp.size()) gb_buffer_scan_dsp[id_vch]->SetSWGain(data);
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la ganancia del canal 'id_vch'.

 @param[in] data  (dB) Ganancia.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 dB .. 100 dB] en pasos de 0.2 dB
                  - Equipo USB UltraScope:
                    Rango -> [0 dB .. 80 dB] en pasos de 0.2 dB

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
void UT_ResetSWGain (void)
{
int i;

   for (i=0; i<gb_virtual_channel.size(); i++) gb_virtual_channel[i]->sw_gain = 1;
   //for (i=0; i<gb_buffer_scan_dsp.size(); i++) gb_buffer_scan_dsp[i]->SetSWGain(1);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetOffsetLine(int data)
{
    int i, result;
    for (i = 0; i < gb_virtual_channel.size(); i++) gb_virtual_channel[i]->OffsetLine(data);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la ganancia del canal 'id_vch'.

 @param[in] data  (dB) Ganancia.
                  - Equipo Ethernet DifraScope:
                    Rango -> [0 dB .. 100 dB] en pasos de 0.2 dB
                  - Equipo USB UltraScope:
                    Rango -> [0 dB .. 80 dB] en pasos de 0.2 dB

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetGain (float data, int id_vch)
{
int result;
float max_gain = UT_RangeMaxGain();
float min_gain = UT_RangeMinGain();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
	if (data < min_gain || data > max_gain) return ELOG(charEUT_RANGE,EUT_RANGE);
    if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) data = 0;
    if (gb_hw_type == HW_TYPE_ULTRASCOPE)
    {
#if defined(_MSC_VER)
        return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
        if ((result = USC_SetGain(data, id_vch)) < 0) return RLOG(result);
#endif
    }
    else
    {
        if ((result = DSC_LoadGain(data, id_vch)) < 0) return RLOG(result);
    }
    if (!gb_virtual_channel[id_vch]->cfg_.alog_enabled) gb_virtual_channel[id_vch]->cfg_.gain_db = data;
    if ((result = gb_virtual_channel[id_vch]->LoadTGCOffsetGain(data)) < 0) {RLOG(result);}
    return RLOG(UT_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAutoRFFilterChannel (int data, int id_vch)
{
int result;
float low_frequency, high_frequency;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);

   if (data == 1)
   {
      if ((result = UT_AutoRFFilter (  gb_virtual_channel[id_vch]->probe_frequency,
                                       &low_frequency,
                                       &high_frequency)) < 0)
         return RLOG(result);

      if ((result = UT_SetHWRFFilterEnable(1, id_vch)) < 0) return RLOG(result);

      if ((result = UT_SetHWRFFilter(low_frequency, high_frequency, id_vch)) < 0)
         return RLOG(result);
   }
   else
   {
      if ((result = UT_SetHWRFFilterEnable(0, id_vch)) < 0) return RLOG(result);
   }
   gb_virtual_channel[id_vch]->auto_rf_filter = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAutoRFFilter (int data)
{
int i, result;
float low_frequency, high_frequency;

   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_auto_rf_filter = data;
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if (UT_ALOG_GetEnabled(i) == 0)
      {
         if (data == 1)
         {
            if (gb_virtual_channel[i]->cfg_.alog_enabled) UT_SetLogarithmicAmplifierFilterEnable(1, i);
            else
            {
               if ((result = UT_AutoRFFilter (  gb_virtual_channel[i]->probe_frequency,
                                                &low_frequency,
                                                &high_frequency)) < 0)
                  return RLOG(result);

               if ((result = UT_SetHWRFFilterEnable(1, i)) < 0) return RLOG(result);

               if ((result = UT_SetHWRFFilter(low_frequency, high_frequency, i)) < 0)
                  return RLOG(result);
            }
         }
         else
         {
            if ((result = UT_SetHWRFFilterEnable(0, i)) < 0) return RLOG(result);
            if (gb_virtual_channel[i]->cfg_.alog_enabled) UT_SetLogarithmicAmplifierFilterEnable(0, i);
         }
         gb_virtual_channel[i]->auto_rf_filter = data;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el filtro digital pasa-banda de la señal del canal 'id_vch'.

 @param[in] low_frequency  (MHz) Frecuencia inferior del filtro.
                           - Equipo Ethernet DifraScope:
                           Rango -> [0 MHz .. 30 MHz], en pasos de 0.01 MHz
                           - Equipo USB UltraScope:
                           Rango -> [0 MHz .. 40 MHz], en pasos de 0.01 MHz
                           Ver \c UT_RangeMinRFFilter() y \c UT_RangeMaxRFFilter()                           

 @param[in] high_frequency (MHz) Frecuencia inferior del filtro.
                           - Equipo Ethernet DifraScope:
                           Rango -> [0 MHz .. 30 MHz], en pasos de 0.01 MHz
                           - Equipo USB UltraScope:
                           Rango -> [0 MHz .. 40 MHz], en pasos de 0.01 MHz 
                           Ver \c UT_RangeMinRFFilter() y \c UT_RangeMaxRFFilter()                           
                    
 @param[in] id_vch             Identificador del canal.
                           Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
									Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWRFFilter (float low_frequency, float high_frequency, int id_vch)
{
int result;
float data_min = UT_RangeMinRFFilter();
float data_max = UT_RangeMaxRFFilter();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
//   if (UT_ALOG_GetEnabled(id_vch) == 1) return ELOG(charEUT_AmplifierType, EUT_AmplifierType)
	if (low_frequency < data_min || low_frequency > data_max)
   	return ELOG(charEUT_RANGE,EUT_RANGE);
	if (high_frequency < data_min || high_frequency > data_max)
   	return ELOG(charEUT_RANGE,EUT_RANGE);

	if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {
	   if (!gb_virtual_channel[id_vch]->cfg_.alog_fir_enable)
	   {
		   gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency = low_frequency;
		   gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency = high_frequency;
	   }
      else if (   gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency != low_frequency ||
                  gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency != high_frequency ||
                  gb_virtual_channel[id_vch]->fir_update)
	   {
         if (gb_virtual_channel[id_vch]->cfg_.alog_fir_enable)
         {
            if (gb_hw_type == HW_TYPE_ULTRASCOPE)
            {
   #if defined(_MSC_VER)
               return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   #else
               if ((result = USC_SetRFLowFreq(low_frequency * 1000., id_vch)) < 0) return RLOG(result);
               if ((result = USC_SetRFHighFreq(high_frequency * 1000., id_vch)) < 0) return RLOG(result);
   #endif
            }
            else
            {
               if ((result = DSC_SetHWRFFilter(low_frequency, high_frequency, id_vch)) < 0)
                  return RLOG(result);
            }
         }
         gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency = low_frequency;
         gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency = high_frequency;
      }
   }
   else
   {
      if (!gb_virtual_channel[id_vch]->fir_enable)
	   {
		   gb_virtual_channel[id_vch]->fir_low_frequency = low_frequency;
		   gb_virtual_channel[id_vch]->fir_high_frequency = high_frequency;
	   }
      else if (   gb_virtual_channel[id_vch]->fir_low_frequency != low_frequency ||
                  gb_virtual_channel[id_vch]->fir_high_frequency != high_frequency ||
                  gb_virtual_channel[id_vch]->fir_update)
	   {
         if (gb_virtual_channel[id_vch]->fir_enable)
         {
            if (gb_hw_type == HW_TYPE_ULTRASCOPE)
            {
   #if defined(_MSC_VER)
               return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   #else
               if ((result = USC_SetRFLowFreq(low_frequency * 1000., id_vch)) < 0) return RLOG(result);
               if ((result = USC_SetRFHighFreq(high_frequency * 1000., id_vch)) < 0) return RLOG(result);
   #endif
            }
            else
            {
               if ((result = DSC_SetHWRFFilter(low_frequency, high_frequency, id_vch)) < 0)
                  return RLOG(result);
            }
         }
         gb_virtual_channel[id_vch]->fir_low_frequency = low_frequency;
         gb_virtual_channel[id_vch]->fir_high_frequency = high_frequency;
      }

      gb_virtual_channel[id_vch]->fir_update = 0;
//      UT_ClearMemory();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ReloadHWRFFilter (int id_vch)
{
int result;
float data_min = UT_RangeMinRFFilter();
float data_max = UT_RangeMaxRFFilter();

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);

	if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {
      if (gb_virtual_channel[id_vch]->cfg_.alog_fir_enable)
      {
         if (gb_hw_type == HW_TYPE_ULTRASCOPE)
         {
#if defined(_MSC_VER)
            return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
            if ((result = USC_SetRFLowFreq(gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency * 1000., id_vch)) < 0) return RLOG(result);
            if ((result = USC_SetRFHighFreq(gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency * 1000., id_vch)) < 0) return RLOG(result);
#endif
         }
         else
         {
            if ((result = DSC_SetHWRFFilter (   gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency,
                                                gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency,
                                                id_vch)) < 0)
               return RLOG(result);
         }
      }
   }
   else
   {
      if (gb_virtual_channel[id_vch]->fir_enable)
      {
         if (gb_hw_type == HW_TYPE_ULTRASCOPE)
         {
#if defined(_MSC_VER)
            return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
            if ((result = USC_SetRFLowFreq(gb_virtual_channel[id_vch]->fir_low_frequency * 1000., id_vch)) < 0) return RLOG(result);
            if ((result = USC_SetRFHighFreq(gb_virtual_channel[id_vch]->fir_high_frequency * 1000., id_vch)) < 0) return RLOG(result);
#endif
         }
         else
         {
            if ((result = DSC_SetHWRFFilter (   gb_virtual_channel[id_vch]->fir_low_frequency,
                                                gb_virtual_channel[id_vch]->fir_high_frequency,
                                                id_vch)) < 0)
               return RLOG(result);
         }
      }
      gb_virtual_channel[id_vch]->fir_update = 0;
//      UT_ClearMemory();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ReloadSamplingFrequency (int id_vch)
{
int i, result, n_hw_gates, n_sw_gates, data;//i, n_samples
int start = UT_Acquiring();
vector<float> hw_gate_start, sw_gate_start;
vector<float> hw_gate_width, sw_gate_width;
float data_float;

	UT_StopAcquisitionProcess();
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   // Guarda la configuración de las puertas SW y HW
   n_hw_gates = UT_RangeHWGatesNumber();
   hw_gate_start.resize(n_hw_gates);
   hw_gate_width.resize(n_hw_gates);
   for (i=0; i<n_hw_gates; i++)
   {
      hw_gate_start[i] = UT_GetHWGateStartTime(i, id_vch);
      hw_gate_width[i] = UT_GetHWGateWidthTime(i, id_vch);
   }
   n_sw_gates = UT_RangeSWGatesNumber();
   sw_gate_start.resize(n_hw_gates);
   sw_gate_width.resize(n_hw_gates);
   for (i=0; i<n_sw_gates; i++)
   {
      sw_gate_start[i] = UT_GetSWGateStartTime(i, id_vch);
      sw_gate_width[i] = UT_GetSWGateWidthTime(i, id_vch);
   }

	if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) data = gb_virtual_channel[id_vch]->cfg_.alog_down_sampling_frequency;
   else data = gb_virtual_channel[id_vch]->cfg_.down_sampling_frequency;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetSamplingFreq(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetSamplingFrequency(data, id_vch)) < 0) return RLOG(result);
   }

   // RE-configura el filtro
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {
      gb_virtual_channel[id_vch]->cfg_.alog_down_sampling_frequency = data;
      if (gb_virtual_channel[id_vch]->cfg_.alog_fir_enable)
      {
         gb_virtual_channel[id_vch]->fir_update = 1;
         if ((result = UT_SetHWRFFilter ( gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency,
                                          gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency,
                                          id_vch)) < 0)
            {RLOG(result);}
      }
   }
   else
   {
      gb_virtual_channel[id_vch]->cfg_.down_sampling_frequency = data;
      if (gb_virtual_channel[id_vch]->fir_enable)
      {
         gb_virtual_channel[id_vch]->fir_update = 1;
         if ((result = UT_SetHWRFFilter ( gb_virtual_channel[id_vch]->fir_low_frequency,
                                          gb_virtual_channel[id_vch]->fir_high_frequency,
                                          id_vch)) < 0)
            {RLOG(result);}
      }
   }

   // RE-configura el rango de adquisición
   if ((data_float = UT_SetAcqTime(gb_virtual_channel[id_vch]->acq_time, id_vch)) < 0)
   	{RLOG((int)data_float);}

   // RE-configura las puertas
   for (i=0; i<n_hw_gates; i++)
   {
      if ((result = UT_SetHWGateStartTime(i, hw_gate_start[i], id_vch)) < 0)
      	{RLOG(result);}
      if ((result = UT_SetHWGateWidthTime(i, hw_gate_width[i], id_vch)) < 0)
      	{RLOG(result);}
   }
   for (i=0; i<n_sw_gates; i++)
   {
      if ((result = UT_SetSWGateStartTime(i, sw_gate_start[i], id_vch)) < 0)
      	{RLOG(result);}
      if ((result = UT_SetSWGateWidthTime(i, sw_gate_width[i], id_vch)) < 0)
      	{RLOG(result);}
   }

   //if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();

   if (start) UT_Start();//-1);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el modo de adquisicón de la señal.

 @param[in] data  Modo de adquisición de la señal.
                  1 -> VIDEO, modo de adquisición de la señal en envolvente.
                  0 -> RF, modo de adquisición de la señal en radiofrecuencia.
                  2 -> Full Rectified.
                  3 -> Half Positive Rectified.
                  4 -> Half Negative Rectified.

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_ReloadAcqMode (int id_vch)
{
int data, result;
bool locked = UT_AcquisitionProcessIsLocked();

try
{
   if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);

   if (!locked) UT_AcquisitionProcessLocked(true);

   //if (gb_virtual_channel[id_vch]->cfg_.rectified > 1) data = 0;
   //else data = gb_virtual_channel[id_vch]->cfg_.acq_mode;

   if ( gb_virtual_channel[id_vch]->cfg_.rectified > 1 || 
        (gb_virtual_channel[id_vch]->cfg_.wavelet_enabled && gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert) ||
        gb_virtual_channel[id_vch]->cfg_.sw_hilbert) 
       data = 0;
   else data = gb_virtual_channel[id_vch]->cfg_.acq_mode;

   if ((result = DSC_SetAcqMode(data, id_vch)) < 0)
   {
      if (gb_process_acq_scan != NULL) gb_process_acq_scan->Locked(false);
      return RLOG(result);
   }

   if ((result = UT_PRG()) < 0)
   {
      if (gb_process_acq_scan != NULL) gb_process_acq_scan->Locked(false);
      return RLOG(result);
   }
}
__finally
{
   if (!locked) UT_AcquisitionProcessLocked(false);
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura el filtro digital pasa-banda de la señal del canal 'id_vch'.

 @param[in] low_frequency  (MHz) Frecuencia inferior del filtro.
                           - Equipo Ethernet DifraScope:
                           Rango -> [0 MHz .. 30 MHz], en pasos de 0.01 MHz
                           - Equipo USB UltraScope:
                           Rango -> [0 MHz .. 40 MHz], en pasos de 0.01 MHz
                           Ver \c UT_RangeMinRFFilter() y \c UT_RangeMaxRFFilter()

 @param[in] high_frequency (MHz) Frecuencia inferior del filtro.
                           - Equipo Ethernet DifraScope:
                           Rango -> [0 MHz .. 30 MHz], en pasos de 0.01 MHz
                           - Equipo USB UltraScope:
                           Rango -> [0 MHz .. 40 MHz], en pasos de 0.01 MHz
                           Ver \c UT_RangeMinRFFilter() y \c UT_RangeMaxRFFilter()

 @param[in] id_vch             Identificador del canal.
                           Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
									Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetSWRFFilter (float low_frequency, float high_frequency, int id_vch)
{
int result;
float data_min = UT_RangeMinRFFilter();
float data_max = UT_RangeMaxRFFilter();

   if (gb_hw_type == HW_TYPE_ULTRASCOPE) return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
	if (low_frequency < data_min || low_frequency > data_max)
   	return ELOG(charEUT_RANGE,EUT_RANGE);
	if (high_frequency < data_min || high_frequency > data_max)
   	return ELOG(charEUT_RANGE,EUT_RANGE);

	if (!gb_virtual_channel[id_vch]->sw_fir_enable)
	{
		gb_virtual_channel[id_vch]->sw_fir_low_frequency = low_frequency;
		gb_virtual_channel[id_vch]->sw_fir_high_frequency = high_frequency;
	}

   else if (   gb_virtual_channel[id_vch]->sw_fir_low_frequency != low_frequency ||
               gb_virtual_channel[id_vch]->sw_fir_high_frequency != high_frequency ||
               gb_virtual_channel[id_vch]->sw_fir_update)
	{
      if (gb_virtual_channel[id_vch]->sw_fir_enable)
      {
         if ((result = DSC_SetSWRFFilter(low_frequency, high_frequency, id_vch)) < 0)
            return RLOG(result);
      }
      gb_virtual_channel[id_vch]->sw_fir_low_frequency = low_frequency;
      gb_virtual_channel[id_vch]->sw_fir_high_frequency = high_frequency;
      gb_virtual_channel[id_vch]->sw_fir_update = 0;
   }
   //if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el filtro digital de la señal del canal 'id_vch'.

 @param[in] data  0 -> El filtro digital de la señal está deshabilitado, es el filtro unidad.
                  1 -> El filtro digital de la señal está habilitado, las frecuiencias de corte
                       son las configuradas con la función UT_SetHWRFFilter().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
                        Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetWaveletEnable(int data, int id_vch)
{
    int result, g;
    float thr_value;
    bool locked = UT_AcquisitionProcessIsLocked();

    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
        return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

    if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled()) == data) return EUT_NONE;

    if (!locked) UT_AcquisitionProcessLocked(true);
    try
    {
        if ((result = gb_virtual_channel[id_vch]->SET_WaveletEnabled(data)) < 0) return RLOG(result);
    }
    __finally
    {
        if (!locked) UT_AcquisitionProcessLocked(false);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el filtro digital de la señal del canal 'id_vch'.

 @param[in] data  0 -> El filtro digital de la señal está deshabilitado, es el filtro unidad.
                  1 -> El filtro digital de la señal está habilitado, las frecuiencias de corte
                       son las configuradas con la función UT_SetHWRFFilter().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetHWRFFilterEnable (int data, int id_vch)
{
int result;
float low, high;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
	if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   //if (UT_ALOG_GetEnabled(id_vch) == 1) return ELOG(charEUT_AmplifierType, EUT_AmplifierType)

   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
   {
      low = gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency;
      high = gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency;
   }
   else
   {
      low = gb_virtual_channel[id_vch]->fir_low_frequency;
      high = gb_virtual_channel[id_vch]->fir_high_frequency;
   }

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetRFFilterEnable(data, id_vch)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if (data)
      {
         if ((result = DSC_SetHWRFFilter (low, high, id_vch)) < 0)
            return RLOG(result);
      }
      else
      {
         if ((result = DSC_SetHWRFUnitFilter(id_vch)) < 0) return RLOG(result);
      }
//      UT_ClearMemory();
   }
   gb_virtual_channel[id_vch]->fir_update = 0;
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) gb_virtual_channel[id_vch]->cfg_.alog_fir_enable = data;
	else gb_virtual_channel[id_vch]->fir_enable = data;
	gb_virtual_channel[id_vch]->sw_fir_enable = 0;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Habilita o deshabilita el filtro digital de la señal del canal 'id_vch'.

 @param[in] data  0 -> El filtro digital de la señal está deshabilitado, es el filtro unidad.
                  1 -> El filtro digital de la señal está habilitado, las frecuiencias de corte
                       son las configuradas con la función UT_SetRFFilter().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetSWRFFilterEnable (int data, int id_vch)
{
int result;

//	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
	if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);

   if (data)
   {
      if ((result = DSC_SetSWRFFilter (   gb_virtual_channel[id_vch]->sw_fir_low_frequency,
                                          gb_virtual_channel[id_vch]->sw_fir_high_frequency,
                                          id_vch)) < 0)
         return RLOG(result);
   }
   else
   {
      if ((result = DSC_SetSWRFUnitFilter(id_vch)) < 0) return RLOG(result);
   }
   gb_virtual_channel[id_vch]->sw_fir_update = 0;
	gb_virtual_channel[id_vch]->sw_fir_enable = data;
   UT_SetEnabled_FIR(data, id_vch);
   //if (gb_virtual_channel[id_vch]->buffer_hwut_ != NULL) gb_virtual_channel[id_vch]->buffer_hwut_->DSP_UpdateConfig();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetConfig (void)
{
int i, j, data_int, result, g, n_samples, samples_gate;
float data_float = 0;
bool fin;
int reg = 0, max_signal, amplifier_type;

try
{
    if (gb_hw_type == HW_TYPE_DIFRASCOPE)
    {
        if ((result = HW_SetConfig()) < 0) {RLOG(result);}

        for (i = 0; i < hw_ch.size() && i < gb_ut_cfg.virtual_channel.size(); i++)
        {
            if (gb_ut_cfg.virtual_channel[i] != NULL)
            {
                for (j = 0; j < DSCHW_N_GATES; j++)
                {
                    if ((data_int = DSC_GetStartGate(j, i)) < 0) return RLOG(data_int);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].start_sample = data_int;
                    if ((data_float = gb_ut_cfg.virtual_channel[i]->SamplesToTime_HWGate(data_int)) < 0) return (int)RLOG(data_float);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].start_time = data_float;
                    if ((data_float = gb_ut_cfg.virtual_channel[i]->TimeToDistance(data_float)) < 0) return (int)RLOG(data_float);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].start_distance = data_float;

                    if ((data_int = DSC_GetGateWidthSamples(j, i)) < 0) return RLOG(data_int);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].width_sample = data_int;
                    if ((data_float = gb_ut_cfg.virtual_channel[i]->SamplesToTime_HWGate(data_int)) < 0) return (int)RLOG(data_float);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].width_time = data_float;
                    if ((data_float = gb_ut_cfg.virtual_channel[i]->TimeToDistance(data_float)) < 0) return(int)RLOG(data_float);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].width_distance = data_float;
    
                    if ((data_int = DSC_GetThresholdGate(j, i)) < -50) return RLOG(data_int);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].threshold_ad = data_int;

                    if ((data_int = DSC_GetGateType(j, i)) < 0) return RLOG(data_int);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].type = data_int;
        
                    if ((data_int = DSC_GetGateEnable(j, i)) < 0) return RLOG(data_int);
                    gb_ut_cfg.virtual_channel[i]->cfg_.hw_gate[j].enable = data_int;
                }
            }
        }
    }
	else return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
    gb_prf = DSC_GetPRF();

    // Canales Virtuales
    if ((result = UT_LoadUTVirtualChannels()) < 0) return RLOG(result);
    UT_LoadHWVirtualChannels();

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        for (g = 0; g < DSCHW_N_GATES; g++)
        {
            if ((result = DSC_GetGateEnable(g, i)) < 0) return RLOG(result);
            gb_virtual_channel[i]->cfg_.hw_gate[g].enable = result;

            if ((result = DSC_GetGateType(g, i)) < 0) return RLOG(result);
            gb_virtual_channel[i]->cfg_.hw_gate[g].type = result;

            if ((n_samples = DSC_GetAScanDataNumber(i)) < 0) return RLOG(n_samples);
            if ((samples_gate = DSC_GetStartSampleGate(g, i)) < 0) return RLOG(samples_gate);
            gb_virtual_channel[i]->cfg_.hw_gate[g].start_distance = samples_gate * gb_virtual_channel[i]->acq_distance / n_samples;
            gb_virtual_channel[i]->cfg_.hw_gate[g].start_time = samples_gate * gb_virtual_channel[i]->acq_time / n_samples;

            if ((samples_gate = DSC_GetGateWidthSamples(g, i)) < 0) return RLOG(samples_gate);
            gb_virtual_channel[i]->cfg_.hw_gate[g].width_distance = samples_gate * gb_virtual_channel[i]->acq_distance / n_samples;
            gb_virtual_channel[i]->cfg_.hw_gate[g].width_time = samples_gate * gb_virtual_channel[i]->acq_time / n_samples;
        }
        if (i < hw_ch.size() && hw_ch[i]->MISC_CHANNEL->VID_RF() == 1) gb_virtual_channel[i]->cfg_.hw_hilbert = true;
        else gb_virtual_channel[i]->cfg_.hw_hilbert = true;
    }

    gb_encoder_trigger = gb_ut_cfg.encoder_trigger;
    gb_encoder_auxiliar_type = gb_ut_cfg.encoder_auxiliar_type;
    gb_encoder_auxiliar = gb_ut_cfg.encoder_auxiliar;
    gb_encoder_index_auxiliar = gb_ut_cfg.encoder_index_auxiliar;
    gb_auxiliar_scan_enabled = gb_ut_cfg.auxiliar_scan_enabled;
    if (gb_encoder_trigger >= UT_RangeEncodersNumber()) gb_encoder_trigger = 0;
    if (gb_encoder_auxiliar >= UT_RangeEncodersNumber() || gb_encoder_auxiliar == gb_encoder_trigger)
    {
        for (i=0,fin=false; !fin && i<UT_RangeEncodersNumber(); i++)
        {
            if (i != gb_encoder_trigger)
            {
                gb_encoder_auxiliar = i;
                fin = true;
            }
        }
    }

    //n_encoder = (int)gb_ut_cfg.encoder_sign.size();
    //if (n_encoder != gb_ut_cfg.encoder_steps_mm.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_scan_length.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_scan_resolution.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_scan_resolution_steps.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_index_steps_rev.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_index_scan_length.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_index_scan_resolution.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder != gb_ut_cfg.encoder_index_scan_resolution_steps.size()) {ELOG(charEUT_ENCODER,EUT_ENCODER);}
    //if (n_encoder > 0)
    {
        if (gb_ut_cfg.encoder_sign.size() > 0) gb_encoder_sign.assign(gb_ut_cfg.encoder_sign.begin(), gb_ut_cfg.encoder_sign.end());
        if (gb_ut_cfg.encoder_steps_mm.size() > 0) gb_encoder_steps_mm.assign(gb_ut_cfg.encoder_steps_mm.begin(), gb_ut_cfg.encoder_steps_mm.end());
        if (gb_ut_cfg.encoder_scan_length.size() > 0) gb_encoder_scan_length.assign(gb_ut_cfg.encoder_scan_length.begin(), gb_ut_cfg.encoder_scan_length.end());
        if (gb_ut_cfg.encoder_scan_resolution.size() > 0) gb_encoder_scan_resolution.assign(gb_ut_cfg.encoder_scan_resolution.begin(), gb_ut_cfg.encoder_scan_resolution.end());
        if (gb_ut_cfg.encoder_scan_resolution_steps.size() > 0) gb_encoder_scan_resolution_steps.assign(gb_ut_cfg.encoder_scan_resolution_steps.begin(), gb_ut_cfg.encoder_scan_resolution_steps.end());
        if (gb_ut_cfg.encoder_index_steps_rev.size() > 0) gb_encoder_index_steps_rev.assign(gb_ut_cfg.encoder_index_steps_rev.begin(), gb_ut_cfg.encoder_index_steps_rev.end());
        if (gb_ut_cfg.encoder_index_scan_length.size() > 0) gb_encoder_index_scan_length.assign(gb_ut_cfg.encoder_index_scan_length.begin(), gb_ut_cfg.encoder_index_scan_length.end());
        if (gb_ut_cfg.encoder_index_scan_resolution.size() > 0) gb_encoder_index_scan_resolution.assign(gb_ut_cfg.encoder_index_scan_resolution.begin(), gb_ut_cfg.encoder_index_scan_resolution.end());
        if (gb_ut_cfg.encoder_index_scan_resolution_steps.size() > 0) gb_encoder_index_scan_resolution_steps.assign(gb_ut_cfg.encoder_index_scan_resolution_steps.begin(), gb_ut_cfg.encoder_index_scan_resolution_steps.end());
    }

    // Scan lines view
	gb_scan_lines_view = gb_ut_cfg.scan_lines_view;

    // Trigger source
	gb_trigger_source = 0;

    // Software scan time
	gb_scan_time = gb_ut_cfg.scan_time;
    if (gb_scan_time <= 0) gb_scan_time = 1;

    // Scan Carriage Return
    UT_SetScanCarriageReturn(gb_ut_cfg.carriage_return ? 1 : 0);

    // Scan Start left
    UT_SetScanStartLeft(gb_ut_cfg.start_left ? 1 : 0);

    // Scan Start Up
    UT_SetScanStartUp(gb_ut_cfg.start_up ? 1 : 0);

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        if ((result = UT_SetAcqMode(gb_virtual_channel[i]->cfg_.acq_mode, i)) < 0) { RLOG(result); }
        if ((amplifier_type = cfg_hw->GetAmplifierType(gb_virtual_channel[i]->cfg_.rx)) > 0)
        {
            if (amplifier_type == HWCFG_AmplifierType_LOGARITHMIC || gb_virtual_channel[i]->cfg_.alog_enabled) UT_ALOG_Enabled(1, i);
            else UT_ALOG_Enabled(0, i);
        }
        else UT_ALOG_Enabled(0, i);

        for (g = 0; g < DSCHW_N_GATES; g++)
        {
            data_float = 0;
            data_int = DSC_GetThresholdGate(g, i);
            if (gb_virtual_channel[i]->cfg_.alog_enabled) data_float = (float)data_int / (float)10;
            else
            {
                if (gb_virtual_channel[i]->cfg_.acq_mode > 1) data_int *= 2;
                if ((max_signal = gb_virtual_channel[i]->RangeMaxSignalAmplitude_HWGate()) != 0)
                {
                    if (gb_virtual_channel[i]->cfg_.acq_mode != 0) data_float = (float)data_int * (float)100. / (float)max_signal;
                    else data_float = (float)data_int * (float)50. / (float)max_signal;
                }
            }
            gb_virtual_channel[i]->cfg_.hw_gate[g].threshold = data_float;
            gb_virtual_channel[i]->cfg_.hw_gate[g].threshold_ad = (short int)data_int;
        }

        for (g = 0; g < SW_N_GATES; g++)
        {
            gb_virtual_channel[i]->cfg_.sw_gate[g].start_sample = gb_virtual_channel[i]->DistanceToSamples_AScan(gb_virtual_channel[i]->cfg_.sw_gate[g].start_distance);
            gb_virtual_channel[i]->cfg_.sw_gate[g].width_sample = gb_virtual_channel[i]->DistanceToSamples_AScan(gb_virtual_channel[i]->cfg_.sw_gate[g].width_distance);
            gb_virtual_channel[i]->cfg_.sw_gate[g].threshold_ad = gb_virtual_channel[i]->ValueToADData(gb_virtual_channel[i]->cfg_.sw_gate[g].threshold);
        }
    }

    if ((result = UT_PRG()) < 0) return RLOG(result);
}
__finally
{
    UT_ClearConfigData();
    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        if (UT_CheckAcqTime(i, &data_int) == 0)
        {
            switch (data_int)
            {
            case UT_MAX_SAMPLES_CODE_LIMIT_VID: UT_SetAcqMode(2, i); break;
            case UT_MAX_SAMPLES_CODE_LIMIT_AVR:
            case UT_MAX_SAMPLES_CODE_LIMIT_EMI: UT_SetProcessingType(0, 2, i); break;
            case UT_MAX_SAMPLES_CODE_LIMIT_SF: UT_SetSamplingFrequency(4, i); break;
            }
        }
    }
}
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAutoSamplingFrequency (int data, int id_vch)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   gb_auto_sampling_frequency = data;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);

   if ((result = UT_AutoSamplingFrequency(gb_virtual_channel[id_vch]->probe_frequency)) < 0)
      return RLOG(result);

   if (data == 1)
   {
      if ((result = UT_SetSamplingFrequency(result, id_vch)) < 0)
         return RLOG(result);
   }

   gb_virtual_channel[id_vch]->auto_sampling_frequency = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Configura la amplitud del pulso de excitación de alta tensión.

 @param[in] data  Valor de la tensión del pulso de excitación.
                  data = 0  -> Amplitud = -20 V
                  data = 1  -> Amplitud = -30 V
                  data = 2  -> Amplitud = -50 V
                  data = 3  -> Amplitud = -75 V
                  data = 4  -> Amplitud = -100 V
                  data = 5  -> Amplitud = -125 V
                  data = 6  -> Amplitud = -150 V
                  data = 7  -> Amplitud = -200 V
                  data = 8  -> Amplitud = -250 V
                  data = 9  -> Amplitud = -300 V
                  data = 10 -> Amplitud = -350 V
                  data = 11 -> Amplitud = -400 V        
 
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_SetPulseAmplitude (int data)
{
int result;
//int acquiring = UT_Acquiring();

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   //if (acquiring == 1) UT_StopAcquisitionProcess();

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetPulseAmplitude(data, 0)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_SetPulseAmplitude(data)) < 0) return RLOG(result);
   }
   //if (acquiring == 1) UT_Start();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderStepTableEnabled(unsigned short index_sel, unsigned short encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned short reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
{
    int result;

    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);

    if ((result = DSC_SetEncoderTableEnabled(index_sel, encoder_sel, index_offset, index_start, index_end, index_interval, reset_encoder_enabled, filter_encoder_value, log_enabled)) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderStepTableDisabled(void)
{
    int result;

    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);

    if ((result = DSC_SetEncoderStepTableDisabled()) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEncoderStepTable(short* table_encoder_steps, short* table_start_lines, unsigned short n_data)
{
    int result;

    if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);

    if ((result = DSC_SetEncoderStepTable(table_encoder_steps, table_start_lines, n_data)) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetReject (float data, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
int result;

      if ((result = USC_SetReject(data)) < 0)
         return RLOG(result);
#endif
   }
   gb_virtual_channel[id_vch]->reject = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetPCSVirtualChannel (float data, int id_vch)
{
//int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware())
      return ELOG(charEUT_FunctionNotAvailable, EUT_FunctionNotAvailable);
   gb_virtual_channel[id_vch]->pcs = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetHWVirtualChannels (void)
{
int result;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   {
      if ((result = UT_LoadHWVirtualChannels()) < 0) return RLOG(result);
      return RLOG(UT_PRG());
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetTXRXVirtualChannel (int tx, int rx, int pe_tr, int id_vch)
{
int result;

try
{
   if ((result = UT_LoadTXRXVirtualChannel(tx, rx, pe_tr, id_vch)) < 0) return RLOG(result);
   if ((result = UT_SetHWVirtualChannels()) < 0) return RLOG(result);
}
catch (exception& e)
{
   EeLOG(&e);
   throw exception(e.what());
}
catch (...)
{
   NEELOG();
   throw;
}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetThickness (float data, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   gb_virtual_channel[id_vch]->thickness = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetConnectTimeout (int timeout, int retry)
{
   if (timeout < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (timeout > DSC_CONNECT_TIMEOUT_MAX) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (retry < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (retry > DSC_CONNECT_RETRY_MAX) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_connect_timeout = timeout;
   gb_connect_retry = retry;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetCommunicationTimeout (int timeout)
{
   if (timeout < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (timeout > DSC_CONNECT_TIMEOUT_MAX) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_eth_comm_timeout = timeout;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetNoHardware (int data)
{
   if (data < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_no_hw = data;
#if !defined(_MSC_VER)
   usc_gb_no_hw = data;
#endif
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
0 --> Difrascope
1 --> Ultrascope
*/
// -----------------------------------------------------------------------------
int UT_SetHardwareType (int data)
{
   if (data < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_hw_type = data;
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      UT_SetADBits(USC_SIZE_BITS_DATA_ACQ);
#endif
   }
   else UT_SetADBits(DSC_SIZE_BITS_DATA_ACQ);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetGlobalRegisterToFile (int data)
{
   if (data < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_register_to_file_gb = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetChannelRegisterToFile (int data)
{
   if (data < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_register_to_file_ch = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetFIRCoefficientsToFile (int data)
{
   if (data < 0) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (data > 1) return ELOG(charEUT_RANGE,EUT_RANGE);
   gb_register_to_file_fir = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
KHz
*/
// -----------------------------------------------------------------------------
int UT_SetHWRFFilterLimitLow (int data)
{
int result = EUT_NONE;
   
   DSC_SetHWRFFilterLimitLow(data);
#if !defined(_MSC_VER)
   USC_SetRFFilterLimitLow(data);
#endif
   return result;
}
// -----------------------------------------------------------------------------
/**
KHz
*/
// -----------------------------------------------------------------------------
int UT_SetStatistics (int data)
{
   gb_statistics = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
seg
*/
// -----------------------------------------------------------------------------
int UT_SetTimeoutSWRunWait (int data)
{
   gb_timeout_sw_run_wait = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
Hz
*/
// -----------------------------------------------------------------------------
int UT_SetSwPRF (int data)
{
   gb_scan_time = Round32((float)1000. / data);
   if (gb_scan_time <= 0) gb_scan_time = 1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ResetBandwidthSystem (void)
{
#if !defined(_MSC_VER)
   USC_SetLowFrequencySystem();
#endif
   DSC_ResetBandwidthSystem();
   //BufDSP_SetLowFrequencySystem();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetLowFrequencySystem(void)
{
#if !defined(_MSC_VER)
   USC_SetLowFrequencySystem();
#endif
   DSC_SetLowFrequencySystem();
   //BufDSP_SetLowFrequencySystem();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetStandardFrequencySystem (void)
{
#if !defined(_MSC_VER)
   USC_SetStandardFrequencySystem();
#endif
   DSC_SetStandardFrequencySystem();
   //BufDSP_SetStandardFrequencySystem();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectAcquisitionData_AScan (bool data)
{
int i;

   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         gb_virtual_channel[i]->buffer_hwut_->SelectAcquisitionData_AScan(data);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_HWCircularBuffer (bool data)
{
   if (gb_buffer_hw != NULL) gb_buffer_hw->SelectLogData_HWCircularBuffer(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_AcqBufferCounter (bool data)
{
   if (gb_buffer_hw != NULL) gb_buffer_hw->SelectLogData_AcqBufferCounter(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_AcqEncoder (bool data)
{
   gb_log_acq_encoder = data;
//   if (gb_buffer_hw != NULL) gb_buffer_hw->SelectLogData_AcqEncoder(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_AcqBufferSize (bool data)
{
   if (gb_buffer_hw != NULL) gb_buffer_hw->SelectLogData_AcqBufferSize(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_AcqBufferNumber (bool data)
{
   if (gb_buffer_hw != NULL) gb_buffer_hw->SelectLogData_AcqBufferNumber(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSelectLogData_GetBufferCounter (bool data)
{
   if (gb_buffer_acq != NULL) gb_buffer_acq->SelectLogData_GetBufferCounter(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetFFTGateFrequency(float start_gate, float width_gate, int id_vch)
{
   if (id_vch < 0)
   {
      //for (i=0; i<gb_buffer_scan_dsp.size(); i++)
      //{
      //    if (gb_buffer_scan_dsp[i] != NULL)
      //    {
      //       if ((result = gb_buffer_scan_dsp[i]->SetFFTGateFrequency(start_gate, width_gate)) < 0)
      //         {RLOG(result);}
      //    }
      //}
      return EUT_NONE;
   }
   else
   {
      //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
      //   return gb_buffer_scan_dsp[id_vch]->SetFFTGateFrequency(start_gate, width_gate);
      //else 
      return ELOG(charEUT_CH, EUT_CH);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetFFTGatePoint(unsigned int start_gate, unsigned int width_gate, int id_vch)
{
   if (id_vch < 0)
   {
      //for (i=0; i<gb_buffer_scan_dsp.size(); i++)
      //{
      //   if (gb_buffer_scan_dsp[i] != NULL)
      //   {
      //      if ((result = gb_buffer_scan_dsp[i]->SetFFTGatePoint(start_gate, width_gate)) < 0)
      //         {RLOG(result);}
      //   }
      //}
      return EUT_NONE;
   }
   else
   {
      //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
      //   return gb_buffer_scan_dsp[id_vch]->SetFFTGatePoint(start_gate, width_gate);
      //else 
      return ELOG(charEUT_CH, EUT_CH);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetFFTSignalType(int data, int id_vch)
{
   //if (id_vch < 0)
   //{
   //   for (i=0; i<gb_buffer_scan_dsp.size(); i++)
   //   {
   //      if (gb_buffer_scan_dsp[i] != NULL)
   //      {
   //         if ((result = gb_buffer_scan_dsp[i]->SetFFTSignalType(data)) < 0)
   //            {RLOG(result);}
   //      }
   //   }
   //   return EUT_NONE;
   //}
   //else
   //{
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //      return gb_buffer_scan_dsp[id_vch]->SetFFTSignalType(data);
   //   else return ELOG(charEUT_CH, EUT_CH);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEnabled_FFT(int data, int id_vch)
{
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE, EUT_RANGE);
   gb_fft_enabled = data;
   //if (id_vch < 0)
   //{
   //   for (i=0; i<gb_buffer_scan_dsp.size(); i++)
   //   {
   //      if (gb_buffer_scan_dsp[i] != NULL)
   //         gb_buffer_scan_dsp[i]->Enabled_FFT(data == 1);
   //   }
   //   return EUT_NONE;
   //}
   //else
   //{
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   {
   //      gb_buffer_scan_dsp[id_vch]->Enabled_FFT(data == 1);
   //      return EUT_NONE;
   //   }
   //   else return ELOG(charEUT_CH, EUT_CH);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEnabled_FIR(int data, int id_vch)
{
   if (data < 0 || data > 1) return ELOG(charEUT_RANGE, EUT_RANGE);
   //if (id_vch < 0)
   //{
   //   for (i=0; i<gb_buffer_scan_dsp.size(); i++)
   //   {
   //      if (gb_buffer_scan_dsp[i] != NULL)
   //         gb_buffer_scan_dsp[i]->Enabled_FIR(data == 1);
   //   }
   //   return EUT_NONE;
   //}
   //else
   //{
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   {
   //      gb_buffer_scan_dsp[id_vch]->Enabled_FIR(data == 1);
   //      return EUT_NONE;
   //   }
   //   else return ELOG(charEUT_CH, EUT_CH);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetLogarithmicRepresentation(int data, int id_vch)
{
int result, g;
float thr_value;
bool locked = UT_AcquisitionProcessIsLocked();

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
      return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);
   if (UT_ALOG_GetEnabled(id_vch) == 1) return EUT_NONE;

   if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation()) == data) return EUT_NONE;

   if (!locked) UT_AcquisitionProcessLocked(true);
   try
   {
      if ((result = gb_virtual_channel[id_vch]->SET_LogarithmicRepresentation(data)) < 0) return RLOG(result);
      if (data == 1)
      {
          if ((result = UT_GetLogDynamicRange(&thr_value, id_vch)) < 0) return RLOG(result);
      }
      else
      {
          if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 0) thr_value = -50;
          else thr_value = 0;
      }

      for (g = 0; g < DSCHW_N_GATES; g++)
      {
         if ((result = UT_SetHWGateThresholdValue(g, thr_value, id_vch)) < 0) return RLOG(result);

         if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1 || // LOG: NONE
            gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 2) // FW: NONE
         {
            if ((result = DSC_SetGateEnable(g, 0, id_vch)) < 0) return RLOG(result);
         }
         else if ((result = DSC_SetGateEnable(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].enable, id_vch)) < 0) return RLOG(result);

         if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) // ALOG: MIN, MAX
         {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_alog, id_vch)) < 0) return RLOG(result);
         }
         else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 3) // +HW: MAX,EDGEp
         {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwp, id_vch)) < 0) return RLOG(result);
         }
         else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 4) // -HW
         {
            if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_hwn, id_vch)) < 0) return RLOG(result);
         }
         else if ((result = UT_SetHWGateType(g, gb_virtual_channel[id_vch]->cfg_.hw_gate[g].type_rf_vid, id_vch)) < 0) return RLOG(result);
      }
      for (g = 0; g < SW_N_GATES; g++)
      {
         if ((result = UT_SetSWGateThresholdValue(g, thr_value, id_vch)) < 0) return RLOG(result);
      }
   }
   __finally
   {
      if (!locked) UT_AcquisitionProcessLocked(false);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAuxiliarEncoderEnabled(int data)
{
    //gb_auxiliar_scan_enabled = data;
    if (gb_buffer_acq != NULL) gb_buffer_acq->SetAuxiliarEncoderEnabled(data == 1);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAuxiliarAxisEnabled(int data)
{
    gb_auxiliar_scan_enabled = data;
    if (gb_buffer_acq != NULL) gb_buffer_acq->SetAuxiliarAxisEnabled(data == 1);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateCScan(int data, int id_vch)
{
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->SetSWGateCScan(data)) < 0)
   //      return RLOG(result);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetHWGateCScan(int data, int id_vch)
{
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->SetHWGateCScan(data)) < 0)
   //      return RLOG(result);
   //}
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetScanCarriageReturn(int data)
{
   if (gb_buffer_acq != NULL) gb_buffer_acq->SetScanCarriageReturn(data == 1);
   //gb_scan_planing_carriage_return = data == 1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetScanStartLeft(int data)
{
   if (gb_buffer_acq != NULL) gb_buffer_acq->SetScanStartLeft(data == 1);
   gb_scan_planing_start_left = data == 1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetScanStartUp(int data)
{
   if (gb_buffer_acq != NULL) gb_buffer_acq->SetScanStartUp(data == 1);
   gb_scan_planing_start_up = data == 1;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ResetAppEndScan(void)
{
   if (gb_buffer_acq != NULL)
      gb_buffer_acq->ResetAppEndScan();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetFileScanDataEnabled(int data)
{
   gb_fs_enabled = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetFileLogEnabled(int data)
{
   LOG_SetEnabledLastError(data);
   gb_fir_print_file = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetCHR3(int id_vch, int data)
{
int result, reg;

   if (UT_GetHardwareType() == HW_TYPE_ULTRASCOPE) return EUT_NONE;

   if (id_vch < (int)gb_virtual_channel.size())
   {
      reg = hw_ch[id_vch]->MISC_CHANNEL->RECV_CH();
      if (data == 0) reg &= 0x00000017;
      else reg |= 0x00000008;
      hw_gb.TRIG_STAT->CURRENT_PROG__SET_PROG(0);
   	if ((result = hw_ch[id_vch]->MISC_CHANNEL->RECV_CH(reg)) < 0)	return RLOG(result);
   }
   if ((result = UT_PRG()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetCHR4(int id_vch, int data)
{
int result, reg;

   if (UT_GetHardwareType() == HW_TYPE_ULTRASCOPE) return EUT_NONE;

   if (id_vch < (int)gb_virtual_channel.size())
   {
      reg = hw_ch[id_vch]->MISC_CHANNEL->RECV_CH();
      if (data == 0) reg &= 0x0000000F;
      else reg |= 0x00000010;
      hw_gb.TRIG_STAT->CURRENT_PROG__SET_PROG(0);
   	if ((result = hw_ch[id_vch]->MISC_CHANNEL->RECV_CH(reg)) < 0)	return RLOG(result);
   }
   if ((result = UT_PRG()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ICSA_SetHardwareConfiguration(void)
{
int result;
int n_ch = 4;

   if (cfg_hw == NULL) cfg_hw = new CCFG_HW();
   if (cfg_hw != NULL)
   {
      // Conectors Number
      if ((result = cfg_hw->SetConnectorsNumber(4)) < 0) return RLOG(result);

      // Amplifier Type
      if ((result = cfg_hw->SetConnectorAmplifierType(0, HWCFG_AmplifierType_LINEAR_LOGARITHMIC)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorAmplifierType(1, HWCFG_AmplifierType_LINEAR_LOGARITHMIC)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorAmplifierType(2, HWCFG_AmplifierType_LINEAR_LOGARITHMIC)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorAmplifierType(3, HWCFG_AmplifierType_LINEAR)) < 0) return RLOG(result);

      // Emitter Multiplexer Select
      if ((result = cfg_hw->SetConnectorEmitterMultiplexerSelect(0, 0x00)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorEmitterMultiplexerSelect(1, 0x01)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorEmitterMultiplexerSelect(2, 0x02)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorEmitterMultiplexerSelect(3, 0x03)) < 0) return RLOG(result);

      // Receiver Multiplexer Select
      if ((result = cfg_hw->SetConnectorLOGReceiverMultiplexerSelect(0, 0x08)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLOGReceiverMultiplexerSelect(1, 0x10)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLOGReceiverMultiplexerSelect(2, 0x18)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLINReceiverMultiplexerSelect(0, 0x00)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLINReceiverMultiplexerSelect(1, 0x01)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLINReceiverMultiplexerSelect(2, 0x02)) < 0) return RLOG(result);
      if ((result = cfg_hw->SetConnectorLINReceiverMultiplexerSelect(3, 0x03)) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetMinLinesToChangeDirection (unsigned long data)
{
int result = EUT_NONE;

   if (gb_buffer_acq != NULL) gb_buffer_acq->SetMinLinesToChangeDirection(data);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWFIRCoeffcientsNumber (int data)
{
   DSC_SW_FIR_COEF_NUM = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SaveAcqDataEnabled (int data, int miliseconds)
{
   gb_save_acq_data = data;
   gb_save_acq_data_time = miliseconds;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetFileLogPath (char *path)
{
char full_path[255];
int result = EUT_NONE;

   if ((result = FS_DirectoryExists(path, full_path, true)) < 0) return RLOG(result);
   if (result > 0) gb_log_file_path = AnsiString(full_path) + "\\";
   else return ELOG(charEUT_FILE, EUT_FILE);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetPulserPWidthFactor (float factor)
{
   gb_pulse_p_width_factor = factor;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetMaximumADValueEnabled (int data)
{
   gb_max_ad_value_enabled = data == 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetLeftShift(int data)
{
    int i;

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        if (gb_virtual_channel[i] != NULL)
            gb_virtual_channel[i]->BUFFER_SetLeftShift(data == 1);
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetImageFilter(int data)
{
   gb_image_filter = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateFirstLinked(int id_gate, int id_linked_gate, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_SetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetEMAFilter(int enabled, float factor, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_SetEMAFilter(enabled, factor)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSMAFilter(int enabled, int kernel, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_SetSMAFilter(enabled, kernel)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float  endAux, int id_gate, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->SWGateRangeListDistanceAdd(start, end, startTrg, endTrg, startAux, endAux, id_gate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SWGateRangeListClear(int id_gate, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->SWGateRangeListClear(id_gate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SWGateCreateRangeImage(int id_gate, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->SWGateRangeListCreateImage(id_gate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetSWGateRangeListEnabled(int data, int id_gate, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->SWGateRangeListEnabled(data == 1, id_gate);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentEnabled(int data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentEnabled(data == 1);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentThreshold(float data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentThreshold(data);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentStartDistance(float data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentStartDistance(data);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentStartTime(float data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentStartTime(data);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentEndDistance(float data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentEndDistance(data);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanAlignmentEndTime(float data, int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    gb_virtual_channel[id_vch]->SetAScanAlignmentEndTime(data);
    return EUT_NONE;
}