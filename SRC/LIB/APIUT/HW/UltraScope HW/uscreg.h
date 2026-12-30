#ifndef uscregH
#define uscregH

#include "uscdef.h"
#include "usccalgain.h"
#include "uscconfig.h"
#include "usceeprom.h"

#ifdef _CRITICAL_SECTION
    #include <syncobjs.hpp>
#endif

#define _USC_VERSION_DLL "2.16.194.0 24/03/2014"
#define USCVERSION_SIZE   21

#define USC_APUL_20V  5
#define USC_APUL_30V  38
#define USC_APUL_50V  64
#define USC_APUL_75V  77
#define USC_APUL_100V 84
#define USC_APUL_125V 88
#define USC_APUL_150V 91
#define USC_APUL_200V 94
#define USC_APUL_250V 96
#define USC_APUL_300V 97
#define USC_APUL_350V 98
#define USC_APUL_400V 99
#define USC_APUL_NMAX 12

#define USC_MAX_Samplingfrequency_LF 20. // MHz
#define USC_MAX_Samplingfrequency_ST 80. // MHz

#define USC_MAX_RFFilterFrequency_LF   3000. // KHz
#define USC_MAX_RFFilterFrequency_ST   40000. // KHz

#define USC_MIN_PulseAmplitude_LF 10
#define USC_MIN_PulseAmplitude_ST 50

#define USC_MIN_TransducerFrequency_LF   10.  // KHz
#define USC_MIN_TransducerFrequency_ST   300. // KHz

#define USC_MAX_TransducerFrequency_LF   3000.  // KHz
#define USC_MAX_TransducerFrequency_ST   30000. // KHz

#define USC_FIRMWARE_FILE "usc.bit"
#define USC_GAIN_FILE "USC.GAN"

//#define USC_NUM_CHANNEL    1
//#define USC_NUM_GATES      2
//#define USC_NUM_ENCODERS   2
#define USC_SIZE_BITS_DATA_ACQ  10
#define USC_MASC_HTRG   0x0080
#define USC_MASC_ERWR   0x1000
#define USC_MASC_MEMVA  0x4000

#define USC_WRCO_DISP_SOFT      0
#define USC_WRCO_DISP_TRGX      1
#define USC_WRCO_DISP_PRF       3

#define INI_TrigLevelTimeout    6550 // 탎
#define INI_TrigLevelEnable     0 // Disable
#define INI_TrigLevel           0 // %
#define INI_AscanEnable         1 // Enable
#define INI_PRF                 1000 // Hz
#define INI_TrigSource          0 // Software
#define INI_PulserEnable        0 // Disable
#define INI_AcqMode             1 // RF
#define INI_OffsetPar           0
#define INI_OffsetImpar         0
#define INI_Attenuator          0 // Disable
#define INI_Receive             0 // pulse-echo
#define INI_Gain                20 // dB
#define INI_AcqTime             100 // 탎
#define INI_ReductionFactor     1
#define INI_SamplingFreq        1
#define INI_Delay               0 // 탎
#define INI_PulseWidth          100 // ns
#define INI_PulsesNum           1
#define INI_EMIFilterEnable     0 // Disable
#define INI_RFFilterEnable      0 // Disable
#define INI_RFLowFreq           0 // KHz
//#define INI_RFHighFreq          USC_MAX_RF_FREC
#define INI_StartGate           0 // 탎
#define INI_EndGate             50 // 탎
#define INI_ThrGate             10 // %
#define INI_TypeGate            1 // Maximo
#define INI_TransducerFreq      1000 // KHz
#define INI_EMIFilterNum        3
#define INI_GainRFEnable        0 // Disable
#define INI_AverageEnable       0 // Disable
#define INI_AverageNum          3
#define INI_MotorDCEnable       0 // Disable
#define INI_MotorPAPEnable      0 // Disable
#define INI_MotorPAPDir         0
#define INI_MotorDCDir          0
#define INI_MotorDCSpeed        0 // %
#define INI_MotorNPAP           0 // pasos
#define INI_PulseAmplitude      4 // 100 V
#define INI_EncoderConfig       10 // 10 pasos
#define INI_SamplesNumMAX       0 // Disable
#define INI_AscanNum            0 // Disable
//#define INI_DelayHighResolution 1 // Alta resolucion 25 ns
#define INI_DelayHighResolution 0 // Baja resolucion 100 ns
#define INI_PRFSave             0 // Modo seguro, no se almacenan Ascan
#define INI_Channel             0
#define INI_PreAmpPWR           0 // Disable
#define INI_Air                 0 // NO Air
#define INI_FuenteOff           1 // No se apaga
#define INI_Reject              0 // %
#define INI_LinkedGate          0 // Disable
#define INI_CATEnable           0 // Disable
#define INI_GateEnable          0 // Disable


#define LED_OFF 0xC0
#define LED_VERDE 0x40
#define LED_ROJO 0x80

#define USC_SIZE_HEADER 			14

//PARA UTILIZAR CON BORLANDC 3.1 EN MS-DOS:

#define NFIL 62      // Orden del filtro FIR, n� coefs=NFIL+1
#define NBITCOE 10   // Numero bits coeficientes

#define CLOCK_SYS   .025
#define FIFO_SYS   4000

#define USC_SIZE_MEM    20*1024*1024
#define NMUESTRAS_MAS   10

#define USC_AMP_MAX_VID 1023.

#define USC_AMP_MAX_RF 511.
#define USC_AMP_MIN_RF -511.

#define USC_MAX_ADQMODE 4
#define USC_ADQMODE_VID 0
#define USC_ADQMODE_RF  1
#define USC_ADQMODE_TST 2
#define USC_ADQMODE_CAL 3
#define USC_ADQMODE_VIDFULL 4

#define USC_MIN_RF_FREC         0   // MHz
#define USC_FREC_MUESTREO_LIM   20. // MHz

#define USC_MIN_WPULSE       40.
#define USC_MAX_APULSE         400

#define USC_MIN_NPULSES            1
#define USC_MAX_NPULSES            64

#define USC_MIN_NAVR              2
#define USC_MAX_NAVR              32

#define USC_HW_NEMI               3
#define USC_MIN_NEMI               2
#define USC_MAX_NEMI               3

#define USC_MIN_REJECT              0   // %
#define USC_MAX_REJECT              100 // %

#define USC_MIN_FACTOR_R         1
#define USC_MAX_FACTOR_R         128

#define USC_MIN_NCAT               1
#define USC_MAX_NCAT               512

#define USC_MIN_ICAT               1
#define USC_MAX_ICAT               16

#define USC_MIN_T_NDISPARO          0
#define USC_MAX_T_NDISPARO          1638

#define USC_USC_MIN_T_PRF               0
#define USC_MAX_T_PRF               65535
#define USC_MIN_PRF               100
#define USC_MAX_PRF               20000

#define USC_MIN_GAIN           0
#define USC_MAX_GAIN           80

#define USC_MIN_TADQ                0
#define USC_MAX_TADQ                6400
//#define MAX_TADQ                1600

#define USC_MIN_DELAY               0
#define USC_MAX_DELAY_100               6400
#define USC_MAX_DELAY_25               1600

#define USC_MIN_SRATE    1
#define USC_MAX_SRATE     16

#define USC_MIN_ENCODER             -8192
#define USC_MAX_ENCODER             8191

#define USC_MAX_NMU_ASCAN         65000 * 2
#define USC_STX_ASCAN               2
#define USC_ETX_ASCAN               15


/*********************************************************
		 FICHEROS A INCLUIR
*********************************************************/

/*********************************************************
		 MACROS Y CONSTANTES
*********************************************************/

/*********************************************************
		 TIPOS DE DATOS
*********************************************************/
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
unsigned int GetNumDatosTrama (void);

typedef struct TData {
    int ad;
    unsigned long nmu;
    float t;
    float a;
} TData;

typedef struct TCalc {
    int thr_detect_VID;
    int thr_detect_RF;
    int thr_calc;
    TData data_detect;
    TData data_calc;
    WORD enable;
    WORD found;
} TCalc;

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
WORD USC_GetTrama_PES (short *trama, unsigned int ndat);
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int USC_DecoBuffer (short *trama, unsigned long ndat);

int USC_GetFirmwareSize (char *path);

int USC_OpenThread (char *path, int *firmware_progress, char *status_load_firmware, bool rd_eeprom);


extern TUSCInfo USCInfo;
extern BYTE USCInfo_gate_linked;
extern BYTE USCInfo_gate_min;
extern TUSC_EEPROM gb_usc_eeprom;
extern TCalGain CalGain[USC_NUM_CHANNEL];

extern TChannel Ch[USC_NUM_CHANNEL];
extern TChannel USC;
extern TCommon COM;
extern TCalc CALC[USC_NUM_CHANNEL];
extern int usc_gb_no_hw;
//extern int flag_open;

extern int gb_acq_mode_ant;
extern int gb_usc_rf_filter_limit_low;

#endif

