// -----------------------------------------------------------------------------
/**
 @file st_error_code.cpp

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

#include "ur_error_code.h"
#include "common_error_code.h"
#include "urlib.h"
#include "log.h"
#include "eth_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UR_GetError (int error_code, char *str)
{
int result = 1;

   if (ETH_GetErrorCode(error_code, str) == 1) return 1;
   switch(error_code)
   {
   case EUR_Parameter:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUR_Parameter);
      break;
   case EUR_NoConnected:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUR_NoConnected);
      break;
   case EUR_NoMemory:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUR_NoMemory);
      break;
   case EUR_Timeout:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUR_Timeout);
      break;
   case EUROBOT_LOAD_NOT_FILE:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_LOAD_NOT_FILE);
      break;
   case EUROBOT_LOAD_FAIL:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_LOAD_FAIL);
      break;
   case EUROBOT_UNKNOWN:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_UNKNOWN);
      break;
   case EUROBOT_STATUS_POWER_OFF:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_STATUS_POWER_OFF);
      break;
   case EUROBOT_STATUS_SAFETY_PROTECTIVE_STOP:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_STATUS_SAFETY_PROTECTIVE_STOP);
      break;
   case EUROBOT_STATUS_SAFETY_EMERGENCY_STOP:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_STATUS_SAFETY_EMERGENCY_STOP);
      break;
   case EUROBOT_STATUS_SAFETY_UNKNOWN:
      sprintf(str, "Error Code EUR(%d) '%s'",error_code, charEUROBOT_STATUS_SAFETY_UNKNOWN);
      break;
   default: result = 0; break;
   }
   return result;
}

