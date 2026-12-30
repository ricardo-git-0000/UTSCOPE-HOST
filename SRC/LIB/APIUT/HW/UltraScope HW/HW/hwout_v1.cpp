#include "hwdef.h"
/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/
#include "hw_v1.h"
#include "hwreg_v1.h"
#include "errhw.h"
#include "log.h"

/*******************************************************************************
*******************************************************************************/

/********** (0) W R C O ---> Registro de Control. *****************************/

int HW_OutWRCO (int ch)
{
int result;

    if ((result = io_outport(adWRCO, ChREG[ch].WRCO.WORD)) < 0) return RLOG(result);
    hwREG.WRCO = ChREG[ch].WRCO; ChangeWRCO = 0;
    return EHW_NONE;
}

/********** (1) W M M ---> Memoria de Programacion Diferida. ******************/

int HW_OutWMM (int ch)
{
int result;

    io_inport(adRIDN);
#ifdef _WINNT__
    for (int i=0; i<NUM_REG_DIF; i++)
        for (int j=0; j<NUM_REG_DIF; j++)
            hwREG.WMM.CH[j] = ChREG[ch].WMM.CH[j];
    io_outportbuf(adWMM, NUM_REG_DIF * HW_NUM_CHANNEL, (unsigned short *)&ChREG[ch].WMM);}
#else
    for (int j=0; j<NUM_REG_DIF; j++)
    {
        if ((result = io_outport(adWMM, (unsigned short)ChREG[ch].WMM.MEM[j])) < 0)
            return RLOG(result);
        hwREG.WMM.MEM[j] = ChREG[ch].WMM.MEM[j];
    }
//  outportBloque(adWMM, (unsigned short *)&WMM, NUM_REG_DIF * HW_NUM_CHANNEL);}
#endif
    ChangeWMM = 0;
    return EHW_NONE;
}

/********** (2) W M C ---> Programacion de coeficientes de filtros. ***********/

int HW_OutWMC (int ch)
{
int i, result;

    // Inicializa la carga de coeficientes.
    ChREG[ch].WAX1.BIT.B15_1 = 1;
    ChREG[ch].WAX1.BIT.INIK = 1;
    if ((result = io_outport(adWAX, ChREG[ch].WAX1.WORD)) < 0) return RLOG(result);
    ChREG[ch].WAX1.BIT.INIK = 0;

    // Carga de coeficientes.
    for (i=0; i<NUM_MC; i++)
    {
        if ((result = io_outport(adWMC, ChREG[ch].WMC[i])) < 0) return RLOG(result);
        hwREG.WMC[i] = ChREG[ch].WMC[i];
    }
    ChangeWMC = 0;
    return EHW_NONE;
}

/********** (3) W N T R ---> Numero de trazas a adquirir. *********************/

int HW_OutWNTR (int ch)
{
int result;
WORD aux;

    if (ChREG[ch].WNTR > 1) aux = (WORD)(ChREG[ch].WNTR - 1);
    else aux = 1;
    if ((result = io_outport(adWNTR, aux)) < 0) return RLOG(result);
    hwREG.WNTR = ChREG[ch].WNTR; ChangeWNTR = 0;
    return EHW_NONE;
}

/********** (4) W I N T (B15 = 0) ---> W U M B. *******************************/

int HW_OutWINT0 (int ch)
{
int result;

    ChREG[ch].WINT0.BIT.B15_0 = 0;
//    ChREG[ch].WINT0.WORD = 0;
    if ((result = io_outport(adWINT, ChREG[ch].WINT0.WORD)) < 0)
        return RLOG(result);
    hwREG.WINT0.WORD = ChREG[ch].WINT0.WORD; ChangeWINT0 = 0;
    return EHW_NONE;
}

/********** (4) W I N T (B15 = 1) ---> W E N C. *******************************/

int HW_OutWINT1 (int ch)
{
int result;

    ChREG[ch].WINT1.BIT.B15_1 = 1;
    if ((result = io_outport(adWINT, ChREG[ch].WINT1.WORD)) < 0)
        return RLOG(result);
    hwREG.WINT1.WORD = ChREG[ch].WINT1.WORD; ChangeWINT1 = 0;
    return EHW_NONE;
}

/********** (5) W T S *********************************************************/

int HW_OutWTS (int ch)
{
int result;

    if ((result = io_outport(adWTS, ChREG[ch].WTS.WORD)) < 0)
        return RLOG(result);
    hwREG.WTS.WORD = ChREG[ch].WTS.WORD; ChangeWTS = 0;
    return EHW_NONE;
}

/********** (6) W C A T *******************************************************/

int HW_OutWCAT (int ch)
{
int result;

    io_inport(adRIDN);
    for (int i=0; i<NUM_CAT; i++)
    {
        if ((result = io_outport(adWCAT, ChREG[ch].WCAT.WORD[i])) < 0) return RLOG(result);
        hwREG.WCAT.WORD[i] = ChREG[ch].WCAT.WORD[i];
    }
    ChangeWCAT = 0;
    return EHW_NONE;
}

/********** (7) W A X (B15 = 0) ---> WAXY. ************************************/

int HW_OutWAX0 (int ch)
{
int result;

    ChREG[ch].WAX0.BIT.B15_0 = 0;
//    ChREG[ch].WAX0.WORD = 0;
    if ((result = io_outport(adWAX, ChREG[ch].WAX0.WORD)) < 0)
        return RLOG(result);
    hwREG.WAX0.WORD = ChREG[ch].WAX0.WORD; ChangeWAX0 = 0;
    return EHW_NONE;
}

/********** (7) W A X (B15 = 1) ***********************************************/

int HW_OutWAX1 (int ch)
{
int result;

    ChREG[ch].WAX1.BIT.B15_1 = 1;
    if ((result = io_outport(adWAX, ChREG[ch].WAX1.WORD)) < 0)
        return RLOG(result);
    hwREG.WAX1.WORD = ChREG[ch].WAX1.WORD; ChangeWAX1 = 0;
    return EHW_NONE;
}


