// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "ut_config.h"
#include "ut_config_v1.h"
#include "ut_config_v2.h"
#include "ut_config_v3.h"
#include "ut_config_v4.h"
#include "ut_config_v5.h"
#include "ut_get.h"
#include "ut_info.h"
#include "ut_error_code.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscconfig.h"
#endif
#include "hwdsc.h"
#include "hwdsc_config.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_command.h"
#include "log.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "fileformat.h"
#include "cfg_hw.h"
#include "ut_alog.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

TUT_ConfigData_v5 gb_ut_cfg_v5;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ClearConfigData_v5 (void)
{
int i;

	for (i=0; i<gb_ut_cfg_v5.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v5.virtual_channel[i] != NULL)
         delete gb_ut_cfg_v5.virtual_channel[i];
   }
   gb_ut_cfg_v5.virtual_channel.clear();
   gb_ut_cfg_v5.encoder_sign.clear();
   gb_ut_cfg_v5.encoder_scan_length.clear();
   gb_ut_cfg_v5.encoder_steps_mm.clear();
   gb_ut_cfg_v5.encoder_scan_resolution.clear();
   gb_ut_cfg_v5.encoder_scan_resolution_steps.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v5_v1 (void)
{
CVirtualChannel *aux;
int i, j, n_encoder;
float data_float;

   if (gb_load_config_virtual_channel.size() == 0) return 0;
   n_encoder = (int)gb_load_encoder_sign.size();
   if (n_encoder != gb_load_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_load_encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_load_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_load_encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

// .............................................................................
   UT_ClearConfigData_v5();

// .............................................................................
   for (i=0; i<gb_load_config_virtual_channel.size(); i++)
   {
      if (gb_load_config_virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_load_config_virtual_channel[i]->material_velocity;
         aux->material_velocity_type = gb_load_config_virtual_channel[i]->material_velocity_type;
         aux->material = gb_load_config_virtual_channel[i]->material;
         aux->reject = gb_load_config_virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;//gb_load_config_virtual_channel[i]->auto_sampling_frequency;
         aux->cfg_.pe_tr = gb_load_config_virtual_channel[i]->pe_tr;
         aux->cfg_.acq_mode = gb_load_config_virtual_channel[i]->acq_mode;
         aux->cfg_.tx = gb_load_config_virtual_channel[i]->tx;
         aux->cfg_.rx = gb_load_config_virtual_channel[i]->rx;
         if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware())
            aux->pcs = 0;
         else
            aux->pcs = gb_load_config_virtual_channel[i]->pcs;
         aux->thickness = gb_load_config_virtual_channel[i]->thickness;
         aux->fir_low_frequency = gb_load_config_virtual_channel[i]->fir_low_frequency;
         aux->fir_high_frequency = gb_load_config_virtual_channel[i]->fir_high_frequency;
         aux->fir_enable = gb_load_config_virtual_channel[i]->fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;//gb_load_config_virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_load_config_virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_load_config_virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_load_config_virtual_channel[i]->delay_probe;

         // Parámetros Software
         for (j=0; j<SW_N_GATES && j<gb_load_sw_gate_number; j++)
         {
            aux->cfg_.sw_gate[j].start_distance = gb_load_config_virtual_channel[i]->sw_gate[j].start;
            aux->cfg_.sw_gate[j].width_distance = gb_load_config_virtual_channel[i]->sw_gate[j].width;
            aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].threshold = gb_load_config_virtual_channel[i]->sw_gate[j].threshold;
            aux->cfg_.sw_gate[j].enable = gb_load_config_virtual_channel[i]->sw_gate[j].enable;
            aux->cfg_.sw_gate[j].type = gb_load_config_virtual_channel[i]->sw_gate[j].type;
            aux->cfg_.sw_gate[j].view_type = gb_load_config_virtual_channel[i]->sw_gate[j].view_type;
         }

         gb_ut_cfg_v5.virtual_channel.push_back(aux);
      }
   }

   gb_ut_cfg_v5.encoder_trigger = gb_load_encoder_trigger;
   if (gb_load_encoder_trigger == 0) gb_ut_cfg_v5.encoder_auxiliar = 1;
   else gb_ut_cfg_v5.encoder_auxiliar = 0;
   if (n_encoder > 0)
   {
      gb_ut_cfg_v5.encoder_sign = gb_load_encoder_sign;
      gb_ut_cfg_v5.encoder_steps_mm = gb_load_encoder_steps_mm;
      gb_ut_cfg_v5.encoder_scan_length = gb_load_encoder_scan_length;
      gb_ut_cfg_v5.encoder_scan_resolution = gb_load_encoder_scan_resolution;
      gb_ut_cfg_v5.encoder_scan_resolution_steps = gb_load_encoder_scan_resolution_steps;
   }

   gb_ut_cfg_v5.trigger_source = gb_load_trigger_source;
   gb_ut_cfg_v5.scan_time = gb_load_scan_time;
   gb_ut_cfg_v5.scan_lines = gb_load_scan_lines;
   gb_ut_cfg_v5.scan_lines_view = gb_load_scan_lines_view;
   gb_ut_cfg_v5.auxiliar_scan_enabled = 1;

// .............................................................................
   for (i=0; i<gb_load_config_virtual_channel.size(); i++)
      delete gb_load_config_virtual_channel[i];
   gb_load_config_virtual_channel.clear();
   gb_load_encoder_scan_length.clear();
   gb_load_encoder_scan_resolution.clear();
   gb_load_encoder_scan_resolution_steps.clear();
   gb_load_encoder_sign.clear();
   gb_load_encoder_steps_mm.clear();

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v5_v2 (void)
{
int i, j, n_encoder;
CVirtualChannel *aux = NULL;
float data_float;

   if (gb_ut_cfg_v2.virtual_channel.size() == 0) return 0;
   n_encoder = (int)gb_ut_cfg_v2.encoder_sign.size();
   if (n_encoder != (int)gb_ut_cfg_v2.encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v2.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v2.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v2.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

// .............................................................................
   UT_ClearConfigData_v5();

// .............................................................................
   for (i=0; i<gb_ut_cfg_v2.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v2.virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_ut_cfg_v2.virtual_channel[i]->material_velocity;
         aux->material_velocity_type = gb_ut_cfg_v2.virtual_channel[i]->material_velocity_type;
         aux->material = gb_ut_cfg_v2.virtual_channel[i]->material;
         aux->reject = gb_ut_cfg_v2.virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;//gb_ut_cfg_v2.virtual_channel[i]->auto_sampling_frequency;
         aux->cfg_.pe_tr = gb_ut_cfg_v2.virtual_channel[i]->pe_tr;
         aux->cfg_.acq_mode = gb_ut_cfg_v2.virtual_channel[i]->acq_mode;
         aux->cfg_.tx = gb_ut_cfg_v2.virtual_channel[i]->tx;
         aux->cfg_.rx = gb_ut_cfg_v2.virtual_channel[i]->rx;
         if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
         else aux->pcs = gb_ut_cfg_v2.virtual_channel[i]->pcs;
         aux->thickness = gb_ut_cfg_v2.virtual_channel[i]->thickness;
         aux->fir_low_frequency = gb_ut_cfg_v2.virtual_channel[i]->fir_low_frequency;
         aux->fir_high_frequency = gb_ut_cfg_v2.virtual_channel[i]->fir_high_frequency;
         aux->fir_enable = gb_ut_cfg_v2.virtual_channel[i]->fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;//gb_ut_cfg_v2.virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_ut_cfg_v2.virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_ut_cfg_v2.virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_ut_cfg_v2.virtual_channel[i]->delay_probe;

         // Parámetros Software
         for (j=0; j<SW_N_GATES; j++)
         {
            aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].start;
            aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].width;
            aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].threshold;
            aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].enable;
            aux->cfg_.sw_gate[j].type = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].type;
            aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v2.virtual_channel[i]->sw_gate[j].view_type;
         }

         gb_ut_cfg_v5.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg_v5.encoder_sign.assign (  gb_ut_cfg_v2.encoder_sign.begin(),
                                       gb_ut_cfg_v2.encoder_sign.end());
      gb_ut_cfg_v5.encoder_steps_mm.assign ( gb_ut_cfg_v2.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v2.encoder_steps_mm.end());
      gb_ut_cfg_v5.encoder_scan_length.assign ( gb_ut_cfg_v2.encoder_scan_length.begin(),
                                             gb_ut_cfg_v2.encoder_scan_length.end());
      gb_ut_cfg_v5.encoder_scan_resolution.assign (   gb_ut_cfg_v2.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v2.encoder_scan_resolution.end());
      gb_ut_cfg_v5.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v2.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v2.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg_v5.trigger_source = gb_ut_cfg_v2.trigger_source;
   gb_ut_cfg_v5.encoder_trigger = gb_ut_cfg_v2.encoder_trigger;
   gb_ut_cfg_v5.encoder_auxiliar = gb_ut_cfg_v2.encoder_auxiliar;
   gb_ut_cfg_v5.auxiliar_scan_enabled = 1;
   gb_ut_cfg_v5.scan_time = gb_ut_cfg_v2.scan_time;
   gb_ut_cfg_v5.scan_lines = gb_ut_cfg_v2.scan_lines;
   gb_ut_cfg_v5.scan_lines_view = gb_ut_cfg_v2.scan_lines_view;

// .............................................................................
   for (i=0; i<gb_ut_cfg_v2.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v2.virtual_channel[i] != NULL)
         delete gb_ut_cfg_v2.virtual_channel[i];
   }
   gb_ut_cfg_v2.virtual_channel.clear();
   gb_ut_cfg_v2.encoder_sign.clear();
   gb_ut_cfg_v2.encoder_scan_length.clear();
   gb_ut_cfg_v2.encoder_steps_mm.clear();
   gb_ut_cfg_v2.encoder_scan_resolution.clear();
   gb_ut_cfg_v2.encoder_scan_resolution_steps.clear();

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v5_v3 (void)
{
int i, j, n_encoder;
CVirtualChannel *aux = NULL;
float data_float;

   if (gb_ut_cfg_v3.virtual_channel.size() == 0) return 0;
   n_encoder = (int)gb_ut_cfg_v3.encoder_sign.size();
   if (n_encoder != (int)gb_ut_cfg_v3.encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v3.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v3.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v3.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

// .............................................................................
   UT_ClearConfigData_v5();

// .............................................................................
   for (i=0; i<gb_ut_cfg_v3.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v3.virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_ut_cfg_v3.virtual_channel[i]->material_velocity;
         aux->material_velocity_type = gb_ut_cfg_v3.virtual_channel[i]->material_velocity_type;
         aux->material = gb_ut_cfg_v3.virtual_channel[i]->material;
         aux->reject = gb_ut_cfg_v3.virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;//gb_ut_cfg_v3.virtual_channel[i]->auto_sampling_frequency;
         aux->cfg_.pe_tr = gb_ut_cfg_v3.virtual_channel[i]->pe_tr;
         aux->cfg_.acq_mode = gb_ut_cfg_v3.virtual_channel[i]->acq_mode;
         aux->cfg_.tx = gb_ut_cfg_v3.virtual_channel[i]->tx;
         aux->cfg_.rx = gb_ut_cfg_v3.virtual_channel[i]->rx;
         if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
         else aux->pcs = gb_ut_cfg_v3.virtual_channel[i]->pcs;
         aux->thickness = gb_ut_cfg_v3.virtual_channel[i]->thickness;
         aux->fir_low_frequency = gb_ut_cfg_v3.virtual_channel[i]->fir_low_frequency;
         aux->fir_high_frequency = gb_ut_cfg_v3.virtual_channel[i]->fir_high_frequency;
         aux->fir_enable = gb_ut_cfg_v3.virtual_channel[i]->fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;//gb_ut_cfg_v3.virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_ut_cfg_v3.virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_ut_cfg_v3.virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_ut_cfg_v3.virtual_channel[i]->delay_probe;

         // Parámetros Software
         for (j=0; j<SW_N_GATES; j++)
         {
            aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].start;
            aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].width;
            aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].threshold;
            aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].enable;
            aux->cfg_.sw_gate[j].type = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].type;
            aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v3.virtual_channel[i]->sw_gate[j].view_type;
         }

         gb_ut_cfg_v5.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg_v5.encoder_sign.assign (  gb_ut_cfg_v3.encoder_sign.begin(),
                                       gb_ut_cfg_v3.encoder_sign.end());
      gb_ut_cfg_v5.encoder_steps_mm.assign ( gb_ut_cfg_v3.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v3.encoder_steps_mm.end());
      gb_ut_cfg_v5.encoder_scan_length.assign ( gb_ut_cfg_v3.encoder_scan_length.begin(),
                                             gb_ut_cfg_v3.encoder_scan_length.end());
      gb_ut_cfg_v5.encoder_scan_resolution.assign (   gb_ut_cfg_v3.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v3.encoder_scan_resolution.end());
      gb_ut_cfg_v5.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v3.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v3.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg_v5.trigger_source = gb_ut_cfg_v3.trigger_source;
   gb_ut_cfg_v5.encoder_trigger = gb_ut_cfg_v3.encoder_trigger;
   gb_ut_cfg_v5.encoder_auxiliar = gb_ut_cfg_v3.encoder_auxiliar;
   gb_ut_cfg_v5.auxiliar_scan_enabled = 1;
   gb_ut_cfg_v5.scan_time = gb_ut_cfg_v3.scan_time;
   gb_ut_cfg_v5.scan_lines = gb_ut_cfg_v3.scan_lines;
   gb_ut_cfg_v5.scan_lines_view = gb_ut_cfg_v3.scan_lines_view;

// .............................................................................
   for (i=0; i<gb_ut_cfg_v3.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v3.virtual_channel[i] != NULL)
         delete gb_ut_cfg_v3.virtual_channel[i];
   }
   gb_ut_cfg_v3.virtual_channel.clear();
   gb_ut_cfg_v3.encoder_sign.clear();
   gb_ut_cfg_v3.encoder_scan_length.clear();
   gb_ut_cfg_v3.encoder_steps_mm.clear();
   gb_ut_cfg_v3.encoder_scan_resolution.clear();
   gb_ut_cfg_v3.encoder_scan_resolution_steps.clear();

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v5_v4 (void)
{
int i, j, n_encoder;
CVirtualChannel *aux = NULL;
float data_float;

   if (gb_ut_cfg_v4.virtual_channel.size() == 0) return 0;
   n_encoder = (int)gb_ut_cfg_v4.encoder_sign.size();
   if (n_encoder != (int)gb_ut_cfg_v4.encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v4.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v4.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v4.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

// .............................................................................
   UT_ClearConfigData_v5();

// .............................................................................
   for (i=0; i<gb_ut_cfg_v4.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v4.virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_ut_cfg_v4.virtual_channel[i]->cfg_.material_velocity;
         aux->material_velocity_type = gb_ut_cfg_v4.virtual_channel[i]->material_velocity_type;
         aux->material = gb_ut_cfg_v4.virtual_channel[i]->material;
         aux->reject = gb_ut_cfg_v4.virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;//gb_ut_cfg_v4.virtual_channel[i]->auto_sampling_frequency;
         aux->cfg_.acq_mode = gb_ut_cfg_v4.virtual_channel[i]->cfg_.acq_mode;
         aux->cfg_.tx = gb_ut_cfg_v4.virtual_channel[i]->cfg_.tx;
         aux->cfg_.rx = gb_ut_cfg_v4.virtual_channel[i]->cfg_.rx;
         if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
         else aux->pcs = gb_ut_cfg_v4.virtual_channel[i]->pcs;
         aux->thickness = gb_ut_cfg_v4.virtual_channel[i]->thickness;
         aux->fir_low_frequency = gb_ut_cfg_v4.virtual_channel[i]->fir_low_frequency;
         aux->fir_high_frequency = gb_ut_cfg_v4.virtual_channel[i]->fir_high_frequency;
         aux->fir_enable = gb_ut_cfg_v4.virtual_channel[i]->fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;//gb_ut_cfg_v4.virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_ut_cfg_v4.virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_ut_cfg_v4.virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_ut_cfg_v4.virtual_channel[i]->delay_probe;

         // Parámetros Software
         for (j=0; j<SW_N_GATES; j++)
         {
            aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].start_distance;
            aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].width_distance;
            aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].threshold;
            aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].enable;
            aux->cfg_.sw_gate[j].type = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].type;
            aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v4.virtual_channel[i]->cfg_.sw_gate[j].view_type;
         }

         gb_ut_cfg_v5.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg_v5.encoder_sign.assign (  gb_ut_cfg_v4.encoder_sign.begin(),
                                       gb_ut_cfg_v4.encoder_sign.end());
      gb_ut_cfg_v5.encoder_steps_mm.assign ( gb_ut_cfg_v4.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v4.encoder_steps_mm.end());
      gb_ut_cfg_v5.encoder_scan_length.assign ( gb_ut_cfg_v4.encoder_scan_length.begin(),
                                             gb_ut_cfg_v4.encoder_scan_length.end());
      gb_ut_cfg_v5.encoder_scan_resolution.assign (   gb_ut_cfg_v4.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v4.encoder_scan_resolution.end());
      gb_ut_cfg_v5.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v4.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v4.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg_v5.trigger_source = gb_ut_cfg_v4.trigger_source;
   gb_ut_cfg_v5.encoder_trigger = gb_ut_cfg_v4.encoder_trigger;
   gb_ut_cfg_v5.encoder_auxiliar = gb_ut_cfg_v4.encoder_auxiliar;
   gb_ut_cfg_v5.auxiliar_scan_enabled = 1;
   gb_ut_cfg_v5.scan_time = gb_ut_cfg_v4.scan_time;
   gb_ut_cfg_v5.scan_lines = gb_ut_cfg_v4.scan_lines;
   gb_ut_cfg_v5.scan_lines_view = gb_ut_cfg_v4.scan_lines_view;

// .............................................................................
   for (i=0; i<gb_ut_cfg_v4.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v4.virtual_channel[i] != NULL)
         delete gb_ut_cfg_v4.virtual_channel[i];
   }
   gb_ut_cfg_v4.virtual_channel.clear();
   gb_ut_cfg_v4.encoder_sign.clear();
   gb_ut_cfg_v4.encoder_scan_length.clear();
   gb_ut_cfg_v4.encoder_steps_mm.clear();
   gb_ut_cfg_v4.encoder_scan_resolution.clear();
   gb_ut_cfg_v4.encoder_scan_resolution_steps.clear();

   return EUT_NONE;
}
// ----------------------------------------------------------------------------
/**
   ST_LoadConfig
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

*/
// -----------------------------------------------------------------------------
int64 UT_LoadConfigData_v5 (fstream &f)
{
uint8 data;
unsigned long n_bytes;
int data_int;
char str[255];
int result;
int i, j, n_encoder;
int hw_type;

// _____________________________________________________________________________
// ----- DATE, TIME

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- APIUT library Version

   if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- Config Data

// Información del sistema
   if ((result = ReadField (f, &hw_type)) < 0) return RLOG(result);

// ===> PARAMETROS SOFTWARE

   // Scan lines
   if ((result = ReadField (f, &gb_ut_cfg_v5.scan_lines)) < 0) return RLOG(result);
   if (gb_ut_cfg_v5.scan_lines <= 0) gb_ut_cfg_v5.scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

   // Scan lines view
   if ((result = ReadField (f, &gb_ut_cfg_v5.scan_lines_view)) < 0) return RLOG(result);

   // Trigger source
   if ((result = ReadField (f, &gb_ut_cfg_v5.trigger_source)) < 0) return RLOG(result);
	gb_ut_cfg_v5.trigger_source = 0;

   // Software scan time
   if ((result = ReadField (f, &gb_ut_cfg_v5.scan_time)) < 0) return RLOG(result);

// CANALES VIRTUALES

	// Numero de canales virtuales
   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);

   gb_ut_cfg_v5.virtual_channel.resize(data_int);
   gb_ut_cfg_v5.virtual_channel.assign(data_int, NULL);

   gb_ut_cfg_v5.log_dynamic_range_enabled.resize(data_int);
   gb_ut_cfg_v5.log_dynamic_range.resize(data_int);
   gb_ut_cfg_v5.fft_enabled.resize(data_int);
   gb_ut_cfg_v5.fft_type.resize(data_int);

   for (i=0; i<gb_ut_cfg_v5.virtual_channel.size(); i++)
   {
      gb_ut_cfg_v5.virtual_channel[i] = new CVirtualChannel(i);

   	// ID
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.id)) < 0) return RLOG(result);

   	// Rx Channel
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.rx)) < 0) return RLOG(result);

   	// Tx Channel
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.tx)) < 0) return RLOG(result);

      // Material
      if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);
      gb_ut_cfg_v5.virtual_channel[i]->material = AnsiString(str);

      // Material Velocity Type
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->material_velocity_type)) < 0)
         return RLOG(result);

      // Material Velocity
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.material_velocity)) < 0)
         return RLOG(result);
      if (gb_ut_cfg_v5.virtual_channel[i]->cfg_.material_velocity <= 0)
         gb_ut_cfg_v5.virtual_channel[i]->cfg_.material_velocity = (float)5.9;

      // PCS
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->pcs)) < 0)
         return RLOG(result);

   	// Thickness
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->thickness)) < 0)
         return RLOG(result);

//   	// Auto Sampling Frequency
//      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->auto_sampling_frequency)) < 0)
//         return RLOG(result);

   	// Pulso-eco ó Transmisión
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.pe_tr)) < 0)
         return RLOG(result);

   	// Filtro RF: Enable
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->fir_enable)) < 0)
         return RLOG(result);

   	// Filtro RF: Low Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->fir_low_frequency)) < 0)
         return RLOG(result);

   	// Filtro RF: High Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->fir_high_frequency)) < 0)
         return RLOG(result);

   	// Reject
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->reject)) < 0)
         return RLOG(result);

      // Probe Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->probe_frequency)) < 0)
         return RLOG(result);

      // Probe Angle
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->probe_angle)) < 0)
         return RLOG(result);

      // Delay Probe
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->delay_probe)) < 0)
         return RLOG(result);

//   	// Auto Pulse Width
//      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->auto_pulse_width)) < 0)
//         return RLOG(result);

   	// Rectified wave
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.rectified)) < 0)
         return RLOG(result);

   	// Acquisition Mode
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.acq_mode)) < 0)
         return RLOG(result);

   	// Logarithmic Representation Enabled
   	if ((result = ReadField (f, &gb_ut_cfg_v5.log_dynamic_range_enabled[i])) < 0)
	   	return RLOG(result);

   	// Logarithmic Representation Dynamic Range
   	if ((result = ReadField (f, &gb_ut_cfg_v5.log_dynamic_range[i])) < 0)
	   	return RLOG(result);

   	// FFT Enabled
   	if ((result = ReadField (f, &gb_ut_cfg_v5.fft_enabled[i])) < 0)
	   	return RLOG(result);

   	// FFT Type
   	if ((result = ReadField (f, &gb_ut_cfg_v5.fft_type[i])) < 0)
	   	return RLOG(result);

   	// Acquisition Distance (mm)
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->acq_distance)) < 0)
         return RLOG(result);

   	// Acquisition Time (us)
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->acq_time)) < 0)
         return RLOG(result);

   	// SW Filter Enabled
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->sw_fir_enable)) < 0)
         return RLOG(result);

   	// SW Filter Low Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->sw_fir_low_frequency)) < 0)
         return RLOG(result);

   	// SW Filter High Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->sw_fir_high_frequency)) < 0)
         return RLOG(result);

   	// Gain (dB)
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.gain_db)) < 0)
         return RLOG(result);

      // Samples Time
      if ((result = ReadField (f, gb_ut_cfg_v5.virtual_channel[i]->samples_time)) < 0)
         return RLOG(result);

   	// Auto Sampling Frequency
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->auto_sampling_frequency)) < 0)
         return RLOG(result);

   	// Auto Pulse Width
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->auto_pulse_width)) < 0)
         return RLOG(result);

   	// Auto RF Filter
      if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->auto_rf_filter)) < 0)
         return RLOG(result);

      // SW Gates Number
      if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
      if (data_int != SW_N_GATES) return ELOG(charEUT_FILE,EUT_FILE);

      for (j=0; j<SW_N_GATES; j++)
      {
      	// Enabled
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0)
            return RLOG(result);

      	// Type
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].type)) < 0)
            return RLOG(result);

      	// Start
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0)
            return RLOG(result);

      	// Width
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0)
            return RLOG(result);

      	// Threshold
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0)
            return RLOG(result);

      	// View Type
         if ((result = ReadField (f, &gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0)
            return RLOG(result);
      }
   }

   // Encoder Number
   if ((result = ReadField (f, &n_encoder)) < 0) return RLOG(result);

   gb_ut_cfg_v5.encoder_sign.resize(n_encoder);
   gb_ut_cfg_v5.encoder_steps_mm.resize(n_encoder);
   gb_ut_cfg_v5.encoder_scan_length.resize(n_encoder);
   gb_ut_cfg_v5.encoder_scan_resolution.resize(n_encoder);
   gb_ut_cfg_v5.encoder_scan_resolution_steps.resize(n_encoder);

   // Encoder Trigger
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_trigger)) < 0) return RLOG(result);

   // Encoder Auxiliar
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_auxiliar)) < 0) return RLOG(result);

   // Auxiliar Scan Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.auxiliar_scan_enabled)) < 0) return RLOG(result);

   // Encoder Sign
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_sign[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Steps / mm
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_steps_mm[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Length
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_scan_length[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Resolution
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_scan_resolution[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Resolution Steps
   if ((result = ReadField (f, &gb_ut_cfg_v5.encoder_scan_resolution_steps[0], n_encoder)) < 0)
      return RLOG(result);

   // Auxiliar Encoder Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.auxiliar_encoder_enabled)) < 0)
      return RLOG(result);

   // Auto Sampling Frequency
   if ((result = ReadField (f, &gb_ut_cfg_v5.gb_auto_sampling_frequency)) < 0)
      return RLOG(result);

   // Auto Pulse Width
   if ((result = ReadField (f, &gb_ut_cfg_v5.gb_auto_pulse_width)) < 0)
      return RLOG(result);

   // Auto RF Filter
   if ((result = ReadField (f, &gb_ut_cfg_v5.gb_auto_rf_filter)) < 0)
      return RLOG(result);

   // Global FFT Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.gb_fft_enabled)) < 0)
      return RLOG(result);

   // Global Logarithmic Representation Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.gb_log_enabled)) < 0)
      return RLOG(result);

   // File Scan Data Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.file_scan_data_enabled)) < 0)
      return RLOG(result);

   // File Log Enabled
   if ((result = ReadField (f, &gb_ut_cfg_v5.file_log_enabled)) < 0)
      return RLOG(result);

   for (i=0; i<n_encoder; i++)
   {
      if (gb_ut_cfg_v5.encoder_steps_mm[i] <= 0) gb_ut_cfg_v5.encoder_steps_mm[i] = 1;
      if (gb_ut_cfg_v5.encoder_scan_length[i] <= 0) gb_ut_cfg_v5.encoder_scan_length[i] = 100;
      if (gb_ut_cfg_v5.encoder_scan_resolution[i] <= 0) gb_ut_cfg_v5.encoder_steps_mm[i] = 1;
      if (gb_ut_cfg_v5.encoder_scan_resolution_steps[i] <= 0) gb_ut_cfg_v5.encoder_steps_mm[i] = 1;
   }

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = UTCFG_v5_SIZE + 1;
   memset(str, 0, n_bytes);
   if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (strcmp(str,UTCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = sizeof(data);
   if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
   if (data != UTCFG_v5_fCFG) return ELOG(charEUT_FILE,EUT_FILE);

   return EUT_NONE;
}
/* ----------------------------------------------------------------------
   ST_LoadConfig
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
int UT_LoadFileConfig_v5 (char *file)
{
int result;

   if ((result = UT_LoadConfig_v5(file, 0, true)) < 0) return RLOG(result);
//   if ((result = UT_SetConfig()) < 0) return RLOG(result);
   return EUT_NONE;
}
/* ----------------------------------------------------------------------
   ST_LoadConfig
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
int UT_LoadConfig_v5 (char *file, int64 file_position, bool set_config)
{
int64 new_file_position;
unsigned long n_bytes;
int result, id_version = -1, hw_type = -1;
char data;
char str[255];
int start = UT_Acquiring();

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

   fstream f(file, ios_base::in | ios_base::binary);
   if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

try
{
   UT_Stop();
   if (file_position >= 0)
   {
      if (FS_Seek(f, file_position, FS_SeekBegin) != file_position) return ELOG(charEUT_FILE,EUT_FILE);
   }
   else if (file_position < 0)
   {
      if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEUT_FILE,EUT_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   n_bytes = sizeof(data);
	if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_v5_iCFG) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = UTCFG_v5_SIZE + 1;
	memset(str, 0, n_bytes);
	if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (strcmp(str,UTCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   if ((result = ReadField (f, str, 255)) < 0)
   {
         FS_Flush(f);
         FS_Close(f);
	   if ((result = UT_LoadConfig_v4 ( file,
                                       file_position,
                                       set_config )) < 0)
         return RLOG(result);
   }

// ----- Format File

   if (id_version == -1)
   {
      if (str[15] == '5')
      {
         if ((new_file_position = UT_LoadConfigData_v5(f)) < 0)
            return RLOG((int)new_file_position);

         if (str[UTCFG_v5_VERSION_HW] == UTCFG_v5_VERSION_HW_DSC) // HW --> UltraScope
            hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v5_VERSION_HW] == UTCFG_v5_VERSION_HW_USC) // HW --> DifraScope
            hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
         id_version = 5;

         new_file_position = FS_RDPosition(f);
            FS_Flush(f);
            FS_Close(f);
      }
      else if (str[15] == '4')
      {
         if ((new_file_position = UT_LoadConfigData_v4(f)) < 0)
            return RLOG((int)new_file_position);

         if (str[UTCFG_v5_VERSION_HW] == UTCFG_v5_VERSION_HW_DSC) // HW --> UltraScope
            hw_type = HW_TYPE_DIFRASCOPE;
         else if (str[UTCFG_v5_VERSION_HW] == UTCFG_v5_VERSION_HW_USC) // HW --> DifraScope
            hw_type = HW_TYPE_ULTRASCOPE;
         else return ELOG(charEUT_FILE,EUT_FILE);
         id_version = 4;

         new_file_position = FS_RDPosition(f);
            FS_Flush(f);
            FS_Close(f);
      }
      else
      {
            FS_Flush(f);
            FS_Close(f);
         if ((new_file_position = UT_LoadConfig_v3 (  file,
                                                      &id_version,
                                                      &hw_type,
                                                      (long)file_position)) < 0)
            return RLOG((int)new_file_position);
      }
   }
// ===> PARAMETROS HARDWARE

   switch(id_version)
   {
   case 1:
      if ((result = UT_UpdateConfigData_v5_v1()) < 0) return RLOG(result);
      break;
   case 2:
      if ((result = UT_UpdateConfigData_v5_v2()) < 0) return RLOG(result);
      break;
   case 3:
      if ((result = UT_UpdateConfigData_v5_v3()) < 0) return RLOG(result);
      break;
   case 4:
      if ((result = UT_UpdateConfigData_v5_v4()) < 0) return RLOG(result);
      break;
   case 5: break;
   default: return ELOG(charEUT_FILE,EUT_FILE); break;
   }

// ----- Hardware type

   switch(hw_type)
   {
   case HW_TYPE_DIFRASCOPE:
      if (UT_GetHardwareType() == HW_TYPE_ULTRASCOPE)
      {
         UT_SetHardwareType(HW_TYPE_DIFRASCOPE);
         HW_CreateRegisters();
      }
	   if ((new_file_position = DSC_LoadConfig(file, new_file_position)) < 0)
         return RLOG((int)new_file_position);
      break;
   case HW_TYPE_ULTRASCOPE:
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware,EUT_InvalidHardware);
#else
      UT_SetHardwareType(HW_TYPE_ULTRASCOPE);
	   if ((new_file_position = USC_LoadConfig(file, new_file_position)) < 0)
         return RLOG((int)new_file_position);
#endif      
      break;
   default: return ELOG(charEUT_FILE,EUT_FILE); break;
   }

// CONFIGURACIÓN INICIAL FIJA POR DEFECTO
   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
	   hw_gb.TRIGGER_CTRL->TRIG_SRC(TRG_SCAN_SW); // Disparo por software

   if (set_config)
   {
      if ((result = UT_SetConfig()) < 0) return RLOG(result);
   }
}
__finally
{
      FS_Flush(f);
      FS_Close(f);
   UT_ClearConfigData_v5();
   DSC_ClearConfigData();
   if (start) UT_Start();//-1);
}
   return EUT_NONE;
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
int64 UT_SaveConfig_v5 (char *file, int64 file_position)
{
#if defined(_MSC_VER)
   TFileStream ^f = nullptr;
#else
   TFileStream *f = NULL;
#endif
int64 new_file_position;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);

try
{
	if (file_position == 0)
   {
#if defined(_MSC_VER)
      if ((f = OpenFileStream(file, FS_Create)) == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
      if ((f = OpenFileStream(file, FS_Create)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif
   }
   else
	{
#if defined(_MSC_VER)
      if ((f = OpenFileStream(file, FS_OpenReadWrite)) == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
      if ((f = OpenFileStream(file, FS_OpenReadWrite)) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif
   }

   if ((new_file_position = UT_SaveConfig_v5(f, file_position)) < 0) {RLOG((int)new_file_position);}
}
__finally
{
#if defined(_MSC_VER)
   if (f != nullptr)
#else
   if (f != NULL)
#endif
   {
      FS_Flush(f);
      FS_Close(f);
      delete f;
   }
#if defined(_MSC_VER)
   f = nullptr;
#else
   f = NULL;
#endif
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
#if defined(_MSC_VER)
int64 UT_SaveConfig_v5 (TFileStream ^f, int64 file_position)
#else
int64 UT_SaveConfig_v5 (TFileStream *f, int64 file_position)
#endif
{
int64 new_file_position;
unsigned long n_bytes;
uint8 data;
int i, j, result, data_int;
int n_encoder;
time_t fh;
char str[255], api_version[255];
float dynamic_range;

#if defined(_MSC_VER)
	if (f == nullptr) return ELOG(charEUT_FILE,EUT_FILE);
#else
	if (f == NULL) return ELOG(charEUT_FILE,EUT_FILE);
#endif

try
{
   if (file_position > 0)
   {
      if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
         return ELOG(charEUT_FILE,EUT_FILE);
   }
   else if (file_position < 0)
   {
      if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEUT_FILE,EUT_FILE);
   }

// _____________________________________________________________________________
// ----- Mark File Start

   data = UTCFG_v5_iCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

   n_bytes = UTCFG_v5_SIZE + 1;
	if (FS_Write(f,(char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

   strcpy(str,(char*)UTCFG_v5_VERSION);
   if (gb_hw_type == 0) // HW --> Difrascope
      str[UTCFG_v5_VERSION_HW] = UTCFG_v5_VERSION_HW_DSC;
   if (gb_hw_type == 1) // HW --> Ultrascope
      str[UTCFG_v5_VERSION_HW] = UTCFG_v5_VERSION_HW_USC;

   if ((result = WriteField (f, str, (int)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- DATE, TIME

	fh = time(NULL);
	strftime(str, UTCFG_v5_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

   if ((result = WriteField (f, str, (int)strlen(str)+1)) < 0) return RLOG(result);

// _____________________________________________________________________________
// ----- APIUT library Version

   memset(api_version, 0, _UT_VERSION_SIZE);//UTCFG_SW_VERSION_SIZE);
   UT_InfoLibraryVersion(api_version, _UT_VERSION_SIZE);//UTCFG_SW_VERSION_SIZE);
   strcpy(str,"APIUT v");
   strcat(str, api_version);

	if ((result = WriteField (f, str, (int)strlen(str)+1)) < 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Config Data

// Información del sistema
	if ((result = WriteField (f, gb_hw_type)) < 0) return RLOG(result);

// ===> PARAMETROS SOFTWARE

   // Scan lines
	if ((result = WriteField (f, UT_GetScanLinesTrigger())) < 0) return RLOG(result);

   // Scan lines view
	if ((result = WriteField (f, gb_scan_lines_view)) < 0) return RLOG(result);

   // Trigger source
	if ((result = WriteField (f, gb_trigger_source)) < 0) return RLOG(result);

   // Software scan time
	if ((result = WriteField (f, gb_scan_time)) < 0) return RLOG(result);

// CANALES VIRTUALES

	// Numero de canales virtuales
   data_int = (int)gb_virtual_channel.size();
	if ((result = WriteField (f, data_int)) < 0) return RLOG(result);

   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      // ID
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.id)) < 0)
	   	return RLOG(result);

   	// Rx Channel
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.rx)) < 0)
	   	return RLOG(result);

   	// Tx Channel
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.tx)) < 0)
	   	return RLOG(result);

      // Material
   	if ((result = WriteField (f, gb_virtual_channel[i]->material)) < 0)
	   	return RLOG(result);

      // Material velocity Type
   	if ((result = WriteField (f, gb_virtual_channel[i]->material_velocity_type)) < 0)
	   	return RLOG(result);

      // Material velocity
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.material_velocity)) < 0)
	   	return RLOG(result);

   	// PCS
   	if ((result = WriteField (f, gb_virtual_channel[i]->pcs)) < 0)
	   	return RLOG(result);

   	// Thickness
   	if ((result = WriteField (f, gb_virtual_channel[i]->thickness)) < 0)
	   	return RLOG(result);

//   	// Auto Sampling Frequency
//   	if ((result = WriteField (f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0)
//	   	return RLOG(result);

   	// Pulso-eco ó Transmisión
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.pe_tr)) < 0)
	   	return RLOG(result);

   	// Filtro RF: Enable
   	if ((result = WriteField (f, gb_virtual_channel[i]->fir_enable)) < 0)
	   	return RLOG(result);

   	// Filtro RF: Low Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->fir_low_frequency)) < 0)
	   	return RLOG(result);

   	// Filtro RF: High Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->fir_high_frequency)) < 0)
	   	return RLOG(result);

      // Reject
   	if ((result = WriteField (f, gb_virtual_channel[i]->reject)) < 0)
	   	return RLOG(result);

      // Probe Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->probe_frequency)) < 0)
	   	return RLOG(result);

      // Probe Angle
   	if ((result = WriteField (f, gb_virtual_channel[i]->probe_angle)) < 0)
	   	return RLOG(result);

      // Delay Probe
   	if ((result = WriteField (f, gb_virtual_channel[i]->delay_probe)) < 0)
	   	return RLOG(result);

//   	// Auto Pulse Width
//   	if ((result = WriteField (f, gb_virtual_channel[i]->auto_pulse_width)) < 0)
//	   	return RLOG(result);

   	// Rectified wave
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.rectified)) < 0)
	   	return RLOG(result);

   	// Acquisition Mode
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.acq_mode)) < 0)
	   	return RLOG(result);

   	// Logarithmic Representation Enabled
   	if ((result = WriteField (f, UT_GetLogarithmicRepresentation(i))) < 0)
	   	return RLOG(result);

   	// Logarithmic Representation Dynamic Range
      UT_GetLogDynamicRange(&dynamic_range, i);
   	if ((result = WriteField (f, dynamic_range)) < 0)
	   	return RLOG(result);

   	// FFT Enabled
   	if ((result = WriteField (f, UT_GetEnabled_FFT(i))) < 0)
	   	return RLOG(result);

   	// FFT Enabled type
   	if ((result = WriteField (f, UT_GetFFTSignalType(i))) < 0)
	   	return RLOG(result);

   	// Acquisition Distance (mm)
   	if ((result = WriteField (f, gb_virtual_channel[i]->acq_distance)) < 0)
	   	return RLOG(result);

   	// Acquisition Time (us)
   	if ((result = WriteField (f, gb_virtual_channel[i]->acq_time)) < 0)
	   	return RLOG(result);

   	// SW Filter Enabled
   	if ((result = WriteField (f, gb_virtual_channel[i]->sw_fir_enable)) < 0)
	   	return RLOG(result);

   	// SW Filter Low Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->sw_fir_low_frequency)) < 0)
	   	return RLOG(result);

   	// SW Filter High Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->sw_fir_high_frequency)) < 0)
	   	return RLOG(result);

   	// Gain (dB)
   	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.gain_db)) < 0)
	   	return RLOG(result);

   	// Samples Time
   	if ((result = WriteField (f, gb_virtual_channel[i]->samples_time)) < 0)
	   	return RLOG(result);

   	// Auto Sampling Frequency
   	if ((result = WriteField (f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0)
	   	return RLOG(result);

   	// Auto Pulse Width
   	if ((result = WriteField (f, gb_virtual_channel[i]->auto_pulse_width)) < 0)
	   	return RLOG(result);

   	// Auto RF Filter
   	if ((result = WriteField (f, gb_virtual_channel[i]->auto_rf_filter)) < 0)
	   	return RLOG(result);

   	// SW Gates Number
      data_int = SW_N_GATES;
   	if ((result = WriteField (f, data_int)) < 0)	return RLOG(result);

      for (j=0; j<SW_N_GATES; j++)
      {
         // Enabled
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0)
	      	return RLOG(result);

      	// Type
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].type)) < 0)
	      	return RLOG(result);

      	// Start
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0)
	      	return RLOG(result);

      	// Width
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0)
	      	return RLOG(result);

      	// Threshold
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0)
	      	return RLOG(result);

         // View type
      	if ((result = WriteField (f, gb_virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0)
	      	return RLOG(result);
      }
   }

   // Encoder Number
   n_encoder = (int)gb_encoder_sign.size();
   if (n_encoder != gb_encoder_sign.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != gb_encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

   if ((result = WriteField (f, n_encoder)) < 0) return RLOG(result);

   // Encoder Trigger
   if ((result = WriteField (f, gb_encoder_trigger)) < 0) return RLOG(result);

   // Encoder Auxiliar
   if ((result = WriteField (f, gb_encoder_auxiliar)) < 0) return RLOG(result);

   // Auxiliar Scan Enabled
   if ((result = WriteField (f, gb_auxiliar_scan_enabled)) < 0) return RLOG(result);

   // Encoder Sign
   if ((result = WriteField (f, &gb_encoder_sign[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Steps / mm
   if ((result = WriteField (f, &gb_encoder_steps_mm[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Length
   if ((result = WriteField (f, &gb_encoder_scan_length[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Resolution
   if ((result = WriteField (f, &gb_encoder_scan_resolution[0], n_encoder)) < 0)
      return RLOG(result);

   // Encoder Scan Resolution Steps
   if ((result = WriteField (f, &gb_encoder_scan_resolution_steps[0], n_encoder)) < 0)
      return RLOG(result);

   // Auxiliar Encoder Enabled
   if ((result = WriteField (f, UT_GetAuxiliarEncoderEnabled())) < 0)
      return RLOG(result);

   // Auto Sampling Frequency
   if ((result = WriteField (f, gb_auto_sampling_frequency)) < 0)
      return RLOG(result);

   // Auto Pulse Width
   if ((result = WriteField (f, gb_auto_pulse_width)) < 0)
      return RLOG(result);

   // Auto RF Filter
   if ((result = WriteField (f, gb_auto_rf_filter)) < 0)
      return RLOG(result);

   // Global FFT Enabled
   if ((result = WriteField (f, gb_fft_enabled)) < 0)
      return RLOG(result);

   // Global Logarithmic Representation Enabled
   if ((result = WriteField (f, gb_log_enabled)) < 0)
      return RLOG(result);

   // File Scan Data Enabled
   if ((result = WriteField (f, UT_GetFileScanDataEnabled())) < 0)
      return RLOG(result);

   // File Log Enabled
   if ((result = WriteField (f, UT_GetFileLogEnabled())) < 0)
      return RLOG(result);

// _____________________________________________________________________________
// ----- Mark File End

   n_bytes = UTCFG_v5_SIZE + 1;
	if (FS_Write(f,(char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

	data = UTCFG_v5_fCFG;
   n_bytes = sizeof(data);
	if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);

   FS_Flush(f);

	new_file_position = f->Position;

// ===> PARAMETROS HARDWARE

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); 
#else
      if ((new_file_position = USC_SaveConfig(f, new_file_position)) < 0)
         return (int)RLOG((int)new_file_position);
#endif
   }
   else
   {
   	if ((new_file_position = DSC_SaveConfig(f, new_file_position)) < 0)
         return (int)RLOG((int)new_file_position);
   }
}
__finally
{
#if defined(_MSC_VER)
   if (f != nullptr)
#else
   if (f != NULL)
#endif
   {
      FS_Flush(f);
   }
}
	return new_file_position;
}
/* ----------------------------------------------------------------------
   ST_LoadConfig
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
int UT_SaveFileConfig_v5 (char *file)
{
int64 result;

   if ((result = UT_SaveConfig_v5(file, (int64)0)) < 0) return RLOG((int)result);
   return EUT_NONE;
}





