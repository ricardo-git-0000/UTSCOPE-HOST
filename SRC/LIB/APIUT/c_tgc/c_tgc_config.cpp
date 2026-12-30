// -----------------------------------------------------------------------------
/**
 @file ctgc_hw.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif
#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_tgc.h"
#include "c_tgc_config.h"
#include "tgc_error_code.h"
#include "log.h"
#include "utils.h"

using namespace std;

// _____________________________________________________________________________
// ------ CTGC class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::CopyConfig (CTGC *src)
{
int result;

   if (src == NULL) return ETGC_NONE;
   config_type_ = src->config_type_;

   offset_gain_ = src->offset_gain_;
   linked_echo_start_ = src->linked_echo_start_;
   echo_start_gate_ = src->echo_start_gate_;
   echo_start_time_ = src->echo_start_time_;
//   n_points_tgc_interpolated_ = src->n_points_tgc_interpolated_;
   start_point_ = src->start_point_;
   end_point_ = src->end_point_;
   acq_start_time_ = src->acq_start_time_;
   acq_end_time_ = src->acq_end_time_;

   if ((result = CopyConfig(&src->points_config_)) < 0) return RLOG(result);
   if ((result = CopyConfig(&src->slope_config_)) < 0) return RLOG(result);
   if ((result = CopyConfig(&src->attenuation_config_)) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::CopyConfig (T_TGC_PointsConfig *points_config)
{
   if (points_config == NULL) return ETGC_NONE;
   this->points_config_.extended_start_gain = points_config->extended_start_gain;
   this->points_config_.extended_start_time = points_config->extended_start_time;
   this->points_config_.extended_end_gain = points_config->extended_end_gain;
   this->points_config_.extended_end_time = points_config->extended_end_time;
   this->points_config_.extended_start = points_config->extended_start;
   this->points_config_.extended_end = points_config->extended_end;
   this->points_config_.tgc_time = points_config->tgc_time;
   this->points_config_.gain.assign(points_config->gain.begin(), points_config->gain.end());
   this->points_config_.tgc_offset_gain.assign(points_config->tgc_offset_gain.begin(), points_config->tgc_offset_gain.end());
   this->points_config_.time.assign(points_config->time.begin(), points_config->time.end());
   PointsInterpolate();
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::CopyConfig (T_TGC_SlopeConfig *slope_config)
{
   if (slope_config == NULL) return ETGC_NONE;
   this->slope_config_.start_point_time = slope_config->start_point_time;
   this->slope_config_.start_gain = slope_config->start_gain;
   this->slope_config_.width_time = slope_config->width_time;
   this->slope_config_.end_gain = slope_config->end_gain;
   this->slope_config_.slope = slope_config->slope;
   this->slope_config_.extended_start_gain = slope_config->extended_start_gain;
   this->slope_config_.extended_end_gain = slope_config->extended_end_gain;
   this->slope_config_.tgc_time = slope_config->tgc_time;
   this->slope_config_.gain.assign(slope_config->gain.begin(), slope_config->gain.end());
   this->slope_config_.tgc_offset_gain.assign(slope_config->tgc_offset_gain.begin(), slope_config->tgc_offset_gain.end());
   this->slope_config_.time.assign(slope_config->time.begin(), slope_config->time.end());
   SlopeInterpolate();
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::CopyConfig (T_TGC_AttenuationConfig *attenuation_config)
{
   if (attenuation_config == NULL) return ETGC_NONE;
   this->attenuation_config_.start_gain = attenuation_config->start_gain;
   this->attenuation_config_.attn_coefficient = attenuation_config->attn_coefficient;
   this->attenuation_config_.frequency = attenuation_config->frequency;
   this->attenuation_config_.material_velocity = attenuation_config->material_velocity;
   this->attenuation_config_.tgc_time = attenuation_config->tgc_time;
   this->attenuation_config_.gain.assign(attenuation_config->gain.begin(), attenuation_config->gain.end());
   this->attenuation_config_.time.assign(attenuation_config->time.begin(), attenuation_config->time.end());
   AttenuationInterpolate();
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetConfig (void)
{
int result;

   if (load_cfg_.config_update)
   {
      load_cfg_.config_update = false;

      offset_gain_ = load_cfg_.offset_gain;
      echo_start_time_ = load_cfg_.echo_start_time;
      linked_echo_start_ = load_cfg_.linked_echo_start;
      echo_start_gate_ = load_cfg_.echo_start_gate;
      start_point_ = load_cfg_.start_point;
      end_point_ = load_cfg_.end_point;
      acq_end_time_ = load_cfg_.acq_end_time;
      acq_start_time_ = load_cfg_.acq_start_time;
      max_gain_ = load_cfg_.max_gain;
      min_gain_ = load_cfg_.min_gain;
      tgc_interpolated_inc_ = load_cfg_.tgc_interpolated_inc;
      n_points_tgc_interpolated_ = load_cfg_.n_points_tgc_interpolated;
      time_step_ = load_cfg_.time_step;
      time_step_min_ = load_cfg_.time_step_min;
      if (time_step_min_ == 0) time_step_min_ = (float)0.1;
      time_step_max_ = load_cfg_.time_step_max;
      max_point_ = load_cfg_.max_point;

      slope_config_.start_point_time = load_cfg_.slope_config.start_point_time;
      slope_config_.start_gain = load_cfg_.slope_config.start_gain;
      slope_config_.width_time = load_cfg_.slope_config.width_time;
      slope_config_.slope = load_cfg_.slope_config.slope;// / 2;
      slope_config_.end_gain = load_cfg_.slope_config.end_gain;// / 2;
      slope_config_.extended_start_gain = load_cfg_.slope_config.extended_start_gain;// / 2;
      slope_config_.extended_end_gain = load_cfg_.slope_config.extended_end_gain;// / 2;
      slope_config_.tgc_time = load_cfg_.slope_config.tgc_time;
//      slope_config_.start_point_time = load_cfg_.slope_config.start_point_time;
      slope_config_.gain.assign  (  load_cfg_.slope_config.gain.begin(),
                                    load_cfg_.slope_config.gain.end());
      slope_config_.tgc_offset_gain.assign ( load_cfg_.slope_config.tgc_offset_gain.begin(),
                                             load_cfg_.slope_config.tgc_offset_gain.end());
      slope_config_.time.assign (   load_cfg_.slope_config.time.begin(),
                                    load_cfg_.slope_config.time.end());
      if ((result = SlopeInterpolate()) < 0) return RLOG(result);

      points_config_.extended_start = load_cfg_.points_config.extended_start;
      points_config_.extended_end = load_cfg_.points_config.extended_end;
      points_config_.extended_start_gain = load_cfg_.points_config.extended_start_gain;
      points_config_.extended_start_time = load_cfg_.points_config.extended_start_time;
      points_config_.extended_end_time = load_cfg_.points_config.extended_end_time;
      points_config_.tgc_time = load_cfg_.points_config.tgc_time;
      points_config_.gain.assign  ( load_cfg_.points_config.gain.begin(),
                                    load_cfg_.points_config.gain.end());
      points_config_.tgc_offset_gain.assign (   load_cfg_.points_config.tgc_offset_gain.begin(),
                                                load_cfg_.points_config.tgc_offset_gain.end());
      points_config_.time.assign (  load_cfg_.points_config.time.begin(),
                                    load_cfg_.points_config.time.end());
      if ((result = PointsInterpolate()) < 0) return RLOG(result);

//      attenuation_config_.start_gain = load_cfg_.attenuation_config_.start_gain;
//      attenuation_config_.attn_coefficient = load_cfg_.attenuation_config_.attn_coefficient;
//      attenuation_config_.frequency = load_cfg_.attenuation_config_.frequency;
//      attenuation_config_.material_velocity = load_cfg_.attenuation_config_.material_velocity;
//      attenuation_config_.start_gain = load_cfg_.attenuation_config_.start_gain;
//      attenuation_config_.tgc_time = load_cfg_.attenuation_config_.tgc_time;
//      attenuation_config_.time.assign (  load_cfg_.attenuation_config_.time.begin(),
//                                    load_cfg_.attenuation_config_.time.end());
//      attenuation_config_.gain.assign (  load_cfg_.attenuation_config_.gain.begin(),
//                                    load_cfg_.attenuation_config_.gain.end());
//      if ((result = AttenuationInterpolate()) < 0) return RLOG(result);

      config_type_ = load_cfg_.config_type;
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::DecoFileVersion (   AnsiString version_file,
                              unsigned short *field_1,
                              unsigned short *field_2,
                              unsigned short *field_3,
                              unsigned short *field_4)
{
int idx;
AnsiString str;
#if defined(_MSC_VER)
int n_data = (int)version_file.length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.insert(str.length(), 1, version_file[idx]);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#else
int n_data = version_file.Length();

   for (str="", idx=1; idx<=n_data && version_file[idx] != '-'; idx++);

   for (str="", idx=1; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_1 != NULL && str != "") *field_1 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_2 != NULL && str != "") *field_2 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_3 != NULL && str != "") *field_3 = atoi(str.c_str());

   for (idx++, str=""; idx<=n_data && version_file[idx] != '.'; idx++)
      str.Insert(version_file[idx], str.Length()+1);
   if (field_4 != NULL && str != "") *field_4 = atoi(str.c_str());
#endif
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::LoadFileConfig (fstream &f)
{
int result;
unsigned short field_1, field_2, field_3, field_4;
AnsiString version_file;


   load_cfg_.config_update = false;
   //load_cfg_v0_.config_update = false;

// _____________________________________________________________________________
// ----- File Version

   if ((result = ReadField (f, &version_file)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if ((result = DecoFileVersion (version_file, &field_1, &field_2, &field_3, &field_4)) < 0)
      return (long)RLOG(result);

   if (field_1 == 0 && field_2 == 0 && field_3 == 0 && field_4 == 2)
   {
      if ((result = LoadConfigData(f)) < 0) return RLOG(result);
      load_cfg_.config_update = true;
   }
   else return ETGC_File;
	return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::LoadConfigData (fstream &f)
{
int result;

// _____________________________________________________________________________
// ----- TGC Config

   // TGC Maximum Gain Value
   if ((result = ReadField (f, &load_cfg_.max_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Minimum Gain Value
   if ((result = ReadField (f, &load_cfg_.min_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Maximum Points Number
   if ((result = ReadField (f, &load_cfg_.max_point)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Maximum Step Value
   if ((result = ReadField (f, &load_cfg_.time_step_max)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Minimum Step Value
   if ((result = ReadField (f, &load_cfg_.time_step_min)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Linked Echo Start Enabled
   if ((result = ReadField (f, &load_cfg_.linked_echo_start)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Linked Echo Start Gate
   if ((result = ReadField (f, &load_cfg_.echo_start_gate)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Echo Start Delay Time
   if ((result = ReadField (f, &load_cfg_.echo_start_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Offset Gain
   if ((result = ReadField (f, &load_cfg_.offset_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Time Step
   if ((result = ReadField (f, &load_cfg_.time_step)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Interpolated Increase
   if ((result = ReadField (f, &load_cfg_.tgc_interpolated_inc)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Interpolated Points Number
   if ((result = ReadField (f, &load_cfg_.n_points_tgc_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Start Point
   if ((result = ReadField (f, &load_cfg_.start_point)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Start Point Step
   if ((result = ReadField (f, &load_cfg_.start_point_step)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC End Point
   if ((result = ReadField (f, &load_cfg_.end_point)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // Acquisition Start Time
   if ((result = ReadField (f, &load_cfg_.acq_start_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // Acquisition End Time
   if ((result = ReadField (f, &load_cfg_.acq_end_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // Config Type
   if ((result = ReadField (f, &load_cfg_.config_type)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

// ..... Slope Config ..........................................................

   // TGC Slope Config - Start Point Time
   if ((result = ReadField (f, &load_cfg_.slope_config.start_point_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Start gain
   if ((result = ReadField (f, &load_cfg_.slope_config.start_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Width Time
   if ((result = ReadField (f, &load_cfg_.slope_config.width_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - End Gain
   if ((result = ReadField (f, &load_cfg_.slope_config.end_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Slope
   if ((result = ReadField (f, &load_cfg_.slope_config.slope)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Extended Start Gain
   if ((result = ReadField (f, &load_cfg_.slope_config.extended_start_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if (load_cfg_.slope_config.extended_start_gain < 0) load_cfg_.slope_config.extended_start_gain = 0;

   // TGC Slope Config - Extended End Gain
   if ((result = ReadField (f, &load_cfg_.slope_config.extended_end_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if (load_cfg_.slope_config.extended_end_gain < 0) load_cfg_.slope_config.extended_end_gain = 0;

   // TGC Slope Config - Time
   if ((result = ReadField (f, &load_cfg_.slope_config.tgc_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Gain Points
   if ((result = ReadField (f, load_cfg_.slope_config.gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Gain + Offset Points
   if ((result = ReadField (f, load_cfg_.slope_config.tgc_offset_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Time Points
   if ((result = ReadField (f, load_cfg_.slope_config.time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Gain (dB)
   if ((result = ReadField (f, load_cfg_.slope_config.gain_db_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Gain (linear)
   if ((result = ReadField (f, load_cfg_.slope_config.gain_lin_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Time
   if ((result = ReadField (f, load_cfg_.slope_config.time_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

// ..... Points Config ..........................................................

   // TGC Points Config - Extended Start Enabled
   if ((result = ReadField (f, &load_cfg_.points_config.extended_start)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended End Enabled
   if ((result = ReadField (f, &load_cfg_.points_config.extended_end)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended Start Gain
   if ((result = ReadField (f, &load_cfg_.points_config.extended_start_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if (load_cfg_.points_config.extended_start_gain < 0) load_cfg_.points_config.extended_start_gain = 0;

   // TGC Points Config - Extended Start Time
   if ((result = ReadField (f, &load_cfg_.points_config.extended_start_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);
   if (load_cfg_.points_config.extended_end_gain < 0) load_cfg_.points_config.extended_end_gain = 0;

   // TGC Points Config - Extended End Gain
   if ((result = ReadField (f, &load_cfg_.points_config.extended_end_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended End Time
   if ((result = ReadField (f, &load_cfg_.points_config.extended_end_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Time
   if ((result = ReadField (f, &load_cfg_.points_config.tgc_time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Gain Points
   if ((result = ReadField (f, load_cfg_.points_config.gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Gain + Offset Points
   if ((result = ReadField (f, load_cfg_.points_config.tgc_offset_gain)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Time Points
   if ((result = ReadField (f, load_cfg_.points_config.time)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Gain (dB)
   if ((result = ReadField (f, load_cfg_.points_config.gain_db_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Gain (linear)
   if ((result = ReadField (f, load_cfg_.points_config.gain_lin_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Time
   if ((result = ReadField (f, load_cfg_.points_config.time_interpolated)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SaveFileConfig_v0(TFileStream^ f)
{
    int result;

#if defined(_MSC_VER)
    if (f == nullptr) return ELOG(charETGC_File, ETGC_File);
#else
    if (f == NULL) return ELOG(charETGC_File, ETGC_File);
#endif

    // _____________________________________________________________________________
    // ----- File Version

    if ((result = WriteField(f, AnsiString(TGCCFG_VERSION))) < 0) return ELOG(charETGC_File, ETGC_File);

    // _____________________________________________________________________________
    // ----- TGC Config

       // TGC Maximum Gain Value
    if ((result = WriteField(f, max_gain_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Minimum Gain Value
    if ((result = WriteField(f, min_gain_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Maximum Points Number
    if ((result = WriteField(f, max_point_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Maximum Step Value
    if ((result = WriteField(f, time_step_max_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Minimum Step Value
    if ((result = WriteField(f, time_step_min_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Linked Echo Start Enabled
    if ((result = WriteField(f, linked_echo_start_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Linked Echo Start Gate
    if ((result = WriteField(f, echo_start_gate_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Echo Start Delay Time
    if ((result = WriteField(f, echo_start_time_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Offset Gain
    if ((result = WriteField(f, offset_gain_)) < 0) return (long)ELOG(charETGC_File, ETGC_File);

    // TGC Time Step
    if ((result = WriteField(f, time_step_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Interpolated Increase
    if ((result = WriteField(f, tgc_interpolated_inc_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Interpolated Points Number
    if ((result = WriteField(f, n_points_tgc_interpolated_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Start Point
    if ((result = WriteField(f, start_point_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Start Point Step
    if ((result = WriteField(f, start_point_step_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC End Point
    if ((result = WriteField(f, end_point_)) < 0) return ELOG(charETGC_File, ETGC_File);

    // Acquisition Start Time
    if ((result = WriteField(f, acq_start_time_)) < 0) return (long)ELOG(charETGC_File, ETGC_File);

    // Acquisition End Time
    if ((result = WriteField(f, acq_end_time_)) < 0) return (long)ELOG(charETGC_File, ETGC_File);

    // Config Type
    if ((result = WriteField(f, config_type_)) < 0) return (long)ELOG(charETGC_File, ETGC_File);

    // ..... Slope Config ..........................................................

       // TGC Slope Config - Start Point Time
    if ((result = WriteField(f, slope_config_.start_point_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Start gain
    if ((result = WriteField(f, slope_config_.start_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Width Time
    if ((result = WriteField(f, slope_config_.width_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - End Gain
    if ((result = WriteField(f, slope_config_.end_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Slope
    if ((result = WriteField(f, slope_config_.slope)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Extended Start Gain
    if ((result = WriteField(f, slope_config_.extended_start_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Extended End Gain
    if ((result = WriteField(f, slope_config_.extended_end_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Time
    if ((result = WriteField(f, slope_config_.tgc_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Gain Points
    if ((result = WriteField(f, slope_config_.gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Gain + Offset Points
    if ((result = WriteField(f, slope_config_.tgc_offset_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Time Points
    if ((result = WriteField(f, slope_config_.time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Interpolated Gain (dB)
    if ((result = WriteField(f, slope_config_.gain_db_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Interpolated Gain (linear)
    if ((result = WriteField(f, slope_config_.gain_lin_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Slope Config - Interpolated Time
    if ((result = WriteField(f, slope_config_.time_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    // ..... Points Config ..........................................................

       // TGC Points Config - Extended Start Enabled
    if ((result = WriteField(f, points_config_.extended_start)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Extended End Enabled
    if ((result = WriteField(f, points_config_.extended_end)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Extended Start Gain
    if ((result = WriteField(f, points_config_.extended_start_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Extended Start Time
    if ((result = WriteField(f, points_config_.extended_start_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Extended End Gain
    if ((result = WriteField(f, points_config_.extended_end_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Extended End Time
    if ((result = WriteField(f, points_config_.extended_end_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Time
    if ((result = WriteField(f, points_config_.tgc_time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Gain Points
    if ((result = WriteField(f, points_config_.gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Gain + Offset Points
    if ((result = WriteField(f, points_config_.tgc_offset_gain)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Time Points
    if ((result = WriteField(f, points_config_.time)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Interpolated Gain (dB)
    if ((result = WriteField(f, points_config_.gain_db_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Interpolated Gain (linear)
    if ((result = WriteField(f, points_config_.gain_lin_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    // TGC Points Config - Interpolated Time
    if ((result = WriteField(f, points_config_.time_interpolated)) < 0) return ELOG(charETGC_File, ETGC_File);

    return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SaveFileConfig (fstream &f)
{
int result;

// _____________________________________________________________________________
// ----- File Version

   if ((result = WriteField (f, AnsiString(TGCCFG_VERSION))) < 0) return ELOG(charETGC_File,ETGC_File);

// _____________________________________________________________________________
// ----- TGC Config

   // TGC Maximum Gain Value
   if ((result = WriteField (f, max_gain_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Minimum Gain Value
   if ((result = WriteField (f, min_gain_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Maximum Points Number
   if ((result = WriteField (f, max_point_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Maximum Step Value
   if ((result = WriteField (f, time_step_max_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Minimum Step Value
   if ((result = WriteField (f, time_step_min_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Linked Echo Start Enabled
   if ((result = WriteField (f, linked_echo_start_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Linked Echo Start Gate
   if ((result = WriteField (f, echo_start_gate_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Echo Start Delay Time
   if ((result = WriteField (f, echo_start_time_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Offset Gain
   if ((result = WriteField (f, offset_gain_)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // TGC Time Step
   if ((result = WriteField (f, time_step_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Interpolated Increase
   if ((result = WriteField (f, tgc_interpolated_inc_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Interpolated Points Number
   if ((result = WriteField (f, n_points_tgc_interpolated_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Start Point
   if ((result = WriteField (f, start_point_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Start Point Step
   if ((result = WriteField (f, start_point_step_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC End Point
   if ((result = WriteField (f, end_point_)) < 0) return ELOG(charETGC_File,ETGC_File);

   // Acquisition Start Time
   if ((result = WriteField (f, acq_start_time_)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // Acquisition End Time
   if ((result = WriteField (f, acq_end_time_)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

   // Config Type
   if ((result = WriteField (f, config_type_)) < 0) return (long)ELOG(charETGC_File,ETGC_File);

// ..... Slope Config ..........................................................

   // TGC Slope Config - Start Point Time
   if ((result = WriteField (f, slope_config_.start_point_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Start gain
   if ((result = WriteField (f, slope_config_.start_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Width Time
   if ((result = WriteField (f, slope_config_.width_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - End Gain
   if ((result = WriteField (f, slope_config_.end_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Slope
   if ((result = WriteField (f, slope_config_.slope)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Extended Start Gain
   if ((result = WriteField (f, slope_config_.extended_start_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Extended End Gain
   if ((result = WriteField (f, slope_config_.extended_end_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Time
   if ((result = WriteField (f, slope_config_.tgc_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Gain Points
   if ((result = WriteField (f, slope_config_.gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Gain + Offset Points
   if ((result = WriteField (f, slope_config_.tgc_offset_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Time Points
   if ((result = WriteField (f, slope_config_.time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Gain (dB)
   if ((result = WriteField (f, slope_config_.gain_db_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Gain (linear)
   if ((result = WriteField (f, slope_config_.gain_lin_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Slope Config - Interpolated Time
   if ((result = WriteField (f, slope_config_.time_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

// ..... Points Config ..........................................................

   // TGC Points Config - Extended Start Enabled
   if ((result = WriteField (f, points_config_.extended_start)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended End Enabled
   if ((result = WriteField (f, points_config_.extended_end)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended Start Gain
   if ((result = WriteField (f, points_config_.extended_start_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended Start Time
   if ((result = WriteField (f, points_config_.extended_start_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended End Gain
   if ((result = WriteField (f, points_config_.extended_end_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Extended End Time
   if ((result = WriteField (f, points_config_.extended_end_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Time
   if ((result = WriteField (f, points_config_.tgc_time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Gain Points
   if ((result = WriteField (f, points_config_.gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Gain + Offset Points
   if ((result = WriteField (f, points_config_.tgc_offset_gain)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Time Points
   if ((result = WriteField (f, points_config_.time)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Gain (dB)
   if ((result = WriteField (f, points_config_.gain_db_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Gain (linear)
   if ((result = WriteField (f, points_config_.gain_lin_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

   // TGC Points Config - Interpolated Time
   if ((result = WriteField (f, points_config_.time_interpolated)) < 0) return ELOG(charETGC_File,ETGC_File);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::PrintFileConfig (FILE *f)
{
int i, j, k;
bool unknown_tgc=false;

   if (f != NULL)
   {
//      if (enabled_) fprintf(f, "\r\n       Enabled:                    ON");
//      else fprintf(f, "\r\n       Enabled:                    OFF");

      switch(config_type_)
      {
      case TGC_POINTS:
         fprintf(f, "\r\n       Config Type:                TGC_POINTS");
         break;
      case TGC_SLOPE:
         fprintf(f, "\r\n       Config Type:                TGC_SLOPE");
         break;
      case TGC_ATTENUATION:
         fprintf(f, "\r\n       Config Type:                TGC_ATTENUATION");
         break;
      default:
         fprintf(f, "\r\n       Config Type:                (%d) Unknown", config_type_);
         unknown_tgc = true;
         break;
      }
      fprintf(f, "\r\n       N. Points Max.:             %d", max_point_);
      fprintf(f, "\r\n       Time Step Max.:             %.2f us", time_step_max_);
      fprintf(f, "\r\n       Time Step Min.:             %.2f us", time_step_min_);
      fprintf(f, "\r\n       Time Steps:                 %.2f us", time_step_);
      fprintf(f, "\r\n       TGC Interpolated Inc.:      %.2f us", tgc_interpolated_inc_);
      fprintf(f, "\r\n       N. TGC Interpolated Points: %d", n_points_tgc_interpolated_);
      fprintf(f, "\r\n       Offset Gain:                %.2f dB", offset_gain_);
      fprintf(f, "\r\n       Start Acquistion Time:      %.2f us", acq_start_time_);
      fprintf(f, "\r\n       End Acquistion Time:        %.2f us", acq_end_time_);
      fprintf(f, "\r\n       Start Point:                %d", start_point_);
      fprintf(f, "\r\n       End Point:                  %d", end_point_);
      fprintf(f, "\r\n       Range Gain:                 %.2f dB [%.2f dB .. %.2f dB]", range_gain_, min_gain_, max_gain_);

      // ----- POINTS CONFIG
      if (unknown_tgc || config_type_ == TGC_POINTS)
      {
         fprintf (f, "\r\n\r\n       TCG Curve Parameters (Points Config).-");
         fprintf (f, "\r\n       --------------------------------------");
         fprintf(f, "\r\n       Acquistion Time:    %.2f us", points_config_.tgc_time);

         if (points_config_.extended_start) fprintf(f, "\r\n       Extended TGC Start: ON");
         else fprintf(f, "\r\n       Extended TGC Start: OFF");
         if (points_config_.extended_end) fprintf(f, "\r\n       Extended TGC End:   ON");
         else fprintf(f, "\r\n       Extended TGC End:   OFF");

         fprintf(f, "\r\n       -> TCG Points Gain (dB): ");
         for (i=0; i<points_config_.gain.size(); i++)
            fprintf(f, "%.2f ", points_config_.gain[i]);

         fprintf(f, "\r\n       -> TCG Points Time (us): ");
         for (i=0; i<points_config_.time.size(); i++)
            fprintf(f, "%.2f ", points_config_.time[i]);

         fprintf(f, "\r\n       -> TCG Gain Offset Interpolated (dB): ");
         for (i=0; i<points_config_.tgc_offset_gain.size(); i++)
            fprintf(f, "%.2f ", points_config_.tgc_offset_gain[i]);

         if (points_config_.gain_db_interpolated.size() > 0)
         {
            fprintf(f, "\r\n       -> TCG Gain Interpolated (dB): ");
            for (i=k=0; i<points_config_.gain_db_interpolated.size(); k+=16)
            {
               fprintf(f, "\r\n          (%4d)", k);
               for (j=0; j<16 && i<points_config_.gain_db_interpolated.size(); j++, i++)
                  fprintf(f, " %6.2f", points_config_.gain_db_interpolated[i]);
            }
            fprintf(f, "\r\n");
         }
         else fprintf(f, "\r\n          TGC Gain Interpolated = Null");

         if (points_config_.time_interpolated.size() > 0)
         {
            fprintf(f, "\r\n       -> TCG Time Interpolated (us): ");
            for (i=k=0; i<points_config_.time_interpolated.size(); k+=16)
            {
               fprintf(f, "\r\n          (%4d)", k);
               for (j=0; j<16 && i<points_config_.time_interpolated.size(); j++, i++)
                  fprintf(f, " %6.2f", points_config_.time_interpolated[i]);
            }
            fprintf(f, "\r\n");
         }
         else fprintf(f, "\r\n          TGC Time Interpolated = Null");

         if (points_config_.gain_lin_interpolated.size() > 0)
         {
            fprintf(f, "\r\n       -> TCG Gain Interpolated (Factor): ");
            for (i=k=0; i<points_config_.gain_lin_interpolated.size(); k+=16)
            {
               fprintf(f, "\r\n          (%4d)", k);
               for (j=0; j<16 && i<points_config_.gain_lin_interpolated.size(); j++, i++)
                  fprintf(f, " %7.2f", points_config_.gain_lin_interpolated[i]);
            }
            fprintf(f, "\r\n");
         }
         else fprintf(f, "\r\n          TGC Gain Interpolated = Null");
      }

      // ----- SLOPE CONFIG
      if (unknown_tgc || config_type_ == TGC_SLOPE)
      {
         fprintf (f, "\r\n\r\n       TCG Curve Parameters (Slope Config).-");
         fprintf (f, "\r\n       -------------------------------------");
         fprintf(f, "\r\n       Acquistion Time: %.2f us", slope_config_.tgc_time);
         fprintf(f, "\r\n       Start Gain:      %.2f dB", slope_config_.start_gain);
         fprintf(f, "\r\n       End Gain:        %.2f dB", slope_config_.end_gain);
         fprintf(f, "\r\n       Width Time:      %.2f us", slope_config_.width_time);
         fprintf(f, "\r\n       Slope:           %.2f", slope_config_.slope);

         fprintf(f, "\r\n       -> TCG Points Gain (dB): ");
         for (i=0; i<slope_config_.gain.size(); i++)
            fprintf(f, "%.2f ", slope_config_.gain[i]);

         fprintf(f, "\r\n       -> TCG Points Time (us): ");
         for (i=0; i<slope_config_.time.size(); i++)
            fprintf(f, "%.2f ", slope_config_.time[i]);

         fprintf(f, "\r\n       -> TCG Gain Offset Interpolated (dB): ");
         for (i=0; i<slope_config_.tgc_offset_gain.size(); i++)
            fprintf(f, "%.2f ", slope_config_.tgc_offset_gain[i]);

         fprintf(f, "\r\n       -> TCG Gain Interpolated (dB): ");
         for (i=0; i<slope_config_.gain_db_interpolated.size(); i++)
            fprintf(f, "%.2f ", slope_config_.gain_db_interpolated[i]);

         fprintf(f, "\r\n       -> TCG Time Interpolated (dB): ");
         for (i=0; i<slope_config_.time_interpolated.size(); i++)
            fprintf(f, "%.2f ", slope_config_.time_interpolated[i]);

         fprintf(f, "\r\n       -> TCG Gain Interpolated (Factor): ");
         for (i=0; i<slope_config_.gain_lin_interpolated.size(); i++)
            fprintf(f, "%.3f ", slope_config_.gain_lin_interpolated[i]);
      }

      // ----- ATTENUATION CONFIG
      if (unknown_tgc || config_type_ == TGC_ATTENUATION)
      {
         fprintf(f, "\r\n\r\n       TCG Curve Parameters (Attenuation Config).-");
         fprintf(f, "\r\n       -------------------------------------------");
         fprintf(f, "\r\n       Acquistion Time:    %.2f us", attenuation_config_.tgc_time);
         fprintf(f, "\r\n       Start Gain:         %.2f dB", attenuation_config_.start_gain);
         fprintf(f, "\r\n       Attenuation Coeff.: %.2f dB/cm/MHz", attenuation_config_.attn_coefficient);
         fprintf(f, "\r\n       Frequency:          %.2f MHz", attenuation_config_.frequency);
         fprintf(f, "\r\n       Material Velocity:  %.2f m/s", attenuation_config_.material_velocity);

         fprintf(f, "\r\n       -> TCG Points Gain (dB): ");
         for (i=0; i<attenuation_config_.gain.size(); i++)
            fprintf(f, "%.2f ", attenuation_config_.gain[i]);

         fprintf(f, "\r\n       -> TCG Points Time (us): ");
         for (i=0; i<attenuation_config_.time.size(); i++)
            fprintf(f, "%.2f ", attenuation_config_.time[i]);

         fprintf(f, "\r\n       -> TCG Gain Interpolated (dB): ");
         for (i=0; i<attenuation_config_.gain_db_interpolated.size(); i++)
            fprintf(f, "%.2f ", attenuation_config_.gain_db_interpolated[i]);

         fprintf(f, "\r\n       -> TCG Time Interpolated (dB): ");
         for (i=0; i<attenuation_config_.time_interpolated.size(); i++)
            fprintf(f, "%.2f ", attenuation_config_.time_interpolated[i]);

         fprintf(f, "\r\n       -> TCG Gain Interpolated (Factor): ");
         for (i=0; i<attenuation_config_.gain_lin_interpolated.size(); i++)
            fprintf(f, "%.3f ", attenuation_config_.gain_lin_interpolated[i]);
      }
   }
   return ETGC_NONE;
}

