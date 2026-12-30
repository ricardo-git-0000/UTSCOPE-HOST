#ifndef hwusc_config_v0H
#define hwusc_config_v0H

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define HWCFG_v0_PARAM     '-'
#define HWCFG_v0_iCAMPO    '['
#define HWCFG_v0_fCAMPO    ']'
#define HWCFG_v0_iCFG      '('
#define HWCFG_v0_fCFG      ')'
#define HWCFG_v0_SIZE      3
#define HWCFG_v0           "HW"
#define HWCFG_v0_SIZE_DATE 20

// Numero de canales.
#define HW_v0_NUM_CHANNEL  1

// Numero de registros de decodificacion diferida.
#define NUM_v0_REG_DIF     20

/* (0) WRCO: Registro de Control.                                             */
typedef union rgWRCO_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short SCH   :3; /* Bit[0:2]: Selecciona el canal activo.     */
        unsigned short TR    :1; /* Bit[3]: Transmision / Pulso-Eco:
                                     0 -> Pulso-Eco,
                                     1 -> Transmision.                        */
        unsigned short HPUL  :1; /* Bit[4]: Habilita/Bolquea disparo del pulser:
                                     0 -> Dehabilita disparo del pulser
                                     1 -> Habilita disparo del pulser.        */
        unsigned short HIGAN :1; /* Bit[5]: Alta ganancia amplificador:
                                     0 -> +0 dB,
                                     1 -> +12 dB.                             */
        unsigned short RONDA :1; /* Bit[6]: Realiza el disparo automático de
                                     los canales (ronda de canales):
                                     0 -> Disparo RONDA deshabilitado,
                                     1 -> Disparo RONDA habilitado.           */
        unsigned short EMI   :1; /* Bit[7]: Filtro EMI:
                                     0 -> Filtro EMI deshabilitado,
                                     1 -> Filtro EMI habilitado.              */
        unsigned short EMI2  :1; /* Bit[8]: Modo del Encoder:
                                     0 -> Modo relativo, disparos en un
                                          sentido de giro,
                                     1 -> Modo absoluto, disparos en ambos
                                          sentidos de giro.                   */
        unsigned short NIVEL :1; /* Bit[9]: Iicia la adquisición:
                                     0 -> Automático,
                                     1 -> Por nivel.                          */
        unsigned short MODO  :2; /* Bit[10:11]: Modo de adquisicion:
                                     0 -> VIDEO,
                                     1 -> RF,
                                     2 -> TEST,
                                     3 -> CAL (RF con muestreo simultáneo
                                          de los A/Ds).                       */
        unsigned short DISP  :2; /* Bit[12:13]: Fuente de disparo:
                                     0 -> Software,
                                     1 -> Externo,
                                     2 -> Encoder,
                                     3 -> PRF Manual.                         */
        unsigned short ASCAN :1; /* Bit[14]: Almacenamiento A-scan en RAMTRZ:
                                     0 -> No almacena el A-Scan,
                                     1 -> Almacena el A-Scan.                 */
        unsigned short RUN   :1; /* Bit[15]: Inicio / Fin del cliclo CAPS:
                                     0 -> Se aborta el ciclo actual.
                                     1 -> inicia un nuevo ciclo CAP.          */
    } BIT;
} rgWRCO_v0;

#define HW_v0_MAX_WRCO_RUN     1
#define HW_v0_MAX_WRCO_ASCAN   1
#define HW_v0_MAX_WRCO_DISP    3
#define HW_v0_MAX_WRCO_MODO    3
#define HW_v0_MAX_WRCO_NIVEL   1
#define HW_v0_MAX_WRCO_EMI2    1
#define HW_v0_MAX_WRCO_EMI     1
#define HW_v0_MAX_WRCO_RONDA   1
#define HW_v0_MAX_WRCO_HIGAN   1
#define HW_v0_MAX_WRCO_HPUL    1
#define HW_v0_MAX_WRCO_TR      1
#define HW_v0_MAX_WRCO_SCH     7

#define WRCO_v0_DISP_SOFT      0
#define WRCO_v0_DISP_TRGX      1
#define WRCO_v0_DISP_ENCOD     2
#define WRCO_v0_DISP_PRF       3

#define WRCO_v0_MODO_VIDEO     0
#define WRCO_v0_MODO_RF        1
#define WRCO_v0_MODO_TEST      2
#define WRCO_v0_MODO_CAL       3

#define WRCO_v0_TR_TX          1
#define WRCO_v0_TR_PE          0

/* (1.00) WGAN: Programacion de la Ganancia del Amplificador.                 */
typedef union rgWGAN_v0 {
    unsigned short WORD;        /* WORD Access                                */
    struct {                    /* BIT  Access                                */
        unsigned short NPUL :2; /* Bit[0:1]: Reservados                       */
        unsigned short NOP  :5; /* Bit[2:6]: Reservados                       */
        unsigned short ATEN :1; /* Bit[7]: Atenuador
                                    0 -> - 0 dB
                                    1 -> - 20 dB                              */
        unsigned short GAIN :8; /* Bit[8:15]: Ganancia
                                    0 -> 0 dB
                                    0xFF -> 48 dB                             */
    } BIT;
} rgWGAN_v0;

#define HW_v0_MAX_WGAN_GAIN    255
#define HW_v0_MAX_WGAN_ATEN    1
#define HW_v0_MAX_WGAN_NPUL    3

/* (1.03) WNCAT: Programacion de la Curva CAT.                                */
typedef union rgWNCAT_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short NCAT  :9; /* Bit[0:8]: Numero de Puntos CAT (0..511).  */
        unsigned short NOP   :2; /* Bit[9:10]: Reservado.                     */
        unsigned short ENCAT :1; /* Bit[11]: Habilita Funcion CAT.            */
        unsigned short ICAT  :4; /* Bit[12:15]: Intervalo entre Puntos CAT.
                                     Intervalo = (ICAT+1)*100 ns
                                                0 <= ICAT <= 15               */
    } BIT;
} rgWNCAT_v0;

#define HW_v0_MAX_WNCAT_ICAT    15
#define HW_v0_MAX_WNCAT_ENCAT   1
#define HW_v0_MAX_WNCAT_NCAT    511

/* (1.11) WNSUM: Numero de muestras a promediadar REDU_SUM.                 */
typedef union rgWNSUM_v0 {
    unsigned short WORD;        /* WORD Access                                */
    struct {                    /* BIT  Access                                */
        unsigned short N   :3;  /* Bit[0:2]: (n) 2^n: Numero de muestras a
                                        promediar con REDU_SUM (para DSR)     */
        unsigned short NOP :13; /* Bit[3:15]: Reservado.                      */
    } BIT;
} rgWNSUM_v0;

#define HW_v0_MAX_WNCAT_ICAT    15
#define HW_v0_MAX_WNCAT_ENCAT   1
#define HW_v0_MAX_WNCAT_NCAT    511

/* (1.12) WOFF: Control de Offset.                                            */
typedef union rgWOFF_v0 {
    unsigned short WORD; /* WORD Access                                       */
    struct {             /* BIT  Access                                       */
        short IMPAR :8;  /* Bit[0:7]: Offset Muestras impares.                */
        short PAR   :8;  /* Bit[8:15]: Offset Muestras pares.                 */
    } BIT;
} rgWOFF_v0;

#define HW_v0_MIN_WOFF_PAR     -128
#define HW_v0_MAX_WOFF_PAR     127
#define HW_v0_MIN_WOFF_IMPAR   -128
#define HW_v0_MAX_WOFF_IMPAR   127

/* (1.13) WCOW: Control de Ventanas.                                          */
typedef union rgWCOW_v0 {
    unsigned short WORD;          /* WORD Access                              */
    struct {                      /* BIT  Access                              */
        unsigned short UMB   :10; /* Bit[0:9]: Umbral Validacion.             */
        unsigned short NOP   :2;  /* Bit[10,11]: Reservado.                   */
        unsigned short TIPO1 :1;  /* Bit[12]: Tipo de la Ventana 1.
                                      0 -> Minimo
                                      1 -> Maximo                             */
        unsigned short TIPO2 :1;  /* Bit[13]: Tipo de la Ventana 2.
                                      0 -> Minimo
                                      1 -> Maximo                             */
        unsigned short TIPO3 :1;  /* Bit[14]: Tipo de la Ventana 3.
                                      0 -> Minimo
                                      1 -> Maximo                             */
        unsigned short LIGA  :1;  /* Bit[15]: Habilita la Funcion de Ligado
                                      de Ventanas.                            */
    } BIT;
} rgWCOW_v0;

#define HW_v0_MAX_WCOW_UMB     1023
#define HW_v0_MAX_WCOW_TIPO1   1
#define HW_v0_MAX_WCOW_TIPO2   1
#define HW_v0_MAX_WCOW_TIPO3   1
#define HW_v0_MAX_WCOW_LIGA    1

#define TIPO_v0_MIN 0
#define TIPO_v0_MAX 1

/* (1.14) WPUL: Programacion del Pulso de Alta Tension.                      */
typedef union rgWPUL_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short TPUL :12; /* Bit[0:11]: Ancho de pulso:
                                    tiempo = TPUL * 6.26                      */
        unsigned short NPUL :4;  /* Bit[12:15]: Numero de Pulsos.             */
    } BIT;
} rgWPUL_v0;
//#ifdef _HW_v0_AIR
    #define HW_v0_MAX_WPUL_TPUL    4095 // 25,6 us
//#else
//    #define HW_v0_MAX_WPUL_TPUL    320 // 2 us
//#endif
#define HW_v0_MIN_WPUL_TPUL    4
#define HW_v0_MAX_WPUL_NPUL    15

/* (1.16) WUW1: Alarma Umbral Ventana 1.                                      */
typedef union rgWUW1_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short UMB  :10; /* Bit[0:9]: Umbral de Alarma.               */
        unsigned short NOP  :4;  /* Bit[10:13]: Reservado.                    */
        unsigned short TIPO :1;  /* Bit[14]: Tipo de la Ventana.
                                     0 -> Alarma cuando NO supera el umbral.
                                     1 -> Alarma cuando supera el umbral.     */
        unsigned short EN   :1;  /* Bit[15]: Habilita la Alarma.
                                     0 -> Alarma Deshabilitada
                                     1 -> Alarma Habilitada.                  */
    } BIT;
} rgWUW1_v0;

#define HW_v0_MAX_WUW1_UMB     1023
#define HW_v0_MAX_WUW1_TIPO    1
#define HW_v0_MAX_WUW1_EN      1

/* (1.17) WUW1: Alarma Umbral Ventana 1.                                      */
typedef union rgWUW2_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short UMB  :10; /* Bit[0:9]: Umbral de Alarma.               */
        unsigned short NOP  :4;  /* Bit[10:13]: Reservado.                    */
        unsigned short TIPO :1;  /* Bit[14]: Tipo de la Ventana.
                                     0 -> Alarma cuando NO supera el umbral.
                                     1 -> Alarma cuando supera el umbral.     */
        unsigned short EN   :1;  /* Bit[15]: Habilita la Alarma.
                                     0 -> Alarma Deshabilitada
                                     1 -> Alarma Habilitada.                  */
    } BIT;
} rgWUW2_v0;

#define HW_v0_MAX_WUW2_UMB     1023
#define HW_v0_MAX_WUW2_TIPO    1
#define HW_v0_MAX_WUW2_EN      1

/* (1.18) WUW3: Alarma Umbral Ventana 3.                                      */
typedef union rgWUW3_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short UMB  :10; /* Bit[0:9]: Umbral de Alarma.               */
        unsigned short NOP  :4;  /* Bit[10:13]: Reservado.                    */
        unsigned short TIPO :1;  /* Bit[14]: Tipo de la Ventana.
                                     0 -> Alarma cuando NO supera el umbral.
                                     1 -> Alarma cuando supera el umbral.     */
        unsigned short EN   :1;  /* Bit[15]: Habilita la Alarma.
                                     0 -> Alarma Deshabilitada
                                     1 -> Alarma Habilitada.                  */
    } BIT;
} rgWUW3_v0;

#define HW_v0_MAX_WUW3_UMB     1023
#define HW_v0_MAX_WUW3_TIPO    1
#define HW_v0_MAX_WUW3_EN      1

/* (1.19) WMOT: Programacion de motores.                                      */
typedef union rgWMOT_v0 {
    unsigned short WORD;          /* WORD Access                              */
    struct {                      /* BIT  Access                              */
        unsigned short MVELDC :8; /* Bit[0:7]: Velocidad Motor DC
                                      1    -> 0%
                                      0xFF -> 100%                            */
        unsigned short NPAP   :8; /* Bit[8:15]: Numero de pasos del motor PAP.*/
    } BIT;
} rgWMOT_v0;
#define HW_v0_MAX_WMOT_MVELDC  255
#define HW_v0_MAX_WMOT_NPAP    255

/* (2) WMC: Programacion de coeficientes de filtros.                          */
#define NUM_v0_MC 32
typedef unsigned short rgWMC_v0[NUM_v0_MC];

/* (3) WNTR: Carga numero de trazas a adquirir si bit NTRZ=1 (WENC.13).       */
typedef unsigned short rgWNTR_v0;

#define HW_v0_MIN_WNTR         0
#define HW_v0_MAX_WNTR         0xFFFF

/* (4) WINT0: (B15 = 0) ---> WUMB.                                            */
typedef union rgWINT0_v0 {
    unsigned short WORD;         /* WORD Access                               */
    struct {                     /* BIT  Access                               */
        unsigned short UMB   :8; /* Bit[0:7]: Umbral para disparo por nivel:
                                     0   -> 0 %,
                                     255 -> 100 %                             */
        unsigned short ZAR   :1; /* Bit[8]: Reset punteros de acceso a la
                                     memoria                                  */
        unsigned short AIR   :1; /* Bit[9]: Reduce frecuencias muestreo y
                                     pulser para operación en aire.
                                     0 -> Operacion normal,
                                     1 -> Operacion en aire.                  */
        unsigned short MAN   :1; /* Bit[10]: Visualizacion segura
                                     0 -> Guarda tramas en memoria en PRF,
                                     1 -> V. segura no guarda tramas en PRF.  */
        unsigned short HPROT :1; /* Bit[11]: Habilita proteccion tiempo maximo
                                     espera disparo por nivel.                */
        unsigned short HAPAG :1; /* Bit[12]: Habilita apagado automático de
                                     la fuente de alta tensión.               */
        unsigned short HIRES :1; /* Bit[13]: Resolucion para el tiempo de
                                     inhibicion.
                                     0 -> Baja resolucion (100 ns),
                                     1 -> Alta resolucion (25 ns).            */
        unsigned short PROG  :1; /* Bit[14]: En CPLD es la señal PROG si
                                      HPRG = 1.                               */
        unsigned short B15_0 :1; /* Bit[15]: (0) Seleccion de esta las
                                      funciones WINT_0.                       */
    } BIT;
} rgWINT0_v0;
#define HW_v0_MAX_WINT0_PROG   1
#define HW_v0_MAX_WINT0_HAPAG  1
#define HW_v0_MAX_WINT0_HPROT  1
#define HW_v0_MAX_WINT0_MAN    1
#define HW_v0_MAX_WINT0_AIR    1
#define HW_v0_MAX_WINT0_ZAR    1
#define HW_v0_MAX_WINT0_HIRES  1
#define HW_v0_MAX_WINT0_UMB    255

#define WINT0_v0_AIR_OFF       0
#define WINT0_v0_AIR_ON        1

#define WINT0_v0_HIRES_OFF     0
#define WINT0_v0_HIRES_ON      1

#define WINT0_v0_MAN_NOSAVE    1
#define WINT0_v0_MAN_SAVE      0

/* (4) WINT1: (B15 = 1) ---> WENC.                                            */
typedef union rgWINT1_v0 {
    unsigned short WORD;          /* WORD Access                              */
    struct {                      /* BIT  Access                              */
        unsigned short IE    :13; /* Bit[0:12]: Incremento de pasos de encoder
                                     para generar evento.                     */
        unsigned short NTRZ  :1;  /* Bit[13]: Activa adquisicion del numero de
                                        trazas especificado.                  */
        unsigned short ZPOS  :1;  /* Bit[14]: Pone a cero contador encoder.   */
        unsigned short B15_1 :1;  /* Bit[15]: (1) Seleccion de esta las
                                      funciones WINT_1.                       */
    } BIT;
} rgWINT1_v0;
#define HW_v0_MAX_WINT1_IE     8191
#define HW_v0_MAX_WINT1_NTRZ   1
#define HW_v0_MAX_WINT1_ZPOS   1

/* (5) WTS: Programacion Frecuencia de muestreo, filtro envolvente y
                Factor de Compresion.                                         */
typedef union rgWTS_v0 {
    unsigned short WORD;      /* WORD Access                                  */
    struct {                  /* BIT  Access                                  */
        unsigned short D  :4; /* Bit[0:3]: Diezmado. Deja una de cada
                                  d = (16 - D) mod(16) + 1                    */
        unsigned short NE :4; /* Bit[4:7]: Numero de etapas de retardo del
                                  filtro de video.                            */
        unsigned short R  :8; /* Bit[8:15]: Factor de Compresion.             */
    } BIT;
} rgWTS_v0;
#define HW_v0_MAX_WTS_D    15
#define HW_v0_MAX_WTS_NE   15
#define HW_v0_MAX_WTS_R    255

/* (6) WCAT: Programacion de curva CAT.                                       */
#define NUM_v0_CAT 256
typedef union rgWCAT_v0 {
    unsigned short WORD[NUM_v0_CAT];  /* WORD Access                             */
    unsigned char BYTE[NUM_v0_CAT*2]; /* BYTE Access                             */
} rgWCAT_v0;

/* (7) WAX0: (B15 = 0) --->  WAXY.                                            */
typedef union rgWAX0_v0 {
    unsigned short WORD;           /* WORD Access                             */
    struct {                       /* BIT  Access  WAX_0                      */
        unsigned short MENPAP  :1; /* Bit[0]: Habilita Motor PaP
                                       1 -> Habilitado
                                       0 -> Deshabilitado                     */
        unsigned short NOP1    :1; /* Bit[1]: Reservado                       */
        unsigned short MDIRPAP :1; /* Bit[2]: Sentido Motor PaP
                                       1 -> Avanzar
                                       0 -> Retroceder                        */
        unsigned short MENDC   :1; /* Bit[3]: Habilita Motor DC
                                       1 -> Habilitado
                                       0 -> Deshabilitado                     */
        unsigned short MDIRDC  :1; /* Bit[4]: Sentido Motor DC
                                       1 -> Avanzar
                                       0 -> Retroceder                        */
        unsigned short DAT0    :1; /* Bit[5]: Bit DAT0 para BASAN (registrado)*/
        unsigned short DAT1    :1; /* Bit[6]: Bit DAT1 para BASAN (registrado)*/
        unsigned short SEL     :1; /* Bit[7]: Bit SEL para BASAN (registrado) */
        unsigned short FYCS    :1; /* Bit[8]                                  */
        unsigned short FUP     :1; /* Bit[9]                                  */
        unsigned short FINC    :1; /* Bit[10]                                 */
        unsigned short HPWA    :1; /* Bit[11]: Habilita alimentación
                                       pre-amplificador.                      */
        unsigned short ENCXY   :1; /* Bit[12]: Selecciona el encoder de
                                       disparo.
                                       0 -> Se dispara con el Encoder X
                                       1 -> Se dispara con el encoder Y.      */
        unsigned short NOP2    :2; /* Bit[13..14]: Reservado                  */
        unsigned short B15_0   :1; /* Bit[15]: (0) Seleccion de esta las
                                       funciones WAX_0.                       */
    } BIT;
} rgWAX0_v0;
#define HW_v0_MAX_WAX0_FINC    1
#define HW_v0_MAX_WAX0_FUP     1
#define HW_v0_MAX_WAX0_FYCS    1
#define HW_v0_MAX_WAX0_SEL     1
#define HW_v0_MAX_WAX0_DAT0    1
#define HW_v0_MAX_WAX0_DAT1    1
#define HW_v0_MAX_WAX0_MENDC   1
#define HW_v0_MAX_WAX0_MDIRDC  1
#define HW_v0_MAX_WAX0_MDIRPAP 1
#define HW_v0_MAX_WAX0_MENPAP  1
#define HW_v0_MAX_WAX0_HPWA    1
#define HW_v0_MAX_WAX0_ENCXY   1

/* (7) WAX1: (B15 = 1)                                                        */
typedef union rgWAX1_v0 {
    unsigned short WORD;           /* WORD Access                             */
        struct {                      /* BIT  Access WAX_1                    */
        unsigned short ESC   :10; /* Bit[0:9]: Factor de escala del filtro
                                      RF (Ganancia digital).                  */
        unsigned short NOP   :4;  /* Bit[10:13]: Reservado.                   */
        unsigned short INIK  :1;  /* Bit[14]: Inicializa la carga de
                                      coeficientes del filtro.                */
        unsigned short B15_1 :1;  /* Bit[15]: (1) Seleccion de esta las
                                      funciones WAX_1.
                                      Habilita programación FPGA (CPLD)       */
    } BIT;
} rgWAX1_v0;
#define HW_v0_MAX_WAX1_ESC     1023
#define HW_v0_MAX_WAX1_INIK    1

#define WAX_v0_MOT_AVANCE      1
#define WAX_v0_MOT_RETRO       0

/* (0 RD) RDPE: Registro Palabra de Estado.                                   */
typedef union rgRDPE_v0 {
    unsigned short WORD;          /* WORD Access                              */
    struct {                      /* BIT  Access                              */
        unsigned short SCH   :3;  /* Bit[0:2]: Canal seleccionado actual.     */
        unsigned short FINCA :1;  /* Bit[3]: Fin de carrera.                  */
        unsigned short ALR1  :1;  /* Bit[4]: Alarma Puerta 1.                 */
        unsigned short ALR2  :1;  /* Bit[5]: Alarma Puerta 2.                 */
        unsigned short ALR3  :1;  /* Bit[6]: Alarma Puerta 3.                 */
        unsigned short HTRG  :1;  /* Bit[7]: Disparo habilitado.              */
        unsigned short ERFI  :1;  /* Bit[8]: Error rebosamiento FIFO.         */
        unsigned short ERCOD :1;  /* Bit[9]: Encoder demasiado rapido         */
        unsigned short ERDSP :1;  /* Bit[10]: Timeout disparo por nivel.      */
        unsigned short ERPRF :1;  /* Bit[11]: PRF demasiado rapida            */
        unsigned short ERWR  :1;  /* Bit[12]: Rebosamiento de la memoria.     */
        unsigned short SCAN  :1;  /* Bit[13]: Adquiriendo trazas.             */
        unsigned short HPAP  :1;  /* Bit[14]: Motor PaP en movimiento.        */
        unsigned short ANDA  :1;  /* Bit[15]: En proceso.                     */
    } BIT;
} rgRDPE_v0;

#define BIT_v0_ANDA    15
#define BIT_v0_HPAP    14
#define BIT_v0_SCAN    13
#define BIT_v0_ERWR    12
#define BIT_v0_ERPRF   11
#define BIT_v0_ERDSP   10
#define BIT_v0_ERCOD   9
#define BIT_v0_ERFI    8
#define BIT_v0_HTRG    7
#define BIT_v0_ALR3    6
#define BIT_v0_ALR2    5
#define BIT_v0_ALR1    4
#define BIT_v0_FINCA   3
#define BIT_v0_SCH     0

typedef union rgWMM_v0 {
    unsigned short MEM[NUM_v0_REG_DIF];
    struct {
        rgWGAN_v0 WGAN;            /* dir 0   */
        unsigned short WTADQ;   /* dir 1   */
        unsigned short WHOLD;   /* dir 2   */
        rgWNCAT_v0 WNCAT;          /* dir 3   */
        unsigned short WTINH;   /* dir 4   */
        unsigned short WINI1;   /* dir 5   */
        unsigned short WFIN1;   /* dir 6   */
        unsigned short WINI2;   /* dir 7   */
        unsigned short WFIN2;   /* dir 8   */
        unsigned short WINI3;   /* dir 9   */
        unsigned short WFIN3;   /* dir 10  */
        rgWNSUM_v0 WNSUM;          /* dir 11  */
        rgWOFF_v0 WOFF;            /* dir 12  */
        rgWCOW_v0 WCOW;            /* dir 13  */
        rgWPUL_v0 WPUL;            /* dir 14  */
        unsigned short WTRG;    /* dir 15  */
        rgWUW1_v0 WUW1;            /* dir 16  */
        rgWUW2_v0 WUW2;            /* dir 17  */
        rgWUW3_v0 WUW3;            /* dir 18  */
        rgWMOT_v0 WMOT;            /* dir 19  */
    } REG;
} rgWMM_v0;

typedef struct TCh_v0 {
    rgWRCO_v0 WRCO;    /* dir 0  */
    rgWMM_v0 WMM;      /* dir 1  */
    rgWMC_v0 WMC;      /* dir 2  */
    rgWNTR_v0 WNTR;    /* dir 3  */
    rgWINT0_v0 WINT0;  /* dir 4  */
    rgWINT1_v0 WINT1;  /* dir 4  */
    rgWTS_v0 WTS;      /* dir 5  */
    rgWCAT_v0 WCAT;    /* dir 6  */
    rgWAX0_v0 WAX0;    /* dir 7  */
    rgWAX1_v0 WAX1;    /* dir 7  */
} TCh_v0;

long HW_LoadConfig_v0 (char *file, char *date, long file_position);

#endif


