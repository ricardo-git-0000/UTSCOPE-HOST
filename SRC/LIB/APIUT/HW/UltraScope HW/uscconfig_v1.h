#ifndef uscconfig_v1H
#define uscconfig_v1H

#include "usccalgain.h"
#include "usceeprom.h"

#define USCCFG_v1_iCAMPO          '['
#define USCCFG_v1_fCAMPO          ']'
#define USCCFG_v1_iCFG            '('
#define USCCFG_v1_fCFG            ')'
#define USCCFG_v1_SIZE            3
#define USCCFG_v1                 "USC"
#define USCCFG_v1_EEP_SIZE        3
#define USCCFG_v1_EEP             "EEP"
#define USCCFG_v1_VERSION         "0000000000000001"
#define USCCFG_v1_VERSION_SIZE    16
#define USCCFG_v1_SW_VERSION_SIZE 25
#define USCCFG_v1_SIZE_DATE       20

#define USC_NUM_CHANNEL    1
#define USC_NUM_GATES      2
#define USC_NUM_ENCODERS   2

typedef struct TUSCInfo_v1 {
    unsigned char VelUSB;
    unsigned char NumChannel;
    unsigned char NumGates;
    unsigned char Interface;
    unsigned char OS;
    unsigned char NBits;
    unsigned char CriticalSection;
    unsigned char CodeDLL;
    unsigned char n_pulses;
    unsigned char emi_filter;
    unsigned char average;
    unsigned char cat;
    unsigned char sampling_frequency;
    unsigned char encoder_trigger;
    unsigned char external_trigger;
    unsigned char prf_trigger;
    unsigned char trigger_level;
    unsigned char factor_comp;
    unsigned char video;
    unsigned char encoder_y;
    char VersionDLL[255];
    char VersionUSBDLL[255];
    char SpeedUSBDLL[255];
    char NameBIT[255];
    char FPGABIT[255];
    char DateBIT[255];
    char TimeBIT[255];
} TUSCInfo_v1;

typedef struct TGateDLL_v1 {
    float TIni; // microsec
    float TFin;
    unsigned short NMIni;
    unsigned short NMFin;
    float Apk_App;
    int Umbral;
    unsigned short Tipo;      // true : maximo; false: minimo
    unsigned short Enable;
    unsigned short peak;
    short Apk;              //amplitud pico ventanas
    unsigned short NMpk;              //tiempo pico ventanas
    float Tpk;              //tiempo pico ventanas
} TGateDLL_v1;

typedef struct TChannel_v1 {
    float _Delay;    // ms
    unsigned short _GainRF;
    float _TAdq;     // µs
    unsigned long _USCNMu;
	float _Ganancia;
    float _GananciaCAT;
    float _FactorGAN;

    unsigned short _Frec_P;    // MHz
    unsigned short _Frec_B;    // MHz
    unsigned short _Frec_A;    // MHz

    unsigned short _USCSRate;

    float _EscalaVID;
    unsigned short _acqMode;

    TGateDLL_v1 _Gate[USC_NUM_GATES];

    unsigned short _FiltroRF;

    unsigned short _FiltroEMI;
    unsigned short _FiltroEMIHW;
    unsigned short _FiltroEMISW;
    unsigned short _NFiltroEMI;

    unsigned short _Promedio;
    unsigned short _NPromedio;

    unsigned int _NumDatos;
    int _Reject;
    unsigned short _PES;
    unsigned short _GateEnlaza_NMuIni;
    long _EncoderAScanX;
    long _EncoderAScanY;
    unsigned short _AScan_Count;
    short *_AScan;
    int _DataUpdate;
} TChannel_v1;

typedef struct TCommon_v1 {
    int _USCOpen;
    float USC_GainRFdB;
    float _GainRFdB;
    unsigned short _AScanCounter;
    int _IniAScanCounter;
    unsigned long _AScanPerdidas;
    int _Multicanal;
    unsigned short _NumDatosAScan;
    int _AmpP;
    int USC_AmpP;
    int _SignENCX;
    int _SignENCY;
} TCommon_v1;

typedef struct T_CurvaGain_v1 {
    BYTE high;
    BYTE da;
    float gainCAT;
    float factor;
} T_CurvaGain_v1;

typedef struct TCalGain_v1
{
    BYTE ok;
    BYTE GainAD;
    float tg;
    T_CurvaGain_v1 curva[NUM_CURVA_GAIN];
//
//    void EEPROM (T_CalGainEEPROM eep);
//    void Ini(void);
//    void Set10 (BYTE g);
//    void Set40 (BYTE g);
//    void Set49 (BYTE g);
//    void Set60 (void);
//    void SetMaxAD(BYTE g);
//    BYTE Get (int i, float *factor, float *cat, BYTE *high);
//    int GetMaxAmp (float *factor, float *cat, BYTE *high);
} TCalGain_v1;

typedef struct TUSC_EEPROM_v1 {
   bool ok;
   unsigned short n_data;
   vector<unsigned char> data;
} TUSC_EEPROM_v1;

typedef struct TUSC_ConfigData_v1 {
   TUSCInfo_v1 USCInfo;
   TChannel_v1 USC;
   TChannel_v1 Ch[USC_NUM_CHANNEL];
   TCommon_v1 COM;
   TCalGain_v1 CalGain[USC_NUM_CHANNEL];
   TUSC_EEPROM_v1 eeprom;
} TUSC_ConfigData_v1;

extern TUSC_ConfigData_v1 gb_usc_cfg_v1;
long USC_LoadConfig_v1 (char *file, int *id_version, long file_position);
long USC_SaveConfig_v1 (char *file, long file_position);

#endif

