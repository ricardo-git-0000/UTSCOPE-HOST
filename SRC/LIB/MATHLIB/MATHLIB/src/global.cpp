// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <math.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "global.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ C O N S T A N T E S
// =============================================================================

#define DSC_SIZE_BITS_DATA_ACQ 16

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

int gb_max_signed_signal = Round32((float)pow(2, (float)(DSC_SIZE_BITS_DATA_ACQ - 1))) - 1;
int gb_min_signed_signal = Round32((float)pow(2, (float)(DSC_SIZE_BITS_DATA_ACQ - 1))) * (-1);
int gb_max_unsigned_signal = Round32((float)pow(2, (float)DSC_SIZE_BITS_DATA_ACQ)) - 1;
int gb_min_unsigned_signal = 0;