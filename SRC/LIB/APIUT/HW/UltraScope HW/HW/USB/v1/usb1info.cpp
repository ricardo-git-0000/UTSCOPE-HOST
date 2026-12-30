#include "usb1usc.h"
#include "usb2dll.h"
#include "usb1.h"
#include "errusb1.h"
#include "log.h"

/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_speed (void)
{
BYTE result = 0;

    if (!UsbCheckSpeed(ID_USB,&result))
        return ELOG("Error al leer el tipo de interface USB (USB 1.1 o USB2.0)",EUSB1_USBCHECKSPEED);
    return (int)result;
}
/* ----------------------------------------------------------------------
   ---------------------------------------------------------------------- */
int usb1_version (char *ver)
{
    if (ver != NULL)
    {
        if (!UsbGetVersion(ver))
            return ELOG("Error al leer la version del driver de acceso al interface USB.",EUSB1_USBGETVERSION);
    }
    return EUSB1_NONE;
}

