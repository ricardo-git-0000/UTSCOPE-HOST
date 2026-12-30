/* ______________________________________________________________________
   ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O ---
   ====================================================================== */
#include "uscdef.h"
#include "usc.h"
#include "log.h"
#include "hw\hw_v1.h"

/* ______________________________________________________________________
   ------ F U N C I O N E S   E X P O R T A D A S -----------------------
   ====================================================================== */
/* ----------------------------------------------------------------------
   USC_LedIni
   ==========
Descripcion:
   Configura las lineas de entrada / salida que controlan el led del
   Ultrascope USB.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
//int USC_LedIni (void) {return HW_IniLed();}
/* ----------------------------------------------------------------------
   USC_LedOff
   ==========
Descripcion:
   Apaga el led del Ultrascope USB

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LedOff (void) {return RLOG(HW_LedOff());}
/* ----------------------------------------------------------------------
   USC_LedGreen
   ============
Descripcion:
   Enciende el led del Ultrascope USB de color verde.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LedGreen (void) {return RLOG(HW_LedVerde());}
/* ----------------------------------------------------------------------
   USC_LedRed
   ===========
Descripcion:
   Enciende el led del Ultrascope USB de color rojo.

Devuelve: (Ver codigos de error en 'return.h')
   ---------------------------------------------------------------------- */
int USC_LedRed (void) {return RLOG(HW_LedRojo());}

