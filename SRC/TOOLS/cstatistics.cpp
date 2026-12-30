// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cstatistics.h"
#include "tad.h"

using namespace std;

// _____________________________________________________________________________
// ------ CStatistics class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CStatistics::CStatistics (AnsiString unit_data, int unit)
{
   avr_elapsed_time_off_.resize(AVR_NUMBER);
   avr_elapsed_time_on_.resize(AVR_NUMBER);
   enabled_ = true;
   unit_data_ = unit_data;
   if (unit >= NANOSECONDS && unit <= MILISECONDS) unit_ = unit;
   else unit_ = MILISECONDS;
   switch(unit_)
   {
   case NANOSECONDS:
      unit_time_ = "ns";
      unit_times_rate_ = "GHz";
      unit_data_rate_ = "B/ns";
      break;
   case MICROSECONDS:
      unit_time_ = "us";
      unit_times_rate_ = "MHz";
      unit_data_rate_ = "B/us";
      break;
   case MILISECONDS:
      unit_time_ = "ms";
      unit_times_rate_ = "KHz";
      unit_data_rate_ = "B/ms";
      break;
   }
   Reset();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CStatistics::Reset (void)
{
   if (!enabled_) return;
   n_times_add_data_ = 0;
   n_data_ = 0;
   max_add_data_ = 0;
   data_rate_ = 0.;
   times_rate_ = 0.;
   n_avr_elapsed_time_off_ = 1;
   n_avr_elapsed_time_on_ = 1;
   sum_avr_elapsed_time_off_ = 0;
   sum_avr_elapsed_time_on_ = 0;
   ind_avr_elapsed_time_off_ = 0;
   ind_avr_elapsed_time_on_ = 0;
   elapsed_time_on_ = 0;
   elapsed_time_off_ = 0;
   elapsed_time_off_max_ = -1 * numeric_limits<float>::max();
   elapsed_time_off_min_ = numeric_limits<float>::max();
   elapsed_time_on_max_ = -1 * numeric_limits<float>::max();
   elapsed_time_on_min_ = numeric_limits<float>::max();
   Start();
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CStatistics::Start (void)
{
double elapsed_time_off=0, old_elapsed_time_off=0;

   if (!enabled_) return;
   switch(unit_)
   {
   case NANOSECONDS: elapsed_time_off = ElapsedTime_ns(); break;
   case MICROSECONDS: elapsed_time_off = ElapsedTime_us(); break;
   case MILISECONDS: elapsed_time_off = ElapsedTime_ms(); break;
   default: return; break;
   }
   n_data_ = 0;
   CTimer::Start();
   if (AVR_NUMBER > 1)
   {
      if (ind_avr_elapsed_time_off_ < 0) ind_avr_elapsed_time_off_ = 0;
      if (ind_avr_elapsed_time_off_ >= AVR_NUMBER) ind_avr_elapsed_time_off_ = AVR_NUMBER-1;
      old_elapsed_time_off = avr_elapsed_time_off_[ind_avr_elapsed_time_off_];
      avr_elapsed_time_off_[ind_avr_elapsed_time_off_] = elapsed_time_off;
      if (n_avr_elapsed_time_off_ < AVR_NUMBER)
      {
         sum_avr_elapsed_time_off_ += elapsed_time_off;
         ind_avr_elapsed_time_off_++;
         n_avr_elapsed_time_off_++;
         elapsed_time_off_ = sum_avr_elapsed_time_off_ / n_avr_elapsed_time_off_;
      }
      else
      {
         sum_avr_elapsed_time_off_ -= old_elapsed_time_off;
         if (sum_avr_elapsed_time_off_ < 0) sum_avr_elapsed_time_off_ = 0;
         sum_avr_elapsed_time_off_ += elapsed_time_off;
         ind_avr_elapsed_time_off_++;
         if (ind_avr_elapsed_time_off_ >= AVR_NUMBER) ind_avr_elapsed_time_off_ = 0;
         elapsed_time_off_ = sum_avr_elapsed_time_off_ / n_avr_elapsed_time_off_;
      }
   }
   else elapsed_time_off_ = elapsed_time_off;

   if (elapsed_time_off_max_ < elapsed_time_off_) elapsed_time_off_max_ = elapsed_time_off_;
   if (elapsed_time_off_min_ > elapsed_time_off_) elapsed_time_off_min_ = elapsed_time_off_;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CStatistics::End (unsigned long n_data)
{
double elapsed_time_on=0, old_elapsed_time_on=0;

   if (!enabled_) return;
   n_times_add_data_++;
   switch(unit_)
   {
   case NANOSECONDS: elapsed_time_on = ElapsedTime_ns(); break;
   case MICROSECONDS: elapsed_time_on = ElapsedTime_us(); break;
   case MILISECONDS: elapsed_time_on = ElapsedTime_ms(); break;
   default: return; break;
   }
   CTimer::Start();
   if (AVR_NUMBER > 1)
   {
      if (ind_avr_elapsed_time_on_ < 0) ind_avr_elapsed_time_on_ = 0;
      if (ind_avr_elapsed_time_on_ >= AVR_NUMBER) ind_avr_elapsed_time_on_ = AVR_NUMBER-1;
      old_elapsed_time_on = avr_elapsed_time_on_[ind_avr_elapsed_time_on_];
      avr_elapsed_time_on_[ind_avr_elapsed_time_on_] = elapsed_time_on;
      if (n_avr_elapsed_time_on_ < AVR_NUMBER)
      {
         sum_avr_elapsed_time_on_ += elapsed_time_on;
         ind_avr_elapsed_time_on_++;
         n_avr_elapsed_time_on_++;
         elapsed_time_on_ = sum_avr_elapsed_time_on_ / n_avr_elapsed_time_on_;
      }
      else
      {
         sum_avr_elapsed_time_on_ -= old_elapsed_time_on;
         if (sum_avr_elapsed_time_on_ < 0) sum_avr_elapsed_time_on_ = 0;
         sum_avr_elapsed_time_on_ += elapsed_time_on;
         ind_avr_elapsed_time_on_++;
         if (ind_avr_elapsed_time_on_ >= AVR_NUMBER) ind_avr_elapsed_time_on_ = 0;
         elapsed_time_on_ = sum_avr_elapsed_time_on_ / n_avr_elapsed_time_on_;
      }
   }
   else elapsed_time_on_ = elapsed_time_on;

   if (elapsed_time_on_max_ < elapsed_time_on_) elapsed_time_on_max_ = elapsed_time_on_;
   if (elapsed_time_on_min_ > elapsed_time_on_) elapsed_time_on_min_ = elapsed_time_on_;

   if (n_data > 0)
   {
      n_data_ = n_data;
      if (elapsed_time_on_ > (float)0.0001)
         data_rate_ = n_data_ / elapsed_time_on_;
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
void CStatistics::AddData (unsigned long n_data)
{
double elapsed_time_on, old_elapsed_time_on;

   if (!enabled_) return;
   //if (n_data_ == 0) Reset();
   n_times_add_data_++;
   switch(unit_)
   {
   case NANOSECONDS: elapsed_time_on = ElapsedTime_ns(); break;
   case MICROSECONDS: elapsed_time_on = ElapsedTime_us(); break;
   case MILISECONDS: elapsed_time_on = ElapsedTime_ms(); break;
   }
   if (AVR_NUMBER > 1)
   {
      if (ind_avr_elapsed_time_on_ < 0) ind_avr_elapsed_time_on_ = 0;
      if (ind_avr_elapsed_time_on_ >= AVR_NUMBER) ind_avr_elapsed_time_on_ = AVR_NUMBER-1;
      old_elapsed_time_on = avr_elapsed_time_on_[ind_avr_elapsed_time_on_];
      avr_elapsed_time_on_[ind_avr_elapsed_time_on_] = elapsed_time_on;
      if (n_avr_elapsed_time_on_ < AVR_NUMBER)
      {
         sum_avr_elapsed_time_on_ += elapsed_time_on;
         ind_avr_elapsed_time_on_++;
         n_avr_elapsed_time_on_++;
         elapsed_time_on_ = sum_avr_elapsed_time_on_ / n_avr_elapsed_time_on_;
      }
      else
      {
         sum_avr_elapsed_time_on_ -= old_elapsed_time_on;
         if (sum_avr_elapsed_time_on_ < 0) sum_avr_elapsed_time_on_ = 0;
         sum_avr_elapsed_time_on_ += elapsed_time_on;
         ind_avr_elapsed_time_on_++;
         if (ind_avr_elapsed_time_on_ >= AVR_NUMBER) ind_avr_elapsed_time_on_ = 0;
         elapsed_time_on_ = sum_avr_elapsed_time_on_ / n_avr_elapsed_time_on_;
      }
   }
   else elapsed_time_on_ = elapsed_time_on;

   if (elapsed_time_on_max_ < elapsed_time_on_) elapsed_time_on_max_ = elapsed_time_on_;
   if (elapsed_time_on_min_ > elapsed_time_on_) elapsed_time_on_min_ = elapsed_time_on_;

   n_data_ += n_data;
   if (max_add_data_ < n_data)
      max_add_data_ = n_data;

   if (n_data_ > 0 && elapsed_time_on_ > (float)0.0001)
      data_rate_ = n_data_ / elapsed_time_on_;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetDataRateString (void)
{
AnsiString unit="";
double data_rate;
char str[255];

   if (!enabled_) return "";
   unit = "";// "B/s";
   data_rate = data_rate_;
   switch(unit_)
   {
   case NANOSECONDS: data_rate *= 1000000000.; break;
   case MICROSECONDS: data_rate *= 1000000.; break;
   case MILISECONDS: data_rate *= 1000.; break;
   }
   if (data_rate > 1000)
   {
      data_rate /= 1000.;
      unit = "K";//B/s";
   }
   if (data_rate > 1000)
   {
      data_rate /= 1000.;
      unit = "M";// B / s";
   }
   //result = to_string(data_rate) + " " + unit;
   sprintf(str,"%.2f %s",data_rate, (unit+unit_data_).c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetTimesRateString (void)
{
AnsiString unit="";
double times_rate;
char str[255];

   if (!enabled_) return "";
   if (n_times_add_data_ > 0 && elapsed_time_on_ > (float)0.0001)
      times_rate_ = (double)n_times_add_data_ / elapsed_time_on_;
   times_rate = times_rate_;
   switch(unit_)
   {
   case NANOSECONDS:
      unit = "GHz";
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "MHz";
      }
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "KHz";
      }
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "Hz";
      }
      break;
   case MICROSECONDS:
      unit = "MHz";
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "KHz";
      }
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "Hz";
      }
      break;
   case MILISECONDS:
      unit = "KHz";
      if (times_rate < 1)
      {
         times_rate *= 1000.;
         unit = "Hz";
      }
      break;
   }
   //result = to_string(times_rate) + " " + unit;
   sprintf(str,"%.2f %s",times_rate, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOffString (void)
{
AnsiString result="", unit="";
double elapsed_time_off;
char str[255];

   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_off = elapsed_time_off_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "us";
      }
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_off > 1000)
      {
         elapsed_time_off /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_off) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_off, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOnString (void)
{
AnsiString unit="";
double elapsed_time_on;
char str[255];

   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_on = elapsed_time_on_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "us";
      }
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_on > 1000)
      {
         elapsed_time_on /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_on) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_on, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOnMaxString (void)
{
AnsiString unit="";
double elapsed_time_on_max;
char str[255];

   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_on_max = elapsed_time_on_max_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "us";
      }
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_on_max > 1000)
      {
         elapsed_time_on_max /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_on_max) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_on_max, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOnMinString (void)
{
AnsiString unit="";
double elapsed_time_on_min;
char str[255];

   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_on_min = elapsed_time_on_min_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "us";
      }
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_on_min > 1000)
      {
         elapsed_time_on_min /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_on_min) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_on_min, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOffMaxString (void)
{
AnsiString unit="";
double elapsed_time_off_max;
char str[255];


   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_off_max = elapsed_time_off_max_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "us";
      }
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_off_max > 1000)
      {
         elapsed_time_off_max /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_off_max) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_off_max, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetElapsedTimeOffMinString (void)
{
AnsiString unit="";
double elapsed_time_off_min;
char str[255];

   if (!enabled_) return "";
   unit = unit_time_;
   elapsed_time_off_min = elapsed_time_off_min_;
   switch(unit_)
   {
   case NANOSECONDS:
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "us";
      }
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "s";
      }
      break;
   case MICROSECONDS:
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "ms";
      }
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "s";
      }
      break;
   case MILISECONDS:
      if (elapsed_time_off_min > 1000)
      {
         elapsed_time_off_min /= 1000.;
         unit = "s";
      }
      break;
   }
   //result = to_string(elapsed_time_off_min) + " " + unit;
   sprintf(str,"%.2f %s",elapsed_time_off_min, unit.c_str());
   return AnsiString(str);
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetMaxAddDataString (void)
{
#if defined(_MSC_VER)
char result[255];

   if (!enabled_) return "";
   if (max_add_data_ > 10000000)
	   printf(result, "%.2f MB",max_add_data_ / 1000000.);
   else if (max_add_data_ > 10000)
	   sprintf(result, "%.2f KB",max_add_data_ / 1000.);
   else
	   sprintf(result, "%u Bytes",max_add_data_);
   return AnsiString(result);
#else
AnsiString result;

   if (!enabled_) return "";
   if (max_add_data_ > 10000000)
	   result.sprintf("%.2f MB",max_add_data_ / 1000000.);
   else if (max_add_data_ > 10000)
	   result.sprintf("%.2f KB",max_add_data_ / 1000.);
   else
	   result.sprintf("%u Bytes",max_add_data_);
   return result;
#endif
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
AnsiString CStatistics::GetNumberDataString (void)
{
#if defined(_MSC_VER)
char result[255];

   if (!enabled_) return "";
   if (n_data_ > 10000000)
	   sprintf(result, "%.2f MB",n_data_ / 1000000.);
   else if (n_data_ > 10000)
	   sprintf(result, "%.2f KB",n_data_ / 1000.);
   else
	   sprintf(result, "%u Bytes",n_data_);
   return AnsiString(result);
#else
AnsiString result;

   if (!enabled_) return "";
   if (n_data_ > 10000000)
	   result.sprintf("%.2f MB",n_data_ / 1000000.);
   else if (n_data_ > 10000)
	   result.sprintf("%.2f KB",n_data_ / 1000.);
   else
	   result.sprintf("%u Bytes",n_data_);
   return result;
#endif
}


