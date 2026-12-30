#ifndef hwdsc_error_codeH
#define hwdsc_error_codeH

#define hwdsc_error_code_start               -2000

#define EHW_NONE                  0

#define EHW_FILE                 (hwdsc_error_code_start - 1)
#define charEHW_FILE             "Error de archivo, acceso al archivo incorrecto"

#define EHW_RANGO                (hwdsc_error_code_start - 2)
#define charEHW_RANGO            "Error de rango, la variable pasada como parámetro está fuera de rango"

#define EHW_CH                   (hwdsc_error_code_start - 3)
#define charEHW_CH               "Error de número de canal, el canal al que se desea acceder esta fuera de rango"

#define EHW_NO_MEM               (hwdsc_error_code_start - 4)
#define charEHW_NO_MEM           "Error en la reserva de memoria"

#define EHW_NO_REG               (hwdsc_error_code_start - 5)
#define charEHW_NO_REG           "Error, el registro no existe"

#define EHW_PRG_NO_FIN           (hwdsc_error_code_start - 6)
#define charEHW_PRG_NO_FIN       "Error, el programa de adquisición no tiene fin"

#define EHW_UDP_SOCKET           (hwdsc_error_code_start - 7)
#define charEHW_UDP_SOCKET       "Error, abriendo el socket UDP"

#define EHW_FIR_SIZE             (hwdsc_error_code_start - 8)
#define charEHW_FIR_SIZE         "Error, la dirección de los coeficientes del filtro FIR está fuera del rango"

#define EHW_SizeMemParameter         (hwdsc_error_code_start - 9)
#define charEHW_SizeMemParameter     "El tamaño de la memoria reservada para el parametro de salida no es suficiente"

#define EHW_ENCODER                   (hwdsc_error_code_start - 10)
#define charEHW_ENCODER               "Error de número de encoder, el encoder al que se desea acceder esta fuera de rango"

#define EHW_TCP_CONNECT           (hwdsc_error_code_start - 11)
#define charEHW_TCP_CONNECT        "Error de conexión TCP"

#define EHW_GATE                   (hwdsc_error_code_start - 12)
#define charEHW_GATE               "Error de número de puerta, la puerta a la que se desea acceder esta fuera de rango"

#define EHW_DataInconsistency        (hwdsc_error_code_start - 13)
#define charEHW_DataInconsistency     "Existe una inconsistencia en los datos."

#define EHW_TCP_CONNECT_TIMEOUT           (hwdsc_error_code_start - 14)
#define charEHW_TCP_CONNECT_TIMEOUT        "Timeout en la conexión TCP"

#define EHW_Acquire        (hwdsc_error_code_start - 15)
#define charEHW_Acquire    "Error acquiring critical section ."

#define EHW_NoData        (hwdsc_error_code_start - 16)
#define charEHW_NoData    "Error, no hay datos doisponibles."

#define EHW_Timeout        (hwdsc_error_code_start - 17)
#define charEHW_Timeout    "Error, agotado el tiempo de espera (Timeout)."

int HW_GetErrorCode(int error_code, char* str);

#endif


