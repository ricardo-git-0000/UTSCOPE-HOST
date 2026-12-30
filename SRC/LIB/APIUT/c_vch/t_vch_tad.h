#ifndef fp_t_vch_tadH
#define fp_t_vch_tadH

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

#include "c_base.h"
#include "fp_c_pa_system.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

typedef struct TFP_VCH_FL {
	vector<vector<unsigned short> > dle; // ley focal en emisión (ticks)
	vector<vector<unsigned short> > dlr; // ley focal en recepción (ticks)
	vector<vector<float> > ap;
	vector<vector<unsigned short> > nmz;
	vector<vector<int> > rad_R0;
	vector<vector<int> > rad_A0;
	vector<vector<int> > rad_D0;
   vector<vector<unsigned short> > ddf_ap_size;
   int apodization_type;
   vector<unsigned short> start_element;
   vector<unsigned short> end_element;
	vector<float> ap_element; //size=NCHANNELS (número de elementos del array)
	vector<float> ap_angular; //size=número de líneas de la imagen
	float ap_apertureComp; //Factor para la compensación de aperturas grandes.
	vector<float> aperture_entrypoint_tof;

   vector<float> gain_aperture_factor;
   vector<int> gain_aperture_factor_div2;
   vector<float> gain_angular_sensitivity;
   vector<float> gain_linear_sensitivity;

   vector<float> emission_center_tof;
   vector<float> reception_center_tof;
   vector<vector<unsigned short> > emission_focal_law_ticks;
   vector<vector<unsigned short> > reception_focal_law_ticks;
   float reception_common_delay;

   vector<unsigned short> emission_start_element;
   vector<unsigned short> reception_start_element;
   vector<unsigned short> emission_end_element;
   vector<unsigned short> reception_end_element;

   unsigned short n_fl;
   int focus_enabled;
   unsigned short scan_linear_step;
   int scan_aperture_size;
   int scan_start_element;
   int scan_end_element;
   float scan_linear_angle;
   float scan_start_angle;
   float scan_end_angle;
   float scan_sectorial_step;
} TFP_VCH_FL;

typedef struct TFP_VCH_SysConfig {
   int id_pa_sys;
   CPASystem *pa_sys;
   int id_connector;

   vector<CBASE_VirtualChannel *> base;

} TFP_VCH_SysConfig;

#endif
