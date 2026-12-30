#ifndef c_xml_dsc_hwH
#define c_xml_dsc_hwH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "pugixml.hpp"
#include "cxml.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define XMLHW_VERSION              "1.0"

#define XMLHW_eVersion                   "Version"
#define XMLHW_eDateTime            "DateTime"
#define XMLHW_eParameter               "eParameter"
#define XMLHW_eUTSCOPE                     "UTSCOPE"
#define XMLHW_eHardwareConfiguration   "Hardware_Configuration"
#define XMLHW_eEquipmentInformation    "Equipment_Information"
#define XMLHW_eConnector                  "CONNECTOR"
#define XMLHW_eENCODER                    "ENCODER"
#define XMLHW_eEncoder                    "ENCODER"
#define XMLHW_eLogCalibration                  "LOG_Calibration"

#define XMLHW_pNameVersionXML            "XML File Version"
#define XMLHW_pNameDateTime              "Date and Time"
#define XMLHW_pName                    "pName"
#define XMLHW_pType                    "pType"
#define XMLHW_pStartArrayElement       "pStartArrayElement"
#define XMLHW_pValue                   "pValue"

#define XMLHW_tString                    "tString"
#define XMLHW_tInt16                     "tInt16"
#define XMLHW_tInt32                     "tInt32"
#define XMLHW_tUInt32                    "tUInt32"
#define XMLHW_tFloat                     "tFloat"
#define XMLHW_tBoolean                   "tBoolean"
#define XMLHW_tfalse                     "false"
#define XMLHW_ttrue                      "true"
#define XMLHW_tArrayUInt16               "tArrayUInt16"

#define XMLHW_eChannelConnectorAsignment  "Channel_Connector_Asignment"

#define XMLHW_pNameEquipmentInformation_Model                  "Model"
#define XMLHW_pNameEquipmentInformation_SerialNumber           "Serial Number"
#define XMLHW_pNameEquipmentInformation_ManufactureDate        "Manufacture Date"
#define XMLHW_pNameEquipmentInformation_CalibrationDate        "Calibration Date"

#define XMLHW_pNameEncoder_Name                  "Name"
#define XMLHW_pNameEncoder_Id                  "Id"

#define XMLHW_pNameConnector_Name                  "Name"
#define XMLHW_pNameConnector_Type                  "Type"
#define XMLHW_pNameConnector_AmplifierType                  "Amplifier Type"
#define XMLHW_pNameConnector_IdEmitter              "Id Emitter"
#define XMLHW_pNameConnector_IdLinReceiver          "Id Lin Receiver"
#define XMLHW_pNameConnector_IdLogReceiver          "Id Log Receiver"
#define XMLHW_pNameConnector_SelectedAmplifierType "Selected Amplifier Type"


//#define XMLHW_pNameLogReceiver_Name                  "Name"
//#define XMLHW_pNameConnector_IdEmitter              "Id Emitter"
//#define XMLHW_pNameConnector_IdLinReceiver          "Id Lin Receiver"
//#define XMLHW_pNameConnector_IdLogReceiver          "Id Log Receiver"

#define XMLHW_pValueConnectorType_LIN               "Linear"
#define XMLHW_pValueConnectorType_LOG               "Logarithmic"
#define XMLHW_pValueConnectorType_Dual               "Dual"

#define XMLHW_pNameLogCalibration_Name          "Name"
#define XMLHW_pNameLogCalibration_DynamicRange          "Dynamic Range"
#define XMLHW_pNameLogCalibration_dbCalibration          "db Calibration"
#define XMLHW_pNameLogCalibration_ADCalibration          "AD Calibration"
#define XMLHW_pNameLogCalibration_MaxSignal          "Max. Signal"
#define XMLHW_pNameLogCalibration_MinSignal          "Min. Signal"
#define XMLHW_pNameLogCalibration_FIREnabled          "FIR Enabled"
#define XMLHW_pNameLogCalibration_FIRLow          "FIR Low"
#define XMLHW_pNameLogCalibration_FIRHigh          "FIR High"
#define XMLHW_pNameLogCalibration_DecimateFactor   "Decimate Factor"
#define XMLHW_pNameLogCalibration_Coefficients          "Coefficients"
#define XMLHW_pNameLogCalibration_Degree              "Degree"

#define XMLHW_pNameBandwidth              "System Bandwidth (0: Wide - 1: Low - 2 Standard)"
#define XMLHW_pNameHighVoltageMax         "High Voltage Max"
#define pNameId                     "Id"
#define pNameName                   "Name"
#define pNameType                   "Type"
#define pNameAmplifierType          "Amplifier Type"
#define pNameVersion                "Version"
#define pNameVersionXML             "XML File Version"

#define pValueEmitter               "Emitter"
#define pValueReceiver              "Receiver"
#define pValueEmitterReceiver       "Emitter-Receiver"
#define pValueLinear                "Linear"
#define pValueLogarithmic           "Logarithmic"
#define pValueLinearLogarithmic     "Linear-Logarithmic"
#define pValueLowFrequency          "Low Frequency"
#define pValueStdFrequency          "Standard Frequency"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TXML_HW_LogCalibration
{
   CXMLParameter<AnsiString> name;
   CXMLParameter<float> dynamic_range;
   CXMLParameter<vector<float> > coefficients;
   CXMLParameter<vector<float> > coefficients_linear;
   CXMLParameter<vector<float> > db_calibration;
   CXMLParameter<vector<float> > ad_calibration;
   CXMLParameter<int> degree;
   CXMLParameter<int> decimate_factor;
   CXMLParameter<float> fir_low_frequency;
   CXMLParameter<float> fir_high_frequency;
   CXMLParameter<bool> fir_enabled;

   vector<short int> conversion;
   int conversion_start;
   int conversion_end;
   vector<short int> conversion_linear;
   int conversion_linear_start;
   int conversion_linear_end;
   vector<short int> error_linear;
   int error_linear_max;
} TXML_HW_LogCalibration;

typedef struct TXML_HW_Connector
{
   CXMLParameter<AnsiString> name;
   CXMLParameter<int> type;
   CXMLParameter<int> amplifier_type;
   CXMLParameter<int> id_emitter;
   CXMLParameter<int> id_lin_receiver;
   CXMLParameter<int> id_log_receiver;
   CXMLParameter<int> selected_amplifier_type;
   vector<TXML_HW_LogCalibration> alog;

   int id_smoothing;
} TXML_HW_Connector;

typedef struct TXML_HW_Encoder
{
   CXMLParameter<int> id;
   CXMLParameter<AnsiString> name;
} TXML_HW_Encoder;

typedef struct TXML_HW_Config
{
   CXMLParameter<int> bandwidth;
   CXMLParameter<int> high_voltage_max;
   CXMLParameter<int> high_voltage_max_code;
   vector<TXML_HW_Connector> connector;
   vector<TXML_HW_Encoder> encoder;
} TXML_HW_Config;

typedef struct TXML_HW_EquipmentInformation
{
   CXMLParameter<AnsiString> serial_number;
   CXMLParameter<AnsiString> model;
   CXMLParameter<AnsiString> manufacture_date;
   CXMLParameter<AnsiString> calibration_date;
} TXML_HW_EquipmentInformation;

typedef struct TXML_HW
{
   TXML_HW_EquipmentInformation equipment_information;
   TXML_HW_Config hw;
} TXML_HW;

// _____________________________________________________________________________
// ------ CXML_DSC_HW class
// _____________________________________________________________________________
// =============================================================================
class CXML_DSC_HW : public CXML
{
protected:

   TXML_HW xml_;

   int Copy(TXML_HW *cfg);

private:

   bool error_;

   int selected_connector_;

//   bool GetAttribute_Boolean (   pugi::xml_attribute *attribute,
//                                 char *name,
//                                 bool *parameter);

//   bool GetAttribute_ArrayUShort (  pugi::xml_attribute *attribute,
//                                    char *name,
//                                    vector<unsigned short> &parameter);

   int GetData_EquipmentInformation (void);
   int GetData_HardwareConfiguration(void);
   int GetData_Connectors (pugi::xml_node nodes, vector<TXML_HW_Connector> &connector);
//   int GetData_ChannelConnectorAsignment (pugi::xml_node nodes);
   int GetData_Encoder (pugi::xml_node nodes, vector<TXML_HW_Encoder> &encoder);
   int GetData_Encoders (pugi::xml_node nodes);
   int GetData_Logarithmic (pugi::xml_node nodes, vector<TXML_HW_LogCalibration> &log);

   int Create_Version (pugi::xml_node node_root);
   int Create_EquipmentInformation(pugi::xml_node node_root, TXML_HW_EquipmentInformation *data);
   int Create_HW(pugi::xml_node node_root, TXML_HW_Config *data);
   int Create_Encoder(pugi::xml_node node_root, TXML_HW_Encoder *data);
   int Create_Connector(pugi::xml_node node_root, TXML_HW_Connector *data);
   int Create_Logarithmic(pugi::xml_node node_root, TXML_HW_LogCalibration *data);

public:

   CXML_DSC_HW();

	CXML_DSC_HW(AnsiString file_name);

   CXML_DSC_HW(TXML_HW *cfg);

   ~CXML_DSC_HW() {};

//   int SET_ALOG_FIREnabled (bool data, int id_connector);
//
//   int SET_ALOG_FIRLowFrequency (float data, int id_connector);
//
//   int SET_ALOG_FIRHighFrequency (float data, int id_connector);

//   TXML_Data *GetData(void) {return &data_;}

   int CreateXMLFile(AnsiString file_name);

   int AddLogarithmicAmplifierCalibrate ( char *name,
                  float *db,
                  float *ad_value,
                  int n_points,
                  vector<float> &coefficients,
//                  short int min_signal,
                  float dynamic_range,
                  bool fir_enabled,
                  float fir_low_frequency,
                  float fir_high_frequency,
                  int decimate_factor,
                  int id_connector);

   TXML_HW *GetConfigData() {return &xml_;}

};

void XMLHW_ResetData_LogConfig_Log0_1MHz(vector<TXML_HW_LogCalibration> &alog);
void XMLHW_ResetData_LogConfig_Log1_5MHz(vector<TXML_HW_LogCalibration> &alog);
void XMLHW_ResetData_LogConfig_Log2_WideBand(vector<TXML_HW_LogCalibration> &alog);
void XMLHW_ResetData_Connector(TXML_HW_Connector *xml, int id_connector);
void XMLHW_ResetData_Encoder(TXML_HW_Encoder *xml, int id_encoder);
void XMLHW_ResetData(TXML_HW *xml);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
