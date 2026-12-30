//---------------------------------------------------------------------------

#ifndef usccalgainH
#define usccalgainH

#include "tad.h"

//---------------------------------------------------------------------------

#define NUM_CURVA_GAIN    100*10
#define MAX_GAIN_AMP      48
#define GAIN_HIGH         12
typedef struct T_CalGainEEPROM
{
    BYTE ok;
    BYTE GainAD;
    float tg;
    BYTE curva[NUM_CURVA_GAIN];
} T_CalGainEEPROM;

typedef struct T_CurvaGain {
    BYTE high;
    BYTE da;
    float gainCAT;
    float factor;
} T_CurvaGain;

typedef struct TCalGain
{
    BYTE ok;
    BYTE GainAD;
    float tg;
    T_CurvaGain curva[NUM_CURVA_GAIN];

    void EEPROM (T_CalGainEEPROM eep);
    void Ini(void);
    void Set10 (BYTE g);
    void Set40 (BYTE g);
    void Set49 (BYTE g);
    void Set60 (void);
    void SetMaxAD(BYTE g);
    BYTE Get (int i, float *factor, float *cat, BYTE *high);
    int GetMaxAmp (float *factor, float *cat, BYTE *high);
} TCalGain;

#endif
