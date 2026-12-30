// -----------------------------------------------------------------------------
/**
 @file c_ndtkit_nka.cpp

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

#include "c_ndtkit_nka.h"
#include "log.h"
#include "ndtkit_error_code.h"

// _____________________________________________________________________________
// ------ CNDT_KIT_NKA class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CNDT_KIT_NKA::CNDT_KIT_NKA(uint8_t signal_type, uint16_t ascan_length, float num_rate, float us_velocity, uint16_t nb_col, uint16_t nb_row, float hor_inc, float ver_inc)
{
   time_t t = time(0);
   tm* tstruct = localtime(&t);
   uint32_t data_uint32 = 1;
   uint8_t *ptr_data_uint32 = (uint8_t *)&data_uint32;

   _header_basic.byte_order = (ptr_data_uint32[0] == 1) ? NDTKit_NKA_LittleEndian : NDTKit_NKA_BigEndian;
   _header_basic.version = NDTKit_NKA_Version;
   _header_basic.sub_version = NDTKit_NKA_SubVersion;
   _header_basic.release = NDTKit_NKA_Release; 

   if (tstruct != NULL)
   {
      data_uint32 = tstruct->tm_year + 1900;
      _header_basic.date[4] = data_uint32 / 1000;
      _header_basic.date[5] = (data_uint32 % 1000) / 100;
      _header_basic.date[6] = (data_uint32 % 100) / 10;
      _header_basic.date[7] = data_uint32 % 10;

      data_uint32 = tstruct->tm_mon + 1;
      _header_basic.date[2] = (data_uint32 % 100) / 10;
      _header_basic.date[3] = data_uint32 % 10;

      data_uint32 = tstruct->tm_mday;
      _header_basic.date[0] = (data_uint32 % 100) / 10;
      _header_basic.date[1] = data_uint32 % 10;
   }
   else
   {
      _header_basic.date[0] = 0;
      _header_basic.date[1] = 1;
      _header_basic.date[2] = 0;
      _header_basic.date[3] = 1;
      _header_basic.date[4] = 2;
      _header_basic.date[5] = 0;
      _header_basic.date[6] = 0;
      _header_basic.date[7] = 0;
   }
   
   _header_basic.amp_data_type = NDTKit_NKA_INT16;// signal_type == NDTKit_NKA_RF ? NDTKit_NKA_INT16 : NDTKit_NKA_UINT16;
   _header_basic.num_data_type = NDTKit_NKA_UINT16;

   _header_basic.ascan_length = ascan_length;
   _header_basic.num_rate = num_rate;
   _header_basic.us_velocity = us_velocity;
   _header_basic.signal_type = signal_type;
   _header_basic.threshold = 0;
   _header_basic.compresion = 0;
   _header_basic.ascan_offset = NDTKit_NKA_OFFSET_DATA;
   _header_basic.aquisition_type = 0;

   _header_scan.index_offset = 0;
   _header_scan.nb_col = nb_col;
   _header_scan.nb_row = nb_row;
   _header_scan.hor_inc = hor_inc;
   _header_scan.hor_inc_unit = NDTKit_NKA_mm;
   _header_scan.hor_inc_param = 1;
   _header_scan.ver_inc = ver_inc;
   _header_scan.ver_inc_unit = NDTKit_NKA_mm;
   _header_scan.ver_inc_param = 1;
   _header_scan.value_offset = 0;
   _header_scan.value_coeff = signal_type == NDTKit_NKA_RF ? (float)100 / SHRT_MAX : (float)100 / USHRT_MAX;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CNDT_KIT_NKA::~CNDT_KIT_NKA()
{
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CNDT_KIT_NKA::Save(char* file_name, short* scan, unsigned long n_data)
{
   unsigned long n_bytes;
   uint8_t data_byte;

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

   // HEADER BASIC

   n_bytes = sizeof(_header_basic.byte_order);
   if (FS_Write(_fs, (char*)&_header_basic.byte_order, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.version);
   if (FS_Write(_fs, (char*)&_header_basic.version, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.sub_version);
   if (FS_Write(_fs, (char*)&_header_basic.sub_version, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.release);
   if (FS_Write(_fs, (char*)&_header_basic.release, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.date);
   if (FS_Write(_fs, (char*)&_header_basic.date, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.amp_data_type);
   if (FS_Write(_fs, (char*)&_header_basic.amp_data_type, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.num_data_type);
   if (FS_Write(_fs, (char*)&_header_basic.num_data_type, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.ascan_length);
   if (FS_Write(_fs, (char*)&_header_basic.ascan_length, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.num_rate);
   if (FS_Write(_fs, (char*)&_header_basic.num_rate, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.us_velocity);
   if (FS_Write(_fs, (char*)&_header_basic.us_velocity, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.signal_type);
   if (FS_Write(_fs, (char*)&_header_basic.signal_type, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.threshold);
   if (FS_Write(_fs, (char*)&_header_basic.threshold, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.compresion);
   if (FS_Write(_fs, (char*)&_header_basic.compresion, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.ascan_offset);
   if (FS_Write(_fs, (char*)&_header_basic.ascan_offset, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_basic.aquisition_type);
   if (FS_Write(_fs, (char*)&_header_basic.aquisition_type, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   // HEADER SCAN

   n_bytes = sizeof(_header_scan.index_offset);
   if (FS_Write(_fs, (char*)&_header_scan.index_offset, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.nb_col);
   if (FS_Write(_fs, (char*)&_header_scan.nb_col, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.nb_row);
   if (FS_Write(_fs, (char*)&_header_scan.nb_row, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.hor_inc);
   if (FS_Write(_fs, (char*)&_header_scan.hor_inc, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.hor_inc_unit);
   if (FS_Write(_fs, (char*)&_header_scan.hor_inc_unit, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.hor_inc_param);
   if (FS_Write(_fs, (char*)&_header_scan.hor_inc_param, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.ver_inc);
   if (FS_Write(_fs, (char*)&_header_scan.ver_inc, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.ver_inc_unit);
   if (FS_Write(_fs, (char*)&_header_scan.ver_inc_unit, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.ver_inc_param);
   if (FS_Write(_fs, (char*)&_header_scan.ver_inc_param, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.value_offset);
   if (FS_Write(_fs, (char*)&_header_scan.value_offset, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   n_bytes = sizeof(_header_scan.value_coeff);
   if (FS_Write(_fs, (char*)&_header_scan.value_coeff, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   data_byte = 0;
   while (_fs->Position < NDTKit_NKA_OFFSET_DATA)
   {
      if (FS_Write(_fs, (char*)&data_byte, 1) != 1) return ELOG(charENDTKIT_File, ENDTKIT_File);
   }

   n_bytes = n_data * 2;
   if (FS_Write(_fs, (char*)scan, n_bytes) != n_bytes) return ELOG(charENDTKIT_File, ENDTKIT_File);

   //for (i=0; i<n_data; i++)
   //{
   //   data_ushort = (unsigned short)scan[i];
   //   if (FS_Write(_fs, (char*)&data_ushort, 2) != 2) return ELOG(charENDTKIT_File, ENDTKIT_File);
   //}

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
