#include "usceeprom.h"
#include "usc.h"
#include "errusc.h"
#include "log.h"
#include "hw_v1.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_GetEEPROMData (TUSC_EEPROM *eeprom, int n_data, int *progress)
{
int result;

   if (eeprom == NULL) return ELOG(charEUSC_RANGO, EUSC_RANGO);
   eeprom->ok = false;
   eeprom->n_data = 0;
   if ((result = USC_inieeprom()) < 0)
   {
      RLOG(result);
      eeprom->data.clear();
      return result;
   }
   eeprom->data.resize(n_data + 100);
   if ((result = USC_rdeeprombuf((WORD)0, (unsigned short)n_data, &eeprom->data[0], progress)) < 0)
   {
      RLOG(result);
      eeprom->data.clear();
      return result;
   }
   eeprom->ok = true;
   eeprom->n_data = n_data;
   return EUSC_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_inieeprom (void)
    {//return -1; }//
    return RLOG(io_inieeprom());}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_rdeeprom (WORD dir, BYTE *data)
    {return RLOG(io_rdeeprom(dir,data));}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_wreeprom (WORD dir, BYTE data)
    {return RLOG(io_wreeprom(dir,data));}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_rdeeprombuf (WORD dir, WORD ndat, void *data, int *progress)
    {return RLOG(io_rdeeprombuf(dir, ndat, data, progress));}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int USC_wreeprombuf (WORD dir, WORD ndat, void *data)
    {return RLOG(io_wreeprombuf(dir,ndat,data));}
