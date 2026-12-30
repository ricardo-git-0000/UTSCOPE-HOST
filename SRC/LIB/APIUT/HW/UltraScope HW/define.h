#ifndef defineH
#define defineH

// Definidos en las propiedades delproyecto
//#define _EEPROM
//#define _USC_DEMO
//#define _USC_FULL
//#define _USC_CALGAIN
//#define _USC_AIR

#ifdef _USC_DEMO

    #define _MOD_FILTRO_RF

    #define _MOD_FILTRO_EMI

    #define _MOD_PROMEDIO

    #define _MOD_DISP_ENC

    #define _MOD_BSCAN

    #define _MOD_LNK_GATES

    #define _MOD_ANGLE_TRANS

    #define _MOD_SAVECONFIG

#elif defined(_USC_FULL)

    #define _MOD_CALGAIN_VIEW

    #define _MOD_CAT

    #define _MOD_ATTN

//    #define _MOD_PREAMP

    #define _MOD_FILTRO_RF

    #define _MOD_FILTRO_EMI

    #define _MOD_PROMEDIO

    #define _MOD_NPULSOS

    #define _MOD_DISP_ENC

    #define _MOD_BSCAN

    #define _MOD_SAVECONFIG

    #define _MOD_EXTERNAPP

    #define _MOD_CDSCAN

    #define _MOD_DISP_EXT

    #define _MOD_DISP_PRF

    #define _MOD_SAVE_ASCAN

    #define _MOD_SAVE_IMG

    #define _MOD_LNK_GATES

    #define _MOD_TRG_LEVEL

    #define _USC_GAINRF

    #define _MOD_FRECM_VAR

    #define _MOD_ANGLE_TRANS

    #define _MOD_GATE_MIN

    #define _MOD_FACTOR_COMP

    #define _MOD_VIDEO

    #define _MOD_VEL_CAL

    #define _MOD_ENCODER_Y

//    #define _MOD_PRF

#endif

// Interface USB, si no se define el interface es PC104
#define _USC_USB

#endif
