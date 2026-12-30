// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <string>  
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_vch_config.h"
#include "ut_reg.h"
#include "ut_alog.h"
#include "cfg_hw.h"
//#include "c_buffer_scan_dsp.h"
#include "vch_error_code.h"
#include "log.h"
#include "buffer_data.h"
#include "utils.h"
#include "hwdsc.h"
#include "hwdsc_reg.h"
#include "hwdsc_load.h"
#include "c_xml_config.h"
#include "apiut.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_LogarithmicRepresentation(int data)
{
int result;

   if (buffer_hwut_ != NULL && (result = buffer_hwut_->SET_LogarithmicRepresentation(data)) < 0)
      return RLOG(result);
   cfg_.logarithmic_representation = buffer_hwut_->GET_LogarithmicRepresentation() == 1 ? true : false;
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_WaveletEnabled(int data)
{
    int result;

    if (buffer_hwut_ != NULL)
    {
        if ((result = buffer_hwut_->SET_WaveletEnabled(data)) < 0) return RLOG(result);
        buffer_hwut_->HilbertEnabled(cfg_.sw_hilbert);
    }    
    cfg_.wavelet_enabled = data != 0;
    return EVCH_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::GET_TGCInterpolatedPointsDistance(float* distance, float* gain, int mem_size)
{
   int i, result = 0;
   float* t = NULL;

   if ((t = (float*)Malloc(mem_size * sizeof(float))) == NULL) return ELOG(charEVCH_NoMemory, EVCH_NoMemory);
   try
   {
      if ((result = GET_TGCInterpolatedPointsTime(t, gain, mem_size)) < 0) return RLOG(result);
      for (i = 0; i < result; i++) distance[i] = TimeToDistance(t[i]);
   }
   __finally
   {
      if (t != NULL) free(t);
   }
   return result;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CVirtualChannel::BUFFER_SetLeftShift(bool data)
{
   if (buffer_hwut_ != NULL) buffer_hwut_->SetLeftShift(data);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CVirtualChannel::BUFFER_SelectAcquisitionData_HWGate(bool data)
{
   if (buffer_hwut_ != NULL) buffer_hwut_->SelectAcquisitionData_HWGate(data);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CVirtualChannel::BUFFER_MemoryResize_HWGate(int data)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL) result = buffer_hwut_->MemoryResize_HWGate(data);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_MemoryResize(void)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->UpdateConfig()) < 0) return RLOG(result);
      buffer_hwut_->Clear();
   }
   return result;
}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CVirtualChannel::BUFFER_ACQ_UpdateConfig(void)
//{
//   int result = EVCH_NONE;
//
//   if (buffer_frame_ != NULL)
//   {
//      if ((result = buffer_frame_->UpdateConfig()) < 0)
//         return RLOG(result);
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_MemoryFree(void)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->MemoryFree()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_UpdateMemoryResize(void)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->UpdateMemoryResize()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::BUFFER_Clear(void)
{
   if (buffer_hwut_ != NULL) buffer_hwut_->Clear();
   if (buffer_frame_ != NULL) buffer_frame_->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::BUFFER_DSP_Clear(void)
{
    if (buffer_hwut_ != NULL) buffer_hwut_->DSP_Clear();
    if (buffer_frame_ != NULL) buffer_frame_->Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CVirtualChannel::BUFFER_Print(FILE* f)
{
unsigned long result = 0;

   if (buffer_hwut_ != NULL) result = buffer_hwut_->Print(f);
   if (buffer_frame_ != NULL) result = buffer_frame_->Print(f);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_LoadAcquisition(C_FAT* fat)
{
   int result = EUT_NONE;

   if (buffer_hwut_ != NULL) result = buffer_hwut_->LoadAcquisition(fat);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetBuffer_SWGate_Alarm(unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetBufferSWGate_Alarm(index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetBuffer_SWGate(short int* peak_ad_value, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetBufferSWGate(peak_ad_value, position, start_sample, end_sample, alarm, index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetBuffer_SWGate_MultiplePeaks(short int *peak_ad_value, short int *position, unsigned short* start_sample, unsigned short* alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, int gate, bool safe_access)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetBufferSWGate_MultiplePeaks(peak_ad_value, position, start_sample, alarm, n_peaks, index_trg, index_aux, gate, safe_access)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_SetLinkedSWGate(int id_gate, int id_linked_gate)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_SetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetLinkedSWGate(int id_gate, int *id_linked_gate)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetLinkedSWGate(id_gate, id_linked_gate)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_SetEMAFilter(int enabled, float factor)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_SetEMAFilter(enabled, factor)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_SetSMAFilter(int enabled, int kernel)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_SetSMAFilter(enabled, kernel)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetEMAFilter(int *enabled, float *factor)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetEMAFilter(enabled, factor)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_GetSMAFilter(int* enabled, int* kernel)
{
   int result = EVCH_NONE;

   if (buffer_hwut_ != NULL)
   {
      if ((result = buffer_hwut_->DSP_GetSMAFilter(enabled, kernel)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_SWGateStartSamples(int gate)
{
   return DistanceToSamples_AScan(cfg_.sw_gate[gate].start_distance);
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
float CVirtualChannel::GET_HWGateWidthDistance(int gate)
{
   float result = 0;
   int width_sample;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
#else
      float start, end;

	  end = USC_GetEndGate(gate, cfg_.id);
	  start = USC_GetStartGate(gate, cfg_.id);
	  if ((result = UT_TimeToDistance(end - start, cfg_.id)) < 0) return (float)RLOG(result);
      return result;
#endif
   }
   else
   {
	   if ((width_sample = DSC_GetGateWidthSamples(gate, cfg_.id)) < 0) return (float)RLOG(width_sample);
      if ((result = SamplesToTime_HWGate(width_sample)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) cfg_.hw_gate[gate].width_time = result;
      if ((result = TimeToDistance(result)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) cfg_.hw_gate[gate].width_distance = result;
   }
   return result;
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
float CVirtualChannel::GET_HWGateWidthTime(int gate)
{
   float wtime = 0, result = 0;//, start, end;
   int width_sample;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return (float)ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float start, end;

	  end = USC_GetEndGate(gate, cfg_.id);
      start = USC_GetStartGate(gate, cfg_.id);
	  return end - start;
#endif  
   }
   else
   {
      if ((width_sample = DSC_GetGateWidthSamples(gate, cfg_.id)) < 0) return (float)RLOG(width_sample);
      if ((wtime = SamplesToTime_HWGate(width_sample)) < 0) return (float)RLOG(wtime);
      if (gate >= 0 && gate < DSCHW_N_GATES) cfg_.hw_gate[gate].width_time = result;
      if ((result = TimeToDistance(result)) < 0) return (float)RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES) cfg_.hw_gate[gate].width_distance = result;
   }
   return wtime;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_SWGateWidthSamples(int gate)
{
   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE, EUT_RANGE);
   return DistanceToSamples_AScan(cfg_.sw_gate[gate].width_distance);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_SWGateThresholdAD(int gate)
{
   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEUT_RANGE, EUT_RANGE);
   return ValueToADData(cfg_.sw_gate[gate].threshold);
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
int CVirtualChannel::GET_AcqMode(void)
{
   int result = 0;

   if (cfg_.alog_enabled) return 0;
   if (cfg_.rectified > 1) return cfg_.rectified;
   if (buffer_hwut_ != NULL && buffer_hwut_->GET_WaveletEnabled() == 1 && cfg_.wavelet_hilbert) return 1;
   if (cfg_.sw_hilbert == 1) return ACQ_MODE_SW_HILBERT;
   if ((result = DSC_GetAcqMode(cfg_.id)) < 0) return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_LogarithmicRepresentation(void)
{
   int result = 0;

   if (buffer_hwut_ != NULL) result = buffer_hwut_->GET_LogarithmicRepresentation();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GET_LogDynamicRange(float* data)
{
   *data = 0;
   if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (cfg_.alog_enabled)
   {
      if (cfg_hw == NULL) return ELOG(charEVCH_SYSTEM_NULL, EVCH_SYSTEM_NULL);
      *data = cfg_hw->ALOG_GetDynamicRange(cfg_.rx);
   }
   else if (buffer_hwut_ != NULL) *data = buffer_hwut_->GET_LogarithmicDynamicRange();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateStartDistance(int gate, float data)
{
    int result;

   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
   cfg_.sw_gate[gate].start_distance = data;
   cfg_.sw_gate[gate].start_time = DistanceToTime(data);
   cfg_.sw_gate[gate].start_sample = DistanceToSamples_AScan(data);
   if (UT_Acquiring() == 1)
   {
       if ((result = BUFFER_UpdateConfig_SWGate()) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, int id_gate)
{
    int result;

    if (id_gate < 0 || id_gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
    cfg_.sw_gate[id_gate].rangeList.push_back({
        {static_cast<unsigned short>(DistanceToSamples_AScan(start)), static_cast<unsigned short>(DistanceToSamples_AScan(end))},
        static_cast<unsigned short>(UT_DistanceToTriggerLine(startTrg)),
        static_cast<unsigned short>(UT_DistanceToTriggerLine(endTrg)),
        static_cast<unsigned short>(UT_DistanceToAuxiliaryLine(startAux)),
        static_cast<unsigned short>(UT_DistanceToAuxiliaryLine(endAux))
    });
    //if (UT_Acquiring() == 1)
    //{
    //    if ((result = BUFFER_UpdateConfig_SWGate()) < 0) return RLOG(result);
    //}
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SWGateRangeListClear(int id_gate)
{
    int result;

    if (id_gate < 0 || id_gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
    cfg_.sw_gate[id_gate].rangeList.clear();
    if ((result = BUFFER_UpdateConfig_SWGate(id_gate)) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SWGateRangeListCreateImage(int id_gate)
{
    int result;

    if (id_gate < 0 || id_gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
    if ((result = BUFFER_CreateRangeImage_SWGate(id_gate)) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SWGateRangeListEnabled(bool data, int id_gate)
{
    int result;

    if (id_gate < 0 || id_gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
	cfg_.sw_gate[id_gate].rangeListEnabled = data;
    if ((result = BUFFER_UpdateConfig_SWGate(id_gate)) < 0) return RLOG(result);
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateStartTime(int gate, float data)
{
   int result;

   if ((result = SET_SWGateStartDistance(gate, TimeToDistance(data))) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateStartSamples(int gate, int data)
{
   int result;

   if ((result = SET_SWGateStartDistance(gate, SamplesToDistance(data))) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateWidthDistance(int gate, float data)
{
    int result;

   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
   if (data <= 0) data = 1;
   cfg_.sw_gate[gate].width_distance = data;
   cfg_.sw_gate[gate].width_time = DistanceToTime(data);
   cfg_.sw_gate[gate].width_sample = DistanceToSamples_AScan(data);;
   if (UT_Acquiring() == 1)
   {
       if ((result = BUFFER_UpdateConfig_SWGate()) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateWidthTime(int gate, float data)
{
   int result;

   if ((result = SET_SWGateWidthDistance(gate, TimeToDistance(data))) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateWidthSamples(int gate, int data)
{
   int result;

   if ((result = SET_SWGateWidthDistance(gate, SamplesToDistance(data))) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateThresholdValue(int gate, float data)
{
    int result;

    if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
    if (cfg_.alog_enabled || cfg_.logarithmic_representation) data = data > 0 ? 0 :  data;
    else if (cfg_.acq_mode > 0 || cfg_.rectified > 0 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) data = data < 0 ? 0 : data;
        //if (cfg_.acq_mode > 0 || cfg_.rectified > 0) data = data < 0 ? 0 : data;
    cfg_.sw_gate[gate].threshold = data;
    cfg_.sw_gate[gate].threshold_ad = ValueToADData(data);
    if (UT_Acquiring() == 1) 
    {
        if ((result = BUFFER_UpdateConfig_SWGate(gate)) < 0) return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::SET_SWGateThresholdAD(int gate, int data)
{
    int result;

   if (gate < 0 || gate >= SW_N_GATES) return ELOG(charEVCH_Parameter, EVCH_Parameter);
   if (cfg_.alog_enabled || cfg_.logarithmic_representation) data = data > 0 ? 0 : data;
   else if (cfg_.acq_mode == 1 || cfg_.rectified > 1 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) data = data < 0 ? 0 : data;
       //if (cfg_.acq_mode > 0 || cfg_.rectified > 0) data = data < 0 ? 0 : data;
   cfg_.sw_gate[gate].threshold_ad = data;
   cfg_.sw_gate[gate].threshold = ADDataToValue(data);
   if (UT_Acquiring() == 1)
   {
       if ((result = BUFFER_UpdateConfig_SWGate()) < 0) return RLOG(result);
   }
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
int CVirtualChannel::SET_HWGateStartDistance(int gate, float data)
{
   int result;   
   
   if ((result = LOAD_HWGateStartDistance(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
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
int CVirtualChannel::LOAD_HWGateStartDistance(int gate, float data)
{
   int result, start_sample;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float start_time, width_time;
      int result;

	  start_time = UT_DistanceToTime(data, cfg_.id);
	  width_time = USC_GetEndGate(gate, cfg_.id) - USC_GetStartGate(gate, cfg_.id);
	  if ((result = USC_SetEndGate(width_time + start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
	  if ((result = USC_SetStartGate(start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      start_sample = DistanceToSamples_HWGate(data);
      if ((result = DSC_LoadGateStartSamples(gate, start_sample, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateWidthSamples(gate, cfg_.hw_gate[gate].width_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].start_distance = data;
         cfg_.hw_gate[gate].start_time = DistanceToTime(data);
         cfg_.hw_gate[gate].start_sample = start_sample;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_HWGateStartTime(int gate, float data)
{
   int result, start_sample;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float start_time, width_time;
      int result;

      start_time = data;
      width_time = USC_GetEndGate(gate, cfg_.id) - USC_GetStartGate(gate, cfg_.id);
      if ((result = USC_SetEndGate(width_time + start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
      if ((result = USC_SetStartGate(start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      start_sample = TimeToSamples_HWGate(data);
      if ((result = DSC_LoadGateStartSamples(gate, start_sample, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateWidthSamples(gate, cfg_.hw_gate[gate].width_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].start_distance = data;
         cfg_.hw_gate[gate].start_time = DistanceToTime(data);
         cfg_.hw_gate[gate].start_sample = start_sample;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_HWGateStartSamples(int gate, int data)
{
   int result, start_sample;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float start_time, width_time;
      int result;

      start_time = data;
      width_time = USC_GetEndGate(gate, cfg_.id) - USC_GetStartGate(gate, cfg_.id);
      if ((result = USC_SetEndGate(width_time + start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
      if ((result = USC_SetStartGate(start_time, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      start_sample = data;
      if ((result = DSC_LoadGateStartSamples(gate, start_sample, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateWidthSamples(gate, cfg_.hw_gate[gate].width_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].start_distance = data;
         cfg_.hw_gate[gate].start_time = DistanceToTime(data);
         cfg_.hw_gate[gate].start_sample = start_sample;
      }
   }
   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateStartTime(int gate, float data)
{
   int result;

   if ((result = LOAD_HWGateStartTime(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EUT_NONE;

//   int result, start_sample;
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//      float start_time, width_time;
//      int result;
//
//	  width_time = USC_GetEndGate(gate, cfg_.id) - USC_GetStartGate(gate, cfg_.id);
//	  if ((result = USC_SetEndGate(width_time + data, gate, cfg_.id)) < 0)
//         return RLOG(result);
//	  if ((result = USC_SetStartGate(data, gate, cfg_.id)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      start_sample = TimeToSamples_HWGate(data);
//      if ((result = DSC_SetGateStartSamples(gate, start_sample, cfg_.id)) < 0) return RLOG(result);      
//      if (gate >= 0 && gate < DSCHW_N_GATES)
//      {
//         cfg_.hw_gate[gate].start_distance = TimeToDistance(data);
//         cfg_.hw_gate[gate].start_time = data;
//         cfg_.hw_gate[gate].start_sample = start_sample;
//      }
//   }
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
int CVirtualChannel::SET_HWGateStartSamples(int gate, int data)
{
   int result;

   if ((result = LOAD_HWGateStartSamples(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EUT_NONE;


//   int result;
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//      float start_time, width_time;
//      int result;
//
//	  width_time = USC_GetEndGate(gate, cfg_.id) - USC_GetStartGate(gate, cfg_.id);
//	  start_time = UT_SamplesToTime_HWGate(data, cfg_.id);
//	  if ((result = USC_SetEndGate(width_time + start_time, gate, cfg_.id)) < 0)
//         return RLOG(result);
//	  if ((result = USC_SetStartGate(start_time, gate, cfg_.id)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      if ((result = DSC_SetGateStartSamples(gate, data, cfg_.id)) < 0) return RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES)
//      {
//         cfg_.hw_gate[gate].start_distance = SamplesToDistance_HWGate(data);
//         cfg_.hw_gate[gate].start_time = DistanceToTime(cfg_.hw_gate[gate].start_distance);
//         cfg_.hw_gate[gate].start_sample = data;
//	  }
//   }
//   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateWidthDistance(int gate, float data)
{  
   int result;

   if ((result = LOAD_HWGateWidthDistance(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EUT_NONE;


//   width_samples;//, start = UT_Acquiring();;
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//      float width_time, end_gate;
//
//      width_time = UT_DistanceToTime(data, id_vch);
//      end_gate = USC_GetStartGate(gate, id_vch) + width_time;
//      if ((result = USC_SetEndGate(end_gate, gate, id_vch)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      width_samples = DistanceToSamples_HWGate(data);
//      if ((result = DSC_SetWidthGate(gate, width_samples, cfg_.id)) < 0) return RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES)
//      {
//         cfg_.hw_gate[gate].width = data;
//         cfg_.hw_gate[gate].width_sample = width_samples;
//      }
//   }
   //return EUT_NONE;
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
int CVirtualChannel::LOAD_HWGateWidthDistance(int gate, float data)
{
   int width_samples, result;//, start = UT_Acquiring();;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float width_time, end_gate;

	  width_time = UT_DistanceToTime(data, cfg_.id);
	  end_gate = USC_GetStartGate(gate, cfg_.id) + width_time;
	  if ((result = USC_SetEndGate(end_gate, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      width_samples = DistanceToSamples_HWGate(data);
      if ((result = DSC_LoadGateWidthSamples(gate, width_samples, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateStartSamples(gate, cfg_.hw_gate[gate].start_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
		   cfg_.hw_gate[gate].width_distance = data;
         cfg_.hw_gate[gate].width_time = DistanceToTime(data);
         cfg_.hw_gate[gate].width_sample = width_samples;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 
*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_HWGateWidthTime(int gate, float data)
{
   int width_samples, result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float width_time, end_gate;

      width_time = data;
      end_gate = USC_GetStartGate(gate, cfg_.id) + width_time;
      if ((result = USC_SetEndGate(end_gate, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      width_samples = TimeToSamples_HWGate(data);
      if ((result = DSC_LoadGateWidthSamples(gate, width_samples, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateStartSamples(gate, cfg_.hw_gate[gate].start_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].width_distance = data;
         cfg_.hw_gate[gate].width_time = DistanceToTime(data);
         cfg_.hw_gate[gate].width_sample = width_samples;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_HWGateWidthSamples(int gate, int data)
{
   int width_samples, result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float width_time, end_gate;

      width_time = SamplesToTime_HWGate(data);
      end_gate = USC_GetStartGate(gate, cfg_.id) + width_time;
      if ((result = USC_SetEndGate(end_gate, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      width_samples = data;
      if ((result = DSC_LoadGateWidthSamples(gate, width_samples, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateStartSamples(gate, cfg_.hw_gate[gate].start_sample, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].width_distance = data;
         cfg_.hw_gate[gate].width_time = DistanceToTime(data);
         cfg_.hw_gate[gate].width_sample = width_samples;
      }
   }
   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateWidthTime(int gate, float data)
{
   int result;

   if ((result = LOAD_HWGateWidthTime(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EUT_NONE;

   //int width_samples, result;

//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//	  float end_gate;
//
//	  end_gate = USC_GetStartGate(gate, cfg_.id) + data;
//	  if ((result = USC_SetEndGate(end_gate, gate, cfg_.id)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      width_samples = TimeToSamples_HWGate(data);
//      if ((result = DSC_SetWidthGate(gate, width_samples, cfg_.id)) < 0) return RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES)
//      {
//         cfg_.hw_gate[gate].width_distance = TimeToDistance(data);
//         cfg_.hw_gate[gate].width_time = data;
//         cfg_.hw_gate[gate].width_sample = width_samples;
//      }
//   }
//   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateWidthSamples(int gate, int data)
{
   int result;

   if ((result = LOAD_HWGateWidthSamples(gate, data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EUT_NONE;

//   int result;//, start = UT_Acquiring();
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//      float end_time, width_time;
//
//	  width_time = UT_SamplesToTime_HWGate(data, cfg_.id);
//	  end_time = USC_GetStartGate(gate, cfg_.id) + width_time;
//	  if ((result = USC_SetEndGate(end_time, gate, cfg_.id)) < 0)
//         return RLOG(result);
//#endif
//   }
//   else
//   {
//      if ((result = DSC_SetWidthGate(gate, data, cfg_.id)) < 0) return RLOG(result);
//      if (gate >= 0 && gate < DSCHW_N_GATES)
//      {
//         cfg_.hw_gate[gate].width_distance = SamplesToDistance_HWGate(data);
//         cfg_.hw_gate[gate].width_time = DistanceToTime(cfg_.hw_gate[gate].width_distance);
//         cfg_.hw_gate[gate].width_sample = data;
//      }
//   }
//   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateThresholdValue(int gate, float data)
{
   int result, ad_data = 0;
   float data_float;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
	  if ((result = USC_SetThrGate(data, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      if (cfg_.alog_enabled)
      {
         if ((result = LogDynamicRangeToADData_HWGate(data, &ad_data)) < 0)
         {
            RLOG(result);
         }
      }
      else if (cfg_.logarithmic_representation)
      {
         if ((result = LogDynamicRangeToPercentage(data, &data_float)) < 0)
            return RLOG(result);
         ad_data = Round32(data_float * gb_max_signed_signal / (float)50.);
      }
      else if (cfg_.acq_mode > 0 || cfg_.rectified > 0 || (cfg_.wavelet_enabled && cfg_.wavelet_hilbert) || cfg_.sw_hilbert) ad_data = ValueToADData(data);
      else ad_data = ValueToADData(data / 2);
          //if (cfg_.acq_mode == 0 && cfg_.rectified > 0) ad_data = ValueToADData(data / 2);
      //else ad_data = ValueToADData(data);

      if ((result = DSC_SetThresholdGate(gate, ad_data, cfg_.id)) < 0) return RLOG(result);
      if (gate >= 0 && gate < DSCHW_N_GATES)
      {
         cfg_.hw_gate[gate].threshold = data;
         cfg_.hw_gate[gate].threshold_ad = ad_data;
      }
   }
   return EUT_NONE;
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
int CVirtualChannel::SET_HWGateThresholdAD(int gate, int data)
{
   int result;
   int dsc_reg;
   int reg = 0, max_signal;
   float data_float = 0;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      float percentage;

	  percentage = UT_ADDataToValue(data, cfg_.id);
	  if ((result = USC_SetThrGate(percentage, gate, cfg_.id)) < 0)
         return RLOG(result);
#endif
   }
   else
   {
      if (cfg_.acq_mode > 1) data /= 2;
      if ((result = DSC_SetThresholdGate(gate, data, cfg_.id)) < 0) return RLOG(result);
   }   
   if ((dsc_reg = DSC_GetThresholdGate(gate, cfg_.id)) < -50) return (float)RLOG(dsc_reg);
   if (cfg_.acq_mode > 1) dsc_reg *= 2;
   if (cfg_.logarithmic_representation || cfg_.alog_enabled) reg = (short int)dsc_reg;
   else
   {
      if (cfg_.acq_mode) reg = (unsigned short)dsc_reg;
      else reg = (short int)dsc_reg;
   }
   if (cfg_.logarithmic_representation || cfg_.alog_enabled)
   {
      switch (gb_hw_gate_data_format)
      {
      case ACQ_DATA_FORMAT_db_int8: data_float = (float)Round8((float)reg / (float)10.); break;
      case ACQ_DATA_FORMAT_db_uint8: data_float = (float)Round8((float)reg / (float)-10.); break;
      default: data_float = (float)reg / (float)10.; break;
      }
   }
   else
   {
      max_signal = RangeMaxSignalAmplitude_HWGate();

      if (cfg_.acq_mode > 0 || cfg_.rectified > 0) data_float = (float)reg * (float)100. / (float)max_signal;
      else data_float = (float)reg * (float)50. / (float)max_signal;
      //if (cfg_.acq_mode > 0 || cfg_.rectified > 0) data_float = (float)reg * (float)100. / (float)max_signal;
      //else data_float = (float)reg * (float)50. / (float)max_signal;
   }
   cfg_.hw_gate[gate].threshold = ADDataToValue(data);
   cfg_.hw_gate[gate].threshold_ad = data;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_AcqDistance(float data)
{
   int i, result;
   float data_time;

   if ((data_time = DistanceToTime(data)) < 0) return (int)RLOG(data_time);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
	  if ((result = USC_LoadAcqTime(data_time, cfg_.id)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_LoadAcqTime(data_time, cfg_.id)) < 0) return RLOG(result);
   }
   acq_distance = data;
   acq_time = data_time;
   UPDATE_SamplesIncrement();
   if ((result = SetTGCAcqTime(0, acq_time, acq_data->n_samples)) < 0) return RLOG(result);
   if (buffer_hwut_ != NULL) buffer_hwut_->SetUpdateMemoryResize();
   for (i = 0; i < DSCHW_N_GATES; i++)
   {
      if ((result = DSC_LoadGateStartSamples(i, cfg_.hw_gate[i].start_sample, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateWidthSamples(i, cfg_.hw_gate[i].width_sample, cfg_.id)) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LOAD_AcqTime(float data)
{
   int i, result;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
	  if ((result = USC_LoadAcqTime(data, cfg_.id)) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_LoadAcqTime(data, cfg_.id)) < 0) return RLOG(result);
   }
   acq_distance = TimeToDistance(data);
   acq_time = data;
   UPDATE_SamplesIncrement();
   if ((result = SetTGCAcqTime(0, acq_time, acq_data->n_samples)) < 0) return RLOG(result);
   if (buffer_hwut_ != NULL) buffer_hwut_->SetUpdateMemoryResize();
   for (i = 0; i < DSCHW_N_GATES; i++)
   {
      if ((result = DSC_LoadGateStartSamples(i, cfg_.hw_gate[i].start_sample, cfg_.id)) < 0) return RLOG(result);
      if ((result = DSC_LoadGateWidthSamples(i, cfg_.hw_gate[i].width_sample, cfg_.id)) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::UPDATE_AcqDistance(void)
{
   int i, result;

   if ((result = LOAD_AcqDistance(acq_distance)) < 0) return RLOG(result);
   for (i=0; i<DSCHW_N_GATES; i++)
   {
      if ((result = LOAD_HWGateStartDistance(i, cfg_.hw_gate[i].start_distance)) < 0) return RLOG(result);
      if ((result = LOAD_HWGateWidthDistance(i, cfg_.hw_gate[i].width_distance)) < 0) return RLOG(result);
   }
   for (i = 0; i < SW_N_GATES; i++)
   {
      if ((result = SET_SWGateStartDistance(i, cfg_.sw_gate[i].start_distance)) < 0) return RLOG(result);
      if ((result = SET_SWGateWidthDistance(i, cfg_.sw_gate[i].width_distance)) < 0) return RLOG(result);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_UpdateConfig_SWGate(int id_gate)
{
    int result;

    switch (gb_process_acq_scan_type)
    {
    case Thread_AcqScan_SCAN:
        if (buffer_hwut_ != NULL) if ((result = buffer_hwut_->DSP_UpdateConfig_SWGate(id_gate)) < 0) return RLOG(result);
        break;
    case Thread_AcqScan_ACQUIRE:
        if (buffer_frame_ != NULL && buffer_frame_->dsp_ != NULL) if ((result = buffer_frame_->dsp_->UpdateConfig_SWGate(id_gate)) < 0) return RLOG(result);
        break;
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_CreateRangeImage_SWGate(int id_gate)
{
    int result;

    switch (gb_process_acq_scan_type)
    {
    case Thread_AcqScan_SCAN:
        if (buffer_hwut_ != NULL) if ((result = buffer_hwut_->DSP_CreateRangeImage_SWGate(id_gate)) < 0) return RLOG(result);
        break;
    case Thread_AcqScan_ACQUIRE:
        if (buffer_frame_ != NULL && buffer_frame_->dsp_ != NULL) if ((result = buffer_frame_->dsp_->CreateRangeImage_SWGate(id_gate)) < 0) return RLOG(result);
        break;
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::BUFFER_UpdateConfig(void)
{
    int result;

    switch (gb_process_acq_scan_type)
    {
    case Thread_AcqScan_SCAN:
        if (buffer_hwut_ != NULL) if ((result = buffer_hwut_->UpdateConfig()) < 0) return RLOG(result);
        break;
    case Thread_AcqScan_ACQUIRE:
        if (buffer_frame_ != NULL) if ((result = buffer_frame_->UpdateConfig()) < 0) return RLOG(result);
        break;
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CVirtualChannel::HilbertEnabled(void) 
{ 
    return buffer_hwut_ != NULL ? buffer_hwut_->HilbertEnabled() : false; 
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::HilbertEnabled(bool data) 
{ 
    cfg_.wavelet_hilbert = data;
    if (buffer_hwut_ != NULL) buffer_hwut_->HilbertEnabled(data); 
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentEnabled(bool data)
{ 
	cfg_.ascan_alignment_enabled = data;
    if (buffer_hwut_ != NULL) buffer_hwut_->SetAScanAlignmentEnabled(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentThreshold(float data)
{ 
	cfg_.ascan_alignment_threshold = data;
    if (buffer_hwut_ != NULL)
    {
		if (data < 0) data = 0;
		if (data > 100) data = 100;        
        buffer_hwut_->SetAScanAlignmentThreshold((cfg_.sw_hilbert || cfg_.wavelet_hilbert) ? gb_max_signed_signal * data / 100 : RangeMaxSignalAmplitude_AScan() * data / 100);
    }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentStartDistance(float data)
{ 
	cfg_.ascan_alignment_start_distance = data;
    SetAScanAlignmentStartTime(DistanceToTime(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentStartTime(float data)
{
    int range_samples = 100;

    cfg_.ascan_alignment_start_time = data;
    if ((range_samples = TimeToSamples_AScan(data)) < 0) range_samples = 100;
    if (buffer_hwut_ != NULL) buffer_hwut_->SetAScanAlignmentStart(range_samples);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentEndDistance(float data)
{
    cfg_.ascan_alignment_end_distance = data;
    SetAScanAlignmentEndTime(DistanceToTime(data));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::SetAScanAlignmentEndTime(float data)
{
    int range_samples = 100;

    cfg_.ascan_alignment_end_time = data;
    if ((range_samples = TimeToSamples_AScan(data)) < 0) range_samples = 100;
    if (buffer_hwut_ != NULL) buffer_hwut_->SetAScanAlignmentEnd(range_samples);
}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CVirtualChannel::SetAScanAlignmentStartSamples(void)
//{
//    float result = 0;
//
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentStart();
//    return result;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CVirtualChannel::SetAScanAlignmentEndSamples(void)
//{
//    float result = 0;
//
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentEnd();
//    return result;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//float CVirtualChannel::SetAScanAlignmentStartDistance(void)
//{
//    float result = 0;
//
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentStart();
//    return TimeToDistance(SamplestoTime_AScan(result));
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//float CVirtualChannel::SetAScanAlignmentStartTime(void)
//{
//    float result = 0;
//    
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentStart();
//    return SamplestoTime_AScan(result);
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//float CVirtualChannel::GetAScanAlignmentEndDistance(void)
//{
//    float result = 0;
//
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentEnd();
//    return TimeToDistance(SamplestoTime_AScan(result));
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//float CVirtualChannel::GetAScanAlignmentEndTime(void)
//{
//    float result = 0;
//
//    if (buffer_hwut_ != NULL) result = buffer_hwut_->GetAScanAlignmentEnd();
//    return SamplestoTime_AScan(result);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::DSP_Disabled(void)
{
    if (buffer_hwut_ != NULL && buffer_hwut_->dsp_buffer_ != NULL) buffer_hwut_->dsp_buffer_->DataDisabled();
    cfg_.sw_hilbert = false;
    cfg_.rectified = 0;
    cfg_.alog_enabled = false;
}

