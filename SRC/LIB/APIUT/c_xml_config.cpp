// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <time.h>
#include <stdio.h>

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_xml_config.h"
#include "log.h"
#include "xml_err.h"
#include "fileformat.h"
#include "tad.h"
#include "cxml.h"
#include "apiut.h"
#include "ut_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_CONFIG class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_CONFIG::CXML_CONFIG()
	   : CXML()
{
   //ResetData();
   //XMLCFG_ResetData(&cfg_);
   ClearData();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_CONFIG::CXML_CONFIG(AnsiString file_name)
	   : CXML()
{
   //ResetData();
   //XMLCFG_ResetData(&cfg_);
#if !defined(_MSC_VER)
   if (FileExists(file_name))
#else
   if (FS_FileReadAccess((char *)file_name.c_str()))
#endif
   {
      CXML::LoadFile(file_name);
      LoadData();
   }
   //else ResetData();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_CONFIG::CXML_CONFIG(TXML_Config *cfg)
	   : CXML()
{
   Copy(cfg);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//void CXML_CONFIG::ResetData(void)
//{
//int i;
//
//   if (cfg_.vch.size() != 1) cfg_.vch.resize(1);
//   for (i=0; i<cfg_.vch.size(); i++)
//      ResetData(&cfg_.vch[i]);
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Copy(TXML_Config *cfg)
{
int i;
TXML_VirtualChannel vch_struct;

   if (cfg == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   if (cfg_.vch.size() > 0) cfg_.vch.clear();
   for (i=0; i<cfg->vch.size(); i++)
   {
      //vch_struct.base.resize(cfg->vch[i].base.size());
      //for (b=0; b<cfg_.vch[i].base.size(); b++)
      //{
      //   vch_struct.base[b].afe = cfg->vch[i].base[b].afe;
      //   vch_struct.base[b].pulser = cfg->vch[i].base[b].pulser;
      //   vch_struct.base[b].tgc_curve.Assign_UInt8(cfg->vch[i].base[b].tgc_curve.Value());
      //}
      vch_struct.pulser = cfg->vch[i].pulser;
      vch_struct.acquisition = cfg->vch[i].acquisition;
      vch_struct.dsp = cfg->vch[i].dsp;
      vch_struct.probe = cfg->vch[i].probe;
      vch_struct.hw_gate.assign(cfg->vch[i].hw_gate.begin(), cfg->vch[i].hw_gate.end());
      vch_struct.sw_gate.assign(cfg->vch[i].sw_gate.begin(), cfg->vch[i].sw_gate.end());
      cfg_.vch.push_back(vch_struct);
   }

   cfg_.scan_planning = cfg->scan_planning;

   cfg_.encoder = cfg->encoder;
   cfg_.encoder.scan.assign(cfg->encoder.scan.begin(), cfg->encoder.scan.end());
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_HWGate(pugi::xml_node node_root, vector<TXML_HWGate> &gate)
{
pugi::xml_node node, node_aux, node_aux2;
int i;
   
   for (i=0; i<gate.size(); i++)
   {
      node_aux = node_root.append_child(XMLCFG_eHWGate);

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateId;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = i;

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateEnabled;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].enabled.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateType;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].type.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateFirstLinked;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].first_linked.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateStartDistance;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_distance.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateStartTime;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_time.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateStartSamples;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_samples.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateWidthDistance;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_distance.Value();
   
      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateWidthTime;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_time.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateWidthSamples;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_samples.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateThresholdValue;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].threshold_value.Value();

      //node = node_aux.append_child(XMLCFG_eParameter);
      //node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateThresholdAD;
      //node.append_attribute(XMLCFG_pType) = XMLCFG_tInt16;
      //node.append_attribute(XMLCFG_pValue) = gate[i].threshold_ad.Value();
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_SWGate(pugi::xml_node node_root, vector<TXML_SWGate> &gate)
{
pugi::xml_node node, node_aux, node_aux2;
int i;
   
   for (i=0; i<gate.size(); i++)
   {
      node_aux = node_root.append_child(XMLCFG_eSWGate);

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateId;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = i;

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateEnabled;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].enabled.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateType;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].type.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateFirstLinked;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].first_linked.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateStartDistance;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_distance.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateStartTime;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_time.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateStartSamples;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].start_samples.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateWidthDistance;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_distance.Value();
   
      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateWidthTime;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_time.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateWidthSamples;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = gate[i].width_samples.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSWGateThresholdValue;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = gate[i].threshold_value.Value();

      //node = node_aux.append_child(XMLCFG_eParameter);
      //node.append_attribute(XMLCFG_pName) = XMLCFG_pNameHWGateThresholdAD;
      //node.append_attribute(XMLCFG_pType) = XMLCFG_tInt16;
      //node.append_attribute(XMLCFG_pValue) = gate[i].threshold_ad.Value();
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_Encoder(pugi::xml_node node_root, TXML_Encoder *data)
{
pugi::xml_node node, node_aux, node_aux2;
   
   node_aux = node_root.append_child(XMLCFG_eEncoderConfig);     

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderTriggerId;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->trigger.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderAuxiliarEnabled;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_enabled.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderAuxiliarType;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_type.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderAuxiliarEncoderId;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_encoder.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderAuxiliarIndexId;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_index.Value();

   Create_ScanEncoder(node_aux, data->scan);

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_ScanEncoder(pugi::xml_node node_root, vector<TXML_ScanEncoder> &scan_encoder)
{
pugi::xml_node node, node_aux, node_aux2;
int i;
   
   for (i=0; i<scan_encoder.size(); i++)
   {
      node_aux = node_root.append_child(XMLCFG_eEncoder);

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderId;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = i;

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderSign;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = scan_encoder[i].sign.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderStepsMM;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
      node.append_attribute(XMLCFG_pValue) = scan_encoder[i].steps_mm.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderResolution;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = scan_encoder[i].resolution.Value();

      //node = node_aux.append_child(XMLCFG_eParameter);
      //node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderResolutionSteps;
      //node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      //node.append_attribute(XMLCFG_pValue) = scan_encoder[i].resolution_steps.Value();

      node = node_aux.append_child(XMLCFG_eParameter);
      node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEncoderLength;
      node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
      node.append_attribute(XMLCFG_pValue) = scan_encoder[i].length.Value();
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_ScanPlanning(pugi::xml_node node_root, TXML_ScanPlanning *data)
{
pugi::xml_node node, node_aux, node_aux2;
   
   if (data == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
   node_aux = node_root.append_child(XMLCFG_eScanPlanning);

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_TriggerSource;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->trigger_source.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_TriggerLength;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->trigger_length.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_TriggerResolution;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->trigger_resolution.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_AuxiliarLength;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_length.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_AuxiliarResolution;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_resolution.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_AuxiliarEnabled;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auxiliar_enabled.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_CarriageReturn;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->carriage_return.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_StartLeft;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->start_left.Value();

   node = node_aux.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameScanPlanning_StartUp;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->start_up.Value();
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_Probe(pugi::xml_node node_root, TXML_Probe *data)
{
pugi::xml_node node;
   
   if (data == NULL) return EXML_NONE;

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameProbeFrequency;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->probe_frequency.Value();

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_DSP(pugi::xml_node node_root, TXML_DSP *data)
{
pugi::xml_node node;
   
   if (data == NULL) return EXML_NONE;

   //node = node_root.append_child(XMLCFG_eParameter);
   //node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSamplingFrequency;
   //node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   //node.append_attribute(XMLCFG_pValue) = data->sampling_frequency.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAutoSamplingFrequency;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auto_sampling_frequency.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameDownSamplingFactor;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->down_sampling_factor.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameProcessingType;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->processing_type.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAverageSignalsNumber;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->average_n_signals.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameEMISignalsNumber;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->emi_n_signals.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameReductionFactor;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->reduction_factor.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameRFFilterEnabled;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->rf_filter_enabled.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameRFFilterLow;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->rf_filter_low.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameRFFilterHigh;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->rf_filter_high.Value();

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_Acquisition(pugi::xml_node node_root, TXML_Acquisition *data)
{
pugi::xml_node node;
   
   if (data == NULL) return EXML_NONE;

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameGain;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->gain.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAcqMode;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->acq_mode.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAttenuator;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->attenuator.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAcqDelayTime;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->acq_delay_time.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAcqDelayDistance;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->acq_delay_distance.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAcqDistance;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->acq_distance.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAcqTime;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->acq_time.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameMaterialVelocity;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->material_velocity.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNamePRFFrequency;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->prf_frequency.Value();

   //node = node_root.append_child(XMLCFG_eParameter);
   //node.append_attribute(XMLCFG_pName) = XMLCFG_pNameTriggerSource;
   //node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   //node.append_attribute(XMLCFG_pValue) = data->trigger_source.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameTriggerLevelEnabled;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->trigger_level_enabled.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameTriggerLevel;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tFloat;
   node.append_attribute(XMLCFG_pValue) = data->trigger_level.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameSelectedAmplifier;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->selected_amplifier.Value();

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_Pulser(pugi::xml_node node_root, TXML_Pulser *data)
{
pugi::xml_node node;
   
   if (data == NULL) return EXML_NONE;

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNamePulserEnabled;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->pulser_enabled.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNamePulseAmplitude;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->pulse_amplitude.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNamePulsesNumber;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->n_pulses.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNamePulseWidth;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->pulse_width.Value();

   node = node_root.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameAutoPulseWidth;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tInt32;
   node.append_attribute(XMLCFG_pValue) = data->auto_pulse_width.Value();

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::Create_Version (pugi::xml_node node_root)
{
pugi::xml_node node, node_version;

   node_version = node_root.append_child(XMLCFG_eVersion);

   // XML File Version
   node = node_version.append_child(XMLCFG_eParameter);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameVersionXML;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tString;
   node.append_attribute(XMLCFG_pValue) = XMLCFG_VERSION;

   //// MotorMotion Application Version
   //node = node_version.append_child(eParameter);
   //node.append_attribute(XMLCFG_pName) = pNameVersionApp;
   //node.append_attribute(XMLCFG_pType) = tStringParameter;
   //node.append_attribute(XMLCFG_pValue) = "v-.-.-.- (--/--/----)";

   //// APMIC Library Version
   //node = node_version.append_child(eParameter);
   //node.append_attribute(XMLCFG_pName) = pNameVersionAPIMC;
   //node.append_attribute(XMLCFG_pType) = tStringParameter;
   //node.append_attribute(XMLCFG_pValue) = "v-.-.-.- (--/--/----)";

   //// Firmwaren Version
   //node = node_version.append_child(eParameter);
   //node.append_attribute(XMLCFG_pName) = pNameVersionFirmware;
   //node.append_attribute(XMLCFG_pType) = tStringParameter;
   //node.append_attribute(XMLCFG_pValue) = "v-.-.-.- (--/--/----)";
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**
         
*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::CreateXMLFile(AnsiString file_name)
{
pugi::xml_node node, node_axis, node_root, node_vch, node_base;
AnsiString version;
char str[250];
time_t t;
int i;

   CXML::doc_.reset();

   // SITAU
   node_root = CXML::doc_.append_child(XMLCFG_eAPIUT);
   //node_root = CXML::doc_;

   // STLIB2
   //node_vch = node_root.append_child(XMLCFG_STFPLIB2);

   // Date - Time
	t = time(NULL);
	sprintf(str, "%s", ctime(&t));
   node = node_root.append_child(XMLCFG_eDateTime);
   node.append_attribute(XMLCFG_pName) = XMLCFG_pNameDateTime;
   node.append_attribute(XMLCFG_pType) = XMLCFG_tString;
   node.append_attribute(XMLCFG_pValue) = str;

   // Version
   Create_Version(node_root);

   // Virtual Channels
   node_vch = node_root.append_child(XMLCFG_eVirtualChannel);

   for (i=0; i<cfg_.vch.size(); i++)
   {
      Create_Pulser(node_vch.append_child(XMLCFG_ePulserParameters), &cfg_.vch[i].pulser);
      Create_Acquisition(node_vch.append_child(XMLCFG_eAcquisitionParameters), &cfg_.vch[i].acquisition);
      Create_DSP(node_vch.append_child(XMLCFG_eDSPParameters), &cfg_.vch[i].dsp);
      Create_Probe(node_vch.append_child(XMLCFG_eProbeParameters), &cfg_.vch[i].probe);
      Create_HWGate(node_vch, cfg_.vch[i].hw_gate);
      Create_SWGate(node_vch, cfg_.vch[i].sw_gate);

      // PA Focal Law
      //Create_PAFocalLaw(node_vch.append_child(XMLCFG_ePAFocalLaw), &cfg_.vch[i].pa_focal_law);

      //for (b=0; b<cfg_.vch[i].base.size(); b++)
      //{
      //   node_base = node_vch.append_child(XMLCFG_eBASERegisters);
      //}
   }

   Create_ScanPlanning(node_root, &cfg_.scan_planning);

   Create_Encoder(node_root, &cfg_.encoder);

   CXML::doc_.save_file(file_name.c_str());
   return EXML_NONE;
}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//bool CXML_CONFIG::GetAttribute_Boolean (   pugi::xml_attribute *attribute,
//                                             char *name,
//                                             bool *parameter)
//{
//bool result = false;
//pugi::xml_attribute next_attribute;
//
//   if (strcmp(attribute->value(), name) == 0)
//   {
//      next_attribute = attribute->next_attribute();
//      if (strcmp(next_attribute.value(), XMLCFG_tBoolean) == 0)
//      {
//         next_attribute = next_attribute.next_attribute();
//         if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//         {
//            strcmp(next_attribute.value(), XMLCFG_tfalse) == 0 ? *parameter = false : *parameter = true;
//            result = true;
//         }
//      }
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_ArrayUInt16 (pugi::xml_attribute *attribute, char *name, vector<unsigned short> &parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
int i, start_element;
AnsiString str, str_int;
bool fin;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XMLCFG_tArrayUInt16) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XMLCFG_pStartArrayElement) == 0)
         {
#if defined(_MSC_VER)
            start_element = std::stoi(AnsiString(next_attribute.value()));
#else
            start_element = StrToInt(AnsiString(next_attribute.value()));
#endif
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
            {
               if (parameter.size() < start_element) parameter.resize(start_element);
               str = AnsiString(next_attribute.value());
#if defined(_MSC_VER)
               for (i=1, fin=false; !fin && i<=str.length(); i++)
#else
               for (i=1, fin=false; !fin && i<=str.Length(); i++)
#endif
               {
                  if (str[i] == ']')
                  {
#if defined(_MSC_VER)
                     parameter.push_back((unsigned short)std::stoi(str_int));
#else
                     parameter.push_back((unsigned short)StrToInt(str_int));
#endif
                     fin = true;
                  }
                  else if (str[i] == ',')
                  {
#if defined(_MSC_VER)
                     parameter.push_back((unsigned short)std::stoi(str_int));
#else
                     parameter.push_back((unsigned short)StrToInt(str_int));
#endif
                     str_int = "";
                  }
                  else if (str[i] >= '0' && str[i] <= '9')
                  {
#if defined(_MSC_VER)
                     //str_int.insert(str_int.length(), i, str[i]);
                     str_int.insert(str_int.length(), 1, str[i]);
#else
                     str_int.Insert(str[i], str_int.Length()+1);
#endif
                  }
               }
               result = true;
            }
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_Memory (pugi::xml_attribute *attribute, char *name, CXMLParameter<vector<unsigned char> > *memory)
{
bool result = false;
pugi::xml_attribute next_attribute;
int i, start_element;
AnsiString str, str_int;
bool fin;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XMLCFG_tArrayUInt16) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         if (strcmp(next_attribute.name(), XMLCFG_pStartArrayElement) == 0)
         {
#if defined(_MSC_VER)
            start_element = std::stoi(AnsiString(next_attribute.value()));
#else
            start_element = StrToInt(AnsiString(next_attribute.value()));
#endif
            next_attribute = next_attribute.next_attribute();
            if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
            {
               if (memory->Size() < start_element) memory->Resize(start_element);
               str = AnsiString(next_attribute.value());
#if defined(_MSC_VER)
               for (i=1, fin=false; !fin && i<=str.length(); i++)
#else
               for (i=1, fin=false; !fin && i<=str.Length(); i++)
#endif
               {
                  if (str[i] == ']')
                  {
#if defined(_MSC_VER)
                     memory->PushBack_UInt8((unsigned char)std::stoi(str_int));
#else
                     memory->PushBack_UInt8((unsigned char)StrToInt(str_int));
#endif
                     fin = true;
                  }
                  else if (str[i] == ',')
                  {
#if defined(_MSC_VER)
                     memory->PushBack_UInt8((unsigned char)std::stoi(str_int));
#else
                     memory->PushBack_UInt8((unsigned char)StrToInt(str_int));
#endif
                     str_int = "";
                  }
                  else if (str[i] >= '0' && str[i] <= '9')
                  {
#if defined(_MSC_VER)
                     //str_int.insert(str_int.length(), i, str[i]);
                     str_int.insert(str_int.length(), 1, str[i]);
#else
                     str_int.Insert(str[i], str_int.Length()+1);
#endif
                  }
               }
               result = true;
            }
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_UInt32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned long> *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
unsigned long data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XMLCFG_tUInt32) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         //if (update || !parameter->Update())
         {
#if defined(_MSC_VER)
            data = std::stoul(AnsiString(next_attribute.value()));
#else
            data = StrToInt(AnsiString(next_attribute.value()));
#endif
            parameter->Set(data);
            result = true;
         }
//         if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//         {
//#if defined(_MSC_VER)
//            *parameter = std::stoul(AnsiString(next_attribute.value()));
//#else
//            *parameter = StrToInt(AnsiString(next_attribute.value()));
//#endif
//            result = true;
//         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_Register32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned long> *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
unsigned long data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      //if (update || !parameter->Update())
      {
#if defined(_MSC_VER)
         data = std::stoul(AnsiString(next_attribute.value()));
#else
         data = StrToInt(AnsiString(next_attribute.value()));
#endif
         parameter->Set(data);
         result = true;
      }
//      if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//      {
//#if defined(_MSC_VER)
//         *parameter = std::stoul(AnsiString(next_attribute.value()));
//#else
//         *parameter = StrToInt(AnsiString(next_attribute.value()));
//#endif
//         result = true;
//      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_Register16 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned short> *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
unsigned long data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      //if (update || !parameter->Update())
      {
#if defined(_MSC_VER)
         data = std::stoul(AnsiString(next_attribute.value()));
#else
         data = StrToInt(AnsiString(next_attribute.value()));
#endif
         parameter->Set((unsigned short)data);
         result = true;
      }
//      if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//      {
//#if defined(_MSC_VER)
//         *parameter = std::stoul(AnsiString(next_attribute.value()));
//#else
//         *parameter = StrToInt(AnsiString(next_attribute.value()));
//#endif
//         result = true;
//      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_Register8 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned char> *parameter)
{
bool result = false;
pugi::xml_attribute next_attribute;
unsigned long data;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      //if (update || !parameter->Update())
      {
#if defined(_MSC_VER)
         data = std::stoul(AnsiString(next_attribute.value()));
#else
         data = StrToInt(AnsiString(next_attribute.value()));
#endif
         parameter->Set((unsigned char)data);
         result = true;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CXML_CONFIG::GetAttribute_UInt16 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned short> *parameter)
{
bool result = false;
unsigned long data;
pugi::xml_attribute next_attribute;

   if (strcmp(attribute->value(), name) == 0)
   {
      next_attribute = attribute->next_attribute();
      if (strcmp(next_attribute.value(), XMLCFG_tUInt32) == 0)
      {
         next_attribute = next_attribute.next_attribute();
         //if (update || !parameter->Update())
         {
#if defined(_MSC_VER)
            data = std::stoul(AnsiString(next_attribute.value()));
#else
            data = StrToInt(AnsiString(next_attribute.value()));
#endif
            parameter->Set((unsigned short)data);
            result = true;
         }
//         if (strcmp(next_attribute.name(), XMLCFG_pValue) == 0)
//         {
//#if defined(_MSC_VER)
//            data = std::stoul(AnsiString(next_attribute.value()));
//            *parameter = (unsigned short)data;
//#else
//            *parameter = StrToInt(AnsiString(next_attribute.value()));
//#endif
//            result = true;
//         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_TGC (pugi::xml_node node_data, CXMLParameter<vector<unsigned char> > *data)
{
pugi::xml_node node, node_tgc;

   if (strcmp(node_data.name(), XMLCFG_eTGC) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eMemory) == 0)
         {
            if (GetAttribute_Memory(&node.first_attribute(), XMLCFG_pNameTGC_CURVE, data)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_BUSSAR (pugi::xml_node node_data, TXML_AFE_BUSSAR *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eBUSSAR) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register8(&node.first_attribute(), XMLCFG_pNameEXTERNAL_TRIGGER, &data->external_trigger)) {}
//            else if (GetAttribute_Register8(&node.first_attribute(), XMLCFG_pNameDEC_RATIO, &data->decimation_ratio)) {}
//            else if (GetAttribute_Register32(&node.first_attribute(), XMLCFG_pNameNUM_SAMPLES, &data->n_samples)) {}
//            else if (GetAttribute_Register32(&node.first_attribute(), XMLCFG_pNameWATER_DELAY, &data->water_delay)) {}
//            else if (GetAttribute_Register8(&node.first_attribute(), XMLCFG_pNameLOG2_AVERAGE, &data->log2_average)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG21 (pugi::xml_node node_data, TXML_AFE_SPI_REG21 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG21) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIGITAL_HPF_FILTER_ENABLE_1_4, &data->DIGITAL_HPF_FILTER_ENABLE_1_4)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIGITAL_HPF_FILTER_K_CH_1_4, &data->DIGITAL_HPF_FILTER_K_CH_1_4)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG33 (pugi::xml_node node_data, TXML_AFE_SPI_REG33 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG33) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIGITAL_HPF_FILTER_ENABLE_5_8, &data->DIGITAL_HPF_FILTER_ENABLE_5_8)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIGITAL_HPF_FILTER_K_CH_5_8, &data->DIGITAL_HPF_FILTER_K_CH_5_8)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG51 (pugi::xml_node node_data, TXML_AFE_SPI_REG51 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG51) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLPF_PROGRAMMABILITY, &data->LPF_PROGRAMMABILITY)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePGA_INTEGRATOR_DISABLE, &data->PGA_INTEGRATOR_DISABLE)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePGA_CLAMP_LEVEL, &data->PGA_CLAMP_LEVEL)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePGA_GAIN_CONTROL, &data->PGA_GAIN_CONTROL)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG52 (pugi::xml_node node_data, TXML_AFE_SPI_REG52 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG52) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameACTIVE_TERMINATION, &data->ACTIVE_TERMINATION)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameACT_TER_ENA_CTRL, &data->ACT_TER_ENA_CTRL)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePRESET_ACTIVE_TERMINATIONS, &data->PRESET_ACTIVE_TERMINATIONS)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameACTIVE_TERMINATION_ENABLE, &data->ACTIVE_TERMINATION_ENABLE)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLNA_INPUT_CLAMP_SETTING, &data->LNA_INPUT_CLAMP_SETTING)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLNA_INTEGRATOR_DISABLE, &data->LNA_INTEGRATOR_DISABLE)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLNA_GAIN, &data->LNA_GAIN)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLNA_INDIVIDUAL_CH_CNTL, &data->LNA_INDIVIDUAL_CH_CNTL)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG59 (pugi::xml_node node_data, TXML_AFE_SPI_REG59 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG59) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameHPF_LNA, &data->HPF_LNA)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIG_TGC_ATT_GAIN, &data->DIG_TGC_ATT_GAIN)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameDIG_TGC_ATT, &data->DIG_TGC_ATT)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameCW_SUM_AMP_PDN, &data->CW_SUM_AMP_PDN)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePGA_TEST_MODE, &data->PGA_TEST_MODE)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI_REG61 (pugi::xml_node node_data, TXML_AFE_SPI_REG61 *data)
//{
//pugi::xml_node node;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eREG61) == 0)
//   {
//      for (node = node_data.first_child(); node; node = node.next_sibling())
//      {
//         if (strcmp(node.name(), XMLCFG_eRegister) == 0)
//         {	
//            if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameV2I_CLAMP, &data->V2I_CLAMP)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNameLPF_5MHz, &data->LPF_5MHz)) {}
//            else if (GetAttribute_Register16(&node.first_attribute(), XMLCFG_pNamePGA_CLAMP_MINUS6DBFS, &data->PGA_CLAMP_minus6dBFS)) {}
//         }
//      }
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE_SPI (pugi::xml_node node_data, TXML_AFE_SPI *data)
//{
//pugi::xml_node node;
//int result;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eSPI) == 0)
//   {
//      if ((result = GetData_AFE_SPI_REG21(node_data.child(XMLCFG_eREG21), &data->reg21)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI_REG33(node_data.child(XMLCFG_eREG33), &data->reg33)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI_REG51(node_data.child(XMLCFG_eREG51), &data->reg51)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI_REG52(node_data.child(XMLCFG_eREG52), &data->reg52)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI_REG59(node_data.child(XMLCFG_eREG59), &data->reg59)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI_REG61(node_data.child(XMLCFG_eREG61), &data->reg61)) < 0) return RLOG(result);
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_AFE (pugi::xml_node node_data, TXML_AFE *data)
//{
//int result;
//
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eAFE) == 0)
//   {
//      if ((result = GetData_AFE_BUSSAR(node_data.child(XMLCFG_eBUSSAR), &data->bussar)) < 0) return RLOG(result);
//      if ((result = GetData_AFE_SPI(node_data.child(XMLCFG_eSPI), &data->spi)) < 0) return RLOG(result);
//   }
//   return EXML_NONE;
//}
//// -----------------------------------------------------------------------------
///**
//
//*/
//// -----------------------------------------------------------------------------
//int CXML_CONFIG::GetData_BASERegisters(pugi::xml_node node_data, TXML_BASERegisters *data)
//{
//   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
//   if (strcmp(node_data.name(), XMLCFG_eBASERegisters) == 0)
//   {
//      GetData_AFE(node_data.child(XMLCFG_eAFE), &data->afe);
//      //GetData_PULSER(node_data.child(XMLCFG_ePULSER), &data->pulser);
//      GetData_TGC(node_data.child(XMLCFG_eTGC), &data->tgc_curve);
//   }
//   return EXML_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_Pulser (pugi::xml_node node_data, TXML_Pulser *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_ePulserParameters) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNamePulserEnabled, &data->pulser_enabled)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNamePulsesNumber, &data->pulse_amplitude)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNamePulseWidth, &data->n_pulses)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameAutoPulseWidth, &data->pulse_width)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNamePulseAmplitude, &data->auto_pulse_width)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_Acquisition (pugi::xml_node node_data, TXML_Acquisition *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eAcquisitionParameters) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameGain, &data->gain)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameAcqMode, &data->acq_mode)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameAttenuator, &data->attenuator)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameAcqDelayDistance, &data->acq_delay_time)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameAcqDelayTime, &data->acq_delay_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameAcqDistance, &data->acq_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameAcqTime, &data->acq_time)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameMaterialVelocity, &data->material_velocity)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNamePRFFrequency, &data->prf_frequency)) {}
            //else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameTriggerSource, &data->trigger_source)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameTriggerLevelEnabled, &data->trigger_level_enabled)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameTriggerLevel, &data->trigger_level)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSelectedAmplifier, &data->selected_amplifier)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_DSP (pugi::xml_node node_data, TXML_DSP *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eDSPParameters) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            //if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSamplingFrequency, &data->sampling_frequency)) {}
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameAutoSamplingFrequency, &data->auto_sampling_frequency)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameDownSamplingFactor, &data->down_sampling_factor)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameProcessingType, &data->processing_type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameAverageSignalsNumber, &data->average_n_signals)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEMISignalsNumber, &data->emi_n_signals)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameReductionFactor, &data->reduction_factor)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameRFFilterEnabled, &data->rf_filter_enabled)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameRFFilterLow, &data->rf_filter_low)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameRFFilterHigh, &data->rf_filter_high)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_Probe (pugi::xml_node node_data, TXML_Probe *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eProbeParameters) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameProbeFrequency, &data->probe_frequency)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_HWGate (pugi::xml_node node_data, TXML_HWGate *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eHWGate) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateId, &data->id)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateEnabled, &data->enabled)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateType, &data->type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateFirstLinked, &data->first_linked)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameHWGateStartDistance, &data->start_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameHWGateStartTime, &data->start_time)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateStartSamples, &data->start_samples)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameHWGateWidthDistance, &data->width_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameHWGateWidthTime, &data->width_time)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateWidthSamples, &data->width_samples)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameHWGateThresholdValue, &data->threshold_value)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameHWGateThresholdAD, &data->threshold_ad)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_SWGate (pugi::xml_node node_data, TXML_SWGate *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eSWGate) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateId, &data->id)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateEnabled, &data->enabled)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateType, &data->type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateFirstLinked, &data->first_linked)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSWGateStartDistance, &data->start_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSWGateStartTime, &data->start_time)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateStartSamples, &data->start_samples)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSWGateWidthDistance, &data->width_distance)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSWGateWidthTime, &data->width_time)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateWidthSamples, &data->width_samples)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameSWGateThresholdValue, &data->threshold_value)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameSWGateThresholdAD, &data->threshold_ad)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_ScanEncoder (pugi::xml_node node_data, TXML_ScanEncoder *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eEncoder) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderId, &data->id)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderSign, &data->sign)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderStepsMM, &data->steps_mm)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameEncoderResolution, &data->resolution)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderResolutionSteps, &data->resolution_steps)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameEncoderLength, &data->length)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_ScanPlanning (pugi::xml_node node_data, TXML_ScanPlanning *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eScanPlanning) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameScanPlanning_TriggerSource, &data->trigger_source)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameScanPlanning_TriggerLength, &data->trigger_length)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameScanPlanning_TriggerResolution, &data->trigger_resolution)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameScanPlanning_AuxiliarLength, &data->auxiliar_length)) {}
            else if (GetAttribute_Float(&node.first_attribute(), XMLCFG_pNameScanPlanning_AuxiliarResolution, &data->auxiliar_resolution)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameScanPlanning_AuxiliarEnabled, &data->auxiliar_enabled)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameScanPlanning_CarriageReturn, &data->carriage_return)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameScanPlanning_StartLeft, &data->start_left)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameScanPlanning_StartUp, &data->start_up)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::GetData_Encoder (pugi::xml_node node_data, TXML_Encoder *data)
{
pugi::xml_node node, node_tgc;

   if (data == NULL) return ELOG(charEXML_Parameter, EXML_Parameter);
   if (strcmp(node_data.name(), XMLCFG_eEncoderConfig) == 0)
   {
      for (node = node_data.first_child(); node; node = node.next_sibling())
      {
         if (strcmp(node.name(), XMLCFG_eParameter) == 0)
         {
            if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderTriggerId, &data->trigger)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderAuxiliarEnabled, &data->auxiliar_enabled)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderAuxiliarType, &data->auxiliar_type)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderAuxiliarEncoderId, &data->auxiliar_encoder)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), XMLCFG_pNameEncoderAuxiliarIndexId, &data->auxiliar_index)) {}
         }
      }
   }
   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::LoadData(void)
{
pugi::xml_node node_root, node, node_vch, node_hw_gate, node_sw_gate, node_scan_encoder;
TXML_VirtualChannel vch_struct;
TXML_HWGate hw_gate_struct;
TXML_SWGate sw_gate_struct;
TXML_ScanEncoder scan_encoder_struct;

   ClearData();
   //XMLCFG_ResetData(&cfg_);
   node_root = CXML::doc_.child(XMLCFG_eAPIUT);
   for (node_vch = node_root.child(XMLCFG_eVirtualChannel); node_vch != NULL; node_vch = node_vch.next_sibling())
   {
      if (strcmp(node_vch.name(), XMLCFG_eVirtualChannel) == 0)
      {         
         XMLCFG_ResetData_VCH(&vch_struct);
         GetData_Pulser(node_vch.child(XMLCFG_ePulserParameters), &vch_struct.pulser);
         GetData_Acquisition(node_vch.child(XMLCFG_eAcquisitionParameters), &vch_struct.acquisition);
         GetData_DSP(node_vch.child(XMLCFG_eDSPParameters), &vch_struct.dsp);
         GetData_Probe(node_vch.child(XMLCFG_eProbeParameters), &vch_struct.probe);

         for (node_hw_gate = node_vch.child(XMLCFG_eHWGate); node_hw_gate != NULL; node_hw_gate = node_hw_gate.next_sibling())
         {            
            if (strcmp(node_hw_gate.name(), XMLCFG_eHWGate) == 0)
            {         
               XMLCFG_ResetData_HWGate(&hw_gate_struct);
               GetData_HWGate(node_hw_gate, &hw_gate_struct);
               vch_struct.hw_gate.push_back(hw_gate_struct);
            }
         }

         for (node_sw_gate = node_vch.child(XMLCFG_eSWGate); node_sw_gate != NULL; node_sw_gate = node_sw_gate.next_sibling())
         {
            if (strcmp(node_sw_gate.name(), XMLCFG_eSWGate) == 0)
            {         
               XMLCFG_ResetData_SWGate(&sw_gate_struct);
               GetData_SWGate(node_sw_gate, &sw_gate_struct);
               vch_struct.sw_gate.push_back(sw_gate_struct);
            }
         }

         cfg_.vch.push_back(vch_struct);
      }
   }

   GetData_ScanPlanning(node_root.child(XMLCFG_eScanPlanning), &cfg_.scan_planning);

   GetData_Encoder(node_root.child(XMLCFG_eEncoderConfig), &cfg_.encoder);
   for (node_scan_encoder = node_root.child(XMLCFG_eEncoderConfig).child(XMLCFG_eEncoder); node_scan_encoder != NULL; node_scan_encoder = node_scan_encoder.next_sibling())
   {
      if (strcmp(node_scan_encoder.name(), XMLCFG_eEncoder) == 0)
      {         
         GetData_ScanEncoder(node_scan_encoder, &scan_encoder_struct);
         cfg_.encoder.scan.push_back(scan_encoder_struct);
      }
   }

   return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CXML_CONFIG::ClearData(void)
{
int i;
   //for (i=0; i<cfg_.vch.size(); i++)
   //{
   //   if (cfg_.vch[i] != NULL) delete cfg_.vch[i];
   //}
   for (i=0; i<cfg_.vch.size(); i++) 
   {
      cfg_.vch[i].hw_gate.clear();   
      cfg_.vch[i].sw_gate.clear();
   }
   cfg_.vch.clear();
   cfg_.encoder.scan.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TXML_VirtualChannel *CXML_CONFIG::GetVirtualChannel_Data(int id_vch)
{
TXML_VirtualChannel *result = NULL;

   if (id_vch < cfg_.vch.size()) result = &cfg_.vch[id_vch];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TXML_Encoder *CXML_CONFIG::GetEncoder_Data(void)
{
   return &cfg_.encoder;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TXML_ScanPlanning *CXML_CONFIG::GetScanPlanning_Data(void)
{
   return &cfg_.scan_planning;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CXML_CONFIG::SetDefaultValues(void)
{
//TXML_MotorMotionSetup data;
//
//   XML_GetDefaultValues(&data);
//   SetData(&data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_CONFIG::SaveToFile(AnsiString file)
{
   if (FS_FileExists((char *)file.c_str())) remove((char *)file.c_str());
   CXML::doc_.save_file(file.c_str());
   return EXML_NONE;
}





// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLCFG_ResetData_SWGate(TXML_SWGate *xml)
{
   if (xml != NULL)
   {
      xml->enabled.Set(0);
      xml->type.Set(0);
      xml->first_linked.Set(0);
      xml->start_distance.Set(0);
      xml->start_time.Set(0);
      xml->start_samples.Set(0);
      xml->width_distance.Set(100);
      xml->width_time.Set(100);
      xml->width_samples.Set(100);
      xml->threshold_value.Set(0);
      xml->threshold_ad.Set(0);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLCFG_ResetData_HWGate(TXML_HWGate *xml)
{
   if (xml != NULL) 
   {  
      xml->enabled.Set(0);
      xml->type.Set(0);
      xml->first_linked.Set(0);
      xml->start_distance.Set(0);
      xml->start_time.Set(0);
      xml->start_samples.Set(0);
      xml->width_distance.Set(100);
      xml->width_time.Set(100);
      xml->width_samples.Set(100);
      xml->threshold_value.Set(0);
      xml->threshold_ad.Set(0);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLCFG_ResetData_VCH(TXML_VirtualChannel *xml_vch)
{
   if (xml_vch != NULL) 
   {
      // Pulser

      xml_vch->pulser.pulser_enabled.Set(0);
      xml_vch->pulser.pulse_amplitude.Set(100);
      xml_vch->pulser.n_pulses.Set(1);
      xml_vch->pulser.pulse_width.Set(100);

      // Acquisition Parameters

      xml_vch->acquisition.gain.Set(20);
      xml_vch->acquisition.acq_mode.Set(0);
      xml_vch->acquisition.attenuator.Set(0);
      xml_vch->acquisition.acq_delay_time.Set(0);
      xml_vch->acquisition.acq_delay_distance.Set(0);
      xml_vch->acquisition.acq_distance.Set(100);
      xml_vch->acquisition.acq_time.Set(100);
      xml_vch->acquisition.material_velocity.Set(5000);
      xml_vch->acquisition.prf_frequency.Set(1000);      
      xml_vch->acquisition.trigger_level_enabled.Set(0);
      xml_vch->acquisition.trigger_level.Set(0);
      xml_vch->acquisition.selected_amplifier.Set(0);

      // Digital Signal Processing

      //xml_vch->dsp.sampling_frequency.Set(100);
      xml_vch->dsp.auto_sampling_frequency.Set(0);
      xml_vch->dsp.down_sampling_factor.Set(1);
      xml_vch->dsp.processing_type.Set(0);
      xml_vch->dsp.average_n_signals.Set(8);
      xml_vch->dsp.emi_n_signals.Set(3);
      xml_vch->dsp.reduction_factor.Set(0);
      xml_vch->dsp.rf_filter_enabled.Set(0);
      xml_vch->dsp.rf_filter_low.Set(0);
      xml_vch->dsp.rf_filter_high.Set(30000);

      // UT Probe

      xml_vch->probe.probe_frequency.Set(5);
   
   //// _____________________________________________________________________________
   //// ----- Hardware Gates

   //   if ((n_data = UT_RangeHWGatesNumber()) > 0) xml_vch->hw_gate.resize(n_data);
   //   else xml_vch->hw_gate.clear();

   //   for (i=0; i<xml_vch->hw_gate.size(); i++)
   //   {
   //      xml_vch->hw_gate[i].enabled.Set(0);
   //      xml_vch->hw_gate[i].type.Set(0);
   //      xml_vch->hw_gate[i].first_linked.Set(0);
   //      xml_vch->hw_gate[i].start_distance.Set(0);
   //      xml_vch->hw_gate[i].start_time.Set(0);
   //      xml_vch->hw_gate[i].start_samples.Set(0);
   //      xml_vch->hw_gate[i].width_distance.Set(100);
   //      xml_vch->hw_gate[i].width_time.Set(100);
   //      xml_vch->hw_gate[i].width_samples.Set(100);
   //      xml_vch->hw_gate[i].threshold_value.Set(0);
   //      xml_vch->hw_gate[i].threshold_ad.Set(0);
   //   }

   //// _____________________________________________________________________________
   //// ----- Software Gates

   //   if ((n_data = UT_RangeSWGatesNumber()) > 0) xml_vch->sw_gate.resize(n_data);
   //   else xml_vch->sw_gate.clear();

   //   for (i=0; i<xml_vch->sw_gate.size(); i++)
   //   {
   //      xml_vch->sw_gate[i].enabled.Set(0);
   //      xml_vch->sw_gate[i].type.Set(0);
   //      xml_vch->sw_gate[i].first_linked.Set(0);
   //      xml_vch->sw_gate[i].start_distance.Set(0);
   //      xml_vch->sw_gate[i].start_time.Set(0);
   //      xml_vch->sw_gate[i].start_samples.Set(0);
   //      xml_vch->sw_gate[i].width_distance.Set(100);
   //      xml_vch->sw_gate[i].width_time.Set(100);
   //      xml_vch->sw_gate[i].width_samples.Set(100);
   //      xml_vch->sw_gate[i].threshold_value.Set(0);
   //      xml_vch->sw_gate[i].threshold_ad.Set(0);
   //   }
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void XMLCFG_ResetData(TXML_Config *xml_cfg)
{
int i, j, n_data;

   if (xml_cfg != NULL) 
   {
      if ((n_data = UT_GetVirtualChannelsNumber()) > 0) xml_cfg->vch.resize(n_data);
      for (i=0; i<xml_cfg->vch.size(); i++) 
      {
         XMLCFG_ResetData_VCH(&xml_cfg->vch[i]);

         if ((n_data = UT_RangeHWGatesNumber()) > 0) xml_cfg->vch[i].hw_gate.resize(n_data);
         else xml_cfg->vch[i].hw_gate.clear();

         for (j=0; j<xml_cfg->vch[i].hw_gate.size(); j++) XMLCFG_ResetData_HWGate(&xml_cfg->vch[i].hw_gate[j]);

         if ((n_data = UT_RangeSWGatesNumber()) > 0) xml_cfg->vch[i].sw_gate.resize(n_data);
         else xml_cfg->vch[i].sw_gate.clear();

         for (j=0; j<xml_cfg->vch[i].sw_gate.size(); j++) XMLCFG_ResetData_SWGate(&xml_cfg->vch[i].sw_gate[j]);
      }
         
      xml_cfg->scan_planning.trigger_source.Set(0);
      xml_cfg->scan_planning.trigger_length.Set(100);
      xml_cfg->scan_planning.trigger_resolution.Set(1);
      xml_cfg->scan_planning.auxiliar_length.Set(100);
      xml_cfg->scan_planning.auxiliar_resolution.Set(1);
      xml_cfg->scan_planning.auxiliar_enabled.Set(0);
      xml_cfg->scan_planning.carriage_return.Set(1);
      xml_cfg->scan_planning.start_left.Set(1);
      xml_cfg->scan_planning.start_up.Set(1);

      xml_cfg->encoder.trigger.Set(0);
      xml_cfg->encoder.auxiliar_enabled.Set(0);
      xml_cfg->encoder.auxiliar_type.Set(0);
      xml_cfg->encoder.auxiliar_encoder.Set(0);
      xml_cfg->encoder.auxiliar_index.Set(0);

      if ((n_data = UT_RangeEncodersNumber()) > 0) xml_cfg->encoder.scan.resize(n_data);
      else xml_cfg->encoder.scan.clear();

      for (i=0; i<xml_cfg->encoder.scan.size(); i++)
      {
	      xml_cfg->encoder.scan[i].sign.Set(0);
	      xml_cfg->encoder.scan[i].steps_mm.Set(10);
         xml_cfg->encoder.scan[i].resolution.Set(1);
         xml_cfg->encoder.scan[i].resolution_steps.Set(10);
         xml_cfg->encoder.scan[i].length.Set(100);
      }
   }
}



