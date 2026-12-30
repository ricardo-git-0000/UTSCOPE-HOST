#ifndef erruscH
#define erruscH

#define EUSC_OFFSET                -1000

/* OK, resultado de la operacion correcto, no se ha producido ningun error. */
#define EUSC_NONE                   0

/* - Error abriendo archivo de curva de ganancia (USC.GAN), acceso al archivo
    incorrecto.
   - Error formato de archivo de curva de ganancia (USC.GAN), acceso al archivo
    incorrecto.
   - Error formato de archivo de configuracion (USC.CFG), acceso al archivo
    incorrecto.
   - Error abriendo archivo de configuracion (USC.CFG), acceso al archivo
    incorrecto. */
#define EUSC_FILE                  EUSC_OFFSET - 1
#define charEUSC_FILE             "Error de archivo, acceso al archivo incorrecto"

/* Error de rango, la variable pasada como parametro esta fuera de rango. */
#define charEUSC_RANGO              "Error de rango, la variable pasada como parametro esta fuera de rango."
#define EUSC_RANGO                 EUSC_OFFSET - 2

/* Error de numero de canal, el canal al que se desea acceder esta fuera de
rango. */
#define EUSC_CANAL                 EUSC_OFFSET - 3

/* Error de numero de puerta, la puerta a la que se desea acceder esta fuera
de rango. */
#define EUSC_GATE                  EUSC_OFFSET - 4

/* Error de memoria (malloc), reserva de memoria dinamica incorrecta. */
#define EUSC_MEM                   EUSC_OFFSET - 5

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos inferior al tamaño minimo
correcpondiente a la cabecera. */
#define EUSC_BUFFER_RD_NDAT        EUSC_OFFSET - 6

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
no tiene la palabra de control. */
#define EUSC_BUFFER_RD_WORD        EUSC_OFFSET - 7

/* Error trama incorrecta en el buffer del canal, la trama leida indica que
se corresponde con un canal que no esta habilitado. */
#define EUSC_BUFFER_FTR_CH_1       EUSC_OFFSET - 8

/* Error trama incorrecta en el buffer del canal, la trama leida indica que
se corresponde con un canal que no existe. */
#define EUSC_BUFFER_FTR_CH_2       EUSC_OFFSET - 9

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos superior al tamaño de la
trama. */
#define EUSC_BUFFER_FTR_NDAT_2     EUSC_OFFSET - 10

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos inferior al programado. */
#define EUSC_BUFFER_FTR_NDAT_3     EUSC_OFFSET - 11

/* Error desbordamiento de buffer (durante la adquisicion), el numero de datos
leidos es superior al tamaño del buffer de los canales. */
#define EUSC_BUFFER_ADQ_OVF_1      EUSC_OFFSET - 12

/* Error desbordamiento de buffer (durante la adquisicion), el numero de datos
leidos es superior al tamaño del buffer temporal de adquisicion. */
#define EUSC_BUFFER_ADQ_OVF_2      EUSC_OFFSET - 13

/* Error desbordamiento de buffer TIPO 1 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define EUSC_BUFFER_ADD_OVF_1      EUSC_OFFSET - 14

/* Error desbordamiento de buffer TIPO 2 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define EUSC_BUFFER_ADD_OVF_2      EUSC_OFFSET - 15

/* Error desbordamiento de buffer TIPO 3 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define EUSC_BUFFER_ADD_OVF_3      EUSC_OFFSET - 16

/* Error desbordamiento de memoria interna del Ultrascope. */
#define EUSC_MEM_USC               EUSC_OFFSET - 17

/* Error formato de datos de curva de ganancia en EEPROM. */
#define EUSC_EEPROM_GAIN           EUSC_OFFSET - 18

/* Error formato de datos de curva de ganancia en EEPROM. */
#define charEUSC_DISABLED       "Error, Función deshabilitada en esta versión."
#define EUSC_DISABLED           EUSC_OFFSET - 19

#define charEUSC_SW_HTRG       "Error, Disparo no habilitado."
#define EUSC_SW_HTRG           EUSC_OFFSET - 20

#define charEUSC_PE_RW      "Error de escritura, ha rebosado la memoria de trazas."
#define EUSC_PE_RW           EUSC_OFFSET - 21

#endif


