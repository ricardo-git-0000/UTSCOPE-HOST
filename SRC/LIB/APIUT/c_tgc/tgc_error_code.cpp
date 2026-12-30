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

#include "tgc_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ST_GetTGCErrorCode (int error_code, char *str)
{
int result = 1;

   switch(error_code)
   {
   case ETGC_Parameter:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_Parameter);
      break;
   case ETGC_NoMemory:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_NoMemory);
      break;
   case ETGC_File:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_File);
      break;
   case ETGC_DataInconsistency:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_DataInconsistency);
      break;
   case ETGC_PtrAccess_NULL:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_PtrAccess_NULL);
      break;
   case ETGC_MathFunction:
      sprintf(str, "Error Code ETGC(%d) '%s'",error_code, charETGC_MathFunction);
      break;
   default: result = 0; break;
   }
   return result;
}

