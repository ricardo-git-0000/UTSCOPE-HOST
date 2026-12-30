#ifndef c_ndtkit_nkcH
#define c_ndtkit_nkcH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <string>
#if defined(_MSC_VER)
   #include <cstdint>
   #include <vector>
   #include <vcclr.h>  
#else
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

#define NDTKit_NKC_BigEndian        0
#define NDTKit_NKC_LittleEndian     1

#define NDTKit_NKC_UT_Amplitude     1
#define NDTKit_NKC_UT_TOF           2
#define NDTKit_NKC_UT_Specific      3

#define NDTKit_NKC_INT8             0
#define NDTKit_NKC_UINT8            1
#define NDTKit_NKC_INT16            2
#define NDTKit_NKC_UINT16           3

#define NDTKit_NKC_GATE_Positive             0
#define NDTKit_NKC_GATE_Negative             1
#define NDTKit_NKC_GATE_Positive_Negative    2

#define NDTKit_NKC_GATESync_PULSE            0

#define NDTKit_NKC_RF				   1
#define NDTKit_NKC_POSITIVE		   2
#define NDTKit_NKC_NEGATIVE		   3
#define NDTKit_NKC_FULL				   4

#define NDTKit_NKC_GATEType_FirstPeak           1
#define NDTKit_NKC_GATEType_MaxPeak             2
#define NDTKit_NKC_GATEType_LastPeak            3
#define NDTKit_NKC_GATEType_FirstRisingEdge     4
#define NDTKit_NKC_GATEType_FirstFallingEdge    5

#define NDTKit_NKC_COMMENT_SIZE  1024

#define NDTKit_NKC_OFFSET_COMMENT   2048
#define NDTKit_NKC_OFFSET_DATA      4096

#define NDTKit_NKC_SPECIFIC_VALUE_NUMBER     16
#define NDTKit_NKC_REFERENCE_VALUE_NUMBER    10

#define NDTKit_NKC_STR_MAX_LENGTH  255

#define NDTKit_NKC_STR_Version                        "version";
#define NDTKit_NKC_STR_Date                           "date"
#define NDTKit_NKC_STR_ByteOrder                      "byte order"
#define NDTKit_NKC_STR_CScanType                      "c-scan type"
#define NDTKit_NKC_STR_CScanUnit                      "c-scan unit"
#define NDTKit_NKC_STR_CScanName                      "c-scan name"
#define NDTKit_NKC_STR_DataType                       "data type"
#define NDTKit_NKC_STR_DataOffset                     "data offset"
#define NDTKit_NKC_STR_ByteNumber                     "byte number"
#define NDTKit_NKC_STR_NumerisationRate               "numerisation rate[ns]"
#define NDTKit_NKC_STR_ValueOffset                    "value offset"
#define NDTKit_NKC_STR_ValueCoefficient               "value coefficient"
#define NDTKit_NKC_STR_CommentOffset                  "comment offset"
#define NDTKit_NKC_STR_SpecificValue                  "specific value"
#define NDTKit_NKC_STR_ReferenceValue                 "reference value"
#define NDTKit_NKC_STR_NumberOfColumns                "number of columns"
#define NDTKit_NKC_STR_NumberOfRaws                   "number of raws"
#define NDTKit_NKC_STR_HorizontalIncrement            "horizontal increment"
#define NDTKit_NKC_STR_HorizontalIncrementUnit        "horizontal increment unit"
#define NDTKit_NKC_STR_HorizontalIncrementParameter   "horizontal increment parameter"
#define NDTKit_NKC_STR_VerticalIncrement              "vertical increment"
#define NDTKit_NKC_STR_VerticalIncrementUnit          "vertical increment unit"
#define NDTKit_NKC_STR_VerticalIncrementParameter     "vertical increment parameter"
#define NDTKit_NKC_STR_ChannelNumber                  "channel number"
#define NDTKit_NKC_STR_ChannelName                    "channel name"
#define NDTKit_NKC_STR_GroupNumber                    "group number"
#define NDTKit_NKC_STR_GateNumber                     "gate number"
#define NDTKit_NKC_STR_GateName                       "gate name"
#define NDTKit_NKC_STR_GateLevel                      "gate level[%]"
#define NDTKit_NKC_STR_GateLevelSign                  "gate level sign"
#define NDTKit_NKC_STR_GateStart                      "gate start[µs]"
#define NDTKit_NKC_STR_GateLength                     "gate length[µs]"
#define NDTKit_NKC_STR_SynchronisationGate            "synchronisation of the gate"
#define NDTKit_NKC_STR_SignalType                     "signal type"
#define NDTKit_NKC_STR_AnalisisType                   "analysis type"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S   D E   D A T O S
// =============================================================================

typedef struct T_NDTKit_NKC_HEADER
{
   char version[NDTKit_NKC_STR_MAX_LENGTH];
   char date[NDTKit_NKC_STR_MAX_LENGTH];
   uint8_t byte_order;
   uint8_t cscan_type;
   char cscan_unit[NDTKit_NKC_STR_MAX_LENGTH];
   char cscan_name[NDTKit_NKC_STR_MAX_LENGTH];
   uint8_t data_type;
   uint32_t data_offset;
   uint8_t byte_number;
   T_Value<uint32_t> numerisation_rate_ns;
   int32_t value_offset;
   float value_coefficient;
   uint32_t comment_offset;
   T_Value<int32_t> specific_value[NDTKit_NKC_SPECIFIC_VALUE_NUMBER];
   T_Value<int32_t> reference_value[NDTKit_NKC_REFERENCE_VALUE_NUMBER];
   //T_NDTKit_NKC_Value_Int32 specific_value[NDTKit_NKC_SPECIFIC_VALUE_NUMBER];
   //T_NDTKit_NKC_Value_Int32 reference_value[NDTKit_NKC_REFERENCE_VALUE_NUMBER];
   uint32_t number_of_columns;
   uint32_t number_of_raws;
   float horizontal_increment;
   char horizontal_increment_unit[NDTKit_NKC_STR_MAX_LENGTH];
   float horizontal_increment_parameter;
   float vertical_increment;
   char vertical_increment_unit[NDTKit_NKC_STR_MAX_LENGTH];
   float vertical_increment_parameter;
   int32_t channel_number;
   char channel_name[NDTKit_NKC_STR_MAX_LENGTH];
   int32_t group_number;
   int32_t gate_number;
   char gate_name[NDTKit_NKC_STR_MAX_LENGTH];
   T_Value<float> gate_level;
   T_Value<uint8_t> gate_level_sign;
   T_Value<float> gate_start_us;
   T_Value<float> gate_length_us;
   T_Value<uint8_t> synchronisation_gate;
   uint8_t signal_type;
   T_Value<uint8_t> analysis_type;
} T_NDTKit_NKC_HEADER;

// _____________________________________________________________________________
// ------ CNDT_KIT_NKC class
// _____________________________________________________________________________
// =============================================================================

class CNDT_KIT_NKC
{
private:

   T_NDTKit_NKC_HEADER _header;
#if defined(_MSC_VER)
   gcroot<TFileStream^> _fs;
#else
   TFileStream* _fs;
#endif

protected:

public:

   CNDT_KIT_NKC(char* cscan_name, char* cscan_unit, uint8_t signal_type, uint32_t number_of_columns, uint32_t number_of_raws, float horizontal_increment, float vertical_increment);

   ~CNDT_KIT_NKC();

   int Save(char* file_name, short* cscan, unsigned long n_data);

   int SetUSVelocity(float data);

   int SetNumerationRate(uint32_t data);

   int SetChannel(int32_t channle_number, char* channel_name);

   int SetGate(int32_t gate_number, char* gate_name, float gate_level, uint8_t gate_level_sign, float gate_start_us, float gate_length_us, uint8_t analysis_type, uint8_t synchronisation_gate);

};

#endif
