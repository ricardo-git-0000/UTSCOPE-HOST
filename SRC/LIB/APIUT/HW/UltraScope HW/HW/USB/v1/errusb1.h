#ifndef retusb1H
#define retusb1H

#define EUSB1_OFFSET                -1

/* OK, resultado de la operacion correcto, no se ha producido ningun error. */
#define EUSB1_NONE                  0

/* Error al abrir el archivo (USC.BIT) que contiene el firmware. */
#define EUSB1_FILE                  EUSB1_OFFSET - 1

/* Error de licencia, acceso incorrecto al archivo 'license.dat' de licencia
de uso del driver de acceso al puerto USB. */
#define EUSB1_USBSETLICENSE         EUSB1_OFFSET - 2

/* Error al inicializar el interface USB. */
#define EUSB1_USBINIT               EUSB1_OFFSET - 3

/* Error al abrir el interface USB. */
#define EUSB1_INTERFACEOPEN         EUSB1_OFFSET - 4

/* Error USB direccion, error al configurar las lineas de direccionamiento del
dispositivo USB. utilizando la llamada 'UsbSetPortDir'. */
#define EUSB1_USBSETPORTDIR         EUSB1_OFFSET - 5

/* Error USB inicializacion, error al inicializar el puerto paralelo del
dispositivo USB utilizando la llamada 'UsbParInit'. */
#define EUSB1_USBPARINIT            EUSB1_OFFSET - 6

/* Error USB velocidad, error al leer el tipo de interface USB (USB 1.1 o
USB2.0) utilizando la llamada 'UsbCheckSpeed'. */
#define EUSB1_USBCHECKSPEED         EUSB1_OFFSET - 7

/* Error USB version, error al leer la version del driver de acceso al
interface USB utilizando la llamada 'UsbGetVersion'. */
#define EUSB1_USBGETVERSION         EUSB1_OFFSET - 8

/* Error USB direccion, error al direccionar un registro del Ultrascope mediante
el dispositivo USB...
Error escribiendo en el puerto de salida del dispositivo USB...
Error leyendo en el puerto de salida del dispositivo USB...
..utilizando la llamada 'UsbSetPortState'. */
#define EUSB1_USBSETPORTSTATE       EUSB1_OFFSET - 9

/* Error USB lectura, error al leer un dato desde el interface USB utilizando
la llamada 'UsbParIn'. */
#define EUSB1_USBPARIN              EUSB1_OFFSET - 10

/* Error USB escritura, error al escribir un dato en el interface USB
utilizando la llamada 'UsbParOut'. */
#define EUSB1_USBPAROUT             EUSB1_OFFSET - 11

/* Error verificacion FPGA Ultrascope, error al verificar la palabra de
seguridad del Ultrascope. */
#define EUSB1_USCWORD1              EUSB1_OFFSET - 12

/* Error de acceso al puerto de entradas / salidas.
- Intento de acceso a una lina no definida como IO */
#define EUSB1_PORT                  EUSB1_OFFSET - 13

/* Error de acceso a la memoria EEPROM interna del Ultrascope. */
#define EUSB1_EEPROM_USC            EUSB1_OFFSET - 14

/* Error al cerrar el interface USB. */
#define EUSB1_INTERFACECLOSE        EUSB1_OFFSET - 15

#endif


