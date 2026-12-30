// -----------------------------------------------------------------------------
/**
 @file math_error_code.cpp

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

#include "math_error_code.h"
#include "mathlib.h"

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
   case EMATH_PathFile:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_PathFile);
      break;
   case EMATH_Parameter:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_Parameter);
      break;
   case EMATH_NoMemory:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_NoMemory);
      break;
   case EMATH_MathFunction:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_MathFunction);
      break;
   case EMATH_RecursiveAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_RecursiveAcquire);
      break;
   case EMATH_RecursiveRelease:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_RecursiveRelease);
      break;
   case EMATH_Acquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_Acquire);
      break;
   case EMATH_DeleteAcquire:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_DeleteAcquire);
      break;
   case EMATH_IdThreadNULL:
      sprintf(str, "(Error Code %d) '%s'",error_code, charEMATH_IdThreadNULL);
      break;
   default:
      sprintf(str, "(Error Code %d) 'Unknown Error'",error_code);
      result = 0;
      break;
   }
   return result;
}

