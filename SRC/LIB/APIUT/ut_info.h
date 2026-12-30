#ifndef ut_infoH
#define ut_infoH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"

#define _UT_VERSION_MAJOR		"2"
#define _UT_VERSION_MINOR		"0"
#define _UT_VERSION_RELEASE	    "2"
#define _UT_VERSION_BUILD		"0"
#define _UT_VERSION_DATE		"(15/09/2026)"

#define _UT_VERSION_SIZE		30

int UT_InfoUTChannelEmitter (int ch);
int UT_InfoUTChannelReceiver (int ch);
int UT_InfoEncoders (vector<int> &encoder_id, vector<AnsiString> &encoder_identification);
unsigned long UT_BufferPrint(void);
unsigned long UT_BufferPrint(FILE *f);

#endif
