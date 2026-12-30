#ifndef hwreg_v1H
#define hwreg_v1H

#include "hwdef.h"
#include "hwusc_config.h"
#include "tad.h"

#define MASC_RUN     0x8000
#define MASC_ERDSP  0x0400
#define MASC_HTRG   0x0080

// Direccion Registros de escritura.
#define adWRCO      0
#define adWMM       1
#define adWMC       2
#define adWNTR      3
#define adWINT      4
#define adWTS       5
#define adWCAT      6
#define adWAX       7

// Direccion Registros de lectura.
#define adRDPE      0
#define adRDPK      1
#define adRNDAT     2
#define adRDPM      3
#define adRNMU      4
#define adRDTRZ     5
#define adRIDN      6
#define adRDENC     7

extern TCh ChREG[HW_NUM_CHANNEL];
extern TCh hwREG;
extern WORD CH;

extern int ChangeWRCO;
extern int ChangeWMM;
extern int ChangeWMC;
extern int ChangeWNTR;
extern int ChangeWINT0;
extern int ChangeWINT1;
extern int ChangeWTS;
extern int ChangeWCAT;
extern int ChangeWAX0;
extern int ChangeWAX1;

extern int gb_usc_low_frequency_system;

#endif


