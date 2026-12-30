#ifndef hwdsc_loadH
#define hwdsc_loadH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

int DSC_LoadGateStartSamples(int gate, int data, int ch);

int DSC_LoadGateWidthSamples(int gate, int data, int ch);

int DSC_LoadAcqTime (float data, int ch);

int DSC_LoadGain (float data, int ch);

int DSC_LoadTGC ( vector<unsigned char> &gain_register,
                  uint32 atce,
                  uint32 atc_step_time,
//                  uint32 atc_addr_start,
//                  uint32 atc_addr_end,
                  uint32 atc_static_steps,
                  uint32 static_analog_gain,
                  uint32 static_digital_gain,
                  int ch);

#endif
