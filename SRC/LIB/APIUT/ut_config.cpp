// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "ut_config.h"
#include "ut_config_v1.h"
#include "ut_config_v2.h"
#include "ut_config_v3.h"
#include "ut_config_v4.h"
#include "ut_config_v5.h"
#include "ut_config_v6.h"
#include "ut_config_v7.h"
#include "ut_get.h"
#include "ut_info.h"
#include "hwdsc.h"
#include "hwdsc_config.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_command.h"
#include "log.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "fileformat.h"
#include "cfg_hw.h"
#include "vch_error_code.h"
#include "eth_global.h"
#include "c_xml_config.h"
#include "ut_alog.h"
#include "c_buffer_scan_hw_ut.h"
#include "ut_error_code.h"
#include "hwdsc_reg_ch.h"
#include "ut_acq_file.h"

// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

TUT_ConfigData gb_ut_cfg;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ClearConfigData (void)
{
int i;

	for (i=0; i<gb_ut_cfg.virtual_channel.size(); i++)
    {
        if (gb_ut_cfg.virtual_channel[i] != NULL)
        {
            delete gb_ut_cfg.virtual_channel[i];
            gb_ut_cfg.virtual_channel[i] = NULL;
        }
    }
    gb_ut_cfg.virtual_channel.clear();
    gb_ut_cfg.encoder_sign.clear();
    gb_ut_cfg.encoder_scan_length.clear();
    gb_ut_cfg.encoder_steps_mm.clear();
    gb_ut_cfg.encoder_scan_resolution.clear();
    gb_ut_cfg.encoder_scan_resolution_steps.clear();
    gb_ut_cfg.encoder_index_scan_length.clear();
    gb_ut_cfg.encoder_index_steps_rev.clear();
    gb_ut_cfg.encoder_index_scan_resolution.clear();
    gb_ut_cfg.encoder_index_scan_resolution_steps.clear();
    gb_ut_cfg.log_dynamic_range_enabled.clear();
    gb_ut_cfg.log_dynamic_range.clear();
    gb_ut_cfg.fft_enabled.clear();
    gb_ut_cfg.fft_type.clear();

}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v1 (void)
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

   for (i=0; i<gb_load_config_virtual_channel.size(); i++)
   {
      if (gb_load_config_virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_load_config_virtual_channel[i]->material_velocity;
         aux->material_velocity_type = gb_load_config_virtual_channel[i]->material_velocity_type;
         aux->material = gb_load_config_virtual_channel[i]->material;
         aux->reject = gb_load_config_virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;// gb_load_config_virtual_channel[i]->auto_sampling_frequency;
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
//         aux->cfg_.alog_enabled = gb_load_config_virtual_channel[i]->cfg_.alog_enabled;
//         aux->cfg_.alog_fir_low_frequency = gb_load_config_virtual_channel[i]->cfg_.alog_fir_low_frequency;
//         aux->cfg_.alog_fir_high_frequency = gb_load_config_virtual_channel[i]->cfg_.alog_fir_high_frequency;
//         aux->cfg_.alog_fir_enable = gb_load_config_virtual_channel[i]->cfg_.alog_fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;// gb_load_config_virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_load_config_virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_load_config_virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_load_config_virtual_channel[i]->delay_probe;

         // Puertas Software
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
         gb_ut_cfg.virtual_channel.push_back(aux);
      }
   }

   gb_ut_cfg.encoder_trigger = gb_load_encoder_trigger;
   if (gb_load_encoder_trigger == 0) gb_ut_cfg.encoder_auxiliar = 1;
   else gb_ut_cfg.encoder_auxiliar = 0;
   if (n_encoder > 0)
   {
      gb_ut_cfg.encoder_sign = gb_load_encoder_sign;
      gb_ut_cfg.encoder_steps_mm = gb_load_encoder_steps_mm;
      gb_ut_cfg.encoder_scan_length = gb_load_encoder_scan_length;
      gb_ut_cfg.encoder_scan_resolution = gb_load_encoder_scan_resolution;
      gb_ut_cfg.encoder_scan_resolution_steps = gb_load_encoder_scan_resolution_steps;
   }

   gb_ut_cfg.trigger_source = gb_load_trigger_source;
   gb_ut_cfg.scan_time = gb_load_scan_time;
   gb_ut_cfg.scan_lines = gb_load_scan_lines;
   gb_ut_cfg.scan_lines_view = gb_load_scan_lines_view;
   gb_ut_cfg.auxiliar_scan_enabled = 1;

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
int UT_UpdateConfigData_v2 (void)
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

   for (i=0; i<gb_ut_cfg_v2.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v2.virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);
         aux->cfg_.material_velocity = gb_ut_cfg_v2.virtual_channel[i]->material_velocity;
         aux->material_velocity_type = gb_ut_cfg_v2.virtual_channel[i]->material_velocity_type;
         aux->material = gb_ut_cfg_v2.virtual_channel[i]->material;
         aux->reject = gb_ut_cfg_v2.virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;// gb_ut_cfg_v2.virtual_channel[i]->auto_sampling_frequency;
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

         aux->auto_pulse_width = 1;// gb_ut_cfg_v2.virtual_channel[i]->auto_pulse_width;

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

         gb_ut_cfg.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg.encoder_sign.assign (  gb_ut_cfg_v2.encoder_sign.begin(),
                                       gb_ut_cfg_v2.encoder_sign.end());
      gb_ut_cfg.encoder_steps_mm.assign ( gb_ut_cfg_v2.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v2.encoder_steps_mm.end());
      gb_ut_cfg.encoder_scan_length.assign ( gb_ut_cfg_v2.encoder_scan_length.begin(),
                                             gb_ut_cfg_v2.encoder_scan_length.end());
      gb_ut_cfg.encoder_scan_resolution.assign (   gb_ut_cfg_v2.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v2.encoder_scan_resolution.end());
      gb_ut_cfg.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v2.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v2.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg.trigger_source = gb_ut_cfg_v2.trigger_source;
   gb_ut_cfg.encoder_trigger = gb_ut_cfg_v2.encoder_trigger;
   gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v2.encoder_auxiliar;
   gb_ut_cfg.auxiliar_scan_enabled = 1;
   gb_ut_cfg.scan_time = gb_ut_cfg_v2.scan_time;
   gb_ut_cfg.scan_lines = gb_ut_cfg_v2.scan_lines;
   gb_ut_cfg.scan_lines_view = gb_ut_cfg_v2.scan_lines_view;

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
int UT_UpdateConfigData_v3 (void)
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

         gb_ut_cfg.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg.encoder_sign.assign (  gb_ut_cfg_v3.encoder_sign.begin(),
                                       gb_ut_cfg_v3.encoder_sign.end());
      gb_ut_cfg.encoder_steps_mm.assign ( gb_ut_cfg_v3.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v3.encoder_steps_mm.end());
      gb_ut_cfg.encoder_scan_length.assign ( gb_ut_cfg_v3.encoder_scan_length.begin(),
                                             gb_ut_cfg_v3.encoder_scan_length.end());
      gb_ut_cfg.encoder_scan_resolution.assign (   gb_ut_cfg_v3.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v3.encoder_scan_resolution.end());
      gb_ut_cfg.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v3.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v3.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg.trigger_source = gb_ut_cfg_v3.trigger_source;
   gb_ut_cfg.encoder_trigger = gb_ut_cfg_v3.encoder_trigger;
   gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v3.encoder_auxiliar;
   gb_ut_cfg.auxiliar_scan_enabled = 1;
   gb_ut_cfg.scan_time = gb_ut_cfg_v3.scan_time;
   gb_ut_cfg.scan_lines = gb_ut_cfg_v3.scan_lines;
   gb_ut_cfg.scan_lines_view = gb_ut_cfg_v3.scan_lines_view;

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
int UT_UpdateConfigData_v4 (void)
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

         gb_ut_cfg.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg.encoder_sign.assign (  gb_ut_cfg_v4.encoder_sign.begin(),
                                       gb_ut_cfg_v4.encoder_sign.end());
      gb_ut_cfg.encoder_steps_mm.assign ( gb_ut_cfg_v4.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v4.encoder_steps_mm.end());
      gb_ut_cfg.encoder_scan_length.assign ( gb_ut_cfg_v4.encoder_scan_length.begin(),
                                             gb_ut_cfg_v4.encoder_scan_length.end());
      gb_ut_cfg.encoder_scan_resolution.assign (   gb_ut_cfg_v4.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v4.encoder_scan_resolution.end());
      gb_ut_cfg.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v4.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v4.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg.trigger_source = gb_ut_cfg_v4.trigger_source;
   gb_ut_cfg.encoder_trigger = gb_ut_cfg_v4.encoder_trigger;
   gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v4.encoder_auxiliar;
   gb_ut_cfg.auxiliar_scan_enabled = 1;
   gb_ut_cfg.scan_time = gb_ut_cfg_v4.scan_time;
   gb_ut_cfg.scan_lines = gb_ut_cfg_v4.scan_lines;
   gb_ut_cfg.scan_lines_view = gb_ut_cfg_v4.scan_lines_view;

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
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v5 (void)
{
   vector<CVirtualChannel *> virtual_channel;
   float data_float;

int i, j, n_encoder;
CVirtualChannel *aux = NULL;

   if (gb_ut_cfg_v5.virtual_channel.size() == 0) return 0;
   n_encoder = (int)gb_ut_cfg_v5.encoder_sign.size();
   if (n_encoder != (int)gb_ut_cfg_v5.encoder_scan_length.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v5.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v5.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);
   if (n_encoder != (int)gb_ut_cfg_v5.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER,EUT_ENCODER);

   for (i=0; i<gb_ut_cfg_v5.virtual_channel.size(); i++)
   {
      if (gb_ut_cfg_v5.virtual_channel[i] != NULL)
      {
         aux = new CVirtualChannel(i);

         aux->cfg_.material_velocity = gb_ut_cfg_v5.virtual_channel[i]->cfg_.material_velocity;
         aux->cfg_.acq_mode = gb_ut_cfg_v5.virtual_channel[i]->cfg_.acq_mode;
         aux->cfg_.gain_db = gb_ut_cfg_v5.virtual_channel[i]->cfg_.gain_db;
         aux->cfg_.sampling_frequency = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sampling_frequency;

         aux->material_velocity_type = gb_ut_cfg_v5.virtual_channel[i]->material_velocity_type;
         aux->material = gb_ut_cfg_v5.virtual_channel[i]->material;
         aux->reject = gb_ut_cfg_v5.virtual_channel[i]->reject;
         aux->auto_sampling_frequency = 1;//gb_ut_cfg_v5.virtual_channel[i]->auto_sampling_frequency;
         aux->cfg_.acq_mode = gb_ut_cfg_v5.virtual_channel[i]->cfg_.acq_mode;
         aux->cfg_.tx = gb_ut_cfg_v5.virtual_channel[i]->cfg_.tx;
         aux->cfg_.rx = gb_ut_cfg_v5.virtual_channel[i]->cfg_.rx;
         if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
         else aux->pcs = gb_ut_cfg_v5.virtual_channel[i]->pcs;
         aux->thickness = gb_ut_cfg_v5.virtual_channel[i]->thickness;
         aux->fir_low_frequency = gb_ut_cfg_v5.virtual_channel[i]->fir_low_frequency;
         aux->fir_high_frequency = gb_ut_cfg_v5.virtual_channel[i]->fir_high_frequency;
         aux->fir_enable = gb_ut_cfg_v5.virtual_channel[i]->fir_enable;
         aux->fir_update = 1;
         aux->flg_update_hw = true;

         aux->auto_pulse_width = 1;//gb_ut_cfg_v5.virtual_channel[i]->auto_pulse_width;

         aux->probe_frequency = gb_ut_cfg_v5.virtual_channel[i]->probe_frequency;
         data_float = UT_RangeMinTransducerFrequency();
         if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
         data_float = UT_RangeMaxTransducerFrequency();
         if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;

         aux->probe_angle = gb_ut_cfg_v5.virtual_channel[i]->probe_angle;
         aux->delay_probe = gb_ut_cfg_v5.virtual_channel[i]->delay_probe;

         aux->auto_rf_filter = gb_ut_cfg_v5.virtual_channel[i]->auto_rf_filter;

         aux->sw_fir_low_frequency = gb_ut_cfg_v5.virtual_channel[i]->sw_fir_low_frequency;
         aux->sw_fir_high_frequency = gb_ut_cfg_v5.virtual_channel[i]->sw_fir_high_frequency;
         aux->sw_fir_enable = gb_ut_cfg_v5.virtual_channel[i]->sw_fir_enable;
         aux->sw_fir_update = 1;

         aux->cfg_.rectified = gb_ut_cfg_v5.virtual_channel[i]->cfg_.rectified;
         aux->sw_gain = gb_ut_cfg_v5.virtual_channel[i]->sw_gain;

         aux->acq_distance = gb_ut_cfg_v5.virtual_channel[i]->acq_distance;
         aux->acq_time = gb_ut_cfg_v5.virtual_channel[i]->acq_time;

         aux->samples_time.assign ( gb_ut_cfg_v5.virtual_channel[i]->samples_time.begin(),
                                    gb_ut_cfg_v5.virtual_channel[i]->samples_time.end());
         aux->samples_distance.assign (   gb_ut_cfg_v5.virtual_channel[i]->samples_distance.begin(),
                                          gb_ut_cfg_v5.virtual_channel[i]->samples_distance.end());

         // Parámetros Software
         for (j=0; j<SW_N_GATES; j++)
         {
            aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].start_distance;
            aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].width_distance;
            aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
            aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
            aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].threshold;
            aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].enable;
            aux->cfg_.sw_gate[j].type = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].type;
            aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v5.virtual_channel[i]->cfg_.sw_gate[j].view_type;
         }

         gb_ut_cfg.virtual_channel.push_back(aux);
      }
   }

   if (n_encoder > 0)
   {
      gb_ut_cfg.encoder_sign.assign (  gb_ut_cfg_v5.encoder_sign.begin(),
                                       gb_ut_cfg_v5.encoder_sign.end());
      gb_ut_cfg.encoder_steps_mm.assign ( gb_ut_cfg_v5.encoder_steps_mm.begin(),
                                          gb_ut_cfg_v5.encoder_steps_mm.end());
      gb_ut_cfg.encoder_scan_length.assign ( gb_ut_cfg_v5.encoder_scan_length.begin(),
                                             gb_ut_cfg_v5.encoder_scan_length.end());
      gb_ut_cfg.encoder_scan_resolution.assign (   gb_ut_cfg_v5.encoder_scan_resolution.begin(),
                                                   gb_ut_cfg_v5.encoder_scan_resolution.end());
      gb_ut_cfg.encoder_scan_resolution_steps.assign (   gb_ut_cfg_v5.encoder_scan_resolution_steps.begin(),
                                                         gb_ut_cfg_v5.encoder_scan_resolution_steps.end());
   }

   gb_ut_cfg.trigger_source = gb_ut_cfg_v5.trigger_source;
   gb_ut_cfg.encoder_trigger = gb_ut_cfg_v5.encoder_trigger;
   gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v5.encoder_auxiliar;
   gb_ut_cfg.auxiliar_scan_enabled = gb_ut_cfg_v5.auxiliar_encoder_enabled;;
   gb_ut_cfg.scan_time = gb_ut_cfg_v5.scan_time;
   gb_ut_cfg.scan_lines = gb_ut_cfg_v5.scan_lines;
   gb_ut_cfg.scan_lines_view = gb_ut_cfg_v5.scan_lines_view;

// .............................................................................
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

// .............................................................................
   gb_ut_cfg.log_dynamic_range_enabled.assign (gb_ut_cfg_v5.log_dynamic_range_enabled.begin(), gb_ut_cfg_v5.log_dynamic_range_enabled.end());
   gb_ut_cfg.log_dynamic_range.assign (gb_ut_cfg_v5.log_dynamic_range.begin(), gb_ut_cfg_v5.log_dynamic_range.end());
   gb_ut_cfg.fft_enabled.assign (gb_ut_cfg_v5.fft_enabled.begin(), gb_ut_cfg_v5.fft_enabled.end());
   gb_ut_cfg.fft_type.assign (gb_ut_cfg_v5.fft_type.begin(), gb_ut_cfg_v5.fft_type.end());

   gb_ut_cfg.gb_auto_sampling_frequency = gb_ut_cfg_v5.gb_auto_sampling_frequency;
   gb_ut_cfg.gb_auto_pulse_width = gb_ut_cfg_v5.gb_auto_pulse_width;
   gb_ut_cfg.gb_auto_rf_filter = gb_ut_cfg_v5.gb_auto_rf_filter;
   gb_ut_cfg.gb_fft_enabled = gb_ut_cfg_v5.gb_auto_rf_filter;
   gb_ut_cfg.gb_log_enabled = gb_ut_cfg_v5.gb_log_enabled;
   gb_ut_cfg.file_scan_data_enabled = gb_ut_cfg_v5.file_scan_data_enabled;
   gb_ut_cfg.file_log_enabled = gb_ut_cfg_v5.file_log_enabled;

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v6(void)
{
    vector<CVirtualChannel*> virtual_channel;
    float data_float;
    int i, j, n_encoder;
    CVirtualChannel* aux = NULL;

    if (gb_ut_cfg_v6.virtual_channel.size() == 0) return 0;
    n_encoder = (int)gb_ut_cfg_v6.encoder_sign.size();
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_index_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_index_steps_rev.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != (int)gb_ut_cfg_v6.encoder_index_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);

    for (i = 0; i < gb_ut_cfg_v6.virtual_channel.size(); i++)
    {
        if (gb_ut_cfg_v6.virtual_channel[i] != NULL)
        {
            aux = new CVirtualChannel(i);
            aux->cfg_.material_velocity = gb_ut_cfg_v6.virtual_channel[i]->cfg_.material_velocity;
            aux->cfg_.acq_mode = gb_ut_cfg_v6.virtual_channel[i]->cfg_.acq_mode;
            aux->cfg_.gain_db = gb_ut_cfg_v6.virtual_channel[i]->cfg_.gain_db;
            aux->cfg_.sampling_frequency = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sampling_frequency;
            aux->material_velocity_type = gb_ut_cfg_v6.virtual_channel[i]->material_velocity_type;
            aux->material = gb_ut_cfg_v6.virtual_channel[i]->material;
            aux->reject = gb_ut_cfg_v6.virtual_channel[i]->reject;
            aux->auto_sampling_frequency = 1;
            aux->cfg_.acq_mode = gb_ut_cfg_v6.virtual_channel[i]->cfg_.acq_mode;
            aux->cfg_.tx = gb_ut_cfg_v6.virtual_channel[i]->cfg_.tx;
            aux->cfg_.rx = gb_ut_cfg_v6.virtual_channel[i]->cfg_.rx;
            if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
            else aux->pcs = gb_ut_cfg_v6.virtual_channel[i]->pcs;
            aux->thickness = gb_ut_cfg_v6.virtual_channel[i]->thickness;
            aux->fir_low_frequency = gb_ut_cfg_v6.virtual_channel[i]->fir_low_frequency;
            aux->fir_high_frequency = gb_ut_cfg_v6.virtual_channel[i]->fir_high_frequency;
            aux->fir_enable = gb_ut_cfg_v6.virtual_channel[i]->fir_enable;
            aux->fir_update = 1;
            aux->flg_update_hw = true;
            aux->auto_pulse_width = 1;
            aux->probe_frequency = gb_ut_cfg_v6.virtual_channel[i]->probe_frequency;
            data_float = UT_RangeMinTransducerFrequency();
            if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
            data_float = UT_RangeMaxTransducerFrequency();
            if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;
            aux->probe_angle = gb_ut_cfg_v6.virtual_channel[i]->probe_angle;
            aux->delay_probe = gb_ut_cfg_v6.virtual_channel[i]->delay_probe;
            aux->auto_rf_filter = gb_ut_cfg_v6.virtual_channel[i]->auto_rf_filter;
            aux->sw_fir_low_frequency = gb_ut_cfg_v6.virtual_channel[i]->sw_fir_low_frequency;
            aux->sw_fir_high_frequency = gb_ut_cfg_v6.virtual_channel[i]->sw_fir_high_frequency;
            aux->sw_fir_enable = gb_ut_cfg_v6.virtual_channel[i]->sw_fir_enable;
            aux->sw_fir_update = 1;
            aux->cfg_.rectified = gb_ut_cfg_v6.virtual_channel[i]->cfg_.rectified;
            aux->sw_gain = gb_ut_cfg_v6.virtual_channel[i]->sw_gain;
            aux->acq_distance = gb_ut_cfg_v6.virtual_channel[i]->acq_distance;
            aux->acq_time = gb_ut_cfg_v6.virtual_channel[i]->acq_time;
            aux->samples_time.assign(gb_ut_cfg_v6.virtual_channel[i]->samples_time.begin(), gb_ut_cfg_v6.virtual_channel[i]->samples_time.end());
            aux->samples_distance.assign(gb_ut_cfg_v6.virtual_channel[i]->samples_distance.begin(), gb_ut_cfg_v6.virtual_channel[i]->samples_distance.end());

            // Parámetros Software
            for (j = 0; j < SW_N_GATES; j++)
            {
                aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].start_distance;
                aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].width_distance;
                aux->cfg_.sw_gate[j].start_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].start_distance);
                aux->cfg_.sw_gate[j].start_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].start_distance);
                aux->cfg_.sw_gate[j].width_time = aux->DistanceToTime(aux->cfg_.sw_gate[j].width_distance);
                aux->cfg_.sw_gate[j].width_sample = aux->DistanceToSamples_AScan(aux->cfg_.sw_gate[j].width_distance);
                aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].threshold;
                aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].enable;
                aux->cfg_.sw_gate[j].type = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].type;
                aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v6.virtual_channel[i]->cfg_.sw_gate[j].view_type;
            }
            gb_ut_cfg.virtual_channel.push_back(aux);
        }
    }

    if (n_encoder > 0)
    {
        gb_ut_cfg.encoder_sign.assign(gb_ut_cfg_v6.encoder_sign.begin(), gb_ut_cfg_v6.encoder_sign.end());
        gb_ut_cfg.encoder_steps_mm.assign(gb_ut_cfg_v6.encoder_steps_mm.begin(), gb_ut_cfg_v6.encoder_steps_mm.end());
        gb_ut_cfg.encoder_scan_length.assign(gb_ut_cfg_v6.encoder_scan_length.begin(), gb_ut_cfg_v6.encoder_scan_length.end());
        gb_ut_cfg.encoder_scan_resolution.assign(gb_ut_cfg_v6.encoder_scan_resolution.begin(), gb_ut_cfg_v6.encoder_scan_resolution.end());
        gb_ut_cfg.encoder_scan_resolution_steps.assign(gb_ut_cfg_v6.encoder_scan_resolution_steps.begin(), gb_ut_cfg_v6.encoder_scan_resolution_steps.end());
        gb_ut_cfg.encoder_index_scan_length.assign(gb_ut_cfg_v6.encoder_index_scan_length.begin(), gb_ut_cfg_v6.encoder_index_scan_length.end());
        gb_ut_cfg.encoder_index_steps_rev.assign(gb_ut_cfg_v6.encoder_index_steps_rev.begin(), gb_ut_cfg_v6.encoder_index_steps_rev.end());
        gb_ut_cfg.encoder_index_scan_resolution.assign(gb_ut_cfg_v6.encoder_index_scan_resolution.begin(), gb_ut_cfg_v6.encoder_index_scan_resolution.end());
        gb_ut_cfg.encoder_index_scan_resolution_steps.assign(gb_ut_cfg_v6.encoder_index_scan_resolution_steps.begin(), gb_ut_cfg_v6.encoder_index_scan_resolution_steps.end());
    }

    gb_ut_cfg.trigger_source = gb_ut_cfg_v6.trigger_source;
    gb_ut_cfg.encoder_trigger = gb_ut_cfg_v6.encoder_trigger;
    gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v6.encoder_auxiliar;
    gb_ut_cfg.auxiliar_scan_enabled = gb_ut_cfg_v6.auxiliar_encoder_enabled;;
    gb_ut_cfg.scan_time = gb_ut_cfg_v6.scan_time;
    gb_ut_cfg.scan_lines = gb_ut_cfg_v6.scan_lines;
    gb_ut_cfg.scan_lines_view = gb_ut_cfg_v6.scan_lines_view;

    // .............................................................................
    for (i = 0; i < gb_ut_cfg_v6.virtual_channel.size(); i++)
    {
        if (gb_ut_cfg_v6.virtual_channel[i] != NULL) delete gb_ut_cfg_v6.virtual_channel[i];
    }
    gb_ut_cfg_v6.virtual_channel.clear();
    gb_ut_cfg_v6.encoder_sign.clear();
    gb_ut_cfg_v6.encoder_scan_length.clear();
    gb_ut_cfg_v6.encoder_steps_mm.clear();
    gb_ut_cfg_v6.encoder_scan_resolution.clear();
    gb_ut_cfg_v6.encoder_scan_resolution_steps.clear();

    gb_ut_cfg.log_dynamic_range_enabled.assign(gb_ut_cfg_v6.log_dynamic_range_enabled.begin(), gb_ut_cfg_v6.log_dynamic_range_enabled.end());
    gb_ut_cfg.log_dynamic_range.assign(gb_ut_cfg_v6.log_dynamic_range.begin(), gb_ut_cfg_v6.log_dynamic_range.end());
    gb_ut_cfg.fft_enabled.assign(gb_ut_cfg_v6.fft_enabled.begin(), gb_ut_cfg_v6.fft_enabled.end());
    gb_ut_cfg.fft_type.assign(gb_ut_cfg_v6.fft_type.begin(), gb_ut_cfg_v6.fft_type.end());

    gb_ut_cfg.gb_auto_sampling_frequency = gb_ut_cfg_v6.gb_auto_sampling_frequency;
    gb_ut_cfg.gb_auto_pulse_width = gb_ut_cfg_v6.gb_auto_pulse_width;
    gb_ut_cfg.gb_auto_rf_filter = gb_ut_cfg_v6.gb_auto_rf_filter;
    gb_ut_cfg.gb_fft_enabled = gb_ut_cfg_v6.gb_auto_rf_filter;
    gb_ut_cfg.gb_log_enabled = gb_ut_cfg_v6.gb_log_enabled;
    gb_ut_cfg.file_scan_data_enabled = gb_ut_cfg_v6.file_scan_data_enabled;
    gb_ut_cfg.file_log_enabled = gb_ut_cfg_v6.file_log_enabled;

    gb_ut_cfg.encoder_index_auxiliar = gb_ut_cfg_v6.encoder_index_auxiliar;
    gb_ut_cfg.encoder_auxiliar_type = gb_ut_cfg_v6.encoder_auxiliar_type;
    gb_ut_cfg.auxiliar_encoder_enabled = gb_ut_cfg_v6.auxiliar_encoder_enabled;

    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_UpdateConfigData_v7(void)
{
    vector<CVirtualChannel*> virtual_channel;
    float data_float;
    int i, j, n_vch, n_encoder;
    CVirtualChannel* aux = NULL;

    if ((n_vch = gb_ut_cfg_v7.virtual_channel.size()) == 0) return 0;

    gb_ut_cfg.scan_lines = gb_ut_cfg_v7.scan_lines;
    gb_ut_cfg.scan_lines_view = gb_ut_cfg_v7.scan_lines_view;
    gb_ut_cfg.trigger_source = gb_ut_cfg_v7.trigger_source;
    gb_ut_cfg.scan_time = gb_ut_cfg_v7.scan_time;

    for (i = 0; i < n_vch; i++)
    {
        if (gb_ut_cfg_v7.virtual_channel[i] != NULL)
        {
            aux = new CVirtualChannel(i);

            aux->cfg_.id = gb_ut_cfg_v7.virtual_channel[i]->cfg_.id;
            aux->cfg_.rx = gb_ut_cfg_v7.virtual_channel[i]->cfg_.rx;
            aux->cfg_.tx = gb_ut_cfg_v7.virtual_channel[i]->cfg_.tx;
            aux->material = gb_ut_cfg_v7.virtual_channel[i]->material;
            aux->material_velocity_type = gb_ut_cfg_v7.virtual_channel[i]->material_velocity_type;
            aux->cfg_.material_velocity = gb_ut_cfg_v7.virtual_channel[i]->cfg_.material_velocity;
            if (cfg_hw != NULL && !cfg_hw->GetSW_TOFDSoftware()) aux->pcs = 0;
            else aux->pcs = gb_ut_cfg_v7.virtual_channel[i]->pcs;
            aux->thickness = gb_ut_cfg_v7.virtual_channel[i]->thickness;
            aux->auto_sampling_frequency = gb_ut_cfg_v7.virtual_channel[i]->auto_sampling_frequency;
            aux->cfg_.pe_tr = gb_ut_cfg_v7.virtual_channel[i]->cfg_.pe_tr;
            aux->fir_enable = gb_ut_cfg_v7.virtual_channel[i]->fir_enable;
            aux->fir_low_frequency = gb_ut_cfg_v7.virtual_channel[i]->fir_low_frequency;
            aux->fir_high_frequency = gb_ut_cfg_v7.virtual_channel[i]->fir_high_frequency;
            aux->fir_update = 1;
            aux->reject = gb_ut_cfg_v7.virtual_channel[i]->reject;
            aux->probe_frequency = gb_ut_cfg_v7.virtual_channel[i]->probe_frequency;
            data_float = UT_RangeMinTransducerFrequency();
            if (aux->probe_frequency < data_float) aux->probe_frequency = data_float;
            data_float = UT_RangeMaxTransducerFrequency();
            if (aux->probe_frequency > data_float) aux->probe_frequency = data_float;
            aux->probe_angle = gb_ut_cfg_v7.virtual_channel[i]->probe_angle;
            aux->delay_probe = gb_ut_cfg_v7.virtual_channel[i]->delay_probe;
            aux->auto_pulse_width = gb_ut_cfg_v7.virtual_channel[i]->auto_pulse_width;
            aux->cfg_.rectified = gb_ut_cfg_v7.virtual_channel[i]->cfg_.rectified;
            aux->cfg_.acq_mode = gb_ut_cfg_v7.virtual_channel[i]->cfg_.acq_mode;
            aux->acq_distance = gb_ut_cfg_v7.virtual_channel[i]->acq_distance;
            aux->acq_time = gb_ut_cfg_v7.virtual_channel[i]->acq_time;
            aux->sw_fir_enable = gb_ut_cfg_v7.virtual_channel[i]->sw_fir_enable;
            aux->sw_fir_low_frequency = gb_ut_cfg_v7.virtual_channel[i]->sw_fir_low_frequency;
            aux->sw_fir_high_frequency = gb_ut_cfg_v7.virtual_channel[i]->sw_fir_high_frequency;
            aux->sw_fir_update = 1;
            aux->cfg_.gain_db = gb_ut_cfg_v7.virtual_channel[i]->cfg_.gain_db;
            aux->samples_time.assign(gb_ut_cfg_v7.virtual_channel[i]->samples_time.begin(), gb_ut_cfg_v7.virtual_channel[i]->samples_time.end());
            //aux->samples_distance.assign(gb_ut_cfg_v7.virtual_channel[i]->samples_distance.begin(), gb_ut_cfg_v7.virtual_channel[i]->samples_distance.end());
            aux->auto_sampling_frequency = gb_ut_cfg_v7.virtual_channel[i]->auto_sampling_frequency;
            aux->auto_pulse_width = gb_ut_cfg_v7.virtual_channel[i]->auto_pulse_width;
            aux->auto_rf_filter = gb_ut_cfg_v7.virtual_channel[i]->auto_rf_filter;
            aux->cfg_.tgc_enabled = gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_enabled;
            aux->cfg_.tgc_type = gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_type;
            if (gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_sw != NULL)
            {
                if (aux->cfg_.tgc_sw == NULL) aux->cfg_.tgc_sw = new CTGC_SW(UT_RangeMinGain(), UT_RangeMaxGain(), aux->cfg_.id);
                aux->cfg_.tgc_sw->CopyConfig(gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_sw);
            }
            if (gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_hw != NULL)
            {
                if (aux->cfg_.tgc_hw == NULL) 
                    aux->cfg_.tgc_hw = new CTGC_HW(UT_RangeMinGain(),
                        UT_RangeMaxGain(),
                        (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
                        (float)(DSC_MAX_TGC_TIME_STEP / 1000.),
                        (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
                        (int)DSC_TGCPoints_Size,
                        aux->cfg_.id);
                aux->cfg_.tgc_hw->CopyConfig(gb_ut_cfg_v7.virtual_channel[i]->cfg_.tgc_hw);
            }
            aux->LoadTGCOffsetGain(aux->cfg_.gain_db);
            aux->flg_update_hw = true;

            // Parámetros Software
            for (j = 0; j < SW_N_GATES; j++)
            {
                aux->cfg_.sw_gate[j].enable = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].enable;
                aux->cfg_.sw_gate[j].type = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].type;
                aux->cfg_.sw_gate[j].start_distance = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].start_distance;
                aux->cfg_.sw_gate[j].width_distance = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].width_distance;
                aux->cfg_.sw_gate[j].threshold = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].threshold;
                aux->cfg_.sw_gate[j].view_type = gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].view_type;
            }
            gb_ut_cfg.virtual_channel.push_back(aux);
        }
    }
    gb_ut_cfg.log_dynamic_range_enabled.assign(gb_ut_cfg_v7.log_dynamic_range_enabled.begin(), gb_ut_cfg_v7.log_dynamic_range_enabled.end());
    gb_ut_cfg.log_dynamic_range.assign(gb_ut_cfg_v7.log_dynamic_range.begin(), gb_ut_cfg_v7.log_dynamic_range.end());
    gb_ut_cfg.fft_enabled.assign(gb_ut_cfg_v7.fft_enabled.begin(), gb_ut_cfg_v7.fft_enabled.end());
    gb_ut_cfg.fft_type.assign(gb_ut_cfg_v7.fft_type.begin(), gb_ut_cfg_v7.fft_type.end());

    gb_ut_cfg.encoder_trigger = gb_ut_cfg_v7.encoder_trigger;
    gb_ut_cfg.encoder_auxiliar = gb_ut_cfg_v7.encoder_auxiliar;
    gb_ut_cfg.auxiliar_scan_enabled = gb_ut_cfg_v7.auxiliar_scan_enabled;

    //n_encoder = (int)gb_ut_cfg_v7.encoder_sign.size();
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_steps_mm.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_index_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_index_steps_rev.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder != (int)gb_ut_cfg_v7.encoder_index_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    //if (n_encoder > 0)
    //{
    gb_ut_cfg.encoder_sign.assign(gb_ut_cfg_v7.encoder_sign.begin(), gb_ut_cfg_v7.encoder_sign.end());
    gb_ut_cfg.encoder_steps_mm.assign(gb_ut_cfg_v7.encoder_steps_mm.begin(), gb_ut_cfg_v7.encoder_steps_mm.end());
    gb_ut_cfg.encoder_scan_length.assign(gb_ut_cfg_v7.encoder_scan_length.begin(), gb_ut_cfg_v7.encoder_scan_length.end());
    gb_ut_cfg.encoder_scan_resolution.assign(gb_ut_cfg_v7.encoder_scan_resolution.begin(), gb_ut_cfg_v7.encoder_scan_resolution.end());
    gb_ut_cfg.encoder_scan_resolution_steps.assign(gb_ut_cfg_v7.encoder_scan_resolution_steps.begin(), gb_ut_cfg_v7.encoder_scan_resolution_steps.end());

    gb_ut_cfg.auxiliar_encoder_enabled = gb_ut_cfg_v7.auxiliar_encoder_enabled;
    gb_ut_cfg.encoder_auxiliar_type = gb_ut_cfg_v7.encoder_auxiliar_type;

    gb_ut_cfg.encoder_index_steps_rev.assign(gb_ut_cfg_v7.encoder_index_steps_rev.begin(), gb_ut_cfg_v7.encoder_index_steps_rev.end());
    gb_ut_cfg.encoder_index_scan_length.assign(gb_ut_cfg_v7.encoder_index_scan_length.begin(), gb_ut_cfg_v7.encoder_index_scan_length.end());
    gb_ut_cfg.encoder_index_scan_resolution.assign(gb_ut_cfg_v7.encoder_index_scan_resolution.begin(), gb_ut_cfg_v7.encoder_index_scan_resolution.end());
    gb_ut_cfg.encoder_index_scan_resolution_steps.assign(gb_ut_cfg_v7.encoder_index_scan_resolution_steps.begin(), gb_ut_cfg_v7.encoder_index_scan_resolution_steps.end());

    gb_ut_cfg.encoder_index_auxiliar = gb_ut_cfg_v7.encoder_index_auxiliar;

    //}
    gb_ut_cfg.gb_auto_sampling_frequency = gb_ut_cfg_v7.gb_auto_sampling_frequency;
    gb_ut_cfg.gb_auto_pulse_width = gb_ut_cfg_v7.gb_auto_pulse_width;
    gb_ut_cfg.gb_auto_rf_filter = gb_ut_cfg_v7.gb_auto_rf_filter;
    gb_ut_cfg.gb_fft_enabled = gb_ut_cfg_v7.gb_fft_enabled;
    gb_ut_cfg.gb_log_enabled = gb_ut_cfg_v7.gb_log_enabled;
    gb_ut_cfg.file_scan_data_enabled = gb_ut_cfg_v7.file_scan_data_enabled;
    gb_ut_cfg.file_log_enabled = gb_ut_cfg_v7.file_log_enabled;

    // .............................................................................
    for (i = 0; i < gb_ut_cfg_v7.virtual_channel.size(); i++)
    {
        if (gb_ut_cfg_v7.virtual_channel[i] != NULL) delete gb_ut_cfg_v7.virtual_channel[i];
    }
    //gb_ut_cfg_v7.virtual_channel.clear();
    //gb_ut_cfg_v7.encoder_sign.clear();
    //gb_ut_cfg_v7.encoder_scan_length.clear();
    //gb_ut_cfg_v7.encoder_steps_mm.clear();
    //gb_ut_cfg_v7.encoder_scan_resolution.clear();
    //gb_ut_cfg_v7.encoder_scan_resolution_steps.clear();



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
int64 UT_LoadConfigData (fstream &f)
{
uint8 data;
unsigned long n_bytes;
int data_int;
char str[255];
int result;
int i, j, n_encoder;
int hw_type;
int n_step_process = 5;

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
   if ((result = ReadField (f, &gb_ut_cfg.scan_lines)) < 0) return RLOG(result);
   if (gb_ut_cfg.scan_lines <= 0) gb_ut_cfg.scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

   // Scan lines view
   if ((result = ReadField (f, &gb_ut_cfg.scan_lines_view)) < 0) return RLOG(result);

   // Trigger source
   if ((result = ReadField (f, &gb_ut_cfg.trigger_source)) < 0) return RLOG(result);
	gb_ut_cfg.trigger_source = 0;

   // Software scan time
   if ((result = ReadField (f, &gb_ut_cfg.scan_time)) < 0) return RLOG(result);

   // Scan Carriage Return
   if ((result = ReadField(f, &gb_ut_cfg.carriage_return)) < 0) return RLOG(result);

   // Scan Start left
   if ((result = ReadField(f, &gb_ut_cfg.start_left)) < 0) return RLOG(result);

   // Scan Start Up
   if ((result = ReadField(f, &gb_ut_cfg.start_up)) < 0) return RLOG(result);

// CANALES VIRTUALES

	// Numero de canales virtuales
   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);

   gb_ut_cfg.virtual_channel.resize(data_int);
   gb_ut_cfg.virtual_channel.assign(data_int, NULL);

   gb_ut_cfg.log_dynamic_range_enabled.resize(data_int);
   gb_ut_cfg.log_dynamic_range.resize(data_int);
   gb_ut_cfg.fft_enabled.resize(data_int);
   gb_ut_cfg.fft_type.resize(data_int);

    for (i=0; i<gb_ut_cfg.virtual_channel.size(); i++)
    {
        gb_ut_cfg.virtual_channel[i] = new CVirtualChannel(i);

   	    // ID
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.id)) < 0) return RLOG(result);

   	    // Rx Channel
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.rx)) < 0) return RLOG(result);

   	    // Tx Channel
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.tx)) < 0) return RLOG(result);

        // Material
        if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);
        gb_ut_cfg.virtual_channel[i]->material = AnsiString(str);

        // Material Velocity Type
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->material_velocity_type)) < 0) return RLOG(result);

        // Material Velocity
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.material_velocity)) < 0) return RLOG(result);
        if (gb_ut_cfg.virtual_channel[i]->cfg_.material_velocity <= 0) gb_ut_cfg.virtual_channel[i]->cfg_.material_velocity = (float)5.9;

        // PCS
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->pcs)) < 0) return RLOG(result);

   	    // Thickness
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->thickness)) < 0) return RLOG(result);

   	    // Auto Sampling Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);
        gb_ut_cfg.virtual_channel[i]->auto_sampling_frequency = 0;

   	    // Pulso-eco ó Transmisión
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.pe_tr)) < 0) return RLOG(result);

   	    // Filtro RF: Enable
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->fir_enable)) < 0) return RLOG(result);

        // Filtro RF: Low Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->fir_low_frequency)) < 0) return RLOG(result);

   	    // Filtro RF: High Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->fir_high_frequency)) < 0) return RLOG(result);

   	    // Reject
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->reject)) < 0) return RLOG(result);

        // Probe Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->probe_frequency)) < 0) return RLOG(result);

        // Probe Angle
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->probe_angle)) < 0) return RLOG(result);

        // Delay Probe
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->delay_probe)) < 0) return RLOG(result);

   	    // Auto Pulse Width
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

   	    // Rectified wave
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.rectified)) < 0) return RLOG(result);

   	    // Acquisition Mode
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.acq_mode)) < 0) return RLOG(result);

   	    // Logarithmic Representation Enabled
   	    if ((result = ReadField (f, &gb_ut_cfg.log_dynamic_range_enabled[i])) < 0) return RLOG(result);

   	    // Logarithmic Representation Dynamic Range
   	    if ((result = ReadField (f, &gb_ut_cfg.log_dynamic_range[i])) < 0) return RLOG(result);

   	    // FFT Enabled
   	    if ((result = ReadField (f, &gb_ut_cfg.fft_enabled[i])) < 0) return RLOG(result);

   	    // FFT Type
   	    if ((result = ReadField (f, &gb_ut_cfg.fft_type[i])) < 0) return RLOG(result);

   	    // Acquisition Distance (mm)
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->acq_distance)) < 0) return RLOG(result);

   	    // Acquisition Time (us)
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->acq_time)) < 0) return RLOG(result);

   	    // SW Filter Enabled
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->sw_fir_enable)) < 0) return RLOG(result);

   	    // SW Filter Low Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->sw_fir_low_frequency)) < 0) return RLOG(result);

   	    // SW Filter High Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->sw_fir_high_frequency)) < 0) return RLOG(result);

   	    // Gain (dB)
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.gain_db)) < 0) return RLOG(result);

        // Samples Time
        if ((result = ReadField (f, gb_ut_cfg.virtual_channel[i]->samples_time)) < 0) return RLOG(result);

   	    // Auto Sampling Frequency
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);

   	    // Auto Pulse Width
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

   	    // Auto RF Filter
        if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->auto_rf_filter)) < 0) return RLOG(result);

// ..... Virtual Channel TGC ...................................................

        if ((result = gb_ut_cfg.virtual_channel[i]->TGC_LoadConfigData(f)) < 0) return ELOG(charEVCH_File,EVCH_File);

        gb_ut_cfg.virtual_channel[i]->LoadTGCOffsetGain(gb_ut_cfg.virtual_channel[i]->cfg_.gain_db);

// ..... SW Gates ..............................................................

        // SW Gates Number
        if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
        if (data_int != SW_N_GATES) return ELOG(charEUT_FILE,EUT_FILE);

        for (j=0; j<SW_N_GATES; j++)
        {
          	// Enabled
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0) return RLOG(result);

      	    // Type
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].type)) < 0) return RLOG(result);

      	    // Start
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0) return RLOG(result);

      	    // Width
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0) return RLOG(result);

      	    // Threshold
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0) return RLOG(result);

      	    // View Type
            if ((result = ReadField (f, &gb_ut_cfg.virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0) return RLOG(result);

            // Linked Gate
            if ((result = ReadField(f, &data_int)) < 0) return RLOG(result);
            if ((result = gb_ut_cfg.virtual_channel[i]->BUFFER_SetLinkedSWGate(j, data_int)) < 0)
                return RLOG(result);
        }
    }

    // Encoder Number
    if ((result = ReadField (f, &n_encoder)) < 0) return RLOG(result);

    gb_ut_cfg.encoder_sign.resize(n_encoder);
    gb_ut_cfg.encoder_steps_mm.resize(n_encoder);
    gb_ut_cfg.encoder_scan_length.resize(n_encoder);
    gb_ut_cfg.encoder_scan_resolution.resize(n_encoder);
    gb_ut_cfg.encoder_scan_resolution_steps.resize(n_encoder);
    gb_ut_cfg.encoder_index_steps_rev.resize(n_encoder);
    gb_ut_cfg.encoder_index_scan_length.resize(n_encoder);
    gb_ut_cfg.encoder_index_scan_resolution.resize(n_encoder);
    gb_ut_cfg.encoder_index_scan_resolution_steps.resize(n_encoder);

    // Encoder Trigger
    if ((result = ReadField (f, &gb_ut_cfg.encoder_trigger)) < 0) return RLOG(result);

    // Encoder Auxiliar
    if ((result = ReadField (f, &gb_ut_cfg.encoder_auxiliar)) < 0) return RLOG(result);

    // Auxiliar Scan Enabled
    if ((result = ReadField (f, &gb_ut_cfg.auxiliar_scan_enabled)) < 0) return RLOG(result);

    // Encoder Sign
    if ((result = ReadField (f, &gb_ut_cfg.encoder_sign[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Steps / mm
    if ((result = ReadField (f, &gb_ut_cfg.encoder_steps_mm[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Length
    if ((result = ReadField (f, &gb_ut_cfg.encoder_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution
    if ((result = ReadField (f, &gb_ut_cfg.encoder_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution Steps
    if ((result = ReadField (f, &gb_ut_cfg.encoder_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Auxiliar Encoder Enabled
    if ((result = ReadField (f, &gb_ut_cfg.auxiliar_encoder_enabled)) < 0) return RLOG(result);

    // Auxiliar Encoder Type
    if ((result = ReadField (f, &gb_ut_cfg.encoder_auxiliar_type)) < 0) return RLOG(result);

    // Encoder Index Steps / Revolution
    if ((result = ReadField (f, &gb_ut_cfg.encoder_index_steps_rev[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Length
    if ((result = ReadField (f, &gb_ut_cfg.encoder_index_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution
    if ((result = ReadField (f, &gb_ut_cfg.encoder_index_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution Steps
    if ((result = ReadField (f, &gb_ut_cfg.encoder_index_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Auxiliar
    if ((result = ReadField (f, &gb_ut_cfg.encoder_index_auxiliar)) < 0) return RLOG(result);

    // Auto Sampling Frequency
    if ((result = ReadField (f, &gb_ut_cfg.gb_auto_sampling_frequency)) < 0) return RLOG(result);
    gb_ut_cfg.gb_auto_sampling_frequency = 0;

    // Auto Pulse Width
    if ((result = ReadField (f, &gb_ut_cfg.gb_auto_pulse_width)) < 0) return RLOG(result);

    // Auto RF Filter
    if ((result = ReadField (f, &gb_ut_cfg.gb_auto_rf_filter)) < 0) return RLOG(result);

    // Global FFT Enabled
    if ((result = ReadField (f, &gb_ut_cfg.gb_fft_enabled)) < 0) return RLOG(result);

    // Global Logarithmic Representation Enabled
    if ((result = ReadField (f, &gb_ut_cfg.gb_log_enabled)) < 0) return RLOG(result);

    // File Scan Data Enabled
    if ((result = ReadField (f, &gb_ut_cfg.file_scan_data_enabled)) < 0) return RLOG(result);

    // File Log Enabled
    if ((result = ReadField (f, &gb_ut_cfg.file_log_enabled)) < 0) return RLOG(result);

    for (i=0; i<n_encoder; i++)
    {
        if (gb_ut_cfg.encoder_steps_mm[i] <= 0) gb_ut_cfg.encoder_steps_mm[i] = 1;
        if (gb_ut_cfg.encoder_scan_length[i] <= 0) gb_ut_cfg.encoder_scan_length[i] = 100;
        if (gb_ut_cfg.encoder_scan_resolution[i] <= 0) gb_ut_cfg.encoder_steps_mm[i] = 1;
        if (gb_ut_cfg.encoder_scan_resolution_steps[i] <= 0) gb_ut_cfg.encoder_steps_mm[i] = 1;
    }

// _____________________________________________________________________________
// ----- Mark File End

    n_bytes = UTCFG_SIZE + 1;
    memset(str, 0, n_bytes);
    if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
    if (strcmp(str,UTCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

    n_bytes = sizeof(data);
    if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
    if (data != UTCFG_fCFG) return ELOG(charEUT_FILE,EUT_FILE);
    
    return FS_RDPosition(f);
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
int UT_LoadFileConfig (char *file)
{
int result;

   if ((result = UT_LoadConfig(file, 0, true)) < 0) return RLOG(result);
   return EUT_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int UT_SaveFileConfig_EthernetLog (char *file_log)
{
int result;
char file[255];
int start = UT_Acquiring();

   if (file_log == NULL) strcpy(file, gb_ethernet_file_log);
   else strcpy(file, file_log);

try
{
   if ((gb_ethernet_file_log_handle = fopen(file,"wt")) != NULL)
   {
      UT_StopAcquisitionProcess();
      gb_ethernet_file_log_enabled = 1;
      if ((result = DSC_PRG(false)) < 0) return RLOG(result);
      if ((result = HW_Reset()) < 0) return RLOG(result);
   }
}
__finally
{
   gb_ethernet_file_log_enabled = 0;
   if (gb_ethernet_file_log_handle != NULL) fclose(gb_ethernet_file_log_handle);
   if (start == 1) UT_Start();//-1);
}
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
int UT_LoadConfig (char *file, int64 file_position, bool set_config)
{
int64 new_file_position = 0;
unsigned long n_bytes;
int result, id_version = -1, hw_type = -1;
char data;
char str[255];
T_FS_SeekOrigin origin;
int start = UT_Acquiring();

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
   if (!FS_FileAccess(file)) return ELOG(charEUT_FILE,EUT_FILE);

   fstream f(file, ios_base::in | ios_base::binary);
   if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

try
{
    UT_Stop();
    UT_ClearConfigData();

    if (file_position >= 0) origin = FS_SeekBegin;
    else origin = FS_SeekEnd;
    if (FS_Seek(f, file_position, origin) != file_position) return ELOG(charEUT_FILE, EUT_FILE);

// _____________________________________________________________________________
// ----- Mark File Start

    n_bytes = sizeof(data);
	if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (data != UTCFG_iCFG) return ELOG(charEUT_FILE,EUT_FILE);

    n_bytes = UTCFG_SIZE + 1;
	memset(str, 0, n_bytes);
	if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
	if (strcmp(str,UTCFG) != 0) return ELOG(charEUT_FILE,EUT_FILE);

// _____________________________________________________________________________
// ----- Configuration File Version

    if ((new_file_position = UT_LoadConfig(f)) < 0) return RLOG((int)new_file_position);
    switch (new_file_position)
    {
    case 3: 
        FS_Close(f);
        if ((new_file_position = UT_LoadConfig_v3(file, &id_version, &hw_type, (long)file_position)) < 0) return RLOG((int)new_file_position);
        if (hw_type != HW_TYPE_DIFRASCOPE) return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
        switch (id_version)
        {
        case 1:
            if ((result = UT_UpdateConfigData_v1()) < 0) return RLOG(result);
            break;
        case 2:
            if ((result = UT_UpdateConfigData_v2()) < 0) return RLOG(result);
            break;
        case 3:
            if ((result = UT_UpdateConfigData_v3()) < 0) return RLOG(result);
            break;
        }
        break;
        if ((new_file_position = DSC_LoadConfig(file, new_file_position)) < 0) return RLOG((int)new_file_position);
    case 4:
        FS_Close(f);
        if ((result = UT_LoadConfig_v4(file, file_position, set_config)) < 0) return RLOG(result);
        break;
    }
	if ((new_file_position = DSC_LoadConfig(f, file, new_file_position)) < 0) return RLOG((int)new_file_position);

// CONFIGURACIÓN INICIAL FIJA POR DEFECTO
    if (gb_hw_type == HW_TYPE_DIFRASCOPE) hw_gb.TRIGGER_CTRL->TRIG_SRC(TRG_SCAN_SW); // Disparo por software
    if (set_config)
    {
        if ((result = UT_SetConfig()) < 0) return RLOG(result);
    }
}
__finally
{
    FS_Close(f);
    UT_ClearConfigData();
    DSC_ClearConfigData();  
    if (start) UT_Start();
}
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 UT_LoadConfig(fstream &f)
{
    int64 new_file_position;
    int result;
    char str[255];

    if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

    // _____________________________________________________________________________
    // ----- Configuration File Version

    if ((result = ReadField(f, str, 255)) < 0) return 4;

    if (str[15] == '7')
    {
        if ((new_file_position = UT_LoadConfigData_v7(f)) < 0) return RLOG((int)new_file_position);
        if ((result = UT_UpdateConfigData_v7()) < 0) return RLOG(result);
    }
    else if (strcmp(str, UTCFG_VERSION) == 0)
    {
        if ((new_file_position = UT_LoadConfigData(f)) < 0) return RLOG((int)new_file_position);
    }
    //if (strcmp(str, UTCFG_VERSION) == 0)
    //{
    //    if ((new_file_position = UT_LoadConfigData(f)) < 0) return RLOG((int)new_file_position);
    //}
    //else if (str[15] == '7')
    //{
    //    if ((new_file_position = UT_LoadConfigData_v7(f)) < 0) return RLOG((int)new_file_position);
    //    if ((result = UT_UpdateConfigData_v7()) < 0) return RLOG(result);
    //}
    else if (str[15] == '6')
    {
        if ((new_file_position = UT_LoadConfigData_v6(f)) < 0) return RLOG((int)new_file_position);
        if ((result = UT_UpdateConfigData_v6()) < 0) return RLOG(result);
    }
    else if (str[15] == '5')
    {
        if ((new_file_position = UT_LoadConfigData_v5(f)) < 0) return RLOG((int)new_file_position);
        if ((result = UT_UpdateConfigData_v5()) < 0) return RLOG(result);
    }
    else if (str[15] == '4')
    {
        if ((new_file_position = UT_LoadConfigData_v4(f)) < 0) return RLOG((int)new_file_position);
        if ((result = UT_UpdateConfigData_v4()) < 0) return RLOG(result);
    }
    else return 3;
    return FS_RDPosition(f);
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
int64 UT_SaveConfig (char *file, bool create)
{
int64 result;
fstream f;
unsigned long n_bytes;
uint8 data;

	if (file == NULL) return ELOG(charEUT_FILE,EUT_FILE);
    if (create) f.open(file, ios_base::out | ios_base::binary);
    else  f.open(file, ios_base::out | ios_base::binary | ios_base::ate);
    if (!f.is_open()) return ELOG(charEUT_FILE, EUT_FILE);

try
{
     // _____________________________________________________________________________
    // ----- Mark File Start

    data = UTCFG_iCFG;
    n_bytes = sizeof(data);
    if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

    n_bytes = UTCFG_SIZE + 1;
    if (FS_Write(f, (char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

    // _____________________________________________________________________________
    // ----- Configuration File Version

    if ((result = UT_SaveConfigData(f)) < 0) return RLOG((int)result);
}
__finally
{
    FS_Flush(f);
    FS_Close(f);
}
	return result;
}
// -----------------------------------------------------------------------------
/**
   USC_SaveConfig
   ==============
Descripcion:
   Salva la configuracion actual en una archivo.

Parametros:
   (*file): Nombre del archivo

Devuelve: (Ver codigos de error en 'return.h')
*/
// -----------------------------------------------------------------------------
int64 UT_SaveConfig(TFileStream^ f, int64 file_position)
{
    int64 new_file_position;
    unsigned long n_bytes;
    uint8 data;
    int result;
    char str[255];

#if defined(_MSC_VER)
    if (f == nullptr) return ELOG(charEUT_FILE, EUT_FILE);
#else
    if (f == NULL) return ELOG(charEUT_FILE, EUT_FILE);
#endif

    try
    {
        if (file_position > 0)
        {
            if (FS_Seek(f, file_position, FS_SeekBegin) != file_position)
                return ELOG(charEUT_FILE, EUT_FILE);
        }
        else if (file_position < 0)
        {
            if (FS_Seek(f, (int64)0, FS_SeekEnd) != FS_Size(f)) return ELOG(charEUT_FILE, EUT_FILE);
        }

        // _____________________________________________________________________________
        // ----- Mark File Start

        data = UTCFG_v6_iCFG;
        n_bytes = sizeof(data);
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

        n_bytes = UTCFG_v6_SIZE + 1;
        if (FS_Write(f, (char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

        // _____________________________________________________________________________
        // ----- Configuration File Version

        strcpy(str, (char*)UTCFG_v6_VERSION);
        if (gb_hw_type == 0) // HW --> Difrascope
            str[UTCFG_v6_VERSION_HW] = UTCFG_v6_VERSION_HW_DSC;
        if (gb_hw_type == 1) // HW --> Ultrascope
            str[UTCFG_v6_VERSION_HW] = UTCFG_v6_VERSION_HW_USC;

        if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return RLOG(result);

        if ((result = UT_SaveConfigData_v6_v0(f)) < 0) return RLOG(result);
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
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 UT_SaveConfigData_v0(TFileStream^ f)
{
    int64 new_file_position;
    unsigned long n_bytes;
    uint8 data;
    int i, j, result, data_int;
    int n_encoder;
    time_t fh;
    char str[255], api_version[255];
    float dynamic_range;

    // _____________________________________________________________________________
    // ----- DATE, TIME

    fh = time(NULL);
    strftime(str, UTCFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

    if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- APIUT library Version

    memset(api_version, 0, _UT_VERSION_SIZE);//UTCFG_SW_VERSION_SIZE);
    UT_InfoLibraryVersion(api_version, _UT_VERSION_SIZE);//UTCFG_SW_VERSION_SIZE);
    strcpy(str, "APIUT v");
    strcat(str, api_version);

    if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return ELOG(charEUT_FILE, EUT_FILE);

    // _____________________________________________________________________________
    // ----- Config Data

    // Información del sistema
    if ((result = WriteField(f, gb_hw_type)) < 0) return RLOG(result);

    // ===> PARAMETROS SOFTWARE

        // Scan lines
    if ((result = WriteField(f, UT_GetScanLinesTrigger())) < 0) return RLOG(result);

    // Scan lines view
    if ((result = WriteField(f, gb_scan_lines_view)) < 0) return RLOG(result);

    // Trigger source
    if ((result = WriteField(f, gb_trigger_source)) < 0) return RLOG(result);

    // Software scan time
    if ((result = WriteField(f, gb_scan_time)) < 0) return RLOG(result);

    // CANALES VIRTUALES

        // Numero de canales virtuales
    data_int = (int)gb_virtual_channel.size();
    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        // ID
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.id)) < 0)
            return RLOG(result);

        // Rx Channel
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.rx)) < 0)
            return RLOG(result);

        // Tx Channel
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.tx)) < 0)
            return RLOG(result);

        // Material
        if ((result = WriteField(f, gb_virtual_channel[i]->material)) < 0)
            return RLOG(result);

        // Material velocity Type
        if ((result = WriteField(f, gb_virtual_channel[i]->material_velocity_type)) < 0)
            return RLOG(result);

        // Material velocity
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.material_velocity)) < 0)
            return RLOG(result);

        // PCS
        if ((result = WriteField(f, gb_virtual_channel[i]->pcs)) < 0)
            return RLOG(result);

        // Thickness
        if ((result = WriteField(f, gb_virtual_channel[i]->thickness)) < 0)
            return RLOG(result);

        // Auto Sampling Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0)
            return RLOG(result);

        // Pulso-eco ó Transmisión
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.pe_tr)) < 0)
            return RLOG(result);

        // Filtro RF: Enable
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_enable)) < 0)
            return RLOG(result);

        // Filtro RF: Low Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_low_frequency)) < 0)
            return RLOG(result);

        // Filtro RF: High Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_high_frequency)) < 0)
            return RLOG(result);

        // Reject
        if ((result = WriteField(f, gb_virtual_channel[i]->reject)) < 0)
            return RLOG(result);

        // Probe Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->probe_frequency)) < 0)
            return RLOG(result);

        // Probe Angle
        if ((result = WriteField(f, gb_virtual_channel[i]->probe_angle)) < 0)
            return RLOG(result);

        // Delay Probe
        if ((result = WriteField(f, gb_virtual_channel[i]->delay_probe)) < 0)
            return RLOG(result);

        // Auto Pulse Width
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_pulse_width)) < 0)
            return RLOG(result);

        // Rectified wave
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.rectified)) < 0)
            return RLOG(result);

        // Acquisition Mode
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.acq_mode)) < 0)
            return RLOG(result);

        // Logarithmic Representation Enabled
        if ((result = WriteField(f, UT_GetLogarithmicRepresentation(i))) < 0)
            return RLOG(result);

        // Logarithmic Representation Dynamic Range
        UT_GetLogDynamicRange(&dynamic_range, i);
        if ((result = WriteField(f, dynamic_range)) < 0)
            return RLOG(result);

        // FFT Enabled
        if ((result = WriteField(f, UT_GetEnabled_FFT(i))) < 0)
            return RLOG(result);

        // FFT Enabled type
        if ((result = WriteField(f, UT_GetFFTSignalType(i))) < 0)
            return RLOG(result);

        // Acquisition Distance (mm)
        if ((result = WriteField(f, gb_virtual_channel[i]->acq_distance)) < 0)
            return RLOG(result);

        // Acquisition Time (us)
        if ((result = WriteField(f, gb_virtual_channel[i]->acq_time)) < 0)
            return RLOG(result);

        // SW Filter Enabled
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_enable)) < 0)
            return RLOG(result);

        // SW Filter Low Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_low_frequency)) < 0)
            return RLOG(result);

        // SW Filter High Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_high_frequency)) < 0)
            return RLOG(result);

        // Gain (dB)
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.gain_db)) < 0)
            return RLOG(result);

        // Samples Time
        if ((result = WriteField(f, gb_virtual_channel[i]->samples_time)) < 0)
            return RLOG(result);

        // Auto Sampling Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0)
            return RLOG(result);

        // Auto Pulse Width
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_pulse_width)) < 0)
            return RLOG(result);

        // Auto RF Filter
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_rf_filter)) < 0)
            return RLOG(result);

        // ..... Virtual Channel TGC ...................................................

        if ((result = gb_virtual_channel[i]->TGC_SaveConfigData_v0(f, -1)) < 0)
            return RLOG(result);

        // ..... SW Gates ..............................................................

            // SW Gates Number
        data_int = SW_N_GATES;
        if ((result = WriteField(f, data_int)) < 0)	return RLOG(result);

        for (j = 0; j < SW_N_GATES; j++)
        {
            // Enabled
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0)
                return RLOG(result);

            // Type
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].type)) < 0)
                return RLOG(result);

            // Start
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0)
                return RLOG(result);

            // Width
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0)
                return RLOG(result);

            // Threshold
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0)
                return RLOG(result);

            // View type
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0)
                return RLOG(result);
        }
    }

    // Encoder Number
    n_encoder = (int)gb_encoder_sign.size();
    if (n_encoder != gb_encoder_sign.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_steps_rev.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);

    if ((result = WriteField(f, n_encoder)) < 0) return RLOG(result);

    // Encoder Trigger
    if ((result = WriteField(f, gb_encoder_trigger)) < 0) return RLOG(result);

    // Encoder Auxiliar
    if ((result = WriteField(f, gb_encoder_auxiliar)) < 0) return RLOG(result);

    // Auxiliar Scan Enabled
    if ((result = WriteField(f, gb_auxiliar_scan_enabled)) < 0) return RLOG(result);

    // Encoder Sign
    if ((result = WriteField(f, &gb_encoder_sign[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Steps / mm
    if ((result = WriteField(f, &gb_encoder_steps_mm[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Scan Length
    if ((result = WriteField(f, &gb_encoder_scan_length[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Scan Resolution
    if ((result = WriteField(f, &gb_encoder_scan_resolution[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Scan Resolution Steps
    if ((result = WriteField(f, &gb_encoder_scan_resolution_steps[0], n_encoder)) < 0)
        return RLOG(result);

    // Auxiliar Encoder Enabled
    if ((result = WriteField(f, UT_GetAuxiliarEncoderEnabled())) < 0)
        return RLOG(result);

    // Auxiliar Encoder Type
    if ((result = WriteField(f, gb_encoder_auxiliar_type)) < 0)
        return RLOG(result);

    // Encoder Index Steps / Revolution
    if ((result = WriteField(f, &gb_encoder_index_steps_rev[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Index Scan Length
    if ((result = WriteField(f, &gb_encoder_index_scan_length[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Index Scan Resolution
    if ((result = WriteField(f, &gb_encoder_index_scan_resolution[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Index Scan Resolution Steps
    if ((result = WriteField(f, &gb_encoder_index_scan_resolution_steps[0], n_encoder)) < 0)
        return RLOG(result);

    // Encoder Index Auxiliar
    if ((result = WriteField(f, gb_encoder_index_auxiliar)) < 0) return RLOG(result);

    // Auto Sampling Frequency
    if ((result = WriteField(f, gb_auto_sampling_frequency)) < 0)
        return RLOG(result);

    // Auto Pulse Width
    if ((result = WriteField(f, gb_auto_pulse_width)) < 0)
        return RLOG(result);

    // Auto RF Filter
    if ((result = WriteField(f, gb_auto_rf_filter)) < 0)
        return RLOG(result);

    // Global FFT Enabled
    if ((result = WriteField(f, gb_fft_enabled)) < 0)
        return RLOG(result);

    // Global Logarithmic Representation Enabled
    if ((result = WriteField(f, gb_log_enabled)) < 0)
        return RLOG(result);

    // File Scan Data Enabled
    if ((result = WriteField(f, UT_GetFileScanDataEnabled())) < 0)
        return RLOG(result);

    // File Log Enabled
    if ((result = WriteField(f, UT_GetFileLogEnabled())) < 0)
        return RLOG(result);

    // _____________________________________________________________________________
    // ----- Mark File End

    n_bytes = UTCFG_SIZE + 1;
    if (FS_Write(f, (char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

    data = UTCFG_fCFG;
    n_bytes = sizeof(data);
    if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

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
    return new_file_position;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 UT_SaveConfigData(fstream &f)
{
    int64 new_file_position;
    unsigned long n_bytes;
    uint8 data;
    int i, j, result, data_int;
    int n_encoder;
    time_t fh;
    char str[255], api_version[255];
    float dynamic_range;

    // _____________________________________________________________________________
    // ----- Configuration File Version
    
    strcpy(str, (char*)UTCFG_VERSION);
    if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return RLOG((int)result);

    // _____________________________________________________________________________
    // ----- DATE, TIME

    fh = time(NULL);
    strftime(str, UTCFG_SIZE_DATE, "%d/%m/%Y %H:%M:%S", localtime(&fh));

    if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- APIUT library Version

    memset(api_version, 0, _UT_VERSION_SIZE);
    UT_InfoLibraryVersion(api_version, _UT_VERSION_SIZE);
    strcpy(str, "APIUT v");
    strcat(str, api_version);

    if ((result = WriteField(f, str, (int)strlen(str) + 1)) < 0) return ELOG(charEUT_FILE, EUT_FILE);

    // _____________________________________________________________________________
    // ----- Config Data

    // Información del sistema
    if ((result = WriteField(f, gb_hw_type)) < 0) return RLOG(result);

    // ===> PARAMETROS SOFTWARE

    // Scan lines
    if ((result = WriteField(f, UT_GetScanLinesTrigger())) < 0) return RLOG(result);

    // Scan lines view
    if ((result = WriteField(f, gb_scan_lines_view)) < 0) return RLOG(result);

    // Trigger source
    if ((result = WriteField(f, gb_trigger_source)) < 0) return RLOG(result);

    // Software scan time
    if ((result = WriteField(f, gb_scan_time)) < 0) return RLOG(result);

    // Scan Carriage Return
    if ((result = WriteField(f, UT_GetScanCarriageReturn())) < 0) return RLOG(result);

    // Scan Start left
    if ((result = WriteField(f, UT_GetScanStartLeft())) < 0) return RLOG(result);

    // Scan Start Up
    if ((result = WriteField(f, UT_GetScanStartUp())) < 0) return RLOG(result);

    // CANALES VIRTUALES

    // Numero de canales virtuales
    data_int = (int)gb_virtual_channel.size();
    if ((result = WriteField(f, data_int)) < 0) return RLOG(result);

    for (i = 0; i < gb_virtual_channel.size(); i++)
    {
        // ID
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.id)) < 0) return RLOG(result);

        // Rx Channel
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.rx)) < 0) return RLOG(result);

        // Tx Channel
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.tx)) < 0) return RLOG(result);

        // Material
        if ((result = WriteField(f, gb_virtual_channel[i]->material)) < 0) return RLOG(result);

        // Material velocity Type
        if ((result = WriteField(f, gb_virtual_channel[i]->material_velocity_type)) < 0) return RLOG(result);

        // Material velocity
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.material_velocity)) < 0) return RLOG(result);

        // PCS
        if ((result = WriteField(f, gb_virtual_channel[i]->pcs)) < 0) return RLOG(result);

        // Thickness
        if ((result = WriteField(f, gb_virtual_channel[i]->thickness)) < 0) return RLOG(result);

        // Auto Sampling Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);

        // Pulso-eco ó Transmisión
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.pe_tr)) < 0) return RLOG(result);

        // Filtro RF: Enable
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_enable)) < 0) return RLOG(result);

        // Filtro RF: Low Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_low_frequency)) < 0) return RLOG(result);

        // Filtro RF: High Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->fir_high_frequency)) < 0) return RLOG(result);

        // Reject
        if ((result = WriteField(f, gb_virtual_channel[i]->reject)) < 0) return RLOG(result);

        // Probe Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->probe_frequency)) < 0) return RLOG(result);

        // Probe Angle
        if ((result = WriteField(f, gb_virtual_channel[i]->probe_angle)) < 0) return RLOG(result);

        // Delay Probe
        if ((result = WriteField(f, gb_virtual_channel[i]->delay_probe)) < 0) return RLOG(result);

        // Auto Pulse Width
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

        // Rectified wave
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.rectified)) < 0) return RLOG(result);

        // Acquisition Mode
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.acq_mode)) < 0) return RLOG(result);

        // Logarithmic Representation Enabled
        if ((result = WriteField(f, gb_virtual_channel[i]->GET_LogarithmicRepresentation())) < 0) return RLOG(result);

        // Logarithmic Representation Dynamic Range
        UT_GetLogDynamicRange(&dynamic_range, i);
        if ((result = WriteField(f, dynamic_range)) < 0) return RLOG(result);

        // FFT Enabled
        if ((result = WriteField(f, UT_GetEnabled_FFT(i))) < 0) return RLOG(result);

        // FFT Enabled type
        if ((result = WriteField(f, UT_GetFFTSignalType(i))) < 0) return RLOG(result);

        // Acquisition Distance (mm)
        if ((result = WriteField(f, gb_virtual_channel[i]->acq_distance)) < 0) return RLOG(result);

        // Acquisition Time (us)
        if ((result = WriteField(f, gb_virtual_channel[i]->acq_time)) < 0) return RLOG(result);

        // SW Filter Enabled
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_enable)) < 0) return RLOG(result);

        // SW Filter Low Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_low_frequency)) < 0) return RLOG(result);

        // SW Filter High Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->sw_fir_high_frequency)) < 0) return RLOG(result);

        // Gain (dB)
        if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.gain_db)) < 0) return RLOG(result);

        // Samples Time
        if ((result = WriteField(f, gb_virtual_channel[i]->samples_time)) < 0) return RLOG(result);

        // Auto Sampling Frequency
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);

        // Auto Pulse Width
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

        // Auto RF Filter
        if ((result = WriteField(f, gb_virtual_channel[i]->auto_rf_filter)) < 0) return RLOG(result);

        // ..... Virtual Channel TGC ...................................................

        if ((result = gb_virtual_channel[i]->TGC_SaveConfigData(f, -1)) < 0) return RLOG(result);

        // ..... SW Gates ..............................................................

        // SW Gates Number
        data_int = SW_N_GATES;
        if ((result = WriteField(f, data_int)) < 0)	return RLOG(result);

        for (j = 0; j < SW_N_GATES; j++)
        {
            // Enabled
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0) return RLOG(result);

            // Type
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].type)) < 0) return RLOG(result);

            // Start
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0) return RLOG(result);

            // Width
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0) return RLOG(result);

            // Threshold
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0) return RLOG(result);

            // View type
            if ((result = WriteField(f, gb_virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0) return RLOG(result);

            // Linked Gate
            data_int = -1;
            if ((result = gb_virtual_channel[i]->BUFFER_GetLinkedSWGate(j, &data_int)) < 0) data_int = 0;
            if ((result = WriteField(f, data_int)) < 0) return RLOG(result);
        }
    }

    // Encoder Number
    n_encoder = (int)gb_encoder_sign.size();
    if (n_encoder != gb_encoder_sign.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_steps_mm.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_steps_rev.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_length.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_resolution.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
    if (n_encoder != gb_encoder_index_scan_resolution_steps.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);

    if ((result = WriteField(f, n_encoder)) < 0) return RLOG(result);

    // Encoder Trigger
    if ((result = WriteField(f, gb_encoder_trigger)) < 0) return RLOG(result);

    // Encoder Auxiliar
    if ((result = WriteField(f, gb_encoder_auxiliar)) < 0) return RLOG(result);

    // Auxiliar Scan Enabled
    if ((result = WriteField(f, gb_auxiliar_scan_enabled)) < 0) return RLOG(result);

    // Encoder Sign
    if ((result = WriteField(f, &gb_encoder_sign[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Steps / mm
    if ((result = WriteField(f, &gb_encoder_steps_mm[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Length
    if ((result = WriteField(f, &gb_encoder_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution
    if ((result = WriteField(f, &gb_encoder_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution Steps
    if ((result = WriteField(f, &gb_encoder_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Auxiliar Encoder Enabled
    if ((result = WriteField(f, UT_GetAuxiliarEncoderEnabled())) < 0) return RLOG(result);

    // Auxiliar Encoder Type
    if ((result = WriteField(f, gb_encoder_auxiliar_type)) < 0) return RLOG(result);

    // Encoder Index Steps / Revolution
    if ((result = WriteField(f, &gb_encoder_index_steps_rev[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Length
    if ((result = WriteField(f, &gb_encoder_index_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution
    if ((result = WriteField(f, &gb_encoder_index_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution Steps
    if ((result = WriteField(f, &gb_encoder_index_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Auxiliar
    if ((result = WriteField(f, gb_encoder_index_auxiliar)) < 0) return RLOG(result);

    // Auto Sampling Frequency
    if ((result = WriteField(f, gb_auto_sampling_frequency)) < 0) return RLOG(result);

    // Auto Pulse Width
    if ((result = WriteField(f, gb_auto_pulse_width)) < 0) return RLOG(result);

    // Auto RF Filter
    if ((result = WriteField(f, gb_auto_rf_filter)) < 0) return RLOG(result);

    // Global FFT Enabled
    if ((result = WriteField(f, gb_fft_enabled)) < 0) return RLOG(result);

    // Global Logarithmic Representation Enabled
    if ((result = WriteField(f, gb_log_enabled)) < 0) return RLOG(result);

    // File Scan Data Enabled
    if ((result = WriteField(f, UT_GetFileScanDataEnabled())) < 0) return RLOG(result);

    // File Log Enabled
    if ((result = WriteField(f, UT_GetFileLogEnabled())) < 0) return RLOG(result);

    // _____________________________________________________________________________
    // ----- Mark File End

    n_bytes = UTCFG_SIZE + 1;
    if (FS_Write(f, (char*)UTCFG, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

    data = UTCFG_fCFG;
    n_bytes = sizeof(data);
    if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE, EUT_FILE);

    FS_Flush(f);

    new_file_position = f.tellp();

    // ===> PARAMETROS HARDWARE

    if (gb_hw_type == HW_TYPE_ULTRASCOPE) { return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
    else
    {
        if ((new_file_position = DSC_SaveConfig(f, new_file_position)) < 0) return (int)RLOG((int)new_file_position);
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
int UT_SaveFileConfig (char *file)
{
int64 result;
AnsiString txt_file;

   if ((result = UT_SaveConfig(file, (int64)0)) < 0) return RLOG((int)result);

   txt_file = FS_ChangeFileExtension(AnsiString(file), ".TXT");
   UT_PrintFileConfig((char *)txt_file.c_str());
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadXMLFileConfig (char *file)
{
CXML_CONFIG *xml_file = NULL;
TXML_VirtualChannel *xml_vch = NULL;
TXML_Encoder *xml_encoder = NULL;
TXML_ScanPlanning *xml_scan_planning = NULL;
int i, n_vch, result;
CVirtualChannel *vch = NULL;

   try
   {
      if ((xml_file = new CXML_CONFIG(AnsiString(file))) != NULL)
      {
         if ((n_vch = xml_file->GetVirtualChannelNumber()) > 0)
         {
            for (i=0; i<n_vch; i++)
            {
               if ((xml_vch = xml_file->GetVirtualChannel_Data(i)) != NULL)
               {
                  if ((vch = new CVirtualChannel(0)) != NULL)
                  {
                     if ((result = vch->LoadXMLConfigData (xml_vch, i)) < 0) return RLOG(result);
                  }
               }
            }
         }
         else return ELOG(charEUT_FILE, EUT_FILE);

         // ..... Scan Planning ...................................................

         if ((xml_scan_planning = xml_file->GetScanPlanning_Data()) != NULL)
         {
            if ((result = UT_SetTriggerSource (xml_scan_planning->trigger_source.Value())) < 0) {RLOG(result);}
            if ((result = UT_SetScanLengthTrigger (xml_scan_planning->trigger_length.Value())) < 0) {RLOG(result);}
            if ((result = UT_SetScanResolutionTrigger (xml_scan_planning->trigger_resolution.Value())) < 0) {RLOG(result);}
            if ((result = UT_SetScanLengthAuxiliar (xml_scan_planning->auxiliar_length.Value())) < 0) {RLOG(result);}
            if ((result = UT_SetScanResolutionAuxiliar (xml_scan_planning->auxiliar_resolution.Value())) < 0) {RLOG(result);}
            //if ((result = UT_SetScanAuxiliarEnabled (xml_scan_planning->auxiliar_enabled.Value())) < 0) {RLOG(result);}
         }

         // ..... Encoder .........................................................

         if ((xml_encoder = xml_file->GetEncoder_Data()) != NULL)
         {
            if ((result = UT_SetEncoderTrigger (xml_encoder->trigger.Value())) < 0) {RLOG(result);}
            if ((result = UT_SetAuxiliarEncoderEnabled (xml_encoder->auxiliar_enabled.Value())) < 0) {RLOG(result);}
            if (xml_encoder->auxiliar_type.Value() == 1)
            {
               if ((result = UT_SetEncoderValueAuxiliar (xml_encoder->auxiliar_encoder.Value())) < 0) {RLOG(result);}
               if ((result = UT_SetEncoderIndexAuxiliar (xml_encoder->auxiliar_index.Value())) < 0) {RLOG(result);}
            }
            else
            {
               if ((result = UT_SetEncoderIndexAuxiliar (xml_encoder->auxiliar_index.Value())) < 0) {RLOG(result);}
               if ((result = UT_SetEncoderValueAuxiliar (xml_encoder->auxiliar_encoder.Value())) < 0) {RLOG(result);}
            }

            for (i=0; i<xml_encoder->scan.size(); i++)
            {
               if ((result = UT_SetEncoderCalibration (xml_encoder->scan[i].steps_mm.Value(), xml_encoder->scan[i].id.Value())) < 0) {RLOG(result);}
               if ((result = UT_SetEncoderScanResolution (xml_encoder->scan[i].resolution.Value(), xml_encoder->scan[i].id.Value())) < 0) {RLOG(result);}
               if ((result = UT_SetEncoderScanLength (xml_encoder->scan[i].length.Value(), xml_encoder->scan[i].id.Value())) < 0) {RLOG(result);}
               if (UT_SetEncoderSign(xml_encoder->scan[i].id.Value()) != xml_encoder->scan[i].sign.Value())
               {
                  if ((result = UT_SetEncoderSign(xml_encoder->scan[i].id.Value())) < 0) {RLOG(result);}
               }
            }
         }
      }
      else return ELOG(charEUT_FILE, EUT_FILE);

      //if ((result = UT_SetConfig()) < 0) return RLOG(result);
   }
   __finally
   {
      if (xml_file != NULL) delete xml_file;
      xml_file = NULL;
   }

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SaveXMLFileConfig (char *file)
{
int i, result, data_int;
float data_float;
CXML_CONFIG *xml_file = NULL;
TXML_Config xml_cfg;
TXML_VirtualChannel vch_struct;

   XMLCFG_ResetData(&xml_cfg);

// _____________________________________________________________________________
// ----- Scan Planning

   if ((data_int = UT_GetTriggerSource()) < 0) {RLOG(data_int);}
   else xml_cfg.scan_planning.trigger_source.Set(data_int);

   if ((data_float = UT_GetScanLengthTrigger()) < 0) {RLOG(data_float);}
   else xml_cfg.scan_planning.trigger_length.Set(data_float);

   if ((data_float = UT_GetScanResolutionTrigger()) < 0) {RLOG(data_float);}
   else xml_cfg.scan_planning.trigger_resolution.Set(data_float);

   if ((data_float = UT_GetScanLengthAuxiliar()) < 0) {RLOG(data_float);}
   else xml_cfg.scan_planning.auxiliar_length.Set(data_float);

   if ((data_float = UT_GetScanResolutionAuxiliar()) < 0) {RLOG(data_float);}
   else xml_cfg.scan_planning.auxiliar_resolution.Set(data_float);

   //if ((data_int = UT_GetScanAuxiliarEnabled()) < 0) {RLOG(data_int);}
   if ((data_int = UT_GetAuxiliarEncoderEnabled()) < 0) {RLOG(data_int);}
   else xml_cfg.scan_planning.auxiliar_enabled.Set(data_int);

   if ((data_int = UT_GetScanCarriageReturn()) < 0) {RLOG(data_int);}
   else xml_cfg.scan_planning.carriage_return.Set(data_int);

   if ((data_int = UT_GetScanStartLeft()) < 0) {RLOG(data_int);}
   else xml_cfg.scan_planning.start_left.Set(data_int);

   if ((data_int = UT_GetScanStartUp()) < 0) {RLOG(data_int);}
   else xml_cfg.scan_planning.start_up.Set(data_int);

// _____________________________________________________________________________
// ----- Encoder

   if ((data_int = UT_GetEncoderTrigger()) < 0) {RLOG(data_int);}
   else xml_cfg.encoder.trigger.Set(data_int);

   if ((data_int = UT_GetAuxiliarEncoderEnabled()) < 0) {RLOG(data_int);}
   else xml_cfg.encoder.auxiliar_enabled.Set(data_int);

   if ((data_int = UT_GetEncoderAuxiliarType()) < 0) {RLOG(data_int);}
   else xml_cfg.encoder.auxiliar_type.Set(data_int);

   if ((data_int = UT_GetEncoderValueAuxiliar()) < 0) {RLOG(data_int);}
   else xml_cfg.encoder.auxiliar_encoder.Set(data_int);

   if ((data_int = UT_GetEncoderIndexAuxiliar()) < 0) {RLOG(data_int);}
   else xml_cfg.encoder.auxiliar_index.Set(data_int);

   for (i=0; i<xml_cfg.encoder.scan.size(); i++)
   {
      data_int = UT_GetEncoderSign(i);
      xml_cfg.encoder.scan[i].sign.Set(data_int);

      if ((data_int = UT_GetEncoderCalibration(i)) < 0) {RLOG(data_int);}
      else xml_cfg.encoder.scan[i].steps_mm.Set(data_int);

      if ((data_float = UT_GetEncoderScanResolution(i)) < 0) {RLOG(data_float);}
      else xml_cfg.encoder.scan[i].resolution.Set(data_float);

      if ((data_int = UT_GetEncoderScanResolutionSteps(i)) < 0) {RLOG(data_int);}
      else xml_cfg.encoder.scan[i].resolution_steps.Set(data_int);

      if ((data_float = UT_GetEncoderScanLength(i)) < 0) {RLOG(data_float);}
      else xml_cfg.encoder.scan[i].length.Set(data_float);
   }

   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if ((result = gb_virtual_channel[i]->GetXMLConfigData(&xml_cfg.vch[i])) < 0) {RLOG(result);}
   }

   try
   {
      if ((xml_file = new CXML_CONFIG(&xml_cfg)) != NULL)
      {
         if ((result = xml_file->CreateXMLFile(AnsiString(file))) < 0) return RLOG(result);
      }
      else return ELOG(charEUT_PtrAccess_NULL, EUT_PtrAccess_NULL);
   }
   __finally
   {
      if (xml_file != NULL) delete xml_file;
      xml_file = NULL;
   }

   //if (cfg_hw != NULL) cfg_hw->SaveXMLFileConfig("DSC_HW.XML");

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SaveXMLFileHWConfig (char *file)
{
int result;

   if (cfg_hw != NULL)
   {
      if ((result = cfg_hw->SaveXMLFileConfig(file)) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDefaultConfig_LOG2Ch(void)
{
int i, j, result, n_ch, hw_disabled = gb_no_hw;
float start_range = 50, end_range = 300;
float data_float;

   if ((result = UT_Stop()) < 0) return RLOG(result);

   gb_no_hw = true;

   if ((result = UT_DeleteVirtualChannels()) < 0) return RLOG(result);

   if ((result = UT_AddVirtualChannel("1 MHz", 2, 0, 1)) < 0) return RLOG(result);
   if ((result = UT_AddVirtualChannel("5 MHz", 3, 1, 1)) < 0) return RLOG(result);

   UT_ALOG_SetAllChannelsEnabled();

   if ((result = UT_SetTriggerSource (0)) < 0) return RLOG(result);
   if ((result = UT_SetPRF (2000)) < 0) return RLOG(result);
   if ((result = UT_SetSwPRF (100)) < 0) return RLOG(result);
   if ((result = UT_SetAutoRFFilter(0)) < 0) return RLOG(result);
   if ((result = UT_SetHWRFFilterLimitLow (0)) < 0) return RLOG(result);
   if ((result = UT_SetPulserEnable (1)) < 0) return RLOG(result);
   if ((result = UT_SetPulseAmplitude (7)) < 0) return RLOG(result);
   if ((result = UT_SetAutoPulseWidth (1)) < 0) return RLOG(result);
   if ((result = UT_SetPulserPWidthFactor (1)) < 0) return RLOG(result);

   if ((n_ch = UT_GetVirtualChannelsNumber()) != 2) return ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   for (i=0; i<n_ch; i++)
   {
      // ACQISITYION PARAMETERS

      if ((result = UT_SetGain (20, i)) < 0) return RLOG(result);
      if ((result = UT_SetAcqMode (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetAttenuator (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetTriggerLevelEnable (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetTriggerLevel (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetMaterialVelocity (1490, i)) < 0) return RLOG(result);
      if ((result = UT_SetMaterialVelocityType ("Water", 0, i)) < 0) return RLOG(result);
      if ((data_float = UT_SetAcqDistance (end_range, i)) < 0) return RLOG((int)data_float);
      if ((result = UT_SetAcqDelayDistance (start_range, i)) < 0) return RLOG(result);

      // TGC

      if ((result = UT_SetTGCEnable (0, i)) < 0) return RLOG(result);

      // DIGITAL SIGNAL PROCESSING

      //if ((result = UT_SetSamplingFrequency (5 , i)) < 0) return RLOG(result);
      if ((result = UT_SetSamplingFrequency(i == 0 ? 20 : 5, i)) < 0) return RLOG(result);
      if ((result = UT_SetAutoSamplingFrequency (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetProcessingType (0, 0, i)) < 0) return RLOG(result);
      if ((result = UT_SetReductionFactor (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetHWRFFilterEnable (0, i)) < 0) return RLOG(result);
      if ((result = UT_SetHWRFFilter (0, 30, i)) < 0) return RLOG(result);

      // PROBE

      if ((result = UT_SetTransducerFrequency (i == 0 ? (float)1 : (float)5, i)) < 0) return RLOG(result);

      // PULSER

      if ((result = UT_SetPulseWidth (i == 0 ? (float)500 : (float)100, i)) < 0) return RLOG(result);
      if ((result = UT_SetPulsesNumber (1, i)) < 0) return RLOG(result);

      // HW GATES

      for (j=0; j<UT_RangeHWGatesNumber(); j++)
      {
         if ((result = UT_SetHWGateEnable (j, j == 0 ? 1 : 0, i)) < 0) return RLOG(result);
         if ((result = UT_SetHWGateType (j, 1, i)) < 0) return RLOG(result);
         if (j > 0)
         {
            if ((result = UT_SetHWGateFirstLinked (j, 0, i)) < 0) return RLOG(result);
         }
         if ((result = UT_SetHWGateStartDistance (j, end_range / 4, i)) < 0) return RLOG(result);
         if ((result = UT_SetHWGateWidthDistance (j, end_range - 2 * end_range / 4, i)) < 0) return RLOG(result);
         if ((result = UT_SetHWGateThresholdValue (j, -90, i)) < 0) return RLOG(result);
      }

      // SW GATES

      for (j=0; j<UT_RangeSWGatesNumber(); j++)
      {
         if ((result = UT_SetSWGateEnable (j, 0, i)) < 0) return RLOG(result);
         if ((result = UT_SetSWGateType (j, 1, i)) < 0) return RLOG(result);
         if ((result = UT_SetSWGateStartDistance (j, end_range / 4, i)) < 0) return RLOG(result);
         if ((result = UT_SetSWGateWidthDistance (j, end_range - 2 * end_range / 4, i)) < 0) return RLOG(result);
         if ((result = UT_SetSWGateThresholdValue (j, -90, i)) < 0) return RLOG(result);
      }
   }
   gb_no_hw = hw_disabled;
   if ((result = UT_PRG(false)) < 0) return RLOG(result);
   return EUT_NONE;
}

