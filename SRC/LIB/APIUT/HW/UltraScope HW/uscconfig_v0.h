#ifndef uscconfig_v0H
#define uscconfig_v0H

#define USCCFG_v0_PARAM    '-'
#define USCCFG_v0_iCAMPO   '['
#define USCCFG_v0_fCAMPO   ']'
#define USCCFG_v0_iCFG     '('
#define USCCFG_v0_fCFG     ')'
#define USCCFG_v0_SIZE     4
#define USCCFG_v0          "USC"

#define USCVERSION_v0_SIZE    20

#define USC_v0_NUM_CHANNEL    1
#define USC_v0_NUM_GATES      2
#define USC_v0_NUM_ENCODERS   2

typedef struct TUSCInfo_v0 {
    unsigned char VelUSB;
    unsigned char NumChannel;
    unsigned char NumGates;
    unsigned char Interface;
    unsigned char OS;
    unsigned char LowBW;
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
} TUSCInfo_v0;

typedef struct TGateDLL_v0 {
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
} TGateDLL_v0;

typedef struct TChannel_v0 {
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

    float _FrecM;
    unsigned short _USCSRate;

    float _EscalaVID;
    unsigned short _acqMode;

    TGateDLL_v0 _Gate[USC_v0_NUM_GATES];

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
} TChannel_v0;

typedef struct TCommon_v0 {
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
} TCommon_v0;

long USC_LoadConfig_v0 (char *file, char *date, long filepos);

#endif

