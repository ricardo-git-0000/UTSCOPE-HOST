#ifndef ut_vch_tgcH
#define ut_vch_tgcH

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

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

int UT_GetSwSAFEnabled (int id_vch=-1);

int UT_GetSwTGCEnabled (int id_vch=-1);

int UT_LoadVirtualChannel_TGCSlopeDistance (float distance, float start_gain, float end_gain, float slope, int id_vch=-1);

int UT_LoadVirtualChannel_TGCTime(float *time, float *gain, unsigned short n_points, int id_vch=-1);

int UT_SetTGCTime(float *time, float *gain, unsigned short n_points, int id_vch=-1);

int UT_LoadVirtualChannel_TGCOffsetGain (float data, int id_vch=-1);

int UT_SetTGCOffsetGain (float data, int id_vch=-1);

int UT_LoadVirtualChannel_TGCExtended (bool extended_start, bool extended_end, int id_vch=-1);

int UT_LoadVirtualChannel_TGCPointDistance (float distance, float gain, int point, int id_vch=-1);

int UT_GetTGCPoint(float *time, float *gain, int point, int id_vch=-1);

int UT_LoadVirtualChannel_TGCPointTime (float time, float gain, int point, int id_vch=-1);

int UT_LoadVirtualChannel_TGCDistance (float *distance, float *gain, unsigned short n_points, int id_vch=-1);

int UT_SetTGCDistance (float *distance, float *gain, unsigned short n_points, int id_vch=-1);

int UT_LoadVirtualChannel_TGCEnabled (int data, int id_vch=-1);

float *UT_GetPtrTGCdBGain(int *n_points, int id_vch=-1);

float *UT_GetPtrHwTGC_StepsTime(int *n_points, int id_vch);

float *UT_GetPtrTGCTime(int *n_points, int id_vch=-1);

float *UT_GetPtrPointsTGCTime(int *n_points, int id_vch=-1);

float *UT_GetPtrSlopeTGCTime(int *n_points, int id_vch=-1);

float *UT_GetPtrTGCdBGainInterpolated(int *n_points, int id_vch=-1);

float *UT_GetPtrTGCLinearGainInterpolated(int *n_points, int id_vch=-1);

int UT_GetTGCLinearGainInterpolated (  vector<float> &tgc,
                                       float *hw_offset_lin_gain,
                                       int *tgc_start_sample,
                                       int id_vch=-1);

float *UT_GetPtrTGCTimeInterpolated(int *n_points, int id_vch=-1);

int UT_GetTGC(float *time, float *gain, int length, int id_vch=-1);

int UT_GetPointsTGCGain(float *gain, int mem_size, int id_vch=-1);

int UT_GetSlopeTGCGain(float *gain, int mem_size, int id_vch=-1);

int UT_GetPointsTGCTime(float *time, int mem_size, int id_vch=-1);

int UT_GetSlopeTGCTime(float *time, int mem_size, int id_vch=-1);

int UT_GetPointsTGCDistance(float *distance, int mem_size, int id_vch=-1);

int UT_GetSlopeTGCDistance(float *distance, int mem_size, int id_vch=-1);

float UT_GetTGCPointGain(int point, int id_vch=-1);

float UT_GetTGCPointTime(int point, int id_vch=-1);

float UT_GetTGCPointDistance(int point, int id_vch=-1);

float UT_GetTGCOffsetGain(int id_vch=-1);

int UT_SetTGCEntryPoint(float *entry_point_tof, int n_lines, int id_vch=-1);

int UT_GetPointsTGCStartPointDistance(float *distance, float *gain, int id_vch=-1);

int UT_GetPointsTGCCurveDistance (float *distance, float *gain, int mem_size, int id_vch=-1);

int UT_GetSlopeTGCCurveDistance (float *distance, float *gain, int mem_size, int id_vch=-1);

#endif
