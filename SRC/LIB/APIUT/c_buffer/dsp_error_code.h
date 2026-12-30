#ifndef dsp_error_codeH
#define dsp_error_codeH

#define dsp_error_code_start        -900

#define EDSP_NONE                   0

#define EDSP_Acquire                (dsp_error_code_start - 1)
#define charEDSP_Acquire            "Error al intentar desbloquear el buffer"

#define EDSP_Parameter              (dsp_error_code_start - 2)
#define charEDSP_Parameter          "Error: Rango de datos no válido"

#define EDSP_NoMemory               (dsp_error_code_start - 3)
#define charEDSP_NoMemory           "Error en la reserva de memoria dinámica"

#define EDSP_DataInconsistency      (dsp_error_code_start - 4)
#define charEDSP_DataInconsistency  "Error, inconsistencia entre los datos"

#define EDSP_IdScan                 (dsp_error_code_start - 5)
#define charEDSP_IdScan             "Error en el identificador del barrido 'scan'"

#define EDSP_Overflow		         (dsp_error_code_start - 6)
#define charEDSP_Overflow	         "Error, desbordamiento del buffer al intentar escribir datos"

#define EDSP_Underflow		         (dsp_error_code_start - 7)
#define charEDSP_Underflow	         "Error, desbordamiento del buffer al intenter leer datos"

#define EDSP_NoHeader		         (dsp_error_code_start - 8)
#define charEDSP_NoHeader	         "Error, no se encuentra la palabra de inicio de trama en el buffer"

#define EDSP_Frame						(dsp_error_code_start - 9)
#define charEDSP_Frame			      "Error en el format de la trama"

#define EDSP_IdGate                 (dsp_error_code_start - 10)
#define charEDSP_IdGate             "Error en el identificador de la puerta"

#define EDSP_IdEncoder              (dsp_error_code_start - 11)
#define charEDSP_IdEncoder          "Error en el identificador del encoder"

#define EDSP_File                   (dsp_error_code_start - 12)
#define charEDSP_File               "Error de archivo, acceso al archivo incorrecto"

#define EDSP_NULLPointer            (dsp_error_code_start - 13)
#define charEDSP_NULLPointer        "Error, acceso a puntero de memoria NULL."

#define dsp_error_code_end          EDSP_NULLPointer

#endif

