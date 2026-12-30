//---------------------------------------------------------------------------

#ifndef protocol_serverH
#define protocol_serverH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#define SERVER_TRM_HEADER_v0 	      0xCEB0
#define SERVER_TRM_FOOTER            0xC0C0

#define STServer_NONE        0
#define STServer_ACQ         1
#define STServer_CLEAR       2

typedef struct TCommandServer
{
   unsigned char cmd;
   unsigned short size;
   short int *data;
} TCommandServer;

#endif
