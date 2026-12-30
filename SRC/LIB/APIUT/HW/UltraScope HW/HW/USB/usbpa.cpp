#include "usbdef.h"
#include "usbusc.h"
#include "errusb.h"
#include "log.h"

#if defined(_USB_v1)
    #include "v1\usb1usc.h"
#elif defined(_USB_v2)
    #include "v2\usb20.h"
#endif

int usb_wrport (BYTE bit, BYTE data)
{
#if defined(_USB_v1)
    return RLOG(usb1_wrport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

int usb_rdport (BYTE bit, BYTE *data)
{
#if defined(_USB_v1)
    return RLOG(usb1_rdport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/*
1 --> salida
0 --> entrada
*/
int usb_ioport (BYTE bit, BYTE data)
{
#if defined(_USB_v1)
    return RLOG(usb1_ioport(bit,data));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

