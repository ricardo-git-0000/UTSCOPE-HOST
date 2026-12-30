#ifndef hwdsc_setH
#define hwdsc_setH

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// ======================================================================

// ______________________________________________________________________
// ------ P R O T O T I P O S   D E   F U N C I O N E S -----------------
// ======================================================================

int DSC_SetTGC (  vector<unsigned char> &gain_register,
                  uint32 atce,
                  uint32 atc_step_time,
                  uint32 atc_static_steps,
                  uint32 static_analog_gain,
                  uint32 static_digital_gain,
                  int ch);

#endif
