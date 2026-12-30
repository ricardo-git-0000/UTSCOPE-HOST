// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "apiut.h"
#include "apiut_dev.h"
#include "log.h"
#include "ut_get.h"
#include "ut_reg.h"
#include "ut_calc.h"
#include "c_buffer_hw.h"
#include "ut_calc.h"
#include "utils.h"
#include "ut_statistics.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif
#include "hwdsc.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "cfg_hw.h"
#include "hwdsc_comm.h"
#include "hwdsc_error_code.h"
#include "c_buffer_scan_hw_ut.h"
//#include "c_buffer_scan_hw_global.h"
#include "eth_global.h"
#include "ut_alog.h"
#include "buffer_data.h"
#include "ut_error_code.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S ------------------------
// =============================================================================

/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
int UT_GetADBits (void)
{
	return gb_ad_bits;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la ganancia configurada en un canal.
 Este parámetro se configura con la función \c UT_SetGain().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (dB) Ganancia del canal.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGain (int id_vch)
{
float result = 0;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetGain(id_vch)) < 0) return (float)RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_GetGain(id_vch)) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la ganancia configurada en un canal.
 Este parámetro se configura con la función \c UT_SetGain().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (dB) Ganancia del canal.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetGain (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->cfg_.gain_db;
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE) {return RLOG(USC_GetGain(id_vch));}
//   else {return RLOG(DSC_GetGain(id_vch));}
}
// -----------------------------------------------------------------------------
/**
 Devuelve el modo de adquisicón de la señal configurado en un canal.
 Este parámetro se configura con la función \c UT_SetAcqMode().
                  
 @param[in] id_vch Identificador del canal.
               Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
					Ver \c UT_InfoVirtualChannelsNumber().
                     
 @return 0 -> RF, modo de adquisición de la señal en radiofrecuencia.
 			1 -> VIDEO, modo de adquisición de la señal en envolvente.
			(Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetAcqMode (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_AcqMode();
   
 //  int result = 0;

	//if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
 //  if (id_vch < 0) id_vch = gb_selected_virtual_channel;
 //  if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
 //  if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return 0;
 //  if (gb_virtual_channel[id_vch]->cfg_.rectified > 1) return gb_virtual_channel[id_vch]->cfg_.rectified;
 //  if ((result = UT_GetHWAcqMode(id_vch)) < 0) return RLOG(result);
 //  return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el modo de adquisicón de la señal configurado en un canal.
 Este parámetro se configura con la función \c UT_SetAcqMode().

 @param[in] id_vch Identificador del canal.
               Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
					Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> RF, modo de adquisición de la señal en radiofrecuencia.
 			1 -> VIDEO, modo de adquisición de la señal en envolvente.
			(Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetHWAcqMode (int id_vch)
{
int result = 0;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetAcqMode(id_vch)) < 0) return RLOG(result);
      if (result == 0) {return 1;}
      else {return 0;}
#endif
   }
   else 
   {
      if ((result = DSC_GetAcqMode(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetVirtualChannelMode (int id_vch)
{
	//if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel.size() == 0) return 0;
   return gb_virtual_channel[id_vch]->cfg_.pe_tr;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el canal virtual seleccinado previamente por la función \c ST_SetSelectedVirtualChannel()

 @return Canal virtual actualmente seleccionado.\n
         Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetVirtualChannelName(char* name, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel.size() == 0) return ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel[id_vch]->cfg_.name == "" || gb_virtual_channel[id_vch]->cfg_.name == "Default")
   {
      if (gb_virtual_channel[id_vch]->cfg_.alog_enabled)
      {
         if (gb_virtual_channel[id_vch]->cfg_.rx == 0) sprintf(name, "Logarithmic (1 MHz)");
         else if (gb_virtual_channel[id_vch]->cfg_.rx == 1) sprintf(name, "Logarithmic (5 MHz)");
         else if (gb_virtual_channel[id_vch]->cfg_.rx == 2) sprintf(name, "Logarithmic (3 MHz)");
      }
      else sprintf(name, "Virtual Channel %d", id_vch);
   }
   else strcpy(name, gb_virtual_channel[id_vch]->cfg_.name.c_str());   
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor de configuración del atenuador en un canal.
 Este parámetro se configura con la función \c UT_SetAttenuator().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> El atenuador no está habilitado.
			1 -> Esta habilitado el atenuador de -20 dB.
			(Ver códigos de error).
*/
// -----------------------------------------------------------------------------
int UT_GetAttenuator (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetAttenuatorEnable(id_vch)) < 0) return RLOG(result);
#endif
   }
   else 
   {
      if ((result = DSC_GetAttenuator(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de muestras de la señal configurado para un canal.

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Número de muestras de a señal configurado en el canal.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetAScanDataNumber (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())
      return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetSamplesNum(id_vch)) < 0) return RLOG(result);
#endif
   }
   else 
   {
      if ((result = DSC_GetAScanDataNumber(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanLinesView (void)
{
   return gb_scan_lines_view;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UT_GetAcquisitionSize (void)
//{
//int result;
//
//   if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (gb_buffer_hw == NULL) return 0;
//   if ((result = gb_buffer_hw->ReadSwap()) > 0)
//   {
//      if (gb_statistics) n_img_wr.Add(result);
//   }
//   return gb_buffer_hw->AcquisitionDataSize();
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTotalSamplesNumber (void)
{
int i, result = 0;

	if (!gb_hw_opened)
		return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   for (i=0; i<gb_virtual_channel.size(); i++)
   	result += gb_virtual_channel[i]->acq_data->n_samples;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTriggerSource (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   return gb_trigger_source;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTriggerLevelEnable (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetTrigLevelEnable()) < 0) return RLOG(result);
#endif
   }
   else 
   {
      if ((result = DSC_GetTriggerLevelEnable(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetTriggerLevel (int id_vch)
{
float result = 0;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetTrigLevel()) < 0) return (float)RLOG(result);
#endif   
   }
   else 
   {
      if ((result = DSC_GetTriggerLevel(id_vch)) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de canales virtuales creados con la función \c UT_AddVirtualChannel().

 @return - Número de canales virtuales configurados.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetVirtualChannelsNumber (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   return (int)gb_virtual_channel.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetVirtualChannel (int ind, int *tx, int *rx, float *pcs)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (ind < 0) ind = gb_selected_virtual_channel;
	if (ind < 0 || ind >= gb_virtual_channel.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
	if (tx != NULL) *tx = gb_virtual_channel[ind]->cfg_.tx+1;
   if (rx != NULL) *rx = gb_virtual_channel[ind]->cfg_.rx+1;
	if (pcs != NULL) *pcs = gb_virtual_channel[ind]->pcs;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTXVirtualChannel (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
	if (id_vch < 0 || id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
	return gb_virtual_channel[id_vch]->cfg_.tx;//+1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetPCSVirtualChannel (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
	if (id_vch < 0 || id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_RANGE, EUT_RANGE);
	return gb_virtual_channel[id_vch]->pcs;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetRXVirtualChannel (int ind)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (ind < 0) ind = gb_selected_virtual_channel;
	if (ind < 0 || ind >= gb_virtual_channel.size()) return ELOG(charEUT_RANGE, EUT_RANGE);
	return gb_virtual_channel[ind]->cfg_.rx;//+1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UT_GetScanAuxiliarEnabled(void)
//{
//   return gb_auxiliar_scan_enabled;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderTrigger (void)
{
    return gb_encoder_trigger;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderValueAuxiliar (void)
{
    return gb_encoder_auxiliar;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderIndexAuxiliar (void)
{
    return gb_encoder_index_auxiliar;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderAuxiliarType (void)
{
    return gb_encoder_auxiliar_type;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetEncoderScanLength (int encoder)
{
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_scan_length.size())
      return (float)ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (gb_encoder_scan_length[encoder] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_length[encoder] = 100;
   }
	return gb_encoder_scan_length[encoder];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanLinesTrigger (void)
{	
   if (gb_encoder_trigger < 0 || gb_encoder_scan_length.size() <= gb_encoder_trigger || gb_encoder_scan_resolution.size() <= gb_encoder_trigger)
      return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

   if (gb_encoder_scan_resolution[gb_encoder_trigger] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_resolution[gb_encoder_trigger] = 1;
   }
   if (gb_encoder_scan_length[gb_encoder_trigger] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_length[gb_encoder_trigger] = 100;
   }
   return Round32(gb_encoder_scan_length[gb_encoder_trigger] / gb_encoder_scan_resolution[gb_encoder_trigger]) + 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanLinesAuxiliar (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);

   if (gb_encoder_index_auxiliar == 0)
   {
      if (  gb_encoder_auxiliar < 0 ||
            gb_encoder_scan_length.size() <= gb_encoder_auxiliar ||
            gb_encoder_scan_resolution.size() <= gb_encoder_auxiliar)
         return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_scan_resolution[gb_encoder_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_scan_resolution[gb_encoder_auxiliar] = 1;
      }
      if (gb_encoder_scan_length[gb_encoder_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_scan_length[gb_encoder_auxiliar] = 100;
      }

      if (gb_auxiliar_scan_enabled)
         return Round32(gb_encoder_scan_length[gb_encoder_auxiliar] / gb_encoder_scan_resolution[gb_encoder_auxiliar]) + 1;
      else return 1;
   }
   else
   {
      if (  gb_encoder_index_auxiliar < 0 ||
            gb_encoder_index_scan_length.size() <= gb_encoder_index_auxiliar ||
            gb_encoder_index_scan_resolution.size() <= gb_encoder_index_auxiliar)
         return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] = 1;
      }
      if (gb_encoder_index_scan_length[gb_encoder_index_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_index_scan_length[gb_encoder_index_auxiliar] = 100;
      }

      if (gb_auxiliar_scan_enabled)
         return Round32(gb_encoder_index_scan_length[gb_encoder_index_auxiliar] / gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar]) + 1;
      else return 1;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetScanLengthTrigger (void)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (gb_encoder_trigger < 0 || gb_encoder_scan_length.size() <= gb_encoder_trigger)
      return (float)ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

   if (gb_encoder_scan_length[gb_encoder_trigger] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_length[gb_encoder_trigger] = 100;
   }
   return gb_encoder_scan_length[gb_encoder_trigger];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetScanLengthAuxiliar (void)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (gb_encoder_auxiliar < 0 || gb_encoder_scan_length.size() <= gb_encoder_auxiliar)
      return (float)ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

   if (gb_encoder_scan_length[gb_encoder_auxiliar] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_length[gb_encoder_auxiliar] = 100;
   }
   return gb_encoder_scan_length[gb_encoder_auxiliar];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetEncoderScanResolution (int encoder)
{
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || gb_encoder_scan_resolution.size() <= encoder)
      return (float)ELOG(charEUT_ENCODER,EUT_ENCODER);

	if (gb_encoder_scan_resolution[encoder] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_resolution[encoder] = 1;
   }
	return gb_encoder_scan_resolution[encoder];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetScanResolutionTrigger (void)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (gb_encoder_trigger < 0 || gb_encoder_scan_resolution.size() <= gb_encoder_trigger)
      return (float)ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

   if (gb_encoder_scan_resolution[gb_encoder_trigger] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_resolution[gb_encoder_trigger] = 1;
   }
   return gb_encoder_scan_resolution[gb_encoder_trigger];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetScanResolutionAuxiliar (void)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);

	if (gb_encoder_auxiliar_type == 0)
   {
      if (gb_encoder_auxiliar < 0 || gb_encoder_scan_resolution.size() <= gb_encoder_auxiliar)
         return (float)ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_scan_resolution[gb_encoder_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_scan_resolution[gb_encoder_auxiliar] = 1;
      }
      return gb_encoder_scan_resolution[gb_encoder_auxiliar];
   }
   else
   {
      if (gb_encoder_index_auxiliar < 0 || gb_encoder_index_scan_resolution.size() <= gb_encoder_index_auxiliar)
         return (float)ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar] = 1;
      }
      return gb_encoder_index_scan_resolution[gb_encoder_index_auxiliar];
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanResolutionTriggerSteps (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (gb_encoder_trigger < 0 || gb_encoder_scan_resolution_steps.size() <= gb_encoder_trigger)
      return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

   if (gb_encoder_scan_resolution_steps[gb_encoder_trigger] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_resolution_steps[gb_encoder_trigger] = 1;
   }
   return gb_encoder_scan_resolution_steps[gb_encoder_trigger];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanResolutionAuxiliarSteps (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);

   if (gb_encoder_auxiliar_type == 0)
   {
      if (gb_encoder_auxiliar < 0 || gb_encoder_scan_resolution_steps.size() <= gb_encoder_auxiliar)
         return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_scan_resolution_steps[gb_encoder_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_scan_resolution_steps[gb_encoder_auxiliar] = 1;
      }
      return gb_encoder_scan_resolution_steps[gb_encoder_auxiliar];
   }
   else
   {
      if (gb_encoder_index_auxiliar < 0 || gb_encoder_index_scan_resolution_steps.size() <= gb_encoder_index_auxiliar)
         return ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);

      if (gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar] = 1;
      }
      return gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar];
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderScanResolutionSteps (int encoder)
{
   if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_scan_resolution_steps.size())
      return ELOG(charEUT_ENCODER,EUT_ENCODER);

   if (gb_encoder_scan_resolution_steps[encoder] <= 0)
   {
      ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
      gb_encoder_scan_resolution_steps[encoder] = 1;
   }
   return gb_encoder_scan_resolution_steps[encoder];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderAuxiliarScanResolutionSteps (void)
{
   if (gb_encoder_auxiliar_type == 0)
   {
      if (gb_encoder_auxiliar < 0 || gb_encoder_auxiliar >= gb_encoder_scan_resolution_steps.size())
         return ELOG(charEUT_ENCODER,EUT_ENCODER);

      if (gb_encoder_scan_resolution_steps[gb_encoder_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_scan_resolution_steps[gb_encoder_auxiliar] = 1;
      }
      return gb_encoder_scan_resolution_steps[gb_encoder_auxiliar];
   }
   else
   {
      if (gb_encoder_index_auxiliar < 0 || gb_encoder_index_auxiliar >= gb_encoder_index_scan_resolution_steps.size())
         return ELOG(charEUT_ENCODER,EUT_ENCODER);

      if (gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar] <= 0)
      {
         ELOG(charEUT_DataInconsistency,EUT_DataInconsistency);
         gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar] = 1;
      }
      return gb_encoder_index_scan_resolution_steps[gb_encoder_index_auxiliar];
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderTriggerSteps (int encoder)
{
int result = 0;

	if (encoder < 0) encoder = gb_encoder_trigger;
	if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetEncoderConfig()) < 0) return RLOG(result);
#endif   
   }
   else 
   {
      if ((result = DSC_GetEncoderTriggerSteps(encoder)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderCalibration (int encoder)
{
	if (encoder < 0) encoder = gb_encoder_trigger;
   if (encoder < 0 || encoder >= gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

   if (gb_encoder_steps_mm[encoder] <= 0)
   {
      ELOG(charEUT_ENCODER,EUT_ENCODER);
      gb_encoder_steps_mm[encoder] = 1;
   }
   return gb_encoder_steps_mm[encoder];
}
// -----------------------------------------------------------------------------
/**
 Devuelve el factor de reducción configurado para un canal.
 Este parámetro se configura con la función \c UT_SetReductionFactor()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Factor de reducción.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetReductionFactor (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetReductionFactor(id_vch)) < 0) return RLOG(result);
#endif   
   }
   else 
   {
      if ((result = DSC_GetReductionFactor(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor de la frecuencia PRF configurado en un canal.
 Este parámetro se configura con la función \c UT_SetPRF().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (Hz) Frecuencia de repetición de pulsos.
			- (Ver códigos de error).
*/
// -----------------------------------------------------------------------------
float UT_GetPRF (void)
{
float result = 0;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetPRF()) < 0) return (float)RLOG(result);
#endif   
   }
   else 
   {
      if ((result = DSC_GetPRF()) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la velocidad de propagación del sonido en material configurada para un canal.
 Este parámetro se configura con la función \c UT_SetMaterialVelocity()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (m/s) Velocidad de propagación del sonido en el material.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetMaterialVelocity (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->cfg_.material_velocity * (float)1000.;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetMaterial (char *data, int size_mem, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (data == NULL) return ELOG(charEUT_RANGE,EUT_RANGE);
#if defined(_MSC_VER)
   if (gb_virtual_channel[id_vch]->material.length() >= size_mem) return ELOG(charEUT_RANGE,EUT_RANGE);
#else
   if (gb_virtual_channel[id_vch]->material.Length() >= size_mem) return ELOG(charEUT_RANGE,EUT_RANGE);
#endif
   strcpy(data, gb_virtual_channel[id_vch]->material.c_str());
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetMaterialVelocityType (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->material_velocity_type;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tipo de procesamiento digital de la señal configurado para un canal.
 Este parámetro se configura con la función \c UT_SetProcessingType()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> No se realiza ningún procesamiento digital.
			1 -> Se realiza el promediado de la señal.
			2 -> Se realiza un filtrado EMI de la señal.
			(Ver códigos de error).
*/
// -----------------------------------------------------------------------------
int UT_GetProcessingType (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if (USC_GetEMIFilterEnable()) return 2;
      else if (USC_GetAverageEnable()) return 1;
      else return 0;
#endif   
   }
   else 
   {
      if ((result = DSC_GetProcessingType(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de señales que se utiliza para un tipo de procesamiento digital
 de la señal configurado en un canal.
 Este parámetro se configura con la función \c UT_SetProcessingType()

 @param[in] type  Tipo de procesamiento.
						1 -> Promediado.
						2 -> Filtro EMI.

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Número de señales utilizadas para realizar el procesamiento en cuestión.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetProcessingNSignals (int type, int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      switch (type)
      {
      case 0: result = 0; break;
      case 1: // 2^result=result'; log2 result' = result; result = log(result') / log(2)
         result = USC_GetAverageNum();
         if (result > 0) result = Round32((float)log(result) / (float)log(2)) - 1;
         else result = 0;
         break;
      case 2: result = USC_GetEMIFilterNum(); break;
      }
      return result;
#endif   
   }
   else 
   {
      if ((result = DSC_GetProcessingNSignals(type, id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAverageNSignalsRegister (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetAverageNum();
#endif   
   }
   else 
   {
      if ((result = DSC_GetAverageNSignalsRegister(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEMIFilterNSignalsRegister (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetEMIFilterNum();
#endif   
   }
   else 
   {
      return DSC_GetEMIFilterNSignalsRegister(id_vch);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEMIFilterHW (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetEMIFilterHW(id_vch);
#endif   
   }
   else return 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAverageHW (void)
{
//	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
//   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) return 0;
   else return 1;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia del transductor configurada en un canal.
 Este parámetro se configura con la función \c UT_SetProbeFrequency()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia del transductor..
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetTransducerFrequency(int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->probe_frequency;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el ángulo de incidencia del haz en el material, configurado en un canal.
 Este parámetro se configura con la función \c UT_SetProbeAngle()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (º) Ángulo de incidencia del haz ultrasónico.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetProbeAngle (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->probe_angle;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo de retardo del sonido en el interior de la suela del transductor,
 configurado en un canal.
 Este parámetro se configura con la función \c UT_SetProbeDelay()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tiempo de retardo de la suela.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetProbeDelay (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->delay_probe;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetDownSamplingFactor (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetDownSamplingFactor(id_vch)) < 0) return RLOG(result);
      return result;
#endif   
   }
   else 
   {
      if ((result = DSC_GetDownSamplingFactor(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia de muestreo configurada en un canal.
 Este parámetro se configura con la función \c UT_SetSamplingFrequency()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia de muestreo.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetSamplingFrequency (int id_vch)
{
float result = 0;

   if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetSamplingFreq(id_vch)) < 0) return (float)RLOG(result);
      return result;
#endif   
   }
   else 
   {
      if ((result = DSC_GetSamplingFrequency(id_vch)) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAutoSamplingFrequency (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->auto_sampling_frequency;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la distancia correspondiente al tiempo de adquisición configurado en un canal.
 Este parámetro se configura con la función \c UT_SetAcqDistance() ó UT_SetAcqTime()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (mm) Distancia o rango de la adquisición.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetAcqDistance (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) 
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->acq_distance;// UT_SamplesToDistance_AScan(UT_GetAScanDataNumber(id_vch), id_vch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo de adquisición configurado en un canal.
 Este parámetro se configura con la función \c UT_SetAcqDistance() ó UT_SetAcqTime()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tiempo de adquisición.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetAcqTime (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->acq_time;// UT_SamplesToTime_AScan(UT_GetAScanDataNumber(id_vch), id_vch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo de retardo desde que se produce el evento del disparo hasta
 que se inicia la adquisición.
 Este parámetro se configura con la función \c UT_SetAcqDelay()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tiempo de retardo de la adquisición.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetAcqDelayTime(int id_vch)
{
float result = 0;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetDelay(id_vch)) < 0) return (float)RLOG(result);
      return result;
#endif
   }
   else
   {
      if ((result = DSC_GetAcqDelay(id_vch)) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo de retardo desde que se produce el evento del disparo hasta
 que se inicia la adquisición.
 Este parámetro se configura con la función \c UT_SetAcqDelay()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tiempo de retardo de la adquisición.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetAcqDelayDistance(int id_vch)
{
float result = 0;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetDelay(id_vch)) < 0) return (float)RLOG(result);
      return result;
#endif
   }
   else
   {
      if ((result = UT_TimeToDistance(DSC_GetAcqDelay(id_vch), id_vch)) < 0) return (float)RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor de configuración de la habilitación del pulser.
 Este parámetro se configura con la función \c UT_SetPulserEnable()

 @return 0 -> El pulser está deshabilitado.
         1 -> El pulser está habilitado.
         (Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetExternalTriggerMask(void)
{
   int result = 0;

   if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED, EUT_HW_NO_OPENED);
   if ((result = DSC_GetExternalTriggerMask()) < 0) return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor de configuración de la habilitación del pulser.
 Este parámetro se configura con la función \c UT_SetPulserEnable()

 @return 0 -> El pulser está deshabilitado.
			1 -> El pulser está habilitado.
			(Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetPulserEnable (void)
{
int result = 0;

   if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetPulserEnable()) < 0) return RLOG(result);
      return result;
#endif   
   }
   else 
   {
      if ((result = DSC_GetPulserEnable()) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de pulsos de excitación configurados en un canal cuando se
 utiliza el modo de disparo por ráfagas.
 Este parámetro se configura con la función \c UT_SetPulsesNumber()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Número de pulsos de excitación.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetPulsesNumber (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetPulsesNum()) < 0) return RLOG(result);
      return result;
#endif   
   }   
   else 
   {
      if ((result = DSC_GetPulsesNumber(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el ancho del pulso de excitación de un canal.
 Este parámetro se configura con la función \c UT_SetPulseWidth()

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (ns) Ancho del pulso de excitación.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetPulseWidth (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetPulseWidth(id_vch)) < 0) return RLOG(result);
      return result;
#endif   
   } 
   else 
   {
      if ((result = DSC_GetPulseWidth(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAutoPulseWidthChannel (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->auto_pulse_width;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAutoPulseWidth (void)
{
	return gb_auto_pulse_width;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAutoRFFilterChannel (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->auto_rf_filter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAutoRFFilter (void)
{
	return gb_auto_rf_filter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSignalTest (void)
{
int result = 0;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return (USC_GetAcqMode() == 2);
#endif   
   } 
   else 
   {
      if ((result = DSC_GetSignalTest()) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor configurado para la habilitación de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateEnable()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> La puerta está deshabilitada.
			1 -> La puerta está habilitada.
			(Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateEnable (int gate, int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())  return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetGateEnable(gate, id_vch)) < 0) return RLOG(result);
      return result;
#endif   
   } 
   else 
   {
      if (  !gb_virtual_channel[id_vch]->cfg_.alog_enabled && 
            (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1 || // LOG: NONE
            (gb_virtual_channel[id_vch]->cfg_.acq_mode == 0 && gb_virtual_channel[id_vch]->cfg_.rectified == 2))) // FW: NONE
         return result;
      //if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 0 && // LOG: NONE
      //   (gb_virtual_channel[id_vch]->cfg_.acq_mode != 0 || gb_virtual_channel[id_vch]->cfg_.rectified != 2)) // FW: NONE
      //{
         if ((result = DSC_GetGateEnable(gate, id_vch)) < 0) return RLOG(result);
         if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].enable = result;
      //}
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateEnable (int gate, int id_vch)
{
	if (!gb_hw_opened)
      return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) 
      return ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE,EUT_RANGE);
   return gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].enable;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el parámetro programado que indica si una puerta está ligada a la primera puerta.
 Cuando una puerta está ligada a la primera puerta, el inicio de la puerta será el inicio
 configurado con la función \c UT_SetHWGateStart(), pero a partir del pico o del flanco detectado
 por la primera puerta.
 Este parámetro se configura con la función \c UT_SetHWGateFirstLinked().

 @param[in] gate  Identificador de la puerta de la que se leen los datos.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal del que se lee la señal A-Scan.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
                  Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> La puerta es independiente, no está ligada.
         1 -> La puerta está ligada al pico o flanco detectado por la primera puerta.
         (Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateFirstLinked(int gate, int id_vch)
{
int result = 0;
int dsc_linked_gate;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) {return ELOG(charEUT_CH, EUT_CH);}
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetLinkedGate(id_vch)) < 0) return RLOG(result);
      return result;
#endif   
   } 
   else
   {
      if (gate < 0) return ELOG(charEUT_NO_GATE, EUT_NO_GATE);
      if (gate == 0) return 0;
      dsc_linked_gate = DSC_GetLinkedGate(id_vch);
      if (gate == 1) // Gate linked: 2
      {
         if (dsc_linked_gate == 1 || dsc_linked_gate == 3) result = 1;
      }
      else if (gate == 2) // Gate linked: 3
      {
         if (dsc_linked_gate == 2 || dsc_linked_gate == 3) result = 1;
      }
      return result;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tipo de detección que se realiza en una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateType()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> La puerta detecta el mínimo.
			1 -> La puerta detecta el máximo.
			2 -> La puerta detecta el flanco positivo.
			(Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateType (int gate, int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetTypeGate(gate, id_vch)) < 0) return RLOG(result);
      return result;
#endif   
   } 
   else 
   {
      //if ((result = DSC_GetGateType(gate, id_vch)) < 0) return RLOG(result);
      //if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type = result;
      if (gate >= 0 && gate < DSCHW_N_GATES) result = gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].type;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tipo de alarma que se genera cuando se detecta un pico o un flanco
 en una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateAlarm()

 @param[in] gate  Identificador de la puerta de la que se leen los datos.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal a configurar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> La alarma es negativa, es decir se activa si no se detecta
              ningún pico o flanco en la puerta.
         1 -> La alarma es positiva, es decir se activa si se detecta
              algún pico o flanco en la puerta.
         (Ver códigos de error)
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateAlarm (int gate, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) {return 0;}
   else {return RLOG(DSC_GetGateAlarm(gate, id_vch));}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateType (int gate, int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE,EUT_RANGE);
   return gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].type;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la distancia configurada desde el inicio de la adquisicón hasta el
 inicio de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateStartDistance()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (mm) Distancia de inicio de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGateStartDistance (int gate, int id_vch)
{
float result = 0;
int start_sample;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetStartGate(gate, id_vch)) < 0) return (float)RLOG(result);
      if ((result = UT_TimeToDistance(result, id_vch)) < 0) return (float)RLOG(result);
      return result;
#endif   
   }
   else
   {
      if ((start_sample = DSC_GetStartGate(gate, id_vch)) < 0) return (float)RLOG(start_sample);
      if ((result = gb_virtual_channel[id_vch]->SamplesToTime_HWGate(start_sample)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_time = result;
      if ((result = gb_virtual_channel[id_vch]->SamplesToDistance_HWGate(start_sample)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_distance = result;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo configurado desde el inicio de la adquisicón hasta el
 inicio de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateStartTime()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tiempo de inicio de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGateStartTime (int gate, int id_vch)
{
float result = 0;
int start_sample;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetStartGate(gate, id_vch)) < 0) return (float)RLOG(result);
      return result;
#endif   
   }
   else
   {
      if ((start_sample = DSC_GetStartGate(gate, id_vch)) < 0) return (float)RLOG(start_sample);
      if ((result = UT_SamplesToDistance_HWGate(start_sample, id_vch)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_distance = result;
      if ((result = UT_SamplesToTime_HWGate(start_sample, id_vch)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_time = result;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGateStartDistance (int gate, int id_vch)
{
//float result;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return (float)ELOG(charEUT_RANGE,EUT_RANGE);
   return gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].start_distance;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGateStartTime (int gate, int id_vch)
{
//float result;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return (float)ELOG(charEUT_RANGE,EUT_RANGE);
   return UT_DistanceToTime(gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].start_distance, id_vch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de muestras configurado desde el inicio de la adquisicón hasta el
 inicio de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateStartSamples()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Número de muestras correspondientes al inicio de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateStartSamples (int gate, int id_vch)
{
   int reduction_factor, samples = 0;
float data_float;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())
      return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
#else
float data_float;

      if ((data_float = USC_GetStartGate(gate, id_vch)) < 0) return (int)RLOG(data_float);
      if ((result = UT_TimeToSamples_HWGate(result, id_vch)) < 0) return RLOG(result);
      return result;
#endif
   }
   else
   {
      reduction_factor = DSC_GetReductionFactor(id_vch);
      if ((samples = DSC_GetStartSampleGate(gate, id_vch)) < 0) return RLOG(samples);
      if (reduction_factor > 1)
         samples = RoundUp32((float)samples / ((float)reduction_factor + (float)1.)) * 2;
      if ((data_float = UT_SamplesToTime_HWGate(samples, id_vch)) < 0) return (int)RLOG(data_float);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_time = data_float;
      if ((data_float = UT_SamplesToDistance_HWGate(samples, id_vch)) < 0) return (int)RLOG(data_float);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].start_distance = data_float;
   }
   return samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateStartSamples (int gate, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_SWGateStartSamples(gate);

	//data = gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].start;
 //  return UT_DistanceToSamples_AScan(data, id_vch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve la distancia correspondiente al ancho de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateWidthDistance()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (mm) Distancia correspondiente al ancho de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGateWidthDistance (int gate, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_HWGateWidthDistance(gate);
   
//float result = 0;//, start, end;
//int width_sample;
//
//	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
//   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return (float)ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//#else
//float start, end;
//
//      end = USC_GetEndGate(gate, id_vch);
//      start = USC_GetStartGate(gate, id_vch);
//      if ((result = UT_TimeToDistance(end - start, id_vch)) < 0) return (float)RLOG(result);
//      return result;
//#endif
//   }
//   else
//   {
//      if ((width_sample = DSC_GetGateWidthSamples(gate, id_vch)) < 0) return (float)RLOG(width_sample);
//      if ((result = UT_SamplesToDistance_HWGate(width_sample, id_vch)) < 0) return (float)RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].width = result;
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el tiempo correspondiente al ancho de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateWidthTime()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (µs) Tienpo correspondiente al ancho de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGateWidthTime (int gate, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_HWGateWidthTime(gate);
   
//float result = 0;//, start, end;
//int width_sample;
//
//	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
//   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//float start, end;
//
//      end = USC_GetEndGate(gate, id_vch);
//      start = USC_GetStartGate(gate, id_vch);
//      return end - start;
//#endif  
//   }
//   else
//   {
//      if ((width_sample = DSC_GetGateWidthSamples(gate, id_vch)) < 0) return (float)RLOG(width_sample);
//      if ((result = UT_SamplesToDistance_HWGate(width_sample, id_vch)) < 0) return (float)RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].width = result;
//      if ((result = UT_SamplesToTime_HWGate(width_sample, id_vch)) < 0) return (float)RLOG(result);
//   }
//   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el número de muestras correspondiente al ancho de una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateWidthSamples()

 @param[in] gate  Identificador de la puerta.
						Rango -> [0 .. (Nº de puertas del equipo - 1)]
						Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Número de muestras correspondiente al ancho de la puerta.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateWidthSamples (int gate, int id_vch)
{
   int reduction_factor, samples = 0;
float data_float;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
int start, end;

      end = USC_GetEndGate(gate, id_vch);
      start = USC_GetStartGate(gate, id_vch);
      return UT_TimeToSamples_HWGate(end - start, id_vch);
#endif
   }
   else
   {
      reduction_factor = DSC_GetReductionFactor(id_vch);
      if ((samples = DSC_GetGateWidthSamples(gate, id_vch)) < 0) return RLOG(samples);
      if ((data_float = UT_SamplesToTime_HWGate(samples, id_vch)) < 0) return (int)RLOG(data_float);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].width_time = data_float;
      if ((data_float = UT_SamplesToDistance_HWGate(samples, id_vch)) < 0) return (int)RLOG(data_float);
      if (gate >= 0 && gate < DSCHW_N_GATES) gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].width_distance = data_float;
      if (reduction_factor > 1)
         samples = RoundUp32((float)samples / ((float)reduction_factor + (float)1.)) * 2;
   }
   return samples;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGateWidthDistance (int gate, int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return (float)ELOG(charEUT_RANGE,EUT_RANGE);
   return gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].width_distance;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGateWidthTime (int gate, int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return (float)ELOG(charEUT_RANGE,EUT_RANGE);
   return UT_DistanceToTime(gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].width_distance, id_vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateWidthSamples (int gate, int id_vch)
{
//float data;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) 
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_SWGateWidthSamples(gate);
   //data = gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].width;
   //return UT_DistanceToSamples_AScan(data, id_vch);
}
// -----------------------------------------------------------------------------
/**
 Devuelve el umbral configurado en una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateThresholdValue()

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (%) Umbral de la puerta, tanto por ciento de altura en pantalla.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWGateThresholdValue (int gate, int id_vch)
{
float result = 0;
int dsc_reg;
int reg = 0, acq_mode, max_signal;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
	if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);

	if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
		return USC_GetThrGate(gate, id_vch);
#endif
   }
   else
	{
		if ((dsc_reg = DSC_GetThresholdGate(gate, id_vch)) < -50) return (float)RLOG(dsc_reg);
      //if (acq_mode > 1) dsc_reg *= 2;
      if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1)
      {
         result = gb_virtual_channel[id_vch]->cfg_.hw_gate[gate].threshold;
         switch (gb_hw_gate_data_format)
         {
         case ACQ_DATA_FORMAT_db_int8: result = (float)Round8((float)result); break;
         case ACQ_DATA_FORMAT_db_uint8: result = (float)Round8((float)result / (float)-1.); break;
         }
      }
      else if (UT_ALOG_GetEnabled(id_vch) == 1)
      {
         reg = (short int)dsc_reg;
         switch (gb_hw_gate_data_format)
         {
         case ACQ_DATA_FORMAT_db_int8: result = (float)Round8((float)reg / (float)10.); break;
         case ACQ_DATA_FORMAT_db_uint8: result = (float)Round8((float)reg / (float)-10.); break;
         default: result = (float)reg / (float)10.; break;
         }
      }
		else
      {
         acq_mode = UT_GetAcqMode(id_vch);
         if (acq_mode) reg = (unsigned short)dsc_reg;
   		else reg = (short int)dsc_reg;
         max_signal = UT_RangeMaxSignalAmplitude_HWGate(id_vch);
         if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1) result = (float)reg * (float)100. / (float)max_signal;
         else if (  gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || 
                    gb_virtual_channel[id_vch]->cfg_.rectified > 1 || 
                    (gb_virtual_channel[id_vch]->cfg_.wavelet_enabled && gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert) || 
                    gb_virtual_channel[id_vch]->cfg_.sw_hilbert)
             result = (float)reg * (float)200. / (float)max_signal;
         else result = (float)reg * (float)50. / (float)max_signal;
      }
	}
	return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el umbral configurado en una puerta.
 Este parámetro se configura con la función \c UT_SetHWGateThresholdAD()

 @param[in] gate  Identificador de la puerta.
                  Rango -> [0 .. (Nº de puertas del equipo - 1)]
                  Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch    Identificador del canal.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - Umbral de la puerta, expresado en el valor de amplitud de la señal.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetHWGateThresholdAD (int gate, int id_vch)
{
int result = 0;
short int ad_value;
float data_float, value;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetThrGate(gate, id_vch)) < -50) return RLOG(result);
      return UT_ValueToADData(result, id_vch);
#endif
   }
   else
   {
      ad_value = DSC_GetThresholdGate(gate, id_vch);
      if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) result = ad_value;
      else if (gb_virtual_channel[id_vch]->buffer_hwut_->GET_LogarithmicRepresentation() == 1)
      {
         data_float = (float)50 * (unsigned short)ad_value / gb_max_signed_signal;
         if ((result = UT_PercentageToLogDynamicRange(data_float, &value, id_vch)) < 0)
            return RLOG(result);
         result = UT_ValueToADData(value, id_vch);
      }
      else if (gb_virtual_channel[id_vch]->cfg_.acq_mode == 1) result = (unsigned short)ad_value;
      else if ( gb_virtual_channel[id_vch]->cfg_.acq_mode == 1 || 
                gb_virtual_channel[id_vch]->cfg_.rectified > 1 || 
                (gb_virtual_channel[id_vch]->cfg_.wavelet_enabled && gb_virtual_channel[id_vch]->cfg_.wavelet_hilbert) ||
                gb_virtual_channel[id_vch]->cfg_.sw_hilbert) 
          result = (unsigned short)ad_value * 2;
      else result = ad_value;
      return result;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGateThresholdValue (int gate, int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gate < 0 || gate >= SW_N_GATES) return (float)ELOG(charEUT_RANGE,EUT_RANGE);
   return gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].threshold;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateThresholdAD (int gate, int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_SWGateThresholdAD(gate);

   //float result;

	//if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
 //  if (id_vch < 0) id_vch = gb_selected_virtual_channel;
 //  if (id_vch < 0 || id_vch >= (int)gb_virtual_channel.size() ) return ELOG(charEUT_CH, EUT_CH);
 //  if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE,EUT_RANGE);
 //  return UT_ValueToADData(gb_virtual_channel[id_vch]->cfg_.sw_gate[gate].threshold, id_vch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetCATEnable (int id_vch)
{
int result = 0;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_GetCATEnable(id_vch));
#endif
   }
	else 
   {
      if ((result = DSC_GetCATEnable(id_vch)) < 0) return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia de corte inferior del filtro digital, configurada en un canal.
 Este parámetro se configura con la función UT_SetHWRFFilter().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia de corte inferior del filtro.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWRFFilterLow (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return gb_virtual_channel[id_vch]->cfg_.alog_fir_low_frequency;
   else return gb_virtual_channel[id_vch]->fir_low_frequency;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia de corte superior del filtro digital, configurada en un canal.
 Este parámetro se configura con la función UT_SetHWRFFilter().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia de corte superior del filtro.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetHWRFFilterHigh (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return gb_virtual_channel[id_vch]->cfg_.alog_fir_high_frequency;
   else return gb_virtual_channel[id_vch]->fir_high_frequency;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor configurado para la habilitación del filtro digital en un canal.
 Este parámetro se configura con la función UT_SetHWRFFilterEnable().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> El filtro digital de señal está deshabilitado
			0 -> El filtro digital de señal está habilitado
			(Ver códigos de error).
*/
// -----------------------------------------------------------------------------
int UT_GetHWRFFilterEnable (int id_vch)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if (gb_virtual_channel[id_vch]->cfg_.alog_enabled) return gb_virtual_channel[id_vch]->cfg_.alog_fir_enable;
   else return gb_virtual_channel[id_vch]->fir_enable;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTriggerAScanData (short int *data, int size_data, int id_vch)
{
int result;
short int *ptr_data = NULL;
unsigned long n_acq_data = 0;
CAcqData *ptr_acq_data;

   if (UT_GetTriggerSource() != TRG_SW) return ELOG(charEUT_RUN_SCAN, EUT_RUN_SCAN);
   if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= (int)gb_virtual_channel.size()) return ELOG(charEUT_CH,EUT_CH);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_GetBuffer(&n_acq_data)) < 0) {RLOG(result);}
      USC_ReadAscanSamples(&n_acq_data);
      if (n_acq_data > size_data) return ELOG(charEUT_RANGE, EUT_RANGE);
      if ((result = USC_ReadAscan(data, &n_acq_data)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if (gb_buffer_hw == NULL) return EUT_NONE;
      ptr_acq_data = gb_virtual_channel[id_vch]->acq_data;
      if (ptr_acq_data->update || ptr_acq_data->flg_data)
      {
         if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) return RLOG(result);
         //if (gb_statistics) n_img_rd.Add(1);
      }

      if (ptr_acq_data->n_samples > 0)
      {
         n_acq_data = (unsigned long)ptr_acq_data->data.size();
         if (n_acq_data > 0) ptr_data = &ptr_acq_data->data[0];
      }
      ptr_acq_data->flg_data = true;
   }
   if (n_acq_data > 0 && ptr_data != NULL)
   {
      if (n_acq_data > (unsigned long)size_data) return ELOG(charEUT_RANGE, EUT_RANGE);
      memcpy(data, ptr_data, n_acq_data * sizeof(short int));
   }
   return n_acq_data;
}
// -----------------------------------------------------------------------------
/**
 Lee del buffer interno del PC los datos de las puertas de la última adquisición no leida.
 Si el inicio de la adquisición no se realiza por software con la función \c UT_Run(), antes
 de leer los datos con la función \c UT_GetBufferHWGate() es necesario ejecutar la función \c UT_Acquire()
 para leer los datos del equipo y guardarlos en el buffer interno del PC.

 @param[out] peak_ad_value    Puntero a la variable donde se devuelve el valor del conversor de la
                              amplitud del pico de la puerta 'gate', adquirido por el canal 'id_vch'.
                              Ver \c UT_RangeMinSignalAmplitude() y \c UT_RangeMaxSignalAmplitude()

 @param[out] position_sample  Puntero a la variable donde se devuelve el valor de la muestra correspondiente
                              a la posición del pico de la puerta 'gate', adquirido por el canal 'id_vch'.

 @param[out] start_sample     Puntero a la variable donde se devuelve el valor de la muestra correspondiente
                              al inicio de la puerta 'gate', del canal 'id_vch'.

 @param[out] peak_percent     (%) Puntero a la variable donde se devuelve el valor en % de altura en pantalla, del
                              del pico de la puerta 'gate', adquirido por el canal 'id_vch'.

 @param[out] position_time    (µs) Puntero a la variable donde se devuelve el valor en microsegundos,
                              de la posición del pico de la puerta 'gate', adquirido por el canal 'id_vch'.

 @param[out] alarm            Puntero a la variable donde se devuelve el valor de la alarma, el valor de la alarma
                              depende del tipo alarma configurado con la función \c UT_SetHWGateAlarm(), y del tipo
                              de puerta configurado con la función \c UT_SetHWGateType():

                              0 --> Si la alarma es positiva, no se ha detectado un pico o un flanco en la puerta.
                                    Si la alarma es negativa, se ha detectado un pico o un flanco en la puerta
                              1 --> Si la alarma es positiva, se ha detectado un pico o un flanco en la puerta.
                                    Si la alarma es negativa, no se ha detectado un pico o un flanco en la puerta

 @param[in] gate              Identificador de la puerta de la que se leen los datos.
                              Rango -> [0 .. (Nº de puertas del equipo - 1)]
                              Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch                Identificador del canal del que se lee la señal A-Scan.
                              Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
										Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetTriggerHWGate (  short int *peak_ad_value,
                           short int *position_sample,
                           unsigned short *start_sample,
                           float *peak_value,
                           float *position_time,
                           float *position_distance,
                           unsigned short *alarm,
                           int gate,
                           int id_vch)
{
   if (UT_GetTriggerSource() != TRG_SW) return ELOG(charEUT_RUN_SCAN, EUT_RUN_SCAN);
int result;
CAcqData *ptr_data;
int n_hw_gates = UT_RangeHWGatesNumber();
unsigned short l_alarm, l_position_sample, l_start_sample;
short l_peak_ad_value;
float l_peak_value, l_position_time;

	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
	if (gate < 0 || gate >= n_hw_gates) return ELOG(charEUT_NO_GATE,EUT_NO_GATE);
   if (gb_buffer_hw == NULL) return 0;

   if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value = 0;
   if (position_sample != NULL) *position_sample = l_position_sample = 0;
   if (start_sample != NULL) *start_sample = 0;
   if (peak_value != NULL) *peak_value = l_peak_value = 0;
   if (position_time != NULL) *position_time = l_position_time = 0;
   if (alarm != NULL) *alarm = l_alarm = 0;

   if (UT_GetHWGateEnable(gate, id_vch) != 1) return EUT_NONE;

   l_start_sample = UT_GetHWGateStartSamples(gate, 0);

   ptr_data = gb_virtual_channel[id_vch]->acq_data;
   if (gate >= ptr_data->flg_hw_gate.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   if (gate >= ptr_data->hw_gate_peak.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   if (gate >= ptr_data->hw_gate_peak_pos.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   if (gate >= ptr_data->hw_gate_start.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
unsigned long n_data;

      if (ptr_data->update || ptr_data->flg_hw_gate[gate])
      {
         if ((result = USC_GetBuffer(&n_data)) < 0) {RLOG(result);}
      }
      if ((result = USC_ReadGates ( &l_alarm,
                                    &l_position_sample,
                                    &l_peak_ad_value,
                                    &l_peak_value,
                                    &l_position_time,
                                    gate,
                                    0)) < 0)
         {return RLOG(result);}
      if (gate == 1)
      {
         if ((result = USC_ReadStartSampleLinkedGate()) < 0) {RLOG(result);}
         else l_start_sample = result;
      }
      if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
      if (position_sample != NULL) *position_sample = l_position_sample;
      if (start_sample != NULL) *start_sample = l_start_sample;
      if (peak_value != NULL) *peak_value = l_peak_value;
      if (position_time != NULL) *position_time = l_position_time;
      if (alarm != NULL) *alarm = l_alarm;
#endif
   }
   else
   {
      if (gb_buffer_hw == NULL) return EUT_NONE;
      if (ptr_data->update || ptr_data->flg_hw_gate[gate])
      {
         if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) return RLOG(result);
         if (result == 0) return EUT_NONE;
         //if (gb_statistics) n_img_rd.Add(1);
      }

      if (peak_ad_value != NULL) *peak_ad_value = ptr_data->hw_gate_peak[gate];
      if (position_sample != NULL) *position_sample = ptr_data->hw_gate_peak_pos[gate];
      if (start_sample != NULL) *start_sample = ptr_data->hw_gate_start[gate];
      if (peak_value != NULL) *peak_value = UT_ADDataToValue(ptr_data->hw_gate_peak[gate], id_vch);
      if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(ptr_data->hw_gate_peak_pos[gate], id_vch);
      if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(ptr_data->hw_gate_peak_pos[gate], id_vch);
      if (alarm != NULL)
      {
         switch(gate)
         {
         case 0: *alarm = (int)((ptr_data->hw_gate_alarm & 0x1) == 0x1); break;
         case 1: *alarm = (int)((ptr_data->hw_gate_alarm & 0x2) == 0x2); break;
         case 2: *alarm = (int)((ptr_data->hw_gate_alarm & 0x4) == 0x4); break;
         default: *alarm = 0; break;
         }
      }
   }
	ptr_data->flg_hw_gate[gate] = true;

	return EUT_NONE;
//   return UT_GetBufferHWGate (   peak_ad_value,
//                                 position_sample,
//                                 start_sample,
//                                 peak_value,
//                                 position_time,
//                                 NULL,
//                                 alarm,
//                                 gate,
//                                 id_vch);
}
// -----------------------------------------------------------------------------
/**
 Lee del buffer interno del PC los datos de las puertas de la última adquisición no leida.
 Si el inicio de la adquisición no se realiza por software con la función \c UT_Run(), antes
 de leer los datos con la función \c UT_GetBufferHWGate() es necesario ejecutar la función \c UT_Acquire()
 para leer los datos del equipo y guardarlos en el buffer interno del PC.

 @param[out] peak_ad_value    Puntero a la variable donde se devuelve el valor del conversor de la
                              amplitud del pico de la puerta 'gate', adquirido por el canal 'id_vch'.
                              Ver \c UT_RangeMinSignalAmplitude() y \c UT_RangeMaxSignalAmplitude()

 @param[out] position_sample  Puntero a la variable donde se devuelve el valor de la muestra correspondiente
                              a la posición del pico de la puerta 'gate', adquirido por el canal 'id_vch'.

 @param[out] start_sample     Puntero a la variable donde se devuelve el valor de la muestra correspondiente
                              al inicio de la puerta 'gate', del canal 'id_vch'.

 @param[out] peak_percent     (%) Puntero a la variable donde se devuelve el valor en % de altura en pantalla, del
                              del pico de la puerta 'gate', adquirido por el canal 'id_vch'.
                              
 @param[out] position_time    (µs) Puntero a la variable donde se devuelve el valor en microsegundos,
                              de la posición del pico de la puerta 'gate', adquirido por el canal 'id_vch'.                              

 @param[out] alarm            Puntero a la variable donde se devuelve el valor de la alarma, el valor de la alarma
                              depende del tipo alarma configurado con la función \c UT_SetHWGateAlarm(), y del tipo
                              de puerta configurado con la función \c UT_SetHWGateType():

                              0 --> Si la alarma es positiva, no se ha detectado un pico o un flanco en la puerta.
                                    Si la alarma es negativa, se ha detectado un pico o un flanco en la puerta
                              1 --> Si la alarma es positiva, se ha detectado un pico o un flanco en la puerta.
                                    Si la alarma es negativa, no se ha detectado un pico o un flanco en la puerta

 @param[in] gate              Identificador de la puerta de la que se leen los datos.
                              Rango -> [0 .. (Nº de puertas del equipo - 1)]
                              Ver \c UT_RangeHWGatesNumber().

 @param[in] id_vch                Identificador del canal del que se lee la señal A-Scan.
                              Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
										Ver \c UT_InfoVirtualChannelsNumber().
                  
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
//int UT_GetBufferHWGate (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, int gate, int id_vch)
//{
//int result;
//CAcqData *ptr_data;
//int n_hw_gates = UT_RangeHWGatesNumber();
//unsigned short l_alarm, l_position_sample, l_start_sample;
//short l_peak_ad_value;
//float l_peak_value, l_position_time;
//
//	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
//   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
//   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
//	if (gate < 0 || gate >= n_hw_gates) return ELOG(charEUT_NO_GATE,EUT_NO_GATE);
//   if (gb_buffer_hw == NULL) return 0;
//
//   if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value = 0;
//   if (position_sample != NULL) *position_sample = l_position_sample = 0;
//   if (start_sample != NULL) *start_sample = 0;
//   if (peak_value != NULL) *peak_value = l_peak_value = 0;
//   if (position_time != NULL) *position_time = l_position_time = 0;
//   if (alarm != NULL) *alarm = l_alarm = 0;
//
//   if (UT_GetHWGateEnable(gate, id_vch) != 1) return EUT_NONE;
//
//   l_start_sample = UT_GetHWGateStartSamples(gate, 0);
//
//   ptr_data = gb_virtual_channel[id_vch]->acq_data;
//   if (gate >= ptr_data->flg_hw_gate.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//   if (gate >= ptr_data->hw_gate_peak.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//   if (gate >= ptr_data->hw_gate_peak_pos.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//   if (gate >= ptr_data->hw_gate_start.size()) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//unsigned long n_data;
//
//      if (ptr_data->update || ptr_data->flg_hw_gate[gate])
//      {
//         if ((result = USC_GetBuffer(&n_data)) < 0) {RLOG(result);}
//      }
//      if ((result = USC_ReadGates ( &l_alarm,
//                                    &l_position_sample,
//                                    &l_peak_ad_value,
//                                    &l_peak_value,
//                                    &l_position_time,
//                                    gate,
//                                    0)) < 0)
//         {return RLOG(result);}
//      if (gate == 1)
//      {
//         if ((result = USC_ReadStartSampleLinkedGate()) < 0) {RLOG(result);}
//         else l_start_sample = result;
//      }
//      if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
//      if (position_sample != NULL) *position_sample = l_position_sample;
//      if (start_sample != NULL) *start_sample = l_start_sample;
//      if (peak_value != NULL) *peak_value = l_peak_value;
//      if (position_time != NULL) *position_time = l_position_time;
//      if (alarm != NULL) *alarm = l_alarm;
//#endif
//   }
//   else
//   {
//      if (gb_buffer_hw == NULL) return EUT_NONE;
//      if (ptr_data->update || ptr_data->flg_hw_gate[gate])
//      {
//         if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) return RLOG(result);
//         if (result == 0) return EUT_NONE;
//         if (gb_statistics) n_img_rd.Add(1);
//      }
//
//      if (peak_ad_value != NULL) *peak_ad_value = ptr_data->hw_gate_peak[gate];
//      if (position_sample != NULL) *position_sample = ptr_data->hw_gate_peak_pos[gate];
//      if (start_sample != NULL) *start_sample = ptr_data->hw_gate_start[gate];
//      if (peak_value != NULL) *peak_value = UT_ADDataToValue(ptr_data->hw_gate_peak[gate], id_vch);
//      if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(ptr_data->hw_gate_peak_pos[gate], id_vch);
//      if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(ptr_data->hw_gate_peak_pos[gate], id_vch);
//      if (alarm != NULL)
//      {
//         switch(gate)
//         {
//         case 0: *alarm = (int)((ptr_data->alarm & 0x1) == 0x1); break;
//         case 1: *alarm = (int)((ptr_data->alarm & 0x2) == 0x2); break;
//         case 2: *alarm = (int)((ptr_data->alarm & 0x4) == 0x4); break;
//         default: *alarm = 0; break;
//         }
//      }
//   }
//	ptr_data->flg_hw_gate[gate] = true;
//
//	return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCounter (unsigned long *ptr_counter, int id_vch)
{
int result = EUT_NONE;
CAcqData *ptr_data;

	if (!gb_hw_opened) {ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED); return 0;}
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) {ELOG(charEUT_CH, EUT_CH);  return 0;}
   if (gb_buffer_hw == NULL) return 0;
   if (ptr_counter == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_counter)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) {RLOG(result); return 0;}
      //if (gb_statistics) n_img_rd.Add(1);
	}
   *ptr_counter = ptr_data->acq_counter;
	ptr_data->flg_counter = true;

	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferTimeStamp (unsigned long *ptr_time_stamp, int id_vch)
{
int result = EUT_NONE;
CAcqData *ptr_data;

	if (!gb_hw_opened) {ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED); return 0;}
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) {ELOG(charEUT_CH, EUT_CH);  return 0;}
   if (gb_buffer_hw == NULL) return 0;
   if (ptr_time_stamp == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_time_stamp)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) {RLOG(result); return 0;}
      //if (gb_statistics) n_img_rd.Add(1);
	}
   *ptr_time_stamp = ptr_data->time_stamp;
	ptr_data->flg_time_stamp = true;

	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferControl (unsigned short *ptr_control, int id_vch)
{
int result = EUT_NONE;
CAcqData *ptr_data;

	if (!gb_hw_opened) {ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED); return 0;}
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) {ELOG(charEUT_CH, EUT_CH);  return 0;}
   if (gb_buffer_hw == NULL) return 0;
   if (ptr_control == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_control)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) {RLOG(result); return 0;}
      //if (gb_statistics) n_img_rd.Add(1);
	}
   *ptr_control = ptr_data->control;
	ptr_data->flg_control = true;

	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long *UT_GetPtrBufferEncoder (unsigned long *size_data, int id_vch)
{
int result;
long *ptr_result = NULL;
CAcqData *ptr_data;

   if (size_data != NULL) *size_data = 0;
	if (!gb_hw_opened) return ptr_result;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())
   {
   	ELOG(charEUT_CH,EUT_CH);
      return NULL;
   }
   if (gb_buffer_hw == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_encoder)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0)
      {
      	RLOG(result);
			return NULL;
      }
      if (result == 0) return NULL;
      //if (gb_statistics) n_img_rd.Add(1);
	}

   if (ptr_data->encoder_value.size() > 0)
   {
      ptr_result = (long *)&ptr_data->encoder_value[0];
      if (size_data != NULL) *size_data = (unsigned long)ptr_data->encoder_value.size();
   }
   ptr_data->flg_encoder = true;

	return ptr_result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferEncoder (long *data, unsigned long size_data, int id_vch)
{
int result;
CAcqData *ptr_data;

	if (!gb_hw_opened) return 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())
      return ELOG(charEUT_CH,EUT_CH);
   if (data == NULL)
      return ELOG(charEUT_RANGE,EUT_RANGE);
   if (gb_buffer_hw == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_encoder)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0)
         return RLOG(result);
      if (result == 0) return 0;
      //if (gb_statistics) n_img_rd.Add(1);
	}

   if (size_data > (unsigned long)ptr_data->encoder_value.size())
      size_data = (unsigned long)ptr_data->encoder_value.size();
   if (size_data > 0) memcpy(data, &ptr_data->encoder_value[0], size_data * sizeof(long));
   ptr_data->flg_encoder = true;
	return size_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSamplesTime (float *samples_time, int size_data, int id_vch)
{
int size;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if ((size = (int)gb_virtual_channel[id_vch]->samples_time.size()) < 0) return RLOG(size);
   if (size == 0) return 0;
   if (size > size_data) size = size_data;//return ELOG(charEUT_RANGE, EUT_RANGE);
   memcpy(samples_time,&gb_virtual_channel[id_vch]->samples_time[0],size*sizeof(float));
	return size;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSamplesDistance (float *samples_distance, int size_data, int id_vch)
{
int size;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if ((size = (int)gb_virtual_channel[id_vch]->samples_time.size()) < 0) return RLOG(size);
   if (size == 0) return 0;
   if (size > size_data) size = size_data;//return ELOG(charEUT_RANGE, EUT_RANGE);
   memcpy(samples_distance,&gb_virtual_channel[id_vch]->samples_distance[0],size*sizeof(float));
	return size;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTriggerEntryPoint (float *x_coordinate, int size_data)
{
int i, n_lines = UT_GetScanLinesTrigger();
float resolution = UT_GetScanResolutionTrigger();

   if (n_lines <= 0) return RLOG(n_lines);
   if (resolution <= 0) return RLOG(Round32(resolution));
   for (i=0; i<size_data && i<n_lines; i++) x_coordinate[i] = i * resolution;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAuxiliarEntryPoint (float *coordinate_auxiliar_line, int size_data)
{
int i, n_lines = UT_GetScanLinesAuxiliar();
float resolution = UT_GetScanResolutionAuxiliar();

   if (n_lines <= 0) return RLOG(n_lines);
   if (resolution <= 0) return RLOG(Round32(resolution));
   for (i=0; i<size_data && i<n_lines; i++) coordinate_auxiliar_line[i] = i * resolution;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la tensión del pulso de excitación.
 Este parámetro se configura con la función UT_SetPulseAmplitude().

 @return - (V) Tensión del pulso de excitación de los pulsers.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetPulseAmplitude (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return RLOG(USC_GetPulseAmplitude());
#endif
   }
	else return DSC_GetPulseAmplitude();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetPulseAmplitudeCode (void)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetPulseAmplitudeCode();
#endif
   }
   else return DSC_GetPulseAmplitudeCode();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetReject (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->reject;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetThickness (int id_vch)
{
	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->thickness;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetTCPPort(void) {return HW_GetTCPPort();}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetUDPPort(void) {return HW_GetUDPPort();}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
char *UT_GetIPAddress(void) {return HW_GetIPAddress();}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetHardwareType (void) {return gb_hw_type;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetDSC_HWVersion(int* branch, int* major, int* minor)
{
   int result;

   if (branch != NULL) *branch = 0;
   if (major != NULL) *major = 0;
   if (minor != NULL) *minor = 0;
   if (!gb_hw_opened) return EUT_NONE;//ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) { return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
   else
   {
      try
      {
         if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
            return ELOG(charEHW_Acquire, EHW_Acquire);

         if ((result = DSC_GetHWVersion(branch, major, minor)) < 0)
            return RLOG(result);
      }
      __finally
      {
         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetDSC_SWVersion (int *branch, int *major, int *minor)
{
   if (branch != NULL) *branch = 0;
   if (major != NULL) *major = 0;
   if (minor != NULL) *minor = 0;
	if (!gb_hw_opened) return EUT_NONE;//ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#endif
   }
   else return DSC_GetSWVersion(branch, major, minor);
}
// -----------------------------------------------------------------------------
/**
KHz
*/
// -----------------------------------------------------------------------------
int UT_GetHWRFFilterLimitLow (void)
{
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) 
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_GetRFFilterLimitLow();
#endif
   }
   else return DSC_GetHWRFFilterLimitLow();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetGlobalRegisterToFile (void)
{
   return gb_register_to_file_gb;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetChannelRegisterToFile (void)
{
   return gb_register_to_file_ch;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetFIRCoefficientsToFile (void)
{
   return gb_register_to_file_fir;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetStatistics (void)
{
   return gb_statistics;
}
// -----------------------------------------------------------------------------
/**
ms
*/
// -----------------------------------------------------------------------------
int UT_GetSwPRFTime (void)
{
   return gb_scan_time;
}
// -----------------------------------------------------------------------------
/**
Hz
*/
// -----------------------------------------------------------------------------
float UT_GetSwPRF (void)
{
   return (float)1000. / (float)gb_scan_time;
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
int UT_GetEncoderSign (int encoder)
{
	if (!gb_hw_opened) return ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
	if (encoder < 0 || encoder >= gb_encoder_sign.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
	return gb_encoder_sign[encoder];
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetHWRFFilterCoefficients (vector<short int> &cofficients, int id_vch)
{
   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
      return DSC_GetHWRFFilterCoefficients (cofficients, id_vch);
   else
   {
      cofficients.clear();
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia de corte inferior del filtro digital, configurada en un canal.
 Este parámetro se configura con la función UT_SetSWRFFilter().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia de corte inferior del filtro.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetSWRFFilterLow (int id_vch)
{
float result;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   result = gb_virtual_channel[id_vch]->sw_fir_low_frequency;
   //if (UT_InfoLowFrequencySystem() == 1)
   //   result *= (float)1000.;
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la frecuencia de corte superior del filtro digital, configurada en un canal.
 Este parámetro se configura con la función UT_SetSWRFFilter().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return - (MHz) Frecuencia de corte superior del filtro.
			- Ver códigos de error.
*/
// -----------------------------------------------------------------------------
float UT_GetSWRFFilterHigh (int id_vch)
{
float result;

	if (!gb_hw_opened) return (float)ELOG(charEUT_HW_NO_OPENED,EUT_HW_NO_OPENED);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   result = gb_virtual_channel[id_vch]->sw_fir_high_frequency;
   //if (UT_InfoLowFrequencySystem() == 1)
   //   result *= (float)1000.;
   return result;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el valor configurado para la habilitación del filtro digital en un canal.
 Este parámetro se configura con la función UT_SetSWRFFilterEnable().

 @param[in] id_vch		Identificador del canal.
						Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return 0 -> El filtro digital de señal está deshabilitado
			0 -> El filtro digital de señal está habilitado
			(Ver códigos de error).
*/
// -----------------------------------------------------------------------------
int UT_GetSWRFFilterEnable (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size())
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->sw_fir_enable;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWRFFilterCoefficients (vector<float> &cofficients, int id_vch)
{
   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
      return DSC_GetSWRFFilterCoefficients (cofficients, id_vch);
   else
   {
      cofficients.clear();
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWRFFilterCoefficientsFFT (vector<float> &coefficients_fft, int id_vch)
{
   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
      return DSC_GetSWRFFilterCoefficientsFFT (coefficients_fft, id_vch);
   else
   {
      coefficients_fft.clear();
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWRFFilterFactor (int id_vch)
{
   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
      return DSC_GetSWRFFilterFactor (id_vch);
   else return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetNoHardware (void)
{
   return gb_no_hw;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferScanEnabled (void)
{
int result;

   if (gb_process_acq_scan != NULL) result = 1;
   else result = 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferBScanFFTData_Magnitude (int id_vch)
{
CPtr *result = NULL;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferBScanFFTData_Magnitude();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanFFTData_Magnitude (  short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          int id_vch)
{
int result = EUT_NONE;

   //if (gb_buffer_dsp_lock) return result;
   if (n_data != NULL) *n_data = 0;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferBScanFFTData_Magnitude ( data,
   //                                                                           size_data,
   //                                                                           n_data)) < 0)
   //      return RLOG(result);
   //}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferAScanFFTData_Magnitude (unsigned long index_trg, int id_vch)
{
CPtr *result = NULL;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferAScanFFTData_Magnitude(index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//CPtr *UT_GetPtrBufferBScanFFTData_Phase (int id_vch)
//{
//CPtr *result = NULL;
//
//   if (gb_buffer_dsp_lock) return result;
//   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
//      result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferBScanFFTData_Phase();
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferAScanFFTData_Phase (unsigned long index_trg, int id_vch)
{
CPtr *result = NULL;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferAScanFFTData_Phase(index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int UT_GetPtrBufferCScanFFTData_Magnitude (unsigned long index_aux, unsigned long index_trg, int id_vch)
{
short int result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_Magnitude(index_aux, index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//CPtr *UT_GetPtrBufferCScanFFTData_Magnitude (int id_vch)
//{
//CPtr *result = NULL;
//
//   if (gb_buffer_dsp_lock) return result;
//   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
//      result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_Magnitude();
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int UT_GetPtrBufferCScanFFTData_Phase (unsigned long index_aux, unsigned long index_trg, int id_vch)
{
short int result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_Phase(index_aux, index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferCScanFFTData_Phase (int id_vch)
{
CPtr *result = NULL;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_Phase();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int UT_GetPtrBufferCScanFFTData_FrequencyPosition (   unsigned long index_aux,
                                                            unsigned long index_trg,
                                                            int id_vch)
{
short int result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_FrequencyPosition(index_aux, index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetPtrBufferCScanFFTData_Frequency (   unsigned long index_aux,
                                                unsigned long index_trg,
                                                int id_vch)
{
float result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_Frequency(index_aux, index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferCScanFFTData_FrequencyPosition(int id_vch)
{
CPtr *result = NULL;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_FrequencyPosition();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetPtrBufferCScanFFTData_IndexMax (unsigned long index_aux, unsigned long index_trg, int id_vch)
{
short int result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferCScanFFTData_IndexMax (index_aux, index_trg);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
vector<float> UT_GetFFTFrequencyValues(int id_vch)
{
vector<float> result;

   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTFrequencyValues();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferScanData(short int* data, unsigned long size_data, unsigned long* n_data, int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (result <= 0)
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferScanData(data, size_data, n_data)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

    if (n_data != NULL) *n_data = 0;
    if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;

    if (gb_buffer_hwut_lock) return result;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
    {
        if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanData(data, size_data, n_data, 0, index_auxiliar)) < 0)
        return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   //if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_LOG())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferLOGBScanData(data, size_data, n_data);
   //}
   //else if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_RectifiedWaveData())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferRWBScanData(data, size_data, n_data);
   //}
   //else if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_TGCData())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferTGCBScanData(data, size_data, n_data);
   //}
   //else if (   id_vch < gb_buffer_scan_dsp.size() &&
   //            gb_buffer_scan_dsp[id_vch] != NULL &&
   //            gb_buffer_scan_dsp[id_vch]->Enabled_FIR())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferFIRBScanData(data, size_data, n_data);
   //}
   //else
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanData(data, size_data, n_data, 0, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanLastData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferLastAuxiliarLineScanData(data, size_data, n_data, index_auxiliar);

   //if (result <= 0)
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanLastData(data, size_data, n_data, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferLastIndex(unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferLastIndex(index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanLastData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   //if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_LOG())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferLOGBScanData(data, size_data, n_data);
   //}
   //else if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_RectifiedWaveData())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferRWBScanData(data, size_data, n_data);
   //}
   //else if (  id_vch < gb_buffer_scan_dsp.size() &&
   //      gb_buffer_scan_dsp[id_vch] != NULL &&
   //      gb_buffer_scan_dsp[id_vch]->Enabled_TGCData())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferTGCBScanData(data, size_data, n_data);
   //}
   //else if (   id_vch < gb_buffer_scan_dsp.size() &&
   //            gb_buffer_scan_dsp[id_vch] != NULL &&
   //            gb_buffer_scan_dsp[id_vch]->Enabled_FIR())
   //{
   //   result = gb_buffer_scan_dsp[id_vch]->GetBufferFIRBScanData(data, size_data, n_data);
   //}
   //else
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanLastData(data, size_data, n_data, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanTriggerData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_LOG())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferLOGBScanData(data, size_data, n_data, index_auxiliar);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_RectifiedWaveData())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferRWBScanData(data, size_data, n_data, index_auxiliar);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_TGCData())
      //{
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferTGCBScanData(data, size_data, n_data, index_auxiliar);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_FIR())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferFIRBScanData(data, size_data, n_data, index_auxiliar);
      //}
      //else
      {
         if (gb_buffer_hwut_lock) return result;
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanTriggerData(data, size_data, n_data, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferBScanTriggerData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_LOG())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferLOGBScanData(data, size_data, n_data);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_RectifiedWaveData())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferRWBScanData(data, size_data, n_data);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_TGCData())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferTGCBScanData(data, size_data, n_data);
      //}
      //else if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_FIR())
      //{
      //   if (gb_buffer_scan_dsp[id_vch]->GetAuxiliarIndexBScan() != index_auxiliar)
      //   {
      //      gb_buffer_scan_dsp[id_vch]->SetUpdateFlag();
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag_CScan();
      //      gb_buffer_scan_dsp[id_vch]->SetAuxiliarIndexBScan(index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->UpdateScanData (gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_, index_auxiliar);
      //      gb_buffer_scan_dsp[id_vch]->ResetUpdateFlag();
      //   }
      //   result = gb_buffer_scan_dsp[id_vch]->GetBufferFIRBScanData(data, size_data, n_data);
      //}
      //else
      {
         if (gb_buffer_hwut_lock) return result;
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferBScanTriggerData(data, size_data, n_data, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferAScanData (short int *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

    if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
    if (n_data != NULL) *n_data = 0;
    if (gb_buffer_hwut_lock) return result;
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;

    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
    {
        if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferAScanData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
        return RLOG(result);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferAScanData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long index_trigger, unsigned long index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   //if (  id_vch < gb_virtual_channel.size() &&
   //      !gb_virtual_channel[id_vch]->cfg_.alog_enabled &&
   //      (gb_virtual_channel[id_vch]->cfg_.rectified > 1 ||
   //      gb_virtual_channel[id_vch]->GetSwTGCEnabled() ||
   //      UT_GetLogarithmicRepresentation(id_vch)))
   //{
   //   if (gb_buffer_dsp_lock) return result;
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   {
   //      if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferAScanData (data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
   //         return RLOG(result);
   //   }
   //}
   else
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferAScanData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferAScanLastData(short int* data, unsigned long size_data, unsigned long* n_data, unsigned long* index_trigger, unsigned long* index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (gb_buffer_hwut_lock) return result;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferAScanLastData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_1(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int timeout_ms, int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_1(data, size_data, counter, time_stamp, status, timeout_ms)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_2 (short int* data, 
   unsigned long size_data, 
   unsigned long* counter, 
   unsigned long* time_stamp, 
   short int* hw_gate_peak,
   short int* hw_gate_peak_pos,
   short int* hw_gate_alarm,
   short int* sw_gate_peak,
   short int* sw_gate_peak_pos,
   short int* sw_gate_alarm,
   unsigned short* status, 
   int timeout_ms, 
   int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_2 (data, 
               size_data, 
               counter, 
               time_stamp,
               hw_gate_peak,
               hw_gate_peak_pos,
               hw_gate_alarm,
               sw_gate_peak,
               sw_gate_peak_pos,
               sw_gate_alarm,
               status,
               timeout_ms)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_3(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      __try
      {
         //for (int i = 0; i < 100000; i++) data[i] = 0;
         if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_3(data, counter, time_stamp, status, n_max_acq, timeout_ms)) < 0)
            return RLOG(result);
      }
      //catch (...)
      //{
      //   ELOG("catch", -1);
      //   throw;
      //}
      __except(LOG_Exception(GetExceptionCode())) {throw;}
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_4(short int* data,
   unsigned long* counter,
   unsigned long* time_stamp,
   short int* hw_gate_peak,
   short int* hw_gate_peak_pos,
   short int* hw_gate_alarm,
   short int* sw_gate_peak,
   short int* sw_gate_peak_pos,
   short int* sw_gate_alarm,
   unsigned short* status,
   int n_max_acq,
   int timeout_ms,
   int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      __try
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_4(data,
            counter,
            time_stamp,
            hw_gate_peak,
            hw_gate_peak_pos,
            hw_gate_alarm,
            sw_gate_peak,
            sw_gate_peak_pos,
            sw_gate_alarm,
            status,
            n_max_acq,
            timeout_ms)) < 0)
            return RLOG(result);
      }
      __except (LOG_Exception(GetExceptionCode())) { throw; }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_5(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, unsigned short* status, int n_max_acq, int timeout_ms, int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      __try
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_5(data, counter, time_stamp, encoder_index_1, encoder_index_2, status, n_max_acq, timeout_ms)) < 0)
            return RLOG(result);
      }
      __except (LOG_Exception(GetExceptionCode())) { throw; }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_GetBuffer_6(short int* data,
   unsigned long* counter,
   unsigned long* time_stamp,
   unsigned long* encoder_index_1, 
   unsigned long* encoder_index_2,
   short int* hw_gate_peak,
   short int* hw_gate_peak_pos,
   short int* hw_gate_alarm,
   short int* sw_gate_peak,
   short int* sw_gate_peak_pos,
   short int* sw_gate_alarm,
   unsigned short* status,
   int n_max_acq,
   int timeout_ms,
   int id_vch)
{
   int result = EUT_NONE;

   if (gb_ascan_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   {
      __try
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_frame_->GetBuffer_6(data,
            counter,
            time_stamp,
            encoder_index_1,
            encoder_index_2,
            hw_gate_peak,
            hw_gate_peak_pos,
            hw_gate_alarm,
            sw_gate_peak,
            sw_gate_peak_pos,
            sw_gate_alarm,
            status,
            n_max_acq,
            timeout_ms)) < 0)
            return RLOG(result);
      }
      __except (LOG_Exception(GetExceptionCode())) { throw; }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_ACQ_GetBufferAcquisitionNumber(void)
{
   int i;
   unsigned long result = 0;

   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_frame_ != NULL)
         result += gb_virtual_channel[i]->buffer_frame_->Counter();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ACQ_ClearMemory(void)
{
   int i;

   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_frame_ != NULL)
         gb_virtual_channel[i]->buffer_frame_->Clear();
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferAScanLastData_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_vch)
{
int result = EUT_NONE;

   if (gb_ascan_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   //if (  id_vch < gb_virtual_channel.size() &&
   //      !gb_virtual_channel[id_vch]->cfg_.alog_enabled &&
   //      (gb_virtual_channel[id_vch]->cfg_.rectified > 1 ||
   //      gb_virtual_channel[id_vch]->GetSwTGCEnabled() ||
   //      UT_GetLogarithmicRepresentation(id_vch)))
   //{
   //   if (gb_buffer_dsp_lock) return result;
   //   if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   {
   //      if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferLastAScanData (data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
   //         return RLOG(result);
   //   }
   //}
   //else
   {
      if (gb_buffer_hwut_lock) return result;
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferAScanLastData(data, size_data, n_data, index_trigger, index_auxiliar)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferHWGateLastData (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_gate, int id_vch)
{
int result = EUT_NONE;
short int l_peak_ad_value = 0, l_position_sample = 0;

   if (gb_hw_gate_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (UT_GetHWGateEnable(id_gate, id_vch) == 1)
   {
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGateLastData(&l_peak_ad_value, &l_position_sample, start_sample, peak_value, position_time, alarm, index_trigger, index_auxiliar, id_gate)) < 0)
            return RLOG(result);
         if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
         if (position_sample != NULL) *position_sample = l_position_sample;
         if (peak_value != NULL) *peak_value = UT_ADDataToValue(l_peak_ad_value, id_vch);
         if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(l_position_sample, id_vch);
         if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(l_position_sample, id_vch);
         result = 1;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferHWGateLastData_int8 (__int8 *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long *index_trigger, unsigned long *index_auxiliar, int id_gate, int id_vch)
{
int result = EUT_NONE;
__int8 l_peak_ad_value = 0;
short int l_position_sample = 0;

   if (gb_hw_gate_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;

   if (UT_GetHWGateEnable(id_gate, id_vch) == 1)
   {
      if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      {
         if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGateLastData(&l_peak_ad_value, &l_position_sample, start_sample, peak_value, position_time, alarm, index_trigger, index_auxiliar, id_gate)) < 0)
            return RLOG(result);
         if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
         if (position_sample != NULL) *position_sample = l_position_sample;
         if (peak_value != NULL) *peak_value = l_peak_ad_value;
         if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(l_position_sample, id_vch);
         if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(l_position_sample, id_vch);
         result = 1;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferScanLastFFTData_Magnitude (   unsigned long *index_trigger,
                                                   unsigned long *index_auxiliar,
                                                   unsigned int *index_frequency_max,
                                                   float *main_frequency,
                                                   int id_vch)
{
CPtr *result = NULL;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferLastFFTData_Magnitude ( index_trigger,
   //                                                                        index_auxiliar,
   //                                                                        index_frequency_max,
   //                                                                        main_frequency);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferScanLastFFTData_Magnitude (  short int *data,
                                             unsigned long size_data,
                                             unsigned long *n_data,
                                             unsigned long *index_trigger,
                                             unsigned long *index_auxiliar,
                                             unsigned int *index_frequency_max,
                                             float *main_frequency,
                                             int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (gb_buffer_dsp_lock) return result;
   if (n_data != NULL) *n_data = 0;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferLastFFTData_Magnitude (  data,
   //                                                                           size_data,
   //                                                                           n_data,
   //                                                                           index_trigger,
   //                                                                           index_auxiliar,
   //                                                                           index_frequency_max,
   //                                                                           main_frequency)) < 0)
   //      return RLOG(result);
   //}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferScanLastFFTData_Phase ( unsigned long *index_trigger,
                                             unsigned long *index_auxiliar,
                                             unsigned int *index_frequency_max,
                                             float *main_frequency,
                                             int id_vch)
{
CPtr *result = NULL;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferLastFFTData_Phase (  index_trigger,
   //                                                                     index_auxiliar,
   //                                                                     index_frequency_max,
   //                                                                     main_frequency);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferScanLastFFTData_Phase (   short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          unsigned long *index_trigger,
                                          unsigned long *index_auxiliar,
                                          unsigned int *index_frequency_max,
                                          float *main_frequency,
                                          int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (gb_buffer_dsp_lock) return result;
   if (n_data != NULL) *n_data = 0;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferLastFFTData_Phase (   data,
   //                                                                        size_data,
   //                                                                        n_data,
   //                                                                        index_trigger,
   //                                                                        index_auxiliar,
   //                                                                        index_frequency_max,
   //                                                                        main_frequency)) < 0)
   //      return RLOG(result);
   //}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long UT_GetBufferScanEncoder (int id_encoder, unsigned long index_trg, unsigned long index_aux)
{
long result = 0;

    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[0] != NULL && gb_virtual_channel[0]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[0]->buffer_hwut_->GetEncoderValue(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferScanEncoderIndex (int id_encoder, unsigned long index_trg, unsigned long index_aux)
{
unsigned long result = 0;

    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[0] != NULL && gb_virtual_channel[0]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[0]->buffer_hwut_->GetEncoderIndex(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetBufferScanEncoderDistance (int id_encoder, unsigned long index_trg, unsigned long index_aux)
{
long steps = 0;
float result = 0;

    steps = UT_GetBufferScanEncoder(id_encoder, index_trg, index_aux);
    if (id_encoder >= 0 && id_encoder < gb_encoder_steps_mm.size()) result = steps / (float)gb_encoder_steps_mm[id_encoder];
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long UT_GetBufferScanLastEncoder (int id_encoder, unsigned long *index_trg, unsigned long *index_aux)
{
    unsigned long result = 0;

    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[0] != NULL && gb_virtual_channel[0]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[0]->buffer_hwut_->GetEncoderValueLast(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long UT_GetLastEncoderSteps (int id_encoder, int id_vch)
{
long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && id_encoder < gb_virtual_channel[id_vch]->acq_data->encoder_value.size())
      result = gb_virtual_channel[id_vch]->acq_data->encoder_value[id_encoder];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetLastEncoderIndex (int id_encoder, int id_vch)
{
long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && id_encoder < gb_virtual_channel[id_vch]->acq_data->encoder_index.size())
      result = gb_virtual_channel[id_vch]->acq_data->encoder_index[id_encoder];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetLastEncoderPosition (int id_encoder, int id_vch)
{
float result;
long encoder_steps = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;   
   if (id_vch < gb_virtual_channel.size() && id_encoder < gb_virtual_channel[id_vch]->acq_data->encoder_value.size())
      encoder_steps = gb_virtual_channel[id_vch]->acq_data->encoder_value[id_encoder];

   if (id_encoder < gb_encoder_steps_mm.size() && gb_encoder_steps_mm[id_encoder] > 0)
      result = (float)encoder_steps / gb_encoder_steps_mm[id_encoder];
   else result = (float)encoder_steps;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short UT_GetLastAcqCounter (int id_vch)
{
unsigned short result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;  
   if (gb_buffer_acq != NULL) result = gb_buffer_acq->GetLastAcqCounter(id_vch);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferAcqCounter (unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetAcqCounter(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferTrgCounter(unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetTrgCounter(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferTrgCounterLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetAcqCounterLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferAcqCounterLast(unsigned long *index_trg, unsigned long *index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetAcqCounterLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferTimeStamp (unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetTimeStamp(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferTimeStampLast (unsigned long *index_trg, unsigned long *index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetTimeStampLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long UT_GetBufferEncoderValue( unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch)
{
    long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetEncoderValue(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
long UT_GetBufferEncoderValueLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch)
{
    long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetEncoderValueLast(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferEncoderIndex(unsigned long index_trg, unsigned long index_aux, int id_encoder, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetEncoderIndex(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferEncoderIndexLast(unsigned long* index_trg, unsigned long* index_aux, int id_encoder, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetEncoderIndexLast(index_trg, index_aux, id_encoder);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short UT_GetBufferTriggerError (unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned short result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetTriggerError(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short UT_GetBufferTriggerErrorLast (unsigned long *index_trg, unsigned long *index_aux, int id_vch)
{
    unsigned short result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetTriggerErrorLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short UT_GetBufferHWFreeMemoryLast(unsigned long *index_trg, unsigned long *index_aux, int id_vch)
{   
    unsigned short result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetFreeMemoryLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short UT_GetBufferHWFreeMemory(unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned short result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetFreeMemory(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferUserTagLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch)
{
    unsigned long result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetUserTagLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBufferUserTag(unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned short result = 0;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetUserTag(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char UT_GetBufferDataLost(unsigned long index_trg, unsigned long index_aux, int id_vch)
{
    unsigned char result = 1;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetDataLost(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char UT_GetBufferDataLostLast(unsigned long* index_trg, unsigned long* index_aux, int id_vch)
{
    unsigned char result = 1;

    if (id_vch < 0) id_vch = 0;
    if (gb_virtual_channel.size() > 0 && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
        result = gb_virtual_channel[id_vch]->buffer_hwut_->GetDataLostLast(index_trg, index_aux);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanSWGatePeakADValue_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (id_vch < gb_buffer_scan_dsp.size() &&  gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetCScanSWGatePeakADValue_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanSWGatePositionSample_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (id_vch < gb_buffer_scan_dsp.size() &&  gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetCScanSWGatePositionSample_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanSWGateAlarm_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (id_vch < gb_buffer_scan_dsp.size() &&  gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetCScanSWGateAlarm_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferScanSWGate_PeakADValue (int gate, int id_vch)
{
CPtr *result = NULL;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferSWGate_PeakADValue(gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferPartialCScanSWGate_PeakADValue ( short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch, int index_auxiliar)
{
int result = EUT_NONE;

   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (gb_buffer_hwut_lock) return result;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->DSP_GetBufferSWGate_PeakADValue(data, size_data, n_data, NULL, NULL, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanSWGate_PeakADValue ( short int *data,
                                          unsigned long size_data,
                                          unsigned long *n_data,
                                          int id_gate,
                                          int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if ((result = UT_GetBufferPartialCScanSWGate_PeakADValue (  data,
                                                               size_data,
                                                               n_data,
                                                               id_gate,
                                                               id_vch,
                                                               0)) < 0)
      return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CPtr *UT_GetPtrBufferScanSWGate_PositionSample (int id_gate, int id_vch)
{
CPtr *result = NULL;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetPtrBufferSWGate_PositionSample(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanSWGate_PositionSample ( short int *data,
                                             unsigned long size_data,
                                             unsigned long *n_data,
                                             int id_gate,
                                             int id_vch)
{
int result = EUT_NONE;

   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (gb_buffer_hwut_lock) return result;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->DSP_GetBufferSWGate_PositionSample(data, size_data, n_data, NULL, NULL, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanSWGate_Alarm (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch)
{
int result = EUT_NONE;

   if (n_data != NULL) *n_data = 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (gb_buffer_hwut_lock) return result;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->DSP_GetBufferSWGate_Alarm(data, size_data, n_data, NULL, NULL, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferSWGate_Alarm(unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
   int result = 0;
   short int l_peak_ad_value = 0;
   short int l_position_sample = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetBuffer_SWGate_Alarm(index_trigger, index_auxiliar, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferSWGate (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, unsigned short* end_sample, float* peak_value, float* position_time, float* position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
int result = 0;
short int l_peak_ad_value = 0;
short int l_position_sample = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;   
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetBuffer_SWGate(&l_peak_ad_value, &l_position_sample, start_sample, end_sample, alarm, index_trigger, index_auxiliar, id_gate)) < 0)
         return RLOG(result);
   }

   if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
   if (position_sample != NULL) *position_sample = l_position_sample;
   if (peak_value != NULL) *peak_value = UT_ADDataToValue(l_peak_ad_value, id_vch);
   if (position_time != NULL) *position_time = UT_SamplesToTime_AScan(l_position_sample, id_vch);
   if (position_distance != NULL) *position_distance = UT_SamplesToDistance_AScan(l_position_sample, id_vch);

   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferSWGate_MultiplePeaks(short int* peak_ad_value, short int* position_sample, unsigned short* start_sample, float* peak_value, float* position_time, float* position_distance, unsigned short* alarm, int n_peaks, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
   int i, result = 0;
   unsigned long n_data = 0;

   if (peak_ad_value == NULL || position_sample == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetBuffer_SWGate_MultiplePeaks(peak_ad_value, position_sample, start_sample, alarm, n_peaks, index_trigger, index_auxiliar, id_gate)) < 0)
         return RLOG(result);
      n_data = result > n_peaks ? n_peaks : result;
   }

   if (peak_value != NULL)
   {
      for (i=0; i< n_data; i++) peak_value[i] = UT_ADDataToValue(peak_ad_value[i], id_vch);
   }
   if (position_time != NULL)
   {
      for (i = 0; i < n_data; i++) position_time[i] = UT_ADDataToValue(position_sample[i], id_vch);
   }
   if (position_distance != NULL)
   {
      for (i = 0; i < n_peaks; i++) position_distance[i] = UT_SamplesToDistance_AScan(position_sample[i], id_vch);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferSWGateValue(float *ptr_peak, float *ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
   int result = 0;
   //short int peak, position;

   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
   if ((result = UT_GetBufferSWGate(NULL, NULL, ptr_start_sample, NULL, ptr_peak, NULL, ptr_position, ptr_alarm, index_trigger, index_auxiliar, id_gate, id_vch)) < 0) return RLOG(result);
   //if ((result = UT_GetBufferSWGate(&peak, &position, ptr_start_sample, ptr_alarm, index_trigger, index_auxiliar, id_gate, id_vch)) < 0) return RLOG(result);
   //if (ptr_peak != NULL) *ptr_peak = gb_virtual_channel[id_vch]->PeakADValueToAmplitude(peak);
   //if (ptr_position != NULL) *ptr_position = gb_virtual_channel[id_vch]->SamplesToDistance(position);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanHWGate_PeakADValue (short int *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch)
{
int result = EUT_NONE;

   if (gb_hw_gate_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (gb_buffer_hwut_lock) return result;
   if (n_data != NULL) *n_data = 0;

   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGate_PeakADValue(data, size_data, n_data, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanHWGate_PeakADValue_int8 (__int8 *data, unsigned long size_data, unsigned long *n_data, int id_gate, int id_vch)
{
int result = EUT_NONE;

   if (gb_hw_gate_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (gb_buffer_hwut_lock) return result;
   if (n_data != NULL) *n_data = 0;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL && gb_buffer_scan_dsp[id_vch]->Enabled_LOG())
   //{
   //   if ((result = gb_buffer_scan_dsp[id_vch]->GetBufferLOGHwCScanData (data, size_data, n_data, id_gate)) < 0)
   //      return RLOG(result);
   //}
   //else 
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGate_PeakADValue(data, size_data, n_data, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanHWGate_PositionSample ( short int *data,
                                             unsigned long size_data,
                                             unsigned long *n_data,
                                             int id_gate,
                                             int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (gb_buffer_hwut_lock) return result;
   if (n_data != NULL) *n_data = 0;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGate_PositionSample(data, size_data, n_data, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferCScanHWGate_Alarm ( short int *data,
                                    unsigned long size_data,
                                    unsigned long *n_data,
                                    int id_gate,
                                    int id_vch)
{
int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (gb_buffer_hwut_lock) return result;
   if (n_data != NULL) *n_data = 0;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBufferHWGate_Alarm(data, size_data, n_data, id_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferHWGate (short int *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
int result = 0;
short int l_peak_ad_value = 0, l_position_sample = 0;

   if (gb_hw_gate_data_format != ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (gb_buffer_hwut_lock) return result;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetPtrBufferHWGate(   &l_peak_ad_value,
                                                                                    &l_position_sample,
                                                                                    start_sample,
                                                                                    alarm,
                                                                                    index_trigger,
                                                                                    index_auxiliar,
                                                                                    id_gate)) < 0)
         return RLOG(result);
      if (peak_ad_value != NULL) *peak_ad_value = l_peak_ad_value;
      if (position_sample != NULL) *position_sample = l_position_sample;
      if (peak_value != NULL) *peak_value = UT_ADDataToValue(l_peak_ad_value, id_vch);
      if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(l_position_sample, id_vch);
      if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(l_position_sample, id_vch);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferHWGate_int8 (__int8 *peak_ad_value, short int *position_sample, unsigned short *start_sample, float *peak_value, float *position_time, float *position_distance, unsigned short *alarm, unsigned long index_trigger, unsigned long index_auxiliar, int id_gate, int id_vch)
{
int result = 0;
short int l_peak_ad_value = 0, l_position_sample = 0;

   if (gb_hw_gate_data_format == ACQ_DATA_FORMAT_int16) return ELOG(charEUT_DataFormat, EUT_DataFormat);
   if (gb_buffer_hwut_lock) return result;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->buffer_hwut_->GetPtrBufferHWGate(   &l_peak_ad_value,
                                                                                    &l_position_sample,
                                                                                    start_sample,
                                                                                    alarm,
                                                                                    index_trigger,
                                                                                    index_auxiliar,
                                                                                    id_gate)) < 0)
         return RLOG(result);
      if (peak_ad_value != NULL) *peak_ad_value = (__int8)l_peak_ad_value;
      if (position_sample != NULL) *position_sample = l_position_sample;
      if (peak_value != NULL) *peak_value = UT_ADDataToValue(l_peak_ad_value, id_vch);
      if (position_time != NULL) *position_time = UT_SamplesToTime_HWGate(l_position_sample, id_vch);
      if (position_distance != NULL) *position_distance = UT_SamplesToDistance_HWGate(l_position_sample, id_vch);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned int UT_GetFFTGateStart(int id_vch)
{
unsigned int result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTGateStart();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned int UT_GetFFTGateEnd(int id_vch)
{
unsigned int result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTGateEnd();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetFFTGateStartFrequency(int id_vch)
{
float result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTGateStartFrequency();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetFFTGateWidthFrequency(int id_vch)
{
float result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTGateWidthFrequency();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetFFTGateEndFrequency(int id_vch)
{
float result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTGateEndFrequency();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetFFTPointsNumber(int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTPointsNumber();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetFFTFrequencyResolution(int id_vch)
{
float result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTFrequencyResolution();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetFFTSignalType(int id_vch)
{
int result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = gb_buffer_scan_dsp[id_vch]->GetFFTSignalType();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEnabled_FFT(int id_vch)
{
int result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   //if (gb_buffer_dsp_lock) return result;
   //if (id_vch < gb_buffer_scan_dsp.size() && gb_buffer_scan_dsp[id_vch] != NULL)
   //   result = (int)gb_buffer_scan_dsp[id_vch]->Enabled_FFT();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetWaveletEnable(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
        return ELOG(charEUT_IdVirtualChannel, EUT_IdVirtualChannel);

    return gb_virtual_channel[id_vch]->buffer_hwut_->GET_WaveletEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetLogarithmicRepresentation(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->GET_LogarithmicRepresentation();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetAuxiliarScanLineSelected(int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (gb_buffer_acq != NULL)
      return gb_buffer_acq->GetAuxiliarScanLineSelected(id_vch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAuxiliarEncoderEnabled(void)
{
    //return gb_auxiliar_scan_enabled;
   if (gb_buffer_acq != NULL) return gb_buffer_acq->GetAuxiliarEncoderEnabled();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAuxiliarAxisEnabled(void)
{
    return gb_auxiliar_scan_enabled;
    //if (gb_buffer_acq != NULL)
    //   return gb_buffer_acq->GetAuxiliarEncoderEnabled();
    //return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemory_BufferDifraScope(void)
{
   if (gb_buffer_hw != NULL)
      return gb_buffer_hw->GetMemory_BufferDifraScope();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemoryUsed_BufferDifraScope(void)
{
   if (gb_buffer_hw != NULL)
      return gb_buffer_hw->GetMemoryUsed_BufferDifraScope();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemoryUsed_BufferAcquisitions(void)
{
   if (gb_buffer_hw != NULL)
      return gb_buffer_hw->GetMemoryUsed_BufferAcquisitions();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemoryUsed_BufferAcquisitionsNumber(void)
{
   if (gb_buffer_hw != NULL)
      return gb_buffer_hw->GetMemoryUsed_BufferAcquisitionsNumber();
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemoryUsed_BufferFrames(int id_vch)
{
   int i;
   unsigned long result = 0;

   if (gb_buffer_hwut_lock) return result;
   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         result += gb_virtual_channel[i]->buffer_frame_->Size();
   }
   return result;

   //if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   //   return gb_virtual_channel[id_vch]->buffer_frame_->Size();
   //return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemoryUsed_BufferFramesNumber(int id_vch)
{
   int i;
   unsigned long result = 0;

   if (gb_buffer_hwut_lock) return result;
   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         result += gb_virtual_channel[i]->buffer_frame_->Counter();
   }
   return result;

   //if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_frame_ != NULL)
   //   return gb_virtual_channel[id_vch]->buffer_frame_->Counter();
   //return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemory_AcquisitionDataChannel(void)
{
int i;
unsigned long result = 0;

   if (gb_buffer_hwut_lock) return result;
   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         result += gb_virtual_channel[i]->buffer_hwut_->GetMemory();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetMemory_DSPDataChannel(void)
{
unsigned long result = 0;

   //if (gb_buffer_dsp_lock) return result;
   //for (i=0; i<gb_buffer_scan_dsp.size(); i++)
   //{
   //   if (gb_buffer_scan_dsp[i] != NULL)
   //      result += gb_buffer_scan_dsp[i]->GetMemory();
   //}
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectAcquisitionData_AScan (void)
{
int i;
bool result = false;

   if (gb_buffer_hwut_lock) return result;
   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->buffer_hwut_ != NULL)
         result = gb_virtual_channel[i]->buffer_hwut_->SelectAcquisitionData_AScan();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_HWCircularBuffer (void)
{
   if (gb_buffer_hw != NULL) return gb_buffer_hw->SelectLogData_HWCircularBuffer();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_AcqBufferCounter (void)
{
   if (gb_buffer_hw != NULL) return gb_buffer_hw->SelectLogData_AcqBufferCounter();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_AcqEncoder (void)
{
//   if (gb_buffer_hw != NULL) return gb_buffer_hw->SelectLogData_AcqEncoder();
   return gb_log_acq_encoder;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_AcqBufferSize (void)
{
   if (gb_buffer_hw != NULL) return gb_buffer_hw->SelectLogData_AcqBufferSize();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_AcqBufferNumber (void)
{
   if (gb_buffer_hw != NULL) return gb_buffer_hw->SelectLogData_AcqBufferNumber();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_GetSelectLogData_GetBufferCounter (void)
{
   if (gb_buffer_acq != NULL) return gb_buffer_acq->SelectLogData_GetBufferCounter();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanCarriageReturn(void)
{
int result = 0;

   if (gb_buffer_acq != NULL) result = gb_buffer_acq->GetScanCarriageReturn() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanStartLeft(void)
{
int result = 0;

   if (gb_buffer_acq != NULL) result = gb_buffer_acq->GetScanStartLeft() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetScanStartUp(void)
{
int result = 0;

   if (gb_buffer_acq != NULL) result = gb_buffer_acq->GetScanStartUp() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetFullMemoryTimes(void)
{
unsigned long result = 0;

   if (gb_process_acq_scan != NULL) result = gb_process_acq_scan->GetFullMemoryTimes();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEndScan(void)
{
int result = 1;

   if (gb_buffer_acq != NULL && !gb_buffer_acq->GetAppEndScan())
      result = 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetOutStartLineScan(void)
{
int result = 0;

   if (gb_buffer_acq != NULL)
      result = gb_buffer_acq->GetOutOfStartLine();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetOutEndLineScan(void)
{
int result = 0;

   if (gb_buffer_acq != NULL)
      result = gb_buffer_acq->GetOutOfEndLine();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetBScanDataNumber (int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      result = gb_virtual_channel[id_vch]->buffer_hwut_->GetBScanBufferCapacity();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanHWGatePeakADValue_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      result = gb_virtual_channel[id_vch]->buffer_hwut_->GetCScanHWGatePeakADValue_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanHWGatePositionSample_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      result = gb_virtual_channel[id_vch]->buffer_hwut_->GetCScanHWGatePositionSample_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetCScanHWGateAlarm_DataNumber (int id_gate, int id_vch)
{
unsigned long result = 0;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL && gb_virtual_channel[id_vch]->buffer_hwut_ != NULL)
      result = gb_virtual_channel[id_vch]->buffer_hwut_->GetCScanHWGateAlarm_BufferCapacity(id_gate);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetFileScanDataEnabled(void)
{
   return gb_fs_enabled;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetFileLogEnabled(void)
{
   return LOG_GetEnabledFile();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAcquisitionsToEndLine (void)
{
int result = 0;

   if (gb_process_acq_scan != NULL)
      result = (int)gb_process_acq_scan->GetAcquisitionsToEndLine();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetSWGain (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return (float)ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->sw_gain;
}
// -----------------------------------------------------------------------------
/**
 Devuelve el canal virtual seleccinado previamente por la función \c ST_SetSelectedVirtualChannel()

 @return Canal virtual actualmente seleccionado.\n
         Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_GetSelectedVirtualChannel (void)
{
   return gb_selected_virtual_channel;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAuxliarIndexLast (int id_vch)
{
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;    
   if (id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL || gb_virtual_channel[id_vch]->buffer_hwut_ == NULL)
      return ELOG(charEUT_CH, EUT_CH);
   return gb_virtual_channel[id_vch]->buffer_hwut_->buffer_data_->GetAuxiliarIndexLast();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetBufferMaximumADValue (short int *data, int id_vch)
{
int result;
CAcqData *ptr_data;

	if (!gb_hw_opened) return 0;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch >= gb_virtual_channel.size()) return ELOG(charEUT_CH,EUT_CH);
   if (data == NULL) return ELOG(charEUT_RANGE,EUT_RANGE);
   if (gb_buffer_hw == NULL) return 0;

   ptr_data = gb_virtual_channel[id_vch]->acq_data;

	if (ptr_data->update || ptr_data->flg_max_ad_value)
	{
		if ((result = gb_buffer_hw->DecoDataBuffer()) < 0) return RLOG(result);
      if (result == 0) return 0;
	}
   *data = ptr_data->max_ad_value;
   ptr_data->flg_max_ad_value = true;
	return ptr_data->idx_max_ad_value;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetNetConfig(char* ip_address, int* tcp_port, int* udp_port)
{
   int result;
   struct network_parameters_s net_params;

   if ((result = HW_RDConnectionConfig(&net_params)) < 0)
      return RLOG(result);

   if (ip_address != NULL)
      sprintf(ip_address, "%d.%d.%d.%d", net_params.difrascope_IP[0], net_params.difrascope_IP[1], net_params.difrascope_IP[2], net_params.difrascope_IP[3]);
   if (tcp_port != NULL) *tcp_port = net_params.tcp_port;
   if (udp_port != NULL) *udp_port = net_params.remote_udp_port;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSWGateFirstLinked(int id_gate, int *id_linked_gate, int id_vch)
{
   int result = EUT_NONE;

   if (id_linked_gate != NULL) *id_linked_gate = -1;
   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEMAFilter(int *enabled, float*factor, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetEMAFilter(enabled, factor)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetSMAFilter(int* enabled, int* kernel, int id_vch)
{
   int result = EUT_NONE;

   if (id_vch < 0) id_vch = gb_selected_virtual_channel;
   if (id_vch < gb_virtual_channel.size() && gb_virtual_channel[id_vch] != NULL)
   {
      if ((result = gb_virtual_channel[id_vch]->BUFFER_GetSMAFilter(enabled, kernel)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetTriggerErrorPRFCounter(void)
{
    return gb_trg_error_prf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetTriggerErrorNoArmedCounter(void)
{
    return gb_trg_error_no_armed;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long UT_GetTriggerErrorNoMemoryCounter(void)
{
    return gb_trg_error_no_memory;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetOffsetLine(void)
{
    if (gb_virtual_channel.size() > 0) return gb_virtual_channel[0]->OffsetLine();
    return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderStepTableConfig(unsigned short* index_sel, unsigned short* encoder_sel, int* index_offset, int* index_start, int* index_end, unsigned long* index_interval, unsigned short* reset_encoder_enabled, unsigned long *filter_encoder_value, unsigned short *log_enabled)
{
	if (index_sel != NULL) *index_sel = hw_gb.encoderStep.index_sel;
    if (encoder_sel != NULL) *encoder_sel = hw_gb.encoderStep.encoder_sel;
    if (index_offset != NULL) *index_offset = hw_gb.encoderStep.index_offset;
    if (index_start!= NULL) *index_start = hw_gb.encoderStep.index_start;
    if (index_end != NULL) *index_end = hw_gb.encoderStep.index_end;
    if (index_interval != NULL) *index_interval = hw_gb.encoderStep.index_interval;
    if (filter_encoder_value != NULL) *filter_encoder_value = hw_gb.encoderStep.filter_encoder_value;
    if (log_enabled != NULL) *log_enabled = hw_gb.encoderStep.log_enabled;
    return hw_gb.encoderStep.enabled;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderStepTableEnabled(void)
{
    return hw_gb.encoderStep.enabled;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetEncoderStep(uint32 encoder_index)
{
    if (hw_gb.encoderStep.enabled) return hw_gb.GetEncoderStepTable(encoder_index);
    else return gb_encoder_scan_resolution_steps[gb_encoder_trigger];
}
//int UT_GetEncoderStep(vector<uint32>&encoder_index)
//{
//    if (hw_gb.encoderStep.enabled) return hw_gb.GetEncoderStepTable(encoder_index);
//    else return gb_encoder_scan_resolution_steps[gb_encoder_trigger];
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAScanAlignmentEnabled(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentEnabled();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetAScanAlignmentThreshold(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentThreshold();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetAScanAlignmentStartDistance(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentStartDistance();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetAScanAlignmentStartTime(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentStartTime();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAScanAlignmentStartSamples(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentStartSamples();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetAScanAlignmentEndDistance(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentEndDistance();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float UT_GetAScanAlignmentEndTime(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentEndTime();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAScanAlignmentEndSamples(int id_vch)
{
    if (id_vch < 0) id_vch = gb_selected_virtual_channel;
    if (id_vch < 0 || id_vch >= gb_virtual_channel.size() || gb_virtual_channel[id_vch] == NULL) return ELOG(charEUT_CH, EUT_CH);
    return gb_virtual_channel[id_vch]->GetAScanAlignmentEndSamples();
}




























