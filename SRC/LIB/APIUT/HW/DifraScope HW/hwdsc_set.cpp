// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
// ======================================================================

#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_command.h"
#include "hwdsc_calc.h"
#include "hwdsc_load.h"
#include "hwdsc_config.h"
#include "hwdsc_range.h"
#include "hwdsc.h"
#include "log.h"
#include "tad.h"
#include "utils.h"

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <math.h>

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S -----------------
// ======================================================================

#include "hwdsc_error_code.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

// -----------------------------------------------------------------------------
/**
   ST_SetEncoderZero
   ===============
   Descripcion:
       Pone a cero el encoder

   Parametros:

   Devuelve: (Ver codigos de error en 'sterr_v2.h')
*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderZero(int encoder)
{
int result;

   if ((result = HW_ResetEncoderValue(encoder)) < 0) return RLOG(result);
   if ((result = HW_ResetEncoderIndex(encoder)) < 0) return RLOG(result);
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetAllEncoderZero(void)
{
int i, result;

	for (i=0; i<DSCHW_N_ENCODERS; i++)
   {
      if ((result = HW_ResetEncoderValue(i)) < 0) return RLOG(result);
      if ((result = HW_ResetEncoderIndex(i)) < 0) return RLOG(result);
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderTrigger (int encoder)
{
   if (encoder < 0 || encoder >= DSCHW_N_ENCODERS) return ELOG(charEHW_ENCODER,EHW_ENCODER);
   switch(encoder)
   {
   case 0:
      hw_gb.ENC_X_TRIG->TXE(1);
      hw_gb.ENC_Y_TRIG->TYE(0);
      break;
   case 1:
      hw_gb.ENC_X_TRIG->TXE(0);
      hw_gb.ENC_Y_TRIG->TYE(1);
      break;
   default: return ELOG(charEHW_ENCODER,EHW_ENCODER); break;
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderTriggerSteps (int data, int encoder)
{
int result;

   if (encoder < 0 || encoder >= DSCHW_N_ENCODERS) return ELOG(charEHW_ENCODER,EHW_ENCODER);
   switch(encoder)
   {
   case 0:
      if ((result = hw_gb.ENC_X_TRIG->TRIG_STEPS_X(data)) < 0)
         return RLOG(result);
      break;
   case 1:
      if ((result = result = hw_gb.ENC_Y_TRIG->TRIG_STEPS_Y(data)) < 0)
         return RLOG(result);
      break;
   default: return ELOG(charEHW_ENCODER,EHW_ENCODER); break;
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetAcqMode (int data, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   if ((result = hw_ch[ch]->MISC_CHANNEL->VID_RF(data)) < 0)
      return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetAttenuator (int data, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
//   if (data == 0) data = 1;
//   else data = 0;
   if ((result = hw_ch[ch]->MISC_CHANNEL->AT(data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetTriggerSource (int data)
{
   if (DSC_StartupHoldingTriggers()) data = 0;
   switch(data)
   {
   case TRG_SW:
   case TRG_SCAN_EXT:
   case TRG_SCAN_PRF:
   case TRG_SCAN_ENC: hw_gb.TRIGGER_CTRL->TRIG_SRC(data); break;
   case TRG_SCAN_SW: hw_gb.TRIGGER_CTRL->TRIG_SRC(0); break;
   default: return ELOG(charEHW_RANGO, EHW_RANGO); break;
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetTriggerLevelEnable (int data, int ch)
{
int result;
uint32 reg_delay;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
   if ((result = hw_ch[ch]->ECHO_CTRL_1->ECHOE(data)) < 0) return RLOG(result);
   if (hw_ch[ch]->ECHO_CTRL_1->ECHOE() == 1)
   {
      reg_delay = hw_ch[ch]->ACQ_DELAY->ACQ_DELAY();
      if ((result = hw_ch[ch]->ACQ_DELAY->ACQ_DELAY(0)) < 0)	return RLOG(result);
      if ((result = hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY(reg_delay)) < 0)	return RLOG(result);
   }
   else
   {
      reg_delay = hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY();
      if ((result = hw_ch[ch]->ACQ_DELAY->ACQ_DELAY(reg_delay)) < 0)	return RLOG(result);
      if ((result = hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY(0)) < 0)	return RLOG(result);
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetTriggerLevel (float data, int ch)
{
int result;
uint32 data_reg;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
//   if (hw_ch[ch]->MISC_CHANNEL->VID_RF() == 0) // RF
//      data_reg = Round32u(data * MAX_rgECHO_CTRL_1_ECHO_THRHD / (float)100.);
//   else
//      data_reg = Round32u(data * MAX_rgECHO_CTRL_1_ECHO_THRHD / (float)50.);
   data_reg = Round32u(data * MAX_rgECHO_CTRL_1_ECHO_THRHD / (float)200.);
   if ((result = hw_ch[ch]->ECHO_CTRL_1->ECHO_THRHD(data_reg)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetSignalTest (int data)
{
int result;

   if ((result = hw_gb.CTRL->TST(data)) < 0)	return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetProcessingType (int type, int n_signals, int ch)
{
int result;//, n_avr;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(type)
   {
   case 0: // NONE
   	if ((result = hw_ch[ch]->MULTITRACE->MULTITRACE_CONF(type)) < 0)
   		return RLOG(result);
      break;
   case 1: // AVERAGE
//      n_avr = Log2(n_signals);
   	if ((result = hw_ch[ch]->MULTITRACE->N_MEAN(n_signals)) < 0)
   		return RLOG(result);
   	if ((result = hw_ch[ch]->MULTITRACE->MULTITRACE_CONF(type)) < 0)
   		return RLOG(result);
      break;
   case 2: // EMI
   	if ((result = hw_ch[ch]->MULTITRACE->N_EMI(n_signals)) < 0)
   		return RLOG(result);
   	if ((result = hw_ch[ch]->MULTITRACE->MULTITRACE_CONF(type)) < 0)
   		return RLOG(result);
      break;
   }
   if ((result = DSC_SetPRF(gb_prf)) < 0) return RLOG(result);
   return EHW_NONE;
//   return RLOG(DSC_PRG());
}
/* -----------------------------------------------------------------------------
(Hz)
   -------------------------------------------------------------------------- */
int DSC_SetPRF (float data)
{
uint32 reg_trg, reg_hold;
int i, n_trigger, n_traces, result, n_vch_enabled, n_ch = (int)hw_ch.size();
bool flag_end;

   if (data <= 0) return ELOG(charEHW_RANGO, EHW_RANGO);
   reg_trg = Round32u(((float)1000000. / data) / (float)PRESCALER_TRIGGER_PERIOD);
   if ((result = hw_gb.TRIGGER_CTRL->TRIGGER_PERIOD(reg_trg)) < 0) return RLOG(result);

   gb_prf = data;

   // Calcula el número de disparos
   for (flag_end=false, n_trigger=0,i=n_vch_enabled=0; i<n_ch && !flag_end; i++)
   {
      if (hw_ch[i]->MISC_CHANNEL->CONT() == 0) flag_end = true;
      if (hw_ch[i]->MULTITRACE->MULTITRACE_CONF() == 0) n_trigger++;
      else
      {
         if (hw_ch[i]->MULTITRACE->MULTITRACE_CONF() == 1) n_traces = pow(2,(hw_ch[i]->MULTITRACE->N_MEAN() + 1));
         else n_traces = hw_ch[i]->MULTITRACE->N_EMI() + 1;
         n_trigger += n_traces;
      }
   }
   n_vch_enabled = i;

   data *= n_trigger;
   data *= (float)1.55;
   reg_hold = Round32u(((float)1000000. / data) / (float)DSC_PRESCALER_THOLD_FACTOR);

   for (i=0; i< n_vch_enabled; i++)
   {
      //if (hw_ch[i]->MULTITRACE->MULTITRACE_CONF() == 0)
      //{
      //   if ((result = hw_ch[i]->MULTITRACE->THOLD(0)) < 0) return RLOG(result);
      //}
      //else
      {
         if ((result = hw_ch[i]->MULTITRACE->THOLD(reg_hold)) < 0) return RLOG(result);
      }
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_SetMinSamplingFrequency (int ch)
//{
//int result;
//
//   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//   if ((result = hw_ch[ch]->ACQ_CTRL->DECIMATE_FACTOR(DSC_RangeMaxDecimationFactor() - 1)) < 0)
//      return RLOG(result);
//   return RLOG(DSC_PRG());
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_SetMaxSamplingFrequency (int ch)
//{
//int result;
//
//   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//   if ((result = hw_ch[ch]->ACQ_CTRL->DECIMATE_FACTOR(DSC_RangeMinDecimationFactor() - 1)) < 0)
//      return RLOG(result);
//   return RLOG(DSC_PRG());
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetSamplingFrequency (int data, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   data--;
   if (data < 0) data = 0;
   if ((result = hw_ch[ch]->ACQ_CTRL->DECIMATE_FACTOR(data)) < 0)	return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetAcqDelay (float data, int ch)
{
int result;
uint32 reg;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (hw_ch[ch]->ECHO_CTRL_1->ECHOE() == 1)
   {
      reg = Round32u((data * 1000) / DSC_PRESCALER_ACQ_DELAY);
      if ((result = hw_ch[ch]->ACQ_DELAY->ACQ_DELAY(0)) < 0)	return RLOG(result);
      if ((result = hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY(reg)) < 0)	return RLOG(result);
   }
   else
   {
      reg = Round32u((data * 1000) / DSC_PRESCALER_ACQ_DELAY);
      if ((result = hw_ch[ch]->ACQ_DELAY->ACQ_DELAY(reg)) < 0)	return RLOG(result);
      if ((result = hw_ch[ch]->ECHO_CTRL_0->ECHO_DELAY(0)) < 0)	return RLOG(result);
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetPulserEnable (int data)
{
int result;

   if ((result = hw_gb.CTRL->PULE(data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetExternalTriggerMask(int data)
{
   int result;

   if ((result = hw_gb.CTRL->ETM(data)) < 0) return RLOG(result);
   if ((result = DSC_PRG()) < 0) return RLOG(result);
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetPulseWidth (float pulse_width, int ch)
{
int result;
uint32 data_reg, prescaler;
bool fin;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);

   for (fin=false, prescaler=MIN_rgPULSER_PRESCALER; !fin && prescaler <= MAX_rgPULSER_PRESCALER; )
   {
      data_reg = Round32u((pulse_width - DSC_OFFSET_PULSER) / ((float)DSC_PRESCALER_PULSER * prescaler));
      if (  data_reg <= MAX_rgPULSER_PULSE_N_WIDTH &&
            data_reg <= MAX_rgPULSER_PULSE_P_WIDTH)
         fin = true;
      else prescaler++;
   }


   if (!fin) return ELOG(charEHW_RANGO, EHW_RANGO);
   if ((result = hw_ch[ch]->PULSER->PULSER_PRESCALER(prescaler)) < 0)
   	return RLOG(result);
   if ((result = hw_ch[ch]->PULSER->PULSE_N_WIDTH(data_reg)) < 0)
   	return RLOG(result);
   if ((result = hw_ch[ch]->PULSER->PULSE_P_WIDTH(Round32u(data_reg * gb_pulse_p_width_factor))) < 0)//data_reg)) < 0)
//   if ((result = hw_ch[ch]->PULSER->PULSE_P_WIDTH(MAX_rgPULSER_PULSE_P_WIDTH-50)) < 0)//data_reg)) < 0)
//   if ((result = hw_ch[ch]->PULSER->PULSE_P_WIDTH(50)) < 0)//data_reg)) < 0)
   	return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetPulsesNumber (int n_pulses, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);

   if ((result = hw_ch[ch]->PULSER->TRAIN_LENGTH(n_pulses)) < 0)
   	return RLOG(result);
   if (n_pulses > 1)
   {
      if ((result = hw_ch[ch]->PULSER->PUL_MOD(1)) < 0)
      	return RLOG(result);
   }
   else
   {
      if ((result = hw_ch[ch]->PULSER->PUL_MOD(0)) < 0)
      	return RLOG(result);
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetReductionFactor (int data, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (data > 1)
   {
      if ((result = hw_ch[ch]->MISC_CHANNEL->COMPE(1)) < 0)
   	   return RLOG(result);
      if ((result = hw_ch[ch]->MISC_CHANNEL->RED_FACTOR(data)) < 0)
      	return RLOG(result);
   }
   else
   {
      if ((result = hw_ch[ch]->MISC_CHANNEL->COMPE(0)) < 0)
   	   return RLOG(result);
      if ((result = hw_ch[ch]->MISC_CHANNEL->RED_FACTOR(1)) < 0)
      	return RLOG(result);
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetGateEnable (int gate, int data, int ch)
{
int result;

	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
	if ((result = hw_ch[ch]->SetGateEnable(gate,data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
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
int DSC_SetLinkedGate (int data, int ch)
{
int result;

	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if ((result = hw_ch[ch]->WIN_CTRL_3_Y->W_LNK(data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetGateType (int gate, int data, int ch)
{
int result;

	if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if ((result = hw_ch[ch]->SetGateType(gate, data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**
0 -> Neative
1 -> Positive
*/
// -----------------------------------------------------------------------------
int DSC_SetGateAlarm (int gate, int data, int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(gate)
   {
   case 0: hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_0(data); break;
   case 1: hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_1(data); break;
   case 2: hw_ch[ch]->WIN_CTRL_3_Y->W_P_N_G_2(data); break;
   default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_SetGateStartSamples (int gate, int data, int ch)
//{
//   int result;
//
//   if ((result = DSC_LoadGateStartSamples(gate, data, ch)) < 0) return RLOG(result);
//   if ((result = DSC_PRG()) < 0) return RLOG(result);
//   return EHW_NONE;
//   //if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//   //if (data < 0) data = 0;
//   //switch(gate)
//   //{
//   //case 0:
//   //   hw_ch[ch]->WIN_1_X->WIN_1_START(data);
//   //   hw_ch[ch]->WIN_1_X->HW_WIN_1_START(data);
//   //   break;
//   //case 1:
//   //   hw_ch[ch]->WIN_2_X->WIN_2_START(data);
//   //   hw_ch[ch]->WIN_2_X->HW_WIN_2_START(data);
//   //   break;
//   //case 2:
//   //   hw_ch[ch]->WIN_3_X->WIN_3_START(data);
//   //   hw_ch[ch]->WIN_3_X->HW_WIN_3_START(data);
//   //   break;
//   //default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
//   //}
//   //return RLOG(DSC_PRG());
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int DSC_SetWidthGate (int gate, int data, int ch)
//{
//   int result;
//
//   if ((result = DSC_LoadGateWidthSamples(gate, data, ch)) < 0) return RLOG(result);
//   if ((result = DSC_PRG()) < 0) return RLOG(result);
//   return EHW_NONE;
//
//   //if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
//   //if (data < 0) data = 5;
//   //switch(gate)
//   //{
//   //case 0:
//   //   hw_ch[ch]->WIN_1_X->WIN_1_LENGTH(data);
//   //   hw_ch[ch]->WIN_1_X->HW_WIN_1_LENGTH(data);
//   //   break;
//   //case 1:
//   //   hw_ch[ch]->WIN_2_X->WIN_2_LENGTH(data);
//   //   hw_ch[ch]->WIN_2_X->HW_WIN_2_LENGTH(data);
//   //   break;
//   //case 2:
//   //   hw_ch[ch]->WIN_3_X->WIN_3_LENGTH(data);
//   //   hw_ch[ch]->WIN_3_X->HW_WIN_3_LENGTH(data);
//   //   break;
//   //default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
//   //}
//   //return RLOG(DSC_PRG());
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetThresholdGate (int gate, int data, int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   switch(gate)
   {
	case 0: hw_ch[ch]->WIN_2_1_Y->WIN_1_THRHLD(data); break;
	case 1: hw_ch[ch]->WIN_2_1_Y->WIN_2_THRHLD(data); break;
	case 2: hw_ch[ch]->WIN_CTRL_3_Y->WIN_3_THRHLD(data); break;
	default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetCATEnable (int data, int ch)
{
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
	if ((result = hw_ch[ch]->GAIN_CTRL_1->ATCE(data)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**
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
*/
// -----------------------------------------------------------------------------
//int DSC_SetAnalogGain (float data, int ch)
//{
//uint32 analog_gain, hi_gain;
//int result;
//
//   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
//   if (data < DSC_MIN_ANALOG_GAIN || data > DSC_MAX_ANALOG_GAIN)
//      return ELOG(charEHW_RANGO,EHW_RANGO);
//   analog_gain = dBToDA (data);
//
//   // Alta Ganancia
//   if (data <= 48) hi_gain = 0;
//   else hi_gain = 1;
//
//   // Rango dinamico: 0 < Ganancia <= 48
//   if (data >= 0 && data <= 48)
//   {
//      analog_gain_db = data;
//      hi_gain = 0;
//   }
//   // Rango dinamico: 48 < Ganancia <= 60
//   else if (data > 48 && data <= 60)
//   {
//      analog_gain_db = data - 12.;
//      hi_gain = 1;
//   }
//   // Rango dinamico: 60 < Ganancia
//   else return ELOG(charEHW_RANGO,EHW_RANGO);
//
//   //Escribo la ganancia
//   if ((result = hw_ch[ch]->GAIN_CTRL_0->STATIC_ANALOG_GAIN(analog_gain)) < 0) return RLOG(result);
//   if ((result = hw_ch[ch]->MISC_CHANNEL->HILO(hi_gain)) < 0) return RLOG(result);
//   if (result < 0)
//   {
//      hw_ch[ch]->GAIN_CTRL_0->Restore();
//      hw_ch[ch]->MISC_CHANNEL->Restore();
//   }
//	return RLOG(DSC_PRG());
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetGain (float data, int ch)
{
int result;

   if ((result = DSC_LoadGain(data, ch)) < 0) return RLOG(result)
   if ((result = DSC_PRG()) < 0) return RLOG(result)
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetTGC (std::vector<unsigned char> &gain_register, uint32 atce, uint32 atc_step_time, uint32 atc_static_steps, uint32 static_analog_gain, uint32 static_digital_gain, int ch)
{
int result;

   if ((result = DSC_LoadTGC (gain_register, atce, atc_step_time, atc_static_steps, static_analog_gain, static_digital_gain, ch)) < 0)
      return RLOG(result)
   if ((result = DSC_PRG()) < 0) return RLOG(result)
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetHWRFFilter (float low_frequency, float high_frequency, int ch)
{
int result;

   if ((result = DSC_LoadHWRFFilter(low_frequency, high_frequency, ch)) < 0)
      return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetSWRFFilter (float low_frequency, float high_frequency, int ch)
{
int i, factor=0;
std::vector<short> fir_coeff;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (hw_ch[ch]->sw_fir_coefficients.size() != DSC_SW_FIR_COEF_NUM)
      hw_ch[ch]->sw_fir_coefficients.resize(DSC_SW_FIR_COEF_NUM);
   if (hw_ch[ch]->sw_fir_coefficients_fft.size() != DSC_SW_FIR_COEF_NUM)
      hw_ch[ch]->sw_fir_coefficients_fft.resize(DSC_SW_FIR_COEF_NUM);
   fir_coeff.resize(DSC_SW_FIR_COEF_NUM);
   factor = DSC_CalculaFiltro (  low_frequency * (float)1000.,
                                 high_frequency * (float)1000.,
                                 DSC_GetSamplingFrequency(ch) * (float)1000.,
                                 DSC_SW_FIR_COEF_NUM,
                                 DSC_FIR_COEF_BIT_NUM,
                                 &fir_coeff[0],
                                 &hw_ch[ch]->sw_fir_factor,
                                 hw_ch[ch]->sw_fir_coefficients_fft);

   for (i=0; i<DSC_SW_FIR_COEF_NUM; i++)
      hw_ch[ch]->sw_fir_coefficients[i] = (float)fir_coeff[i];
   return EHW_NONE;

}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetHWRFUnitFilter (int ch)
{
   int result;

   if ((result = DSC_LoadHWRFUnitFilter(ch)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetSWRFUnitFilter (int ch)
{
//uint32 coef_reg[DSC_FIR_COEF_NUM];
//short *ptr_coef;
int i, factor=0;
std::vector<short> fir_coeff;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);

   if (gb_dsc_bandwidth_system != 1 && gb_dsc_rf_filter_limit_low > 0)
   {
      if (hw_ch[ch]->sw_fir_coefficients.size() != DSC_SW_FIR_COEF_NUM)
         hw_ch[ch]->sw_fir_coefficients.resize(DSC_SW_FIR_COEF_NUM);
      fir_coeff.resize(DSC_SW_FIR_COEF_NUM);
      factor = DSC_CalculaFiltro (  (float)gb_dsc_rf_filter_limit_low,
                                    DSC_MAX_STD_FIRFilter_Frequency * (float)1000.,
                                    DSC_GetSamplingFrequency(ch) * (float)1000.,
                                    DSC_SW_FIR_COEF_NUM,
                                    DSC_FIR_COEF_BIT_NUM,
                                    &fir_coeff[0],
                                    &hw_ch[ch]->sw_fir_factor,
                                    hw_ch[ch]->sw_fir_coefficients_fft);
      for (i=0; i<DSC_SW_FIR_COEF_NUM; i++)
         hw_ch[ch]->sw_fir_coefficients[i] = (float)fir_coeff[i];
   }
   else
   {
      for (i=0; i<DSC_SW_FIR_COEF_NUM; i++)
      {
         if(i == DSC_SW_FIR_COEF_NUM / 2 - 2) hw_ch[ch]->sw_fir_coefficients[i] = (double)0x7FFF;
         else hw_ch[ch]->sw_fir_coefficients[i] = (double)0;
      }
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetPulseAmplitude (int data)
{
int result;

   if ((result = hw_gb.SetPulseAmplitude(data,1)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderTableEnabled(unsigned char index_sel, unsigned char encoder_sel, int index_offset, int index_start, int index_end, unsigned long index_interval, unsigned char reset_encoder_enabled, unsigned long filter_encoder_value, unsigned short log_enabled)
{
    int result;

    if ((result = hw_gb.SetEncoderStepTableEnabled(index_sel, encoder_sel, index_offset, index_start, index_end, index_interval, reset_encoder_enabled, filter_encoder_value, log_enabled)) < 0) return RLOG(result);
    return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderStepTableDisabled(void)
{
    int result;

    if ((result = hw_gb.SetEncoderStepTableDisabled()) < 0) return RLOG(result);
    return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetEncoderStepTable(short * table_encoder_steps, short* table_start_lines, unsigned short n_data)
{
    int result;

    if ((result = hw_gb.SetEncoderStepTable(table_encoder_steps, table_start_lines, n_data)) < 0) return RLOG(result);
    return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_SetAcqTime (float data, int ch)
{
int result;

   if ((result = DSC_LoadAcqTime (data, ch)) < 0) return RLOG(result);
   return RLOG(DSC_PRG());
}
// -----------------------------------------------------------------------------
/**
KHz
*/
// -----------------------------------------------------------------------------
int DSC_SetHWRFFilterLimitLow (int data)
{
   gb_dsc_rf_filter_limit_low = data;
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void DSC_ResetBandwidthSystem(void)
{
   gb_dsc_bandwidth_system = 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void DSC_SetLowFrequencySystem (void)
{
   gb_dsc_bandwidth_system = 1;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void DSC_SetStandardFrequencySystem (void)
{
   gb_dsc_bandwidth_system = 2;
}




