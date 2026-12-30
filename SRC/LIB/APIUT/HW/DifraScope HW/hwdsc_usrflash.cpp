// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ======================================================================

#include <winsock2.h>

// ______________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
// ======================================================================

#include "hwdsc_usrflash.h"
#include "hwdsc_reg.h"
#include "hwdsc.h"
#include "hwdsc_error_code.h"
#include "log.h"
#include "hwdsc_comm.h"
#include "eth_global.h"

// ______________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S -----------------
// ======================================================================

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_RDUserFlash (unsigned int dir, void *data, int num_bytes)
{
int result = EHW_NONE;

   if (!gb_no_hw)
   {
      if (DSC_Connected())
      {
         if ((result = difra_flash_user_data_get ( dsc_tcp_sd,
                                                   dir,
                                                   num_bytes / 2,
                                                   data)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HW_WRUserFlash (unsigned int dir, void *data, int num_bytes)
{
int result = EHW_NONE;

   if (!gb_no_hw)
   {
      if (DSC_Connected())
      {
         if ((result = difra_flash_user_data_str ( dsc_tcp_sd,
                                                   dir,
                                                   num_bytes / 2,
                                                   data)) < 0)
            return RLOG(result);
      }
   }
   return result;
}
