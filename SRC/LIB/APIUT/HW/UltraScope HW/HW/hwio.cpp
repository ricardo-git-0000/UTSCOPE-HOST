#include "hwdef.h"
#include "hw_v1.h"
#include "errhw.h"
#include "log.h"

#ifdef _HW_USB
    #include "usb\usbusc.h"
#elif _HW_PC104
    #include "pc104\pc104usc.h"
#endif

int flag_open = 0;
int usc_gb_no_hw = 0;

int io_open (char *path)
{
int result;

    if (usc_gb_no_hw) return EHW_NONE;
#ifdef _HW_USB
    result = usb_open(path);
#elif _HW_PC104
    result = pc104_open();
#else
    return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    if (result == EHW_NONE) flag_open = 1;
    return RLOG(result);
}

int io_close (void)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
        io_wrport(5,0);
#ifdef _HW_USB
        return RLOG(usb_close());
#elif _HW_PC104
        return RLOG(pc104_close());
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    return EHW_NONE;
}

int io_inport (WORD dir)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_inport(dir));
#elif _HW_PC104
        return RLOG(pc104_inport(dir));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_inportbuf (WORD dir, WORD ndat, short *data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_inportbuf(dir,ndat,data));
#elif _HW_PC104
        return RLOG(pc104_inportbuf(dir,ndat,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_outport (WORD dir, WORD dato)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_outport(dir,dato));
#elif _HW_PC104
        return RLOG(pc104_outport(dir,dat));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_outportbuf (WORD dir, WORD ndat, WORD *data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_outportbuf(dir,ndat,data));
#elif _HW_PC104
        return RLOG(pc104_outportbuf(dir,ndat,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_loadfirmware (char *file, int *progress)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_loadfirmware(file,progress));
#elif _HW_PC104
        return RLOG(pc104_loadfirmware(file,progress));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_inieeprom (void)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_inieeprom());
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_rdeeprom (WORD dir, BYTE *data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_rdeeprom(dir,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_wreeprom (WORD dir, BYTE data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_wreeprom(dir,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_rdeeprombuf (WORD dir, WORD ndat, void *data, int *progress)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_rdeeprombuf(dir,ndat,data,progress));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_wreeprombuf (WORD dir, WORD ndat, void *data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_wreeprombuf(dir,ndat,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_speed (void)
{
    if (usc_gb_no_hw) return 1;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_speed());
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_version (char *ver)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_version(ver));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_rdport (BYTE bit, BYTE *data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_rdport(bit,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_wrport (BYTE bit, BYTE data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_wrport(bit,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

int io_ioport (BYTE bit, BYTE data)
{
    if (usc_gb_no_hw) return EHW_NONE;
    if (flag_open)
    {
#ifdef _HW_USB
        return RLOG(usb_ioport(bit,data));
#else
        return ELOG("Error en el tipo de interface de acceso al hardware.",EHW_INTERFACE);
#endif
    }
    else return ELOG("Error al abrir el interface de conexión con el Ultrascope.",EHW_INTERFACEOPEN);
}

