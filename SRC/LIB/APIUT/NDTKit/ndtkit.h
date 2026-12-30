#ifndef ndtkitH
#define ndtkitH

// _____________________________________________________________________________
// ------ C O N S T A N T S   D E F I N I T I O N
// =============================================================================

#ifdef _WIN32
#ifdef _DLLCode
#define _TYPE __declspec (dllexport)
#else
#define _TYPE __declspec (dllimport)
#endif
#endif

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E S
// =============================================================================

#ifdef __cplusplus
extern "C"
{
#endif

// _____________________________________________________________________________
// ------ System Functions
// =============================================================================

   int _TYPE NDTKit_NKA_Save(char* file, short* scan, unsigned long n_data);

   int _TYPE NDTKit_NKC_Save(char* file, char* cscan_name, char* gate_name, short* cscan, unsigned long n_data);

   void _TYPE NDTKit_Reset(void);

   int _TYPE NDTKit_SetUSVelocity(float data);

   int _TYPE NDTKit_SetAcqMode(int data);

   int _TYPE NDTKit_SetAcqRange(float acq_time, int n_samples);

   int _TYPE NDTKit_SetScan(int n_lines_trg, int n_lines_aux, float resolution_trg, float resolution_aux);

   int _TYPE NDTKit_SetGate(int gate_number, float gate_level, float gate_start_us, float gate_length_us, int gate_type, int synchronisation_gate);

#ifdef __cplusplus
}
#endif

#endif

