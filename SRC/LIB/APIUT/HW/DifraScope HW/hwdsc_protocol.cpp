// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// ======================================================================
#include "hwdsc_protocol.h"
#include "hwdsc_reg.h"
#include "hwdsc_error_code.h"

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <stdlib.h>
// ______________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// ======================================================================

vector<TCommand> gb_command;

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// ======================================================================

/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
int TCP_Send (vector<uint16> &command)
{
uint16 n_data = (uint16)command.size();
vector<uint16> eth_buffer;

   eth_buffer.clear();

   eth_buffer.push_back((uint16)PROTOCOL_HEADER);
   eth_buffer.push_back(n_data*sizeof(uint16));
   eth_buffer.insert(eth_buffer.end(),command.begin(),command.end());
   eth_buffer.push_back((uint16)PROTOCOL_FOOTER);
   return 0;
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_Send (void)
{
int32 i;
uint16 n_command = (uint16)gb_command.size();

   for (i=0; i<n_command; i++)
      TCP_Send(gb_command[i]);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
int TCP_CommandWR (uint16 address, uint16 num_data, uint16 *data)
{
vector<uint16> aux;
int num_data_16 = num_data / 2;

   aux.push_back((uint16)PROTOCOL_CMD_WR);
   aux.push_back((uint16)address);
   aux.push_back((uint16)num_data);
   aux.insert(aux.end(),&data[0],&data[num_data_16]);

   return TCP_Send(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
int TCP_CommandRD (uint16 address, uint32 num_data, uint32 *data)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)address);
   aux.push_back((uint16)num_data);

   return TCP_Send(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_REGCommand_RD (vector<TCommand> &command, int add, int size)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)add);
   aux.push_back((uint16)size);

   command.push_back(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_REGCommand_AllGlobal_RD (vector<TCommand> &command)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)DSC_GlobalRegisters_Offset);
   aux.push_back((uint16)DSC_GlobalRegisters_Size);

   command.push_back(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_REGCommand_AllChannel_RD (vector<TCommand> &command)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)DSC_ChannelRegisters_Offset);
   aux.push_back((uint16)DSC_ChannelRegisters_Size);

   command.push_back(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_REGCommand_FIR_RD (vector<TCommand> &command)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)DSC_FIRCoefficients_Offset);
   aux.push_back((uint16)DSC_FIRCoefficients_Size);

   command.push_back(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
void HW_REGCommand_CAT_RD (vector<TCommand> &command)
{
vector<uint16> aux;

   aux.push_back((uint16)PROTOCOL_CMD_RD);
   aux.push_back((uint16)DSC_TGCPoints_Offset);
   aux.push_back((uint16)DSC_TGCPoints_Size);

   command.push_back(aux);
}
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
/*int HW_GetWRCommand (void)
{
	gb_command.clear();

   // Registros hardware
   HW_REGCommand_WR(gb_command);

   return EHW_NONE;
} */
/* -----------------------------------------------------------------------------
   -------------------------------------------------------------------------- */
/*int HW_GetRDCommand (int add)
{
	gb_command.clear();

   // Registros hardware
   HW_REGCommand(gb_command, PROTOCOL_CMD_RD, add);

   return EHW_NONE;
} */

