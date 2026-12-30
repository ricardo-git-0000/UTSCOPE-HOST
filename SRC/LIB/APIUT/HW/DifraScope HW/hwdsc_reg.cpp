// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <winsock2.h>
#if defined(_MSC_VER)
   #define _USE_MATH_DEFINES
#endif
#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "hwdsc_reg.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_config.h"
#include "hwdsc_error_code.h"
#include "hwdsc_comm.h"
#include "hwdsc_range.h"
#include "hwdsc_get.h"
#include "log.h"
#include "hwdsc_comm.h"
#include "hwdsc_command.h"
#include "hwdsc.h"
#include "c_critical_section.h"
#include "ut_reg.h"
#include "eth_global.h"
#include "eth.h"
#include "cfg_hw.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

bool gb_acq_stoped = true;
bool gb_hw_updated = false;
int gb_ethernet_connected = 0;
int gb_tcp_port = 0;
int gb_udp_port = 0;
char gb_ip_address[30] = "XXX.XXX.XXX.XXX";
int gb_connect_timeout = 3;
int gb_connect_retry = 3;
//int gb_comm_timeout = 2;
//int gb_no_hw = 0;
int gb_register_to_file_gb = 0;
int gb_register_to_file_ch = 0;
int gb_register_to_file_fir = 0;
int gb_dsc_rf_filter_limit_low = 0;
int gb_dsc_bandwidth_system = 0; // (0) None - (1) Low Frequency - (2) Standard frequency
int DSC_SW_FIR_COEF_NUM = 64;

char gb_ethernet_file_log[255] = "eth_log.txt";

CTimer gb_no_hw_acq_time_stamp;
vector<unsigned long> gb_no_hw_acq_index;
vector<int> gb_no_hw_log_acq_index;
int gb_no_hw_acq_encoder_value = 0;
int gb_no_hw_acq_encoder_index = 0;
int gb_index_acq = 0;
//int gb_run_sw = 0;
//CCriticalSection *plock_run_sw = NULL;
float gb_pulse_p_width_factor = 1;

CMEM hw_fir(DSC_FIRCoefficients_Offset, DSC_FIRCoefficients_Size);
CMEM hw_tgc(DSC_TGCPoints_Offset, DSC_TGCPoints_Size);

float gb_prf = 1000;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void ResetGlobalVariables_hwdsc_reg (void)
{
int i;

   gb_ethernet_connected = 0;
   gb_tcp_port = 0;
   gb_udp_port = 0;
   memcpy(gb_ip_address, "XXX.XXX.XXX.XXX", strlen("XXX.XXX.XXX.XXX"));
   memcpy(gb_ethernet_file_log, "th_log.txt", strlen("th_log.txt"));
   if (gb_ethernet_file_log_handle != NULL) ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   gb_ethernet_file_log_handle = NULL;
   for (i=0; i<gb_no_hw_acq_index.size(); i++) gb_no_hw_acq_index[i] = 0;
   for (i=0; i<gb_no_hw_log_acq_index.size(); i++) gb_no_hw_log_acq_index[i] = 0;
   gb_no_hw_acq_encoder_value = 0;
   gb_no_hw_acq_encoder_index = 0;
   //gb_run_sw = 0;
   //if (plock_run_sw != NULL) ELOG(charEHW_DataInconsistency, EHW_DataInconsistency);
   //plock_run_sw = NULL;
}


// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================

using namespace std;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CRegister::CRegister()
{
   _update = 0;
   _address = 0;
   _cmd = 0;
   _num_data = 2;
   _ptr_data = NULL;
   _ptr_data_hw = NULL;
   _restore = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CRegister::CRegister(int address, int num_data)
{
   _update = 0;
   _address = address;
   _cmd = 0;
   _num_data = num_data;
   _ptr_data = NULL;
   _ptr_data_hw = NULL;
   _restore = 0;
}
// =============================================================================
// CRegister::WR
// =============
// Descripcion:
//    Carga los .bit de todas las FPGAs del sistema y ejecuta un test sobre
//    ellas para verificar su correcta programación.
//
// Parametros de entrada:
//    par1: columna activa durante el multiplexado del teclado
//
// Parametros de salida:
//    par1: columna activa durante el multiplexado del teclado
// -----------------------------------------------------------------------------
int CRegister::WR (int check_update)
{
int result = EHW_NONE;
//unsigned long reg;

   if (_update || !check_update)
   {
      if (DSC_Connected())

      {
//         if (*ptr_data < min_value) data_u32 = min_value;
//         else if (*ptr_data > max_value) data_u32 = max_value;
         //if (num_data > 64)
         //   n = 128;
         //else n = num_data;

         if (_ptr_data_hw != NULL)
         {            
            if ((result = difra_write_32 (dsc_tcp_sd, _address, _num_data / 4, (const uint32 *)_ptr_data_hw)) < 0)
               return RLOG(result);
         }
         else
         {
            if ((result = difra_write_32 (dsc_tcp_sd, _address, _num_data / 4, (const uint32 *)_ptr_data)) < 0)
               return RLOG(result);

//            if ((result = difra_read_32(dsc_tcp_sd, address, 1, &reg)) < 0)
//               return RLOG(result);
         }
      }
      _update = 0;
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CRegister::Restore (void)
{
	*_ptr_data = _restore;
   _update = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CRegister::SetRegister (uint32 data)
{
   *_ptr_data = data;
   if (_ptr_data_hw != NULL) *_ptr_data_hw = data;
   _update = 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void HW_CreateRegisters(void)
{
int i;

   hw_ch.resize(DSCHW_N_CHANNEL);
   gb_no_hw_acq_index.resize(DSCHW_N_CHANNEL);
   gb_no_hw_log_acq_index.resize(DSCHW_N_CHANNEL);
   for (i=0; i<hw_ch.size(); i++) hw_ch[i] = new CChannel(i);

   gb_plock_tcp = new CCriticalSection("TCP Lock");
   gb_plock_udp = new CCriticalSection("TCP Lock");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void HW_DeleteRegisters(void)
{
int i;

   for (i=0; i<hw_ch.size(); i++) delete hw_ch[i];
   hw_ch.clear();
   //if (plock_run_sw != NULL)
   //{
   //   delete plock_run_sw;
   //   plock_run_sw = NULL;
   //}
   if (gb_plock_tcp != NULL) delete gb_plock_tcp;
   gb_plock_tcp = NULL;
   if (gb_plock_udp != NULL) delete gb_plock_udp;
   gb_plock_udp = NULL;
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
int DSC_PRG (int check_update)
{
int i, j, lwords, next_ch, k, result;
uint32 addr_tgc, addr_tgc_start, addr_tgc_end, scan_length, gate_start, gate_length;
int n_ch = (int)hw_ch.size();
bool flag_end = false;
bool print_gb_reg = false;
bool print_ch_reg = false;
bool print_fir = false;
bool print_tgc = false;
bool update_tgc = false;
bool on_change = false;
int branch, major, minor;
uint32 data_uint32, trig_src = hw_gb.TRIGGER_CTRL->TRIG_SRC();
bool level_trigger = false;
unsigned char *ptr_uchar=NULL;
bool error;
uint32 acq_delay, atc_step_time, atc_static_steps;

   if (gb_acq_stoped)
   {
      gb_hw_updated = false;
      return EHW_NONE;
   }
	if (hw_gb.OnChange() > 0) {print_gb_reg = on_change = true;}
	if (hw_tgc.OnChange() > 0) {print_tgc = on_change = true;}
	if (hw_fir.OnChange() > 0) {print_fir = on_change = true;}
	for (i=0; !on_change && i<n_ch; i++)
		if (hw_ch[i]->OnChange() > 0) {print_ch_reg = on_change = true;}

	for (i=0; !update_tgc && i<n_ch; i++)
		if (hw_ch[i]->update_tgc > 0) update_tgc = true;

	if (!check_update) {print_ch_reg = print_fir = print_gb_reg = on_change = true;}
   if (on_change)
   {
      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_TRY))
         return ELOG(charEHW_Acquire, EHW_Acquire);

      try
      {
         // Fuente de disparo por software
         hw_gb.TRIGGER_CTRL->TRIG_SRC(0);
         if ((result = hw_gb.TRIGGER_CTRL->WR(check_update)) < 0) return RLOG(result);

         hw_gb.CTRL->PRG(0);
         if ((result = hw_gb.CTRL->WR(check_update)) < 0) return RLOG(result);

         if (check_update || hw_gb.PULSER_DEADTIME->GetUpdate() == 1)
         {
            if ((result = DSC_GetHWVersion (&branch, &major, &minor)) < 0) {RLOG(result);}
            else
            {
               if (major >= 1 && minor >= 8) hw_gb.PULSER_DEADTIME->PDT(RST_PULSER_DEADTIME_PDT_HF);
               else hw_gb.PULSER_DEADTIME->PDT(RST_PULSER_DEADTIME_PDT);
            }
         }

         //hw_gb.DA->EDA(1);
         //hw_gb.CTRL->EDA(1);

         if ((result = hw_gb.WR(check_update)) < 0) return RLOG(result);
         //if ((result = hw_gb.WR(0)) < 0) return RLOG(result);

         //hw_tgc.Reset();

         for (next_ch=0, flag_end=false, addr_tgc=addr_tgc_start=addr_tgc_end=0; !flag_end && next_ch<hw_ch.size();)
         {
            if (hw_ch[next_ch]->ECHO_CTRL_1->ECHOE() == 1)
            {
               level_trigger = true;
               hw_gb.CTRL->BRK(1);
               hw_gb.CTRL->ResetUpdate();
               if ((result = hw_gb.CTRL->WR(check_update)) < 0) return RLOG(result);
               hw_gb.CTRL->BRK(0);
               hw_gb.CTRL->ResetUpdate();
               if ((result = hw_gb.CTRL->WR(check_update)) < 0) return RLOG(result);
               hw_gb.CTRL->PRG(0);
               hw_gb.CTRL->ResetUpdate();
               if ((result = hw_gb.CTRL->WR(check_update)) < 0) return RLOG(result);
            }
            else level_trigger = false;

            // TGC Memory
            if (update_tgc)
            {
               if (hw_ch[next_ch]->GAIN_CTRL_1->ATCE() == 1)
               {
                  addr_tgc_start = addr_tgc_end / 2;
                  addr_tgc_start *= 2;
                  for (error = false, k = 0, lwords = 0; !error && k < hw_ch[next_ch]->tgc.size() && addr_tgc < hw_tgc.GetSize(); addr_tgc++, lwords++)
                  {
                     ptr_uchar = (unsigned char *)&data_uint32;
                     for (j=3,data_uint32=0; j>=0 && k<hw_ch[next_ch]->tgc.size(); j--, k++) ptr_uchar[j] = hw_ch[next_ch]->tgc[k];
                     if (j > 0)
                     {
                        if (j == 1)
                        {
                           ptr_uchar[1] = ptr_uchar[3];
                           ptr_uchar[0] = ptr_uchar[2];
                        }
                        else ELOG(charEUT_DataInconsistency, EUT_DataInconsistency);
                     }

                     if ((result = hw_tgc.Load(&data_uint32, addr_tgc, 1)) < 0)
                     {
                        RLOG(result);
                        addr_tgc-=2;
                        error= true;
                     }
                  }
                  if (k > 0)
                  {
                     addr_tgc_end = addr_tgc_start + lwords * 2;
                     if ((result = hw_ch[next_ch]->GAIN_CTRL_1->ATC_ADDR_START(addr_tgc_start)) < 0) return RLOG(result);
                     if ((result = hw_ch[next_ch]->GAIN_CTRL_1->ATC_ADDR_END(addr_tgc_end-1)) < 0) return RLOG(result);
                     if ((result = hw_tgc.SetAddressRange(addr_tgc_start, lwords * 4)) < 0) return RLOG(result);
                     hw_ch[next_ch]->update_tgc = 0;
                  }
                  
                  //if ((atc_step_time = hw_ch[next_ch]->GAIN_CTRL_1->ATC_STEP_TIME()) > 0)
                  //{
                  //    if ((acq_delay = hw_ch[next_ch]->ACQ_DELAY->ACQ_DELAY()) > 0 || (acq_delay = hw_ch[next_ch]->ECHO_CTRL_0->ECHO_DELAY()) > 0)
                  //    {
                  //        atc_static_steps = acq_delay * DSC_PRESCALER_ACQ_DELAY / (atc_step_time * DSC_C_DAC_T_WP);
                  //        hw_ch[next_ch]->GAIN_CTRL_0->ATC_STATIC_STEPS(atc_static_steps);
                  //        hw_ch[next_ch]->GAIN_CTRL_0->WR();
                  //    }
                  //}
               }
            }

            scan_length = hw_ch[next_ch]->ACQ_CTRL->SCAN_LENGTH();
            if (hw_ch[next_ch]->WIN_1_X->HW_WIN_1_START() > scan_length - 5) hw_ch[next_ch]->WIN_1_X->HW_WIN_1_START(scan_length - 5);
            if (hw_ch[next_ch]->WIN_2_X->HW_WIN_2_START() > scan_length - 5) hw_ch[next_ch]->WIN_2_X->HW_WIN_2_START(scan_length - 5);
            if (hw_ch[next_ch]->WIN_3_X->HW_WIN_3_START() > scan_length - 5) hw_ch[next_ch]->WIN_3_X->HW_WIN_3_START(scan_length - 5);

            gate_start = hw_ch[next_ch]->WIN_1_X->HW_WIN_1_START();
            gate_length = hw_ch[next_ch]->WIN_1_X->HW_WIN_1_LENGTH();
            if (gate_start + gate_length > scan_length - 4) hw_ch[next_ch]->WIN_1_X->HW_WIN_1_LENGTH(scan_length - gate_start - 4);

            gate_start = hw_ch[next_ch]->WIN_2_X->HW_WIN_2_START();
            gate_length = hw_ch[next_ch]->WIN_2_X->HW_WIN_2_LENGTH();
            if (gate_start + gate_length > scan_length - 4) hw_ch[next_ch]->WIN_2_X->HW_WIN_2_LENGTH(scan_length - gate_start - 4);

            gate_start = hw_ch[next_ch]->WIN_3_X->HW_WIN_3_START();
            gate_length = hw_ch[next_ch]->WIN_3_X->HW_WIN_3_LENGTH();
            if (gate_start + gate_length > scan_length - 4) hw_ch[next_ch]->WIN_3_X->HW_WIN_3_LENGTH(scan_length - gate_start - 4);

            if ((result = hw_ch[next_ch]->WR(check_update)) < 0) return RLOG(result);

            if (hw_ch[next_ch] != NULL)
            {
               next_ch = hw_ch[next_ch]->MISC_CHANNEL->NXT_PROG();
               if (next_ch == 0) flag_end = true;
            }
            else flag_end = true;
         }

         if ((result = hw_fir.WR(check_update)) < 0) return RLOG(result);

         if ((result = hw_tgc.WR(check_update)) < 0) return RLOG(result);

         hw_gb.CTRL->PRG(1);
         if ((result = hw_gb.CTRL->WR(check_update)) < 0) return RLOG(result);

         if (gb_register_to_file_gb && print_gb_reg) HW_PrintGlobalRegisters();

         if (gb_register_to_file_ch && print_ch_reg) HW_PrintChannelRegisters();

         if (gb_register_to_file_fir && print_fir)
            HW_PrintMemory(hw_fir.GetAddress(), hw_fir.GetSize(), "FIR.TXT");
   //         HW_PrintMemory(hw_fir.GetAddress(), hw_fir.GetSize() / 4, "FIR.TXT");

         if (gb_register_to_file_fir && print_tgc)
            HW_PrintMemory(hw_tgc.GetAddress(), hw_tgc.GetSize(), "TGC.TXT");
   //         HW_PrintMemory(hw_tgc.GetAddress(), hw_tgc.GetSize() / 4, "TGC.TXT");

         // Borra la memoria: esto es necesario cuando se sale de disparo por nivel y no se ha detectado el nivel
         // Limpieza completada antes de restablecer los triggers (arriba).
         //if ((result = DSC_ClearMemoryLocked()) < 0) return RLOG(result);
         if ((result = DSC_ClearMemory()) < 0) return RLOG(result);

         // Reestablece la fuente de disparo
         hw_gb.TRIGGER_CTRL->TRIG_SRC(DSC_StartupHoldingTriggers() ? 0 : trig_src);
         if ((result = hw_gb.TRIGGER_CTRL->WR(check_update)) < 0) return RLOG(result);
      }
      __finally
      {
         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
         //Delay(100, MILISECONDS);
      }
   }
   gb_hw_updated = true;

	return EHW_NONE;
}
// ----------------------------------------------------------------------
// MOD_SetConfig
// =============
// Descripción:
//     Carga la configuración leída de un fichero en las estructuras de
//	   memoria del sistema.
//
// Parametros:
//     ---
//
// Devuelve: (ver moderr.h)
// ----------------------------------------------------------------------
int HW_SetConfig(void)
{
int i, j, n_reg, result;
int n_ch = (int)gb_cfg.hw_ch.size();
vector<rgMISC_CHANNEL> misc_reg;

   if (hw_ch.size() != gb_cfg.hw_ch.size()) return ELOG(charEHW_FILE,EHW_FILE);
   if (hw_gb.GetRegistersNumber() < gb_cfg.hw_gb.size()) return ELOG(charEHW_FILE,EHW_FILE);
	if (gb_cfg.gate_enable.size() != n_ch) return ELOG(charEHW_FILE,EHW_FILE);
	if (gb_cfg.gate_type.size() != n_ch) return ELOG(charEHW_FILE,EHW_FILE);
   for (i=0; i<gb_cfg.gate_enable.size(); i++)
   {
		if (gb_cfg.gate_enable[i].size() != (int)DSCHW_N_GATES) return ELOG(charEHW_FILE,EHW_FILE);
		if (gb_cfg.gate_type[i].size() != (int)DSCHW_N_GATES) return ELOG(charEHW_FILE,EHW_FILE);
   }
  
   if (hw_ch.size() > 0)
   {
      misc_reg.resize(hw_ch.size());
      for (i = 0; i < misc_reg.size(); i++) misc_reg[i].REG = hw_ch[i]->MISC_CHANNEL->GetRegister();
   }

   hw_ch.resize(n_ch);
   gb_no_hw_acq_index.resize(n_ch);
   gb_no_hw_log_acq_index.resize(n_ch);
   for (i=0; i<n_ch; i++)
   {
   	n_reg = (int)gb_cfg.hw_ch[i].size();
	   for (j=0; j<n_reg; j++)
      {
         if (hw_ch[i]->MULTITRACE->MULTITRACE_CONF() == 0) hw_ch[i]->MULTITRACE->THOLD(0);
   		hw_ch[i]->SetRegister(gb_cfg.hw_ch[i][j],j);
//         hw_ch[i]->ECHO_CTRL_0->ECHO_DELAY (0);//RST_ECHO_CTRL_0_ECHO_DELAY);
//      	hw_ch[i]->ECHO_CTRL_0->ECHO_MAX_TIME (RST_ECHO_CTRL_0_ECHO_MAX_TIME);
//         hw_ch[i]->ECHO_CTRL_0->ECHO_DELAY (0);
      	hw_ch[i]->ECHO_CTRL_0->ECHO_MAX_TIME (0);

         if (i < misc_reg.size()) hw_ch[i]->MISC_CHANNEL->RECV_CH(misc_reg[i].BIT.RECV_CH);
      }
      hw_ch[i]->Update();
   }

   n_reg = (int)gb_cfg.hw_gb.size();
   for (j=0; j<n_reg; j++)
   {
		hw_gb.SetRegister(gb_cfg.hw_gb[j],j);
      hw_gb.Update();
   }   

// REGISTROS SOFTWARE  DE LOS CANALES
   for (i=0; i<n_ch; i++)
   {
      for (j=0; j<DSCHW_N_GATES; j++)
      {
         hw_ch[i]->SetGateEnable(j,gb_cfg.gate_enable[i][j]);
         hw_ch[i]->SetGateType(j,gb_cfg.gate_type[i][j]);
      }
   }

// REGISTROS SOFTWARE GLOBALES
	hw_gb.SetPulseAmplitude(gb_cfg.config_high_voltage_code,1);

// VALORES FIJADOS POR DEFECTO
	hw_gb.TRIGGER_CTRL->TRIG_SRC(0);
	//hw_gb.PULSER_DEADTIME->PDT(RST_PULSER_DEADTIME_PDT);
	if ((result = DSC_PRG()) < 0) return RLOG(result);

	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_RDAcquisitionData (uint16 *buffer, int buffer_size, bool ack_always, bool clear_ethernet)
{
int data, inc_data, max_data, min_data, n_data = 0;
uint16 c, i, j, k, l, g, ibuf;
int noise, result = 0, n_alignment_data, n_ch = (int)hw_ch.size();
long data_long;
float signal_factor, sampling_frequency, amplitude_factor;
int acq_mode, n_samples_cicles, pulse_width, n_cycles = 4, n_burst = 5;
float noise_factor = (float)0.2;// 0.05;//0.005;
unsigned long time_stamp;
short hw_peak[DSCHW_N_GATES];
//uint32 gate_start, gate_end, gate_threshold;

   if (!gb_no_hw)
   {
      if (DSC_Connected())
      {
//         vector<unsigned short> v_buffer;
//         n_data = udp_recv (	dsc_tcp_sd,
//                              dsc_udp_sd,
//                              v_buffer);
//         if (v_buffer.size() < buffer_size)
//         {
//            memcpy(buffer, &v_buffer[0], v_buffer.size() * sizeof(unsigned short));
//            result = n_data;
//         }
         if ((n_data = difra_pallet_recv_timeout(dsc_tcp_sd, dsc_udp_sd, buffer, buffer_size, ack_always)) < 0)
            return 0;//G(n_data);
         result = n_data / 2;
      }
   }
   else if (!gb_paused && !clear_ethernet)
   {
//      plock_run_sw->Acquire();
//      if (gb_run_sw <= 0)
//      {
//         plock_run_sw->Release();
//         return 0;
//      }
//      plock_run_sw->Release();

      bool fin = false;
      for (i=ibuf=0; i<n_ch && !fin;)
      {
         n_data = hw_ch[i]->ACQ_CTRL->SCAN_LENGTH();

         // 1. HEADER
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = TRM_HEADER;
         ibuf++;

         // 2. Numero de muestras programadas
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = n_data;
         ibuf++;

         // 3. CTRL
         buffer[ibuf] = 0;
         // Factor de reduccion
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = (uint16)hw_ch[i]->MISC_CHANNEL->RED_FACTOR();

         // Canal
         buffer[ibuf] |= (i << 8);
         ibuf++;

         // 4. Palabra de error de disparo
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = 0;
         ibuf++;

         // 5. A-Scan
         for (g = 0; g < DSCHW_N_GATES; g++) hw_peak[g] = 0;

         sampling_frequency = (float)DSC_FCLK / (float)(hw_ch[i]->ACQ_CTRL->DECIMATE_FACTOR() + 1);
         n_burst = hw_ch[i]->PULSER->TRAIN_LENGTH();
         pulse_width = (hw_ch[i]->PULSER->PULSE_N_WIDTH() + DSC_OFFSET_PULSER) * hw_ch[i]->PULSER->PULSER_PRESCALER();
         n_data = DSC_GetAScanDataNumber(i);
         if (cfg_hw != NULL && i<gb_virtual_channel.size() && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[i]->cfg_.rx) == 1)
         {
            n_samples_cicles = sampling_frequency * 2 * pulse_width / 1000;
            signal_factor = (float)2. * (float)M_PI / n_samples_cicles;
            max_data = 8000;

            if (gb_no_hw_log_acq_index[i] > n_data) gb_no_hw_log_acq_index[i] = 0;

            for (j = 0; j < gb_no_hw_log_acq_index[i] && j < n_data; j++, ibuf++)
            {
                buffer[ibuf] = Round16(rand() * noise_factor - 3750);
                for (g = 0; g < DSCHW_N_GATES; g++)
                {
                    switch (g)
                    {
                    case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    }
                }
            }

            amplitude_factor = (float)max_data / (float)n_cycles;
            for (l=0; l<n_burst; l++)
            {
               for (c=1; c<=n_cycles; c++)
               {
                   for (k = 0; k < n_samples_cicles / 2 && j < n_data; j++, k++, ibuf++)
                   {
                       buffer[ibuf] = Round16(c * amplitude_factor * fabs(sin(signal_factor * k))) + Round16(rand() * noise_factor - 3750);
                       for (g = 0; g < DSCHW_N_GATES; g++)
                       {
                           switch (g)
                           {
                           case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           }
                       }
                   }
               }
               for (c=n_cycles; c>0; c--)
               {
                   for (k = 0; k < n_samples_cicles / 2 && j < n_data; j++, k++, ibuf++)
                   {
                       buffer[ibuf] = Round16(c * amplitude_factor * fabs(sin(signal_factor * k))) + Round16(rand() * noise_factor - 3750);
                       for (g = 0; g < DSCHW_N_GATES; g++)
                       {
                           switch (g)
                           {
                           case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                           }
                       }
                   }
               }
            }
            for (; j < n_data; j++, ibuf++)
            {
                buffer[ibuf] = Round16(rand() * noise_factor - 3750);
                for (g = 0; g < DSCHW_N_GATES; g++)
                {
                    switch (g)
                    {
                    case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                    }
                }
            }
         }
         else
         {
			n_samples_cicles = 10 * sampling_frequency * pulse_width / 1000;
			if (n_samples_cicles < 10) n_samples_cicles = 10;
			signal_factor = (float)2. * (float)M_PI / n_samples_cicles;

            acq_mode = hw_ch[i]->MISC_CHANNEL->VID_RF();
            inc_data = Round32(65535 / (float)50.);
            //data = gb_no_hw_acq_index[i] * 1000;
            //if (data > max_data) data = gb_no_hw_acq_index[i] = 0;

            if (gb_no_hw_log_acq_index[i] > n_data) gb_no_hw_log_acq_index[i] = 0;

            switch(acq_mode)
            {
            case 1: // VIDEO
                for (j = 0; j < gb_no_hw_log_acq_index[i] && j < n_data; j++, ibuf++)
                {
                    buffer[ibuf] = Round16((rand() % 32000) * noise_factor);
                    for (g = 0; g < DSCHW_N_GATES; g++)
                    {
                        switch (g)
                        {
                        case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                        case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                        case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                        }
                    }
                }

               max_data = 65535;
               amplitude_factor = (float)max_data / (float)n_cycles;
               for (l=0; l<n_burst; l++)
               {
                  for (c=1; c<=n_cycles; c++)
                  {
                     for (k=0; k<n_samples_cicles && j<n_data; j++, k++, ibuf++)
                     {
                        data = Round16u(c * amplitude_factor * fabs(sin(signal_factor * k)));
                        noise = Round16((rand() % 32000) * noise_factor);
                        if ((int)data + noise > max_data) data = max_data;
                        else data = data + noise;
                        buffer[ibuf] = data;
                        for (g = 0; g < DSCHW_N_GATES; g++)
                        {
                            switch (g)
                            {
                            case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            }
                        }
                     }
                  }
                  for (c=n_cycles; c>0; c--)
                  {
                     for (k=0; k<n_samples_cicles && j<n_data; j++, k++, ibuf++)
                     {
                        data = Round16u(c * amplitude_factor * fabs(sin(signal_factor * k)));
                        noise = Round16((rand() % 32000) * noise_factor);
                        if ((int)data + noise > max_data) data = max_data;
                        else data = data + noise;
                        buffer[ibuf] = data;
                        for (g = 0; g < DSCHW_N_GATES; g++)
                        {
                            switch (g)
                            {
                            case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            }
                        }
                     }
                  }
               }
               for (; j < n_data; j++, ibuf++)
               {
                   buffer[ibuf] = Round16((rand() % 32000) * noise_factor);
                   for (g = 0; g < DSCHW_N_GATES; g++)
                   {
                       switch (g)
                       {
                       case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       }
                   }
               }
               break;
            default: // RF
               for (j = 0; j < gb_no_hw_log_acq_index[i] && j < n_data; j++, ibuf++)
               {
                  buffer[ibuf] = Round16((-16000 + rand() % 32000) * noise_factor);
                  for (g = 0; g < DSCHW_N_GATES; g++)
                  {
                      switch (g)
                      {
                      case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                      case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                      case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                      }
                  }
               }

               max_data = 32767;
               min_data = -32768;
               amplitude_factor = (float)max_data / (float)n_cycles;
               for (l=0; l<n_burst; l++)
               {
                  for (c=1; c<=n_cycles; c++)
                  {
                     for (k=0; k<n_samples_cicles && j<n_data; j++, k++, ibuf++)
                     {
                        data = Round16(c * amplitude_factor * sin(signal_factor * k)) + Round16((-16000 + rand() % 32000) * noise_factor);
                        if (data > max_data) data = max_data;
                        if (data < min_data) data = min_data;
                        buffer[ibuf] = data;
                        for (g = 0; g < DSCHW_N_GATES; g++)
                        {
                            switch (g)
                            {
                            case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            }
                        }
                     }
                  }
                  for (c=n_cycles; c>0; c--)
                  {
                     for (k=0; k<n_samples_cicles && j<n_data; j++, k++, ibuf++)
                     {
                        data = Round16(c * amplitude_factor * sin(signal_factor * k)) + Round16((-16000 + rand() % 32000) * noise_factor);
                        if (data > max_data) data = max_data;
                        if (data < min_data) data = min_data;
                        buffer[ibuf] = data;
                        for (g = 0; g < DSCHW_N_GATES; g++)
                        {
                            switch (g)
                            {
                            case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                            }
                        }
                     }
                  }
               }
               for (; j < n_data; j++, ibuf++)
               {
                   buffer[ibuf] = Round16((-16000 + rand() % 32000) * noise_factor);
                   for (g = 0; g < DSCHW_N_GATES; g++)
                   {
                       switch (g)
                       {
                       case 0: if (hw_ch[i]->WIN_1_X->WIN_1_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       case 1: if (hw_ch[i]->WIN_2_X->WIN_2_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       case 2: if (hw_ch[i]->WIN_3_X->WIN_3_START() == j) hw_peak[g] = buffer[ibuf]; break;
                       }
                   }
               }
               break;
            }
         }

         // Encoders
         for (j=0; j<DSCHW_N_ENCODERS; j++)
         {
            if (j == gb_encoder_trigger) data_long = gb_no_hw_acq_encoder_value;
            else data_long = gb_no_hw_acq_encoder_value / 10;

			if (ibuf >= buffer_size) return ibuf;
            buffer[ibuf] = data_long & 0xFFFF;
            ibuf++;

            if (ibuf >= buffer_size) return ibuf;
            buffer[ibuf] = (data_long >> 16) & 0xFFFF;
            ibuf++;
         }

         // Puertas
         for (j=0; j<DSCHW_N_GATES; j++)
         {
            // switch (j)
            // {
            // case 0: 
            //     gate_start = hw_ch[i]->WIN_1_X->WIN_1_START(); 
            //     gate_end = gate_start + hw_ch[i]->WIN_1_X->WIN_1_LENGTH();
            //     gate_threshold = hw_ch[i]->WIN_2_1_Y->WIN_1_THRHLD() + 1;
            //     break;
            // case 1:
            //     gate_start = hw_ch[i]->WIN_2_X->WIN_2_START();
            //     gate_end = gate_start + hw_ch[i]->WIN_2_X->WIN_2_LENGTH();
            //     gate_threshold = hw_ch[i]->WIN_2_1_Y->WIN_2_THRHLD() + 1;
            //     break;
            // case 2:
            //     gate_start = hw_ch[i]->WIN_3_X->WIN_3_START();
            //     gate_end = gate_start + hw_ch[i]->WIN_3_X->WIN_3_LENGTH();
            //     gate_threshold = hw_ch[i]->WIN_CTRL_3_Y->WIN_3_THRHLD() + 1;
            //     break;
            // default:
            //     gate_start = hw_ch[i]->WIN_3_X->WIN_3_START();
            //     gate_end = gate_start + hw_ch[i]->WIN_3_X->WIN_3_LENGTH();
            //     gate_threshold = hw_ch[i]->WIN_CTRL_3_Y->WIN_3_THRHLD() + 1;
            //     break;
            // }
            //// Escribe los valores de la puerta: PICO - POSICION - INICIO
            //if (ibuf >= buffer_size) return ibuf;
            //buffer[ibuf] = gate_threshold + Round16u((float)(gb_no_hw_acq_index[i] + 1) /  (float)(max_data - gate_threshold));
            //ibuf++;
            //if (ibuf >= buffer_size) return ibuf;
            //buffer[ibuf] = gate_start + Round16u((float)gb_no_hw_acq_index[i] / (float)(gate_end - gate_start));
            //ibuf++;
            //if (ibuf >= buffer_size) return ibuf;
            //buffer[ibuf] = gate_start; ibuf++;


            if (ibuf >= buffer_size) return ibuf;
            switch (j)
            {
            case 0: buffer[ibuf] = hw_peak[j] > hw_ch[i]->WIN_2_1_Y->WIN_1_THRHLD() ? hw_peak[j] : hw_ch[i]->WIN_2_1_Y->WIN_1_THRHLD(); break;
            case 1: buffer[ibuf] = hw_peak[j] > hw_ch[i]->WIN_2_1_Y->WIN_2_THRHLD() ? hw_peak[j] : hw_ch[i]->WIN_2_1_Y->WIN_2_THRHLD(); break;
            case 2: buffer[ibuf] = hw_peak[j] > hw_ch[i]->WIN_CTRL_3_Y->WIN_3_THRHLD() ? hw_peak[j] : hw_ch[i]->WIN_2_1_Y->WIN_2_THRHLD(); break;
            default: buffer[ibuf] = 0; break;
            }
            //data_ushort = 10000;// (i >> 8) | j;
            //if (ibuf >= buffer_size) return ibuf;
            //buffer[ibuf] = data_ushort;
            ibuf++;

            switch (j)
            {
            case 0: buffer[ibuf] = hw_ch[i]->WIN_1_X->WIN_1_START(); break;
            case 1: buffer[ibuf] = hw_ch[i]->WIN_2_X->WIN_2_START(); break;
            case 2: buffer[ibuf] = hw_ch[i]->WIN_3_X->WIN_3_START(); break;
            default: buffer[ibuf] = 0; break;
            }
            //data_ushort++;
            //if (ibuf >= buffer_size) return ibuf;
            //buffer[ibuf] = data_ushort;
            ibuf++;

            //data_ushort++;
            if (ibuf >= buffer_size) return ibuf;
            switch (j)
            {
            case 0: buffer[ibuf] = hw_ch[i]->WIN_1_X->WIN_1_START(); break;
            case 1: buffer[ibuf] = hw_ch[i]->WIN_2_X->WIN_2_START(); break;
            case 2: buffer[ibuf] = hw_ch[i]->WIN_3_X->WIN_3_START(); break;
            default: buffer[ibuf] = 0; break;
            }
            ibuf++;
         }


         // Alarm Gate
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = 0xFFFF;
         ibuf++;

         // Time Stamp
         time_stamp = (unsigned long)gb_no_hw_acq_time_stamp.ElapsedTime_us();
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = time_stamp & 0xFFFF;;
         ibuf++;

         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = (time_stamp >> 16) & 0xFFFF;
         ibuf++;

         // Temperatura
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = 0;
         ibuf++;

         // Contador de tramas
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = gb_no_hw_acq_index[i] & 0xFFFF;;
         ibuf++;

         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = (gb_no_hw_acq_index[i] >> 16) & 0xFFFF;
         ibuf++;

         //// Palabra de estado
         //if (ibuf >= buffer_size) return ibuf;
         //buffer[ibuf] = 0;
         //ibuf++;

         //if (ibuf >= buffer_size) return ibuf;
         //buffer[ibuf] = 0;
         //ibuf++;

         // Numero total de datos del A-Scan
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = n_data + DSC_SIZE_HEADER_v010B;
         ibuf++;

         // 13. Contador de eventos de disparo
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = gb_no_hw_acq_index[i] & 0xFFFF;;
         ibuf++;

         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = (gb_no_hw_acq_index[i] >> 16) & 0xFFFF;
         ibuf++;

         // Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = 0;
         ibuf++;

         // Encoders Index
         for (j=0; j<DSCHW_N_ENCODERS; j++)
         {
            if (j == gb_encoder_trigger) data_long = gb_no_hw_acq_encoder_index;
            else data_long = 0;

            if (ibuf >= buffer_size) return ibuf;
            buffer[ibuf] = data_long & 0xFFFF;
            ibuf++;

            if (ibuf >= buffer_size) return ibuf;
            buffer[ibuf] = (data_long >> 16) & 0xFFFF;
            ibuf++;
         }

         // FOOTER
         if (ibuf >= buffer_size) return ibuf;
         buffer[ibuf] = TRM_FOOTER;
         ibuf++;
//
         // DATOS DE ALINEAMIENTO
         n_alignment_data = (ibuf&0x7 ? ((ibuf>>3) + 1)<<3 : ibuf) - ibuf;
         for (j=0; j<n_alignment_data; j++, ibuf++)
            buffer[ibuf] = 0xA5A5;

         gb_no_hw_acq_index[i]++;
         if (n_data > 10000) gb_no_hw_log_acq_index[i] += 10;
         else if (n_data > 3000) gb_no_hw_log_acq_index[i] += 5;
//         else if (n_data > 100) gb_no_hw_log_acq_index++;
         else
         gb_no_hw_log_acq_index[i]++;

         if (hw_ch[i]->MISC_CHANNEL->CONT() == 0) fin = true;
         else
         {
            if (hw_ch[i]->MISC_CHANNEL->NXT_PROG() == i)
               return ELOG(charEHW_PRG_NO_FIN,EHW_PRG_NO_FIN);
            i = (uint16)hw_ch[i]->MISC_CHANNEL->NXT_PROG();
         }
      }

//      gb_no_hw_log_acq_index[i] += 10;
      gb_no_hw_acq_encoder_value += gb_encoder_scan_resolution_steps[gb_encoder_trigger];
      if (gb_no_hw_acq_encoder_value < 0) gb_no_hw_acq_encoder_value = 0;
      if (gb_no_hw_acq_encoder_value >= (gb_no_hw_acq_encoder_index + 1) * gb_encoder_scan_length[gb_encoder_trigger] / gb_encoder_scan_resolution[gb_encoder_trigger] * gb_encoder_scan_resolution_steps[gb_encoder_trigger])
         gb_no_hw_acq_encoder_index++;
      //plock_run_sw->Acquire();
      //gb_run_sw--;
      //plock_run_sw->Release();
      result = ibuf;
   }
   return result;
//#endif
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_RDConnectionConfig (struct network_parameters_s* p_net_param)
{
int result = EHW_NONE;

   if (!gb_no_hw)
   {
      if (DSC_Connected())
         result = difra_get_net_param (dsc_tcp_sd, p_net_param);
   }
   return RLOG(result);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_WRConnectionConfig (struct network_parameters_s* p_net_param)
{
int result = EHW_NONE;
//struct network_parameters_s get_net_param;

   if (!gb_no_hw)
   {
      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_WR))
         return ELOG(charEHW_Acquire, EHW_Acquire);
      try
      {
         if (DSC_Connected())
         {
//            if ((result = difra_get_net_param (dsc_tcp_sd, &get_net_param)) < 0)
//               return RLOG(result);
//
//            memcpy(get_net_param.difrascope_IP, p_net_param->difrascope_IP, 4);
//            memcpy(get_net_param.gateway, p_net_param->gateway, 4);
//            memcpy(get_net_param.mask, p_net_param->mask, 4);
//	         get_net_param.tcp_port = p_net_param->tcp_port;
//	         get_net_param.remote_udp_port = p_net_param->remote_udp_port;

            if ((result = difra_set_net_param (dsc_tcp_sd, p_net_param)) < 0)
               return RLOG(result);

            if ((result = difra_str_net_param (dsc_tcp_sd)) < 0)
               return RLOG(result);
         }
      }
      __finally
      {
         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
      }
   }
   return RLOG(result);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_RDEncoderValue (long *encoder_value, int id_encoder)
{
int result;
uint32 reg = 0;

   if (encoder_value != NULL) *encoder_value = 0;
   if (DSC_Connected())
   {
      try
      {
         if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
            return ELOG(charEHW_Acquire, EHW_Acquire);

         switch (id_encoder)
         {
         case 0:
            if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_ENC_X_POS, 1, &reg)) < 0)
               return RLOG(result);
            break;
         case 1:
            if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_ENC_Y_POS, 1, &reg)) < 0)
               return RLOG(result);
            break;
         }
      }
      __finally
      {
         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
      }
   }
   if (encoder_value != NULL) *encoder_value = reg;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_RDEncoderIndex (unsigned long *encoder_index, int id_encoder)
{
int result;
uint32 reg = 0;

   if (encoder_index != NULL) *encoder_index = 0;
   if (DSC_Connected())
   {
      try
      {
         if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
            return ELOG(charEHW_Acquire, EHW_Acquire);

         switch (id_encoder)
         {
         case 0:
            if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_INDEX_X_REG, 1, &reg)) < 0)
               return RLOG(result);
            break;
         case 1:
            if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_INDEX_Y_REG, 1, &reg)) < 0)
               return RLOG(result);
            break;
         }
      }
      __finally
      {
         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
      }
   }
   if (encoder_index != NULL) *encoder_index = reg;
   return EHW_NONE;
}
/* -----------------------------------------------------------------------------
   ST_RDEncoderValue
   ===============
   Descripcion:
     Lee la posición actual del encoder en pasos

   Parametros:

   Devuelve: posición actual del encoder en pasos
   -------------------------------------------------------------------------- */
//int DSC_RDEncoder (long *value, long *index, int id_encoder)
//{
//int result;
//uint32 reg = 0;
//
//   if (DSC_Connected())
//   {
//      switch (id_encoder)
//      {
//      case 0:
//         if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_ENC_X_POS, 1, &reg)) < 0)
//      	   return RLOG(result);
//         break;
//      case 1:
//         if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_Y_POS, 1, &reg)) < 0)
//      	   return RLOG(result);
//         break;
//      }
//   }
//   *value = reg;
//   *index = 0;
//   return EHW_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_OpenSys (char *ip_address, int tcp_port, int udp_port)
{
int result;
uint32 reg, aux;

    HW_CreateRegisters();
    if ((result = winsock_start()) < 0) return RLOG(result);
    if ((result = HW_OpenConnection(ip_address, tcp_port, udp_port)) < 0) return RLOG(result);
    DSC_UpdateVersion();
    if (!gb_no_hw) HW_Reset();
 //if (!gb_no_hw)
 //   {
 //       if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_SW_HW_VER, 1, &reg)) < 0)
 //       {
 //           HW_CloseConnection();
 //           return RLOG(result);
 //       }
 //       else
 //       {
 //           aux = reg & 0xFFFF;
 //           hw_gb.SW_HW_VER->HW(aux);
 //   
 //           aux = (reg >> 16 ) & 0xFFFF;
 //           hw_gb.SW_HW_VER->SW(aux);
 //       }
 //       HW_Reset();
 //   }
	return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_OpenConnection ( char *ip_address,
                        int tcp_port,
                        int udp_port)
{
int result;

   if (ip_address == NULL) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (tcp_port < 0) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (udp_port < 0) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (!gb_no_hw)
   {
      if ((result = open_connection(ip_address, tcp_port, udp_port, gb_connect_timeout, &dsc_tcp_sd, &dsc_udp_sd)) < 0)
      {
         HW_CloseConnection();
         return RLOG(result);
//         gb_ethernet_connected = 0;
         //return ELOG(charEHW_TCP_CONNECT,EHW_TCP_CONNECT);
      }
      else gb_ethernet_connected = 1;
   }
   else gb_ethernet_connected = 1;
   strcpy(gb_ip_address, ip_address);
   gb_tcp_port = tcp_port;
   gb_udp_port = udp_port;
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_CloseSys (void)
{
   HW_CloseConnection();
   HW_DeleteRegisters();
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_CloseConnection (void)
{
   udp_close(dsc_udp_sd);
   tcp_close(dsc_tcp_sd);
   dsc_tcp_sd = INVALID_SOCKET;
   dsc_udp_sd = INVALID_SOCKET;
//   WSACleanup();
   gb_tcp_port = 0;
   gb_udp_port = 0;
   strcpy(gb_ip_address, "XXX.XXX.XXX.XXX");
   gb_ethernet_connected = 0;
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_PrintRegisters (void)
{
FILE *f=NULL;
uint32 dir, dir_buffer, reg, *reg_buffer = NULL;
uint32 n_reg;// = DSC_N_REG_CHANNEL * DSCHW_N_CHANNEL;
int result, ch, n_ch;
//struct date d;
//struct time t;
time_t t;

   if (!DSC_Connected()) return EHW_NONE;

try
{
   if (!gb_no_hw)
   {
      n_ch = 8;
      if ((f = fopen("REG.TXT","wb")) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

      time(&t);
      fprintf (f, "%s DifraScope Registers", ctime(&t));
      //getdate(&d);
      //gettime(&t);

      //fprintf (f, "%02d-%02d-%02d %02d:%02d:%02d  DifraScope Registers",
      //   d.da_day, d.da_mon, d.da_year,
      //   t.ti_hour, t.ti_min, t.ti_sec);
      fprintf (f, "\r\n=========================================\r\n");

      fprintf(f, "\r\n--> GLOBAL REGISTERS:");
      fprintf (f, "\r\n=====================\r\n");

      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
         return ELOG(charEHW_Acquire, EHW_Acquire);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_CTRL, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   CTRL              [%08X]: %08X",DSC_ad_CTRL,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_TRIG_STAT, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   TRIG_STAT         [%08X]: %08X",DSC_ad_TRIG_STAT,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ACQ_CTRL_GB, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ACQ_CTRL          [%08X]: %08X",DSC_ad_ACQ_CTRL_GB,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_TRIGGER_CTRL, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   TRIGGER_CTRL      [%08X]: %08X",DSC_ad_TRIGGER_CTRL,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_RD_PTR, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_RD_PTR      [%08X]: %08X",DSC_ad_FRAME_RD_PTR,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_PATTERN_LEN, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_PATTERN_LEN [%08X]: %08X",DSC_ad_PATTERN_LEN,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_CNT, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_CNT         [%08X]: %08X",DSC_ad_FRAME_CNT,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_READ, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_READ        [%08X]: %08X",DSC_ad_FRAME_READ,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_X_TRIG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_X_TRIG        [%08X]: %08X",DSC_ad_ENC_X_TRIG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_X_POS, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_X_POS         [%08X]: %08X",DSC_ad_ENC_X_POS,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_Y_TRIG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_Y_TRIG        [%08X]: %08X",DSC_ad_ENC_Y_TRIG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_Y_POS, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_Y_POS         [%08X]: %08X",DSC_ad_ENC_Y_POS,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_SW_HW_VER, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   SW_HW_VER         [%08X]: %08X",DSC_ad_SW_HW_VER,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_PULSER_DEADTIME, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   PULSER_DEADTIME   [%08X]: %08X",DSC_ad_PULSER_DEADTIME,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_XY_EXTRA, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_XY_EXTRA      [%08X]: %08X",DSC_ad_ENC_XY_EXTRA,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_INDEX_X_REG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   INDEX_X_REG         [%08X]: %08X",DSC_ad_INDEX_X_REG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_INDEX_Y_REG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   INDEX_Y_REG         [%08X]: %08X",DSC_ad_INDEX_Y_REG,reg);
      
      if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_DA, 1, &reg)) < 0)
          return RLOG(result);
      fprintf(f, "\r\n   DA                  [%08X]: %08X", DSC_ad_DA, reg);

      n_reg = DSC_N_REG_CHANNEL * n_ch;
      if ((reg_buffer = (uint32*)Malloc(n_reg*sizeof(uint32))) == NULL)
         return ELOG(charEHW_NO_MEM,EHW_NO_MEM);

      if ((result = difra_read_32(dsc_tcp_sd, DSC_ChannelRegisters_Offset, n_reg, reg_buffer)) < 0)
         return RLOG(result);

      fprintf(f, "\r\n\r\n--> CHANNEL PARAMETERS REGISTERS:");
      fprintf (f, "\r\n=================================\r\n");

      fprintf(f, "\r\n   MISC_CHANNEL");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_MISC_CHANNEL;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   FILT");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_FILT;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   PULSER");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_PULSER;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ACQ_CTRL");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_CTRL;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ACQ_DELAY");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_DELAY;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ECHO_CTRL_0");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_0;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ECHO_CTRL_1");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_1;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   MULTITRACE");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_MULTITRACE;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   GAIN_CTRL_0");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_0;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   GAIN_CTRL_1");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_1;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_1_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_1_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_2_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_3_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_3_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_2_1_Y");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_1_Y;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_CTRL_3_Y");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_CTRL_3_Y;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
   }
}
__finally
{
   if (f != NULL) fclose(f);
   if (reg_buffer != NULL) free(reg_buffer);
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_PrintGlobalRegisters (void)
{
FILE *f=NULL;
uint32 reg;
int result;
//struct date d;
//struct time t;
time_t t;

   if (!DSC_Connected()) return EHW_NONE;

try
{
   if (!gb_no_hw)
   {
      if ((f = fopen("GB_REG.TXT","wb")) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

      time(&t);
      fprintf (f, "%s DifraScope Global Registers", ctime(&t));
      //getdate(&d);
      //gettime(&t);

      //fprintf (f, "%02d-%02d-%02d %02d:%02d:%02d  DifraScope Registers",
      //   d.da_day, d.da_mon, d.da_year,
      //   t.ti_hour, t.ti_min, t.ti_sec);
      fprintf (f, "\r\n=========================================\r\n");

      fprintf(f, "\r\n--> GLOBAL REGISTERS:");
      fprintf (f, "\r\n=====================\r\n");

      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
         return ELOG(charEHW_Acquire, EHW_Acquire);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_CTRL, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   CTRL              [%08X]: %08X",DSC_ad_CTRL,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_TRIG_STAT, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   TRIG_STAT         [%08X]: %08X",DSC_ad_TRIG_STAT,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ACQ_CTRL_GB, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ACQ_CTRL          [%08X]: %08X",DSC_ad_ACQ_CTRL_GB,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_TRIGGER_CTRL, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   TRIGGER_CTRL      [%08X]: %08X",DSC_ad_TRIGGER_CTRL,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_RD_PTR, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_RD_PTR      [%08X]: %08X",DSC_ad_FRAME_RD_PTR,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_PATTERN_LEN, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_PATTERN_LEN [%08X]: %08X",DSC_ad_PATTERN_LEN,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_CNT, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_CNT         [%08X]: %08X",DSC_ad_FRAME_CNT,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_FRAME_READ, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   FRAME_READ        [%08X]: %08X",DSC_ad_FRAME_READ,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_X_TRIG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_X_TRIG        [%08X]: %08X",DSC_ad_ENC_X_TRIG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_X_POS, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_X_POS         [%08X]: %08X",DSC_ad_ENC_X_POS,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_Y_TRIG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_Y_TRIG        [%08X]: %08X",DSC_ad_ENC_Y_TRIG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_Y_POS, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_Y_POS         [%08X]: %08X",DSC_ad_ENC_Y_POS,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_SW_HW_VER, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   SW_HW_VER         [%08X]: %08X",DSC_ad_SW_HW_VER,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_PULSER_DEADTIME, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   PULSER_DEADTIME   [%08X]: %08X",DSC_ad_PULSER_DEADTIME,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_ENC_XY_EXTRA, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   ENC_XY_EXTRA      [%08X]: %08X",DSC_ad_ENC_XY_EXTRA,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_INDEX_X_REG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   INDEX_X_REG         [%08X]: %08X",DSC_ad_INDEX_X_REG,reg);

      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_INDEX_Y_REG, 1, &reg)) < 0)
         return RLOG(result);
      fprintf(f, "\r\n   INDEX_Y_REG         [%08X]: %08X",DSC_ad_INDEX_Y_REG,reg);

      if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_DA, 1, &reg)) < 0)
          return RLOG(result);
      fprintf(f, "\r\n   DA                  [%08X]: %08X", DSC_ad_DA, reg);
   }
}
__finally
{
   if (f != NULL) fclose(f);
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_PrintChannelRegisters (void)
{
FILE *f=NULL;
uint32 dir, dir_buffer, *reg_buffer = NULL;
uint32 n_reg = DSC_N_REG_CHANNEL * DSCHW_N_CHANNEL;
int result, ch, n_ch;
//struct date d;
//struct time t;
time_t t;

   if (!DSC_Connected()) return EHW_NONE;

try
{
   if (!gb_no_hw)
   {
      n_ch = 8;
      if ((f = fopen("CH_REG.TXT","wb")) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

      time(&t);
      fprintf (f, "%s DifraScope Channel Registers", ctime(&t));
      //getdate(&d);
      //gettime(&t);

      //fprintf (f, "%02d-%02d-%02d %02d:%02d:%02d  DifraScope Registers",
      //   d.da_day, d.da_mon, d.da_year,
      //   t.ti_hour, t.ti_min, t.ti_sec);
      fprintf (f, "\r\n=========================================\r\n");

      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
         return ELOG(charEHW_Acquire, EHW_Acquire);

      if ((reg_buffer = (uint32*)Malloc(n_reg*sizeof(uint32))) == NULL)
         return ELOG(charEHW_NO_MEM,EHW_NO_MEM);

      if ((result = difra_read_32(dsc_tcp_sd, DSC_ChannelRegisters_Offset, n_reg, reg_buffer)) < 0)
         return RLOG(result);

      fprintf(f, "\r\n\r\n--> CHANNEL PARAMETERS REGISTERS:");
      fprintf (f, "\r\n=================================\r\n");

      fprintf(f, "\r\n   MISC_CHANNEL");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_MISC_CHANNEL;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   FILT");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_FILT;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   PULSER");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_PULSER;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ACQ_CTRL");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_CTRL;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ACQ_DELAY");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ACQ_DELAY;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ECHO_CTRL_0");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_0;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   ECHO_CTRL_1");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_ECHO_CTRL_1;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   MULTITRACE");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_MULTITRACE;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   GAIN_CTRL_0");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_0;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   GAIN_CTRL_1");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_GAIN_CTRL_1;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_1_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_1_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_2_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_3_X");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_3_X;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_2_1_Y");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_2_1_Y;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
      fprintf(f, "\r\n\r\n   WIN_CTRL_3_Y");
      fprintf(f, "\r\n-----------------------------------");
      for (ch=0; ch<n_ch; ch++)
      {
         dir = ch * DSC_N_REG_CHANNEL + DSC_ad_WIN_CTRL_3_Y;
         dir_buffer = dir - DSC_ChannelRegisters_Offset;
         if (dir_buffer >= n_reg)
            return ELOG(charEHW_NO_REG,EHW_NO_REG);
         if (ch > 9) fprintf(f, "\r\n      CANAL %d [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
         else fprintf(f, "\r\n      CANAL %d  [%08X]: %08X",ch, dir, reg_buffer[dir_buffer]);
      }
   }
}
__finally
{
   if (f != NULL) fclose(f);
   if (reg_buffer != NULL) free(reg_buffer);
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_PrintMemory (uint16 address, uint32 size, char *file)
{
FILE *f=NULL;
uint32 i, *mem = NULL;
int result, j, n_pos = 16;
//struct date d;
//struct time t;
time_t t;

   if (!DSC_Connected()) return EHW_NONE;

try
{
   if (!gb_no_hw)
   {
      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
         return ELOG(charEHW_Acquire, EHW_Acquire);

      if ((mem = (uint32*)Malloc(sizeof(uint32)*size)) == NULL)
         return ELOG(charEHW_NO_MEM,EHW_NO_MEM);

      if ((f = fopen(file,"wb")) == NULL) return ELOG(charEHW_FILE, EHW_FILE);

      if ((result = difra_read_32(dsc_tcp_sd, address, size, mem)) < 0)
         return RLOG(result);

      time(&t);
      fprintf (f, "%s DifraScope Memory", ctime(&t));
      //getdate(&d);
      //gettime(&t);

      //fprintf (f, "%02d-%02d-%02d %02d:%02d:%02d  DifraScope Memory",
      //   d.da_day, d.da_mon, d.da_year,
      //   t.ti_hour, t.ti_min, t.ti_sec);
      fprintf (f, "\r\n======================================\r\n");

      for (i=0; i<size;)
      {
         fprintf(f, "\r\n%08X:",(address+i)*4);
         for (j=0; j<n_pos; j++, i++) fprintf(f, " %08X",mem[i]);
      }
   }
}
__finally
{
   if (f != NULL) fclose(f);
   if (mem != NULL) free(mem);
   if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
}
	return EHW_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CMEM::CMEM (int address, int num_data)
   : CRegister(address, num_data)
{
   _mem.resize(num_data);
   _update = 1;
   _cmd = PROTOCOL_CMD_WR;
   _ptr_data = &_mem[0];
   _addr_start = 0;
   _addr_end = num_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CMEM::Reset (uint32 data)
{
int i;

   for (i=0; i< _mem.size(); i++) _mem[i] = 0xEEEEEEEE;//data;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CMEM::Load (uint32 *data, int32 addr, int size_data)
{
int i, j;

   if (addr + size_data > _mem.size())
      return ELOG(charEHW_SizeMemParameter, EHW_SizeMemParameter);
   for (j=0,i=addr; j<size_data; i++,j++)
   {
      if (_mem[i] != data[j]) _update = 1;
      _mem[i] = data[j];
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CMEM::SetAddressRange(uint16 addr_start, uint16 addr_end)
{
   if (addr_end <= addr_start) return ELOG(charEHW_SizeMemParameter, EHW_SizeMemParameter);
   if (addr_start != _addr_start) _update = 1;
   if (addr_end != _addr_end) _update = 1;
   _addr_start = addr_start;
   _addr_end = addr_end;
   _ptr_data = &_mem[_addr_start];
   _num_data = _addr_end - _addr_start;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_Connected(void) {return gb_ethernet_connected;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_GetTCPPort(void) {return gb_tcp_port;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_GetUDPPort(void) {return gb_udp_port;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
char *HW_GetIPAddress(void) {return gb_ip_address;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_CopyChannel(int ch)
{
int r, i, n_reg, n_ch = (int)hw_ch.size();
uint32 data;

   if (ch < 0 || ch >= n_ch) return ELOG(charEHW_RANGO,EHW_RANGO);

   for (i=0; i<n_ch; i++)
   {
      if (i != ch)
      {
         n_reg = hw_ch[i]->GetRegistersNumber();

         r = 0;
         // Register 0 --> MISC_CHANNEL
         data = hw_ch[ch]->MISC_CHANNEL->RED_FACTOR();
         hw_ch[i]->MISC_CHANNEL->RED_FACTOR(data);

         data = hw_ch[ch]->MISC_CHANNEL->NIAS();
         hw_ch[i]->MISC_CHANNEL->NIAS(data);

         data = hw_ch[ch]->MISC_CHANNEL->AT();
         hw_ch[i]->MISC_CHANNEL->AT(data);

         data = hw_ch[ch]->MISC_CHANNEL->HILO();
         hw_ch[i]->MISC_CHANNEL->HILO(data);

         data = hw_ch[ch]->MISC_CHANNEL->VID_RF();
         hw_ch[i]->MISC_CHANNEL->VID_RF(data);

         data = hw_ch[ch]->MISC_CHANNEL->COMPE();
         hw_ch[i]->MISC_CHANNEL->COMPE(data);
         r++;

         // Register 1 --> FILT
         r++;

         // Register 2 --> PULSER
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 3 --> ACQ_CTRL
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 4 --> ACQ_DELAY
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 5 --> ECHO_CTRL_0
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 6 --> ECHO_CTRL_1
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 7 --> MULTITRACE
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 8 --> GAIN_CTRL_0
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 9 --> GAIN_CTRL_1
//         if ((data = hw_ch[ch]->GetRegister(r)) < 0) {RLOG(result);}
//         else hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 10 --> WIN_1_X
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 11 --> WIN_2_X
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 12 --> WIN_3_X
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 13 --> WIN_2_1_Y
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

         // Register 14 --> WIN_CTRL_3_Y
         data = hw_ch[ch]->GetRegister(r);
         hw_ch[i]->SetRegister(data, r);
         r++;

//         for (; r < n_reg; r++)
//         {
//            if (r != 9)
//            {
//               if ((data = hw_ch[ch]->GetRegister(r)) < 0) {RLOG(result);}
//               else hw_ch[i]->SetRegister(data, r);
//            }
//         }
      }
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void HW_PrintFileConfig(FILE *f)
{
int i, next_ch;
bool flag_end, end_sequence;


   fprintf(f, "\r\n_____ HARDWARE GLOBAL REGISTERS ___________________________\r\n");
   hw_gb.PrintFileConfig(f);

   fprintf(f, "\r\n_____ HARDWARE CHANNELS REGISTERS _________________________\r\n");

   fprintf(f, "\r\nVirtual Channels Run Sequence");
   fprintf(f, "\r\n===========================================================\r\n");
   for (next_ch=i=0, flag_end=false; !flag_end && next_ch<hw_ch.size(); i++)
   {
      fprintf(f, "\r\nSEQUENCE %d: ", i);
      for (end_sequence = false; !end_sequence && next_ch<hw_ch.size();)
      {
         if (hw_ch[next_ch] != NULL)
         {
            if (hw_ch[next_ch]->MISC_CHANNEL->CONT() == 0)
            {
               end_sequence = true;
               fprintf(f, "(VCH_%d)", next_ch);
               next_ch = hw_ch[next_ch]->MISC_CHANNEL->NXT_PROG();
               if (next_ch == 0) flag_end = true;
            }
            else
            {
               fprintf(f, "(VCH_%d) --> ", next_ch);
               next_ch = hw_ch[next_ch]->MISC_CHANNEL->NXT_PROG();
               if (next_ch == 0)
               {
                  flag_end = true;
                  fprintf(f, "(VCH_%d) ...", next_ch);
               }
            }
         }
      }
   }

   fprintf(f, "\r\n\r\nVirtual Channels Configuration");
   fprintf(f, "\r\n===========================================================\r\n");
   for (next_ch=0, flag_end=false; !flag_end && next_ch<hw_ch.size();)
   {
      if (hw_ch[next_ch] != NULL)
      {
         fprintf(f, "\r\n-> HW Regiters Channel %d", next_ch);
         fprintf(f, "\r\n   ********************************************************");
         hw_ch[next_ch]->PrintFileConfig(f);
         next_ch = hw_ch[next_ch]->MISC_CHANNEL->NXT_PROG();
         if (next_ch == 0) flag_end = true;
      }
      else
      {
         fprintf(f, "\r\n-> HW Regiters Channel %d - Error, channel doesn't exist", next_ch);
         flag_end = true;
      }
   }
}







