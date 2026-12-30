#ifndef c_ndtkit_nkaH
#define c_ndtkit_nkaH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <string>
#if defined(_MSC_VER)
   #include <cstdint>
   #include <vector>
   #include <vcclr.h>
#else
//   #include <cstdint.h>
   #include <vector.h>
   #include <vcl.h>
#endif
#include <stdio.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "fileformat.h"
#include "ndtkit_tad.h"

// _____________________________________________________________________________
// ------ D E F I N C I O N   D E   C O N S T A N T E S
// =============================================================================

#define NDTKit_NKA_Version          1
#define NDTKit_NKA_SubVersion       0
#define NDTKit_NKA_Release          0

#define NDTKit_NKA_BigEndian        0
#define NDTKit_NKA_LittleEndian     1

#define NDTKit_NKA_Date_Size		   8

#define NDTKit_NKA_RF				   1 
#define NDTKit_NKA_POSITIVE		   2
#define NDTKit_NKA_NEGATIVE		   3
#define NDTKit_NKA_FULL				   4

#define NDTKit_NKA_INT8             0
#define NDTKit_NKA_UINT8            1
#define NDTKit_NKA_INT16            2
#define NDTKit_NKA_UINT16           3

#define NDTKit_NKA_ACQ_TYPE         0

#define NDTKit_NKA_mm         1
#define NDTKit_NKA_inch       2
#define NDTKit_NKA_degree     3
#define NDTKit_NKA_radian     4
#define NDTKit_NKA_ms         5
#define NDTKit_NKA_sequence   6

#define NDTKit_NKA_OFFSET_DATA      2048

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_NDTKit_NKA_HEADER_Basic
{
   uint8_t byte_order;
   uint8_t version;
   uint8_t sub_version;
   uint8_t release;
   uint8_t date[NDTKit_NKA_Date_Size];
   uint8_t amp_data_type;
   uint8_t num_data_type;
   uint16_t ascan_length;
   float num_rate;
   float us_velocity;
   uint8_t signal_type;
   uint16_t threshold;
   uint8_t compresion;
   uint32_t ascan_offset;
   uint8_t aquisition_type;
} T_NDTKit_NKA_HEADER_Basic;

typedef struct T_NDTKit_NKA_HEADER_Scan
{
   uint32_t index_offset;
   uint16_t nb_col;
   uint16_t nb_row;
   float hor_inc;
   uint8_t hor_inc_unit;
   float hor_inc_param;
   float ver_inc;
   uint8_t ver_inc_unit;
   float ver_inc_param;
   float value_offset;
   float value_coeff;
} T_NDTKit_NKA_HEADER_Scan;

// _____________________________________________________________________________
// ------ CNDT_KIT_NKA class
// _____________________________________________________________________________
// =============================================================================

class CNDT_KIT_NKA
{
private:

   T_NDTKit_NKA_HEADER_Basic _header_basic;
   T_NDTKit_NKA_HEADER_Scan _header_scan;
   vector<uint16_t> _index;
   vector<int16_t> _data;

#if defined(_MSC_VER)
   gcroot<TFileStream^> _fs;
#else
   TFileStream* _fs;
#endif

protected:

public:

   bool enabled_;

   CNDT_KIT_NKA(uint8_t signal_type, uint16_t ascan_length, float num_rate, float us_velocity, uint16_t nb_col, uint16_t nb_row, float hor_inc, float ver_inc);

   ~CNDT_KIT_NKA();

   int Save(char* file_name, short* scan, unsigned long n_data);
};

#endif
