//---------------------------------------------------------------------------
#ifndef CFG_HWH
#define CFG_HWH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"
#include "c_xml_dsc_hw.h"
#include "t_dsc_hw.h"
#include "ut_calc.h"

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <Classes.hpp>
#endif

using namespace std;

// Ficheros de configuración
#define HWCFG_FILENAME_SYS "DSC.SC" 		//binario
#define HWCFG_FILENAME_TXT "DSC_HW.TXT" //texto

// Direcciones de memoria
#define HWCFG_MemSize	               2 * 1024 * 1024   // banco de 64 kByte
#define HWCFG_MemDir_VERSION_1	      0x00000000
#define HWCFG_MemSize_VERSION_1	      2
#define HWCFG_MemDir_VERSION_2	      HWCFG_MemDir_VERSION_1 + HWCFG_MemSize_VERSION_1
#define HWCFG_MemSize_VERSION_2	      2
#define HWCFG_MemDir_TST			      HWCFG_MemDir_VERSION_2 + HWCFG_MemSize_VERSION_2
#define HWCFG_MemSize_TST			      2
#define HWCFG_MemDir_ST			         HWCFG_MemDir_TST + HWCFG_MemSize_TST
#define HWCFG_MemSize_ST			      2
#define HWCFG_MemDir_SizeData		      HWCFG_MemDir_ST + HWCFG_MemSize_ST
#define HWCFG_MemSize_SizeData		   4
#define HWCFG_MemDir_StartHWConfig		HWCFG_MemDir_SizeData + HWCFG_MemSize_SizeData

// Selección del Multiplexor
#define HWCFG_MULTIPLEXER_SEL_MIN 0
#define HWCFG_MULTIPLEXER_SEL_MAX 0x1F // 5 bits

// Parámetros del amplificador logarítmico
#define HWCFG_ALOG_FILE_INI                  "ALOG.INI"
#define HWCFG_ALOG_SEC_INI                   "ALOG Config"
#define HWCFG_ALOG_SEC_INI_CH_0              "ALOG Channel 0"
#define HWCFG_ALOG_SEC_INI_CH_1              "ALOG Channel 1"
#define HWCFG_ALOG_SEC_INI_CH_2              "ALOG Channel 2"
#define HWCFG_ALOG_INI_DYNAMIC_RANGE         "Dynamic Range"
#define HWCFG_ALOG_INI_NOENV_degree          "No Envelope (degree)"
#define HWCFG_ALOG_INI_NOENV_a               "No Envelope (a)"
#define HWCFG_ALOG_INI_NOENV_b               "No Envelope (b)"
#define HWCFG_ALOG_INI_NOENV_c               "No Envelope (c)"
#define HWCFG_ALOG_INI_NOENV_d               "No Envelope (d)"
#define HWCFG_ALOG_INI_NOENV_MaxSignal       "No Envelope (Max Signal)"
#define HWCFG_ALOG_INI_NOENV_MinSignal       "No Envelope (Min Signal)"
#define HWCFG_ALOG_INI_ENV_degree            "Envelope (degree)"
#define HWCFG_ALOG_INI_ENV_a                 "Envelope (a)"
#define HWCFG_ALOG_INI_ENV_b                 "Envelope (b)"
#define HWCFG_ALOG_INI_ENV_c                 "Envelope (c)"
#define HWCFG_ALOG_INI_ENV_d                 "Envelope (d)"
#define HWCFG_ALOG_INI_ENV_MaxSignal         "Envelope (Max Signal)"
#define HWCFG_ALOG_INI_ENV_MinSignal         "Envelope (Min Signal)"

#define HWCFG_ALOG_MAX_CHANNEL               2
//#define HWCFG_ALOG_DYNAMIC_RANGE            (float)-95
#define HWCFG_ALOG_CH1_A_NO_FIR             (float)0.0102
#define HWCFG_ALOG_CH1_B_NO_FIR             (float)-53.3667//-52.2901
#define HWCFG_ALOG_CH1_MAX_SIGNAL_NO_FIR    (int)5189//5110
#define HWCFG_ALOG_CH1_MIN_SIGNAL_NO_FIR    (int)-3642//-3666

#define HWCFG_ALOG_CH1_A_FIR2MHz_100MHz             (float)0.0103
#define HWCFG_ALOG_CH1_B_FIR2MHz_100MHz             (float)-50.4154
#define HWCFG_ALOG_CH1_MAX_SIGNAL_FIR2MHz_100MHz    (int)4865
#define HWCFG_ALOG_CH1_MIN_SIGNAL_FIR2MHz_100MHz    (int)-3696

#define HWCFG_ALOG_CH2_A_NO_FIR             (float)0.0105
#define HWCFG_ALOG_CH2_B_NO_FIR             (float)-53.8376
#define HWCFG_ALOG_CH2_MAX_SIGNAL_NO_FIR    (int)5138
#define HWCFG_ALOG_CH2_MIN_SIGNAL_NO_FIR    (int)-3649

#define HWCFG_ALOG_CH2_A_FIR2MHz_100MHz             (float)0.0105
#define HWCFG_ALOG_CH2_B_FIR2MHz_100MHz             (float)-50.6387
#define HWCFG_ALOG_CH2_MAX_SIGNAL_FIR2MHz_100MHz    (int)4828
#define HWCFG_ALOG_CH2_MIN_SIGNAL_FIR2MHz_100MHz    (int)-3718

//#define HWCFG_ALOG_A_FIR2MHz_100MHz             (float)0.0104
//#define HWCFG_ALOG_B_FIR2MHz_100MHz             (float)-51.0534
//#define HWCFG_ALOG_MAX_SIGNAL_FIR2MHz_100MHz    4891;

#define HWCFG_ALOG_A_FIR2MHz_20MHz   (float)0.0098
#define HWCFG_ALOG_B_FIR2MHz_20MHz   (float)-49.94
#define HWCFG_ALOG_MAX_SIGNAL_FIR2MHz_20MHz    5112;
//#define HWCFG_ALOG_MIN_SIGNAL_FIR2MHz_20MHz    -3800;

#define HWCFG_ALOG_A_FIR1MHz_20MHz   (float)0.0099
#define HWCFG_ALOG_B_FIR1MHz_20MHz   (float)-38.7620
#define HWCFG_ALOG_MAX_SIGNAL_FIR1MHz_20MHz    3952;
//#define HWCFG_ALOG_MIN_SIGNAL_FIR1MHz_20MHz    -3800;

// _____________________________________________________________________________
// ----- ALOG - DIFRAS-1707-LOG - 3orden ---------------------------------------

// Channel 1 -------------------------------------------------------------------

// No Filter
#define HWCFG_ALOG_CH1_A_1707_3ORD                          (float)0.0102
#define HWCFG_ALOG_CH1_B_1707_3ORD                          (float)-52.9020
#define HWCFG_ALOG_CH1_MAX_SIGNAL_1707_3ORD                 5108
#define HWCFG_ALOG_CH1_MIN_SIGNAL_1707_3ORD                 -3418

// Envelope Smoothing
#define HWCFG_ALOG_CH1_A_1707_3ORD_FIR2MHz_100MHz           (float)0.0104
#define HWCFG_ALOG_CH1_B_1707_3ORD_FIR2MHz_100MHz           (float)-49.8367
#define HWCFG_ALOG_CH1_MAX_SIGNAL_1707_3ORD_FIR2MHz_100MHz  4780
#define HWCFG_ALOG_CH1_MIN_SIGNAL_1707_3ORD_FIR2MHz_100MHz  -3715

// Channel 2 -------------------------------------------------------------------

// No Filter
#define HWCFG_ALOG_CH2_A_1707_3ORD                          (float)0.0104
#define HWCFG_ALOG_CH2_B_1707_3ORD                          (float)-53.1273
#define HWCFG_ALOG_CH2_MAX_SIGNAL_1707_3ORD                 5023
#define HWCFG_ALOG_CH2_MIN_SIGNAL_1707_3ORD                 -3634

// Envelope Smoothing
#define HWCFG_ALOG_CH2_A_1707_3ORD_FIR2MHz_100MHz           (float)0.0104
#define HWCFG_ALOG_CH2_B_1707_3ORD_FIR2MHz_100MHz           (float)-49.9432
#define HWCFG_ALOG_CH2_MAX_SIGNAL_1707_3ORD_FIR2MHz_100MHz  4741
#define HWCFG_ALOG_CH2_MIN_SIGNAL_1707_3ORD_FIR2MHz_100MHz  -3715
// _____________________________________________________________________________

// _____________________________________________________________________________
// ----- ALOG - DIFRAS-1710-LOG - 2orden ---------------------------------------

// Channel 1 -------------------------------------------------------------------

// No Filter
#define HWCFG_ALOG_CH1_A_1710_2ORD                          (float)0.0104
#define HWCFG_ALOG_CH1_B_1710_2ORD                          (float)-50.5302
#define HWCFG_ALOG_CH1_MAX_SIGNAL_1710_2ORD                 4839
#define HWCFG_ALOG_CH1_MIN_SIGNAL_1710_2ORD                 -3608

// Envelope Smoothing
#define HWCFG_ALOG_CH1_A_1710_2ORD_FIR2MHz_100MHz           (float)0.0104
#define HWCFG_ALOG_CH1_B_1710_2ORD_FIR2MHz_100MHz           (float)-47.5090
#define HWCFG_ALOG_CH1_MAX_SIGNAL_1710_2ORD_FIR2MHz_100MHz  4541
#define HWCFG_ALOG_CH1_MIN_SIGNAL_1710_2ORD_FIR2MHz_100MHz  -3685

// Channel 2 -------------------------------------------------------------------

// No Filter
#define HWCFG_ALOG_CH2_A_1710_2ORD                          (float)0.0107
#define HWCFG_ALOG_CH2_B_1710_2ORD                          (float)-50.7865
#define HWCFG_ALOG_CH2_MAX_SIGNAL_1710_2ORD                 4749
#define HWCFG_ALOG_CH2_MIN_SIGNAL_1710_2ORD                 -3592

// Envelope Smoothing
#define HWCFG_ALOG_CH2_A_1710_2ORD_FIR2MHz_100MHz           (float)0.0106
#define HWCFG_ALOG_CH2_B_1710_2ORD_FIR2MHz_100MHz           (float)-47.7830
#define HWCFG_ALOG_CH2_MAX_SIGNAL_1710_2ORD_FIR2MHz_100MHz  4477
#define HWCFG_ALOG_CH2_MIN_SIGNAL_1710_2ORD_FIR2MHz_100MHz  -3688
// _____________________________________________________________________________

// Rangos válidos
#define HWCFG_NumberMax_RESERVED_BYTES		32
#define HWCFG_NumberMax_BOARDS	         20
#define HWCFG_NumberMax_OPTIONS	         20
#define HWCFG_NumberMax_FIELDS	         20
#define HWCFG_NumberMax_String            255

#define HWCFG_MemDir_CFG_SIZE	0x04
#define HWCFG_CFG_SIZE			4
#define HWCFG_CFG_SIZE_MAX	0x4000

// Inicio
#define EEP_DIR_CFG_START	EEP_DIR_CFG_SIZE + EEP_CFG_SIZE

#define HWCFG_DATA_TST			0x55
#define HWCFG_DATA_ST_EMPTY	0xAA

#define HWCFG_SIZE_DATE       20

#define HWCFG_VERSION         "0000000000000001"
#define HWCFG_VERSION_SIZE    16
#define HWCFG_PARAM    '-'
#define HWCFG_iCAMPO   '['
#define HWCFG_fCAMPO   ']'
#define HWCFG_iCFG     '('
#define HWCFG_fCFG     ')'

#define HW_TYPE_ULTRASCOPE 1
#define HW_TYPE_DIFRASCOPE 0

//---------------------------------------------------------------------------

//typedef struct THW_DSP
//{
//   float fir_low_frequency;
//   float fir_high_frequency;
//   float fir_enabled;
//   float decimate_factor;
//} THW_DSP;

typedef struct TCfgHW_ALOG
{
   vector<float> db;
   vector<float> ad_value;
   vector<float> coefficients;
//   float a;
//   float b;
   int max_signal;
   int min_signal;
   vector<short int> conversion_table;
   short int min_db_signal;
   float dynamic_range;
   float hw_dynamic_range;
   int dynamic_range_start;
   int dynamic_range_end;
} TCfgHW_ALOG;

typedef struct TCfgHW_ALOGChannel
{
   TCfgHW_ALOG no_env;
   TCfgHW_ALOG env;
   vector<short int> conversion_table;
   int max_signal;
   int min_signal;
   short int min_db_signal;
//   float dynamic_range;
//   float hw_dynamic_range;
   int envelope_smoothing;
} TCfgHW_ALOGChannel;

//Estructura que representa una tarjeta genérica del equipo.
//(Ver formato de almacenaje de datos en el documento "SITAU - Memoria EPROM .doc")
typedef struct TCfgHW_GenericBoardType
{
   int type_;
   int id_base_;  // Identificador de la tarjeta base
   vector<int> id_mod_; // identificadores d elas tarjetas conectadas a esta
	AnsiString print_name_; 			// Nombre para imprimir
	AnsiString model_; 			// Modelo
	AnsiString serial_number_;  // Número de serie
	AnsiString version_;			// Versión
	vector<unsigned char> options_;		// Opciones
	vector<int> fields_; 	// Campos específicos
} TCfgHW_GenericBoardType;

typedef struct T_CFG_HW
{
//	int high_voltage_programmable_;
//   int high_voltage_max_;

	// Boards:
	vector<TCfgHW_GenericBoardType> boards_;

	// Software:
	// ---------------
   int tofd_;
   int tgc_;
   int external_trigger_;
   int encoder_trigger_;
   int prf_trigger_;
   int c_scan_;
   int b_scan_;
   int n_virtual_channels_;
   int pdf_report_;

   int emi_filter_;
   int fir_filter_;
   int average_;
   int compression_factor_;
   int trigger_level_;
   int pulse_burst_;
   int sampling_frequency_;

} T_CFG_HW;

//---------------------------------------------------------------------------
class CCFG_HW : public CXML_DSC_HW
{
public:

	CCFG_HW(char *path=NULL);
	~CCFG_HW();

   void Enabled (bool data) {enabled_ = data;}
   bool Enabled (void) {return enabled_;}

	int CreateSystemConfigFile (char *file=NULL);
	int SystemConfigFileText (char *file=NULL);
//	void LoadDefaultSystemConfig (void);
	int ExistsSystemConfigFile (void);
   int ReadSystemConfigEEPROM (void);

   int CreateBoard_BASE(void);
   int CreateBoard_8CH(int id_base);
   int CreateBoard_VIRTEX4(int id_base);

	//GETTERS / SETTERS:
	//General:
	void SetSerialNumber (AnsiString data) {xml_.equipment_information.serial_number.Set(data);}
	void SetModel (AnsiString data) {xml_.equipment_information.model.Set(data);}
	void SetManufactureDate (AnsiString data) {xml_.equipment_information.manufacture_date.Set(data);}
	void SetCalibrationDate (AnsiString data) {xml_.equipment_information.calibration_date.Set(data);}

	AnsiString GetSerialNumber (void) {return xml_.equipment_information.serial_number.Value();}
	AnsiString GetModel (void) {return xml_.equipment_information.model.Value();}
	AnsiString GetManufactureDate (void) {return xml_.equipment_information.manufacture_date.Value();}
	AnsiString GetCalibrationDate (void) {return xml_.equipment_information.calibration_date.Value();}

	//Configuration:
//	void SetSystemType (int data) {data_.system_type_ = data;}
//	int SetChannelsNumber (int data);
	int SetConnectorsNumber (int data);
	void SetSystemBandwidth (int data) {xml_.hw.bandwidth.Set(data);}
	void SetHighVoltageMaximum(int data) 
	{ 
		xml_.hw.high_voltage_max.Set(data); 
		xml_.hw.high_voltage_max_code.Set(UT_CalPulseAmplitudeCode(xml_.hw.high_voltage_max.Value()));
	}

//	int GetSystemType (void) {return data_.system_type_;}
	int GetChannelsNumber (void) {return (int)xml_.hw.connector.size();}
	int GetConnectorsNumber (void) {return (int)xml_.hw.connector.size();}
	int GetSystemBandwidth (void) {return xml_.hw.bandwidth.Value();}
	int GetHighVoltageMaximum(void) { return xml_.hw.high_voltage_max.Value(); }
	int GetHighVoltageMaximumCode(void) { return xml_.hw.high_voltage_max_code.Value(); }
	int GetChannelName (AnsiString &data, int channel);
   int ChannelIsEmitter (int channel);
   int ChannelIsReceiver (int channel);

	//Boards:

   int GetBoardNumber (void) {return (int)data_.boards_.size();}
   int GetBoardsNumber (int type);
   int FindBoard (int type, int id_base);

   // Channels

//   int SetChannelBandWidth (int channel, int data);

   int ALOG_SetEnabled (int data, int id_connector);
   int ALOG_GetEnabled (int id_connector);

   int SetConnectorAmplifierType (int id_connector, int data);
   int GetAmplifierType (int id_connector);

//   int SetChannelEmitterMultiplexerSelect (int channel, int data);
   int GetConnectorEmitterMultiplexerSelect (int channel);
   int SetConnectorEmitterMultiplexerSelect (int channel, int data);

   int GetConnetorReceiverMultiplexerSelect (int channel, int type = -1);

   int SetLOGChannelReceiverMultiplexerSelect (int channel, int data);
   int SetConnectorLOGReceiverMultiplexerSelect (int channel, int data);
//   int GetLOGChannelReceiverMultiplexerSelect (int channel);

   int SetLINChannelReceiverMultiplexerSelect (int channel, int data);
   int SetConnectorLINReceiverMultiplexerSelect (int channel, int data);
//   int GetLINChannelReceiverMultiplexerSelect (int channel);

   int SetChannelAssociated (int channel, int data);
   int SetChannelConnector (int channel, int data);

//   int GetChannelBandWidth (int channel);
   int GetChannelType (int channel);
   int GetChannelAssociated (int channel);
   int GetChannelConnector (int channel);
   int GetChannelIdBASEModule (int channel);
   int GetChannelId8CHModule (int channel);

	// Encoder:
	int SetEncoderConnector (int encoder, AnsiString name);
	int SetEncoderId (int encoder, int data);
	int SetEncoderType (int encoder, int data);
	int SetEncoderEnabled (int encoder, int data);

	int GetEncodersNumber (void) {return (int)xml_.hw.encoder.size();}
	AnsiString GetEncoderConnector (int encoder);
	int GetEncoderId (int encoder);
	int GetEncoderType (int encoder);
	int GetEncoderEnabled (int encoder);
   int IsEncoderEnabled (int id);

	//System:
//   void SetInputSignalTrigger(int data) {data_.input_signal_trigger_ = data;}
//   void SetOutputSignalSync(int data) {data_.output_signal_sync_ = data;}
//	void SetHighVoltageProgrammable (int data) {data_.high_voltage_programmable_ = data;}
//	void SetHighVoltageMax (int data) {data_.high_voltage_max_ = data;}

//   int GetInputSignalTrigger(void) {return data_.input_signal_trigger_;}
//   int GetOutputSignalSync(void) {return data_.output_signal_sync_;}
//	int GetHighVoltageProgrammable (void) {return data_.high_voltage_programmable_;}
//	int GetHighVoltageMax (void) {return data_.high_voltage_max_;}

   int FileToDeviceMemory (char *file);

   int DeviceMemoryToFile (char *file);

	//Software:

   void SetSW_TOFDSoftware(int data) {data_.tofd_ = data;}
   void SetSW_TGCCurve(int data) {data_.tgc_ = data;}
   void SetSW_ExternalTrigger(int data) {data_.external_trigger_ = data;}
   void SetSW_EncoderTrigger(int data) {data_.encoder_trigger_ = data;}
   void SetSW_PRFTrigger(int data) {data_.prf_trigger_ = data;}
   void SetSW_CScan(int data) {data_.c_scan_ = data;}
   void SetSW_BScan(int data) {data_.b_scan_ = data;}
   void SetSW_Report(int data) {data_.pdf_report_ = data;}
   void SetVirtualChannelsNumber(int data) {data_.n_virtual_channels_ = data;}

   int GetSW_TOFDSoftware(void);
   int GetSW_TGCCurve(void);
   int GetSW_ExternalTrigger(void);
   int GetSW_EncoderTrigger(void);
   int GetSW_PRFTrigger(void);
   int GetSW_CScan(void);
   int GetSW_BScan(void);
   int GetSW_Report(void) {return data_.pdf_report_;}
	int GetVirtualChannelsNumber (void) {return data_.n_virtual_channels_;}
   int GetSW_PulseBurst(void);
   int GetSW_EMIFilter(void);
   int GetSW_FIRFilter(void);
   int GetSW_Average(void);
   int GetSW_CompressionFactor(void);
   int GetSW_TriggerLevel(void);

//   old: -3400 .. 5512
//   new: -3700 .. 4800

   int GetSW_SamplingFrequency(void);

   void ALOG_UpdateConfig(void);
   void ALOG_UpdateConfig(TXML_HW_LogCalibration *alog, int id_alog);
//   void ALOG_UpdateConfig(TCfgHW_ALOG *alog);
//   void ALOG_UpdateConfig(int ch);
   short int ALOG_dB(short int data, int id_connector);
   short int ALOG_MindBSignal(int ch);
   float ALOG_SetDynamicRange(float data, int id_connector);
   float ALOG_GetDynamicRange(int ch);
   float ALOG_GetHWDynamicRange(int ch);
   int ALOG_SetEnvelopeSmoothingEnable(int ch, int data);
   int ALOG_GetSmoothing(int ch);
   int ALOG_SetSmoothing(int data, int id_connector);
   AnsiString ALOG_GetSmoothingName(int id_alog, int id_connector);
   int ALOG_GetSmoothingNumber (int id_connector);
   int ALOG_GetDSP ( int *decimate_factor,
                              float *low_frequency,
                              float *high_frequency,
                              bool *fir_enabled,
                              float *dynamic_range,
                              int *degree,
                              int id_smoothing,
                              int id_connector);
   //int Print(char *file, bool print_alog_table=false);
//   int LoadXMLData (TXML_Data *xml_data);
   int ReadSystemConfigXMLFile (char *path, char *file=NULL);
//   int LogarithmicAmplifierCalibrate (float *db, float *ad_value, int n_points, int degree, bool envelope_smoothing, int id_vch);
   int AddLogarithmicAmplifierCalibrate ( char *name,
                  float *db,
                  float *ad_value,
                  int n_points,
                  int degree,
                  //short int min_signal,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_connector);
   int ChangeLogarithmicAmplifierCalibrate ( char *name,
                  vector<float> &db,
                  vector<float> &ad_value,
                  int degree,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_smoothing,
                  int id_connector);
   int ClearLogarithmicAmplifierCalibrate (int id_connector);
   int ALOG_GetErrordB (vector<float> &db, vector<float> &error, float *max_error, int id_smoothing, int id_connector);
   int ALOG_GetErrorLinear (vector<float> &conversion, vector<float> &linear, vector<float> &error, float *max_error, int id_smoothing, int id_connector);
   int ALOG_GetErrorLinearMax (float *max_error, int id_smoothing, int id_connector);
   int ALOG_GetRangeSignal (int *min_signal, int *max_signal, int id_smoothing, int id_connector);
   int ALOG_CalibrationSourceData (vector<float> &db, vector<float> &ad_value, int id_smoothing, int id_connector);

   int SaveXMLFileConfig (char *file);
   int ALOG_SaveBINData (char *file);

private:

//   T_HW hw_;
   vector<vector<short int> > alog_conversion;
   vector<TCfgHW_ALOGChannel> alog_;
   T_CFG_HW data_;
   T_CFG_HW tmp_;
   char date_[255];
   AnsiString version_;
   bool enabled_;
//   int offset_value_;
//   float offset_db_;

//   int ALOG_CreateIniFile(void);
//   int ALOG_LoadIniFile(void);

   int SetSystemConfig (void);

};

void ResetGlobalVariables_cfg_hw (void);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

extern int gb_hw_type;
extern CCFG_HW *cfg_hw;
//extern CXML_DSC_HW *xml_file;
extern float HWCFG_ALOG_DYNAMIC_RANGE;

#endif
