#include "hwdef.h"
/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "errhw.h"
#include "log.h"
#include "utils.h"

/*******************************************************************************
*******************************************************************************/

/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

WORD HW_GetWRCO_SCH (void) {return hwREG.WRCO.BIT.SCH;}

int HW_GetWRCO_TR (int ch)
{
    if (ch < 0) return hwREG.WRCO.BIT.TR;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WRCO.BIT.TR;
}

WORD HW_GetWRCO_HPUL (void) {return hwREG.WRCO.BIT.HPUL;}

int HW_GetWRCO_HIGAN (int ch)
{
    if (ch < 0) return hwREG.WRCO.BIT.HIGAN;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WRCO.BIT.HIGAN;
}

WORD HW_GetWRCO_RONDA (void) {return hwREG.WRCO.BIT.RONDA;}

int HW_GetWRCO_EMI (int ch)
{
    if (ch < 0) return hwREG.WRCO.BIT.EMI;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WRCO.BIT.EMI;
}

int HW_GetWRCO_EMI2 (int ch)
{
    if (ch < 0) return hwREG.WRCO.BIT.EMI2;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WRCO.BIT.EMI2;
}

WORD HW_GetWRCO_NIVEL (void) {return hwREG.WRCO.BIT.NIVEL;}

int HW_GetWRCO_MODO (int ch)
{
    if (ch < 0) return hwREG.WRCO.BIT.MODO;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WRCO.BIT.MODO;
}

WORD HW_GetWRCO_DISP (void) {return hwREG.WRCO.BIT.DISP;}

WORD HW_GetWRCO_ASCAN (void) {return hwREG.WRCO.BIT.ASCAN;}

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int HW_GetWGAN_ATEN (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WGAN.BIT.ATEN;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WGAN.BIT.ATEN;
}

int HW_GetWGAN_GAIN (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WGAN.BIT.GAIN;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WGAN.BIT.GAIN;
}

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int HW_GetWTADQ (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WTADQ;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WTADQ;
}

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int HW_GetWHOLD (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WHOLD;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WHOLD;
}

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int HW_GetWNCAT_ICAT (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WNCAT.BIT.ICAT;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WNCAT.BIT.ICAT;
}

int HW_GetWNCAT_ENCAT (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WNCAT.BIT.ENCAT;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WNCAT.BIT.ENCAT;
}

int HW_GetWNCAT_NCAT (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WNCAT.BIT.NCAT;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WNCAT.BIT.NCAT;
}

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int HW_GetWTINH (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WTINH;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WTINH;
}

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int HW_GetWINI1 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WINI1;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WINI1;
}

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int HW_GetWFIN1 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WFIN1;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WFIN1;
}

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int HW_GetWINI2 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WINI2;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WINI2;
}

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int HW_GetWFIN2 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WFIN2;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WFIN2;
}

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int HW_GetWINI3 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WINI3;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WINI3;
}

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int HW_GetWFIN3 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WFIN3;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WFIN3;
}

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

short HW_GetWOFF_PAR (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WOFF.BIT.PAR;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WOFF.BIT.PAR;
}

short HW_GetWOFF_IMPAR (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WOFF.BIT.IMPAR;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WOFF.BIT.IMPAR;
}

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int HW_GetWCOW_LIGA (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WCOW.BIT.LIGA;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WCOW.BIT.LIGA;
}

int HW_GetWCOW_TIPO3 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WCOW.BIT.TIPO3;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WCOW.BIT.TIPO3;
}

int HW_GetWCOW_TIPO2 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WCOW.BIT.TIPO2;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WCOW.BIT.TIPO2;
}

int HW_GetWCOW_TIPO1 (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WCOW.BIT.TIPO1;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WCOW.BIT.TIPO1;
}

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int HW_GetWPUL_NPUL (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WPUL.BIT.NPUL+1;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WPUL.BIT.NPUL+1;
}

int HW_GetWPUL_TPUL (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WPUL.BIT.TPUL;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WPUL.BIT.TPUL;
}

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

WORD HW_GetWTRG (void) {return hwREG.WMM.REG.WTRG;}

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int HW_GetWUW1_EN (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW1.BIT.EN;
    if (ch >= HW_NUM_CHANNEL)
    return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW1.BIT.EN;
}

int HW_GetWUW1_TIPO (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW1.BIT.TIPO;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW1.BIT.TIPO;
}

int HW_GetWUW1_UMB (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW1.BIT.UMB;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW1.BIT.UMB;
}

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int HW_GetWUW2_EN (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW2.BIT.EN;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW2.BIT.EN;
}

int HW_GetWUW2_TIPO (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW2.BIT.TIPO;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW2.BIT.TIPO;
}

int HW_GetWUW2_UMB (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW2.BIT.UMB;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW2.BIT.UMB;
}

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int HW_GetWUW3_EN (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW3.BIT.EN;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW3.BIT.EN;
}

int HW_GetWUW3_TIPO (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW3.BIT.TIPO;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW3.BIT.TIPO;
}

int HW_GetWUW3_UMB (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WUW3.BIT.UMB;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WUW3.BIT.UMB;
}

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int HW_GetWMOT_MVELDC (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WMOT.BIT.MVELDC;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WMOT.BIT.MVELDC;
}

int HW_GetWMOT_NPAP (int ch)
{
    if (ch < 0) return hwREG.WMM.REG.WMOT.BIT.NPAP;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WMM.REG.WMOT.BIT.NPAP;
}

/********** (3) W N T R ---> Funciones de acceso a Bits. **********************/

WORD HW_GetWNTR (void) {return hwREG.WNTR;}

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

WORD HW_GetWINT0_UMB (void) {return hwREG.WINT0.BIT.UMB;}

WORD HW_GetWINT0_AIR (void) {return hwREG.WINT0.BIT.AIR;}

WORD HW_GetWINT0_MAN (void) {return hwREG.WINT0.BIT.MAN;}

WORD HW_GetWINT0_HPROT (void) {return hwREG.WINT0.BIT.HPROT;}

WORD HW_GetWINT0_HAPAG (void) {return hwREG.WINT0.BIT.HAPAG;}

WORD HW_GetWINT0_HIRES (void) {return hwREG.WINT0.BIT.HIRES;}

/********** (4) W I N T (B15 = 1) ---> E N C. *********************************/

WORD HW_GetWINT1_NTRZ (void) {return hwREG.WINT1.BIT.NTRZ;}

WORD HW_GetWINT1_IE (void) {return hwREG.WINT1.BIT.IE+1;}

/********** (5) W T S *********************************************************/

int HW_GetWTS_R (int ch)
{
WORD reg;
int result;

    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (ch < 0) reg = hwREG.WTS.BIT.R;
    else reg = ChREG[ch].WTS.BIT.R;

    result = Round32(((float)reg / 2.) + 1);
    if (result <= 0) result = 1;
    return result;
}

int HW_GetWTS_D (int ch)
{
WORD reg;

    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (ch < 0) reg = hwREG.WTS.BIT.D;
    else reg = ChREG[ch].WTS.BIT.D;

    if (reg == 0) return 1;
    if (reg > 15)
    {
      ELOG("Error, el valor del registro 'WTS.BIT.D' esta fuera de rango.",-1);
      ChREG[ch].WTS.BIT.D = 15;
      ChangeWTS = 1;
    }
    return 17 - reg;
}

int HW_GetWTS_NE (int ch)
{
    if (ch < 0) return hwREG.WTS.BIT.NE + 1;
    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    return ChREG[ch].WTS.BIT.NE + 1;
}

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int HW_GetWAX0_ENCXY (int ch)
{
WORD reg;
int result;

    if (ch >= HW_NUM_CHANNEL)
        return ELOG("Error de numero de canal, el canal al que se desea acceder esta fuera de rango.",EHW_CANAL);
    if (ch < 0) reg = hwREG.WAX0.BIT.ENCXY;
    else reg = ChREG[ch].WAX0.BIT.ENCXY;

    return reg;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
WORD HW_GetChannel (void) {return CH;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
BYTE HW_GetInterface (void)
{
#ifdef _HW_USB
    return 1;
#elif _USC_PC104
    return 2;
#endif
}







