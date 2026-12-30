//---------------------------------------------------------------------------

#ifndef protocol_clientH
#define protocol_clientH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#define CLT_TRM_HEADER_v0 	      0xCEB0
#define CLT_TRM_FOOTER            0xC0C0

#define CLT_STServer_NONE        0
#define CLT_STServer_ACQ         1
#define CLT_STServer_CLEAR       2

typedef struct TCommandClient
{
   unsigned char cmd;
   unsigned short size;
   short int *data;
} TCommandClient;

#endif
