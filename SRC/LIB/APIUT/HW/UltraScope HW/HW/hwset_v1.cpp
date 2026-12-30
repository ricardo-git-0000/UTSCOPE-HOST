#include "hwdef.h"

/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/

#include "hwreg_v1.h"
#include "hwusc_config.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"

/*******************************************************************************
*******************************************************************************/

/********** (0) W R C O ---> Funciones de acceso a Bits. **********************/

int HW_SetWRCO_SCH (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_SCH(data)) < 0) return RLOG(result);
    if ((result = HW_PRG()) < 0) return RLOG(result);
    CH = data;
    return EHW_NONE;
}

int HW_SetWRCO_TR (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWRCO_TR(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_HPUL (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_HPUL(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_HIGAN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWRCO_HIGAN(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_RONDA (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_RONDA(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_EMI (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWRCO_EMI(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_EMI2 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWRCO_EMI2(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_NIVEL (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_NIVEL(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_MODO (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWRCO_MODO(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_DISP (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_DISP(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_ASCAN (WORD data)
{
int result;

    if ((result = HW_LoadWRCO_ASCAN(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWRCO_RUN (WORD data)
{
int result;

    if (data > HW_MAX_WRCO_RUN) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[CH].WRCO.BIT.RUN = data;
    result = HW_OutWRCO(CH);
    if (hwREG.WRCO.BIT.DISP == 0)
    {
        ChREG[CH].WRCO.BIT.RUN = 0;
        hwREG.WRCO.BIT.RUN = 0;
    }
    return RLOG(result);
}

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

/********** (1.00) W G A N ---> Funciones de acceso a Bits. *******************/

int HW_SetWGAN_ATEN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWGAN_ATEN(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWGAN_GAIN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWGAN_GAIN(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.01) W T A D Q ---> Funciones de acceso a Bits. *****************/

int HW_SetWTADQ (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWTADQ(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.02) W H O L D ---> Funciones de acceso a Bits. *****************/

int HW_SetWHOLD (WORD data)
{
int result;

    if ((result = HW_LoadWHOLD(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.03) W N C A T ---> Funciones de acceso a Bits. *****************/

int HW_SetWNCAT_ICAT (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWNCAT_ICAT(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWNCAT_ENCAT (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWNCAT_ENCAT(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWNCAT_NCAT (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWNCAT_NCAT(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.04) W T I N H ---> Funciones de acceso a Bits. *****************/

int HW_SetWTINH (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWTINH(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.05) W I N I 1 ---> Funciones de acceso a Bits. *****************/

int HW_SetWINI1 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWINI1(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.06) W F I N 1 ---> Funciones de acceso a Bits. *****************/

int HW_SetWFIN1 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWFIN1(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.07) W I N I 2 ---> Funciones de acceso a Bits. *****************/

int HW_SetWINI2 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWINI2(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.08) W F I N 2 ---> Funciones de acceso a Bits. *****************/

int HW_SetWFIN2 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWFIN2(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.09) W I N I 3 ---> Funciones de acceso a Bits. *****************/

int HW_SetWINI3 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWINI3(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.10) W F I N 3 ---> Funciones de acceso a Bits. *****************/

int HW_SetWFIN3 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWFIN3(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.12) W O F F ---> Funciones de acceso a Bits. *******************/

int HW_SetWOFF (short par, short impar, int ch)
{
int result;

    if ((result = HW_LoadWOFF(par, impar, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.13) W C O W ---> Funciones de acceso a Bits. *******************/

int HW_SetWCOW_LIGA (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWCOW_LIGA(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWCOW_TIPO3 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWCOW_TIPO3(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWCOW_TIPO2 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWCOW_TIPO2(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWCOW_TIPO1 (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWCOW_TIPO1(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWCOW_UMB (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWCOW_UMB(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.14) W P U L ---> Funciones de acceso a Bits. *******************/

int HW_SetWPUL_TPUL (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWPUL_TPUL(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.15) W T R G ---> Funciones de acceso a Bits. *******************/

int HW_SetWTRG (WORD data)
{
int result;

    if ((result = HW_LoadWTRG(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.16) W U W 1 ---> Funciones de acceso a Bits. *******************/

int HW_SetWUW1_EN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW1_EN(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW1_TIPO (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW1_TIPO(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW1_UMB (short data, int ch)
{
int result;

    if ((result = HW_LoadWUW1_UMB(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.17) W U W 2 ---> Funciones de acceso a Bits. *******************/

int HW_SetWUW2_EN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW2_EN(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW2_TIPO (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW2_TIPO(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW2_UMB (short data, int ch)
{
int result;

    if ((result = HW_LoadWUW2_UMB(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.18) W U W 3 ---> Funciones de acceso a Bits. *******************/

int HW_SetWUW3_EN (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW3_EN(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW3_TIPO (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWUW3_TIPO(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWUW3_UMB (short data, int ch)
{
int result;

    if ((result = HW_LoadWUW3_UMB(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (1.19) W M O T ---> Funciones de acceso a Bits. *******************/

int HW_SetWMOT_MVELDC (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWMOT_MVELDC(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWMOT_NPAP(WORD data, int ch)
{
int result;

    if ((result = HW_LoadWMOT_NPAP(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int HW_SetWMC (short *data, int ch)
{
int result;

    if ((result = HW_LoadWMC(data, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int HW_SetWNTR (WORD data)
{
int result;

    if ((result = HW_LoadWNTR(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_ReloadWNTR (void) {ChangeWNTR = 1; return RLOG(HW_PRG());}

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int HW_SetWINT0_UMB (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_UMB(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT0_AIR (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_AIR(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT0_MAN (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_MAN(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT0_HPROT (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_HPROT(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT0_HAPAG (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_HAPAG(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT0_HIRES (WORD data)
{
int result;

    if ((result = HW_LoadWINT0_HIRES(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

void HW_SetWINT0_ZAR (void)
{
    ChREG[CH].WINT0.BIT.ZAR = 1;
    HW_OutWINT0(CH);
    ChREG[CH].WINT0.BIT.ZAR = 0;
    hwREG.WINT0.BIT.ZAR = 0;
}

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int HW_SetWINT1_IE (WORD data)
{
int result;

    if ((result = HW_LoadWINT1_IE(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT1_NTRZ (WORD data)
{
int result;

    if ((result = HW_LoadWINT1_NTRZ(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWINT1_ZPOS (void)
{
int result;

    ChREG[CH].WINT1.BIT.ZPOS = 1;
    hwREG.WINT1.BIT.ZPOS = 1;
    result = HW_OutWINT1(CH);
    ChREG[CH].WINT1.BIT.ZPOS = 0;
    hwREG.WINT1.BIT.ZPOS = 0;
    return RLOG(result);
}

/********** (5) W T S *********************************************************/

//int HW_SetWTS_D (WORD data, int ch)
//{
//int result;
//
//    if ((result = HW_LoadWTS_D(data,ch)) < 0) return RLOG(result);
//    return RLOG(HW_PRG());
//}
//
//int HW_SetWTS_R (WORD data, int ch)
//{
//int result;
//
//    if ((result = HW_LoadWTS_D(data,ch)) < 0) return RLOG(result);
//    return RLOG(HW_PRG());
//}
//
//int HW_SetWTS_NE (WORD data, int ch)
//{
//int result;
//
//    if ((result = HW_LoadWTS_D(data,ch)) < 0) return RLOG(result);
//    return RLOG(HW_PRG());
//}

/********** (6) W C A T *******************************************************/

int HW_SetWCAT (BYTE *data, WORD ncat, int ch)
{
int result;

    if ((result = HW_LoadWCAT(data, ncat, ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (7) W A X (B15 = 0) ---> W A X Y **********************************/

int HW_SetWAX0_ENCXY (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_ENCXY(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_HPWA (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_HPWA(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_FINC (WORD data)
{
    if (data > HW_MAX_WAX0_FINC) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[CH].WAX0.BIT.FINC = data;
    return HW_OutWAX0(CH);
}

int HW_SetWAX0_FUP (WORD data)
{
    if (data > HW_MAX_WAX0_FUP) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[CH].WAX0.BIT.FUP = data;
    return HW_OutWAX0(CH);
}

int HW_SetWAX0_FYCS (WORD data)
{
    if (data > HW_MAX_WAX0_FYCS) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);
    ChREG[CH].WAX0.BIT.FYCS = data;
    return HW_OutWAX0(CH);
}

int HW_SetWAX0_MENDC (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_MENDC(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_MENPAP (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_MENPAP(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_MDIRDC (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_MDIRDC(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_MDIRPAP (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_MDIRPAP(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_DAT0 (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_DAT0(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_DAT1 (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_DAT1(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

int HW_SetWAX0_SEL (WORD data)
{
int result;

    if ((result = HW_LoadWAX0_SEL(data)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}

/********** (7) W A X (B15 = 1)  **********************************************/

int HW_SetWAX1_ESC (WORD data, int ch)
{
int result;

    if ((result = HW_LoadWAX1_ESC(data,ch)) < 0) return RLOG(result);
    return RLOG(HW_PRG());
}


int HW_PRG (void)
{
int result = EHW_NONE;
WORD bak_fuentedisp = ChREG[CH].WRCO.BIT.DISP;
int disp = 0;

    // (3) WNTR
    if (ChangeWNTR) result = HW_OutWNTR(CH);

    // (4) WINT (B15 = 1)
    if (ChangeWINT1) result = HW_OutWINT1(CH);

    if (ChangeWRCO || ChangeWMM || ChangeWMC || ChangeWINT0
        || ChangeWTS || ChangeWCAT || ChangeWAX0 || ChangeWAX1)
    {
        // Limpia la memoria
        HW_ClearMem();

        if (hwREG.WRCO.BIT.DISP != WRCO_DISP_SOFT)
        {
            // Cambia a modo disparo Software
            ChREG[CH].WRCO.BIT.DISP = WRCO_DISP_SOFT;
            ChREG[CH].WRCO.BIT.RUN = 0;
//        if ((result = HW_LoadWRCO_DISP(WRCO_DISP_SOFT)) < 0) return RLOG(result);
            if ((result = HW_OutWRCO(CH)) < 0) return RLOG(result);
            // Espera el fin del procesamiento
            HW_WaitEOP();
            HW_ClearMem();
            disp = 1;
        }
        // Programa el ULTRASCOPE
        // (1) WMM: Memoria diferida
        if (ChangeWMM) result = HW_OutWMM(CH);

        // (2) WMC: Memoria Coeficientes
        if (ChangeWMC) result = HW_OutWMC(CH);

        // (4) WINT (B15 = 0)
        if (ChangeWINT0) result = HW_OutWINT0(CH);

        // (5) WTS
        if (ChangeWTS) result = HW_OutWTS(CH);

        // (6) WCAT
        if (ChangeWCAT) result = HW_OutWCAT(CH);

        // (7) WAX (B15 = 0)
        if (ChangeWAX0) result = HW_OutWAX0(CH);

        // (7) WAX (B15 = 1)
        if (ChangeWAX1) result = HW_OutWAX1(CH);

        if (disp)
        {
            // Reestablece el modo de disparo
            ChREG[CH].WRCO.BIT.DISP = bak_fuentedisp;
            if (bak_fuentedisp != WRCO_DISP_SOFT) ChREG[CH].WRCO.BIT.RUN = 1;
            else ChREG[CH].WRCO.BIT.RUN = 0;
            if ((result = HW_OutWRCO(CH)) < 0) return RLOG(result);
        }

        // (0) WRCO
        if (ChangeWRCO) result = HW_OutWRCO(CH);
    }
    return RLOG(result);
}

int HW_PRGAll (void)
{
int result;
WORD bak_fuentedisp = ChREG[CH].WRCO.BIT.DISP;

    // Cambia a modo disparo Software
    if ((result = HW_LoadWRCO_DISP(WRCO_DISP_SOFT)) < 0) return RLOG(result);
    if ((result = HW_OutWRCO(CH)) < 0) return RLOG(result);

    // Espera el fin del procesamiento
    HW_WaitEOP();

    // Programa el ULTRASCOPE

    // (0) WRCO
    result = HW_OutWRCO(CH);

    // (1) WMM: Memoria diferida
    result = HW_OutWMM(CH);

    // (2) WMC: Memoria Coeficientes
    result = HW_OutWMC(CH);

    // (3) WNTR
    result = HW_OutWNTR(CH);

    // (4) WINT (B15 = 0)
    result = HW_OutWINT0(CH);

    // (4) WINT (B15 = 1)
    result = HW_OutWINT1(CH);

    // (5) WTS
    result = HW_OutWTS(CH);

    // (6) WCAT
    result = HW_OutWCAT(CH);

    // (7) WAX (B15 = 0)
    result = HW_OutWAX0(CH);

    // (7) WAX (B15 = 1)
    result = HW_OutWAX1(CH);

    // Limpia la memoria
    HW_ClearMem();

    // Reestablece la fuente de disparo
    result = HW_LoadWRCO_DISP(bak_fuentedisp);
    result = HW_OutWRCO(CH);

    return RLOG(result);
}

int HW_STOP (void)
{
int i;

    for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.RUN = 0;
    return RLOG(HW_OutWRCO(CH));
}

int HW_START (void)
{
int i;

    if (ChREG[CH].WRCO.BIT.DISP != WRCO_DISP_SOFT)
    {
        for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i].WRCO.BIT.RUN = 0;
        return RLOG(HW_OutWRCO(CH));
    }
    return EHW_NONE;
}

void HW_ClearMem(void) {HW_SetWINT0_ZAR();}

// Tension del pulso (data) = 2000 / (105,3 + 1 - N) [N = 0..100]
int HW_SetVoltageAT (int Vat, int save)
{
int N = Vat;
//int N = round(105.3 - 2040 / (float)Vat);
//int N = round(105.3 - 2000 / (float)Vat + 1);
// Modificado 05.10.07
//int N = round(2040. / (float)Vat - 5.1);
int i, result;

    if ((N < 0) || (N > 100)) return ELOG("Error de rango, la variable pasada como parametro esta fuera de rango.",EHW_RANGO);

//Primero bajamos al minimo voltaje de la fuente.
// INC=0, UP=1, YCS=0;
    if ((result = HW_SetWAX0_FUP(1)) < 0) return RLOG(result);
    if ((result = HW_SetWAX0_FINC(1)) < 0) return RLOG(result);
    if ((result = HW_SetWAX0_FYCS(0)) < 0) return RLOG(result);

    delay(1);  // Set-up time
    for (i=0; i<100; i++)
    {
        if ((result = HW_SetWAX0_FINC(0)) < 0) return RLOG(result); //INC=0, UP=1, YCS=0;
        if ((result = HW_SetWAX0_FINC(1)) < 0) return RLOG(result); //INC=1, UP=1, YCS=0;
    }

//Ahora subimos el valor Npul
    if ((result = HW_SetWAX0_FUP(0)) < 0) return RLOG(result); //INC=1, UP=1, YCS=0;

    for (i=0; i<N; i++)
    {
        if ((result = HW_SetWAX0_FINC(0)) < 0) return RLOG(result); //INC=0, UP=1, YCS=0;
        if ((result = HW_SetWAX0_FINC(1)) < 0) return RLOG(result); //INC=0, UP=1, YCS=0;
    }

//A ver si hay que almacenar
    if (save)
    {
        if ((result = HW_SetWAX0_FUP(1)) < 0) return RLOG(result);
        if ((result = HW_SetWAX0_FINC(1)) < 0) return RLOG(result);
        if ((result = HW_SetWAX0_FYCS(1)) < 0) return RLOG(result);
	    delay(20);         //tiempo muerto
     }
     return EHW_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int HWUSC_SetConfig(void)
{
int i, result;

   hwREG = gb_hwusc_cfg.hwREG;
   for (i=0; i<HW_NUM_CHANNEL; i++) ChREG[i] = gb_hwusc_cfg.ChREG[i];
   CH = gb_hwusc_cfg.CH;
   if (!flag_open)
      gb_usc_low_frequency_system = gb_hwusc_cfg.low_frequency_system;

// VALORES INICIALES FIJOS
   for (i=0; i<HW_NUM_CHANNEL; i++)
   {
      if ((result = HW_LoadWCOW_LIGA(0,i)) < 0) return RLOG(result);
   }
   if ((result = HW_LoadWINT1_NTRZ(0)) < 0) return RLOG(result);
   if ((result = HW_LoadWINT0_MAN(1)) < 0) return RLOG(result);

   if (gb_usc_low_frequency_system == 1)
   {
      if ((result = HW_LoadWINT0_AIR(WINT0_AIR_ON)) < 0) return RLOG(result);
   }
   else
   {
      if ((result = HW_LoadWINT0_AIR(WINT0_AIR_OFF)) < 0) return RLOG(result);
   }
   return result;
}


