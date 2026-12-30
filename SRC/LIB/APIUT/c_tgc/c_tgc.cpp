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

#include <limits>
#include <math.h>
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
CTGC::CTGC (   float min_gain,
               float max_gain,
               float time_step_min,
               float time_step_max,
               float time_step,
               int max_point)
{
   range_gain_ = 40.;
   acq_start_time_ = 0;
   acq_end_time_ = 1;
   min_gain_ = min_gain;
   max_gain_ = max_gain;
   if (time_step == 0) time_step = (float)0.1;
   time_step_ = time_step;
   if (time_step_min == 0) time_step_min = (float)0.1;
   time_step_min_ = time_step_min;
   time_step_max_ = time_step_max;
   max_point_ = max_point;
   offset_gain_ = 0;
   echo_start_time_ = 0;
   config_type_ = TGC_POINTS;
   linked_echo_start_ = 0;
   enabled_ = false;

   slope_config_.start_point_time = 0;
   slope_config_.start_gain = 0;
   slope_config_.width_time = 0;
   slope_config_.end_gain = 0;
   slope_config_.slope = 0;
   slope_config_.extended_start_gain = 0;
   slope_config_.extended_end_gain = 0;
   slope_config_.tgc_time = 0;
   slope_config_.gain.clear();
   slope_config_.tgc_offset_gain.clear();
   slope_config_.time.clear();
   slope_config_.gain_db_interpolated.clear();
   slope_config_.gain_lin_interpolated.clear();
   slope_config_.time_interpolated.clear();

   attenuation_config_.start_gain = 0;
   attenuation_config_.attn_coefficient = 0;
   attenuation_config_.frequency = 5;
   attenuation_config_.material_velocity = 1500;
   attenuation_config_.tgc_time;
   attenuation_config_.gain.clear();
   attenuation_config_.time.clear();
   attenuation_config_.gain_db_interpolated.clear();
   attenuation_config_.gain_lin_interpolated.clear();
   attenuation_config_.time_interpolated.clear();

   points_config_.extended_start_gain = 0;
   points_config_.extended_start_time = 0;
   points_config_.extended_end_gain = 0;
   points_config_.extended_end_time = 0;
   points_config_.extended_start = false;
   points_config_.extended_end = false;
   points_config_.tgc_time = 0;
   points_config_.gain.clear();
   points_config_.tgc_offset_gain.clear();
   points_config_.time.clear();
   points_config_.gain_db_interpolated.clear();
   points_config_.gain_lin_interpolated.clear();
   points_config_.time_interpolated.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CTGC::~CTGC()
{
   SlopeClear();
   AttenuationClear();
   PointsClear();
};
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::Enabled (bool data) 
{
int result = ETGC_NONE;

   if (enabled_ != data)
   {
      if ((result = Set()) < 0) return RLOG(result);
      enabled_ = data;
   }   
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC::SlopeClear(void)
{
//   gain_.clear();
   slope_config_.tgc_offset_gain.clear();
   slope_config_.gain_db_interpolated.clear();
   slope_config_.gain_lin_interpolated.clear();
   slope_config_.gain.clear();
   slope_config_.time_interpolated.clear();
   slope_config_.time.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC::AttenuationClear(void)
{
   //attenuation_config_.tgc_offset_gain.clear();
   attenuation_config_.gain_db_interpolated.clear();
   attenuation_config_.gain_lin_interpolated.clear();
   attenuation_config_.gain.clear();
   attenuation_config_.time_interpolated.clear();
   attenuation_config_.time.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CTGC::PointsClear(void)
{
   points_config_.tgc_offset_gain.clear();
   points_config_.gain_db_interpolated.clear();
   points_config_.gain_lin_interpolated.clear();
   points_config_.gain.clear();
   points_config_.time_interpolated.clear();
   points_config_.time.clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::Reset (float gain)
{
int result;

   points_config_.time.clear();
   points_config_.gain.clear();
   points_config_.tgc_offset_gain.clear();
   points_config_.time.push_back(acq_start_time_);
   points_config_.gain.push_back(gain);
   points_config_.tgc_offset_gain.push_back(gain);
   points_config_.time.push_back(acq_end_time_);
   points_config_.gain.push_back(gain);
   points_config_.tgc_offset_gain.push_back(gain);

   if ((result = SetSlope (0, gain, 0, 0, 0)) < 0) return RLOG(result);

   if ((result = SetAttenuationCoefficient (0, gain, 0)) < 0) return RLOG(result);

   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::TimeSort (void)
{
int i, j, size;
float swap;
vector<float> extended_gain_swap, extended_time_swap;
bool fin;

   size = (int)points_config_.tgc_offset_gain.size();
	if (  size == 0 ||
         size != points_config_.time.size() ||
         size != points_config_.gain.size())
		return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   for (i=1; i<size; i++)
	{
		for (j=0; j<size - 1; j++)
		{
			if (points_config_.time[j] > points_config_.time[j+1])
			{
				swap = points_config_.time[j];
				points_config_.time[j] = points_config_.time[j+1];
				points_config_.time[j+1] = swap;

				swap = points_config_.gain[j];
				points_config_.gain[j] = points_config_.gain[j+1];
				points_config_.gain[j+1] = swap;

				swap = points_config_.tgc_offset_gain[j];
				points_config_.tgc_offset_gain[j] = points_config_.tgc_offset_gain[j+1];
				points_config_.tgc_offset_gain[j+1] = swap;
			}
		}
	}
   if (points_config_.time[0] < 0) return ELOG(charETGC_Parameter,ETGC_Parameter);

	for (i=0; i<(int)points_config_.time.size()-1;)// i++)
	{
      if (points_config_.time[i] == points_config_.time[i+1])
      {
         points_config_.time.erase(points_config_.time.begin() + i);
         points_config_.gain.erase(points_config_.gain.begin() + i);
         points_config_.tgc_offset_gain.erase(points_config_.tgc_offset_gain.begin() + i);
      }
      else i++;
   }

   for (i=0; i<(int)points_config_.tgc_offset_gain.size(); i++)
   {
      if (points_config_.tgc_offset_gain[i] > max_gain_)
         points_config_.tgc_offset_gain[i] = max_gain_;
      else if (points_config_.tgc_offset_gain[i] < min_gain_)
         points_config_.tgc_offset_gain[i] = min_gain_;
   }

   for (i=0; i<(int)points_config_.gain.size(); i++)
   {
      if (points_config_.gain[i] > max_gain_) points_config_.gain[i] = max_gain_;
      else if (points_config_.gain[i] < min_gain_) points_config_.gain[i] = min_gain_;
   }

   start_point_ = 0;
   if (linked_echo_start_ == 0)
   {
      for (i=1, fin=false; !fin && i<size; i++)
      {
         if (points_config_.tgc_offset_gain[i] != points_config_.tgc_offset_gain[i-1])
         {
            fin = true;
            start_point_ = i-1;
         }
      }
   }

   end_point_ = (int)points_config_.tgc_offset_gain.size()-1;
   for (i=(int)points_config_.tgc_offset_gain.size()-1, fin=false; !fin && i>0; i--)
   {
      if (points_config_.tgc_offset_gain[i] != points_config_.tgc_offset_gain[i-1])
      {
         fin = true;
         end_point_ = i;
      }
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::Set(void)
{
int result, n_points;
float echo_start_time;

   switch (config_type_)
   {
   case TGC_POINTS:
      n_points = (int)points_config_.time.size();
      if (  n_points == 0 ||
            n_points != points_config_.gain.size() ||
            n_points != points_config_.tgc_offset_gain.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

      if (linked_echo_start_ == 1) echo_start_time = echo_start_time_;
      else echo_start_time = 0;

      if (n_points > 1)
      {
         if ((result = TimeSort()) < 0) return RLOG(result);

         // Tiempo total de la curva TGC
         if ((points_config_.tgc_time = echo_start_time + points_config_.time[end_point_] - points_config_.time[start_point_]) <= 0)
            return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      }
      else points_config_.tgc_time = echo_start_time + acq_end_time_;

      tgc_interpolated_inc_ = time_step_min_;
      n_points_tgc_interpolated_ = Round32((points_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);
      for ( ;
               n_points_tgc_interpolated_ > max_point_ &&
               tgc_interpolated_inc_ <= time_step_max_;
                  tgc_interpolated_inc_ += time_step_)
         n_points_tgc_interpolated_ = Round32((points_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);

      if ((n_points_tgc_interpolated_ = PointsInterpolate()) < 0) return RLOG(result);
      break;

   case TGC_SLOPE:
      n_points = (int)slope_config_.time.size();
      if (  n_points == 0 ||
            n_points != slope_config_.gain.size() ||
            n_points != slope_config_.tgc_offset_gain.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

      if (linked_echo_start_ == 1) echo_start_time = echo_start_time_;
      else echo_start_time = 0;

      slope_config_.tgc_time = echo_start_time + acq_end_time_;

      tgc_interpolated_inc_ = time_step_min_;
      n_points_tgc_interpolated_ = Round32((slope_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);
      for ( ;
               n_points_tgc_interpolated_ > max_point_ &&
               tgc_interpolated_inc_ <= time_step_max_;
                  tgc_interpolated_inc_ += time_step_)
         n_points_tgc_interpolated_ = Round32((slope_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);

      if ((n_points_tgc_interpolated_ = SlopeInterpolate()) < 0) return RLOG(n_points_tgc_interpolated_);
      break;

   case TGC_ATTENUATION:
      if (linked_echo_start_ == 1) echo_start_time = echo_start_time_;
      else echo_start_time = 0;

      attenuation_config_.tgc_time = echo_start_time + acq_end_time_;

      tgc_interpolated_inc_ = time_step_min_;
      n_points_tgc_interpolated_ = Round32((attenuation_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);
      for ( ;
               n_points_tgc_interpolated_ > max_point_ &&
               tgc_interpolated_inc_ <= time_step_max_;
                  tgc_interpolated_inc_ += time_step_)
         n_points_tgc_interpolated_ = Round32((attenuation_config_.tgc_time + echo_start_time) / tgc_interpolated_inc_);

      if ((n_points_tgc_interpolated_ = AttenuationInterpolate()) < 0) return RLOG(n_points_tgc_interpolated_);
      break;
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::Set (   float *tgc_time,
                  float *tgc_gain,
                  unsigned short n_points)
{
int i, result;

   if (n_points < 2 || n_points > max_point_)
      Reset(offset_gain_);

   PointsClear();
   for (i=0; i<n_points; i++)
   {
	   points_config_.gain.push_back(tgc_gain[i]);
	   points_config_.tgc_offset_gain.push_back(tgc_gain[i] + offset_gain_);
	   points_config_.time.push_back(tgc_time[i]);

	   points_config_.gain.push_back(tgc_gain[i]);
	   points_config_.tgc_offset_gain.push_back(tgc_gain[i] + offset_gain_);
	   points_config_.time.push_back(tgc_time[i]);
   }
   points_config_.tgc_offset_gain = points_config_.gain;
   offset_gain_ = 0;

   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SlopeInterpolate(void)
{
int n_points = (int)slope_config_.time.size();
float gain, b, t, tgc_width_time, start_point_time, t_slope;
vector<float> gain_db_interpolated;
vector<float> gain_lin_interpolated;
vector<float> time_interpolated;

   if (n_points == 0 || n_points != slope_config_.tgc_offset_gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   slope_config_.gain_db_interpolated.clear();
   slope_config_.gain_lin_interpolated.clear();
   slope_config_.time_interpolated.clear();

   if (linked_echo_start_ == 1)
   {
      if (echo_start_time_ > 0) start_point_time = echo_start_time_;
      else start_point_time = 0;
   }
   else start_point_time = slope_config_.time[0];// - acq_start_time_;

	// Realiza la interpolación lineal
   if (slope_config_.width_time > 0) tgc_width_time = slope_config_.width_time;
   else tgc_width_time = acq_end_time_;
   if (linked_echo_start_ == 1)
   {
      for ( t = 0;
               t < acq_end_time_ &&
               t < start_point_time;
                  t += tgc_interpolated_inc_)
      {
         slope_config_.gain_db_interpolated.push_back(slope_config_.tgc_offset_gain[0]);
         slope_config_.gain_lin_interpolated.push_back(dB2Linear(slope_config_.tgc_offset_gain[0] - offset_gain_));
         slope_config_.time_interpolated.push_back(t);
      }
   }
   else
   {
      if (slope_config_.extended_start_gain > 0)
      {
         b = slope_config_.tgc_offset_gain[0] - slope_config_.slope * start_point_time;
         for ( t = 0;
                  t < acq_end_time_ &&
                  t < start_point_time - acq_start_time_;
                     t += tgc_interpolated_inc_)
         {
            gain = slope_config_.slope * t + b;
            if (gain > max_gain_) gain = max_gain_;
            else if (gain < min_gain_) gain = min_gain_;
            slope_config_.gain_db_interpolated.push_back(gain);
            slope_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
            slope_config_.time_interpolated.push_back(t);
         }
      }
      else
      {
         for (t=0;
                  t < acq_end_time_ &&
                  t < start_point_time - acq_start_time_;
                     t += tgc_interpolated_inc_)
         {
            slope_config_.gain_lin_interpolated.push_back(dB2Linear(slope_config_.tgc_offset_gain[0] - offset_gain_));
            slope_config_.gain_db_interpolated.push_back(slope_config_.tgc_offset_gain[0]);
            slope_config_.time_interpolated.push_back(t);
         }
      }
   }

//   b = slope_config_.tgc_offset_gain[0] - slope_config_.slope * start_point_time;
//   for ( ;
//            t < acq_end_time_ &&
//            (slope_config_.extended_end_gain == 2 || t < start_point_time + tgc_width_time);
//               t += tgc_interpolated_inc_)
//   {
//      gain = slope_config_.slope * t + b;
//      if (gain > max_gain_) gain = max_gain_;
//      else if (gain < min_gain_) gain = min_gain_;
//      slope_config_.gain_db_interpolated.push_back(gain);
//      slope_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
//      slope_config_.time_interpolated.push_back(t);
//   }

   for ( t_slope = 0;
            t < acq_end_time_ &&
            (slope_config_.extended_end_gain == 2 || t_slope < tgc_width_time);
               t += tgc_interpolated_inc_,
               t_slope += tgc_interpolated_inc_)
   {
      gain = slope_config_.slope * t_slope + slope_config_.tgc_offset_gain[0];
      if (gain > max_gain_) gain = max_gain_;
      else if (gain < min_gain_) gain = min_gain_;
      slope_config_.gain_db_interpolated.push_back(gain);
      slope_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
      slope_config_.time_interpolated.push_back(t);
   }

   switch (slope_config_.extended_end_gain)
   {
   case 1: gain = slope_config_.end_gain; break;
   }

   for ( ; t < acq_end_time_; t += tgc_interpolated_inc_)
   {
      slope_config_.gain_db_interpolated.push_back(gain);
      slope_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
      slope_config_.time_interpolated.push_back(t);
   }
   return (int)slope_config_.time_interpolated.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::AttenuationInterpolate(void)
{
int n_points = (int)attenuation_config_.time.size();
float slope, gain, b, t, tgc_width_time, start_point_time;
vector<float> gain_db_interpolated;
vector<float> gain_lin_interpolated;
vector<float> time_interpolated;

   //if (n_points == 0 || n_points != attenuation_config_.tgc_offset_gain.size())
   //   return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   if (attenuation_config_.start_gain > max_gain_) attenuation_config_.start_gain = max_gain_;

   attenuation_config_.gain_db_interpolated.clear();
   attenuation_config_.gain_lin_interpolated.clear();
   attenuation_config_.time_interpolated.clear();

   slope = attenuation_config_.attn_coefficient * attenuation_config_.frequency * attenuation_config_.material_velocity / (float)10000.;
   
   if (linked_echo_start_ == 1)
   {
      if (echo_start_time_ > 0) start_point_time = echo_start_time_;
      else start_point_time = 0;
   }
   else start_point_time = attenuation_config_.time[0];// - acq_start_time_;

	//end_gain = attenuation_config_.start_gain + (acq_end_time_ - acq_start_time_) * tgc_interpolated_inc_;
 //  if (end_gain - attenuation_config_.start_gain > range_gain_) end_gain = range_gain_ + attenuation_config_.start_gain;
 //  if (end_gain > max_gain_) end_gain = max_gain_;

   // Realiza la interpolación lineal
//   if (attenuation_config_.width_time > 0) tgc_width_time = attenuation_config_.width_time;
//   else
   tgc_width_time = acq_end_time_;
   if (linked_echo_start_ == 1)
   {
      for ( t = 0;
               t < acq_end_time_ &&
               t < start_point_time;
                  t += tgc_interpolated_inc_)
      {
         attenuation_config_.gain_db_interpolated.push_back(attenuation_config_.start_gain);
         attenuation_config_.gain_lin_interpolated.push_back(dB2Linear(attenuation_config_.start_gain - offset_gain_));
         attenuation_config_.time_interpolated.push_back(t);
      }
   }
   else
   {
      t = 0;
      if (  points_config_.extended_start &&
            points_config_.tgc_offset_gain.size() > 1 &&
            points_config_.time.size() > 1)
      {
         for (; t < points_config_.time[0]; t += tgc_interpolated_inc_)
         {
            b = attenuation_config_.start_gain - slope * start_point_time;
            gain = slope * t + b;
            if (gain > max_gain_) gain = max_gain_;
            else if (gain < min_gain_) gain = min_gain_;
            points_config_.gain_db_interpolated.push_back(gain);
            points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
            points_config_.time_interpolated.push_back(t);
         }
      }
      else
      {
         for (;
                  t < acq_end_time_ &&
                  t < start_point_time - acq_start_time_;
                     t += tgc_interpolated_inc_)
         {
            attenuation_config_.gain_lin_interpolated.push_back(dB2Linear(attenuation_config_.start_gain - offset_gain_));
         }
         attenuation_config_.gain_db_interpolated.push_back(attenuation_config_.start_gain);
         attenuation_config_.time_interpolated.push_back(start_point_time);
         t = start_point_time + tgc_interpolated_inc_;
      }
   }

   b = attenuation_config_.start_gain - slope * start_point_time;
   if (points_config_.extended_end)
   {
      for (; t < acq_end_time_; t += tgc_interpolated_inc_)
      {
         gain = slope * t + b;
         if (gain > max_gain_) gain = max_gain_;
         else if (gain < min_gain_) gain = min_gain_;
         points_config_.gain_db_interpolated.push_back(gain);
         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         points_config_.time_interpolated.push_back(t);
      }
   }

//   if (attenuation_config_.extended_end_gain == 2)
//   {
//      for ( ;
//               t < acq_end_time_;
//                  t += tgc_interpolated_inc_)
//      {
//         gain = slope * t + b;
//
//         if (gain - attenuation_config_.start_gain > range_gain_) gain = range_gain_ + attenuation_config_.start_gain;
//         if (gain > max_gain_) gain = max_gain_;
//         else if (gain < min_gain_) gain = min_gain_;
//
//         attenuation_config_.gain_db_interpolated.push_back(gain);
//         attenuation_config_.gain_lin_interpolated.push_back(dB2Linear(gain));
//         attenuation_config_.time_interpolated.push_back(t);
//      }
//   }
//   else
   {
      for ( ;
               t < acq_end_time_ &&
               t < start_point_time + tgc_width_time;
                  t += tgc_interpolated_inc_)
      {
         gain = slope * t + b;

         if (gain - attenuation_config_.start_gain > range_gain_) gain = range_gain_ + attenuation_config_.start_gain;
         if (gain > max_gain_) gain = max_gain_;
         else if (gain < min_gain_) gain = min_gain_;

         attenuation_config_.gain_db_interpolated.push_back(gain);
         attenuation_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         attenuation_config_.time_interpolated.push_back(t);
      }
//   gain = 0;
//      if (attenuation_config_.extended_end_gain == 0) gain = attenuation_config_.end_gain;
      for ( ; t < acq_end_time_; t += tgc_interpolated_inc_)
      {
         attenuation_config_.gain_db_interpolated.push_back(gain);
         attenuation_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         attenuation_config_.time_interpolated.push_back(t);
      }
   }
//   config_type_ = TGC_ATTENUATION; // Configuración por pendiente
   return (int)attenuation_config_.time_interpolated.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::PointsInterpolate(void)
{
int i, n_points = (int)points_config_.time.size();
float gain, m, b, t, start_point_time, t_slope;
vector<float> gain_db_interpolated;
vector<float> gain_lin_interpolated;
vector<float> time_interpolated;

   if (n_points == 0 || n_points != points_config_.tgc_offset_gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   points_config_.gain_db_interpolated.clear();
   points_config_.gain_lin_interpolated.clear();
   points_config_.time_interpolated.clear();

   if (linked_echo_start_ == 1)
   {
      if (echo_start_time_ > 0) start_point_time = echo_start_time_;
      else start_point_time = 0;
   }
   else start_point_time = points_config_.time[0];// - acq_start_time_;

	// Realiza la interpolación lineal
   if (linked_echo_start_ == 1)
   {
      for ( t = 0;
               t < acq_end_time_ &&
               t < start_point_time;
                  t += tgc_interpolated_inc_)
      {
         points_config_.gain_db_interpolated.push_back(points_config_.tgc_offset_gain[0]);
         points_config_.gain_lin_interpolated.push_back(dB2Linear(points_config_.tgc_offset_gain[0] - offset_gain_));
         points_config_.time_interpolated.push_back(t);
      }
   }
   else
   {
      t = 0;
      if (  points_config_.extended_start &&
            points_config_.tgc_offset_gain.size() > 1 &&
            points_config_.time.size() > 1)
      {
         for (; t < points_config_.time[0]; t += tgc_interpolated_inc_)
         {
            m = (points_config_.tgc_offset_gain[1] - points_config_.tgc_offset_gain[0]) / (points_config_.time[1] - points_config_.time[0]);
            b = points_config_.tgc_offset_gain[0] - m * points_config_.time[0];
            gain = m * t + b;
            if (gain > max_gain_) gain = max_gain_;
            else if (gain < min_gain_) gain = min_gain_;
            points_config_.gain_db_interpolated.push_back(gain);
            points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
            points_config_.time_interpolated.push_back(t);
         }
      }

      for (;
               t < acq_end_time_ &&
               t < start_point_time - acq_start_time_;
                  t += tgc_interpolated_inc_)
      {
         points_config_.gain_lin_interpolated.push_back(dB2Linear(points_config_.tgc_offset_gain[0] - offset_gain_));
         points_config_.gain_db_interpolated.push_back(points_config_.tgc_offset_gain[0] - offset_gain_);
         points_config_.time_interpolated.push_back(t);
      }
   }

   for ( i = 0;
            i < points_config_.tgc_offset_gain.size() - 1 &&
            i < points_config_.tgc_offset_gain.size() - 1;
               i++)
   {
      m = (points_config_.tgc_offset_gain[i+1] - points_config_.tgc_offset_gain[i]) / (points_config_.time[i+1] - points_config_.time[i]);
      b = points_config_.tgc_offset_gain[i] - m * points_config_.time[i];
//      for ( ;
//               t < acq_end_time_ &&
//               t < points_config_.time[i+1];
//                  t += tgc_interpolated_inc_)
//      {
//         gain = m * t + b;
//         if (gain > max_gain_) gain = max_gain_;
//         else if (gain < min_gain_) gain = min_gain_;
//         points_config_.gain_db_interpolated.push_back(gain);
//         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
//         points_config_.time_interpolated.push_back(t);
//      }

      for ( t_slope = 0;
               t < acq_end_time_ &&
               t_slope < points_config_.time[i+1] - points_config_.time[i];
                  t += tgc_interpolated_inc_,
                  t_slope += tgc_interpolated_inc_)
      {
         gain = m * t_slope + points_config_.tgc_offset_gain[i];
         if (gain > max_gain_) gain = max_gain_;
         else if (gain < min_gain_) gain = min_gain_;
         points_config_.gain_db_interpolated.push_back(gain);
         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         points_config_.time_interpolated.push_back(t);
      }
   }
   for (; points_config_.time_interpolated.size() < 60; t += tgc_interpolated_inc_)
   {
       points_config_.gain_db_interpolated.push_back(gain);
       points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
       points_config_.time_interpolated.push_back(t);
   }
   gain = points_config_.tgc_offset_gain.back();

   if (points_config_.extended_end)
   {
      for (t_slope = 0; t < acq_end_time_; t += tgc_interpolated_inc_, t_slope += tgc_interpolated_inc_)
      {
         gain = m * t_slope + points_config_.tgc_offset_gain.back();//b;
         if (gain > max_gain_) gain = max_gain_;
         else if (gain < min_gain_) gain = min_gain_;
         points_config_.gain_db_interpolated.push_back(gain);
         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         points_config_.time_interpolated.push_back(t);
      }
   }
   else
   {
      for (; t < acq_end_time_; t += tgc_interpolated_inc_)
      {
         if (gain > max_gain_) gain = max_gain_;
         else if (gain < min_gain_) gain = min_gain_;
         points_config_.gain_db_interpolated.push_back(gain);
         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain - offset_gain_));
         points_config_.time_interpolated.push_back(t);
      }
   }

//   gain = 0;
//   if (points_config_.extended_end_gain == 0) gain = points_config_.end_gain;
//   for ( ; t < acq_end_time_; t += tgc_interpolated_inc_)
//   {
//      points_config_.gain_db_interpolated.push_back(gain);
//      points_config_.gain_lin_interpolated.push_back(dB2Linear(gain));
//      points_config_.time_interpolated.push_back(t);
//   }

//   if (  points_config_.extended_end_gain == 2 &&
//         points_config_.tgc_offset_gain.size() > 1 &&
//         points_config_.time.size() > 1)
//   {
//      last_gain = points_config_.tgc_offset_gain[points_config_.tgc_offset_gain.size()];
//      ant_last_gain = points_config_.tgc_offset_gain[points_config_.tgc_offset_gain.size()-1];
//      last_time = points_config_.tgc_offset_gain[points_config_.time.size()];
//      ant_last_time = points_config_.tgc_offset_gain[points_config_.time.size()-1];
//      m = (last_gain - ant_last_gain) / (last_time - ant_last_time);
//      b = last_gain - m * last_time;
//      for ( ;
//               t < acq_end_time_;
//                  t += tgc_interpolated_inc_)
//      {
//         gain = m * t + b;
//         if (gain > max_gain_) gain = max_gain_;
//         else if (gain < min_gain_) gain = min_gain_;
//         points_config_.gain_db_interpolated.push_back(gain);
//         points_config_.gain_lin_interpolated.push_back(dB2Linear(gain));
//         points_config_.time_interpolated.push_back(t);
//      }
//   }
//   config_type_ = TGC_POINTS; // Configuración por puntos
   return (int)points_config_.time_interpolated.size();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetTimeSize (void)
{
int result = 0;

   switch (config_type_)
   {
   case TGC_POINTS: result = (int)points_config_.time.size(); break;
   case TGC_SLOPE: result = (int)slope_config_.time.size(); break;
   case TGC_ATTENUATION: result = (int)attenuation_config_.time.size(); break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetOffsetGain (float data)
{
int i, n_points, result;

   if (offset_gain_ == data) return ETGC_NONE;
//      if (tgc_offset_gain_.size() == 0 || points_config_.gain.size() == 0)
//         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

   //   DelExtended();

//      if (tgc_offset_gain_.size() != points_config_.gain.size())
//         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);

//      for (i=0; i<gain_.size() && i<tgc_offset_gain_.size(); i++)
//         tgc_offset_gain_[i] = points_config_.gain[i] + data;
   n_points = (int)points_config_.gain.size();
   if (points_config_.tgc_offset_gain.size() != n_points)
      points_config_.tgc_offset_gain.resize(n_points);
   for (i=0; i<points_config_.gain.size() && i<points_config_.tgc_offset_gain.size(); i++)
      points_config_.tgc_offset_gain[i] = points_config_.gain[i] + data;

   n_points = (int)slope_config_.gain.size();
   if (slope_config_.tgc_offset_gain.size() != n_points)
      slope_config_.tgc_offset_gain.resize(n_points);
   for (i=0; i<n_points; i++)
      slope_config_.tgc_offset_gain[i] = slope_config_.gain[i] + data;

   attenuation_config_.start_gain = data;

   if ((result = Set()) < 0) return RLOG(result);
   offset_gain_ = data;
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetLinkedEchoStartEnable (int enabled, int echo_start_gate)
{
int result;

	if (echo_start_gate < 0 || echo_start_gate > 3) return ELOG(charETGC_Parameter, ETGC_Parameter);
   echo_start_gate_ = echo_start_gate;
	if (enabled != 0) linked_echo_start_ = 1;
   else linked_echo_start_ = 0;
   if ((result = Set()) < 0) return RLOG(result);
	return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetLinkedEchoStartTime (float data)
{
int result;

   if (data < 0) return ELOG(charETGC_Parameter, ETGC_Parameter);
   echo_start_time_ = data;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetSlope ( float start_point_time,
                     float start_gain,
                     float end_gain,
                     float width_time,
                     float slope)
{
int result;

   SlopeClear();
   slope *= 2;
   slope_config_.gain.push_back(start_gain);
   slope_config_.time.push_back(start_point_time);
   slope_config_.tgc_offset_gain.push_back(start_gain);// + offset_gain_);

//   slope_config_.start_point_time = start_point_time;
   slope_config_.start_gain = start_gain;
   slope_config_.width_time = width_time;
   slope_config_.end_gain = end_gain;
   slope_config_.slope = slope;
   start_point_ = 0;

   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetAttenuationCoefficient (  float start_point_time,
                                       float start_gain,
                                       float attn_coefficient)
{
int result;

   AttenuationClear();
   attenuation_config_.attn_coefficient = attn_coefficient;
   attenuation_config_.gain.push_back(start_gain);
   attenuation_config_.time.push_back(start_point_time);
   //attenuation_config_.tgc_offset_gain.push_back(start_gain);// + offset_gain_);

//   attenuation_config_.start_point_time = start_point_time;
   attenuation_config_.start_gain = start_gain;

   start_point_ = 0;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetPoint (float time, float gain, int point)
{
int result, point_old;//, n_points = (int)points_config_.gain.size();

   if (  point >= 0 &&
         point < (int)points_config_.gain.size() &&
         point < (int)points_config_.time.size() &&
         point < (int)points_config_.tgc_offset_gain.size())
   {
      if ((point_old = GetIndexPoint(time)) >= 0)
      {
         points_config_.gain[point_old] = gain;
         points_config_.tgc_offset_gain[point_old] = gain + offset_gain_;
         if ((result = Set()) < 0) return RLOG(result);
      }
      else
      {
         points_config_.time[point] = time;
         points_config_.gain[point] = gain;
         points_config_.time[point] = time;
         points_config_.tgc_offset_gain[point] = gain + offset_gain_;
         if ((result = Set()) < 0) return RLOG(result);
      }
   }
   else return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   return GetIndexPoint(time);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::AddPoint(float time, float gain)
{
int result, n_points;

   points_config_.gain.push_back(gain);
   points_config_.time.push_back(time);
   points_config_.tgc_offset_gain.push_back(gain + offset_gain_);
   if ((n_points = (int)points_config_.gain.size()) != (int)points_config_.time.size())
      return ELOG(charETGC_DataInconsistency,ETGC_DataInconsistency);
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::AddPoint(int point)
{
int result, selected_point = 0;

   if (  (int)points_config_.time.size() == 0 ||
         (int)points_config_.gain.size() == 0 ||
         (int)points_config_.tgc_offset_gain.size() == 0)
   {
      points_config_.time.push_back(acq_start_time_);
      points_config_.gain.push_back(0);
      points_config_.tgc_offset_gain.push_back(0);

      points_config_.time.push_back(acq_end_time_);
      points_config_.gain.push_back(0);
      points_config_.tgc_offset_gain.push_back(0);
   }
   else if (point < (int)points_config_.time.size()-1)
   {
#if defined(_MSC_VER)
      points_config_.time.insert (  points_config_.time.begin() + point + 1,
                                    1,
                                    points_config_.time[point] + (points_config_.time[point+1] - points_config_.time[point])/2);
      points_config_.gain.insert (  points_config_.gain.begin() + point + 1,
                                    1,
                                    points_config_.gain[point] + (points_config_.gain[point+1] - points_config_.gain[point])/2);
      points_config_.tgc_offset_gain.insert (   points_config_.tgc_offset_gain.begin() + point + 1,
                                                1,
                                                points_config_.tgc_offset_gain[point] + (points_config_.tgc_offset_gain[point+1] - points_config_.tgc_offset_gain[point])/2);
#else
      points_config_.time.insert (  1 + &points_config_.time[point],
                                    1,
                                    points_config_.time[point] + (points_config_.time[point+1] - points_config_.time[point])/2);
      points_config_.gain.insert (  1 + &points_config_.gain[point],
                                    1,
                                    points_config_.gain[point] + (points_config_.gain[point+1] - points_config_.gain[point])/2);
      points_config_.tgc_offset_gain.insert (   1 + &points_config_.tgc_offset_gain[point],
                                                1,
                                                points_config_.tgc_offset_gain[point] + (points_config_.tgc_offset_gain[point+1] - points_config_.tgc_offset_gain[point])/2);
#endif
      selected_point = point + 1;
   }
   else if (points_config_.time.back() < acq_end_time_)
	{
      points_config_.time.push_back(points_config_.time.back() + (acq_end_time_ - points_config_.time.back())/2);
      points_config_.gain.push_back(points_config_.gain.back());
      points_config_.tgc_offset_gain.push_back(points_config_.tgc_offset_gain.back());
      selected_point = point + 1;
	}
   else
	{
      points_config_.time.push_back(points_config_.time.back() - (points_config_.time.back() - points_config_.time[points_config_.time.size()-2])/2);
      points_config_.gain.push_back(points_config_.gain.back() - (points_config_.gain.back() - points_config_.gain[points_config_.gain.size()-2])/2);
      points_config_.tgc_offset_gain.push_back(points_config_.gain.back() - (points_config_.tgc_offset_gain.back() - points_config_.tgc_offset_gain[points_config_.gain.size()-2])/2);
      selected_point = point;
	}

   //tgc_offset_gain_ = gain_;
//   offset_gain_ = 0;
   if ((result = Set()) < 0) return RLOG(result);
   return selected_point;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::DeletePoint(int point)
{
int result, n_points;// = (int)gain_.size();

   if (points_config_.gain.size() > 2 && points_config_.time.size() > 2)
   {
      if (point >= 0 && point < points_config_.gain.size() && point < points_config_.time.size())
      {
//         gain_.erase(gain_.begin() + point);
//         time_.erase(time_.begin() + point);
         points_config_.gain.erase(points_config_.gain.begin() + point);
//         tgc_offset_gain_ = points_config_.gain;
         points_config_.tgc_offset_gain.erase(points_config_.tgc_offset_gain.begin() + point);
         points_config_.time.erase(points_config_.time.begin() + point);
//         points_config_.tgc_offset_gain = points_config_.gain;
   //         offset_gain_ = 0;
         if ((n_points = (int)points_config_.gain.size()) != points_config_.time.size())
            return ELOG(charETGC_DataInconsistency,ETGC_DataInconsistency);
         if ((result = Set()) < 0)
            return RLOG(result);
      }
      else return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetExtended (bool extended_start, bool extended_end)
{
int result;

   this->points_config_.extended_start = extended_start;
   this->points_config_.extended_end = extended_end;
   points_config_.extended_start = extended_start;
   points_config_.extended_end = extended_end;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetSlopeExtendedStartGain (int data)
{
int result;

   this->slope_config_.extended_start_gain = data;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetSlopeExtendedEndGain (int data)
{
int result;

   this->slope_config_.extended_end_gain = data;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetAcqTime (float acq_start_time, float acq_end_time)
{
int result;

   this->acq_start_time_ = acq_start_time;
   this->acq_end_time_ = acq_end_time;
   if ((result = Set()) < 0) return RLOG(result);
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetTGCPoint (float *time, float *gain, int point)
{
int result = ETGC_NONE;

   if (time != NULL || gain != NULL)
   {
      if (points_config_.tgc_offset_gain.size() > point)
//      if (gain_.size() > point)
      {
         if (points_config_.time.size() > point)
         {
            if (time != NULL) *time = points_config_.time[point];
            if (gain != NULL) *gain = points_config_.tgc_offset_gain[point];
//            if (gain != NULL) *gain = gain_[point];
         }
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CTGC::GetTGCPointTime (int point)
{
float result = ETGC_NONE;

//   if (PointStartExtended()) point++;
   if (points_config_.time.size() > point) result = points_config_.time[point];
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CTGC::GetTGCPointGain (int point)
{
float result = ETGC_NONE;

   if (points_config_.gain.size() > point) result = points_config_.gain[point];// + offset_gain_;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrdBGain (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.tgc_offset_gain.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)points_config_.tgc_offset_gain.size();
         result = &points_config_.tgc_offset_gain[0];
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.tgc_offset_gain.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)slope_config_.tgc_offset_gain.size();
         result = &slope_config_.tgc_offset_gain[0];
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_db_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)attenuation_config_.gain_db_interpolated.size();
         result = &attenuation_config_.gain_db_interpolated[0];
      }
      break;
   }   
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetGain (float *gain, int mem_size)
{
int n_data;

   switch (config_type_)
   {
   case TGC_POINTS:
      n_data = (int)points_config_.tgc_offset_gain.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(gain, &points_config_.tgc_offset_gain[0], n_data * sizeof(float));
      break;
   case TGC_SLOPE:
      n_data = (int)slope_config_.tgc_offset_gain.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(gain, &slope_config_.tgc_offset_gain[0], n_data * sizeof(float));
      break;
   case TGC_ATTENUATION:
      n_data = (int)attenuation_config_.gain_db_interpolated.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(gain, &attenuation_config_.gain_db_interpolated[0], n_data * sizeof(float));
      break;
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetPointsGain (float *gain, int mem_size)
{
int n_data;

   n_data = (int)points_config_.gain.size();
   if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
   memcpy(gain, &points_config_.gain[0], n_data * sizeof(float));
//   n_data = (int)points_config_.tgc_offset_gain.size();
//   if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
//   memcpy(gain, &points_config_.tgc_offset_gain[0], n_data * sizeof(float));
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetSlopeGain (float *gain, int mem_size)
{
int n_data;

   n_data = (int)slope_config_.tgc_offset_gain.size();
   if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
   memcpy(gain, &slope_config_.tgc_offset_gain[0], n_data * sizeof(float));
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrTime (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.time.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)points_config_.time.size();
         result = &points_config_.time[0];
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.time.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)slope_config_.time.size();
         result = &slope_config_.time[0];
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.time.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)attenuation_config_.time.size();
         result = &attenuation_config_.time[0];
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrPointsTime (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   if (points_config_.time.size() > 0)
   {
      if (n_points != NULL) *n_points = (int)points_config_.time.size();
      result = &points_config_.time[0];
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrSlopeTime (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   if (slope_config_.time.size() > 0)
   {
      if (n_points != NULL) *n_points = (int)slope_config_.time.size();
      result = &slope_config_.time[0];
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrTimeInterpolated (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.time_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)points_config_.time_interpolated.size();
         result = &points_config_.time_interpolated[0];
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.time_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)slope_config_.time_interpolated.size();
         result = &slope_config_.time_interpolated[0];
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.time_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)attenuation_config_.time_interpolated.size();
         result = &attenuation_config_.time_interpolated[0];
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrdBGainInterpolated (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   switch(config_type_)
   {
   case TGC_POINTS:
      if (points_config_.gain_db_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)points_config_.gain_db_interpolated.size();
         result = &points_config_.gain_db_interpolated[0];
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.gain_db_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)slope_config_.gain_db_interpolated.size();
         result = &slope_config_.gain_db_interpolated[0];
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_db_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)attenuation_config_.gain_db_interpolated.size();
         result = &attenuation_config_.gain_db_interpolated[0];
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float *CTGC::GetPtrLinearGainInterpolated (int *n_points)
{
float *result = NULL;

   if (n_points != NULL) *n_points = 0;
   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.gain_lin_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)points_config_.gain_lin_interpolated.size();
         result = &points_config_.gain_lin_interpolated[0];
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.gain_lin_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)slope_config_.gain_lin_interpolated.size();
         result = &slope_config_.gain_lin_interpolated[0];
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_lin_interpolated.size() > 0)
      {
         if (n_points != NULL) *n_points = (int)attenuation_config_.gain_lin_interpolated.size();
         result = &attenuation_config_.gain_lin_interpolated[0];
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetLinearGainInterpolated (vector<float> &tgc)
{
   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.gain_lin_interpolated.size() > 0)
      {
         tgc.assign (   points_config_.gain_lin_interpolated.begin(),
                        points_config_.gain_lin_interpolated.end());
      }
      break;
   case TGC_SLOPE:
      if (slope_config_.gain_lin_interpolated.size() > 0)
      {
         tgc.assign (   slope_config_.gain_lin_interpolated.begin(),
                        slope_config_.gain_lin_interpolated.end());
      }
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_lin_interpolated.size() > 0)
      {
         tgc.assign (   attenuation_config_.gain_lin_interpolated.begin(),
                        attenuation_config_.gain_lin_interpolated.end());
      }
      break;
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetTime (float *time, int mem_size)
{
int n_data;

   switch (config_type_)
   {
   case TGC_POINTS:
      n_data = (int)this->points_config_.time.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(time, &points_config_.time[0], n_data * sizeof(float));
      break;
   case TGC_SLOPE:
      n_data = (int)slope_config_.time.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(time, &slope_config_.time[0], n_data * sizeof(float));
      break;
   case TGC_ATTENUATION:
      n_data = (int)attenuation_config_.time_interpolated.size();
      if (n_data > mem_size) return ELOG(charETGC_Parameter,ETGC_Parameter);
      memcpy(time, &attenuation_config_.time_interpolated[0], n_data * sizeof(float));
      break;
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetTGC (float *tgc_time, float *tgc_gain, int mem_size)
{
int result;

   if ((result = GetGain(tgc_gain, mem_size)) < 0) return RLOG(result);
   if ((result = GetTime(tgc_time, mem_size)) < 0) return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetTGCSize (void)
{
int result;

   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.tgc_offset_gain.size() != points_config_.time.size()) 
      {
         Reset(offset_gain_);
         result = ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      }
      result = (int)points_config_.tgc_offset_gain.size();
      break;
   case TGC_SLOPE:
      if (slope_config_.tgc_offset_gain.size() != slope_config_.time.size()) 
      {
         Reset(offset_gain_);
         result = ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      }
      result = (int)slope_config_.tgc_offset_gain.size();
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_db_interpolated.size() != attenuation_config_.time_interpolated.size()) 
      {
         Reset(offset_gain_);
         result = ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      }
      result = (int)attenuation_config_.gain_db_interpolated.size();
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CTGC::GetStartTime (void)
{
float result;

   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.time.size() > 0) result = points_config_.time[0];
      else result = 0;
      break;
   case TGC_SLOPE:
      if (slope_config_.time.size() > 0) result = slope_config_.time[0];
      else result = 0;
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.time.size() > 0) result = attenuation_config_.time[0];
      else result = 0;
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CTGC::GetCurveTime (void)
{
float result;

   switch (config_type_)
   {
   case TGC_POINTS: result = points_config_.tgc_time; break;
   case TGC_SLOPE: result = slope_config_.tgc_time; break;
   case TGC_ATTENUATION: result = attenuation_config_.tgc_time; break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetIndexPoint(float time)
{
int i, result = -1;
bool fin;

   switch (config_type_)
   {
   case TGC_POINTS:
      for (fin=false, i=0; &fin && i<points_config_.time.size(); i++)
      {
         if (points_config_.time[i] == time)
         {
            fin = true;
            result = i;
         }
      }
      break;
   case TGC_SLOPE:
      for (fin=false, i=0; &fin && i<slope_config_.time.size(); i++)
      {
         if (slope_config_.time[i] == time)
         {
            fin = true;
            result = i;
         }
      }
      break;
   case TGC_ATTENUATION:
      for (fin=false, i=0; &fin && i<attenuation_config_.time.size(); i++)
      {
         if (attenuation_config_.time[i] == time)
         {
            fin = true;
            result = i;
         }
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float CTGC::GetEndGain (void)
{
float result = 0;

   switch (config_type_)
   {
   case TGC_POINTS:
      if (points_config_.gain_db_interpolated.size() > 0) result = points_config_.gain_db_interpolated.back();
      else result = 0;
      break;
   case TGC_SLOPE:
      if (slope_config_.gain_db_interpolated.size() > 0) result = slope_config_.gain_db_interpolated.back();
      else result = 0;
      break;
   case TGC_ATTENUATION:
      if (attenuation_config_.gain_db_interpolated.size() > 0) result = attenuation_config_.gain_db_interpolated.back();
      else result = 0;
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetStartPoint(float *time, float *gain)
{
   switch (config_type_)
   {
   case TGC_POINTS:
      if (time != NULL && points_config_.time.size() > 0) *time = points_config_.time[0];
      if (gain != NULL && points_config_.gain.size() > 0) *gain = points_config_.gain[0];
      break;
   case TGC_SLOPE:
      if (time != NULL && slope_config_.time.size() > 0) *time = slope_config_.time[0];
      if (gain != NULL && slope_config_.gain.size() > 0) *gain = slope_config_.gain[0];
      break;
   case TGC_ATTENUATION:
      if (time != NULL && attenuation_config_.time.size() > 0) *time = attenuation_config_.time[0];
      if (gain != NULL && attenuation_config_.gain.size() > 0) *gain = attenuation_config_.gain[0];
      break;
   }
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetPointsTGCStartPoint(float *time, float *gain)
{
   if (time != NULL && points_config_.time.size() > 0) *time = points_config_.time[0];
   if (gain != NULL && points_config_.gain.size() > 0) *gain = points_config_.gain[0];
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetSlopeTGCStartPoint(float *time, float *gain)
{
   if (time != NULL && slope_config_.time.size() > 0) *time = slope_config_.time[0];
   if (gain != NULL && slope_config_.gain.size() > 0) *gain = slope_config_.gain[0];
   return ETGC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetPointsTGCSize(void)
{
int result;

   result = (int)points_config_.time.size();
   if (result != points_config_.gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GetSlopeTGCSize(void)
{
int result;

   result = (int)slope_config_.time.size();
   if (result != slope_config_.gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::SetConfigType(int data)
{
   if (data < TGC_POINTS || data > TGC_ATTENUATION) return ELOG(charETGC_Parameter, ETGC_Parameter);
   config_type_ = data;
   return ETGC_NONE;
}









// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_InterpolatedPointsNumber(void)
{
   int n_data = 0;

   if (config_type_ == 0)
   {
      if ((n_data = (int)points_config_.gain_db_interpolated.size()) != (int)points_config_.gain_lin_interpolated.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      if (n_data != (int)points_config_.time_interpolated.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   }
   else
   {
      if ((n_data = (int)slope_config_.gain_db_interpolated.size()) != (int)slope_config_.gain_lin_interpolated.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      if (n_data != (int)slope_config_.time_interpolated.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_InterpolatedPoints(float* time, float* gain, int mem_size)
{
   int n_data = GET_InterpolatedPointsNumber();

   n_data = mem_size < n_data ? mem_size : n_data;
   if (config_type_ == 0)
   {
      memcpy(time, &points_config_.time_interpolated[0], n_data * sizeof(float));
      memcpy(gain, &points_config_.gain_db_interpolated[0], n_data * sizeof(float));
   }
   else
   {
      memcpy(time, &slope_config_.time_interpolated[0], n_data * sizeof(float));
      memcpy(gain, &slope_config_.gain_db_interpolated[0], n_data * sizeof(float));
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_PointsNumber(void)
{
   int n_data;

   if (config_type_ == 0)
   {
      if ((n_data = (int)points_config_.tgc_offset_gain.size()) != (int)points_config_.gain.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      if (n_data != (int)points_config_.time.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   }
   else
   {
      if ((n_data = (int)slope_config_.tgc_offset_gain.size()) != (int)slope_config_.gain.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
      if (n_data != (int)slope_config_.time.size())
         return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_PTOS_PointsNumber(void)
{
   int n_data;

   if ((n_data = (int)points_config_.tgc_offset_gain.size()) != (int)points_config_.gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   if (n_data != (int)points_config_.time.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_SLP_PointsNumber(void)
{
   int n_data;

   if ((n_data = (int)slope_config_.tgc_offset_gain.size()) != (int)slope_config_.gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   if (n_data != (int)slope_config_.time.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_Points(float* time, float* gain, int mem_size)
{
   int n_data = GET_PointsNumber();

   if ((n_data = mem_size < n_data ? mem_size : n_data) > 0)
   {
      if (config_type_ == 0)
      {
         if (time != NULL && points_config_.time.size() > 0)
            memcpy(time, &points_config_.time[0], n_data * sizeof(float));
         if (gain != NULL && points_config_.tgc_offset_gain.size() > 0)
            memcpy(gain, &points_config_.tgc_offset_gain[0], n_data * sizeof(float));
      }
      else
      {
         if (time != NULL && slope_config_.time.size() > 0)
            memcpy(time, &slope_config_.time[0], n_data * sizeof(float));
         if (gain != NULL && slope_config_.tgc_offset_gain.size() > 0)
            memcpy(gain, &slope_config_.tgc_offset_gain[0], n_data * sizeof(float));
      }
   }
   return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CTGC::GET_PtoCfgPointsTime(float* time, float* gain, int mem_size)
{
   int n_data;

   if ((n_data = (int)this->points_config_.time.size()) != (int)this->points_config_.gain.size())
      return ELOG(charETGC_DataInconsistency, ETGC_DataInconsistency);
   n_data = mem_size < n_data ? mem_size : n_data;
   memcpy(time, &points_config_.time[0], n_data * sizeof(float));
   memcpy(gain, &points_config_.gain[0], n_data * sizeof(float));
   return n_data;
}


