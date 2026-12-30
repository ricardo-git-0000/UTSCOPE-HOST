#ifndef returnH
#define returnH

/* OK, resultado de la operacion correcto, no se ha producido ningun error. */
#define ERROR_NONE                  0

/* Error de archivo, acceso al archivo incorrecto. */
#define ERROR_FILE                  -1

/* Error de rango, la variable pasada como parametro esta fuera de rango. */
#define ERROR_RANGO                 -2

/* Error de numero de canal, el canal al que se desea acceder esta fuera de
rango. */
#define ERROR_CANAL                 -3

/* Error de numero de puerta, la puerta a la que se desea acceder esta fuera
de rango. */
#define ERROR_GATE                  -4

/* Error de memoria, reserva de memoria dinamica incorrecta. */
#define ERROR_MEM                   -5

/* Error de licencia, acceso incorrecto al archivo 'license.dat' de licencia
de uso del driver de acceso al puerto USB. */
#define ERROR_USBSETLICENSE         -6

/* Error al inicializar el interface USB. */
#define ERROR_USBINIT               -7

/* Error al abrir el interface de conexión con el Ultrascope (PC104 o USB). */
#define ERROR_INTERFACEOPEN        -8

/* Error USB direccion, error al configurar las lineas de direccionamiento
mediante el puerto USB utilizando la llamada 'UsbSetPortDir'. */
#define ERROR_USBSETPORTDIR         -9

/* Error USB inicializacion, error al inicializar el puerto paralelo del
interface USB utilizando la llamada 'UsbParInit'. */
#define ERROR_USBPARINIT            -10

/* Error USB velocidad, error al leer el tipo de interface USB (USB 1.1 o
USB2.0) utilizando la llamada 'UsbCheckSpeed'. */
#define ERROR_USBCHECKSPEED         -11

/* Error USB version, error al leer la version del driver de acceso al
interface USB utilizando la llamada 'UsbGetVersion'. */
#define ERROR_USBGETVERSION         -12

/* Error USB direccion, error al direccionar un registro mediante el puerto
USB utilizando la llamada 'UsbSetPortState'. */
#define ERROR_USBSETPORTSTATE       -13

/* Error USB lectura, error al leer un dato desde el interface USB utilizando
la llamada 'UsbParIn'. */
#define ERROR_USBPARIN              -14

/* Error USB escritura, error al escribir un dato desde el interface USB
utilizando la llamada 'UsbParOut'. */
#define ERROR_USBPAROUT             -15

/* Error verificacion FPGA Ultrascope, error al verificar la palabra de
seguridad del Ultrascope. */
#define ERROR_USCWORD1              -16

/* Error verificacion CPLD Ultrascope, error al verificar la palabra de
seguridad del Ultrascope (solo en acceso mediante PC104). */
#define ERROR_USCWORD2              -17

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos inferior al tamaño minimo
correcpondiente a la cabecera. */
#define ERROR_BUFFER_RD_NDAT        -18

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
no tiene la palabra de control. */
#define ERROR_BUFFER_RD_WORD        -19

/* Error trama incorrecta en el buffer del canal, la trama leida indica que
se corresponde con un canal que no esta habilitado. */
#define ERROR_BUFFER_FTR_CH_1       -20

/* Error trama incorrecta en el buffer del canal, la trama leida indica que
se corresponde con un canal que no existe. */
#define ERROR_BUFFER_FTR_CH_2       -21

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos superior al tamaño de la
trama. */
#define ERROR_BUFFER_FTR_NDAT_2     -22

/* Error trama incorrecta en el buffer del canal, la trama leida del buffer
del canal indica que contiene un numero de datos inferior al programado. */
#define ERROR_BUFFER_FTR_NDAT_3     -23

/* Error desbordamiento de buffer (durante la adquisicion), el numero de datos
leidos es superior al tamaño del buffer de los canales. */
#define ERROR_BUFFER_ADQ_OVF_1      -24

/* Error desbordamiento de buffer (durante la adquisicion), el numero de datos
leidos es superior al tamaño del buffer temporal de adquisicion. */
#define ERROR_BUFFER_ADQ_OVF_2      -25

/* Error desbordamiento de buffer TIPO 1 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define ERROR_BUFFER_ADD_OVF_1      -26

/* Error desbordamiento de buffer TIPO 2 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define ERROR_BUFFER_ADD_OVF_2      -27

/* Error desbordamiento de buffer TIPO 3 (al incrementar el buffer de canal),
el numero de datos leidos es superior al tamaño del buffer de los canales. */
#define ERROR_BUFFER_ADD_OVF_3      -28

/* Error desbordamiento de memoria interna del Ultrascope. */
#define ERROR_MEM_USC               -29

/* Error de acceso al puerto de entradas / salidas.
- Intento de lectura en una linea de salida,
- Intento de entrada en una linea de entrada.*/
#define ERROR_PORTIO                -30

/* Error de acceso al puerto de entradas / salidas.
- Intento de acceso a una lina no definida como IO */
#define ERROR_PORT                  -31

/* Error de acceso a la memoria EEPROM interna del Ultrascope. */
#define ERROR_EEPROM_USC             -32

/* Error en el tipo de interface de acceso al hardware. */
#define ERROR_INTERFACE               -33

/* Error al cerrar el interface de conexión con el Ultrascope (PC104 o USB). */
#define ERROR_INTERFACECLOSE        -34

#endif


