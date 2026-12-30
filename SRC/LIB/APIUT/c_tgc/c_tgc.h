#ifndef ctgcH
#define ctgcH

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

#include "fileformat.h"
#include "c_tgc_config.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define TGC_POINTS      0
#define TGC_SLOPE       1
#define TGC_ATTENUATION 2

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ CTGC class
// _____________________________________________________________________________
// =============================================================================

class CTGC
{
private:

   // c_tgc_config.cpp _________________________________________________________

   int DecoFileVersion (   AnsiString version_file,
                           unsigned short *field_1,
                           unsigned short *field_2,
                           unsigned short *field_3,
                           unsigned short *field_4);

   int LoadConfigData (fstream &f);

protected:

   int config_type_;

   T_TGC_LoadConfig load_cfg_;

   T_TGC_PointsConfig points_config_;
   T_TGC_SlopeConfig slope_config_;
   T_TGC_AttenuationConfig attenuation_config_;

   bool enabled_;

   float range_gain_;
   float max_gain_;
   float min_gain_;
   int max_point_;
   float time_step_max_;
   float time_step_min_;
   float offset_gain_;
   int linked_echo_start_;
   int echo_start_gate_;
   float echo_start_time_;
   float time_step_;
   float tgc_interpolated_inc_;
   int n_points_tgc_interpolated_;
   int start_point_;
   int start_point_step_;
   int end_point_;
   float acq_start_time_;
   float acq_end_time_;

   // c_tgc_config.cpp _________________________________________________________

   int SetConfig (void);

   // --------------------------------------------------------------------------

public:

   CTGC (   float min_gain,
            float max_gain,
            float time_step_min,
            float time_step_max,
            float time_step,
            int max_point);

   ~CTGC();

   int Enabled (bool data);

   bool Enabled (void) {return enabled_;}

   void SlopeClear(void);

   void AttenuationClear(void);

   void PointsClear(void);

   int Reset (float gain);

   int TimeSort (void);

   int Set(void);

   int Set (   float *cat_time,
               float *cat_gain,
               unsigned short n_points);

   int SlopeInterpolate(void);
   
   int AttenuationInterpolate(void);

   int PointsInterpolate(void);

   int SetLinkedEchoStartEnable (int enabled, int echo_start_gate);

   int SetLinkedEchoStartTime (float data);

   float GetLinkedEchoStartTime (void) {return echo_start_time_;}

   int GetLinkedEchoStartEnabled (void) {return linked_echo_start_;}

   int GetLinkedEchoStartGate (void) {return echo_start_gate_;}

   int SetOffsetGain (float data);

   int SetSlope ( float start_point_time,
                  float start_gain,
                  float end_gain,
                  float width_time,
                  float slope);

   int SetAttenuationCoefficient (  float start_point_time,
                                    float start_gain,
                                    float attn_coefficient);

   float GetAttenuationCoefficient (void) {return attenuation_config_.attn_coefficient;}

   float GetSlope(void) {return slope_config_.slope / 2;}

   float GetWidthTime(void) {return slope_config_.width_time;}

   float GetSlopeEndGain(void) {return slope_config_.end_gain;}

   int AddPoint(float time, float gain);

   int AddPoint(int point);

   int DeletePoint(int point);

   int SetExtended (bool extended_start, bool extended_end);

   int SetSlopeExtendedStartGain (int data);

   int SetSlopeExtendedEndGain (int data);

   bool GetExtendedStart (void) {return points_config_.extended_start;}

   int GetSlopeExtendedStartGain (void) {return slope_config_.extended_start_gain;}

   int GetSlopeExtendedEndGain (void) {return slope_config_.extended_end_gain;}

   bool GetExtendedEnd (void) {return points_config_.extended_end;}

   int SetAcqTime (float acq_start_time, float end_acq_time);
//   int SetAcqStartTime (float acq_start_time);

//   int SetAcqEndTime (float end_acq_time);

   int SetPoint(float time, float gain, int point);

   int GetTGCPoint (float *time, float *gain, int point);

   float GetTGCPointTime (int point);

   float GetTGCPointGain (int point);

   float *GetPtrdBGain (int *n_points=NULL);

   int GetGain (float *gain, int mem_size);

   int GetPointsGain (float *gain, int mem_size);

   int GetSlopeGain (float *gain, int mem_size);

   int GetTGCSize(void);

   float *GetPtrTime (int *n_points=NULL);

   float *GetPtrPointsTime (int *n_points=NULL);

   float *GetPtrSlopeTime (int *n_points=NULL);

   float *GetPtrTimeInterpolated (int *n_points=NULL);

   float *GetPtrdBGainInterpolated (int *n_points=NULL);

   float *GetPtrLinearGainInterpolated (int *n_points=NULL);

   int GetLinearGainInterpolated (vector<float> &tgc);

   float GetCurveTime (void);

   int GetTimeSize (void);// {return (int)time_.size();}

   int GetTime (float *time, int mem_size);

   int GetTGC (float *tgc_time, float *tgc_gain, int mem_size);

   int GetPointsTGCSize(void);

   int GetSlopeTGCSize(void);

   float GetStartTime (void);

   int PrintFile (char *file=NULL);

   int GetIndexPoint(float time);

   float GetOffsetGain(void) {return offset_gain_;}

   bool PointStartExtended(void) {return points_config_.extended_start;}//points_config_.extended_start_time >= 0;}

   bool PointEndExtended(void) {return points_config_.extended_end;}//points_config_.extended_end_time >= 0;}

   int GetStartPoint(float *time, float *gain);

   int GetPointsTGCStartPoint(float *time, float *gain);

   int GetSlopeTGCStartPoint(float *time, float *gain);

   int GetConfigType(void) {return config_type_;}

   int SetConfigType(int data);

   float GetEndGain (void);

   // c_tgc_config.cpp _________________________________________________________

   int PrintFileConfig (FILE *f);

   int LoadFileConfig (fstream &f);
   int SaveFileConfig_v0 (TFileStream ^f);
   int SaveFileConfig(fstream &f);


   int CopyConfig (CTGC *src);
   int CopyConfig (T_TGC_PointsConfig *points_config);
   int CopyConfig (T_TGC_SlopeConfig *slope_config);
   int CopyConfig (T_TGC_AttenuationConfig *attenuation_config);

   int GET_InterpolatedPointsNumber(void);
   int GET_InterpolatedPoints(float* time, float* gain, int mem_size);
   int GET_PointsNumber(void);
   int GET_PTOS_PointsNumber(void);
   int GET_SLP_PointsNumber(void);
   int GET_Points(float* time, float* gain, int mem_size);
   int GET_PtoCfgPointsTime(float* time, float* gain, int mem_size);
};

#endif
