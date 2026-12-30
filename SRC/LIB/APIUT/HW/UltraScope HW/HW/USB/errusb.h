#ifndef errusbH
#define errusbH

#define EUSB1_OFFSET                -30

/* OK, resultado de la operacion correcto, no se ha producido ningun error. */
#define EUSB_NONE                   0

/* Error verificacion FPGA Ultrascope, error al verificar la palabra de
seguridad del Ultrascope. */
#define EUSB_USCWORD1               EUSB1_OFFSET - 1

/* Error en el tipo de interface de acceso al hardware (USB, PC104, etc). */
#define EUSB_INTERFACE              EUSB1_OFFSET - 2

#endif


