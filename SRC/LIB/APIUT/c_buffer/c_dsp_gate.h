#ifndef c_dsp_gateH
#define c_dsp_gateH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_scan.h"
#include "cfat.h"
#include "t_vch_data.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define SWGATE_MINIMMUM          0 // Mínimo
#define SWGATE_MAXIMMUM          1 // Máximo
#define SWGATE_RISE              2 // Flanco ascendente
#define SWGATE_FALL              3 // Flanco descendente
#define SWGATE_FIRST_MAX         4 // Primer Maximo mayor o igual al umbral
#define SWGATE_LAST_MAX          5 // Último Maximo mayor o igual al umbral
#define SWGATE_PEAK_MAX          6 // Pico Máximo
#define SWGATE_MULTIPLE_PEAK     7 // Multiples picos

// _____________________________________________________________________________
// ------ D A T A   T Y P E S
// =============================================================================

typedef struct T_PtrBufferScanSWGate
{
   CBufferScan* peak_ad_value;
   CBufferScan* position_sample;
   CBufferScan* start_sample;
   CBufferScan* end_sample;
   CBufferScan* alarm;
   CBufferScan* multiple_peak_ad_value;
   CBufferScan* multiple_position_sample;
} T_PtrBufferScanSWGate;

typedef enum T_SWGateStatus
{
   SWGate_None = 0,
   SWGate_Starting = 1,
   SWGate_WaitFirstUp = 2,
   SWGate_WaitFirstDown = 3,
   SWGate_WaitFilterUp = 4,
   SWGate_WaitFilterDown = 5,
   SWGate_FindSlope = 6,
   SWGate_Finish = 7,
   SWGate_CheckPeak = 8,
   SWGate_FindStart = 9,
   SWGate_FindEnd = 10,
   SWGate_FindStartUp = 11,
   SWGate_FindStartDown = 12,
   SWGate_FindEndDown = 13,
} T_SWGateStatus;

// _____________________________________________________________________________
// ------ CDSP_Gate class
// _____________________________________________________________________________
// =============================================================================
class CDSP_Gate
{
private:

	vector<T_RangeIndex> rangeList_;
	vector<vector<T_RangeGate>> rangeImage_; 
	bool rangeListEnabled_;

	unsigned long start_;
   unsigned long end_;
   unsigned long width_;
   int threshold_;
   int type_;
   int acq_mode_;
   float sw_gain_;
   unsigned long n_samples_;
   unsigned long n_lines_trg_;
   unsigned long n_lines_aux_;
   bool lshift_;
   bool enabled_;
   int n_ch_;
   int gate_;
   bool update_scan_data_;
   int linked_gate_;
   int offset_line_;
   int max_signal_;
   int min_signal_;
   T_VCH_ConfigData* vch_;

   vector<unsigned short> window_;
   int n_window_;
   
   int n_multiple_peaks_;
   vector<short int> multiple_peak_;
   vector<short int> multiple_position_;

protected:

public:

   T_PtrBufferScanSWGate buffer_sw_gate_;

   CDSP_Gate::CDSP_Gate(T_VCH_ConfigData* vch, int gate);

   CDSP_Gate::~CDSP_Gate();

   //int AddRangeIndex(T_RangeIndex rangeIndex);

   void ClearRangeList(void);

   int CreateRangeImage(void);

   void SetUpdateFlag(void) { update_scan_data_ = true; }

   void ResetUpdateFlag(void) { update_scan_data_ = false; }

   int OffsetLine(void) { return offset_line_; }

   void OffsetLine(int data) { offset_line_ = data; }

   unsigned long Print(FILE* f);

   unsigned long GetMemory(void);

   int UpdateConfig(void);
   
   int UpdateConfig(unsigned long n_lines_trg, unsigned long n_lines_aux);

   int MemoryFree(void);

   bool Enabled(void) { return enabled_; }

   int Release(void);

   int Get(short int* ascan, unsigned long n_samples, unsigned long index_trg, unsigned long index_aux, short int linked_start);

   int Get(short int* ascan, unsigned long n_samples, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, short int linked_start);
	   
	int Get(short int* ascan, unsigned long n_samples, unsigned short start, unsigned short end, short int* peak, short int* position, unsigned short* start_sample, unsigned short* end_sample, unsigned short* alarm, short int linked_start);

   int Get(short int* data, unsigned long n_data, unsigned long n_samples, unsigned long n_lines_trg, unsigned long n_lines_aux, short int linked_start, unsigned int* progress_auxiliar, unsigned int* progress_trigger, char* progress_status, int* signal_end);

	int GetMaximum(short int* ascan, unsigned short start, unsigned short end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm);
	int Get_MaximumLastPeak(short int* ascan, unsigned short *start, unsigned short *end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm);
	int Get_MaximumDynamicLastPeak(short int* ascan, unsigned short* start, unsigned short* end, unsigned long n_samples, short int* peak, short int* position, unsigned short* alarm);
	int Get_MaximumFirstPeak(short int* ascan, unsigned long n_samples, short int* peak, short int* position, unsigned short* start_sample, unsigned short* alarm, short int linked_start, short int start_offset = 0);
	int Get_MultipleMaximumPeak(short int* ascan, unsigned long n_samples, vector<short int>& peak, vector<short int>& position, unsigned short* start_sample, unsigned short* alarm, short int linked_start);

   int GetBufferSWGate_PeakADValue(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar = 0);
   int GetBufferSWGate_PositionSample(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar = 0);
   int GetBufferSWGate_Alarm(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar = 0);
   int GetBufferSWGate_StartSample(short int* data, unsigned long size_data, unsigned long* n_data, int index_auxiliar = 0);

   int GetBufferSWGate_Alarm(unsigned long index_trg, unsigned long index_aux, bool safe_access);
   int GetBufferSWGate(short int* ptr_peak_ad_value, short int* ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_end_sample, unsigned short* ptr_alarm, unsigned long index_trg,unsigned long index_aux, bool safe_access);
   int GetBufferSWGate_MultiplePeaks(short int* ptr_peak_ad_value, short int* ptr_position, unsigned short* ptr_start_sample, unsigned short* ptr_alarm, int n_peaks, unsigned long index_trg, unsigned long index_aux, bool safe_access);

   int GetBufferSWGate(TPtrBufferGate* ptr_sw_gate, bool safe_access);

   unsigned short GetSWGateAlarm(long index_trg, long index_aux);

   short int GetSWGatePositionSample(long index_trg, long index_aux);

   short int GetSWGatePeakADValue(long index_trg, long index_aux);

   void SetTriggerIndexLast(unsigned long data);

   void SetAuxiliarIndexLast(unsigned long data);

   void SetDataNumberLast(unsigned long n_data);

   void Clear(void);

   void SetSWGain(float data) { sw_gain_ = data; }

   float GetSWGain(void) { return sw_gain_; }

   void SetLeftShift(bool data);
   bool GetLeftShift(void) { return lshift_; }

   CPtr* GetPtrBuffer_PeakADValue(bool safe_access);
   CPtr* GetPtrBuffer_PositionSample(bool safe_access);
   CPtr* GetPtrBuffer_Alarm(bool safe_access);
   CPtr* GetPtrBuffer_StartSample(bool safe_access);

   void SetLinkedGate(int data) { linked_gate_ = data; }
   int GetLinkedGate(void) { return linked_gate_; } 
   int SetMultiplePeaksNumber(int data);

};

#endif
