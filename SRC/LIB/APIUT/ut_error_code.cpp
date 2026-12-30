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

#include "ut_error_code.h"
#include "eth_error_code.h"
#include "hwdsc_error_code.h"
#include "ndtkit_error_code.h"
#include "common_error_code.h"
#include "apiut.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetErrorCode (int error_code, char *str)
{
int result = 1;

   switch(error_code)
   {
   case EUT_FILE:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_FILE);
      break;
   case EUT_RANGE:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_RANGE);
      break;
   case EUT_CH:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_CH);
      break;
   case EUT_NO_MEM:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NO_MEM);
      break;
   case EUT_ZERO_DIVISION:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_ZERO_DIVISION);
      break;
   case EUT_NO_PROCESSING:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NO_PROCESSING);
      break;
   case EUT_NO_GATE:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NO_GATE);
      break;
   case EUT_HW_NO_OPENED:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_HW_NO_OPENED);
      break;
   case EUT_BUFFER_OVERFLOW:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_BUFFER_OVERFLOW);
      break;
   case EUT_BUFFER_UNDERFLOW:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_BUFFER_UNDERFLOW);
      break;
   case EUT_BUFFER_NO_HEADER:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_BUFFER_NO_HEADER);
      break;
   case EUT_BUFFER_NO_FOOTER:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_BUFFER_NO_FOOTER);
      break;
   case EUT_TRAMA:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_TRAMA);
      break;
   case EUT_TRIG_SRC:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_TRIG_SRC);
      break;
   case EUT_RUN_SCAN:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_RUN_SCAN);
      break;
   case EUT_PRG_NO_FIN:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_PRG_NO_FIN);
      break;
   case EUT_NO_ACQUIRING:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NO_ACQUIRING);
      break;
   case EUT_SCAN:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_SCAN);
      break;
   case EUT_GATE:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_GATE);
      break;
   case EUT_ENCODER:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_ENCODER);
      break;
   case EUT_ProbeFrequency:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_ProbeFrequency);
      break;
   case EUT_SizeMemParameter:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_SizeMemParameter);
      break;
   case EUT_Velocity:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_Velocity);
      break;
   case EUT_InvalidHardware:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_InvalidHardware);
      break;
   case EUT_NSamples:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NSamples);
      break;
   case EUT_DataInconsistency:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_DataInconsistency);
      break;
   case EUT_FunctionNotAvailable:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_FunctionNotAvailable);
      break;
   case EUT_NULLPointer:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_NULLPointer);
      break;
   case EUT_RecursiveAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_RecursiveAcquire);
      break;
   case EUT_RecursiveRelease:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_RecursiveRelease);
      break;
   case EUT_Acquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_Acquire);
      break;
   case EUT_DeleteAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_DeleteAcquire);
      break;
   case EUT_IdThreadNULL:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_IdThreadNULL);
      break;
   case EUT_ThreadResume:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_ThreadResume);
      break;
   case EUT_PtrAccess_NULL:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_PtrAccess_NULL);
      break;
   case EUT_IdVirtualChannel:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEUT_IdVirtualChannel);
      break;
   default: result = 0; break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int UT_GetError (int error_code, char *str)
{
    if (UTILS_GetErrorCode(error_code, str) == 1) return 1;
    if (UT_GetErrorCode(error_code, str) == 1) return 1;
    if (ETH_GetErrorCode(error_code, str) == 1) return 1;
    if (HW_GetErrorCode(error_code, str) == 1) return 1;
    if (NDTKit_GetErrorCode(error_code, str) == 1) return 1;
   //if (ST_GetTCPErrorCode(error_code, str) == 1) return 1;
   //if (ST_GetTGCErrorCode(error_code, str) == 1) return 1;
   //if (ST_GetCommonErrorCode(error_code, str) == 1) return 1;
   //if (ST_GetBufferErrorCode(error_code, str) == 1) return 1;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int ST_GetLastError (char *str)
//{
   //sprintf(str, "(Error Code %d) '%s'", gb_last_error_code, gb_last_error_msg.c_str());
   //return gb_last_error_code;
//}

