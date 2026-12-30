#ifndef c_xml_configH
#define c_xml_configH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "pugixml.hpp"
#include "cxml.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define XMLCFG_pNameVersionXML            "XML File Version"
#define XMLCFG_VERSION                    "1.0"

#define XMLCFG_eVersion                   "Version"
#define XMLCFG_eDateTime                  "DateTime"
#define XMLCFG_pNameDateTime              "Date and Time"

#define XMLCFG_tString                    "tString"
#define XMLCFG_tInt16                     "tInt16"
#define XMLCFG_tInt32                     "tInt32"
#define XMLCFG_tUInt32                    "tUInt32"
#define XMLCFG_tFloat                     "tFloat"
#define XMLCFG_tBoolean                   "tBoolean"
#define XMLCFG_tfalse                     "false"
#define XMLCFG_ttrue                      "true"
#define XMLCFG_tArrayUInt16               "tArrayUInt16"

#define XMLCFG_eAPIUT                     "APIUT"
#define XMLCFG_eVirtualChannel            "VirtualChannel"
#define XMLCFG_ePulserParameters          "Pulser_Parameters"
#define XMLCFG_eDSPParameters             "DSP_Parameters"
#define XMLCFG_eAcquisitionParameters     "Acquisition_Parameters"
#define XMLCFG_eProbeParameters           "Probe_Parameters"
#define XMLCFG_eHWGate                    "HW_Gate"
#define XMLCFG_eSWGate                    "SW_Gate"
#define XMLCFG_eEncoderConfig             "Encoder_Config"
#define XMLCFG_eEncoder                   "Encoder"
#define XMLCFG_eScanPlanning              "Scan_Planning"

#define XMLCFG_eTGC                       "TGC"

#define XMLCFG_eParameter                 "Parameter"
#define XMLCFG_eRegister                  "Register"
#define XMLCFG_eMemory                    "Memory"
#define XMLCFG_pName                      "pName"
#define XMLCFG_pType                      "pType"
#define XMLCFG_pStartArrayElement         "pStartArrayElement"
#define XMLCFG_pValue                     "pValue"

#define XMLCFG_pNameTGC_CURVE             "TGC_CURVE"

// _____________________________________________________________________________
// ----- UT Parameters

#define XMLCFG_pNamePulserEnabled         "Pulser Enabled"
#define XMLCFG_pNamePulsesNumber          "Pulses Number"
#define XMLCFG_pNamePulseWidth            "Pulse Width [ns]"
#define XMLCFG_pNameAutoPulseWidth        "Auto Pulse Width"
#define XMLCFG_pNamePulseAmplitude        "Pulse Amplitude"

#define XMLCFG_pNameGain                  "Gain [dB]"
#define XMLCFG_pNameAcqMode               "Acquisition Mode"
#define XMLCFG_pNameAttenuator            "Attenuator"
#define XMLCFG_pNameAcqDelayDistance      "Acq. Delay Distance [mm]"
#define XMLCFG_pNameAcqDelayTime          "Acq. Delay Time [us]"
#define XMLCFG_pNameAcqDistance           "Acq. Distance [mm]"
#define XMLCFG_pNameAcqTime               "Acq. Time [us]"
#define XMLCFG_pNameMaterialVelocity      "Material Velocity [m/s]"
#define XMLCFG_pNamePRFFrequency          "PRF Frequency [Hz]"
#define XMLCFG_pNameTriggerLevelEnabled   "Trigger Level Enabled"
#define XMLCFG_pNameTriggerLevel          "Trigger Level"
#define XMLCFG_pNameSelectedAmplifier     "Selected Amplifier"

#define XMLCFG_pNameSamplingFrequency     "Sampling Frequency [KHz]"
#define XMLCFG_pNameAutoSamplingFrequency "Auto Sampling Frequency"
#define XMLCFG_pNameDownSamplingFactor    "Down Sampling Frequency Factor"
#define XMLCFG_pNameProcessingType        "Processing Type "
#define XMLCFG_pNameAverageSignalsNumber  "Average Signals Number"
#define XMLCFG_pNameEMISignalsNumber      "EMI Signals Number"
#define XMLCFG_pNameReductionFactor       "Reduction Factor"
#define XMLCFG_pNameRFFilterEnabled       "RF Filter Enabled"
#define XMLCFG_pNameRFFilterLow           "RF Filter Low [KHz]"
#define XMLCFG_pNameRFFilterHigh          "RF Filter High [KHz]"

#define XMLCFG_pNameProbeFrequency        "UT Probe Frequency [MHz]"

#define XMLCFG_pNameHWGateId              "HW Gate Id"
#define XMLCFG_pNameHWGateEnabled         "HW Gate Enabled"
#define XMLCFG_pNameHWGateType            "HW Gate Type"
#define XMLCFG_pNameHWGateFirstLinked     "HW Gate First Linked"
#define XMLCFG_pNameHWGateStartDistance   "HW Gate Start Distance [mm]"
#define XMLCFG_pNameHWGateStartTime       "HW Gate Start Time [us]"
#define XMLCFG_pNameHWGateStartSamples    "HW Gate Start Samples"
#define XMLCFG_pNameHWGateWidthDistance   "HW Gate Width Distance [mm]"
#define XMLCFG_pNameHWGateWidthTime       "HW Gate Width Time [us]"
#define XMLCFG_pNameHWGateWidthSamples    "HW Gate Width Samples"
#define XMLCFG_pNameHWGateThresholdValue  "HW Gate Threshold Value [%]"
#define XMLCFG_pNameHWGateThresholdAD     "HW Gate Threshold AD Value"

#define XMLCFG_pNameSWGateId              "SW Gate Id"
#define XMLCFG_pNameSWGateEnabled         "SW Gate Enabled"
#define XMLCFG_pNameSWGateType            "SW Gate Type"
#define XMLCFG_pNameSWGateFirstLinked     "SW Gate First Linked"
#define XMLCFG_pNameSWGateStartDistance   "SW Gate Start Distance [mm]"
#define XMLCFG_pNameSWGateStartTime       "SW Gate Start Time [us]"
#define XMLCFG_pNameSWGateStartSamples    "SW Gate Start Samples"
#define XMLCFG_pNameSWGateWidthDistance   "SW Gate Width Distance [mm]"
#define XMLCFG_pNameSWGateWidthTime       "SW Gate Width Time [us]"
#define XMLCFG_pNameSWGateWidthSamples    "SW Gate Width Samples"
#define XMLCFG_pNameSWGateThresholdValue  "SW Gate Threshold Value [%]"
#define XMLCFG_pNameSWGateThresholdAD     "SW Gate Threshold AD Value"

// _____________________________________________________________________________
// ----- Encoder

#define XMLCFG_pNameEncoderId              "Encoder Id"
#define XMLCFG_pNameEncoderSign            "Encoder Sign"
#define XMLCFG_pNameEncoderStepsMM         "Encoder Calibration [steps/mm]"
#define XMLCFG_pNameEncoderResolution      "Encoder Resolution [mm]"
#define XMLCFG_pNameEncoderResolutionSteps "Encoder Resolution [steps]"
#define XMLCFG_pNameEncoderLength          "Encoder Length [mm]"

#define XMLCFG_pNameEncoderTriggerId         "Encoder Trigger Id"
#define XMLCFG_pNameEncoderAuxiliarEnabled   "Encoder Auxiliar Enabled"
#define XMLCFG_pNameEncoderAuxiliarType      "Encoder Auxiliar Type"
#define XMLCFG_pNameEncoderAuxiliarEncoderId "Encoder Auxiliar Id"
#define XMLCFG_pNameEncoderAuxiliarIndexId   "Encoder Auxiliar Index Id"

// _____________________________________________________________________________
// ----- Scan Planning

#define XMLCFG_pNameScanPlanning_TriggerSource        "Scan Trigger Source"
#define XMLCFG_pNameScanPlanning_TriggerLength        "Scan Trigger Length [mm]"
#define XMLCFG_pNameScanPlanning_TriggerResolution    "Scan Trigger Resolution [mm]"
#define XMLCFG_pNameScanPlanning_AuxiliarLength       "Scan Auxiliar Length [mm]"
#define XMLCFG_pNameScanPlanning_AuxiliarResolution   "Scan Auxiliar Resolution [mm]"
#define XMLCFG_pNameScanPlanning_AuxiliarEnabled      "Scan Auxiliar Enabled"
#define XMLCFG_pNameScanPlanning_CarriageReturn       "Scan Carriage Return (Raster)"
#define XMLCFG_pNameScanPlanning_StartLeft            "Scan Start Left"
#define XMLCFG_pNameScanPlanning_StartUp              "Scan Start Up"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TXML_Pulser
{
   CXMLParameter<int> pulser_enabled;
   CXMLParameter<int> pulse_amplitude;
   CXMLParameter<int> n_pulses;
   CXMLParameter<int> pulse_width;
   CXMLParameter<int> auto_pulse_width;
} TXML_Pulser;

typedef struct TXML_Acquisition
{
   CXMLParameter<float> gain;
   CXMLParameter<int> acq_mode;
   CXMLParameter<int> attenuator;
   CXMLParameter<float> acq_delay_time;
   CXMLParameter<float> acq_delay_distance;
   CXMLParameter<float> acq_distance;
   CXMLParameter<float> acq_time;
   CXMLParameter<float> material_velocity;
   CXMLParameter<float> prf_frequency;
   //CXMLParameter<int> trigger_source;
   CXMLParameter<int> trigger_level_enabled;
   CXMLParameter<float> trigger_level;
   CXMLParameter<int> selected_amplifier;
} TXML_Acquisition;

typedef struct TXML_DSP
{
   CXMLParameter<int> auto_sampling_frequency;
   CXMLParameter<int> down_sampling_factor;
   CXMLParameter<int> processing_type;
   CXMLParameter<int> average_n_signals;
   CXMLParameter<int> emi_n_signals;
   CXMLParameter<int> reduction_factor;
   CXMLParameter<int> rf_filter_enabled;
   CXMLParameter<float> rf_filter_low;
   CXMLParameter<float> rf_filter_high;
} TXML_DSP;

typedef struct TXML_Probe
{
   CXMLParameter<float> probe_frequency;
} TXML_Probe;

typedef struct TXML_ScanEncoder
{
   CXMLParameter<int> id;
   CXMLParameter<int> sign;
   CXMLParameter<int> steps_mm;
   CXMLParameter<float> resolution;
   CXMLParameter<int> resolution_steps;
   CXMLParameter<float> length;
} TXML_ScanEncoder;

typedef struct TXML_Encoder
{
   CXMLParameter<int> trigger;
   CXMLParameter<int> auxiliar_enabled;
   CXMLParameter<int> auxiliar_type;
   CXMLParameter<int> auxiliar_encoder;
   CXMLParameter<int> auxiliar_index;
   vector<TXML_ScanEncoder> scan;
} TXML_Encoder;

typedef struct TXML_HWGate
{
   CXMLParameter<int> id;
   CXMLParameter<int> enabled;
   CXMLParameter<int> type;
   CXMLParameter<int> first_linked;
   CXMLParameter<float> start_distance;
   CXMLParameter<float> start_time;
   CXMLParameter<int> start_samples;
   CXMLParameter<float> width_distance;
   CXMLParameter<float> width_time;
   CXMLParameter<int> width_samples;
   CXMLParameter<float> threshold_value;
   CXMLParameter<int> threshold_ad;
} TXML_HWGate;

typedef struct TXML_SWGate
{
   CXMLParameter<int> id;
   CXMLParameter<int> enabled;
   CXMLParameter<int> type;
   CXMLParameter<int> first_linked;
   CXMLParameter<float> start_distance;
   CXMLParameter<float> start_time;
   CXMLParameter<int> start_samples;
   CXMLParameter<float> width_distance;
   CXMLParameter<float> width_time;
   CXMLParameter<int> width_samples;
   CXMLParameter<float> threshold_value;
   CXMLParameter<int> threshold_ad;
} TXML_SWGate;

typedef struct TXML_VirtualChannel
{
   //TXML_PAFocalLaw pa_focal_law;
   //vector<TXML_BASERegisters> base;   
   TXML_Pulser pulser;
   TXML_Acquisition acquisition;
   TXML_DSP dsp;
   TXML_Probe probe;
   vector<TXML_HWGate> hw_gate;
   vector<TXML_SWGate> sw_gate;
} TXML_VirtualChannel;

typedef struct TXML_ScanPlanning
{
   CXMLParameter<int> trigger_source;
   CXMLParameter<float> trigger_length;
   CXMLParameter<float> trigger_resolution;
   CXMLParameter<float> auxiliar_length;
   CXMLParameter<float> auxiliar_resolution;
   CXMLParameter<int> auxiliar_enabled;
   CXMLParameter<int> carriage_return;
   CXMLParameter<int> start_left;
   CXMLParameter<int> start_up;
} TXML_ScanPlanning;

typedef struct TXML_Config
{
   vector<TXML_VirtualChannel> vch;
   TXML_ScanPlanning scan_planning;
   TXML_Encoder encoder;
} TXML_Config;

// _____________________________________________________________________________
// ------ CXML_CONFIG class
// _____________________________________________________________________________
// =============================================================================
class CXML_CONFIG : public CXML
{
private:

   TXML_Config cfg_;

   int Copy(TXML_Config *cfg);

//   bool GetAttribute_String (pugi::xml_attribute *attribute, char *name, AnsiString *parameter);

//   bool GetAttribute_Boolean (pugi::xml_attribute *attribute, char *name, bool *parameter);

//   bool GetAttribute_Float (pugi::xml_attribute *attribute, char *name, CXMLParameter<float> *parameter);

//   bool GetAttribute_Int32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<int> *parameter);

   bool GetAttribute_UInt32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned long> *parameter);

   bool GetAttribute_Register32 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned long> *parameter);

   bool GetAttribute_Register16 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned short> *parameter);

   bool GetAttribute_Register8 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned char> *parameter);

   bool GetAttribute_UInt16 (pugi::xml_attribute *attribute, char *name, CXMLParameter<unsigned short> *parameter);

   bool GetAttribute_ArrayUInt16 (pugi::xml_attribute *attribute, char *name, vector<unsigned short> &parameter);

   bool GetAttribute_Memory (pugi::xml_attribute *attribute, char *name, CXMLParameter<vector<unsigned char> > *memory);

   int GetData_TGC (pugi::xml_node node_data, CXMLParameter<vector<unsigned char> > *data);

   int GetData_Pulser (pugi::xml_node node_data, TXML_Pulser *data);

   int GetData_Acquisition (pugi::xml_node node_data, TXML_Acquisition *data);

   int GetData_DSP (pugi::xml_node node_data, TXML_DSP *data);

   int GetData_Probe (pugi::xml_node node_data, TXML_Probe *data);

   int GetData_HWGate (pugi::xml_node node_data, TXML_HWGate *data);

   int GetData_SWGate (pugi::xml_node node_data, TXML_SWGate *data);

   int GetData_ScanEncoder (pugi::xml_node node_data, TXML_ScanEncoder *data);

   int GetData_ScanPlanning (pugi::xml_node node_data, TXML_ScanPlanning *data);

   int GetData_Encoder (pugi::xml_node node_data, TXML_Encoder *encoder);

   int LoadData(void);

   void ClearData(void);

   int Create_HWGate(pugi::xml_node node_root, vector<TXML_HWGate> &gate);
   
   int Create_SWGate(pugi::xml_node node_root, vector<TXML_SWGate> &gate);

   int Create_Encoder(pugi::xml_node node_root, TXML_Encoder *data);

   int Create_ScanEncoder(pugi::xml_node node_root, vector<TXML_ScanEncoder> &scan_encoder);

   int Create_ScanPlanning(pugi::xml_node node_root, TXML_ScanPlanning *scan_planning);

   int Create_Probe(pugi::xml_node node_root, TXML_Probe *data);

   int Create_DSP(pugi::xml_node node_root, TXML_DSP *data);

   int Create_Acquisition(pugi::xml_node node_root, TXML_Acquisition *data);

   int Create_Pulser(pugi::xml_node node_root, TXML_Pulser *data);
     
   int Create_Version (pugi::xml_node node_root);

public:

	CXML_CONFIG();
	   
   CXML_CONFIG(AnsiString file_name);

   CXML_CONFIG(TXML_Config *cfg);   
   
   ~CXML_CONFIG() {};

   int CreateXMLFile(AnsiString file_name);
   
   int GetVirtualChannelNumber(void) {return (int)cfg_.vch.size();}
    
   TXML_VirtualChannel *GetVirtualChannel_Data(int id_vch);

   TXML_Encoder *GetEncoder_Data(void);

   TXML_ScanPlanning *GetScanPlanning_Data(void);

   int SaveToFile(AnsiString file);

   void SetDefaultValues(void);
};

void XMLCFG_ResetData_SWGate(TXML_SWGate *xml);
void XMLCFG_ResetData_HWGate(TXML_HWGate *xml);
void XMLCFG_ResetData_VCH(TXML_VirtualChannel *xml_vch);
void XMLCFG_ResetData(TXML_Config *xml_cfg);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
