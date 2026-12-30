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
#include "apiut_dev.h"
#include "vch_error_code.h"
#include "log.h"
#include "c_xml_config.h"
#include "apiut.h"
#include "cfg_hw.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::CONFIG_Copy(CVirtualChannel* vch, bool copy_connectors)
{
   int result, data_int, j, n_ch_max, amplifier_type;
   float data_float;

   if (vch == NULL) return EVCH_NONE;

   n_ch_max = cfg_hw->GetChannelsNumber();

   cfg_.gain_db = vch->cfg_.gain_db;
   cfg_.rectified = vch->cfg_.rectified;
   cfg_.acq_mode = vch->cfg_.acq_mode;
   cfg_.material_velocity = vch->cfg_.material_velocity;
   material_velocity_type = vch->material_velocity_type;
   material = vch->material;
   if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) pcs = 0;
   else pcs = vch->pcs;
   thickness = vch->thickness;
   acq_distance = vch->acq_distance;
   acq_time = vch->acq_time;
   reject = vch->reject;
   auto_sampling_frequency = 0;// vch->auto_sampling_frequency;
   auto_pulse_width = 1;// vch->auto_pulse_width;
   auto_rf_filter = vch->auto_rf_filter;

   probe_frequency = vch->probe_frequency;
   data_float = UT_RangeMinTransducerFrequency();
   if (probe_frequency < data_float) probe_frequency = data_float;
   data_float = UT_RangeMaxTransducerFrequency();
   if (probe_frequency > data_float) probe_frequency = data_float;

   probe_angle = vch->probe_angle;
   delay_probe = vch->delay_probe;
   fir_low_frequency = vch->fir_low_frequency;
   fir_high_frequency = vch->fir_high_frequency;
   fir_enable = vch->fir_enable;
   cfg_.alog_fir_low_frequency = vch->cfg_.alog_fir_low_frequency;
   cfg_.alog_fir_high_frequency = vch->cfg_.alog_fir_high_frequency;
   cfg_.alog_fir_enable = vch->cfg_.alog_fir_enable;
   fir_update = 1;
   sw_fir_enable = vch->sw_fir_enable;
   sw_fir_low_frequency = vch->sw_fir_low_frequency;
   sw_fir_high_frequency = vch->sw_fir_high_frequency;
   sw_fir_update = 1;
   sw_gain = 1;
   samples_time.assign (vch->samples_time.begin(), vch->samples_time.end());

   //if ((result = LOAD_AcqDistance(acq_distance)) < 0) return RLOG(result);

   if (copy_connectors)
   {
      cfg_.tx = vch->cfg_.tx;
      cfg_.rx = vch->cfg_.rx;
      if (cfg_.tx >= n_ch_max) cfg_.tx = n_ch_max - 1;
      if (cfg_.rx >= n_ch_max) cfg_.rx = n_ch_max - 1;
      cfg_.pe_tr = vch->cfg_.pe_tr;
   }
   flg_update_hw = true;

   if ((amplifier_type = cfg_hw->GetAmplifierType(cfg_.rx)) >= 0)
   {
      if (amplifier_type == cfg_hw->GetAmplifierType(vch->cfg_.rx))
         cfg_.alog_enabled = vch->cfg_.alog_enabled;
   }

   if (cfg_.alog_enabled)
   {
      if (cfg_.alog_fir_enable)
      {
         if ((result = DSC_LoadHWRFFilter (cfg_.alog_fir_low_frequency, cfg_.alog_fir_high_frequency, cfg_.id)) < 0)
            return RLOG(result);
      }
      else
      {
         if ((result = DSC_LoadHWRFUnitFilter(cfg_.id)) < 0) return RLOG(result);
      }
   }
   else
   {
      if (fir_enable)
      {
         if ((result = DSC_LoadHWRFFilter (fir_low_frequency, fir_high_frequency, cfg_.id)) < 0)
            return RLOG(result);

         if ((result = DSC_SetSWRFFilter (sw_fir_low_frequency, sw_fir_high_frequency, cfg_.id)) < 0)
            {RLOG(result);}
      }
      else
      {
         if ((result = DSC_LoadHWRFUnitFilter(cfg_.id)) < 0) return RLOG(result);
      }
   }

   cfg_.tgc_enabled = vch->cfg_.tgc_enabled;
   cfg_.tgc_type = vch->cfg_.tgc_type;

   if (cfg_.tgc_hw == NULL)
      cfg_.tgc_hw = new CTGC_HW(UT_RangeMinGain(),
         UT_RangeMaxGain(),
         (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
         (float)(DSC_MAX_TGC_TIME_STEP / 1000.),
         (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
         (int)DSC_TGCPoints_Size,
         cfg_.id);
   if (cfg_.tgc_sw == NULL) cfg_.tgc_sw = new CTGC_SW(UT_RangeMinGain(), UT_RangeMaxGain(), cfg_.id);

   if (vch->cfg_.tgc_sw != NULL)
   {
      if (cfg_.tgc_sw != NULL)
      {
         if ((result = cfg_.tgc_sw->CopyConfig(vch->cfg_.tgc_sw)) < 0) return RLOG(result);
         cfg_.tgc_sw->SetOffsetGain(0);
      }
   }

   if (vch->cfg_.tgc_hw != NULL)
   {
      if (cfg_.tgc_hw != NULL)
      {
         if ((result = cfg_.tgc_hw->CopyConfig(vch->cfg_.tgc_hw)) < 0) return RLOG(result);
      }
   }
   else if (cfg_.tgc_hw != NULL)
   {
      if ((result = cfg_.tgc_hw->CopyConfig((CTGC*)vch->cfg_.tgc_sw)) < 0) return RLOG(result);
   }
   //if ((result = SetTGCEnabled(vch->cfg_.tgc_enabled)) < 0) return RLOG(result);
   if ((result = LoadTGCEnabled(vch->cfg_.tgc_enabled)) < 0) return RLOG(result);   

   for (j = 0; j < DSCHW_N_GATES; j++)
   {
	   cfg_.hw_gate[j].rangeList.assign(vch->cfg_.hw_gate[j].rangeList.begin(), vch->cfg_.hw_gate[j].rangeList.end());
       cfg_.hw_gate[j].rangeListEnabled = vch->cfg_.hw_gate[j].rangeListEnabled;
       cfg_.hw_gate[j].type_hwn = vch->cfg_.hw_gate[j].type_hwn;
       cfg_.hw_gate[j].type_hwp = vch->cfg_.hw_gate[j].type_hwp;
       cfg_.hw_gate[j].type_alog = vch->cfg_.hw_gate[j].type_alog;
       cfg_.hw_gate[j].type_rf_vid = vch->cfg_.hw_gate[j].type_rf_vid;

      cfg_.hw_gate[j].start_distance = vch->cfg_.hw_gate[j].start_distance;
      cfg_.hw_gate[j].start_time = vch->cfg_.hw_gate[j].start_time;
      cfg_.hw_gate[j].start_sample = vch->cfg_.hw_gate[j].start_sample;
      cfg_.hw_gate[j].width_distance = vch->cfg_.hw_gate[j].width_distance;
      cfg_.hw_gate[j].width_time = vch->cfg_.hw_gate[j].width_time;
      cfg_.hw_gate[j].width_sample = vch->cfg_.hw_gate[j].width_sample;
      cfg_.hw_gate[j].threshold = vch->cfg_.hw_gate[j].threshold;
      cfg_.hw_gate[j].threshold_ad = vch->cfg_.hw_gate[j].threshold_ad;
      cfg_.hw_gate[j].enable = vch->cfg_.hw_gate[j].enable;
      cfg_.hw_gate[j].type = vch->cfg_.hw_gate[j].type;
      cfg_.hw_gate[j].view_type = vch->cfg_.hw_gate[j].view_type;
   }
   for (j = 0; j < SW_N_GATES; j++)
   {
       cfg_.sw_gate[j].rangeList.assign(vch->cfg_.sw_gate[j].rangeList.begin(), vch->cfg_.sw_gate[j].rangeList.end());
       cfg_.sw_gate[j].rangeListEnabled = vch->cfg_.sw_gate[j].rangeListEnabled;
       cfg_.sw_gate[j].type_hwn = vch->cfg_.sw_gate[j].type_hwn;
       cfg_.sw_gate[j].type_hwp = vch->cfg_.sw_gate[j].type_hwp;
       cfg_.sw_gate[j].type_alog = vch->cfg_.sw_gate[j].type_alog;
       cfg_.sw_gate[j].type_rf_vid = vch->cfg_.sw_gate[j].type_rf_vid;
       
       cfg_.sw_gate[j].start_distance = vch->cfg_.sw_gate[j].start_distance;
      cfg_.sw_gate[j].start_time = vch->cfg_.sw_gate[j].start_time;
      cfg_.sw_gate[j].start_sample = vch->cfg_.sw_gate[j].start_sample;
      cfg_.sw_gate[j].width_distance = vch->cfg_.sw_gate[j].width_distance;
      cfg_.sw_gate[j].width_time = vch->cfg_.sw_gate[j].width_time;
      cfg_.sw_gate[j].width_sample = vch->cfg_.sw_gate[j].width_sample;
      cfg_.sw_gate[j].threshold = vch->cfg_.sw_gate[j].threshold;
      cfg_.sw_gate[j].threshold_ad = vch->cfg_.sw_gate[j].threshold_ad;
      cfg_.sw_gate[j].enable = vch->cfg_.sw_gate[j].enable;
      cfg_.sw_gate[j].type = vch->cfg_.sw_gate[j].type;
      cfg_.sw_gate[j].view_type = vch->cfg_.sw_gate[j].view_type;

      // Linked Gate
      if ((result = vch->BUFFER_GetLinkedSWGate(j, &data_int)) < 0)
          return RLOG(result);            
      if ((result = BUFFER_SetLinkedSWGate(j, data_int)) < 0)
          return RLOG(result);
   }
   if ((result = UPDATE_AcqDistance()) < 0) return RLOG(result);
   return EVCH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::DecoFileVersion (AnsiString version_file, unsigned short *field_1, unsigned short *field_2, unsigned short *field_3, unsigned short *field_4)
{
int idx;
AnsiString str;
#if defined(_MSC_VER)
int n_data = (int)version_file.length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#else
int n_data = version_file.Length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#endif
   return EVCH_NONE;
}
// ----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::LoadXMLConfigData (TXML_VirtualChannel *xml_vch, int id_vch)
{
int i, result;
float data_float;

   if (xml_vch == NULL) return ELOG(charEVCH_File,EVCH_File);

// ..... Virtual Channel Information ...........................................

   cfg_.id = id_vch;

// ..... Hardware Gates Functions ..............................................

   for (i=0; i<xml_vch->hw_gate.size(); i++)
   {
      if ((result = UT_SetHWGateEnable (i, xml_vch->hw_gate[i].enabled.Value(), id_vch)) < 0) {RLOG(result);}
      if ((result = UT_SetHWGateType (i, xml_vch->hw_gate[i].type.Value(), id_vch)) < 0) {RLOG(result);}
      if ((result = UT_SetHWGateFirstLinked (i, xml_vch->hw_gate[i].first_linked.Value(), id_vch)) < 0) {RLOG(result);}

      if (xml_vch->hw_gate[i].start_samples.Value() >= 0)
      {
         if ((result = UT_SetHWGateStartSamples (i, xml_vch->hw_gate[i].start_samples.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->hw_gate[i].start_time.Value() >= 0)
      {
         if ((result = UT_SetHWGateStartTime (i, xml_vch->hw_gate[i].start_time.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->hw_gate[i].start_distance.Value() >= 0)
      {
         if ((result = UT_SetHWGateStartDistance (i, xml_vch->hw_gate[i].start_distance.Value(), id_vch)) < 0) {RLOG(result);}
      }

      if (xml_vch->hw_gate[i].width_samples.Value() > 0)
      {
         if ((result = UT_SetHWGateWidthSamples (i, xml_vch->hw_gate[i].width_samples.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->hw_gate[i].width_time.Value() > 0)
      {
         if ((result = UT_SetHWGateWidthTime (i, xml_vch->hw_gate[i].width_time.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->hw_gate[i].width_distance.Value() > 0)
      {
         if ((result = UT_SetHWGateWidthDistance (i, xml_vch->hw_gate[i].width_distance.Value(), id_vch)) < 0) {RLOG(result);}
      }

      if ((result = UT_SetHWGateThresholdValue (i, xml_vch->hw_gate[i].threshold_value.Value(), id_vch)) < 0) {RLOG(result);}
   }  

// ..... Software Gates Functions ..............................................

   for (i=0; i<xml_vch->sw_gate.size(); i++)
   {
      if ((result = UT_SetSWGateEnable (i, xml_vch->sw_gate[i].enabled.Value(), id_vch)) < 0) {RLOG(result);}
      if ((result = UT_SetSWGateType (i, xml_vch->sw_gate[i].type.Value(), id_vch)) < 0) {RLOG(result);}
      //if ((result = UT_SetSWGateFirstLinked (i, xml_vch->sw_gate[i].first_linked.Value(), id_vch)) < 0) {RLOG(result);}

      if (xml_vch->sw_gate[i].start_samples.Value() >= 0)
      {
         if ((result = UT_SetSWGateStartSamples (i, xml_vch->sw_gate[i].start_samples.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->sw_gate[i].start_time.Value() >= 0)
      {
         if ((result = UT_SetSWGateStartTime (i, xml_vch->sw_gate[i].start_time.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->sw_gate[i].start_distance.Value() >= 0)
      {
         if ((result = UT_SetSWGateStartDistance (i, xml_vch->sw_gate[i].start_distance.Value(), id_vch)) < 0) {RLOG(result);}
      }

      if (xml_vch->sw_gate[i].width_samples.Value() > 0)
      {
         if ((result = UT_SetSWGateWidthSamples (i, xml_vch->sw_gate[i].width_samples.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->sw_gate[i].width_time.Value() > 0)
      {
         if ((result = UT_SetSWGateWidthTime (i, xml_vch->sw_gate[i].width_time.Value(), id_vch)) < 0) {RLOG(result);}
      }
      if (xml_vch->sw_gate[i].width_distance.Value() > 0)
      {
         if ((result = UT_SetSWGateWidthDistance (i, xml_vch->sw_gate[i].width_distance.Value(), id_vch)) < 0) {RLOG(result);}
      }

      if ((result = UT_SetSWGateThresholdValue (i, xml_vch->sw_gate[i].threshold_value.Value(), id_vch)) < 0) {RLOG(result);}
   }  

// ..... Virtual Channel Pulser Parameters .....................................

   if ((result = UT_SetPulseAmplitude(xml_vch->pulser.pulse_amplitude.Value())) < 0) {RLOG(result);}
   if ((result = UT_SetPulserEnable(xml_vch->pulser.pulser_enabled.Value())) < 0) {RLOG(result);}
   if ((result = UT_SetPulseWidth(xml_vch->pulser.pulse_width.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetPulsesNumber(xml_vch->pulser.n_pulses.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetAutoPulseWidth(xml_vch->pulser.auto_pulse_width.Value())) < 0) {RLOG(result);}

// ..... Acquisition Parameters Functions ......................................

   if ((result = UT_SetGain(xml_vch->acquisition.gain.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetAcqMode(xml_vch->acquisition.acq_mode.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetAttenuator(xml_vch->acquisition.attenuator.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetTriggerLevelEnable(xml_vch->acquisition.trigger_level_enabled.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetTriggerLevel(xml_vch->acquisition.trigger_level.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetMaterialVelocity(xml_vch->acquisition.material_velocity.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetPRF(xml_vch->acquisition.prf_frequency.Value())) < 0) {RLOG(result);}
   if ((result = UT_ALOG_SetEnabled(xml_vch->acquisition.selected_amplifier.Value(), id_vch)) < 0) {RLOG(result);}
   if (xml_vch->acquisition.acq_delay_distance.Value() > 0)
   {
      if ((result = UT_SetAcqDelayDistance(xml_vch->acquisition.acq_delay_distance.Value(), id_vch)) < 0) {RLOG(result);}
   }
   if (xml_vch->acquisition.acq_delay_time.Value() > 0)
   {
      if ((result = UT_SetAcqDelayTime(xml_vch->acquisition.acq_delay_time.Value(), id_vch)) < 0) {RLOG(result);}
   }
   if (xml_vch->acquisition.acq_time.Value() > 0)
   {
      if ((result = UT_SetAcqDelayTime(xml_vch->acquisition.acq_time.Value(), id_vch)) < 0) {RLOG(result);}
   }
   if (xml_vch->acquisition.acq_distance.Value() > 0)
   {
      if ((data_float = UT_SetAcqDistance(xml_vch->acquisition.acq_distance.Value(), id_vch)) < 0) {RLOG((int)data_float);}
   }   

// ..... Digital Signal Processing Functions ...................................

   if ((result = UT_SetSamplingFrequency(xml_vch->dsp.down_sampling_factor.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetAutoSamplingFrequency(xml_vch->dsp.auto_sampling_frequency.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetProcessingType(1, xml_vch->dsp.average_n_signals.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetProcessingType(2, xml_vch->dsp.emi_n_signals.Value(), id_vch)) < 0) {RLOG(result);}
   switch (xml_vch->dsp.processing_type.Value())
   {
   case 1: if ((result = UT_SetProcessingType(1, xml_vch->dsp.average_n_signals.Value(), id_vch)) < 0) {RLOG(result);} break;
   case 2: if ((result = UT_SetProcessingType(2, xml_vch->dsp.emi_n_signals.Value(), id_vch)) < 0) {RLOG(result);} break;
   default: if ((result = UT_SetProcessingType(0, xml_vch->dsp.average_n_signals.Value(), id_vch)) < 0) {RLOG(result);} break;
   }
   if ((result = UT_SetReductionFactor(xml_vch->dsp.reduction_factor.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetHWRFFilterEnable(xml_vch->dsp.rf_filter_enabled.Value(), id_vch)) < 0) {RLOG(result);}
   if ((result = UT_SetHWRFFilter(xml_vch->dsp.rf_filter_low.Value(), xml_vch->dsp.rf_filter_high.Value(), id_vch)) < 0) {RLOG(result);}

// ..... UT Probe ..............................................................

   if ((result = UT_SetTransducerFrequency(xml_vch->probe.probe_frequency.Value(), id_vch)) < 0) {RLOG(result);}

	return EVCH_NONE;
}
// ----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::GetXMLConfigData (TXML_VirtualChannel *xml_vch)
{
int i, data_int;
float data_float;
short int data_short;
vector<unsigned char> tgc_curve;

   if (xml_vch == NULL) return ELOG(charEVCH_File,EVCH_File);
   /*XMLCFG_ResetData_VCH(xml_vch);*/

// _____________________________________________________________________________
// ----- Virtual Channel Config

   // Pulser

   if ((data_int = UT_GetPulserEnable()) < 0) {RLOG(data_int);}
   else xml_vch->pulser.pulser_enabled.Set(data_int);
   
   if ((data_int = UT_GetPulseAmplitude()) < 0) {RLOG(data_int);}
   else xml_vch->pulser.pulse_amplitude.Set(data_int);
   
   if ((data_int = UT_GetPulsesNumber(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->pulser.n_pulses.Set(data_int);
   
   if ((data_int = UT_GetPulseWidth(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->pulser.pulse_width.Set(data_int);

   if ((data_int = UT_GetAutoPulseWidth()) < 0) {RLOG(data_int);}
   else xml_vch->pulser.auto_pulse_width.Set(data_int);

   // Acquisition Parameters

   if ((data_float = UT_GetGain(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.gain.Set(data_float);

   if ((data_int = UT_GetAcqMode(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->acquisition.acq_mode.Set(data_int);

   if ((data_int = UT_GetAttenuator(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->acquisition.attenuator.Set(data_int);

   if ((data_float = UT_GetAcqDelayTime(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.acq_delay_time.Set(data_float);

   if ((data_float = UT_GetAcqDelayDistance(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.acq_delay_distance.Set(data_float);

   if ((data_float = UT_GetAcqDistance(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.acq_distance.Set(data_float);

   if ((data_float = UT_GetAcqTime(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.acq_time.Set(data_float);

   if ((data_float = UT_GetMaterialVelocity(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.material_velocity.Set(data_float);

   if ((data_float = UT_GetPRF()) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.prf_frequency.Set(data_float);

   if ((data_int = UT_GetTriggerLevelEnable(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->acquisition.trigger_level_enabled.Set(data_int);

   if ((data_float = UT_GetTriggerLevel(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->acquisition.trigger_level.Set(data_float);

   // Digital Signal Processing

   //if ((data_float = UT_GetSamplingFrequency(cfg_.id)) < 0) return RLOG(data_float);
   //xml_vch->dsp.sampling_frequency.Set(data_float);

   if ((data_int = UT_GetAutoSamplingFrequency(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.auto_sampling_frequency.Set(data_int);

   if ((data_int = UT_GetDownSamplingFactor(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.down_sampling_factor.Set(data_int);

   if ((data_int = UT_GetProcessingType(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.processing_type.Set(data_int);

   if ((data_int = UT_GetProcessingNSignals(1, cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.average_n_signals.Set(data_int);

   if ((data_int = UT_GetProcessingNSignals(2, cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.emi_n_signals.Set(data_int);

   if ((data_int = UT_GetReductionFactor(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.reduction_factor.Set(data_int);

   if ((data_int = UT_GetHWRFFilterEnable(cfg_.id)) < 0) {RLOG(data_int);}
   else xml_vch->dsp.rf_filter_enabled.Set(data_int);

   if ((data_float = UT_GetHWRFFilterLow(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->dsp.rf_filter_low.Set(data_float);

   if ((data_float = UT_GetHWRFFilterHigh(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->dsp.rf_filter_high.Set(data_float);

   // UT Probe

   if ((data_float = UT_GetTransducerFrequency(cfg_.id)) < 0) {RLOG(data_float);}
   else xml_vch->probe.probe_frequency.Set(data_float);

// _____________________________________________________________________________
// ----- Hardware Gates

   for (i=0; i<xml_vch->hw_gate.size(); i++)
   {
      if ((data_int = UT_GetHWGateEnable(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->hw_gate[i].enabled.Set(data_int);

      if ((data_int = UT_GetHWGateType(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->hw_gate[i].type.Set(data_int);

      if ((data_int = UT_GetHWGateFirstLinked(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->hw_gate[i].first_linked.Set(data_int);

      if ((data_float = UT_GetHWGateStartDistance(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->hw_gate[i].start_distance.Set(data_float);

      if ((data_float = UT_GetHWGateStartTime(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->hw_gate[i].start_time.Set(data_float);

      if ((data_int = UT_GetHWGateStartSamples(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->hw_gate[i].start_samples.Set(data_int);

      if ((data_float = UT_GetHWGateWidthDistance(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->hw_gate[i].width_distance.Set(data_float);

      if ((data_float = UT_GetHWGateWidthTime(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->hw_gate[i].width_time.Set(data_float);

      if ((data_int = UT_GetHWGateWidthSamples(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->hw_gate[i].width_samples.Set(data_int);

      data_float = UT_GetHWGateThresholdValue(i, cfg_.id);
      xml_vch->hw_gate[i].threshold_value.Set(data_float);

      data_short = UT_GetHWGateThresholdAD(i, cfg_.id);
      xml_vch->hw_gate[i].threshold_ad.Set(data_short);
   }
   
// _____________________________________________________________________________
// ----- Software Gates

   for (i=0; i<xml_vch->sw_gate.size(); i++)
   {
      if ((data_int = UT_GetSWGateEnable(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->sw_gate[i].enabled.Set(data_int);

      if ((data_int = UT_GetSWGateType(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->sw_gate[i].type.Set(data_int);

      //if ((data_int = UT_GetSWGateFirstLinked(i, cfg_.id)) < 0) {RLOG(data_int);}
      //else xml_vch->sw_gate[i].first_linked.Set(data_int);

      if ((data_float = UT_GetSWGateStartDistance(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->sw_gate[i].start_distance.Set(data_float);

      if ((data_float = UT_GetSWGateStartTime(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->sw_gate[i].start_time.Set(data_float);

      if ((data_int = UT_GetSWGateStartSamples(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->sw_gate[i].start_samples.Set(data_int);

      if ((data_float = UT_GetSWGateWidthDistance(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->sw_gate[i].width_distance.Set(data_float);

      if ((data_float = UT_GetSWGateWidthTime(i, cfg_.id)) < 0) {RLOG(data_float);}
      else xml_vch->sw_gate[i].width_time.Set(data_float);

      if ((data_int = UT_GetSWGateWidthSamples(i, cfg_.id)) < 0) {RLOG(data_int);}
      else xml_vch->sw_gate[i].width_samples.Set(data_int);

      data_float = UT_GetSWGateThresholdValue(i, cfg_.id);
      xml_vch->sw_gate[i].threshold_value.Set(data_float);

      data_short = UT_GetSWGateThresholdAD(i, cfg_.id);
      xml_vch->sw_gate[i].threshold_ad.Set(data_short);
   }

   return EVCH_NONE;
}
