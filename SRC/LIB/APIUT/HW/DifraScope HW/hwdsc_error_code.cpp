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

#include "hwdsc_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_GetErrorCode(int error_code, char* str)
{
   int result = 1;

   switch (error_code)
   {
   case EHW_FILE:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_FILE);
      break;
   case EHW_RANGO:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_RANGO);
      break;
   case EHW_CH:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_CH);
      break;
   case EHW_NO_MEM:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_NO_MEM);
      break;
   case EHW_NO_REG:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_NO_REG);
      break;
   case EHW_PRG_NO_FIN:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_PRG_NO_FIN);
      break;
   case EHW_UDP_SOCKET:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_UDP_SOCKET);
      break;
   case EHW_FIR_SIZE:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_FIR_SIZE);
      break;
   case EHW_SizeMemParameter:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_SizeMemParameter);
      break;
   case EHW_ENCODER:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_ENCODER);
      break;
   case EHW_TCP_CONNECT:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_TCP_CONNECT);
      break;
   case EHW_GATE:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_GATE);
      break;
   case EHW_DataInconsistency:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_DataInconsistency);
      break;
   case EHW_TCP_CONNECT_TIMEOUT:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_TCP_CONNECT_TIMEOUT);
      break;
   case EHW_Acquire:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_Acquire);
      break;
   case EHW_NoData:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_NoData);
      break;
   case EHW_Timeout:
      sprintf(str, "(Error Code %d) '%s'", error_code, charEHW_Timeout);
      break;
   default: result = 0; break;
   }
   return result;
}

