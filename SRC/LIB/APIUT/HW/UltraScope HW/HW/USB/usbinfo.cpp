#include "usbdef.h"
#include "usbusc.h"
#include "errusb.h"
#include "log.h"

#if defined(_USB_v1)
    #include "v1\usb1usc.h"
#elif defined(_USB_v2)
    #include "v2\usb20.h"
#endif

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_speed (void)
{
#if defined(_USB_v1)
    return RLOG(usb1_speed());
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb_version (char *ver)
{
#if defined(_USB_v1)
    return RLOG(usb1_version(ver));
#elif defined(_USB_v2)
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EUSB_INTERFACE);
#endif
}

