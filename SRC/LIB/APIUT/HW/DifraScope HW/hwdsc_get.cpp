// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <math.h>
//#include <winsock2.h>

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
// ======================================================================

#include "log.h"
#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_calc.h"
#include "hwdsc_config.h"
#include "hwdsc_error_code.h"
#include "hwdsc_comm.h"
#include "hwdsc.h"
#include "utils.h"
#include "eth_global.h"

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S -----------------
// ======================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetGain (int ch)
{
uint32 analog_gain, digital_gain, hi_gain;
float analog_gain_db, digital_gain_db;

   if (ch < 0 || ch >= hw_ch.size()) return (float)ELOG(charEHW_CH, EHW_CH);

   analog_gain = hw_ch[ch]->GAIN_CTRL_0->STATIC_ANALOG_GAIN();
   digital_gain = hw_ch[ch]->GAIN_CTRL_0->STATIC_DIGITAL_GAIN();
   hi_gain = hw_ch[ch]->MISC_CHANNEL->HILO();

   analog_gain_db = DSC_DATodB(analog_gain);
   if (digital_gain > 0)
      digital_gain_db = (float)20. * (float)log10(digital_gain / (float)64.);
   else digital_gain_db = 0;
   if (hi_gain) digital_gain_db += 12;

   return digital_gain_db + analog_gain_db;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetAcqMode (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->MISC_CHANNEL->VID_RF();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetAttenuator (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->MISC_CHANNEL->AT();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetAScanDataNumber (int ch)
{
int result, n_samples, reductor_factor;//, decimation_factor;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   // Número de muestras programadas
   n_samples = hw_ch[ch]->ACQ_CTRL->SCAN_LENGTH();
   reductor_factor = hw_ch[ch]->MISC_CHANNEL->RED_FACTOR();
   if (reductor_factor < 2) result = n_samples;
   else result = RoundUp32((float)n_samples / (float)(reductor_factor + (float)1.)) * 2;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetTriggerLevelEnable (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->ECHO_CTRL_1->ECHOE();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetTriggerLevel (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return (float)ELOG(charEHW_CH, EHW_CH);
   return (float)hw_ch[ch]->ECHO_CTRL_1->ECHO_THRHD() * (float)100. / (float)MAX_rgECHO_CTRL_1_ECHO_THRHD;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetEncoderTriggerSteps (int encoder)
{
int result;

   if (encoder < 0 || encoder >= DSCHW_N_ENCODERS) return ELOG(charEHW_ENCODER,EHW_ENCODER);
   switch(encoder)
   {
   case 0:
      result = hw_gb.ENC_X_TRIG->TRIG_STEPS_X();
      break;
   case 1:
      result = hw_gb.ENC_Y_TRIG->TRIG_STEPS_Y();
      break;
   default: return ELOG(charEHW_ENCODER,EHW_ENCODER); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetReductionFactor (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->MISC_CHANNEL->RED_FACTOR();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetPRF (void)
{
   return (float)1000000. / ((float)hw_gb.TRIGGER_CTRL->TRIGGER_PERIOD() * (float)PRESCALER_TRIGGER_PERIOD);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetProcessingType (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->MULTITRACE->MULTITRACE_CONF();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetProcessingNSignals (int type, int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);

   switch(type)
   {
   // Average
   case 1: return (int)pow((float)2, (hw_ch[ch]->MULTITRACE->N_MEAN() + 1));
   // EMI Filter
   case 2: return hw_ch[ch]->MULTITRACE->N_EMI() + 2;
   default: return ELOG(charEHW_RANGO,EHW_RANGO);
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetEMIFilterNSignalsRegister (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->MULTITRACE->N_EMI();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetAverageNSignalsRegister (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
//   return pow(2,hw_ch[ch]->MULTITRACE->N_MEAN()+1);
   return hw_ch[ch]->MULTITRACE->N_MEAN();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetDownSamplingFactor (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   return hw_ch[ch]->ACQ_CTRL->DECIMATE_FACTOR() + 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetSamplingFrequency (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return (float)ELOG(charEHW_CH, EHW_CH);
   return (float)DSC_FCLK / (float)(hw_ch[ch]->ACQ_CTRL->DECIMATE_FACTOR() + 1);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetAcqDelay (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return (float)ELOG(charEHW_RANGO,EHW_RANGO);
   if (hw_ch[ch]->ECHO_CTRL_1->ECHOE() == 1)
      return hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY() * DSC_PRESCALER_ACQ_DELAY / (float)1000.;
   else
      return hw_ch[ch]->ACQ_DELAY->ACQ_DELAY() * DSC_PRESCALER_ACQ_DELAY / (float)1000.;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetPulserEnable (void)
{
   return hw_gb.CTRL->PULE();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetExternalTriggerMask(void)
{
   return hw_gb.CTRL->ETM();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetPulsesNumber (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   return hw_ch[ch]->PULSER->TRAIN_LENGTH();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetPulseWidth (int ch)
{
uint32 prescaler;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   prescaler = hw_ch[ch]->PULSER->PULSER_PRESCALER();
   return (hw_ch[ch]->PULSER->PULSE_N_WIDTH() + DSC_OFFSET_PULSER) * prescaler;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetSignalTest (void)
{
   return hw_gb.CTRL->TST();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetGateEnable (int gate, int ch)
{
	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   return RLOG(hw_ch[ch]->GetGateEnable(gate));
}
// -----------------------------------------------------------------------------
/**
Ligada las ventanas 2 y 3 a la ventana 1.
00 -> No ligadas
01 -> Ventana 2 ligada a la 1.
10 -> Ventana 3 ligada a la 1.
11 -> Ventanas 2 y 3 ligadas a la 1.
*/
// -----------------------------------------------------------------------------
int DSC_GetLinkedGate (int ch)
{
	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   return hw_ch[ch]->WIN_CTRL_3_Y->W_LNK();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetGateType (int gate, int ch)
{
	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (gate < 0 || gate >= DSCHW_N_GATES) return ELOG(charEHW_RANGO,EHW_RANGO);
   return hw_ch[ch]->GetGateType(gate);
}
// -----------------------------------------------------------------------------
/**
0 -> Neative
1 -> Positive
*/
// -----------------------------------------------------------------------------
int DSC_GetGateAlarm (int gate, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(gate)
   {
   case 0: result = hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_0(); break;
   case 1: result = hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_1(); break;
   case 2: result = hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_2(); break;
   default: result = ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetStartGate (int gate, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(gate)
   {
   case 0: result = hw_ch[ch]->WIN_1_X->WIN_1_START(); break;
   case 1: result = hw_ch[ch]->WIN_2_X->WIN_2_START(); break;
   case 2: result = hw_ch[ch]->WIN_3_X->WIN_3_START(); break;
   default: result = ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetStartSampleGate (int gate, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);

   switch(gate)
   {
   case 0: result = hw_ch[ch]->WIN_1_X->WIN_1_START(); break;
   case 1: result = hw_ch[ch]->WIN_2_X->WIN_2_START(); break;
   case 2: result = hw_ch[ch]->WIN_3_X->WIN_3_START(); break;
   default: result = ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetGateWidthSamples (int gate, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(gate)
   {
   case 0: result = hw_ch[ch]->WIN_1_X->WIN_1_LENGTH(); break;
   case 1: result = hw_ch[ch]->WIN_2_X->WIN_2_LENGTH(); break;
   case 2: result = hw_ch[ch]->WIN_3_X->WIN_3_LENGTH(); break;
   default: result = ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_GetWidthSamplesGate (int gate, int ch)
//{
//float result;
//
//   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//
//   switch(gate)
//   {
//   case 0: result = hw_ch[ch]->WIN_1_X->WIN_1_LENGTH(); break;
//   case 1: result = hw_ch[ch]->WIN_2_X->WIN_2_LENGTH(); break;
//   case 2: result = hw_ch[ch]->WIN_3_X->WIN_3_LENGTH(); break;
//   default: result = ELOG(charEUT_NO_GATE,EUT_NO_GATE); break;
//   }
//   return result;
//}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetThresholdGate (int gate, int ch)
{
int result;

	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);

	switch(gate)
	{
	case 0: result = hw_ch[ch]->WIN_2_1_Y->WIN_1_THRHLD(); break;
	case 1: result = hw_ch[ch]->WIN_2_1_Y->WIN_2_THRHLD(); break;
	case 2: result = hw_ch[ch]->WIN_CTRL_3_Y->WIN_3_THRHLD(); break;
   default: result = ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//short int DSC_GetThresholdADGate (int gate, int ch)
//{
//short int result = 0;
//
//   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//   switch(gate)
//   {
//   case 0: result = (short int)hw_ch[ch]->WIN_2_1_Y->WIN_1_THRHLD(); break;
//   case 1: result = (short int)hw_ch[ch]->WIN_2_1_Y->WIN_2_THRHLD(); break;
//   case 2: result = (short int)hw_ch[ch]->WIN_CTRL_3_Y->WIN_3_THRHLD(); break;
//   default: result = (short int)ELOG(charEHW_RANGO,EHW_RANGO); break;
//   }
//   return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetCATEnable (int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
	return hw_ch[ch]->GAIN_CTRL_1->ATCE();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetPulseAmplitude (void)
{
   return hw_gb.GetPulseAmplitude();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetPulseAmplitudeCode (void)
{
   return hw_gb.GetPulseAmplitudeCode();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_UpdateVersion(void)
{
    int result;
    uint32 reg, aux;

    if (!gb_no_hw)
    {
        try
        {
            if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
                return ELOG(charEHW_Acquire, EHW_Acquire);

            if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_SW_HW_VER, 1, &reg)) < 0)
                return RLOG(result);
        }
        __finally
        {
            if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
        }

        aux = reg & 0xFFFF;
        hw_gb.SW_HW_VER->HW(aux);

        aux = (reg >> 16) & 0xFFFF;
        hw_gb.SW_HW_VER->SW(aux);
    }
    return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetSWVersion (int *branch, int *major, int *minor)
{
int result;
uint32 reg, aux;

   if (branch != NULL) *branch = 0;
   if (major != NULL) *major = 0;
   if (minor != NULL) *minor = 0;
   if (!gb_no_hw && !hw_gb.SW_HW_VER->UpdateSW()) DSC_UpdateVersion();
   //{
   //   try
   //   {
   //      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
   //         return ELOG(charEHW_Acquire, EHW_Acquire);

   //      if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_SW_HW_VER, 1, &reg)) < 0)
   //         return RLOG(result);
   //   }
   //   __finally
   //   {
   //      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   //   }

   //   aux = reg & 0xFFFF;
   //   hw_gb.SW_HW_VER->HW(aux);

   //   aux = (reg >> 16 ) & 0xFFFF;
   //   hw_gb.SW_HW_VER->SW(aux);
   //}
   if (branch != NULL) *branch = hw_gb.SW_HW_VER->BRANCH_SW();
   if (major != NULL) *major = hw_gb.SW_HW_VER->MAJOR_SW();
   if (minor != NULL) *minor = hw_gb.SW_HW_VER->MINOR_SW();
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//unsigned short DSC_GetSWVersionRegister (void)
//{
//int result;
//uint32 reg, aux;
//
//   if (!gb_no_hw && !hw_gb.SW_HW_VER->UpdateSW())
//   {      
//      try
//      {
//         if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
//            return ELOG(charEHW_Acquire, EHW_Acquire);
//
//         if ((result = difra_read_32(dsc_tcp_sd, DSC_ad_SW_HW_VER, 1, &reg)) < 0)
//            return RLOG(result);
//      }
//      __finally
//      {
//         if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
//      }
//
//      aux = reg & 0xFFFF;
//      hw_gb.SW_HW_VER->HW(aux);
//
//      aux = (reg >> 16 ) & 0xFFFF;
//      hw_gb.SW_HW_VER->SW(aux);
//   }
//   return hw_gb.SW_HW_VER->SW();
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short DSC_GetHWVersionRegister (void)
{
int result;
//uint32 reg, aux;

   //if (!gb_no_hw && !hw_gb.SW_HW_VER->UpdateHW())
   //{
   //   try
   //   {
   //      if (gb_plock_tcp != NULL && !gb_plock_tcp->Acquire(CS_RD))
   //         return ELOG(charEHW_Acquire, EHW_Acquire);
   //   
   //      if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_SW_HW_VER, 1, &reg)) < 0)
   //         return RLOG(result);
   //   }
   //   __finally
   //   {
   //      if (gb_plock_tcp != NULL) gb_plock_tcp->Release();
   //   }

   //   aux = reg & 0xFFFF;
   //   hw_gb.SW_HW_VER->HW(aux);

   //   aux = (reg >> 16 ) & 0xFFFF;
   //   hw_gb.SW_HW_VER->SW(aux);
   //}
    if ((result = DSC_GetHWVersion(NULL, NULL, NULL)) < 0) return RLOG(result);
    return hw_gb.SW_HW_VER->HW();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetHWVersion (int *branch, int *major, int *minor)
{
int result;
uint32 reg, aux;

   if (branch != NULL) *branch = 0;
   if (major != NULL) *major = 0;
   if (minor != NULL) *minor = 0;
   if (!gb_no_hw && !hw_gb.SW_HW_VER->UpdateSW()) DSC_UpdateVersion();
   //{
   //   if ((result = difra_read_32(dsc_tcp_sd,DSC_ad_SW_HW_VER, 1, &reg)) < 0)
   //      return RLOG(result);
   //   aux = reg & 0xFFFF;
   //   hw_gb.SW_HW_VER->HW(aux);

   //   aux = (reg >> 16 ) & 0xFFFF;
   //   hw_gb.SW_HW_VER->SW(aux);
   //}
    if (branch != NULL) *branch = hw_gb.SW_HW_VER->BRANCH_HW();
    if (major != NULL) *major = hw_gb.SW_HW_VER->MAJOR_HW();
    if (minor != NULL) *minor = hw_gb.SW_HW_VER->MINOR_HW();
    return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetHWRFFilterLimitLow (void)
{
   if (gb_dsc_bandwidth_system == 1) return 0;
   else return gb_dsc_rf_filter_limit_low;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetHWRFFilterCoefficients (vector<short int> &coefficients, int ch)
{
   if (ch < 0 || ch >= hw_ch.size())
   {
      coefficients.clear();
      return ELOG(charEHW_RANGO,EHW_RANGO);
   }
   coefficients = hw_ch[ch]->fir_coefficients;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_GetSWRFFilterFactor (int ch)
{
   if (ch < 0 || ch >= hw_ch.size())
      return (float)ELOG(charEHW_RANGO,EHW_RANGO);
   return hw_ch[ch]->sw_fir_factor;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetSWRFFilterCoefficients (vector<float> &coefficients, int ch)
{
   if (ch < 0 || ch >= hw_ch.size())
   {
      coefficients.clear();
      return ELOG(charEHW_RANGO,EHW_RANGO);
   }
   coefficients = hw_ch[ch]->sw_fir_coefficients;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_GetSWRFFilterCoefficientsFFT (vector<float> &coefficients_fft, int ch)
{
   if (ch < 0 || ch >= hw_ch.size())
   {
      coefficients_fft.clear();
      return ELOG(charEHW_RANGO,EHW_RANGO);
   }
   coefficients_fft = hw_ch[ch]->sw_fir_coefficients_fft;
   return EHW_NONE;
}


