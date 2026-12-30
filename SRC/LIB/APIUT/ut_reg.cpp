// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>
#include <winsock2.h>
#if defined(_MSC_VER)
   #include<Pathcch.h>
#endif
#include <ws2ipdef.h>
#include <ws2tcpip.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_reg.h"
#include "hwdsc_error_code.h"
#include "ut_error_code.h"
//#include "c_buffer_scan_hw_global.h"
#include "c_buffer_scan_hw_ut.h"
#include "ut_set.h"
#include "ut_get.h"
#include "ut_load.h"
#include "utils.h"
#if !defined(_MSC_VER)
   #include "usc.h"
   #include "uscreg.h"
#endif
#include "hwdsc.h"
#include "hwdsc_protocol.h"
#include "hwdsc_command.h"
#include "hwdsc_comm.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "log.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "hwdsc_comm.h"
#include "Thread_acq.h"
#include "Thread_scan.h"
#include "cfg_hw.h"
#include "ut_statistics.h"
#include "ctimer.h"
#include "ut_info.h"
#include "hwdsc_config.h"
#include "eth_global.h"
#include "ut_alog.h"
#include "eth.h"
#include "Thread_server.h"
#include "mathlib.h"
#include "c_log_file.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

bool gb_memory_data_cube = true;
bool gb_max_ad_value_enabled = false;
int gb_fs_enabled = 0;
vector<CVirtualChannel *> gb_virtual_channel;
int gb_scan_time = 1;
int gb_scan_lines_view = DEFAULT_SW_SCAN_LINES_TRG;
int gb_trigger_source = TRG_SW;
int gb_trigger_source_user = TRG_SW;
int gb_fft_enabled = false;
//int gb_log_enabled = false;
int gb_selected_virtual_channel	= 0;
int gb_save_acq_data = 0;
int gb_save_acq_data_time = 30000;
bool gb_log_acq_encoder = true;
bool gb_log_acq_hw_gate_peak = false;
CTimeout *gb_save_acq_timer = NULL;
FILE *gb_save_acq_peak_file_handle = NULL;
FILE *gb_save_acq_position_file_handle = NULL;
FILE *gb_save_acq_ascan_file_handle = NULL;
FILE *gb_save_acq_clock_file_handle = NULL;
//char gb_save_acq_data_file[255] = "ACQ_DATA.TXT"
int gb_hw_opened = 0;
uint16 gb_buffer_acquisition[SIZE_BUFFER_UDP];
CBufferHW *gb_buffer_hw = NULL;
CBufferAcq *gb_buffer_acq = NULL;

int gb_auxiliar_scan_enabled = 0;
float gb_scan_trigger_resolution = 1;
float gb_scan_trigger_length = 100;
float gb_scan_auxiliar_resolution = 1;
float gb_scan_auxiliar_length = 100;

bool gb_scan_planing_start_left = true;
bool gb_scan_planing_start_up = true;

bool gb_thread_server_log_enabled = false;

vector<float> gb_encoder_index_scan_resolution;
vector<float> gb_encoder_index_scan_length;
vector<int> gb_encoder_index_scan_resolution_steps;
vector<int> gb_encoder_index_steps_rev;
vector<float> gb_encoder_scan_resolution;
vector<float> gb_encoder_scan_length;
vector<int> gb_encoder_scan_resolution_steps;
vector<int> gb_encoder_sign;
vector<int> gb_encoder_steps_mm;
int gb_encoder_trigger = 0;
int gb_encoder_auxiliar = 1;
int gb_encoder_index_auxiliar = 0;
int gb_encoder_auxiliar_type = 0;
int gb_auto_sampling_frequency = 0;
int gb_auto_pulse_width = 1;
int gb_auto_rf_filter = 0;

int gb_acquiring_ = 0;
int gb_start_type_ = 0;
int gb_timeout_sw_run_wait = 3; // seg

int gb_statistics = 0;

int gb_ad_bits = DSC_SIZE_BITS_DATA_ACQ;
int gb_max_signed_signal = Round32((float)pow(2,(float)(DSC_SIZE_BITS_DATA_ACQ - 1))) - 1;
int gb_min_signed_signal = Round32((float)pow(2,(float)(DSC_SIZE_BITS_DATA_ACQ - 1))) * (-1);
int gb_max_unsigned_signal = Round32((float)pow(2,(float)DSC_SIZE_BITS_DATA_ACQ)) - 1;
int gb_min_unsigned_signal = 0;

int gb_image_filter = 5;
bool gb_paused = false;

// _____________________________________________________________________________
// ------ CVirtualChannel class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CVirtualChannel::CVirtualChannel(int ch, AnsiString name)
{
   int i, n_samples, data_int;
   float data_float, acq_time, sampling_frequency;
   char str[255];

   acq_data = NULL;
   buffer_hwut_ = NULL;
   buffer_frame_ = NULL;

   cfg_.id = ch;
   if (name == "")
   {
      sprintf(str, "Virtual Channel %d", ch);
      cfg_.name = AnsiString(str);
   }
   else cfg_.name = name;
   this->acq_data = new CAcqData();
   this->buffer_hwut_ = new CBufferScanHWUT(&cfg_);
   this->buffer_frame_ = new CBufferFrame(&cfg_);

   this->cfg_.material_velocity = (float)UT_DEF_Velocity / (float)1000.;
   this->material_velocity_type = UT_DEF_VelocityType;
   this->material = UT_DEF_Material;
   this->cfg_.rectified = UT_DEF_Rectified;

   // Acquisition Mode
   if ((data_int = UT_GetHWAcqMode(ch)) < 0) this->cfg_.acq_mode = UT_DEF_AcqMode;
   else this->cfg_.acq_mode = data_int;

   // Gain
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
      if ((data_float = DSC_GetGain(ch)) < 0) this->cfg_.gain_db = UT_DEF_Gain;
      else this->cfg_.gain_db = data_float;
#else
      if ((data_float = USC_GetGain(ch)) < 0) this->cfg_.gain_db = UT_DEF_Gain;
      else this->cfg_.gain_db = data_float;
#endif
   }
   else
   {
      if ((data_float = DSC_GetGain(ch)) < 0) this->cfg_.gain_db = UT_DEF_Gain;
      else this->cfg_.gain_db = data_float;
   }

   this->thickness = UT_DEF_Thickness;
   for (i = 0; i < SW_N_GATES; i++)
   {
       this->cfg_.sw_gate[i].rangeList.clear();
       this->cfg_.sw_gate[i].rangeListEnabled = false;
       this->cfg_.sw_gate[i].start_distance = 0;
      this->cfg_.sw_gate[i].start_time = 0;
      this->cfg_.sw_gate[i].start_sample = 0;
      this->cfg_.sw_gate[i].width_distance = 1;
      this->cfg_.sw_gate[i].width_time = 1;
      this->cfg_.sw_gate[i].width_sample = 1;
      this->cfg_.sw_gate[i].threshold = 1;
      this->cfg_.sw_gate[i].threshold_ad = 1;
      this->cfg_.sw_gate[i].enable = false;
      this->cfg_.sw_gate[i].type = 1;
      this->cfg_.sw_gate[i].type_hwn = 1;
      this->cfg_.sw_gate[i].type_hwp = 1;
      this->cfg_.sw_gate[i].type_alog = 1;
      this->cfg_.sw_gate[i].type_rf_vid = 1;
      this->cfg_.sw_gate[i].view_type = 0;
   }
   for (i = 0; i < DSCHW_N_GATES; i++)
   {
       this->cfg_.hw_gate[i].rangeList.clear();
       this->cfg_.hw_gate[i].rangeListEnabled = false;
      this->cfg_.hw_gate[i].start_distance = 0;
      this->cfg_.hw_gate[i].start_time = 0;
      this->cfg_.hw_gate[i].start_sample = 0;
      this->cfg_.hw_gate[i].width_distance = 1;
      this->cfg_.hw_gate[i].width_time = 1;
      this->cfg_.hw_gate[i].width_sample = 1;
      this->cfg_.hw_gate[i].threshold = 1;
      this->cfg_.hw_gate[i].threshold_ad = 1;
      this->cfg_.hw_gate[i].enable = false;
      this->cfg_.hw_gate[i].type = 1;
      this->cfg_.hw_gate[i].type_hwn = 1;
      this->cfg_.hw_gate[i].type_hwp = 1;
      this->cfg_.hw_gate[i].type_alog = 1;
      this->cfg_.hw_gate[i].type_rf_vid = 1;
      this->cfg_.hw_gate[i].view_type = 0;
   }
   this->flg_update_hw = true;

   this->reject = 0;
   this->auto_sampling_frequency = 0;
   this->cfg_.acq_mode = 0;
   this->cfg_.logarithmic_representation = false;
   this->cfg_.pe_tr = 0;

   this->fir_low_frequency = UT_RangeMinRFFilter();
   this->fir_high_frequency = UT_RangeMaxRFFilter();
   this->fir_enable = 0;
   this->cfg_.alog_enabled = false;
   this->cfg_.alog_fir_low_frequency = this->fir_low_frequency;
   this->cfg_.alog_fir_high_frequency = this->fir_high_frequency;
   this->cfg_.alog_fir_enable = 0;
   this->cfg_.down_sampling_frequency = 1;

   this->fir_update = 1;

   this->sw_fir_low_frequency = UT_RangeMinRFFilter();
   this->sw_fir_high_frequency = UT_RangeMaxRFFilter();
   this->sw_fir_enable = 0;
   this->sw_fir_update = 1;

   this->auto_pulse_width = 1;
   this->auto_rf_filter = 0;
   this->probe_frequency = UT_DEF_TRANSDUCER_FREQ;//UT_RangeMaxTransducerFrequency();
   this->probe_angle = 0;
   this->delay_probe = 0;

   // Acquisition Time (us)
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
      if ((n_samples = DSC_GetAScanDataNumber(ch)) < 0) n_samples = UT_DEF_NSamples;
      //      if ((reduction_factor = DSC_GetReductionFactor(ch)) < 0) reduction_factor = 0;
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) sampling_frequency = UT_RangeMaxSamplingFrequency();
      //      if (reduction_factor > 1) // Con el reductor siempre es núemro para de muestras
      //         n_samples = RoundSup(n_samples / (reduction_factor + 1)) * 2;
      acq_time = n_samples / sampling_frequency;
#else
      if ((acq_time = USC_GetAcqTime(ch)) < 0) acq_time = UT_DEF_NSamples;
#endif
   }
   else
   {
      if ((n_samples = DSC_GetAScanDataNumber(ch)) < 0) n_samples = UT_DEF_NSamples;
      //      if ((reduction_factor = DSC_GetReductionFactor(ch)) < 0) reduction_factor = 0;
      if ((sampling_frequency = DSC_GetSamplingFrequency(ch)) < 0) sampling_frequency = UT_RangeMaxSamplingFrequency();
      //      if (reduction_factor > 1) // Con el reductor siempre es núemro para de muestras
      //         n_samples = RoundSup(n_samples / (reduction_factor + 1)) * 2;
      acq_time = n_samples / sampling_frequency;
   }
   this->acq_time = acq_time;

   // Acquisition Distance (mm)
   this->acq_distance = acq_time * this->cfg_.material_velocity;

   // SW Filter Enabled
   sw_fir_enable = 0;

   // SW Filter Low Frequency
   sw_fir_low_frequency = UT_RangeMinRFFilter();

   // SW Filter High Frequency
   sw_fir_high_frequency = UT_RangeMaxRFFilter();

   // TGC Curve
   this->cfg_.tgc_enabled = 0;
   this->cfg_.tgc_type = 0;
   this->cfg_.tgc_sw = new CTGC_SW(UT_RangeMinGain(), UT_RangeMaxGain(), ch);
   this->cfg_.tgc_hw = new CTGC_HW(UT_RangeMinGain(),
      UT_RangeMaxGain(),
      (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
      (float)(DSC_MAX_TGC_TIME_STEP / 1000.),
      (float)(DSC_MIN_TGC_TIME_STEP / 1000.),
      (int)DSC_TGCPoints_Size,
      ch);

   SetAScanAlignmentEnabled(false);
   SetAScanAlignmentThreshold(95);
   SetAScanAlignmentStartDistance(0);
   SetAScanAlignmentEndDistance(30);
   cfg_.update_dsp_scan_data = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CVirtualChannel::~CVirtualChannel()
{
   if (acq_data != NULL) delete acq_data;
   acq_data = NULL;
   if (buffer_hwut_ != NULL) delete buffer_hwut_;
   buffer_hwut_ = NULL;
   if (buffer_frame_ != NULL) delete buffer_frame_;
   buffer_frame_ = NULL;   
   if (cfg_.tgc_hw != NULL) delete cfg_.tgc_hw;
   if (cfg_.tgc_sw != NULL) delete cfg_.tgc_sw;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::OffsetLine(int data)
{
    if (buffer_hwut_ != NULL) buffer_hwut_->OffsetLine(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CVirtualChannel::OffsetLine(void)
{
    if (buffer_hwut_ != NULL) return buffer_hwut_->OffsetLine();
    return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CVirtualChannel::PrintFileConfig(FILE* f)
{
   int j, data_int, n_hw_gates = UT_RangeHWGatesNumber();
   float data_float_1, data_float_2, dynamic_range;

   if (f == NULL) return;

   fprintf(f, "\r\n___________________________________________________________");
   fprintf(f, "\r\n--> Virtual Channel %d (Connector TX: %d - Connector RX: %d)\r\n",
      cfg_.id,
      cfg_.tx,
      cfg_.rx);
   fprintf(f, "\r\n    Linear Amp. Gain:      %.2f dB", cfg_.gain_db);

   data_float_1 = DSC_GetAcqDelay(cfg_.id);
   data_float_2 = UT_TimeToDistance(data_float_1, cfg_.id);
   fprintf(f, "\r\n    Acq. Delay:            %.2f us, %.2f mm", data_float_1, data_float_2);

   data_int = DSC_GetAScanDataNumber(cfg_.id);
   data_float_1 = UT_SamplesToTime_AScan(data_int, cfg_.id);
   data_float_2 = UT_SamplesToDistance_AScan(data_int, cfg_.id);
   fprintf(f, "\r\n    Acq. Range:            %.2f us, %.2f mm (%d samples)", data_float_1, data_float_2, data_int);

   fprintf(f, "\r\n    Material Velocity:     %.0f m/s", cfg_.material_velocity * (float)1000.);
   if (DSC_GetAttenuator(cfg_.id)) fprintf(f, "\r\n    Attenuator:            -20 dB");
   else fprintf(f, "\r\n    Attenuator:            NONE");

   data_int = (cfg_.rectified > 1) ? cfg_.rectified : DSC_GetAcqMode(cfg_.id);
   switch (data_int)
   {
   case 0: fprintf(f, "\r\n    Acq. Mode:             RF"); break;
   case 1: fprintf(f, "\r\n    Acq. Mode:             VIDEO"); break;
   case 2: fprintf(f, "\r\n    Acq. Mode:             Full Rectified"); break;
   case 3: fprintf(f, "\r\n    Acq. Mode:             Half Positive Rectified"); break;
   case 4: fprintf(f, "\r\n    Acq. Mode:             Half Negative Rectified"); break;
   default: fprintf(f, "\r\n    Acq. Mod:             ERROR"); break;
   }

   fprintf(f, "\r\n    Sampling Frequency:    %.2f MHz", DSC_GetSamplingFrequency(cfg_.id));
   fprintf(f, "\r\n    PRF:                   %.2f Hz", DSC_GetPRF());
   fprintf(f, "\r\n    Reduction Factor:      %d", DSC_GetReductionFactor(cfg_.id));

   switch (DSC_GetProcessingType(cfg_.id))
   {
   case 0: fprintf(f, "\r\n    Signal Processing:     NONE"); break;
   case 1: fprintf(f, "\r\n    Signal Processing:     AVERAGE (%d)", DSC_GetProcessingNSignals(1, cfg_.id)); break;
   case 2: fprintf(f, "\r\n    Signal Processing:     EMI (%d)", DSC_GetProcessingNSignals(2, cfg_.id)); break;
   default: fprintf(f, "\r\n    Signal Processing:     ERROR"); break;
   }
   if (cfg_.alog_enabled)
   {
      if (cfg_.alog_fir_enable)
         fprintf(f, "\r\n    (ALOG)HW FIR Filter:         %.2f MHz - %.2f MHz", cfg_.alog_fir_low_frequency, cfg_.alog_fir_high_frequency);
      else fprintf(f, "\r\n    (ALOG)HW FIR Filter:         DISABLED");
   }
   else
   {
      if (fir_enable)
         fprintf(f, "\r\n    HW FIR Filter:         %.2f MHz - %.2f MHz", fir_low_frequency, fir_high_frequency);
      else fprintf(f, "\r\n    HW FIR Filter:         DISABLED");
   }

   if (UT_GetLogarithmicRepresentation(cfg_.id))
   {
      UT_GetLogDynamicRange(&dynamic_range, cfg_.id);
      fprintf(f, "\r\n    SW Logarithmic:        ENABLED (%.1f dB Dynamic Range)", dynamic_range);
   }
   else fprintf(f, "\r\n    SW Logarithmic:        DISABLED");

   if (UT_ALOG_GetEnabled(cfg_.id) == 1)
   {
      UT_GetLogDynamicRange(&dynamic_range, cfg_.id);
      fprintf(f, "\r\n    Logarithmic Amplifier: ENABLED (%.1f dB Dynamic Range)", dynamic_range);
   }
   else fprintf(f, "\r\n    Logarithmic Amplifier: DISABLED");

   if (DSC_GetPulserEnable())
      fprintf(f, "\r\n    Pulser:                %d V, %d ns, %d pulses", DSC_GetPulseAmplitude(), DSC_GetPulseWidth(cfg_.id), DSC_GetPulsesNumber(cfg_.id));
   else fprintf(f, "\r\n    Pulser:                DISABLED");

   for (j = 0; j < n_hw_gates; j++)
   {
      if (DSC_GetGateEnable(j, cfg_.id))
      {
         switch (DSC_GetGateType(j, cfg_.id))
         {
         case 0: fprintf(f, "\r\n    HW Gate %d:             ENABLED (Minimum)", j); break;
         case 1: fprintf(f, "\r\n    HW Gate %d:             ENABLED (Maximum)", j); break;
         case 2: fprintf(f, "\r\n    HW Gate %d:             ENABLED (Positive Edge)", j); break;
         default: fprintf(f, "\r\n    HW Gate %d:             ENABLED (Error Type)", j); break;
         }

         data_int = DSC_GetStartGate(j, cfg_.id);
         data_float_1 = UT_SamplesToDistance_HWGate(data_int, cfg_.id);
         data_float_2 = UT_SamplesToTime_HWGate(data_int, cfg_.id);
         fprintf(f, "\r\n          Start:             %.2f mm, %.2f us, %d sample", data_float_1, data_float_2, data_int);

         data_int = DSC_GetGateWidthSamples(j, cfg_.id);
         data_float_1 = UT_SamplesToDistance_HWGate(data_int, cfg_.id);
         data_float_2 = UT_SamplesToTime_HWGate(data_int, cfg_.id);
         fprintf(f, "\r\n          Width:             %.2f mm, %.2f us, %d sample", UT_GetHWGateWidthDistance(j, cfg_.id), UT_GetHWGateWidthTime(j, cfg_.id), UT_GetHWGateWidthSamples(j, cfg_.id));

         if (UT_GetLogarithmicRepresentation(cfg_.id) || UT_ALOG_GetEnabled(cfg_.id) == 1)
            fprintf(f, "\r\n          Threshold:         %.2f dB, %d AD Value", UT_GetHWGateThresholdValue(j, cfg_.id), UT_GetHWGateThresholdAD(j, cfg_.id));
         else
            fprintf(f, "\r\n          Threshold:         %.2f %%, %d AD Value", UT_GetHWGateThresholdValue(j, cfg_.id), UT_GetHWGateThresholdAD(j, cfg_.id));
      }
      else fprintf(f, "\r\n    HW Gate %d:             DISABLED", j);
   }

   TGCPrintFileConfig(f);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_ut_reg (void)
{
   //gb_fs_enabled = 1;
   gb_scan_time = 1;
   gb_scan_lines_view = DEFAULT_SW_SCAN_LINES_TRG;
   gb_trigger_source = TRG_SW;
   gb_fft_enabled = false;
   //gb_log_enabled = 1;
   gb_selected_virtual_channel	= 0;
   gb_hw_opened = 0;
   if (gb_buffer_hw != NULL) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_buffer_hw = NULL;
   if (gb_buffer_acq != NULL) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_buffer_acq = NULL;
   gb_auxiliar_scan_enabled = 0;
   gb_encoder_trigger = 0;
   gb_encoder_auxiliar = 1;
   gb_encoder_index_auxiliar = 0;
   gb_encoder_auxiliar_type = 0;
   gb_auto_sampling_frequency = 0;
   gb_auto_pulse_width = 1;
   gb_auto_rf_filter = 0;
   gb_acquiring_ = 0;
   gb_start_type_ = 0;
   //gb_timeout_sw_run_wait = 3; // seg   
   //gb_statistics = 0;
   gb_ad_bits = DSC_SIZE_BITS_DATA_ACQ;
   gb_max_signed_signal = Round32((float)pow(2,(float)(DSC_SIZE_BITS_DATA_ACQ - 1))) - 1;
   gb_min_signed_signal = Round32((float)pow(2,(float)(DSC_SIZE_BITS_DATA_ACQ - 1))) * (-1);
   gb_max_unsigned_signal = Round32((float)pow(2,(float)DSC_SIZE_BITS_DATA_ACQ)) - 1;
   gb_min_unsigned_signal = 0;
   if (gb_virtual_channel.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_virtual_channel.clear();

   //if (gb_encoder_index_scan_resolution.size() > 0) 
   //   ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_index_scan_resolution.clear();
   //if (gb_encoder_index_scan_length.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_index_scan_length.clear();
   //if (gb_encoder_index_scan_resolution_steps.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_index_scan_resolution_steps.clear();

   //if (gb_encoder_scan_resolution.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_scan_resolution.clear();
   //if (gb_encoder_scan_length.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_scan_length.clear();
   //if (gb_encoder_scan_resolution_steps.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_scan_resolution_steps.clear();

   //if (gb_encoder_sign.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_sign.clear();
   //if (gb_encoder_steps_mm.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_steps_mm.clear();
   //if (gb_encoder_index_steps_rev.size() > 0) ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
   gb_encoder_index_steps_rev.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables (void)
{
   ResetGlobalVariables_ut_reg();
   ResetGlobalVariables_c_critical_section();
   ResetGlobalVariables_hwdsc_reg();
//   ResetGlobalVariables_log();
   ResetGlobalVariables_cfat();
   ResetGlobalVariables_cfg_hw();
   ResetGlobalVariables_hwdsc_comm();
   //ResetGlobalVariables_c_buffer_scan_dsp();
   ResetGlobalVariables_c_buffer_scan_hw_ut();
}
// -----------------------------------------------------------------------------
/**
 Abre la comunicación con el equipo, inicializa los recursos necesarios para trabajar con
 la librería y carga la configuración por defecto.

 @param[in] ip_address  Dirección IP del equipo.

 @param[in] tcp_port    Puerto de comunicaciones para el canal de control TCP.

 @param[in] udp_port    Puerto de comunicaciones para el canal de datos UDP.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_OpenSys (char *ip_address, int tcp_port, int udp_port)
{
int err_connect, result, i, ch_tx, ch_rx, n_encoder = UT_RangeEncodersNumber();
FILE *f = NULL;
time_t t;
char str[255];
AnsiString file_name;

    //if (gb_msg != NULL)
    //{
    //    delete gb_msg;
    //    gb_msg = NULL;
    //}
    //gb_msg = new CLogMessage();

    UT_CloseSys();
   UT_SetHardwareType(HW_TYPE_DIFRASCOPE);
   CreateStatistics();
   if (gb_log_file_path == "")
   {
      GetCurrentDirectory(255, str);
      gb_log_file_path = AnsiString(str) + "\\";
   }

   UT_InfoLibraryVersion(str, 255);
   LOG_Open(str);
   newLOG_Open(str);
   ResetGlobalVariables();
   if (gb_log_enabled == 1)
   {
      file_name = gb_log_file_path + UT_THREAD_STATUS_FILE;

      if ((f = fopen(file_name.c_str(), "wt")) != NULL)
      {
         time(&t);
         fseek(f, 0, SEEK_END);
         fprintf(f, "\r\n%s Thread Status Information", ctime(&t));
         fprintf(f, "\r\n ----------------------------------------------------------");
      }
      fclose(f);
   }
   err_connect = 0;
   if (cfg_hw == NULL) cfg_hw = new CCFG_HW(".\\");
   if (gb_hw_type == HW_TYPE_ULTRASCOPE) { err_connect = ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
   else
   {
      gb_ad_bits = DSC_SIZE_BITS_DATA_ACQ;
      LOG_Info("\r\nConnecting %s:%d:%d... ", ip_address, tcp_port, udp_port);
      if ((err_connect = HW_OpenSys(ip_address, tcp_port, udp_port)) < 0)
      {
          LOG_Info("Error");
            RLOG(err_connect);
      }
      else LOG_Info("OK");
   
#if defined(_ICSA) || defined(_ICSA_HARDWARE)
      ICSA_SetHardwareConfiguration();
#endif

      if (cfg_hw != NULL)
      {
         if (cfg_hw->GetSystemBandwidth() == HWCFG_Bandwith_LOW_FREQUENCY) UT_SetLowFrequencySystem();
         else if (cfg_hw->GetSystemBandwidth() == HWCFG_Bandwith_STD_FREQUENCY) UT_SetStandardFrequencySystem();
         cfg_hw->SystemConfigFileText();
      }
   }

   gb_encoder_sign.resize(n_encoder);
   gb_encoder_steps_mm.resize(n_encoder);
   gb_encoder_index_steps_rev.resize(n_encoder);
   gb_encoder_scan_resolution.resize(n_encoder);
   gb_encoder_scan_length.resize(n_encoder);
   gb_encoder_scan_resolution_steps.resize(n_encoder);
   gb_encoder_index_scan_resolution.resize(n_encoder);
   gb_encoder_index_scan_length.resize(n_encoder);
   gb_encoder_index_scan_resolution_steps.resize(n_encoder);
   for (i = 0; i < n_encoder; i++)
   {
      gb_encoder_sign[i] = 1;
      gb_encoder_steps_mm[i] = 1;
      gb_encoder_index_steps_rev[i] = 1;
      gb_encoder_scan_resolution[i] = 1;
      gb_encoder_scan_length[i] = 10;
      gb_encoder_scan_resolution_steps[i] = 1;
      gb_encoder_index_scan_resolution[i] = 1;
      gb_encoder_index_scan_length[i] = 10;
      gb_encoder_index_scan_resolution_steps[i] = 1;
   }
   gb_buffer_hw = new CBufferHW(SIZE_BUFFER_SWAP);
   gb_buffer_acq = new CBufferAcq();
   gb_hw_opened = 1;
   UT_DeleteVirtualChannels();
   if (cfg_hw != NULL)
   {
      for (i = 0, ch_rx = -1, ch_tx = -1; i < cfg_hw->GetConnectorsNumber() && (ch_rx < 0 || ch_tx < 0); i++)
      {
         if (ch_tx < 0 && cfg_hw->ChannelIsEmitter(i) == 1) ch_tx = i;
         if (ch_rx < 0 && cfg_hw->ChannelIsReceiver(i) == 1) ch_rx = i;
      }
   }
   else
   {
      ch_tx = 0;
      ch_rx = 0;
   }
   if ((result = UT_AddVirtualChannel("Default", ch_tx, ch_rx, 0)) < 0) { RLOG(result); }

   if (UT_Connected())
   {
      gb_trigger_source_user = TRG_SW;
      if ((result = UT_SetTriggerSource(TRG_SW)) < 0)
      {
         RLOG(result);
      }
      MATH_Init();
      return EUT_NONE;
   }
   else return RLOG(err_connect);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_OpenConnection (char *ip_address, int tcp_port, int udp_port)
{
int result = HW_OpenConnection(ip_address, tcp_port, udp_port);

   if (result < 0) return RLOG(result);
   return RLOG(HW_Reset());
   return 0;
}
// -----------------------------------------------------------------------------
/**
 Comprueba si la conexión con el equipo está establecida.
 
 @return 0 -> No existe comunicación con el equipo.
         1 -> La comunicación con el equipo ha sido establecida correctamente.
*/
// -----------------------------------------------------------------------------
int UT_Connected (void)
{
   if (gb_no_hw) return 1;
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      return USC_Connected();
#endif
   }
   else return DSC_Connected();
}
// -----------------------------------------------------------------------------
/**
 Cierra la comunicación con el equipo y libera los recusros utilizados por la librería.
 
 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_CloseSys (void)
{
	if (gb_hw_opened == 0) return EUT_NONE;
    UT_Stop();
    UT_ServerClose();
    UT_DeleteSys();
    DSC_CloseSys();
    LOG_Close();
    gb_hw_opened = 0;
    winsock_cleanup();
    DeleteStatistics();

    //if (gb_msg != NULL)
    //{
    //    delete gb_msg;
    //    gb_msg = NULL;
    //}
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_CloseConnection (void)
{
   return RLOG(HW_CloseConnection());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteSys(void)
{
	if (gb_buffer_hw != NULL)
   {
   	delete gb_buffer_hw;
      gb_buffer_hw = NULL;
   }
	if (gb_buffer_acq != NULL)
   {
   	delete gb_buffer_acq;
      gb_buffer_acq = NULL;
   }
   UT_DeleteVirtualChannels_CloseSys();
   if (cfg_hw != NULL)
   {
      delete cfg_hw;
      cfg_hw = NULL;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Realiza un disparo e inicia el ciclo de adquisición.

 @param[in] wait  Indica si la función es bloquente.
                  0 -> La función no es bloqueante y no espera a obtener los datos de la adquisición para salir.
                  1 -> La función es bloqueante y espera a obtener los datos de la adquisición para salir.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_Run (int wait)
{
int result, run = 0;
bool fin;
CTimeout *timeout_sw_run = NULL;
bool end_acq = false;
bool timeout_flag = false;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
      if (gb_process_acq == NULL)
      {
         // --- Modo secuencial
         if ((result = UT_Acquire()) < 0) {return RLOG(result);}
         // --- Modo secuencial
      }
   }
   else
   {
      if (gb_trigger_source == TRG_SW || gb_trigger_source == TRG_SCAN_SW)
      {
         if ((run = DSC_Run(wait)) < 0) return RLOG(run);
      }
      if (gb_process_acq == NULL)
      {
         if (wait)
         {
            if ((timeout_sw_run = new CTimeout (   (double)gb_timeout_sw_run_wait * (double)1000.,
                                                   MILISECONDS)) == NULL)
            {
               if ((result = UT_Acquire()) < 0) {RLOG(result); fin = true;}
            }
            else
            {
               timeout_sw_run->Start();

               fin = false;
               while (!fin)
               {
                  if ((result = UT_Acquire()) < 0) {RLOG(result); fin = true;}
                  if (result != 0) fin = end_acq = true;
                  else if (end_acq) fin = true;
                  else
                  {
                     if (timeout_sw_run->Timeout())
                        {timeout_flag = fin = true;}
                  }
               }
               delete timeout_sw_run;
            }
         }
         else
         {
            if ((result = UT_Acquire()) < 0) {RLOG(result); fin = true;}
         }
      }
   }
	return run;
}
// -----------------------------------------------------------------------------
/**
 Realiza un disparo e inicia el ciclo de adquisición.

 @param[in] wait  Indica si la función es bloquente.
                  0 -> La función no es bloqueante y no espera a obtener los datos de la adquisición para salir.
                  1 -> La función es bloqueante y espera a obtener los datos de la adquisición para salir.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_Trigger (void)
{
int result;
CTimeout* timeout = NULL;

   gb_acq_stoped = false;
   if (!gb_hw_updated) DSC_PRG();

   if (gb_process_acq_scan == NULL)
   {
      gb_process_acq_scan_type = Thread_AcqScan_SCAN;
      gb_process_acq_scan = new TThread_AcqScan(true, gb_process_acq_scan_type);
      gb_process_acq_scan->Priority = tpNormal; // set the priority lower than normal
   //      if (gb_process_acq_scan != NULL) gb_process_acq_scan->Priority = tpHighest; // set the priority lower than normal
        //if (gb_process_acq_scan != NULL) gb_process_acq_scan->Priority = tpTimeCritical; // set the priority lower than normal
      gb_process_acq_scan->Resume(); // now start the thread running
   }
   else BufHWUT_UpdateMemoryResize();

   if ((result = UT_Run(1)) < 0) return RLOG(result);
   gb_acq_stoped = true;

	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Crea un nuevo canal virtual.

 @param[in] tx    Identificador del canal de ultrasonido (conector) por el
						que se emite la señal de excitación del pulser.
						Rango -> [0 .. (Nº de canales UT del equipo - 1)]
						Ver \c UT_InfoUTChannelsNumber().

 @param[in] rx    Identificador del canal de ultrasonido (conector) por el
						que se recibe la señal ultrasónica.
						Rango -> [0 .. (Nº de canales UT del equipo - 1)]
						Ver \c UT_InfoUTChannelsNumber().

 @param[in] pcs   (mm) Distancia entre los transductores cuando el canal es TOFD.
						Si no es un canal TOFD, este parámetro debe ser 0.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_AddVirtualChannel (char *name, int tx, int rx, int pe_tr)
{
CVirtualChannel *aux = NULL;
int result, ch;
int start = UT_Acquiring();
int n_ut_channels = UT_InfoUTChannelsNumber();
int n_ch_max = cfg_hw->GetChannelsNumber();

	if (tx < 0 || tx > n_ut_channels) return ELOG(charEUT_CH, EUT_CH);
	if (rx < 0 || rx > n_ut_channels) return ELOG(charEUT_CH, EUT_CH);

	UT_StopAcquisitionProcess();

   ch = (int)gb_virtual_channel.size();
   aux = new CVirtualChannel(ch, AnsiString(name));

   aux->cfg_.tx = tx;//-1;
   aux->cfg_.rx = rx;//-1;
   if (aux->cfg_.tx < 0) aux->cfg_.tx = 0;
   if (aux->cfg_.rx < 0) aux->cfg_.rx = 0;
   if (aux->cfg_.tx >= n_ch_max) aux->cfg_.tx = n_ch_max - 1;
   if (aux->cfg_.rx >= n_ch_max) aux->cfg_.rx = n_ch_max - 1;
   aux->pcs = 0;

   aux->cfg_.pe_tr = pe_tr;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
     return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
     USC_LoadReceive(aux->cfg_.pe_tr); // (0) Pulso-eco, (1) Transmisión
#endif
   }
   aux->sw_gain = 1;

	gb_virtual_channel.push_back(aux);

   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
   {
      if (ch < hw_ch.size())
      {
         hw_ch[ch]->LoadDefaultConfig();
         if ((result = UT_LoadHWVirtualChannels()) < 0)
         {
            delete aux;
            return RLOG(result);
         }
      }
      else
      {
         delete aux;
         return ELOG(charEUT_CH, EUT_CH);
      }
   }

   GetSamplesIncrement(ch);

   UT_SetHWRFFilterEnable(0,ch);

   //UT_MemoryResize();

   if ((result = UT_PRG(0)) < 0) return RLOG(result);
   if (start) UT_Start();//-1);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteVirtualChannels_CloseSys (void)
{
int result;
int start = UT_Acquiring();

   UT_StopAcquisitionProcess();
	while (gb_virtual_channel.size() > 0)
   {
   	if ((result = UT_DeleteVirtualChannel_CloseSys(0)) < 0)
      	return RLOG(result);
   }
   gb_virtual_channel.clear();
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteVirtualChannels (void)
{
int result;
int start = UT_Acquiring();

   UT_StopAcquisitionProcess();
	while (gb_virtual_channel.size() > 0)
   {
   	if ((result = UT_DeleteVirtualChannel(0)) < 0)
      	return RLOG(result);
   }
   gb_virtual_channel.clear();
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteLastVirtualChannel (void)
{
int result;
int start = UT_Acquiring();
int ch = (int)gb_virtual_channel.size() - 1;

   UT_StopAcquisitionProcess();
	if (ch > 0)
   {
	   if (gb_virtual_channel[ch] != NULL) delete gb_virtual_channel[ch];
      gb_virtual_channel[ch] = NULL;
	   gb_virtual_channel.erase(gb_virtual_channel.begin() + ch); //&gb_virtual_channel[ch]
      if ((result = UT_LoadHWVirtualChannels()) < 0)
   	   return RLOG(result);
      return RLOG(UT_PRG());
   }
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Elimina un canal virtual.

 @param[in] ch    Identificador del canal virtual que se desea eliminar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_DeleteVirtualChannel_CloseSys (int ch)
{
int result = EUT_NONE;

	if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH,EUT_CH);
	if (gb_virtual_channel[ch] != NULL) delete gb_virtual_channel[ch];
   gb_virtual_channel[ch] = NULL;
	gb_virtual_channel.erase(gb_virtual_channel.begin() + ch);//&gb_virtual_channel[ch]
   return result;
}
// -----------------------------------------------------------------------------
/**
 Elimina un canal virtual.

 @param[in] ch    Identificador del canal virtual que se desea eliminar.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_DeleteVirtualChannel (int ch)
{
int i, n_ch, result = EUT_NONE;

   if (gb_virtual_channel.size() == 1) return EUT_NONE;
   if (ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH,EUT_CH);
   n_ch = (int)gb_virtual_channel.size();
	if (gb_virtual_channel[ch] != NULL) delete gb_virtual_channel[ch];
   gb_virtual_channel[ch] = NULL;
	gb_virtual_channel.erase(gb_virtual_channel.begin() + ch);
   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL) gb_virtual_channel[i]->cfg_.id = i;
   }

   for (i = ch; i < n_ch - 1; i++)
   {
      hw_ch[i]->CopyRegisters(hw_ch[i+1]);
      hw_ch[i]->Update();
   }

   if ((result = UT_LoadHWVirtualChannels()) < 0) return RLOG(result);
   if ((result = UT_PRG()) < 0) return RLOG(result);
   for (i=0; i< gb_virtual_channel.size(); i++) GetSamplesIncrement(i);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_DeleteVirtualChannelName(char* name)
{
   int result, i, idx = -1;

   if (gb_virtual_channel.size() == 1) return EUT_NONE;
   for (i = 0; idx < 0 && i < gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && strcmp(name, gb_virtual_channel[i]->cfg_.name.c_str()) == 0)
         idx = i;
   }
   if (idx >= 0)
   {
      if ((result = UT_DeleteVirtualChannel(idx)) < 0) return RLOG(result);
      //if (gb_virtual_channel[idx] != NULL) delete gb_virtual_channel[idx];
      //gb_virtual_channel[idx] = NULL;
      //gb_virtual_channel.erase(gb_virtual_channel.begin() + idx);

      //for (i = 0; i < gb_virtual_channel.size(); i++) gb_virtual_channel[i]->cfg_.id = i;
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ClearMemory(void)
{
int i, j, result;
bool acq_looked = true, scan_locked = true;
CTimeout *timeout = new CTimeout(3000, MILISECONDS);

try
{
   if (gb_process_acq_scan != NULL) scan_locked = gb_process_acq_scan->Locked(true);
   if (gb_process_acq != NULL) acq_looked = gb_process_acq->Locked(true);
   if (timeout != NULL)
   {
      if (!scan_locked && gb_process_acq_scan != NULL)
      {
         timeout->Start();
         while (!timeout->Timeout() && gb_process_acq_scan->Locked());
      }
      if (!acq_looked && gb_process_acq != NULL)
      {
         timeout->Start();
         while (!timeout->Timeout() && gb_process_acq->Locked());
      }
   }

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      if (gb_process_acq_scan != NULL) gb_process_acq_scan->Locked(false);
      if (gb_process_acq != NULL) gb_process_acq->Locked(false);
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      USC_ClearMem();
#endif
   }
   else
   {
      if ((result = DSC_ClearMemory()) < 0) {return RLOG(result);}
      timeout->Start();
	   while (HW_RDAcquisitionData(gb_buffer_acquisition, SIZE_BUFFER_UDP, true, true) > 0 && !timeout->Timeout());
   }

   if (gb_buffer_hw != NULL) gb_buffer_hw->Clear_AcquisitionBuffer();
   BufHWUT_Clear();

   if (gb_process_acq_scan != NULL)
   {
      gb_process_acq_scan->ResetAcquisitionsCounter();
      gb_process_acq_scan->Locked(false);
   }
   if (gb_process_acq != NULL) gb_process_acq->Locked(false);

   if (gb_log_acq_encoder)
   {
      for (i=0; i<gb_virtual_channel.size(); i++)
      {
         if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->acq_data != NULL)
         {
            //for (j=0; j<gb_virtual_channel[i]->acq_data->encoder_scan.size(); j++)
            {
               gb_virtual_channel[i]->acq_data->encoder_scan.clear();
            }
         }
      }
   }
   if (gb_log_acq_hw_gate_peak)
   {
      for (i=0; i<gb_virtual_channel.size(); i++)
      {
         if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->acq_data != NULL)
         {
            for (j=0; j<gb_virtual_channel[i]->acq_data->hw_gate_peak_scan.size(); j++)
            {
               gb_virtual_channel[i]->acq_data->hw_gate_peak_scan[j].clear();
            }
         }
      }
   }
   for (i = 0; i < gb_virtual_channel.size(); i++)
   {
       if (gb_virtual_channel[i] != NULL)
       {
           if (gb_virtual_channel[i]->buffer_frame_ != NULL) gb_virtual_channel[i]->buffer_frame_->Clear();
           if (gb_virtual_channel[i]->buffer_hwut_ != NULL) gb_virtual_channel[i]->buffer_hwut_->Clear();
       }
   }
}
__finally
{
   if (timeout != NULL) delete timeout;
}
   return EUT_NONE;
}
/* -----------------------------------------------------------------------------
   ST_SetGain
   ==========
 Descripcion:
   Lee el valor del registro RCO_TEST correspondiente al flag que indica si
   se utiliza la señal de test o no

 Parametros:
   parametro 1:
   parametro 2:

 Devuelve: (Ver codigos de error en 'ut_err.h')

 Dependencias:
   -------------------------------------------------------------------------- */
int UT_PRG (int check_update)
{
int i, result, n_data, n_ch, img_size, offset_alignment;

	if ((n_ch = UT_GetVirtualChannelsNumber()) < 0) return RLOG(n_ch);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_PRG()) < 0) return RLOG(result);
#endif
   }
   else
   {
      if ((result = DSC_PRG(check_update)) < 0) return RLOG(result);
   }
//   UT_ClearMemory();
	if (gb_buffer_hw != NULL)
   {
      gb_buffer_hw->OffsetAlignmentResize(n_ch);
      for (i=img_size=0; i<n_ch; i++)
      {
         if ((n_data = UT_GetAScanDataNumber(i)) < 0)	return RLOG(result);
         n_data += gb_buffer_hw->GetSizeHeader();

         if (gb_hw_type == HW_TYPE_DIFRASCOPE)
            offset_alignment = (n_data % 8) ? (n_data / 8 + 1) * 8 - n_data : 0;
         else offset_alignment = 0;
         gb_buffer_hw->OffsetAlignment(offset_alignment, i);
         img_size += (offset_alignment + n_data);
         gb_buffer_hw->channel_size_alignment_[i] = (offset_alignment + n_data);
      }
      gb_buffer_hw->ImageSize(img_size);
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_Acquiring (void)
{
   int result = 0;

   if (gb_process_acq == NULL && gb_process_acq_scan == NULL) result = 0;
   else if (gb_process_acq != NULL && gb_process_acq_scan != NULL)
   {
      if ((result = gb_process_acq_scan->GetError()) == 0)
      {
         if ((result = gb_process_acq->GetError()) == 0) result = 1;
         else UT_Stop();
      }
      else UT_Stop();
   }
   if (gb_process_acq == NULL && gb_process_acq_scan != NULL)
   {
      if ((result = gb_process_acq_scan->GetError()) >= 0) result = ELOG(charEUT_NO_ACQUIRING, EUT_NO_ACQUIRING);
      UT_Stop();
   }
   else if (gb_process_acq != NULL && gb_process_acq_scan == NULL)
   {
      if ((result = gb_process_acq->GetError()) >= 0) result = ELOG(charEUT_NO_ACQUIRING, EUT_NO_ACQUIRING);
      UT_Stop();
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_ScanThreadRunning(void)
{
    bool result = false;

    if (gb_process_acq_scan != NULL) result = gb_process_acq_scan->GetStatus() == ST_ThreadAcqScan_Running;
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_AcquireLocked(bool data)
{
    if (gb_process_acq_scan != NULL) gb_process_acq_scan->Locked(data);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartMode(int mode, int auxiliary_start_index)
{
   int result;

   gb_process_acq_scan_type = mode;
   if ((result = UT_StartAcquisition(auxiliary_start_index)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_Start (void)
{
    int result;

	if ((result = UT_StartAcquisition()) < 0) return RLOG(result); 
    return EUT_NONE;
//int result, trigger_source;
//
//    gb_trg_error_prf = 0;
//    gb_trg_error_no_armed = 0;
//    gb_trg_error_no_memory = 0;
//
//    DSC_PRG();
//   gb_acq_stoped = false;
//   UT_StopAcquisitionProcess();
//   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
//   {
//      if (!DSC_Connected())
//      {
//      	if ((result = HW_OpenConnection(gb_ip_address, gb_tcp_port, gb_udp_port)) < 0)
//            return RLOG(result);
//         if ((result = UT_PRG(0)) < 0) return RLOG(result);
//      }
//   }
//   trigger_source = gb_trigger_source_user;
//
//   if (gb_hw_type == HW_TYPE_DIFRASCOPE) DSC_SetAllEncoderZero();
//   switch(trigger_source)
//   {
//   case TRG_SCAN_SW:
//      gb_process_acq = new TThread_Acq(true, gb_scan_time);
//      break;
//   case TRG_SCAN_EXT:
//   case TRG_SCAN_PRF:
//      gb_process_acq = new TThread_Acq(true);
//      break;
//   case TRG_SW:
//      if (gb_hw_type == HW_TYPE_DIFRASCOPE)
//         gb_process_acq = new TThread_Acq(true, gb_scan_time);
//      break;
//   case TRG_SCAN_ENC:
//      UT_SetAllEncoderZero();
//      if ((result = UT_SetEncoderTrigger(gb_encoder_trigger)) < 0) return RLOG(result);
//      gb_process_acq = new TThread_Acq(true);
//      break;
//   default: return ELOG(charEUT_TRIG_SRC, EUT_TRIG_SRC); break;
//   }
//   if (gb_process_acq == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
//   if (gb_process_acq->GetError() < 0) return RLOG(gb_process_acq->GetError());
//
//   gb_process_acq->Priority = tpNormal; // set the priority lower than normal
//   gb_process_acq->Resume(); // now start the thread running
//   if (gb_process_acq->GetError() < 0) return RLOG(gb_process_acq->GetError());
//
//	gb_process_acq_scan = new TThread_AcqScan(true, gb_process_acq_scan_type);
//   if (gb_process_acq_scan == NULL) 
//   {
//      UT_Stop();  
//      return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
//   }
//   if (gb_process_acq_scan->GetError() < 0) 
//   {
//      UT_Stop();
//      return RLOG(gb_process_acq_scan->GetError());
//   }
//
//   gb_process_acq_scan->Priority = tpNormal; // set the priority lower than normal
//	gb_process_acq_scan->Resume(); // now start the thread running
//   if (gb_process_acq_scan->GetError() < 0)
//   {
//      UT_Stop();
//      return RLOG(gb_process_acq_scan->GetError());
//   }
//   gb_acquiring_ = 1;
//
//   CTimeout *timeout = NULL;
//   if ((timeout = new CTimeout(300, MILISECONDS)) != NULL)
//   {
//      timeout->Start();
//      while (gb_process_acq_scan->GetStatus() != ST_ThreadAcqScan_Running && !timeout->Timeout());
//      timeout->Start();
//      while (gb_process_acq->GetStatus() != ST_ThreadAcq_Running && !timeout->Timeout());
//   }
//   if (timeout != NULL) delete timeout;
//
//   //STAT_Reset();
//
//   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
//   {
//#if defined(_MSC_VER)
//     return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
//#else
//     switch(trigger_source)
//	  {
//	  case 2: trigger_source = 3; break; // Disparo por PRF
//	  case 3: trigger_source = 2; break; // Disparo por Encoder
//	  }
//	  if ((result = USC_SetTrigSource(trigger_source)) < 0)
//		 return RLOG(result);
//#endif
//   }
//   else
//   {
//	  if ((result = DSC_SetTriggerSource(trigger_source)) < 0)
//		 return RLOG(result);
//   }
//   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
static int UT_StartAcquisitionLegacy(int auxiliary_start_index);
#if defined(_MSC_VER)
/* Windows/MSVC acquisition startup. Legacy UltraScope/Borland path is retained. */
static int UT_StartupStopWorkers(void)
{
    HANDLE acq=NULL,scan=NULL;
    if (gb_process_acq_scan!=NULL) {
        gb_process_acq_scan->Terminate();
        scan=gb_process_acq_scan->thread_handle_;
        if (scan!=NULL) ResumeThread(scan); /* also releases never-started workers */
    }
    if (gb_process_acq!=NULL) {
        gb_process_acq->Terminate();
        acq=gb_process_acq->thread_handle_;
        if (acq!=NULL) ResumeThread(acq);
    }
    /* Never delete a worker whose thread has not exited. Retain both pointers
     * on timeout, so a later retry can join them without a use-after-free. */
    if ((scan!=NULL && WaitForSingleObject(scan,10000)!=WAIT_OBJECT_0) ||
        (acq!=NULL && WaitForSingleObject(acq,10000)!=WAIT_OBJECT_0))
        return ELOG("STARTUP: workers did not stop",EHW_Timeout);
    if (gb_process_acq_scan!=NULL) { delete gb_process_acq_scan; gb_process_acq_scan=NULL; }
    if (gb_process_acq!=NULL) { delete gb_process_acq; gb_process_acq=NULL; }
    if (scan!=NULL) CloseHandle(scan);
    if (acq!=NULL) CloseHandle(acq);
    return EUT_NONE;
}

static int UT_StartupWaitReady(bool scan)
{
    DWORD started=GetTickCount();
    do {
        HANDLE h=scan ? gb_process_acq_scan->thread_handle_ : gb_process_acq->thread_handle_;
        int error=scan ? gb_process_acq_scan->GetError() : gb_process_acq->GetError();
        if (error<0) return RLOG(error);
        if (h==NULL || WaitForSingleObject(h,0)!=WAIT_TIMEOUT)
            return ELOG("STARTUP: worker exited during preparation",EUT_ThreadResume);
        if (scan ? gb_process_acq_scan->StartupReady() : gb_process_acq->StartupReady())
            return EUT_NONE;
        Sleep(1);
    } while ((DWORD)(GetTickCount()-started)<15000);
    return ELOG("STARTUP: preparation timed out",EHW_Timeout);
}

static int UT_StartAcquisitionDsc(int auxiliary_start_index)
{
    int result=EUT_NONE, trigger_source=gb_trigger_source_user;
    if ((result=DSC_StartupBegin())<0) return RLOG(result);
    gb_trg_error_prf=gb_trg_error_no_armed=gb_trg_error_no_memory=0;
    gb_acquiring_=0;
    if (!DSC_Connected() && !gb_no_hw) {
        if ((result=HW_OpenConnection(gb_ip_address,gb_tcp_port,gb_udp_port))<0) goto failed;
    }
    if ((result=DSC_StartupForceOff())<0) goto failed;
    if ((result=UT_StartupStopWorkers())<0) goto failed;
    gb_acq_stoped=false;
    if ((result=DSC_PRG())<0) goto failed;
    if ((result=DSC_SetAllEncoderZero())<0) goto failed;
    switch (trigger_source) {
    case TRG_SCAN_SW:
        gb_process_acq=new TThread_Acq(true,gb_scan_time); break;
    case TRG_SCAN_EXT:
    case TRG_SCAN_PRF:
        gb_process_acq=new TThread_Acq(true); break;
    case TRG_SW:
        gb_process_acq=new TThread_Acq(true,gb_scan_time); break;
    case TRG_SCAN_ENC:
        if ((result=UT_SetAllEncoderZero())<0) goto failed;
        if ((result=UT_SetEncoderTrigger(gb_encoder_trigger))<0) goto failed;
        gb_process_acq=new TThread_Acq(true); break;
    default:
        result=ELOG(charEUT_TRIG_SRC,EUT_TRIG_SRC); goto failed;
    }
    if (gb_process_acq==NULL) { result=EUT_NULLPointer; goto failed; }
    if ((result=gb_process_acq->GetError())<0) goto failed;
    gb_process_acq->Priority=tpNormal;
    if ((result=gb_process_acq->Resume())<0) goto failed;
    if ((result=UT_StartupWaitReady(false))<0) goto failed;
    /* Acquisition buffer initialization has finished, but it cannot Acquire()
     * yet. Scan preparation may now resize/clear the shared buffers safely. */
    gb_process_acq_scan=new TThread_AcqScan(true,gb_process_acq_scan_type,auxiliary_start_index);
    if (gb_process_acq_scan==NULL) { result=EUT_NULLPointer; goto failed; }
    if ((result=gb_process_acq_scan->GetError())<0) goto failed;
    gb_process_acq_scan->Priority=tpNormal;
    if ((result=gb_process_acq_scan->Resume())<0) goto failed;
    if ((result=UT_StartupWaitReady(true))<0) goto failed;
    /* All worker initialization and confirmed DDR cleanup is now finished.
     * Both workers remain behind the gate until the final configuration has
     * completed its own confirmed cleanup and restored the requested source. */
    if ((result=DSC_StartupCommit())<0) goto failed;
    if ((result=DSC_SetTriggerSource(trigger_source))<0) goto failed;
    gb_acquiring_=1;
    if ((result=DSC_StartupRelease())<0) goto failed;
    return EUT_NONE;
failed:
    DSC_StartupFail();
    DSC_StartupForceOff(); /* best effort if transport itself failed */
    UT_StartupStopWorkers(); /* does not free live workers */
    gb_acquiring_=0;
    gb_acq_stoped=true;
    DSC_StartupEndFailure();
    return RLOG(result);
}

static int UT_StopAcquisitionProcessDsc(void)
{
    int result=DSC_StartupEnterStop();
    if (result<0) return RLOG(result);
    int off=DSC_StartupForceOff();
    result=UT_StartupStopWorkers();
    gb_acquiring_=0;
    DSC_StartupLeaveStop(result>=0 && off>=0);
    return RLOG(result<0 ? result : off);
}

#endif

int UT_StartAcquisition(int auxiliary_start_index)
{
#if defined(_MSC_VER)
    if (gb_hw_type == HW_TYPE_DIFRASCOPE)
        return UT_StartAcquisitionDsc(auxiliary_start_index);
#endif
    return UT_StartAcquisitionLegacy(auxiliary_start_index);
}

static int UT_StartAcquisitionLegacy(int auxiliary_start_index)
{
    int result, trigger_source;

    gb_trg_error_prf = 0;
    gb_trg_error_no_armed = 0;
    gb_trg_error_no_memory = 0;

    DSC_PRG();
    gb_acq_stoped = false;
    UT_StopAcquisitionProcess();
    if (gb_hw_type == HW_TYPE_DIFRASCOPE)
    {
        if (!DSC_Connected())
        {
            if ((result = HW_OpenConnection(gb_ip_address, gb_tcp_port, gb_udp_port)) < 0)
                return RLOG(result);
            if ((result = UT_PRG(0)) < 0) return RLOG(result);
        }
    }
    trigger_source = gb_trigger_source_user;

    if (gb_hw_type == HW_TYPE_DIFRASCOPE) DSC_SetAllEncoderZero();
    switch (trigger_source)
    {
    case TRG_SCAN_SW:
        gb_process_acq = new TThread_Acq(true, gb_scan_time);
        break;
    case TRG_SCAN_EXT:
    case TRG_SCAN_PRF:
        gb_process_acq = new TThread_Acq(true);
        break;
    case TRG_SW:
        if (gb_hw_type == HW_TYPE_DIFRASCOPE)
            gb_process_acq = new TThread_Acq(true, gb_scan_time);
        break;
    case TRG_SCAN_ENC:
        UT_SetAllEncoderZero();
        if ((result = UT_SetEncoderTrigger(gb_encoder_trigger)) < 0) return RLOG(result);
        gb_process_acq = new TThread_Acq(true);
        break;
    default: return ELOG(charEUT_TRIG_SRC, EUT_TRIG_SRC); break;
    }
    if (gb_process_acq == NULL) return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
    if (gb_process_acq->GetError() < 0) return RLOG(gb_process_acq->GetError());

    gb_process_acq->Priority = tpNormal; // set the priority lower than normal
    gb_process_acq->Resume(); // now start the thread running
    if (gb_process_acq->GetError() < 0) return RLOG(gb_process_acq->GetError());

    gb_process_acq_scan = new TThread_AcqScan(true, gb_process_acq_scan_type, auxiliary_start_index);
    if (gb_process_acq_scan == NULL)
    {
        UT_Stop();
        return ELOG(charEUT_NULLPointer, EUT_NULLPointer);
    }
    if (gb_process_acq_scan->GetError() < 0)
    {
        UT_Stop();
        return RLOG(gb_process_acq_scan->GetError());
    }

    gb_process_acq_scan->Priority = tpNormal; // set the priority lower than normal
    gb_process_acq_scan->Resume(); // now start the thread running
    if (gb_process_acq_scan->GetError() < 0)
    {
        UT_Stop();
        return RLOG(gb_process_acq_scan->GetError());
    }
    gb_acquiring_ = 1;

    CTimeout* timeout = NULL;
    if ((timeout = new CTimeout(300, MILISECONDS)) != NULL)
    {
        timeout->Start();
        while (gb_process_acq_scan->GetStatus() != ST_ThreadAcqScan_Running && !timeout->Timeout());
        timeout->Start();
        while (gb_process_acq->GetStatus() != ST_ThreadAcq_Running && !timeout->Timeout());
    }
    if (timeout != NULL) delete timeout;

    //STAT_Reset();

    if (gb_hw_type == HW_TYPE_ULTRASCOPE)
    {
#if defined(_MSC_VER)
        return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
        switch (trigger_source)
        {
        case 2: trigger_source = 3; break; // Disparo por PRF
        case 3: trigger_source = 2; break; // Disparo por Encoder
        }
        if ((result = USC_SetTrigSource(trigger_source)) < 0)
            return RLOG(result);
#endif
    }
    else
    {
        if ((result = DSC_SetTriggerSource(trigger_source)) < 0)
            return RLOG(result);
    }
    return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_StartPRF(void)
{
   int result;

   gb_trigger_source_user = TRG_SCAN_PRF;
   gb_process_acq_scan_type = Thread_AcqScan_ACQUIRE;
   if ((result = UT_SetTriggerSource(TRG_SCAN_PRF)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_StartExternalTrigger(void)
{
   int result;

   gb_trigger_source_user = TRG_SCAN_EXT;
   gb_process_acq_scan_type = Thread_AcqScan_ACQUIRE;
   if ((result = UT_SetTriggerSource(TRG_SCAN_EXT)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_ACQ_StartEncoder(int id_encoder)
{
   int result;

   gb_trigger_source_user = TRG_SCAN_EXT;
   gb_process_acq_scan_type = Thread_AcqScan_ACQUIRE;
   if ((result = UT_SetEncoderTrigger(id_encoder)) < 0) return RLOG(result);
   if ((result = UT_SetTriggerSource(TRG_SCAN_ENC)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartEncoderScan (int id_encoder)
{
int result;

#if defined(_ICSA)
   UT_SetFileScanDataEnabled(0);
   BufHWUT_SelectAcquisitionData_HWGate(false);
   BufDSP_SelectAcquisitionData_SWGate (false);
#endif
   if ((result = UT_SetEncoderTrigger(id_encoder)) < 0) return RLOG(result);
//	if ((result = UT_SetScanResolutionTrigger(resolution)) < 0) return RLOG(result);
   gb_trigger_source_user = TRG_SCAN_ENC;
   gb_process_acq_scan_type = Thread_AcqScan_SCAN;
   if ((result = UT_SetTriggerSource(TRG_SCAN_ENC)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartExternalTriggerScan (void)
{
int result;

#if defined(_ICSA)
   UT_SetFileScanDataEnabled(0);
   BufHWUT_SelectAcquisitionData_HWGate(false);
   BufDSP_SelectAcquisitionData_SWGate (false);
#endif
   gb_trigger_source_user = TRG_SCAN_EXT;
   gb_process_acq_scan_type = Thread_AcqScan_SCAN;
   if ((result = UT_SetTriggerSource(TRG_SCAN_EXT)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartPRFScan (void)
{
int result;

#if defined(_ICSA)
   UT_SetFileScanDataEnabled(0);
   BufHWUT_SelectAcquisitionData_HWGate(false);
   BufDSP_SelectAcquisitionData_SWGate (false);
#endif
   gb_trigger_source_user = TRG_SCAN_PRF;
   gb_process_acq_scan_type = Thread_AcqScan_SCAN;
   if ((result = UT_SetTriggerSource(TRG_SCAN_PRF)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartSwPRFScan (int freq_hz)
{
int result;

#if defined(_ICSA)
   UT_SetFileScanDataEnabled(0);
   //BufHWUT_SelectAcquisitionData_HWGate(false);
   BufDSP_SelectAcquisitionData_SWGate (false);
#endif
   if ((result = UT_SetSwPRF(freq_hz)) < 0) return RLOG(result);
   gb_trigger_source_user = TRG_SCAN_SW;
   gb_process_acq_scan_type = Thread_AcqScan_SCAN;
   if ((result = UT_SetTriggerSource(TRG_SCAN_SW)) < 0) return RLOG(result);
   if ((result = UT_Start()) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StartSoftwareTrigger (void)
{
int result;

   gb_trigger_source_user = TRG_SW;
   gb_process_acq_scan_type = Thread_AcqScan_SCAN;
   if ((result = UT_SetTriggerSource(TRG_SW)) < 0) return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_StopAcquisitionProcess (void)
{
#if defined(_MSC_VER)
   if (gb_hw_type == HW_TYPE_DIFRASCOPE) return UT_StopAcquisitionProcessDsc();
#endif
CTimeout *timeout = NULL;
int result;

//   if (gb_acquiring_ == 0) return EUT_NONE;
	if (gb_process_acq_scan != NULL)
   {
     gb_process_acq_scan->Terminate();
     gb_process_acq_scan->WaitFor();
     timeout = new CTimeout (3000, MILISECONDS);
     timeout->Start();
     while (!gb_process_acq_scan->End() && !timeout->Timeout());
     delete timeout;
     delete gb_process_acq_scan;
     gb_process_acq_scan = NULL;
   }
	if (gb_process_acq != NULL)
   {
     gb_process_acq->Terminate();
     gb_process_acq->WaitFor();
     timeout = new CTimeout (3000, MILISECONDS);
     timeout->Start();
     while (!gb_process_acq->End() && !timeout->Timeout());
     delete timeout;
     delete gb_process_acq;
     gb_process_acq = NULL;
   }

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
      if ((result = USC_SetTrigSource(0)) < 0)
         {RLOG(result);}
#endif
   }
   else
   {
      if ((result = DSC_SetTriggerSource(0)) < 0)
         {RLOG(result);}
   }
   gb_acquiring_ = 0;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AcquisitionProcessLocked(bool data)
{
int result = 0;

   if (gb_process_acq_scan != NULL) result = gb_process_acq_scan->Locked(data);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_AcquisitionProcessIsLocked(void)
{
   int result = 0;

   if (gb_process_acq_scan != NULL) result = gb_process_acq_scan->Locked() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_Stop (void)
{
   int result;

   if ((result = UT_StopAcquisitionProcess()) < 0) return RLOG(result);
   gb_acq_stoped = true;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**
 Lee los datos adquiridos por el equipo y los almacena en el buffer del PC desde el que
 se devuelven al usuario posteriormente mediante las funciónes UT_GetBufferXXX().
 Cuando se realiza el disparo por software (UT_Run()), no es necesario ejecutar esta función
 antes de realizar la lectura de los datos de la adquisición con las funciones UT_GetBufferXXX(),
 ya que internamente la función UT_Run() llama a la función UT_Acquire().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_Acquire (void)
{
int result, n_data;
int error = 0;

    if (gb_hw_type == HW_TYPE_ULTRASCOPE) { return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware); }
    else
    {
        if ((n_data = HW_RDAcquisitionData (gb_buffer_acquisition, SIZE_BUFFER_UDP, gb_trigger_source == TRG_SW)) < 0)
	    {
            RLOG(n_data);
            HW_Reset();
            return n_data;
        }
	    if (n_data > 0 && gb_buffer_hw != NULL)
        {
    		if ((result = gb_buffer_hw->Add((short int*)gb_buffer_acquisition, n_data)) < 0) return RLOG(result);
            if (gb_process_acq_scan == NULL)
            {
                gb_buffer_hw->ReadSwap();
                gb_buffer_hw->DecoDataBuffer();
            }
	    }
    }
    return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RDEncoderValue (long *data, int id_encoder)
{
int result;

   if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if (id_encoder >= (int)gb_encoder_sign.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      return ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
long encx, ency;

      USC_RDRegEncoderCounter(&encx, &ency);
      switch(id_encoder)
      {
      case 0: *data = encx; break;
      case 1: *data = ency; break;
      }
#endif
   }
   else
   {
      if ((result = DSC_RDEncoderValue(data, id_encoder)) < 0)
         return RLOG(result);
   }
   *data *= gb_encoder_sign[id_encoder];
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_RDEncoderIndex (unsigned long *data, int id_encoder)
{
int result;

   if (data == NULL) return ELOG(charEUT_RANGE, EUT_RANGE);
   if ((result = DSC_RDEncoderIndex(data, id_encoder)) < 0)
      return RLOG(result);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int UT_RDEncoder (long *value, long *index, int id_encoder)
//{
//int result;
//
//   if (id_encoder >= (int)gb_encoder_sign.size()) return ELOG(charEUT_ENCODER, EUT_ENCODER);
//   if ((result = DSC_RDEncoder(value, index, id_encoder)) < 0)
//      return RLOG(result);
//   if (value == NULL) *value *= gb_encoder_sign[id_encoder];
//   return EUT_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int GetSamplesIncrement (int ch)
{
float inc_time = 0, inc_distance = 0;
int i, n_samples;

   if (ch < 0 || ch >= gb_virtual_channel.size()) return ELOG(charEUT_CH, EUT_CH);
   if ((n_samples = UT_GetAScanDataNumber(ch)) < 0) return RLOG(n_samples);
   if (n_samples > 0)
   {
      inc_time = UT_GetAcqTime(ch) / n_samples;
      inc_distance = UT_GetAcqDistance(ch) / n_samples;
      if (n_samples != gb_virtual_channel[ch]->acq_data->n_samples)
         gb_virtual_channel[ch]->acq_data->n_samples = n_samples;
      if (n_samples != gb_virtual_channel[ch]->samples_time.size())
         gb_virtual_channel[ch]->samples_time.resize(n_samples);
      if (n_samples != gb_virtual_channel[ch]->samples_distance.size())
         gb_virtual_channel[ch]->samples_distance.resize(n_samples);
      for (i=0; i<n_samples; i++)
      {
         gb_virtual_channel[ch]->samples_time[i] = i * inc_time;
         gb_virtual_channel[ch]->samples_distance[i] = i * inc_distance;
      }
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_ResetSystem (void)
{
    HW_Reset();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetNetConfig (char *ip_address, int tcp_port, int udp_port)
{
int result;
struct sockaddr_in sa;

   if ((result = inet_pton(AF_INET, ip_address, &(sa.sin_addr))) == 1)
   {
      if ((result = UT_NetConfigToFlash(sa.sin_addr.S_un.S_un_b.s_b1,
            sa.sin_addr.S_un.S_un_b.s_b2,
            sa.sin_addr.S_un.S_un_b.s_b3,
            sa.sin_addr.S_un.S_un_b.s_b4,
            sa.sin_addr.S_un.S_un_b.s_b1,
            sa.sin_addr.S_un.S_un_b.s_b2,
            sa.sin_addr.S_un.S_un_b.s_b3,
            1,
            255,
            255,
            255,
            0,
            tcp_port,
            udp_port)) < 0)
         return RLOG(result);
   }
   else return ELOG(charEUT_RANGE, EUT_RANGE);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_NetConfigToFlash(unsigned char ip_part1,
   unsigned char ip_part2,
   unsigned char ip_part3,
   unsigned char ip_part4,
   unsigned char gw_part1,
   unsigned char gw_part2,
   unsigned char gw_part3,
   unsigned char gw_part4,
   unsigned char mask_part1,
   unsigned char mask_part2,
   unsigned char mask_part3,
   unsigned char mask_part4,
   unsigned short tcp_port,
   unsigned short udp_port)
{
   int result;
   struct network_parameters_s net_params, get_net_params;

   if ((result = HW_RDConnectionConfig(&net_params)) < 0)
      return RLOG(result);

   net_params.conf_id = 0xDA5E;
   net_params.difrascope_IP[0] = ip_part1;
   net_params.difrascope_IP[1] = ip_part2;
   net_params.difrascope_IP[2] = ip_part3;
   net_params.difrascope_IP[3] = ip_part4;

   net_params.gateway[0] = gw_part1;
   net_params.gateway[1] = gw_part2;
   net_params.gateway[2] = gw_part3;
   net_params.gateway[3] = gw_part4;

   net_params.mask[0] = mask_part1;
   net_params.mask[1] = mask_part2;
   net_params.mask[2] = mask_part3;
   net_params.mask[3] = mask_part4;

   net_params.tcp_port = tcp_port;
   net_params.remote_udp_port = udp_port;

   if ((result = HW_WRConnectionConfig(&net_params)) < 0)
      return RLOG(result);

   return RLOG(HW_RDConnectionConfig(&get_net_params));
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_OffsetNull(void)
{
//unsigned long res;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
#else
short impar=0, par=0;

      USC_SetAdjustOffset(&par, &impar);
      USC_RDRegAscanSamplesNum();
#endif
   }
}
// -----------------------------------------------------------------------------
/**
 Copia los parámetros de configuración de un canal virtual al resto de los canales virtuales.
 Los parámetros que se copian son todos excepto el canal UT (conector) emisor y el canal UT
 (conector) receptor.

 @param[in] ch    Identificador del canal del que se van a copiar los datos de configuración.
                  Rango -> [0 .. (Nº de canales virtuales del equipo - 1)]
						Ver \c UT_InfoVirtualChannelsNumber().

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
int UT_CopyChannel(int ch)
{
int i, result, n_ch = (int)gb_virtual_channel.size();
int start = UT_Acquiring();

   if (gb_hw_type == HW_TYPE_DIFRASCOPE)
   {
      if (ch < 0 || ch >= n_ch) return ELOG(charEUT_RANGE, EUT_RANGE);
      UT_StopAcquisitionProcess();
      if ((result = DSC_CopyChannel(ch)) < 0) return RLOG(result);
      for (i=0; i< n_ch; i++)
      {
         if (i != ch)
         {
            gb_virtual_channel[i]->CONFIG_Copy(gb_virtual_channel[ch], false);
         }
      }      
      if ((result = UT_PRG()) < 0) return RLOG(result);
      UT_MemoryResize();
      if (start) UT_Start();
   }
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_UpdateScanFlag(void)
{
   //return BufDSP_UpdateFlag();
   return false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_MemoryResize(void)
{
int result, n_ch;

   if (gb_process_acq_scan_type == Thread_AcqScan_ACQUIRE)
   {
      if ((result = BufHWUT_MemoryFree()) < 0) return RLOG(result);
      n_ch = result;
      BufHWUT_UpdateConfig();
   }
   else
   {
      if ((result = BufHWUT_ChannelsResize()) < 0) return RLOG(result);
      n_ch = result;
      result = n_ch;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_MemoryClear(void)
{
   UT_ClearMemory();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_BufferClear(void)
{
    if (gb_process_acq_scan != NULL) gb_process_acq_scan->Clear();
    else BufHWUT_Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_PrintFileConfig(char *file)
{
int i, n_encoders, n_sw_gates, n_hw_gates, n_ch, trigger_source;
FILE *f = NULL;
time_t t;
char version_lib[255], version_api_math[255], verion_math[255];
int hw_branch=0, hw_major=0, hw_minor=0, sw_branch=0, sw_major=0, sw_minor=0;

   if ((f = fopen(file,"wt")) == NULL) 
      return ELOG(charEUT_FILE, EUT_FILE);

   UT_InfoLibraryVersion (version_lib, 255);
   UT_InfoAPIMathVersion (version_api_math, 255);
   UT_InfoMathLibraryVersion (verion_math, 255);
   UT_GetDSC_HWVersion (&hw_branch, &hw_major, &hw_minor);
   UT_GetDSC_SWVersion (&sw_branch, &sw_major, &sw_minor);

   //TCPSend_MSG_PrintConfig();

   fprintf (f, "\n APIUT.DLL Version:           v%s", version_lib);
   fprintf (f, "\n APIUT.DLL API Math Library:  v%s", version_api_math);
   fprintf (f, "\n APIUT.DLL Math Library:      v%s", verion_math);
   fprintf (f, "\n UTSCOPE Firmware SW Version: v%d.%d.%d", hw_branch, hw_major, hw_minor);
   fprintf (f, "\n UTSCOPE Firmware HW Version: v%d.%d.%d", sw_branch, sw_major, sw_minor);

   time(&t);
   fprintf (f, "\r\nUT Config - %s", ctime(&t));
   fprintf (f, "===========================================================");

   n_encoders = UT_RangeEncodersNumber();
   n_sw_gates = UT_RangeSWGatesNumber();
   n_hw_gates = UT_RangeHWGatesNumber();
   n_ch = UT_GetVirtualChannelsNumber();

//   fprintf(f, "\r\n\r\n----- UT Configuration ------------------------------------\r\n");
//   fprintf (f, "\r\nEncoders Number:         %d", n_encoders);
//   fprintf (f, "\r\nSW Gates Number:         %d", n_sw_gates);
//   fprintf (f, "\r\nHW Gates Number:         %d", n_hw_gates);
//   fprintf (f, "\r\nVirtual Channels Number: %d", n_ch);

   fprintf(f, "\r\n\r\n----- UT Configuration ------------------------------------\r\n");

   for (i=0; i<gb_virtual_channel.size(); i++)
      gb_virtual_channel[i]->PrintFileConfig(f);

//   for (i=0; i<n_ch; i++)
//   {
//      fprintf (f, "\r\n___________________________________________________________");
//      fprintf (f, "\r\n--> Virtual Channel %d (Connector TX: %d - Connector RX: %d)\r\n",
//         i,
//         UT_GetTXVirtualChannel(i),
//         UT_GetRXVirtualChannel(i));
////      fprintf (f, "\r\n    Emitter Connector:     %d", UT_GetTXVirtualChannel(i));
////      fprintf (f, "\r\n    Receiver Connector:    %d", UT_GetRXVirtualChannel(i));
//      fprintf (f, "\r\n    Linear Amp. Gain:      %.2f dB", UT_GetGain(i));
//      fprintf (f, "\r\n    Acq. Delay:            %.2f us, %.2f mm", UT_GetAcqDelayTime(i), UT_GetAcqDelayDistance(i));
//      fprintf (f, "\r\n    Acq. Range:            %.2f us, %.2f mm (%d samples)", UT_GetAcqTime(i), UT_GetAcqDistance(i), UT_GetAScanDataNumber(i));
////      fprintf (f, "\r\n    Acq. Distance:         %.2f mm", UT_GetAcqDistance(i));
//      fprintf (f, "\r\n    Material Velocity:     %.0f m/s", UT_GetMaterialVelocity(i));
//      if (UT_GetAttenuator(i)) fprintf (f, "\r\n    Attenuator:            -20 dB");
//      else fprintf (f, "\r\n    Attenuator:            NONE");
//      switch (UT_GetAcqMode(i))
//      {
//      case 0: fprintf (f, "\r\n    Acq. Mode:             RF"); break;
//      case 1: fprintf (f, "\r\n    Acq. Mode:             VIDEO"); break;
//      case 2: fprintf (f, "\r\n    Acq. Mode:             Full Rectified"); break;
//      case 3: fprintf (f, "\r\n    Acq. Mode:             Half Positive Rectified"); break;
//      case 4: fprintf (f, "\r\n    Acq. Mode:             Half Negative Rectified"); break;
//      default: fprintf (f, "\r\n    Acq. Mod:             ERROR"); break;
//      }
//
//      fprintf (f, "\r\n    Sampling Frequency:    %.2f MHz", UT_GetSamplingFrequency(i));
//      fprintf (f, "\r\n    PRF:                   %.2f Hz", UT_GetPRF());
//      fprintf (f, "\r\n    Reduction Factor:      %d", UT_GetReductionFactor(i));
//
//      switch (UT_GetProcessingType(i))
//      {
//      case 0: fprintf (f, "\r\n    Signal Processing:     NONE"); break;
//      case 1: fprintf (f, "\r\n    Signal Processing:     AVERAGE (%d)",UT_GetProcessingNSignals(1, i)); break;
//      case 2: fprintf (f, "\r\n    Signal Processing:     EMI (%d)",UT_GetProcessingNSignals(2, i)); break;
//      default: fprintf (f, "\r\n    Signal Processing:     ERROR"); break;
//      }
//      if (UT_GetHWRFFilterEnable(i))
//         fprintf (f, "\r\n    HW FIR Filter:         %.2f MHz - %.2f MHz", UT_GetHWRFFilterLow(i), UT_GetHWRFFilterHigh(i));
//      else fprintf (f, "\r\n    HW FIR Filter:         DISABLED");
//
//      if (UT_GetLogarithmicRepresentation(i))
//      {
//         UT_GetLogDynamicRange(&dynamic_range, i);
//         fprintf (f, "\r\n    SW Logarithmic:        ENABLED (%.1f dB Dynamic Range)", dynamic_range);
//      }
//      else fprintf (f, "\r\n    SW Logarithmic:        DISABLED");
//
//      if (UT_InfoLogarithmicAmplifier(i))
//      {
//         UT_GetLogDynamicRange(&dynamic_range, i);
//         fprintf (f, "\r\n    Logarithmic Amplifier: ENABLED (%.1f dB Dynamic Range)", dynamic_range);
//      }
//      else fprintf (f, "\r\n    Logarithmic Amplifier: DISABLED");
//
//      //fprintf (f, "\r\n    A-Scan samples Number: %d", UT_GetAScanDataNumber(i));
//
//      if (UT_GetPulserEnable())
//         fprintf (f, "\r\n    Pulser:                %d V, %d ns, %d pulses", UT_GetPulseAmplitude(), UT_GetPulseWidth(i), UT_GetPulsesNumber(i));
//      else fprintf (f, "\r\n    Pulser:                DISABLED");
//
//
//      for (j=0; j<n_hw_gates; j++)
//      {
//         if (UT_GetHWGateEnable(j, i))
//         {
//            switch (UT_GetHWGateType(j, i))
//            {
//            case 0: fprintf (f, "\r\n    HW Gate %d:             ENABLED (Minimum)", j); break;
//            case 1: fprintf (f, "\r\n    HW Gate %d:             ENABLED (Maximum)", j); break;
//            case 2: fprintf (f, "\r\n    HW Gate %d:             ENABLED (Positive Edge)", j); break;
//            default: fprintf (f, "\r\n    HW Gate %d:             ENABLED (Erroro Type)", j); break;
//            }
//            fprintf (f, "\r\n          Start:             %.2f mm, %.2f us, %d sample", UT_GetHWGateStartDistance(j, i), UT_GetHWGateStartTime(j, i), UT_GetHWGateStartSamples(j, i));
//            fprintf (f, "\r\n          Width:             %.2f mm, %.2f us, %d sample", UT_GetHWGateWidthDistance(j, i), UT_GetHWGateWidthTime(j, i), UT_GetHWGateWidthSamples(j, i));
//            if (UT_GetLogarithmicRepresentation(i) || UT_InfoLogarithmicAmplifier(i))
//               fprintf (f, "\r\n          Threshold:         %.2f dB, %d AD Value", UT_GetHWGateThresholdValue(j, i), (int)UT_GetHWGateThresholdAD(j, i));
//            else
//               fprintf (f, "\r\n          Threshold:         %.2f %%, %d AD Value", UT_GetHWGateThresholdValue(j, i), (int)UT_GetHWGateThresholdAD(j, i));
//         }
//         else fprintf (f, "\r\n    HW Gate %d:             DISABLED", j);
//      }
//   }

   fprintf(f, "\r\n\r\n----- ENCODER Configuration -------------------------------\r\n");
   for (i=0; i<n_encoders; i++)
   {
      if (UT_GetEncoderTrigger() == i) fprintf (f, "\r\nENCODER %d --> TRIGGER", i);
      else if (UT_GetEncoderValueAuxiliar() == i) fprintf (f, "\r\nENCODER %d --> AUXILIAR", i);
      else fprintf (f, "\r\nENCODER %d", i);
      fprintf (f, "\r\n      Calibration:         %d steps/mm", UT_GetEncoderCalibration(i));
      fprintf (f, "\r\n      Sign:                %d", UT_GetEncoderSign(i));
      fprintf (f, "\r\n      Resolution:          %.1f mm, %d steps", UT_GetEncoderScanResolution(i), UT_GetEncoderScanResolutionSteps(i));
      fprintf (f, "\r\n      Length:              %.1f mm", UT_GetEncoderScanLength(i));
   }

   fprintf(f, "\r\n\r\n----- SCAN Configuration ----------------------------------\r\n");

   fprintf (f, "\r\nScan Trigger Lines:        %d", UT_GetScanLinesTrigger());
   fprintf (f, "\r\nScan Trigger Length:       %.1f mm", UT_GetScanLengthTrigger());
   fprintf (f, "\r\nScan Trigger Resolution:   %.1f mm, %d steps", UT_GetScanResolutionTrigger(), UT_GetScanResolutionTriggerSteps());

   fprintf (f, "\r\nScan Auxiliar Lines:       %d", UT_GetScanLinesAuxiliar());
   fprintf (f, "\r\nScan Auxiliar Length:      %.1f mm", UT_GetScanLengthAuxiliar());
   fprintf (f, "\r\nScan Trigger Resolution:   %.1f mm, %d steps", UT_GetScanResolutionAuxiliar(), UT_GetScanResolutionAuxiliarSteps());

   trigger_source = UT_GetTriggerSource();
   switch (trigger_source)
   {
      case TRG_SW: fprintf (f,"\r\nTrigger Source:            NONE"); break;
      case TRG_SCAN_EXT: fprintf (f,"\r\nTrigger Source:            EXTERNAL SIGNAL"); break;
      case TRG_SCAN_PRF: fprintf (f,"\r\nTrigger Source:            INTERNAL PRF"); break;
      case TRG_SCAN_ENC: fprintf (f,"\r\nTrigger Source:            ENCODER"); break;
      case TRG_SCAN_SW: fprintf (f,"\r\nTrigger Source:            SOFTWARE PRF"); break;
      default: fprintf (f,"\r\nTrigger Source:            Unknown (%d)", trigger_source); break;
   }

   fprintf(f, "\r\n\r\n----- SYSTEM Configuration --------------------------------\r\n");
   fprintf (f, "\r\nEncoders Number:           %d", n_encoders);
   fprintf (f, "\r\nSW Gates Number:           %d", n_sw_gates);
   fprintf (f, "\r\nHW Gates Number:           %d", n_hw_gates);
   fprintf (f, "\r\nVirtual Channels Number:   %d", n_ch);

   fprintf(f, "\r\n\r\n----- HW Revisters Configuration --------------------------\r\n");
   HW_PrintFileConfig(f);

//   fprintf(f, "\r\n\r\n----- THREAD Status -----------------------------\r\n");
//   if (gb_process_acq != NULL)
//   {
//      st_process_acq_scan = gb_process_acq_scan->GetStatus();
//      switch (st_process_acq_scan)
//      {
//      case ST_ThreadAcqScan_Stopped: fprintf (f, "\r\nThread Scan ENABLED (Stopped)"); break;
//      case ST_ThreadAcqScan_Starting: fprintf (f, "\r\nThread Scan ENABLED (Starting)"); break;
//      case ST_ThreadAcqScan_StartingBuffer: fprintf (f, "\r\nThread Scan ENABLED (Starting Buffer)"); break;
//      case ST_ThreadAcqScan_Running: fprintf (f, "\r\nThread Scan ENABLED (Running)"); break;
//      case ST_ThreadAcqScan_Stopping: fprintf (f, "\r\nThread Scan ENABLED (Stopping)"); break;
//      case ST_ThreadAcqScan_StoppingThreadAcq: fprintf (f, "\r\nThread Scan ENABLED (Stopping Acq. Thread)"); break;
//      default: fprintf (f, "\r\nThread Scan ENABLED (Unkown [%d])",st_process_acq_scan); break;
//      }
//   }
//   else fprintf (f, "\r\nThread Scan DISABLED");
//
//   if (gb_process_acq != NULL)
//   {
//      st_process_acq = gb_process_acq->GetStatus();
//      switch (st_process_acq)
//      {
//      case ST_ThreadAcq_Stopped: fprintf (f, "\r\nThread Acq  ENABLED (Stopped)"); break;
//      case ST_ThreadAcq_Starting: fprintf (f, "\r\nThread Acq  ENABLED (Starting)"); break;
//      case ST_ThreadAcq_StartingBuffer: fprintf (f, "\r\nThread Acq  ENABLED (Starting Buffer)"); break;
//      case ST_ThreadAcq_Running: fprintf (f, "\r\nThread Acq  ENABLED (Running)"); break;
//      case ST_ThreadAcq_Waiting: fprintf (f, "\r\nThread Acq  ENABLED (Waiting)"); break;
//      case ST_ThreadAcq_Acquiring: fprintf (f, "\r\nThread Acq  ENABLED (Acquiring)"); break;
//      case ST_ThreadAcq_Stopping: fprintf (f, "\r\nThread Acq  ENABLED (Stopping)"); break;
//      case ST_ThreadAcq_StoppingThreadScan: fprintf (f, "\r\nThread Acq  ENABLED (Stopping Scan. Thread)"); break;
//      default: fprintf (f, "\r\nThread Acq  ENABLED (Unkown [%d])",st_process_acq); break;
//      }
//   }
//   else fprintf (f, "\r\nThread Acq  DISABLED");

   fclose(f);

   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_PrintFileHWConfig(char *file)
{
    if (cfg_hw != NULL) cfg_hw->SystemConfigFileText(file); // Print(file);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_PrintFileHWConfigALOG(char *file)
{
   if (cfg_hw != NULL) cfg_hw->SystemConfigFileText(file); //Print(file, true);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_PrintFileAcqEncoder(char *file)
{
int i, j, k;
FILE *f=NULL;
time_t t;
long diff, prev = 0;

   if ((f = fopen(file,"wb")) == NULL) return ELOG(charEUT_FILE, EUT_FILE);
   time(&t);
   fprintf (f, "\r\nAcquisition Encoder Value - %s", ctime(&t));
   fprintf (f, "===========================================================");
   fprintf(f, "\rEncoder Trigger: %d", gb_encoder_trigger);
   for (i=0; i<gb_virtual_channel.size(); i++)
   {
      if (gb_virtual_channel[i] != NULL && gb_virtual_channel[i]->acq_data != NULL)
      {
         fprintf (f, "\r\n___________________________________________________________");
         fprintf (f, "\r\nVirtual Channel %d", i);
         fprintf (f, "\r\n-----------------------------------------------------------");
         fprintf(f, "\r       DIFF\t\tACQ_COUNT\tTRG_COUNT\tTRG_ERROR\t VALUE_0\t VALUE_1\t INDEX_0\t INDEX_1");
         for (j=0; j<gb_virtual_channel[i]->acq_data->encoder_scan.size(); j++)
         {
             if (gb_encoder_trigger <= 0 || gb_encoder_trigger>1)
             {
                 diff = (gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[0] - prev);
                 prev = gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[0];
             }
             else
             {
                 diff = (gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[1] - prev);
                 prev = gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[1];
             }
             if (diff < 0) fprintf(f, "\r<--");
                else fprintf(f, "\r-->");

             fprintf(f, " [%08ld]\t[%08ld]\t[%08ld]\t[%08ld]\t[%08ld]\t[%08ld]\t[%08ld]\t[%08ld]", diff, gb_virtual_channel[i]->acq_data->encoder_scan[j].acq_counter, 
                gb_virtual_channel[i]->acq_data->encoder_scan[j].trg_counter,
                gb_virtual_channel[i]->acq_data->encoder_scan[j].trigger_error,
                gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[0],
                gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_value[1], 
                gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_index[0], 
                gb_virtual_channel[i]->acq_data->encoder_scan[j].encoder_index[1]);
         }
      }
   }
   fclose(f);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_AcquisitionScanLocked(int data)
{
CTimeout *timeout = new CTimeout(3000, MILISECONDS);

try
{
   if (data == 1)
   {
      if (gb_process_acq_scan != NULL)
      {
         if (!gb_process_acq_scan->Locked())
         {
            gb_process_acq_scan->Locked(true);
            if (timeout != NULL)
            {
               if (gb_process_acq_scan != NULL)
               {
                  timeout->Start();
                  while (!timeout->Timeout() && gb_process_acq_scan->Locked());
               }
            }
         }
      }
   }
   else if (gb_process_acq_scan != NULL) gb_process_acq_scan->Locked(false);
}
__finally
{
   if (timeout != NULL) delete timeout;
}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool UT_AcquisitionScanIsLocked(void)
{
bool result = true;

   if (gb_process_acq_scan != NULL)
      result = gb_process_acq_scan->Locked();
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SendEthernetConfigPort(char* data, int size_data)
{
   int result;

   if ((result = tcp_send(data, size_data, dsc_tcp_sd)) < 0) return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_Pause(void)
{
    int result;

    if ((result = DSC_SetTriggerSource(0))< 0) return RLOG(result);
    gb_paused = true;
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_Continue(void)
{
    int result;

    gb_paused = false;
    if ((result = DSC_SetTriggerSource(gb_trigger_source_user)) < 0) return RLOG(result);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_SetAuxiliaryStartIndex(int data)
{
    if (gb_process_acq_scan != NULL) gb_process_acq_scan->SetAuxiliaryStartIndex(data);
    if (gb_buffer_acq != NULL) gb_buffer_acq->SetStartAuxiliaryIndex(data);
}





