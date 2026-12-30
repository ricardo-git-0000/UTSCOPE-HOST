#include "hwdef.h"
/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/
#include "hwusc_config.h"
#include "hwreg_v1.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"
#include "utils.h"

#include <stdio.h>
#include <time.h>

TCh hwREG;
TCh ChREG[HW_NUM_CHANNEL];
WORD CH;

int ChangeWRCO;
int ChangeWMM;
int ChangeWMC;
int ChangeWNTR;
int ChangeWINT0;
int ChangeWINT1;
int ChangeWTS;
int ChangeWCAT;
int ChangeWAX0;
int ChangeWAX1;

int gb_usc_low_frequency_system = 0;

WORD HW_TimeToWPulse (float data)
{
   return Round16u((float)data / 6.25);
}

float HW_WPulseToTime (WORD data)
{
   return 6.25 * data;
}
void HW_RegDefault (void)
{
int result, j, i, ch = 0;
short wmc[NUM_MC];
/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

    HW_LoadWRCO_SCH (0);
    HW_LoadWRCO_TR (WRCO_TR_PE, ch);
    HW_LoadWRCO_HPUL (0);
    HW_LoadWRCO_HIGAN (0, ch);
    HW_LoadWRCO_RONDA (0);
    HW_LoadWRCO_EMI (0, ch);
    HW_LoadWRCO_EMI2 (0, ch);
    HW_LoadWRCO_NIVEL (0);
    HW_LoadWRCO_MODO (WRCO_MODO_RF, ch);
    HW_LoadWRCO_DISP (WRCO_DISP_SOFT);
    HW_LoadWRCO_ASCAN (1);

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

    HW_LoadWGAN_ATEN (0, ch);
    HW_LoadWGAN_GAIN (100, ch);

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

    HW_LoadWTADQ (1000, ch); // 100 us

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

    HW_LoadWHOLD (0xFFFF);

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

    HW_LoadWNCAT_ICAT (0, ch);
    HW_LoadWNCAT_ENCAT (0, ch);
    HW_LoadWNCAT_NCAT (0, ch);

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

    HW_LoadWTINH (0, ch);

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWINI1 (1, ch);

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWFIN1 (100, ch);

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWINI2 (1, ch);

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWFIN2 (100, ch);

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWINI3 (0, ch);

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

    HW_LoadWFIN3 (100, ch);

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

    HW_LoadWOFF (0, 0, ch);

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

    HW_LoadWCOW_LIGA (0, ch);
    HW_LoadWCOW_TIPO3 (TIPO_MAX, ch);
    HW_LoadWCOW_TIPO2 (TIPO_MAX, ch);
    HW_LoadWCOW_TIPO1 (TIPO_MAX, ch);
    HW_LoadWCOW_UMB (0, ch);

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

    HW_LoadWPUL_NPUL (1, ch);
    HW_LoadWPUL_TPUL (HW_TimeToWPulse(50), ch);

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

    HW_LoadWTRG (0xFFFF);

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

    HW_LoadWUW1_EN (0, ch);
    HW_LoadWUW1_TIPO (TIPO_MAX, ch);
    HW_LoadWUW1_UMB (0, ch);

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

    HW_LoadWUW2_EN (0, ch);
    HW_LoadWUW2_TIPO (TIPO_MAX, ch);
    HW_LoadWUW2_UMB (0, ch);

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

    HW_LoadWUW3_EN (0, ch);
    HW_LoadWUW3_TIPO (TIPO_MAX, ch);
    HW_LoadWUW3_UMB (0, ch);

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

    HW_LoadWMOT_MVELDC (0, ch);
    HW_LoadWMOT_NPAP(0, ch);

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

    for (i=0; i<NUM_MC; i++) wmc[i] = 0;
    wmc[NUM_MC-1] = 511;
    HW_LoadWMC (wmc, ch);

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

    HW_LoadWINT0_UMB (0);

   if (gb_usc_low_frequency_system == 1)
   {
      if ((result = HW_LoadWINT0_AIR(WINT0_AIR_ON)) < 0)
         {RLOG(result);}
   }
   else
   {
      if ((result = HW_LoadWINT0_AIR(WINT0_AIR_OFF)) < 0)
         {RLOG(result);}
   }

//#ifdef _HW_AIR
//    HW_LoadWINT0_AIR (WINT0_AIR_ON);
//#else
//    HW_LoadWINT0_AIR (WINT0_AIR_OFF);
//#endif
    HW_LoadWINT0_MAN (WINT0_MAN_NOSAVE);
    HW_LoadWINT0_HPROT (1);
    HW_LoadWINT0_HAPAG (1);
    HW_LoadWINT0_HIRES (WINT0_HIRES_OFF);

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

    HW_LoadWINT1_IE (0);
    HW_LoadWINT1_NTRZ (0);

/********** (5) W T S *********************************************************/

    HW_LoadWTS_D (1, ch);
    HW_LoadWTS_NE (1, ch);
    HW_LoadWTS_R (1, ch);

/********** (6) W C A T *******************************************************/

//    HW_LoadWCAT (NULL, 0, ch);

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

/********** (7) W A X (B15 = 1) ***********************************************/

    HW_LoadWAX1_ESC (1023, ch);

    for (i=ch+1; i<HW_NUM_CHANNEL; i++)
    {
        ChREG[i].WRCO.WORD = ChREG[ch].WRCO.WORD;
        for (j=0; j<NUM_REG_DIF; j++) ChREG[i].WMM.MEM[j] = ChREG[ch].WMM.MEM[j];
        for (j=0; j<NUM_MC; j++) ChREG[i].WMC[j] = ChREG[ch].WMC[j];
        ChREG[i].WNTR = ChREG[ch].WNTR;
        ChREG[i].WINT0.WORD = ChREG[ch].WINT0.WORD;
        ChREG[i].WINT1.WORD = ChREG[ch].WINT1.WORD;
        ChREG[i].WTS.WORD = ChREG[ch].WTS.WORD;
        for (j=0; j<NUM_CAT; j++) ChREG[i].WCAT.WORD[j] = ChREG[ch].WCAT.WORD[j];
        ChREG[i].WAX0.WORD = ChREG[ch].WAX0.WORD;
        ChREG[i].WAX1.WORD = ChREG[ch].WAX1.WORD;
    }
}

void HW_RegIni (void)
{
int j, i;

    CH = 0;
    ChangeWRCO  = 0;
    ChangeWMM   = 0;
    ChangeWMC   = 0;
    ChangeWNTR  = 0;
    ChangeWINT0 = 0;
    ChangeWINT1 = 0;
    ChangeWTS   = 0;
    ChangeWCAT  = 0;
    ChangeWAX0  = 0;
    ChangeWAX1  = 0;
//    lockhw = 0;

    for (i=0; i<HW_NUM_CHANNEL; i++)
    {
        ChREG[i].WRCO.WORD = 0;
        ChREG[i].WRCO.BIT.ASCAN = 1;
        for (j=0; j<NUM_REG_DIF; j++) ChREG[i].WMM.MEM[j] = 0;
        for (j=0; j<NUM_MC; j++) ChREG[i].WMC[j] = 0;
        ChREG[i].WNTR = 0;
        ChREG[i].WINT0.WORD = 0;
        ChREG[i].WINT1.WORD = 0;
        ChREG[i].WTS.WORD = 0;
        for (j=0; j<NUM_CAT; j++) ChREG[i].WCAT.WORD[j] = 0;
        ChREG[i].WAX0.WORD = 0;
        ChREG[i].WAX1.WORD = 0;
    }

    hwREG.WRCO.WORD = 0;
    for (j=0; j<NUM_REG_DIF; j++) hwREG.WMM.MEM[j] = 0;
    for (j=0; j<NUM_MC; j++) hwREG.WMC[j] = 0;
    hwREG.WNTR = 0;
    hwREG.WINT0.WORD = 0;
    hwREG.WINT1.WORD = 0;
    hwREG.WTS.WORD = 0;
    for (j=0; j<NUM_CAT; j++) hwREG.WCAT.WORD[j] = 0;
    hwREG.WAX0.WORD = 0;
    hwREG.WAX1.WORD = 0;
}

int HW_Open (char *path)
{
    HW_RegIni();
    HW_RegDefault();
    return RLOG(io_open(path));
}

int HW_Close (void) {return io_close();}

/* ----------------------------------------------------------------------
    ULT_LoadFirmware
    ================
Descripcion:
    Carga el archivo que contiene el Firmware del Ultrascope.

Parametros:
    (*file):    puntero a la cadena de caracteres que contiene la ruta de
               acceso y el nombre del archivo de firmware.

Devuelve:
    0 --> Carga de Firmware correcta.
    1 --> ERROR abriendo el archivo '.bit'.
    2 --> ERROR de acceso USB / PC104.
    3 --> ERROR leyendo la palabra de control.
   ---------------------------------------------------------------------- */
int HW_LoadFirmware (char *file, int *progress)
{
    return RLOG(io_loadfirmware (file, progress));
}





