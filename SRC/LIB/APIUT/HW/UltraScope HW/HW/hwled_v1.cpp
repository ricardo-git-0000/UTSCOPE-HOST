#include "hwdef.h"
#include "hw_v1.h"
#include "log.h"

/* --------------------
Led

PA7 PA6
 0   0    --> Apagado
 1   1    --> Apagado (mejor)
 0   1    --> Verde
 1   0    --> Rojo
-----------------------*/

int HW_IniLed (void)
{
int result;

    if ((result = io_ioport (6, 1)) < 0) return RLOG(result);
    return io_ioport (7, 1);
}

int HW_LedOff (void)
{
int result;

    if ((result = io_wrport (6, 1)) < 0) return RLOG(result);
    return io_wrport (7, 1);
}

int HW_LedVerde (void)
{
int result;

    if ((result = io_wrport (6, 1)) < 0) return RLOG(result);
    return io_wrport (7, 0);
}
int HW_LedRojo (void)
{
int result;

    if ((result = io_wrport (6, 0)) < 0) return RLOG(result);
    return io_wrport (7, 1);
}


