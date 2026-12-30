#ifndef t_vch_configH
#define t_vch_configH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc_sw.h"
#include "c_tgc_hw.h"
#include "hwdsc_config.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define SW_N_GATES	3

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

//typedef struct TGate {
//   float start;
//   float width;
//   float threshold;
//   int enable;
//   int type;
//   int view_type; // 0 --> B-Scan
//                  // 1 --> Peak Scan
//} TGate; 

typedef struct TFP_VCH_FIRFilter {
   bool update;
   float low_frequency;
   float high_frequency;
   float enabled;
   unsigned short factor;
   vector<short int> hw_coefficients;
   vector<float> coefficients_fft;
} TFP_VCH_FIRFilter;

typedef struct TFP_VCH_HWGate {
	bool enabled;
   int type;
	float start_distance; //distancia inicial de la puerta fijada por el usuario (mm)
	float end_distance; //distancia final de la puerta fijada por el usuario (mm)
	float width_distance;
	float start_time; //tiempo inicial de la puerta fijada por el usuario (µs)
	float end_time; //tiempo final de la puerta fijada por el usuario (µs)
	float width_time;
	float threshold_percent; //valor del umbral en porcentaje
   int threshold_ad;
	int start_sample; //muestra inicial de la puerta fijada por el usuario
	int end_sample; //muestra final de la puerta fijada por el usuario
	int width_samples;
} TFP_VCH_HWGate;

typedef struct TFP_VCH_ConfigData_SWGate {
	float start_distance; //distancia inicial de la puerta fijada por el usuario (µs)
	float end_distance; //distancia final de la puerta fijada por el usuario (µs)
	float start_time; //tiempo inicial de la puerta fijada por el usuario (µs)
	float end_time; //tiempo final de la puerta fijada por el usuario (µs)
	float threshold; //valor del umbral en porcentaje
	int start_sample; //muestra inicial de la puerta fijada por el usuario
	int end_sample; //muestra final de la puerta fijada por el usuario
	int threshold_reg;  //umbral de rechazo de la puerta expresado como entero entre
					//-MAXSHORT a MAXSHORT si estamos en RF o
					//0 a MAXSHORT si estamos en Video
	float threshold_position; //valor del umbral comenzando siempre en 0 a MAXSHORT
	int enabled;
	int type; //detección de máximo (maximo=1), minimo (maximo=0),
				//flanco positivo (maximo=2) ó flanco negativo (maximo=3)
	int distance_cte; // Indica que distancia permanece constante:
							// 0 --> Distancia de tiempo vuelo constante
							// 0 --> Profundidad constante
} TFP_VCH_ConfigData_SWGate;

typedef struct TFP_VCH_ConfigData_HWGate {
	float start_distance; //distancia inicial de la puerta fijada por el usuario (mm)
	float end_distance; //distancia final de la puerta fijada por el usuario (mm)
	float start_time; //tiempo inicial de la puerta fijada por el usuario (µs)
	float end_time; //tiempo final de la puerta fijada por el usuario (µs)
	float threshold; //valor del umbral en porcentaje
	int start_sample; //muestra inicial de la puerta fijada por el usuario
	int end_sample; //muestra final de la puerta fijada por el usuario
	int threshold_reg;  //umbral de rechazo de la puerta expresado como entero entre
					//-MAXSHORT a MAXSHORT si estamos en RF o
					//0 a MAXSHORT si estamos en Video
	float threshold_position; //valor del umbral comenzando siempre en 0 a MAXSHORT
	int enabled;
	int ctrl_linked;
	int ctrl_type;
	int ctrl_wpos;
	int ctrl_hwin;
	int ctrl_linked_gate;
	int ctrl_flk;
} TFP_VCH_ConfigData_HWGate;

typedef struct TFP_VCH_ConfigData_Encoder {
	int sign;
	int steps_mm;
	int steps_scan;
} TFP_VCH_ConfigData_Encoder;

typedef struct TFP_VCH_LoadConfigData {
   unsigned short n_element;
   float pitch;
   float frequency;
   float first_element_dist;
   float radius;

   int reduction_factor;
   int down_sampling_frequency;
} TFP_VCH_LoadConfigData;

typedef struct TFP_VCH_AcquisitionConfig {
   float acq_start_time;
   float acq_end_time;
   float acq_start_distance;
   float acq_end_distance;
   unsigned short n_samples;

   vector<double> ascan_samples_position_time_double;
   vector<double> ascan_samples_position_distance_double;
   vector<float> ascan_samples_position_time_float;
   vector<float> ascan_samples_position_distance_float;
} TFP_VCH_AcquisitionConfig;

typedef struct T_VCH_TGC {
   int tgc_enabled;
   int tgc_type;
   CTGC_HW *tgc_hw;
   CTGC_SW *tgc_sw;
} T_VCH_TGC;

typedef struct T_RangeGate
{
	unsigned short start;
	unsigned short end;
} T_RangeGate;

typedef struct T_RangeIndex
{
	T_RangeGate range;
	int startTrg;
	int endTrg;
	int startAux;
	int endAux;
} T_RangeIndex;

typedef struct TGate {
	vector<T_RangeIndex> rangeList;
	bool rangeListEnabled;
   int start_sample;
   float start_time;
   float start_distance;
   int width_sample;
   float width_time;
   float width_distance;
   float threshold;
   short int threshold_ad;
   int enable;
   int type;
   int type_hwn;
   int type_hwp;
   int type_alog;
   int type_rf_vid;
   int view_type; // 0 --> B-Scan
                  // 1 --> Peak Scan
} TGate;

typedef struct T_VCH_ConfigData {
   AnsiString name;
   int id;
   int tx;
   int rx;
   bool enabled;
   bool config_update;

   TFP_VCH_AcquisitionConfig acq;

   bool alog_enabled;
   int pe_tr;
   int acq_mode;
   int rectified;
   bool sw_hilbert = false;
   bool hw_hilbert = false;
   bool wavelet_hilbert = false;
   bool wavelet_enabled = false;
   bool logarithmic_representation;
   float material_velocity;   
   float gain_db;
   bool ascan_alignment_enabled;
   float ascan_alignment_threshold;
   float ascan_alignment_start_distance;
   float ascan_alignment_start_time;
   float ascan_alignment_end_distance;
   float ascan_alignment_end_time;

   // Parámetros de adquisición - DSP
   float sampling_frequency;
   int down_sampling_frequency;
   int alog_down_sampling_frequency;

   // FIR Filter
	float alog_fir_low_frequency;
   float alog_fir_high_frequency;
   int alog_fir_enable;

   // Parámetros de adquisición - TGC
   int tgc_enabled;
   int tgc_type;
   CTGC_HW* tgc_hw;
   CTGC_SW* tgc_sw;

   TGate sw_gate[SW_N_GATES];
   TGate hw_gate[DSCHW_N_GATES];

   vector<double> image_entry_point_double_y;
   vector<double> image_entry_point_double_z;
   vector<double> image_entry_point_double_angle;

   vector<float> image_entry_point_float_y;
   vector<float> image_entry_point_float_z;
   vector<float> image_entry_point_float_angle;

   bool update_dsp_scan_data;

} T_VCH_ConfigData;

#endif
