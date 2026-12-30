#ifndef ut_alogH
#define ut_alogH

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

int UT_SetLogarithmicAmplifierFilter(int data, int id_vch);
int UT_SetLogarithmicAmplifierFilterEnable(int data, int id_vch);
//int UT_ALOG_GetErrordB (float *db, int size_mem_db, float *error, int size_mem_error, float *max_error, int *min_signal, int *max_signal, int id_smoothing, int id_vch);
int UT_ALOG_GetErrordB (vector<float> &db, vector<float> &error, float *max_error, int id_smoothing, int id_vch);
int UT_ALOG_GetErrorLinear (vector<float> &error, float *max_error, int id_smoothing, int id_vch);
int UT_ALOG_GetErrorLinearMax (float *max_error, int id_smoothing, int id_vch);
int UT_ALOG_GetRangeSignal (int *min_signal, int *max_signal, int id_smoothing, int id_vch);
int UT_ALOG_CalibrationSourceData (vector<float> &db, vector<float> &ad_value, int id_smoothing, int id_vch);
int UT_ALOG_GetDSP ( int *decimate_factor,
                     float *fir_low_frequency,
                     float *fir_high_frequency,
                     int *fir_enabled,
                     float *dynamic_range,
                     int *degree,
                     int id_smoothing,
                     int id_vch);
int UT_ALOG_AddCalibration ( char *name,
         float *db,
         float *ad_value,
         int n_points,
         int degree,
         float dynamic_range,
         int id_vch);
int UT_ALOG_ChangeCalibration ( char *name,
         vector<float> &db,
         vector<float> &ad_value,
         int degree,
         float dynamic_range,
         int smoothing,
         int id_vch);
int UT_ALOG_ClearCalibration (int id_vch);
int UT_ALOG_GetChannel (int id_vch);
int UT_ALOG_SaveBINData (char *file, int id_vch);
int UT_ALOG_Enabled(int data, int id_vch);
int UT_ALOG_UpdateGates(int id_vch);

#endif
