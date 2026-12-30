// -----------------------------------------------------------------------------
/**
 @file tcp_error_code.cpp

 @brief Este archivo contiene la implementación de las funciones de conversión de datos de la curva TGC.

 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <stdio.h>
#include <string.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "eth_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ETH_GetErrorCode (int error_code, char *str)
{
int result = 1;

   switch(error_code)
   {
   case EETH_CONNECT:
      sprintf(str, "Error Code ETH(%d) '%s'",error_code, charEETH_CONNECT);
      break;
   case EETH_CONNECT_TIMEOUT:
      sprintf(str, "Error Code ETH(%d) '%s'",error_code, charEETH_CONNECT_TIMEOUT);
      break;
   case EETH_IP_ADDRESS:
      sprintf(str, "Error Code ETH(%d) '%s'",error_code, charEETH_IP_ADDRESS);
      break;
   case EETH_SOCKET:
      sprintf(str, "Error Code ETH(%d) '%s'",error_code, charEETH_SOCKET);
      break;
   case EETH_PALLET_R_FLUSH:
      sprintf(str, "Error Code ETH(%d) '%s'", error_code, charEETH_PALLET_R_FLUSH);
      break;
   case EETH_PALLET_R_PALLET_TIMEOUT:
      sprintf(str, "Error Code ETH(%d) '%s'", error_code, charEETH_PALLET_R_PALLET_TIMEOUT);
      break;
   case EETH_PALLET_R_NO_MEM_IN_BUFFER:
      sprintf(str, "Error Code ETH(%d) '%s'", error_code, charEETH_PALLET_R_NO_MEM_IN_BUFFER);
      break;
   default: result = 0; break;
   }
   return result;
}

