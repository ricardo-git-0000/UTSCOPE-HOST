#include "uscdef.h"
#include "com.h"
//#include "hwget_v1.h"
#include "hw\hw_v1.h"

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
unsigned long USC_GetTrama_NMu (short *trama, unsigned int ndat)
{
    // Numero de datos de la AScan
    if (ndat > 0)
    {
        if (!HW_GetWRCO_ASCAN()) return 14;
        else return (unsigned short)trama[0] * 2;
    }
    else return 0;
}
 
