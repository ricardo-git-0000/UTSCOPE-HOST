//---------------------------------------------------------------------------
#ifndef CFG_HWerr_H
#define CFG_HWerr_H

#define cfghw_offset -0x10000

#define ECFGHW_NONE 0

#define ECFGHW_NO_BOARD (cfghw_offset - 1) //No se pudo reservar memoria en Escribir
#define charECFGHW_NO_BOARD "Error: la tarjeta no existe"

#define ECFGHW_BUFFER_OVERFLOW (cfghw_offset - 2) //No se pudo reservar memoria en Escribir
#define charECFGHW_BUFFER_OVERFLOW "Error: Buffer overflow"

#define ECFGHW_NO_MEM (cfghw_offset - 3) //No se pudo reservar memoria en Escribir
#define charECFGHW_NO_MEM "Error en la reserva de memoria dinámica"

#define ECFGHW_EEPROM (cfghw_offset - 4) //No se pudo reservar memoria en Escribir
#define charECFGHW_EEPROM "Error en la lectura de la EEPROM, dato corrupto"

#define ECFGHW_FILE                 (cfghw_offset - 5)
#define charECFGHW_FILE             "Error de archivo, acceso al archivo incorrecto"

#define ECFGHW_NoData                 (cfghw_offset - 6)
#define charECFGHW_NoData             "Error, no existen datos"

#define ECFGHW_NoChannel                 (cfghw_offset - 7)
#define charECFGHW_NoChannel             "Error, no existen el canal seleccionado"

#define ECFGHW_Range                (cfghw_offset - 8)
#define charECFGHW_Range             "Error, valor fuera de rango"

#define ECFGHW_NoEncoder                (cfghw_offset - 9)
#define charECFGHW_NoEncoder             "Error, encoder no existe"

#define ECFGHW_ChannelType                 (cfghw_offset - 10)
#define charECFGHW_ChannelType             "Error en el tipo del canal"

#define ECFGHW_AmplifierType                 (cfghw_offset - 11)
#define charECFGHW_AmplifierType             "Error en el tipo del amplificador"

#define ECFGHW_IdSmoothing                 (cfghw_offset - 12)
#define charECFGHW_IdSmoothing             "Error en el identificador de configuración ALOG"

#endif

