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

//#include "ut_config.h"
//#include "ut_config_v1.h"
//#include "ut_config_v2.h"
//#include "ut_config_v3.h"
//#include "ut_config_v4.h"
//#include "ut_config_v5.h"
//#include "ut_config_v6.h"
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

TUT_ConfigData_v7 gb_ut_cfg_v7;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ClearConfigData_v7 (void)
{
int i;

	for (i=0; i<gb_ut_cfg_v7.virtual_channel.size(); i++)
    {
        if (gb_ut_cfg_v7.virtual_channel[i] != NULL)
        {
            delete gb_ut_cfg_v7.virtual_channel[i];
            gb_ut_cfg_v7.virtual_channel[i] = NULL;
        }
    }
    gb_ut_cfg_v7.virtual_channel.clear();
    gb_ut_cfg_v7.encoder_sign.clear();
    gb_ut_cfg_v7.encoder_scan_length.clear();
    gb_ut_cfg_v7.encoder_steps_mm.clear();
    gb_ut_cfg_v7.encoder_scan_resolution.clear();
    gb_ut_cfg_v7.encoder_scan_resolution_steps.clear();
    gb_ut_cfg_v7.encoder_index_scan_length.clear();
    gb_ut_cfg_v7.encoder_index_steps_rev.clear();
    gb_ut_cfg_v7.encoder_index_scan_resolution.clear();
    gb_ut_cfg_v7.encoder_index_scan_resolution_steps.clear();
    gb_ut_cfg_v7.log_dynamic_range_enabled.clear();
    gb_ut_cfg_v7.log_dynamic_range.clear();
    gb_ut_cfg_v7.fft_enabled.clear();
    gb_ut_cfg_v7.fft_type.clear();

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
int64 UT_LoadConfigData_v7 (fstream &f)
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
   if ((result = ReadField (f, &gb_ut_cfg_v7.scan_lines)) < 0) return RLOG(result);
   if (gb_ut_cfg_v7.scan_lines <= 0) gb_ut_cfg_v7.scan_lines = DEFAULT_SW_SCAN_LINES_TRG;

   // Scan lines view
   if ((result = ReadField (f, &gb_ut_cfg_v7.scan_lines_view)) < 0) return RLOG(result);

   // Trigger source
   if ((result = ReadField (f, &gb_ut_cfg_v7.trigger_source)) < 0) return RLOG(result);
	gb_ut_cfg_v7.trigger_source = 0;

   // Software scan time
   if ((result = ReadField (f, &gb_ut_cfg_v7.scan_time)) < 0) return RLOG(result);

// CANALES VIRTUALES

	// Numero de canales virtuales
   if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);

   gb_ut_cfg_v7.virtual_channel.resize(data_int);
   gb_ut_cfg_v7.virtual_channel.assign(data_int, NULL);

   gb_ut_cfg_v7.log_dynamic_range_enabled.resize(data_int);
   gb_ut_cfg_v7.log_dynamic_range.resize(data_int);
   gb_ut_cfg_v7.fft_enabled.resize(data_int);
   gb_ut_cfg_v7.fft_type.resize(data_int);

    for (i=0; i<gb_ut_cfg_v7.virtual_channel.size(); i++)
    {
        gb_ut_cfg_v7.virtual_channel[i] = new CVirtualChannel(i);

   	    // ID
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.id)) < 0) return RLOG(result);

   	    // Rx Channel
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.rx)) < 0) return RLOG(result);

   	    // Tx Channel
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.tx)) < 0) return RLOG(result);

        // Material
        if ((result = ReadField (f, str, 255)) < 0) return RLOG(result);
        gb_ut_cfg_v7.virtual_channel[i]->material = AnsiString(str);

        // Material Velocity Type
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->material_velocity_type)) < 0) return RLOG(result);

        // Material Velocity
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.material_velocity)) < 0) return RLOG(result);
        if (gb_ut_cfg_v7.virtual_channel[i]->cfg_.material_velocity <= 0) gb_ut_cfg_v7.virtual_channel[i]->cfg_.material_velocity = (float)5.9;

        // PCS
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->pcs)) < 0) return RLOG(result);

   	    // Thickness
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->thickness)) < 0) return RLOG(result);

   	    // Auto Sampling Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);
        gb_ut_cfg_v7.virtual_channel[i]->auto_sampling_frequency = 0;

   	    // Pulso-eco ó Transmisión
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.pe_tr)) < 0) return RLOG(result);

   	    // Filtro RF: Enable
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->fir_enable)) < 0) return RLOG(result);

        // Filtro RF: Low Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->fir_low_frequency)) < 0) return RLOG(result);

   	    // Filtro RF: High Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->fir_high_frequency)) < 0) return RLOG(result);

   	    // Reject
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->reject)) < 0) return RLOG(result);

        // Probe Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->probe_frequency)) < 0) return RLOG(result);

        // Probe Angle
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->probe_angle)) < 0) return RLOG(result);

        // Delay Probe
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->delay_probe)) < 0) return RLOG(result);

   	    // Auto Pulse Width
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

   	    // Rectified wave
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.rectified)) < 0) return RLOG(result);

   	    // Acquisition Mode
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.acq_mode)) < 0) return RLOG(result);

   	    // Logarithmic Representation Enabled
   	    if ((result = ReadField (f, &gb_ut_cfg_v7.log_dynamic_range_enabled[i])) < 0) return RLOG(result);

   	    // Logarithmic Representation Dynamic Range
   	    if ((result = ReadField (f, &gb_ut_cfg_v7.log_dynamic_range[i])) < 0) return RLOG(result);

   	    // FFT Enabled
   	    if ((result = ReadField (f, &gb_ut_cfg_v7.fft_enabled[i])) < 0) return RLOG(result);

   	    // FFT Type
   	    if ((result = ReadField (f, &gb_ut_cfg_v7.fft_type[i])) < 0) return RLOG(result);

   	    // Acquisition Distance (mm)
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->acq_distance)) < 0) return RLOG(result);

   	    // Acquisition Time (us)
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->acq_time)) < 0) return RLOG(result);

   	    // SW Filter Enabled
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->sw_fir_enable)) < 0) return RLOG(result);

   	    // SW Filter Low Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->sw_fir_low_frequency)) < 0) return RLOG(result);

   	    // SW Filter High Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->sw_fir_high_frequency)) < 0) return RLOG(result);

   	    // Gain (dB)
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.gain_db)) < 0) return RLOG(result);

        // Samples Time
        if ((result = ReadField (f, gb_ut_cfg_v7.virtual_channel[i]->samples_time)) < 0) return RLOG(result);

   	    // Auto Sampling Frequency
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->auto_sampling_frequency)) < 0) return RLOG(result);

   	    // Auto Pulse Width
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->auto_pulse_width)) < 0) return RLOG(result);

   	    // Auto RF Filter
        if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->auto_rf_filter)) < 0) return RLOG(result);

// ..... Virtual Channel TGC ...................................................

        if ((result = gb_ut_cfg_v7.virtual_channel[i]->TGC_LoadConfigData(f)) < 0) return ELOG(charEVCH_File,EVCH_File);

        gb_ut_cfg_v7.virtual_channel[i]->LoadTGCOffsetGain(gb_ut_cfg_v7.virtual_channel[i]->cfg_.gain_db);

// ..... SW Gates ..............................................................

        // SW Gates Number
        if ((result = ReadField (f, &data_int)) < 0) return RLOG(result);
        if (data_int != SW_N_GATES) return ELOG(charEUT_FILE,EUT_FILE);

        for (j=0; j<SW_N_GATES; j++)
        {
          	// Enabled
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].enable)) < 0) return RLOG(result);

      	    // Type
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].type)) < 0) return RLOG(result);

      	    // Start
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].start_distance)) < 0) return RLOG(result);

      	    // Width
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].width_distance)) < 0) return RLOG(result);

      	    // Threshold
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].threshold)) < 0) return RLOG(result);

      	    // View Type
            if ((result = ReadField (f, &gb_ut_cfg_v7.virtual_channel[i]->cfg_.sw_gate[j].view_type)) < 0) return RLOG(result);
        }
    }

    // Encoder Number
    if ((result = ReadField (f, &n_encoder)) < 0) return RLOG(result);

    gb_ut_cfg_v7.encoder_sign.resize(n_encoder);
    gb_ut_cfg_v7.encoder_steps_mm.resize(n_encoder);
    gb_ut_cfg_v7.encoder_scan_length.resize(n_encoder);
    gb_ut_cfg_v7.encoder_scan_resolution.resize(n_encoder);
    gb_ut_cfg_v7.encoder_scan_resolution_steps.resize(n_encoder);
    gb_ut_cfg_v7.encoder_index_steps_rev.resize(n_encoder);
    gb_ut_cfg_v7.encoder_index_scan_length.resize(n_encoder);
    gb_ut_cfg_v7.encoder_index_scan_resolution.resize(n_encoder);
    gb_ut_cfg_v7.encoder_index_scan_resolution_steps.resize(n_encoder);

    // Encoder Trigger
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_trigger)) < 0) return RLOG(result);

    // Encoder Auxiliar
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_auxiliar)) < 0) return RLOG(result);

    // Auxiliar Scan Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.auxiliar_scan_enabled)) < 0) return RLOG(result);

    // Encoder Sign
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_sign[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Steps / mm
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_steps_mm[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Length
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Scan Resolution Steps
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Auxiliar Encoder Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.auxiliar_encoder_enabled)) < 0) return RLOG(result);

    // Auxiliar Encoder Type
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_auxiliar_type)) < 0) return RLOG(result);

    // Encoder Index Steps / Revolution
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_index_steps_rev[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Length
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_index_scan_length[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_index_scan_resolution[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Scan Resolution Steps
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_index_scan_resolution_steps[0], n_encoder)) < 0) return RLOG(result);

    // Encoder Index Auxiliar
    if ((result = ReadField (f, &gb_ut_cfg_v7.encoder_index_auxiliar)) < 0) return RLOG(result);

    // Auto Sampling Frequency
    if ((result = ReadField (f, &gb_ut_cfg_v7.gb_auto_sampling_frequency)) < 0) return RLOG(result);
    gb_ut_cfg_v7.gb_auto_sampling_frequency = 0;

    // Auto Pulse Width
    if ((result = ReadField (f, &gb_ut_cfg_v7.gb_auto_pulse_width)) < 0) return RLOG(result);

    // Auto RF Filter
    if ((result = ReadField (f, &gb_ut_cfg_v7.gb_auto_rf_filter)) < 0) return RLOG(result);

    // Global FFT Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.gb_fft_enabled)) < 0) return RLOG(result);

    // Global Logarithmic Representation Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.gb_log_enabled)) < 0) return RLOG(result);

    // File Scan Data Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.file_scan_data_enabled)) < 0) return RLOG(result);

    // File Log Enabled
    if ((result = ReadField (f, &gb_ut_cfg_v7.file_log_enabled)) < 0) return RLOG(result);

    for (i=0; i<n_encoder; i++)
    {
        if (gb_ut_cfg_v7.encoder_steps_mm[i] <= 0) gb_ut_cfg_v7.encoder_steps_mm[i] = 1;
        if (gb_ut_cfg_v7.encoder_scan_length[i] <= 0) gb_ut_cfg_v7.encoder_scan_length[i] = 100;
        if (gb_ut_cfg_v7.encoder_scan_resolution[i] <= 0) gb_ut_cfg_v7.encoder_steps_mm[i] = 1;
        if (gb_ut_cfg_v7.encoder_scan_resolution_steps[i] <= 0) gb_ut_cfg_v7.encoder_steps_mm[i] = 1;
    }

// _____________________________________________________________________________
// ----- Mark File End

    n_bytes = UTCFG_v7_SIZE + 1;
    memset(str, 0, n_bytes);
    if (FS_Read(f, (char*)str, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
    if (strcmp(str,UTCFG_v7) != 0) return ELOG(charEUT_FILE,EUT_FILE);

    n_bytes = sizeof(data);
    if (FS_Read(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charEUT_FILE,EUT_FILE);
    if (data != UTCFG_v7_fCFG) return ELOG(charEUT_FILE,EUT_FILE);
    
    return FS_RDPosition(f);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_LoadXMLFileConfig_v7(char *file)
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
int UT_SaveXMLFileConfig_v7(char *file)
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
   if ((data_int = UT_GetAuxiliarEncoderEnabled()) < 0) { RLOG(data_int); }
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
int UT_SaveXMLFileHWConfig_v7(char *file)
{
int result;

   if (cfg_hw != NULL)
   {
      if ((result = cfg_hw->SaveXMLFileConfig(file)) < 0) return RLOG(result);
   }
   else return ELOG(charEUT_HWConfig, EUT_HWConfig);
   return EUT_NONE;
}
