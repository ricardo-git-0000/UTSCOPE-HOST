//---------------------------------------------------------------------------
#ifndef t_dsc_hwH
#define t_dsc_hwH

//---------------------------------------------------------------------------
#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

//---------------------------------------------------------------------------
//Ficheros de configuración
#define FILENAME_CONFIG_SYS_XML  "DSC_HW.XML" 		//xml
#define FILENAME_CONFIG_SYS_TXT  "DSC_HW.TXT" //texto

#define HWCFG_ChannelType_NONE                  -1
#define HWCFG_ChannelType_EMITTER_RECEIVER      0
#define HWCFG_ChannelType_EMITTER               1
#define HWCFG_ChannelType_RECEIVER              2

#define HWCFG_Bandwith_STD_FREQUENCY            2
#define HWCFG_Bandwith_LOW_FREQUENCY            1

#define HWCFG_AmplifierType_LINEAR              0
#define HWCFG_AmplifierType_LOGARITHMIC         1
#define HWCFG_AmplifierType_LINEAR_LOGARITHMIC  2
#define HWCFG_AmplifierType_MIN                 0
#define HWCFG_AmplifierType_MAX                 2

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// typedef struct T_HW_ALOG
// {
   // int id;
   // vector<short int> conversion;
   // int start;
   // int end;
// } T_HW_ALOG;

typedef struct THW_LogCalibration
{
   int id_log_receiver;
   short int max_signal;
   short int min_signal;
   float dynamic_range;
   vector<float> coefficients;
   vector<float> db_calibration;
   vector<float> ad_calibration;
   int decimation_factor;
   float fir_low_frequency;
   float fir_high_frequency;
   bool fir_enabled;
} THW_LogCalibration;

typedef struct THW_CONNECTOR
{
   AnsiString name;
   int type;
   int amplifier_type;
   int select_amplifier_type;
   int id_emitter;
   int id_lin_receiver;
   THW_LogCalibration log;
} THW_CONNECTOR;

typedef struct THW_ENCODER
{
   int id;
   AnsiString name;
} THW_ENCODER;

typedef struct THW_DSCHardware
{
   int bandwidth;
   int high_voltage_max;
   vector<THW_CONNECTOR> connector;
   vector<THW_ENCODER> encoder;
} THW_DSCHardware;

typedef struct THW_EquipmentInformation
{
   AnsiString serial_number;
   AnsiString model;
   AnsiString manufacture_date;
   AnsiString calibration_date;
} THW_EquipmentInformation;

typedef struct T_HW
{
   // T_HW_ALOG alog;
   THW_EquipmentInformation equipment_information;
   THW_DSCHardware dsc_hardware;
} T_HW;


#endif
