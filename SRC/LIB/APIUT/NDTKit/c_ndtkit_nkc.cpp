// -----------------------------------------------------------------------------
/**
 @file c_ndtkit_nkc.cpp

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

#include <limits>
#include <math.h>
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_ndtkit_nkc.h"
#include "log.h"
#include "ndtkit_error_code.h"

// _____________________________________________________________________________
// ------ CNDT_KIT_NKC class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CNDT_KIT_NKC::CNDT_KIT_NKC(char *cscan_name, char *cscan_unit, uint8_t signal_type, uint32_t number_of_columns, uint32_t number_of_raws, float horizontal_increment, float vertical_increment)
{
   time_t t = time(0);
   uint32_t data_uint32 = 1;
   uint8_t* ptr_data_uint32 = (uint8_t*)&data_uint32;
   int i;

   sprintf(_header.version, "1.0.0");
   sprintf(_header.date, "1.0.0");
   strftime(_header.date, NDTKit_NKC_STR_MAX_LENGTH, "%m/%d/%Y", localtime(&t));
   _header.byte_order = (ptr_data_uint32[0] == 1) ? NDTKit_NKC_LittleEndian : NDTKit_NKC_BigEndian;
   _header.cscan_type = NDTKit_NKC_UT_Amplitude;
   strcpy(_header.cscan_unit, cscan_unit);
   strcpy(_header.cscan_name, cscan_name);
   _header.data_type = signal_type == NDTKit_NKC_RF ? NDTKit_NKC_INT16 : NDTKit_NKC_UINT16;
   _header.data_offset = NDTKit_NKC_OFFSET_DATA;
   _header.byte_number = 2;
   _header.numerisation_rate_ns.valid = false;
   _header.value_offset = 0;
   _header.value_coefficient = signal_type == NDTKit_NKC_RF ? (float)100 / SHRT_MAX : (float)100 / USHRT_MAX;
   _header.comment_offset = NDTKit_NKC_OFFSET_COMMENT;
   for (i = 0; i < NDTKit_NKC_SPECIFIC_VALUE_NUMBER; i++)
   {
      //_header.specific_value[i].valid = true;
      //if (i == 0) _header.specific_value[i].value = 1;
      //else if (i == 1) _header.specific_value[i].value = 65535;
      //else if (i == 2) _header.specific_value[i].value = 0;
      //else _header.specific_value[i].valid = false;
      if (i > 0)  _header.specific_value[i].value = _header.specific_value[i - 1].value - 1;
      else _header.specific_value[i].value = signal_type == NDTKit_NKC_RF ? (float)32767 : (float)65535;
      _header.specific_value[i].valid = true;
   }
   for (i = 0; i < NDTKit_NKC_REFERENCE_VALUE_NUMBER; i++)
   {
      _header.reference_value[i].valid = true;
      switch (i)
      {
      case 0: _header.reference_value[i].value = 1; break;
      case 3: _header.reference_value[i].value = 1; break;
      default: _header.reference_value[i].valid = false; break;
      }
   }
   _header.number_of_columns = number_of_columns;
   _header.number_of_raws = number_of_raws;
   _header.horizontal_increment = horizontal_increment;
   strcpy(_header.horizontal_increment_unit, "mm");
   _header.horizontal_increment_parameter = 1;
   _header.vertical_increment = vertical_increment;
   strcpy(_header.vertical_increment_unit, "mm");
   _header.vertical_increment_parameter = 1;
   _header.channel_number = 0;
   strcpy(_header.channel_name, "");
   _header.group_number = 1;
   _header.gate_number = 0;
   strcpy(_header.gate_name, "");
   _header.gate_level.valid = false;
   _header.gate_level_sign.value = NDTKit_NKC_GATE_Positive;
   _header.gate_level_sign.valid = true;
   _header.gate_start_us.valid = false;
   _header.gate_length_us.valid = false;
   _header.synchronisation_gate.valid = false;
   _header.signal_type = signal_type;
   _header.analysis_type.valid = false;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CNDT_KIT_NKC::~CNDT_KIT_NKC()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKC::SetUSVelocity(float data)
{
   if (1 < NDTKit_NKC_REFERENCE_VALUE_NUMBER)
   {
      _header.reference_value[1].value = data;
      _header.reference_value[1].valid = true;
   }
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKC::SetNumerationRate(uint32_t data)
{
   _header.numerisation_rate_ns.value = data;
   _header.numerisation_rate_ns.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKC::SetChannel(int32_t channel_number, char* channel_name)
{
   _header.channel_number = channel_number;
   strcpy(_header.channel_name, channel_name);
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKC::SetGate(int32_t gate_number, char* gate_name, float gate_level, uint8_t gate_level_sign, float gate_start_us, float gate_length_us, uint8_t analysis_type, uint8_t synchronisation_gate)
{
   _header.gate_number = gate_number;
   strcpy(_header.gate_name, gate_name);
   _header.gate_level.value = gate_level;
   _header.gate_level.valid = true;
   _header.gate_start_us.value = gate_start_us;
   _header.gate_start_us.valid = true;
   _header.gate_length_us.value = gate_length_us;
   _header.gate_length_us.valid = true;
   _header.synchronisation_gate.value = synchronisation_gate;
   _header.synchronisation_gate.valid = true;
   _header.analysis_type.value = analysis_type;
   _header.analysis_type.valid = true;
   return ENDTKIT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKC::Save(char* file_name, short* cscan, unsigned long n_data)
{
   uint8_t data_byte;
   char str[255];
   unsigned long i, n_bytes;
   int idx_data_offset = 0, idx_comment_offset = 0;

#if defined(_MSC_VER)
   if (_fs.operator ->() != nullptr)
   {
      delete _fs;
      _fs = nullptr;
   }
   _fs = OpenFileStream(file_name, FS_Create);
   if (_fs.operator ->() == nullptr) return ELOG(charENDTKIT_File, ENDTKIT_File);
#else
   if (_fs != NULL)
   {
      delete _fs;
      _fs = NULL;
   }
   if ((_fs = OpenFileStream(file_name, FS_Create)) == NULL) return ELOG(charENDTKIT_File, ENDTKIT_File);
#endif

   sprintf(str, "version : %s\r\n", _header.version);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "date : %s\r\n", _header.date);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "byte order : %d\r\n", _header.byte_order);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "c-scan type : %d\r\n", _header.cscan_type);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "c-scan unit : %s\r\n", _header.cscan_unit);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "c-scan name : %s\r\n", _header.cscan_name);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "data type : %d\r\n", _header.data_type);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "data offset : %d\r\n", _header.data_offset);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "byte number : %d\r\n", _header.byte_number);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.numerisation_rate_ns.valid) sprintf(str, "numerisation rate [ns] : %d\r\n", _header.numerisation_rate_ns.value);
   else sprintf(str, "numerisation rate [ns] : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "value offset : %d\r\n", _header.value_offset);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "value coefficient : %f\r\n", _header.value_coefficient);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "comment offset : %d\r\n", _header.comment_offset);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   for (i = 0; i < NDTKit_NKC_SPECIFIC_VALUE_NUMBER; i++)
   {
      if (_header.specific_value[i].valid) sprintf(str, "specific value %d : %d\r\n", i, _header.specific_value[i].value);
      else sprintf(str, "specific value %d :\r\n", i);
      n_bytes = strlen(str);
      if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);
   }

   for (i = 0; i < NDTKit_NKC_REFERENCE_VALUE_NUMBER; i++)
   {
      if (_header.reference_value[i].valid) sprintf(str, "reference value %d : %d\r\n", i, _header.reference_value[i].value);
      else sprintf(str, "reference value %d :\r\n", i);
      n_bytes = strlen(str);
      if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);
   }

   sprintf(str, "number of columns : %d\r\n", _header.number_of_columns);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "number of raws : %d\r\n", _header.number_of_raws);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "horizontal increment : %f\r\n", _header.horizontal_increment);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "horizontal increment unit : %s\r\n", _header.horizontal_increment_unit);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "horizontal increment parameter : %f\r\n", _header.horizontal_increment_parameter);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "vertical increment : %f\r\n", _header.vertical_increment);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "vertical increment unit : %s\r\n", _header.vertical_increment_unit);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "vertical increment parameter : %f\r\n", _header.vertical_increment_parameter);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "channel number : %d\r\n", _header.channel_number);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "channel name : %s\r\n", _header.channel_name);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "group number : %d\r\n", _header.group_number);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "gate number : %d\r\n", _header.gate_number);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "gate name : %s\r\n", _header.gate_name);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.gate_level.valid) sprintf(str, "gate level [%%] : %f\r\n", _header.gate_level.value);
   else sprintf(str, "gate level [%%] : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.gate_level_sign.valid) sprintf(str, "gate level sign : %d\r\n", _header.gate_level_sign.value);
   else sprintf(str, "gate level sign : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.gate_start_us.valid) sprintf(str, "gate start [µs] : %f\r\n", _header.gate_start_us.value);
   else sprintf(str, "gate start [µs] : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.gate_length_us.valid) sprintf(str, "gate length [µs] : %f\r\n", _header.gate_length_us.value);
   else sprintf(str, "gate length [µs] : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.synchronisation_gate.valid) sprintf(str, "synchronisation of the gate : %d\r\n", _header.synchronisation_gate.value);
   else sprintf(str, "synchronisation of the gate : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   sprintf(str, "signal type : %d\r\n", _header.signal_type);
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   if (_header.analysis_type.valid) sprintf(str, "analysis type : %d\r\n", _header.analysis_type.value);
   else sprintf(str, "analysis type : 0\r\n");
   n_bytes = strlen(str);
   if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   data_byte = 0;
   while (_fs->Position < NDTKit_NKC_OFFSET_COMMENT)
   {
      if (FS_Write(_fs, (char *)&data_byte, 1) != 1) return ELOG(charENDTKIT_File, ENDTKIT_File);
   }

   //sprintf(str, "Esto es una prueba\r\n");
   //n_bytes = strlen(str);
   //if (FS_Write(_fs, str, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   while (_fs->Position < NDTKit_NKC_OFFSET_DATA)
   {
      if (FS_Write(_fs, (char*)&data_byte, 1) != 1) return ELOG(charENDTKIT_File, ENDTKIT_File);
   }

   n_bytes = n_data * 2;
   if (FS_Write(_fs, (char *)cscan, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

#if defined(_MSC_VER)
   if (_fs.operator ->() != nullptr)
#else
   if (_fs != NULL)
#endif
   {
      FS_Flush(_fs);
      FS_Close(_fs);
      delete _fs;
   }
#if defined(_MSC_VER)
   _fs = nullptr;
#else
   _fs = NULL;
#endif

   return ENDTKIT_NONE;
}
