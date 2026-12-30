#ifndef hw_v1H
#define hw_v1H

#include "tad.h"
#include <vcl.h>

#ifdef _hw_v1_DLL
    #define _TYPE_hw_v1 __export
#else
    #define _TYPE_hw_v1
#endif

extern "C"
{
/* ______________________________________________________________________
   ------ H W I O . C P P -----------------------------------------------
   ====================================================================== */
int _TYPE_hw_v1 io_open (char *path=NULL);
int _TYPE_hw_v1 io_close (void);
int _TYPE_hw_v1 io_inport (WORD dir);
int _TYPE_hw_v1 io_inportbuf (WORD dir, WORD ndat, short *data);
int _TYPE_hw_v1 io_outport (WORD dir, WORD dato);
int _TYPE_hw_v1 io_outportbuf (WORD dir, WORD ndat, WORD *data);
int _TYPE_hw_v1 io_loadfirmware (char *file, int *progress);
int _TYPE_hw_v1 io_inieeprom (void);
int _TYPE_hw_v1 io_rdeeprom (WORD dir, BYTE *data);
int _TYPE_hw_v1 io_wreeprom (WORD dir, BYTE data);
int _TYPE_hw_v1 io_rdeeprombuf (WORD dir, WORD ndat, void *data, int *progress=NULL);
int _TYPE_hw_v1 io_wreeprombuf (WORD dir, WORD ndat, void *data);
int _TYPE_hw_v1 io_speed (void);
int _TYPE_hw_v1 io_version (char *ver);
int _TYPE_hw_v1 io_rdport (BYTE bit, BYTE *data);
int _TYPE_hw_v1 io_wrport (BYTE bit, BYTE data);
int _TYPE_hw_v1 io_ioport (BYTE bit, BYTE data);

/* ______________________________________________________________________
   ------ H W L O A D . C P P -------------------------------------------
   ====================================================================== */
/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

int _TYPE_hw_v1 HW_LoadWRCO_SCH (WORD data);
int _TYPE_hw_v1 HW_LoadWRCO_TR (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWRCO_HPUL (WORD data);
int _TYPE_hw_v1 HW_LoadWRCO_HIGAN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWRCO_RONDA (WORD data);
int _TYPE_hw_v1 HW_LoadWRCO_EMI (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWRCO_EMI2 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWRCO_NIVEL (WORD data);
int _TYPE_hw_v1 HW_LoadWRCO_MODO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWRCO_DISP (WORD data);
int _TYPE_hw_v1 HW_LoadWRCO_ASCAN (WORD data);

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWGAN_ATEN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWGAN_GAIN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWGAN_NPUL (WORD data, int ch=-1);

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWTADQ (WORD data, int ch=-1);

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWHOLD (WORD data);

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWNCAT_ICAT (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWNCAT_ENCAT (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWNCAT_NCAT (WORD data, int ch=-1);

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWTINH (WORD data, int ch=-1);

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWINI1 (WORD data, int ch=-1);

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWFIN1 (WORD data, int ch=-1);

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWINI2 (WORD data, int ch=-1);

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWFIN2 (WORD data, int ch=-1);

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWINI3 (WORD data, int ch=-1);

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_LoadWFIN3 (WORD data, int ch=-1);

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWOFF (short par, short impar, int ch=-1);

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWCOW_LIGA (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWCOW_TIPO3 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWCOW_TIPO2 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWCOW_TIPO1 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWCOW_UMB (WORD data, int ch=-1);

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWPUL_NPUL (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWPUL_TPUL (WORD data, int ch=-1);

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWTRG (WORD data);

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWUW1_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW1_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW1_UMB (short data, int ch=-1);

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWUW2_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW2_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW2_UMB (short data, int ch=-1);

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWUW3_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW3_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWUW3_UMB (short data, int ch=-1);

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_LoadWMOT_MVELDC (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWMOT_NPAP(WORD data, int ch=-1);

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int _TYPE_hw_v1 HW_LoadWMC (short *data, int ch=-1);

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int _TYPE_hw_v1 HW_LoadWNTR (WORD data);

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int _TYPE_hw_v1 HW_LoadWINT0_UMB (WORD data);
int _TYPE_hw_v1 HW_LoadWINT0_AIR (WORD data);
int _TYPE_hw_v1 HW_LoadWINT0_MAN (WORD data);
int _TYPE_hw_v1 HW_LoadWINT0_HPROT (WORD data);
int _TYPE_hw_v1 HW_LoadWINT0_HAPAG (WORD data);
int _TYPE_hw_v1 HW_LoadWINT0_HIRES (WORD data);

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int _TYPE_hw_v1 HW_LoadWINT1_IE (WORD data);
int _TYPE_hw_v1 HW_LoadWINT1_NTRZ (WORD data);

/********** (5) W T S *********************************************************/

int _TYPE_hw_v1 HW_LoadWTS_D (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWTS_NE (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_LoadWTS_R (WORD data, int ch=-1);

/********** (6) W C A T *******************************************************/

int _TYPE_hw_v1 HW_LoadWCAT (BYTE *data, WORD ncat, int ch=-1);

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int _TYPE_hw_v1 HW_LoadWAX0_ENCXY (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_HPWA (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_MENDC (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_MENPAP (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_MDIRDC (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_MDIRPAP (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_DAT0 (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_DAT1 (WORD data);
int _TYPE_hw_v1 HW_LoadWAX0_SEL (WORD data);

/********** (7) W A X (B15 = 1) ***********************************************/

int _TYPE_hw_v1 HW_LoadWAX1_ESC (WORD data, int ch=-1);

/* ______________________________________________________________________
   ------ H W S E T . C P P ---------------------------------------------
   ====================================================================== */
int _TYPE_hw_v1 HW_PRG (void);
int _TYPE_hw_v1 HW_PRGAll (void);
int _TYPE_hw_v1 HW_STOP (void);
int _TYPE_hw_v1 HW_START (void);
void _TYPE_hw_v1 HW_ClearMem(void);
int _TYPE_hw_v1 HW_SetVoltageAT (int Vat, int save);

/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

int _TYPE_hw_v1 HW_SetWRCO_SCH (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_TR (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWRCO_HPUL (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_HIGAN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWRCO_RONDA (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_EMI (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWRCO_EMI2 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWRCO_NIVEL (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_MODO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWRCO_DISP (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_ASCAN (WORD data);
int _TYPE_hw_v1 HW_SetWRCO_RUN (WORD data);

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWGAN_ATEN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWGAN_GAIN (WORD data, int ch=-1);

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWTADQ (WORD data, int ch=-1);

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWHOLD (WORD data);

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWNCAT_ICAT (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWNCAT_ENCAT (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWNCAT_NCAT (WORD data, int ch=-1);

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWTINH (WORD data, int ch=-1);

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWINI1 (WORD data, int ch=-1);

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWFIN1 (WORD data, int ch=-1);

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWINI2 (WORD data, int ch=-1);

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWFIN2 (WORD data, int ch=-1);

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWINI3 (WORD data, int ch=-1);

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_SetWFIN3 (WORD data, int ch=-1);

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWOFF(short par, short impar, int ch=-1);

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWCOW_LIGA (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWCOW_TIPO3 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWCOW_TIPO2 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWCOW_TIPO1 (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWCOW_UMB (WORD data, int ch=-1);

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWPUL_TPUL (WORD data, int ch=-1);

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWTRG (WORD data);

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWUW1_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW1_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW1_UMB (short data, int ch=-1);

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWUW2_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW2_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW2_UMB (short data, int ch=-1);

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWUW3_EN (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW3_TIPO (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWUW3_UMB (short data, int ch=-1);

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_SetWMOT_MVELDC (WORD data, int ch=-1);
int _TYPE_hw_v1 HW_SetWMOT_NPAP(WORD data, int ch=-1);

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int _TYPE_hw_v1 HW_SetWMC (short *data, int ch=-1);

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int _TYPE_hw_v1 HW_SetWNTR (WORD data);
int _TYPE_hw_v1 HW_ReloadWNTR (void);

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int _TYPE_hw_v1 HW_SetWINT0_UMB (WORD data);
int _TYPE_hw_v1 HW_SetWINT0_AIR (WORD data);
int _TYPE_hw_v1 HW_SetWINT0_MAN (WORD data);
int _TYPE_hw_v1 HW_SetWINT0_HPROT (WORD data);
int _TYPE_hw_v1 HW_SetWINT0_HAPAG (WORD data);
int _TYPE_hw_v1 HW_SetWINT0_HIRES (WORD data);
void _TYPE_hw_v1 HW_SetWINT0_ZAR (void);

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int _TYPE_hw_v1 HW_SetWINT1_IE (WORD data);
int _TYPE_hw_v1 HW_SetWINT1_NTRZ (WORD data);
int _TYPE_hw_v1 HW_SetWINT1_ZPOS (void);

/********** (5) W T S *********************************************************/

//int _TYPE_hw_v1 HW_SetWTS_D (WORD data, int ch=-1);
//int _TYPE_hw_v1 HW_SetWTS_R (WORD data, int ch=-1);
//int _TYPE_hw_v1 HW_SetWTS_NE (WORD data, int ch=-1);

/********** (6) W C A T *******************************************************/

int _TYPE_hw_v1 HW_SetWCAT (BYTE *data, WORD ncat, int ch=-1);

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int _TYPE_hw_v1 HW_SetWAX0_ENCXY (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_HPWA (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_FINC (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_FUP (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_FYCS (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_MENDC (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_MENPAP (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_MDIRDC (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_MDIRPAP (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_DAT0 (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_DAT1 (WORD data);
int _TYPE_hw_v1 HW_SetWAX0_SEL (WORD data);

/********** (7) W A X (B15 = 1) ***********************************************/

int _TYPE_hw_v1 HW_SetWAX1_ESC (WORD data, int ch=-1);

/* ______________________________________________________________________
   ------ H W G E T . C P P ---------------------------------------------
   ====================================================================== */
WORD _TYPE_hw_v1 HW_GetChannel (void);
BYTE _TYPE_hw_v1 HW_GetInterface (void);
int _TYPE_hw_v1 HW_GetLowBW (void);
int _TYPE_hw_v1 HWUSC_SetConfig(void);

/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

WORD _TYPE_hw_v1 HW_GetWRCO_SCH (void);

int _TYPE_hw_v1 HW_GetWRCO_TR (int ch=-1);

WORD _TYPE_hw_v1 HW_GetWRCO_HPUL (void);

int _TYPE_hw_v1 HW_GetWRCO_HIGAN (int ch=-1);

WORD _TYPE_hw_v1 HW_GetWRCO_RONDA (void);

int _TYPE_hw_v1 HW_GetWRCO_EMI (int ch=-1);

int _TYPE_hw_v1 HW_GetWRCO_EMI2 (int ch=-1);

WORD _TYPE_hw_v1 HW_GetWRCO_NIVEL (void);

int _TYPE_hw_v1 HW_GetWRCO_MODO (int ch=-1);

WORD _TYPE_hw_v1 HW_GetWRCO_DISP (void);

WORD _TYPE_hw_v1 HW_GetWRCO_ASCAN (void);

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWGAN_ATEN (int ch=-1);

int _TYPE_hw_v1 HW_GetWGAN_GAIN (int ch=-1);

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWTADQ (int ch=-1);

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWHOLD (int ch=-1);

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWNCAT_ICAT (int ch=-1);

int _TYPE_hw_v1 HW_GetWNCAT_ENCAT (int ch=-1);

int _TYPE_hw_v1 HW_GetWNCAT_NCAT (int ch=-1);

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWTINH (int ch=-1);

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWINI1 (int ch=-1);

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWFIN1 (int ch=-1);

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWINI2 (int ch=-1);

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWFIN2 (int ch=-1);

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWINI3 (int ch=-1);

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int _TYPE_hw_v1 HW_GetWFIN3 (int ch=-1);

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

short _TYPE_hw_v1 HW_GetWOFF_PAR (int ch=-1);

short _TYPE_hw_v1 HW_GetWOFF_IMPAR (int ch=-1);

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWCOW_LIGA (int ch=-1);

int _TYPE_hw_v1 HW_GetWCOW_TIPO3 (int ch=-1);

int _TYPE_hw_v1 HW_GetWCOW_TIPO2 (int ch=-1);

int _TYPE_hw_v1 HW_GetWCOW_TIPO1 (int ch=-1);

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWPUL_NPUL (int ch=-1);

int _TYPE_hw_v1 HW_GetWPUL_TPUL (int ch=-1);

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

WORD _TYPE_hw_v1 HW_GetWTRG (void);

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWUW1_EN (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW1_TIPO (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW1_UMB (int ch=-1);

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWUW2_EN (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW2_TIPO (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW2_UMB (int ch=-1);

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWUW3_EN (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW3_TIPO (int ch=-1);

int _TYPE_hw_v1 HW_GetWUW3_UMB (int ch=-1);

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int _TYPE_hw_v1 HW_GetWMOT_MVELDC (int ch=-1);

int _TYPE_hw_v1 HW_GetWMOT_NPAP (int ch=-1);

/********** (3) W N T R ---> Funciones de acceso a Bits. **********************/

WORD _TYPE_hw_v1 HW_GetWNTR (void);

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

WORD _TYPE_hw_v1 HW_GetWINT0_UMB (void);
WORD _TYPE_hw_v1 HW_GetWINT0_AIR (void);
WORD _TYPE_hw_v1 HW_GetWINT0_MAN (void);
WORD _TYPE_hw_v1 HW_GetWINT0_HPROT (void);
WORD _TYPE_hw_v1 HW_GetWINT0_HAPAG (void);
WORD _TYPE_hw_v1 HW_GetWINT0_HIRES (void);

/********** (4) W I N T (B15 = 1) ---> E N C. *********************************/

WORD _TYPE_hw_v1 HW_GetWINT1_NTRZ (void);

WORD _TYPE_hw_v1 HW_GetWINT1_IE (void);

/********** (5) W T S *********************************************************/

int _TYPE_hw_v1 HW_GetWTS_R (int ch=-1);
int _TYPE_hw_v1 HW_GetWTS_D (int ch=-1);
int _TYPE_hw_v1 HW_GetWTS_NE (int ch=-1);

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int _TYPE_hw_v1 HW_GetWAX0_ENCXY (int ch=-1);

/* ______________________________________________________________________
   ------ H W R D . C P P -----------------------------------------------
   ====================================================================== */
void _TYPE_hw_v1 HW_ReadMem (unsigned int NumDat, short *Datos);
int _TYPE_hw_v1 HW_WaitHTRG(void);
WORD _TYPE_hw_v1 HW_WaitEOP(void);
int _TYPE_hw_v1 HW_FPGAOK (void);

/********** (0) R D P E ---> Funciones de acceso a Bits. **********************/

WORD _TYPE_hw_v1 HW_RDPE (void);

/********** (1) R D P K ---> Funciones de acceso a Bits. **********************/

WORD _TYPE_hw_v1 HW_RDPK (void);

/********** (2) R D N D A T ---> Funciones de acceso a Bits. ******************/

ULONG _TYPE_hw_v1 HW_RDNDAT (void);

/********** (3) R M M ---> Funciones de acceso a Bits. ************************/

WORD _TYPE_hw_v1 HW_RMM (void);

/********** (4) R D N M U ---> Funciones de acceso a Bits. ********************/

WORD _TYPE_hw_v1 HW_RDNMU (void);

/********** (5) R D T R Z ---> Funciones de acceso a Bits. ********************/

void _TYPE_hw_v1 HW_RDTRZ (unsigned int ndat, short *datos);

/********** (6) R D I D N ---> Funciones de acceso a Bits. ********************/

WORD _TYPE_hw_v1 HW_RDIDN (void);

/********** (7) R D E N C ---> Funciones de acceso a Bits. ********************/

void _TYPE_hw_v1 HW_RDENC (long *encx, long *ency);

/* ______________________________________________________________________
   ------ H W O U T . C P P ---------------------------------------------
   ====================================================================== */
/********** (0) W R C O ---> Registro de Control. *****************************/

int _TYPE_hw_v1 HW_OutWRCO (int ch);

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

int _TYPE_hw_v1 HW_OutWMM (int ch);

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int _TYPE_hw_v1 HW_OutWMC (int ch);

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int _TYPE_hw_v1 HW_OutWNTR (int ch);

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int _TYPE_hw_v1 HW_OutWINT0 (int ch);

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int _TYPE_hw_v1 HW_OutWINT1 (int ch);

/********** (5) W T S *********************************************************/

int _TYPE_hw_v1 HW_OutWTS (int ch);

/********** (6) W C A T *******************************************************/

int _TYPE_hw_v1 HW_OutWCAT (int ch);

/********** (7) W A X (B15 = 0) ---> WAXY. ************************************/

int _TYPE_hw_v1 HW_OutWAX0 (int ch);

/********** (7) W A X (B15 = 1) ***********************************************/

int _TYPE_hw_v1 HW_OutWAX1 (int ch);

/* ______________________________________________________________________
   ------ H W L E D . C P P ---------------------------------------------
   ====================================================================== */
int _TYPE_hw_v1 HW_IniLed (void);

int _TYPE_hw_v1 HW_LedOff (void);

int _TYPE_hw_v1 HW_LedVerde (void);

int _TYPE_hw_v1 HW_LedRojo (void);

/* ______________________________________________________________________
   ------ H W I N F O . C P P -------------------------------------------
   ====================================================================== */
int _TYPE_hw_v1 HW_IOSpeed (void);

int _TYPE_hw_v1 HW_IOVersion (char *data);

/* ______________________________________________________________________
   ------ H W R E G . C P P ---------------------------------------------
   ====================================================================== */
WORD HW_TimeToWPulse (float data);

float HW_WPulseToTime (WORD data);

int HW_Open (char *path=NULL);

int HW_Close (void);

int HW_LoadFirmware (char *file, int *progress);

/* ______________________________________________________________________
   ------ H W U S C _ C O N F I G . C P P ---------------------------------------------
   ====================================================================== */

INT64 HW_SaveConfig (TFileStream *f, INT64 file_position);

INT64 HW_LoadConfig (char *file, INT64 file_position);
}

extern int flag_open;

#endif