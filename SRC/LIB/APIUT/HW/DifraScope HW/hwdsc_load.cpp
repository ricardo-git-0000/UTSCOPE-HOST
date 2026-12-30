// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
// ======================================================================

#include "hwdsc_reg_ch.h"
#include "hwdsc_reg_gb.h"
#include "hwdsc_command.h"
#include "hwdsc_calc.h"
#include "hwdsc_range.h"
#include "hwdsc.h"
#include "log.h"
#include "tad.h"
#include "utils.h"

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <stdio.h>
#include <math.h>

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S -----------------
// ======================================================================

#include "hwdsc_error_code.h"

/* _____________________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadGateStartSamples (int gate, int data, int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   if (data < 0) data = 0;
   switch(gate)
   {
   case 0:
      hw_ch[ch]->WIN_1_X->WIN_1_START(data);
      hw_ch[ch]->WIN_1_X->HW_WIN_1_START(data);
      break;
   case 1:
      hw_ch[ch]->WIN_2_X->WIN_2_START(data);
      hw_ch[ch]->WIN_2_X->HW_WIN_2_START(data);
      break;
   case 2:
      hw_ch[ch]->WIN_3_X->WIN_3_START(data);
      hw_ch[ch]->WIN_3_X->HW_WIN_3_START(data);
      break;
   default: return ELOG(charEHW_RANGO,EHW_RANGO); break;
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadGateWidthSamples(int gate, int data, int ch)
{
   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO, EHW_RANGO);
   if (data < 0) data = 5;
   switch (gate)
   {
   case 0:
      hw_ch[ch]->WIN_1_X->WIN_1_LENGTH(data);
      hw_ch[ch]->WIN_1_X->HW_WIN_1_LENGTH(data);
      break;
   case 1:
      hw_ch[ch]->WIN_2_X->WIN_2_LENGTH(data);
      hw_ch[ch]->WIN_2_X->HW_WIN_2_LENGTH(data);
      break;
   case 2:
      hw_ch[ch]->WIN_3_X->WIN_3_LENGTH(data);
      hw_ch[ch]->WIN_3_X->HW_WIN_3_LENGTH(data);
      break;
   default: return ELOG(charEHW_RANGO, EHW_RANGO); break;
   }
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadAcqTime (float data, int ch)
{
int n_samples, result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO,EHW_RANGO);
   n_samples = Round32(data * DSC_GetSamplingFrequency(ch));
   if ((result = hw_ch[ch]->ACQ_CTRL->SCAN_LENGTH(n_samples)) < 0) return RLOG(result);

   hw_ch[ch]->WIN_1_X->HW_WIN_1_LENGTH(hw_ch[ch]->WIN_1_X->WIN_1_LENGTH());
   hw_ch[ch]->WIN_2_X->HW_WIN_2_LENGTH(hw_ch[ch]->WIN_2_X->WIN_2_LENGTH());
   hw_ch[ch]->WIN_3_X->HW_WIN_3_LENGTH(hw_ch[ch]->WIN_3_X->WIN_3_LENGTH());

   hw_ch[ch]->WIN_1_X->HW_WIN_1_START(hw_ch[ch]->WIN_1_X->WIN_1_START());
   hw_ch[ch]->WIN_2_X->HW_WIN_2_START(hw_ch[ch]->WIN_2_X->WIN_2_START());
   hw_ch[ch]->WIN_3_X->HW_WIN_3_START(hw_ch[ch]->WIN_3_X->WIN_3_START());

   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadGain (float data, int ch)
{
uint32 analog_gain, digital_gain=64, hi_gain;
float digital_gain_db, analog_gain_db, digital_gain_dec;
int result;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
	try
	{
		// Rango dinamico: 0 < Ganancia <= 48
		if (data >= 0 && data <= 48) analog_gain_db = data;
		// Rango dinamico: 48 < Ganancia <= 60
		else if (data > 48 && data <= 60) analog_gain_db = data - (float)12.;
		// Rango dinamico: 60 < Ganancia
		else analog_gain_db = (float)48.;

		analog_gain = DSC_dBToDA (analog_gain_db);

		// Alta Ganancia
		if (data <= 48) hi_gain = 0;
		else if (data > 48 && data <= 60) hi_gain = 1;
		else // Ganancia Digital
		{
			digital_gain_db = data - 60; //dB
      	digital_gain_dec = (float)pow((int)10,(float)digital_gain_db/(float)20.);
      	digital_gain = Round32u(digital_gain_dec * 64); // 2^6
			hi_gain = 1;
		}

		//Escribo la ganancia
      if ((result = hw_ch[ch]->GAIN_CTRL_0->STATIC_ANALOG_GAIN(analog_gain)) < 0) return RLOG(result);
      if ((result = hw_ch[ch]->GAIN_CTRL_0->STATIC_DIGITAL_GAIN(digital_gain)) < 0) return RLOG(result);
      if ((result = hw_ch[ch]->MISC_CHANNEL->HILO(hi_gain)) < 0) return RLOG(result);
	}
   __finally
   {
   	if (result < 0)
      {
      	hw_ch[ch]->GAIN_CTRL_0->Restore();
         hw_ch[ch]->MISC_CHANNEL->Restore();
      }
   }
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadTGC ( vector<unsigned char> &gain_register,
                  uint32 atce,
                  uint32 atc_step_time,
//                  uint32 atc_addr_start,
//                  uint32 atc_addr_end,
                  uint32 atc_static_steps,
                  uint32 static_analog_gain,
                  uint32 static_digital_gain,
                  int ch)
{
int i, result;
//uint32 data_uint32;
unsigned char *ptr_uchar = NULL;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_CH, EHW_CH);
	try
	{
      if ((result = hw_ch[ch]->GAIN_CTRL_1->ATCE(atce)) < 0) return RLOG(result);
      if ((result = hw_ch[ch]->GAIN_CTRL_1->ATC_STEP_TIME(atc_step_time)) < 0) return RLOG(result);
      if ((result = hw_ch[ch]->GAIN_CTRL_0->ATC_STATIC_STEPS(atc_static_steps)) < 0) return RLOG(result);
      if (atce == 1)
      {
         if ((result = hw_ch[ch]->GAIN_CTRL_0->STATIC_ANALOG_GAIN(static_analog_gain)) < 0) return RLOG(result);
         if ((result = hw_ch[ch]->GAIN_CTRL_0->STATIC_DIGITAL_GAIN(static_digital_gain)) < 0) return RLOG(result);
      }

      if (hw_ch[ch]->tgc.size() != gain_register.size())
      {
         hw_ch[ch]->tgc.assign(gain_register.begin(), gain_register.end());
         hw_ch[ch]->update_tgc =  1;
      }
      else
      {
         for (i=0; i<gain_register.size(); i++)
         {
            if (hw_ch[ch]->tgc[i] != gain_register[i])
            {
               hw_ch[ch]->tgc[i] = gain_register[i];
               hw_ch[ch]->update_tgc =  1;
            }
         }
      }

//      for (i=0, addr=atc_addr_start; i<gain_register.size(); addr++)
//      {
//         ptr_uchar = (unsigned char *)&data_uint32;
//         for (j=0; j<4 && i<gain_register.size(); j++, i++) ptr_uchar[j] = gain_register[i];
//
//         if ((result = hw_tgc.Load(&data_uint32, addr, 1)) < 0) return RLOG(result);
//      }
	}
   __finally
   {
   	if (result < 0)
      {
      	hw_ch[ch]->GAIN_CTRL_0->Restore();
      	hw_ch[ch]->GAIN_CTRL_1->Restore();
      }
   }
	return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadHWRFFilter(float low_frequency, float high_frequency, int ch)
{
   int i, result;
   int factor = 0;
   uint32 coef_reg[DSC_FIR_COEF_NUM];
   short* ptr_coef;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO, EHW_RANGO);
   if (hw_ch[ch]->fir_coefficients.size() != DSC_FIR_COEF_NUM)
      hw_ch[ch]->fir_coefficients.resize(DSC_FIR_COEF_NUM);
   if (hw_ch[ch]->fir_coefficients_fft.size() != DSC_FIR_COEF_NUM)
      hw_ch[ch]->fir_coefficients_fft.resize(DSC_FIR_COEF_NUM);
   factor = DSC_CalculaFiltro(low_frequency * (float)1000.,
      high_frequency * (float)1000.,
      DSC_GetSamplingFrequency(ch) * (float)1000.,
      DSC_FIR_COEF_NUM,
      DSC_FIR_COEF_BIT_NUM,
      &hw_ch[ch]->fir_coefficients[0],
      &hw_ch[ch]->fir_factor,
      hw_ch[ch]->fir_coefficients_fft);

   ptr_coef = (short*)&coef_reg[0];
   for (i = 0; i < DSC_FIR_COEF_NUM; i++, ptr_coef++) *ptr_coef = hw_ch[ch]->fir_coefficients[i];
   if ((result = hw_fir.Load(&coef_reg[0], hw_ch[ch]->FILT->COEF_PTR() / 2, Round32((float)DSC_FIR_COEF_NUM / 2. + 0.5))) < 0)
       return RLOG(result);
   return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_LoadHWRFUnitFilter(int ch)
{
   uint32 coef_reg[DSC_FIR_COEF_NUM];
   short* ptr_coef;
   int result, i, factor = 0;

   if (ch < 0 || ch >= hw_ch.size()) return ELOG(charEHW_RANGO, EHW_RANGO);

   ptr_coef = (short*)&coef_reg[0];
   if (gb_dsc_bandwidth_system != 1 && gb_dsc_rf_filter_limit_low > 0)
   {
      if (hw_ch[ch]->fir_coefficients.size() != DSC_FIR_COEF_NUM)
         hw_ch[ch]->fir_coefficients.resize(DSC_FIR_COEF_NUM);
      factor = DSC_CalculaFiltro((float)gb_dsc_rf_filter_limit_low,
         (float)DSC_MAX_STD_FIRFilter_Frequency * (float)1000.,
         (float)DSC_GetSamplingFrequency(ch) * (float)1000.,
         DSC_FIR_COEF_NUM,
         DSC_FIR_COEF_BIT_NUM,
         &hw_ch[ch]->fir_coefficients[0],
         &hw_ch[ch]->fir_factor,
         hw_ch[ch]->fir_coefficients_fft);
      for (i = 0; i < DSC_FIR_COEF_NUM; i++, ptr_coef++) *ptr_coef = hw_ch[ch]->fir_coefficients[i];
   }
   else
   {
      for (i = 0; i < DSC_FIR_COEF_NUM; i++, ptr_coef++)
      {
         if (i == DSC_FIR_COEF_NUM / 2 - 2) *ptr_coef = 0x7FFF;
         else *ptr_coef = 0;
      }
   }
   if ((result = hw_fir.Load(&coef_reg[0], hw_ch[ch]->FILT->COEF_PTR() / 2, Round32((float)DSC_FIR_COEF_NUM / 2. + 0.5))) < 0)
       return RLOG(result);
   return EHW_NONE;
}



