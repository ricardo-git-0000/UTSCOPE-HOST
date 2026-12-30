#ifndef hwdsc_protocolH
#define hwdsc_protocolH

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================

#include "tad.h"

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =====================================================================
#define PROTOCOL_HEADER		      0x1234 // Palabra de inicio de trama
#define PROTOCOL_FOOTER		      0x4321 // Palabra de fin de trama

#define PROTOCOL_CMD_WR		      0x1001 // Comando de escritura en registros
#define PROTOCOL_CMD_RD		      0x1002 // Comando de lectura de registros
#define PROTOCOL_CMD_HV_CFG	   0x1003 // Comando de cobfiguración de la alta tensión

// ______________________________________________________________________
// ------ D I R E C C I O N   R E G I S T R O S
// ======================================================================

// ______________________________________________________________________
// ------ T I P O S   D E   D A T O S
// ======================================================================

// ______________________________________________________________________
// ------ C O M A N D O S
typedef vector<uint16> TCommand;

/*typedef struct TCommand {
   uint32 cmd;
   uint32 num;
   uint32 dir;
   vector<uint32> data;
} TCommand;*/

extern vector<TCommand> command;

int HW_GetCommand (void);

int TCP_CommandWR (uint16 address, uint16 num_data, uint16 *data);

int TCP_CommandRD (uint16 address, uint32 num_data, uint32 *data);

#endif


