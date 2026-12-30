// -----------------------------------------------------------------------------
/**
 @file st_error_code.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdio.h>
#include <string.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ndtkit_error_code.h"
#include "c_ndtkit_nka.h"
#include "c_ndtkit_nkc.h"
#include "ndtkit_tad.h"
#include "fileformat.h"
#include "log.h"
#include "ndtkit.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================


T_Value<int> gb_id_vch;
T_Value<float> gb_velocity_us;
T_Value<int> gb_acq_mode;
T_Value<float> gb_acq_time;
T_Value<int> gb_n_samples;
T_Value<int> gb_n_lines_trg;
T_Value<int> gb_n_lines_aux;
T_Value<float> gb_scan_resolution_trg;
T_Value<float> gb_scan_resolution_aux;

T_Value<int> gb_gate_number;
T_Value<float> gb_gate_level;
T_Value<int> gb_gate_level_sign;
T_Value<float> gb_gate_start_us;
T_Value<float> gb_gate_length_us;
T_Value<int> gb_analysis_type;
T_Value<int> gb_synchronisation_gate;

char *gb_cscan_unit = "";
char* gb_channel_name = "";

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void NDTKit_Reset(void)
{
   gb_id_vch.valid = false;
   gb_velocity_us.valid = false;
   gb_acq_mode.valid = false;
   gb_acq_time.valid = false;
   gb_n_samples.valid = false;
   gb_n_lines_trg.valid = false;
   gb_n_lines_aux.valid = false;
   gb_scan_resolution_trg.valid = false;
   gb_scan_resolution_aux.valid = false;
   gb_gate_number.valid = false;
   gb_gate_level.valid = false;
   gb_gate_level_sign.valid = false;
   gb_gate_start_us.valid = false;
   gb_gate_length_us.valid = false;
   gb_analysis_type.valid = false;
   gb_synchronisation_gate.valid = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetChannel(int id_channel,char *name_channel)
{
   if (id_channel < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_id_vch.value = id_channel;
   gb_id_vch.valid = true;
   gb_channel_name = name_channel;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetUSVelocity(float data)
{
   if (data < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_velocity_us.value = data;
   gb_velocity_us.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetAcqMode(int data)
{
   if (data < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_acq_mode.value = data;
   gb_acq_mode.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetAcqRange(float acq_time, int n_samples)
{
   if (acq_time < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (n_samples < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_acq_time.value = acq_time;
   gb_acq_time.valid = true;
   gb_n_samples.value = n_samples;
   gb_n_samples.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetScan(int n_lines_trg, int n_lines_aux, float resolution_trg, float resolution_aux)
{
   if (n_lines_trg < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (n_lines_aux < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (resolution_trg < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (resolution_aux < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_n_lines_trg.value = n_lines_trg;
   gb_n_lines_trg.valid = true;
   gb_n_lines_aux.value = n_lines_aux;
   gb_n_lines_aux.valid = true;
   gb_scan_resolution_trg.value = resolution_trg;
   gb_scan_resolution_trg.valid = true;
   gb_scan_resolution_aux.value = resolution_aux;
   gb_scan_resolution_aux.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_SetGate(int gate_number, float gate_level, float gate_start_us, float gate_length_us, int gate_type, int synchronisation_gate)
{
   if (gate_number < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (gate_type < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (gate_start_us < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (gate_length_us < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   if (synchronisation_gate < 0) return ELOG(charENDTKIT_Parameter, ENDTKIT_Parameter);
   gb_gate_number.value = gate_number;
   gb_gate_number.valid = true;
   gb_gate_level.value = gate_level;
   gb_gate_level.valid = true;

   gb_gate_level_sign.valid = true;
   gb_analysis_type.valid = true;
   switch (gate_type)
   {
      case 0: // -- > Mínimo
         gb_gate_level_sign.value = NDTKit_NKC_GATE_Negative; 
         gb_analysis_type.value = NDTKit_NKC_GATEType_MaxPeak;
         break;      
      case 1: // -- > Máximo
         gb_gate_level_sign.value = NDTKit_NKC_GATE_Positive; 
         gb_analysis_type.value = NDTKit_NKC_GATEType_MaxPeak;
         break;
      case 2: // -- > Flanco Positivo
         gb_gate_level_sign.value = NDTKit_NKC_GATE_Positive; 
         gb_analysis_type.value = NDTKit_NKC_GATEType_FirstRisingEdge;
         break;
      case 3: // -- > Flanco Negativo
         gb_gate_level_sign.value = NDTKit_NKC_GATE_Negative; 
         gb_analysis_type.value = NDTKit_NKC_GATEType_FirstFallingEdge;
         break;
      case 4: // -- > primer Máximo
         gb_gate_level_sign.value = NDTKit_NKC_GATE_Positive; 
         gb_analysis_type.value = NDTKit_NKC_GATEType_FirstPeak;
         break;
      default: 
         gb_gate_level_sign.valid = false; 
         gb_analysis_type.valid = false;
         break;
   }
   gb_gate_start_us.value = gate_start_us;
   gb_gate_start_us.valid = true;
   gb_gate_length_us.value = gate_length_us;
   gb_gate_length_us.valid = true;
   gb_synchronisation_gate.value = synchronisation_gate;
   gb_synchronisation_gate.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_NKA_Save(char* file, short* scan, unsigned long n_data)
{
   AnsiString file_name;
   CNDT_KIT_NKA* ndtkit = NULL;
   uint8_t signal_type;
   uint16_t ascan_length, nb_col, nb_row;
   float num_rate;
   unsigned long i;

   if (!gb_n_lines_trg.valid) return ELOG(charENDTKIT_NLinesTrg, ENDTKIT_NLinesTrg);
   if (!gb_n_lines_aux.valid) return ELOG(charENDTKIT_NLinesAux, ENDTKIT_NLinesAux);
   if (!gb_scan_resolution_trg.valid) return ELOG(charENDTKIT_ResolutionTrg, ENDTKIT_ResolutionTrg);
   if (!gb_scan_resolution_aux.valid) return ELOG(charENDTKIT_ResolutionAux, ENDTKIT_ResolutionAux);
   if (!gb_n_samples.valid) return ELOG(charENDTKIT_NSamples, ENDTKIT_NSamples);
   if (!gb_velocity_us.valid) return ELOG(charENDTKIT_USVelocity, ENDTKIT_USVelocity);
   if (!gb_acq_mode.valid) return ELOG(charENDTKIT_AcqMode, ENDTKIT_AcqMode);
   if (!gb_acq_time.valid) return ELOG(charENDTKIT_AcqTime, ENDTKIT_AcqTime);

   nb_col = (uint16_t)gb_n_lines_trg.value;
   nb_row = (uint16_t)gb_n_lines_aux.value;
   ascan_length = (uint16_t)gb_n_samples.value;
   num_rate = 1000 * gb_acq_time.value / gb_n_samples.value;
   switch (gb_acq_mode.value)
   {
   case 1: signal_type = NDTKit_NKA_FULL; break;
   case 2: signal_type = NDTKit_NKA_FULL; break;
   case 3: signal_type = NDTKit_NKA_POSITIVE; break;
   case 4: signal_type = NDTKit_NKA_NEGATIVE; break;
   default: signal_type = NDTKit_NKA_RF; break;
   }

   try
   {
      if ((ndtkit = new CNDT_KIT_NKA(signal_type, ascan_length, num_rate, gb_velocity_us.value, nb_col, nb_row, gb_scan_resolution_trg.value, gb_scan_resolution_aux.value)) != NULL)
      {
         file_name = FS_ChangeFileExtension(file, ".nka");

         if (signal_type != NDTKit_NKA_RF)
         {
            for (i = 0; i < n_data; i++)
               scan[i] = (unsigned short)scan[i] / 2;
         }

         ndtkit->Save((char*)file_name.c_str(), scan, n_data);
      }
   }
#if defined(_MSC_VER)
   finally
#else
   __finally
#endif
   {
	  if (ndtkit != NULL) delete ndtkit;
   }
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int NDTKit_NKC_Save(char* file, char* cscan_name, char *gate_name, short *cscan, unsigned long n_data)
{
   AnsiString file_name;
   CNDT_KIT_NKC* ndtkit = NULL;
   uint8_t signal_type;
   uint16_t ascan_length, nb_col, nb_row;
   float num_rate;
   int result;

   if (!gb_n_lines_trg.valid) return ELOG(charENDTKIT_NLinesTrg, ENDTKIT_NLinesTrg);
   if (!gb_n_lines_aux.valid) return ELOG(charENDTKIT_NLinesAux, ENDTKIT_NLinesAux);
   if (!gb_scan_resolution_trg.valid) return ELOG(charENDTKIT_ResolutionTrg, ENDTKIT_ResolutionTrg);
   if (!gb_scan_resolution_aux.valid) return ELOG(charENDTKIT_ResolutionAux, ENDTKIT_ResolutionAux);
   if (!gb_n_samples.valid) return ELOG(charENDTKIT_NSamples, ENDTKIT_NSamples);
   if (!gb_velocity_us.valid) return ELOG(charENDTKIT_USVelocity, ENDTKIT_USVelocity);
   if (!gb_acq_mode.valid) return ELOG(charENDTKIT_AcqMode, ENDTKIT_AcqMode);
   if (!gb_acq_time.valid) return ELOG(charENDTKIT_AcqTime, ENDTKIT_AcqTime);

   nb_col = (uint16_t)gb_n_lines_trg.value;
   nb_row = (uint16_t)gb_n_lines_aux.value;
   ascan_length = (uint16_t)gb_n_samples.value;
   num_rate = 1000 * gb_acq_time.value / gb_n_samples.value;
   gb_cscan_unit = "%";
   switch (gb_acq_mode.value)
   {
   case 1: signal_type = NDTKit_NKA_FULL; break;
   case 2: signal_type = NDTKit_NKA_FULL; break;
   case 3: signal_type = NDTKit_NKA_POSITIVE; break;
   case 4: signal_type = NDTKit_NKA_NEGATIVE; break;
   case 5:
         signal_type = NDTKit_NKA_NEGATIVE;
         gb_cscan_unit = "dB";
         break;
   default: signal_type = NDTKit_NKA_RF; break;
   }

   try
   {
      if ((ndtkit = new CNDT_KIT_NKC(cscan_name, gb_cscan_unit, signal_type, nb_col, nb_row, gb_scan_resolution_trg.value, gb_scan_resolution_trg.value)) != NULL)
      {
         if ((result = ndtkit->SetGate(gb_gate_number.value,
            gate_name,
            gb_gate_level.value,
            (uint8_t)gb_gate_level_sign.value,
            gb_gate_start_us.value,
            gb_gate_length_us.value,
            (uint8_t)gb_analysis_type.value,
            (uint8_t)gb_synchronisation_gate.value)) < 0)
               return RLOG(result);

         if ((result = ndtkit->SetUSVelocity(gb_velocity_us.value)) < 0) return RLOG(result);

         if ((result = ndtkit->SetNumerationRate(Round32u(num_rate))) < 0) return RLOG(result);

         if ((result = ndtkit->SetChannel(gb_id_vch.value, gb_channel_name)) < 0) return RLOG(result);

         file_name = FS_ChangeFileExtension(file, ".nkc");
         ndtkit->Save((char*)file_name.c_str(), cscan, n_data);
      }
   }
#if defined(_MSC_VER)
   finally
#else
   __finally
#endif
   {
      if (ndtkit != NULL) delete ndtkit;
   }
   return ENDTKIT_NONE;
}