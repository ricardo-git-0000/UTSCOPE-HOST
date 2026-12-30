#ifndef c_logH
#define c_logH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_scan.h"
#include "t_vch_data.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define ST_MIN_DynamicRange   -96

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

// _____________________________________________________________________________
// ------ CLOG class
// _____________________________________________________________________________
// =============================================================================
class CLOG
{
private:

	T_VCH_ConfigData *vch_;
	vector<short int> conversion_table_;
	int linear_range_;
	float dynamic_range_;

protected:

public:

	bool enabled_;
	
	CLOG::CLOG(T_VCH_ConfigData *vch);

   CLOG::~CLOG();
   
   void SetVCHConfig(T_VCH_ConfigData* vch);

   int UpdateConfig (void);

   bool Enabled(void) {return enabled_;}

   void Enabled(bool data);

   int SetDynamicRange(float data);

   float GetDynamicRange(void) {return dynamic_range_;}

   int Get(short int* data_in, short int* data_out, unsigned long n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);

   int Get(short int* data_in, short int* data_out, unsigned long n_samples);
   
   short int GetPeak(short int data_in, short int position);

   int WriteData (unsigned short *data_in, short int *data_out, unsigned long n_data);

};

#endif
