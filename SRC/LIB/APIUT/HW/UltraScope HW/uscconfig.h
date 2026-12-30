#ifndef uscconfigH
#define uscconfigH

#include "usccalgain.h"
#include "usceeprom.h"

#define USCCFG_iCAMPO          '['
#define USCCFG_fCAMPO          ']'
#define USCCFG_iCFG            '('
#define USCCFG_fCFG            ')'
#define USCCFG_SIZE            3
#define USCCFG                 "USC"
#define USCCFG_EEP_SIZE        3
#define USCCFG_EEP             "EEP"
#define USCCFG_VERSION         "0000000000000002"
#define USCCFG_VERSION_SIZE    16
#define USCCFG_SW_VERSION_SIZE 25
#define USCCFG_SIZE_DATE       20

#define USC_NUM_CHANNEL    1
#define USC_NUM_GATES      2
#define USC_NUM_ENCODERS   2

typedef struct TUSCInfo {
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
} TUSCInfo;

typedef struct TGateDLL {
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
} TGateDLL;

typedef struct TChannel {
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

   TGateDLL _Gate[USC_NUM_GATES];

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
} TChannel;

typedef struct TCommon {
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
} TCommon;

typedef struct TUSC_ConfigData {
   TUSCInfo USCInfo;
   TChannel USC;
//   TChannel Ch[USC_NUM_CHANNEL];
   TCommon COM;
   TCalGain CalGain;
   TUSC_EEPROM eeprom;
} TUSC_ConfigData;

extern TUSC_ConfigData gb_usc_cfg;

void USC_ClearConfigData (void);

#endif

