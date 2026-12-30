// -----------------------------------------------------------------------------
/**
 @file interpoolator_error_code.cpp

 @brief Este archivo contiene la implementación de las funciones que generan los mensajes de error.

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

#include "interpolator_error_code.h"
#include "interplib.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetError (int error_code, char *str)
{
int result = 1;

   switch(error_code)
   {
   case EINTP_PathFile:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_PathFile);
      break;
   case EINTP_Parameter:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_Parameter);
      break;
   case EINTP_NoMemory:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_NoMemory);
      break;
   case EINTP_MathFunction:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_MathFunction);
      break;
   case EINTP_RecursiveAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_RecursiveAcquire);
      break;
   case EINTP_RecursiveRelease:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_RecursiveRelease);
      break;
   case EINTP_Acquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_Acquire);
      break;
   case EINTP_DeleteAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_DeleteAcquire);
      break;
   case EINTP_IdThreadNULL:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEINTP_IdThreadNULL);
      break;
   default:
      sprintf(str, "(Error Code %d) 'Unknown Error'",error_code);
      result = 0;
      break;
   }
   return result;
}

