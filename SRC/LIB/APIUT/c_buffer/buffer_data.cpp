// -----------------------------------------------------------------------------
/**
 @file buffer_data.cpp

 @brief Este archivo contiene la implementación de las funciones de acceso a los
 datos de adquisición.
 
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

#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "buffer_data.h"
#include "apiut.h"
#include "log.h"
#include "buffer_error_code.h"
#include "ut_reg.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

int gb_ascan_data_format = ACQ_DATA_FORMAT_int16;
int gb_hw_gate_data_format = ACQ_DATA_FORMAT_int16;

bool gb_enabled_trg_line_fsh_double = false;
bool gb_enabled_trg_line_fsh_int8 = false;
bool gb_enabled_trg_line_db_int8 = false;
bool gb_enabled_gate_position_time_double = false;
bool gb_enabled_gate_position_time_uint16 = false;
bool gb_enabled_gate_position_distance_double = false;
bool gb_enabled_gate_position_distance_uint16 = false;
bool gb_enabled_gate_peak_ad_value = true;
bool gb_enabled_gate_peak_fsh_double = false;
bool gb_enabled_gate_peak_fsh_int8 = false;
bool gb_enabled_gate_peak_db_int8 = false;
bool gb_enabled_gate_position_sample = true;
bool gb_enabled_gate_start_sample = true;
bool gb_enabled_gate_alarm = true;
vector<int> gb_enabled_encoder;
bool gb_enabled_time_stamp = false;
bool gb_enabled_counter = false;
bool gb_enabled_status = false;
bool gb_enabled_control = false;
bool gb_enabled_free_memory = false;
int gb_hw_gate_image_format = 0;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetAScanDataFormat(int data)
{
 int result;

   gb_ascan_data_format = data;
   if ((result = UT_MemoryResize()) < 0) 
   {
      gb_ascan_data_format = ACQ_DATA_FORMAT_int16;
      return RLOG(result);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetAScanDataFormat(void)
{
   return gb_ascan_data_format;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetHWGateDataFormat(int data)
{
 int result;

   gb_hw_gate_data_format = data;
   if ((result = UT_MemoryResize()) < 0) 
   {
      gb_hw_gate_data_format = ACQ_DATA_FORMAT_int16;
      return RLOG(result);
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetHWGateDataFormat(void)
{
   return gb_hw_gate_data_format;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_TriggerLine_FSH_double(int data)
{
   gb_enabled_trg_line_fsh_double = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_TriggerLine_FSH_int8(int data)
{
   gb_enabled_trg_line_fsh_int8 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_TriggerLine_dB_int8(int data)
{
   gb_enabled_trg_line_db_int8 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePeak_FSH_double(int data)
{
   gb_enabled_gate_peak_fsh_double = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePeak_FSH_int8(int data)
{
   gb_enabled_gate_peak_fsh_int8 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePeak_dB_int8(int data)
{
   gb_enabled_gate_peak_db_int8 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePositionTime_double(int data)
{
   gb_enabled_gate_position_time_double = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePositionTime_uint16(int data)
{
   gb_enabled_gate_position_time_uint16 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePositionDistance_double(int data)
{
   gb_enabled_gate_position_distance_double = (data == 1);
   return EBUF_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePositionDistance_uint16(int data)
{
   gb_enabled_gate_position_distance_uint16 = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePositionSample(int data)
{
   gb_enabled_gate_position_sample = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GatePeakADValue(int data)
{
   gb_enabled_gate_peak_ad_value = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GateStartSample(int data)
{
   gb_enabled_gate_start_sample = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_GateAlarm(int data)
{
   gb_enabled_gate_alarm = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_Encoder(int data, int id_encoder)
{
   if (id_encoder < gb_enabled_encoder.size())
      gb_enabled_encoder[id_encoder] = data;
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_TimeStamp(int data)
{
   gb_enabled_time_stamp = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_AcqCounter(int data)
{
   gb_enabled_counter = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_StatusWord(int data)
{
   gb_enabled_status = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_ControlWord(int data)
{
   gb_enabled_control = (data == 1);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_SetDataEnabled_HWFreeMemory(int data)
{
   gb_enabled_free_memory = (data == 1);
   return EBUF_NONE;
}























