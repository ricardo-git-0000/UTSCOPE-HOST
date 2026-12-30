#ifndef cstatisticsH
#define cstatisticsH

#if defined(_MSC_VER)
//   #define WIN32_LEAN_AND_MEAN
   #define NOMINMAX
#endif

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ctimer.h"
#include "tad.h"

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if !defined(_MSC_VER)
   #include <vcl.h>
   #include <vector.h>
#else
   #include <vector>
#endif
#include <winsock2.h>   //prueba
#include <windows.h>

using namespace std;

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define AVR_NUMBER   1

// _____________________________________________________________________________
// ------ CStatistics class
// _____________________________________________________________________________
// =============================================================================
class CStatistics : public CTimer
{
private:
   bool enabled_;
   unsigned long n_times_add_data_;
   unsigned long n_data_;
   unsigned long max_add_data_;
   double data_rate_;
   double times_rate_;

   int n_avr_elapsed_time_off_;
   int n_avr_elapsed_time_on_;
   int ind_avr_elapsed_time_off_;
   int ind_avr_elapsed_time_on_;
   double sum_avr_elapsed_time_off_;
   double sum_avr_elapsed_time_on_;
   vector<double> avr_elapsed_time_off_;
   vector<double> avr_elapsed_time_on_;
   double elapsed_time_off_;
   double elapsed_time_off_max_;
   double elapsed_time_off_min_;
   double elapsed_time_on_;
   double elapsed_time_on_max_;
   double elapsed_time_on_min_;
   int unit_;
   AnsiString unit_times_rate_;
   AnsiString unit_data_rate_;
   AnsiString unit_time_;

public:
   CStatistics (int unit);
   ~CStatistics() {};
   void Enabled (bool data) {enabled_ = data;}
   void Reset (void);
   void Start (void);
   void End (unsigned long = 0);
   void AddData (unsigned long n_data = 0);
   unsigned long MaxAddData (void) {return max_add_data_;}
   unsigned long GetNumberData (void) {return n_data_;}
   float GetDataRate (void) {return (float)data_rate_;}
   float GetTimesRate (void) {return (float)times_rate_;}
   double GetElapsedTimeOff (void) {return elapsed_time_off_;}
   double GetElapsedTimeOn (void) {return elapsed_time_on_;}
   int GetUnit (void) {return unit_;}
   AnsiString GetDataRateString (void);
   AnsiString GetTimesRateString (void);
   AnsiString GetElapsedTimeOffString (void);
   AnsiString GetElapsedTimeOnString (void);
   AnsiString GetElapsedTimeOffMinString (void);
   AnsiString GetElapsedTimeOnMinString (void);
   AnsiString GetElapsedTimeOffMaxString (void);
   AnsiString GetElapsedTimeOnMaxString (void);
   AnsiString GetMaxAddDataString (void);
   AnsiString GetNumberDataString (void);
};

#endif
