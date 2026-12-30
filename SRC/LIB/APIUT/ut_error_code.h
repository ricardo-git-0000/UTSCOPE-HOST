#ifndef ut_error_codeH
#define ut_error_codeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define ut_error_code_start            -1900

#define EUT_NONE                  0

#define EUT_FILE                 (ut_error_code_start - 1)
#define charEUT_FILE             "Error de archivo, acceso al archivo incorrecto"

#define EUT_RANGE                (ut_error_code_start - 2)
#define charEUT_RANGE            "Error de rango, la variable pasada como parámetro está fuera de rango"

#define EUT_CH                   (ut_error_code_start - 3)
#define charEUT_CH               "Error de número de canal, el canal al que se desea acceder esta fuera de rango"

#define EUT_NO_MEM               (ut_error_code_start - 5)
#define charEUT_NO_MEM           "Error en la reserva de memoria"

#define EUT_ZERO_DIVISION		   (ut_error_code_start - 6)
#define charEUT_ZERO_DIVISION	   "Error, se va a intentar dividir por cero. Se aborta la operación"

#define EUT_NO_PROCESSING		   (ut_error_code_start - 7)
#define charEUT_NO_PROCESSING	   "Error, no existe el tipo de procesamiento seleccionado"

#define EUT_NO_GATE		   		(ut_error_code_start - 8)
#define charEUT_NO_GATE	   		"Error, no existe la puerta seleccionada"

#define EUT_HW_NO_OPENED		   (ut_error_code_start - 9)
#define charEUT_HW_NO_OPENED	   "Error, el HW no ha sido inicializado con la función UT_OpenSys()"

#define EUT_BUFFER_OVERFLOW		(ut_error_code_start - 10)
#define charEUT_BUFFER_OVERFLOW	"Error, desbordamiento del buffer al intentar escribir datos"

#define EUT_BUFFER_UNDERFLOW		(ut_error_code_start - 11)
#define charEUT_BUFFER_UNDERFLOW	"Error, desbordamiento del buffer al intenter leer datos"

#define EUT_BUFFER_NO_HEADER		(ut_error_code_start - 12)
#define charEUT_BUFFER_NO_HEADER	"Error, no se encuentra la palabra de inicio de trama en el buffer"

#define EUT_BUFFER_NO_FOOTER		(ut_error_code_start - 13)
#define charEUT_BUFFER_NO_FOOTER	"Error, no se encuentra la palabra de fin de trama en el buffer"

#define EUT_TRAMA						(ut_error_code_start - 14)
#define charEUT_TRAMA			   "Error, no se encuentra la palabra de fin de trama en el buffer"

#define EUT_TRIG_SRC					(ut_error_code_start - 15)
#define charEUT_TRIG_SRC			"Error, fuente de disparo desconocida"

#define EUT_RUN_SCAN					(ut_error_code_start - 16)
#define charEUT_RUN_SCAN			"Error, intento de disparo cuando la fuente de disparo no es software"

#define EUT_PRG_NO_FIN           (ut_error_code_start - 17)
#define charEUT_PRG_NO_FIN       "Error, el programa de adquisición no tiene fin"

#define EUT_NO_ACQUIRING         (ut_error_code_start - 18)
#define charEUT_NO_ACQUIRING     "Error, intento de adquisición sin el proceso de lectura activo."

#define EUT_SCAN 	               (ut_error_code_start - 19)
#define charEUT_SCAN	            "Error de Programación: Intento de programación mientras el sistema encuentra en un estado de barrido configurado con ST_RunScanSW() o ST_RunScanENC()"

#define EUT_GATE                   (ut_error_code_start - 20)
#define charEUT_GATE               "Error de número de puerta, la puerta a la que se desea acceder esta fuera de rango"

#define EUT_ENCODER                   (ut_error_code_start - 21)
#define charEUT_ENCODER               "Error de número de encoder, el encoder al que se desea acceder esta fuera de rango"

#define EUT_ProbeFrequency         (ut_error_code_start - 22)
#define charEUT_ProbeFrequency     "'Probe Frequency' Error, el valor del parámetro está fuera de rango"

#define EUT_SizeMemParameter         (ut_error_code_start - 23)
#define charEUT_SizeMemParameter     "El tamaño de la memoria reservada para el parametro de salida no es suficiente"

#define EUT_Velocity                (ut_error_code_start - 24)
#define charEUT_Velocity            "Valor de velocidad negativo o nulo."

#define EUT_InvalidHardware                (ut_error_code_start - 25)
#define charEUT_InvalidHardware            "Tipo de hardware incompatible."

#define EUT_NSamples                (ut_error_code_start - 26)
#define charEUT_NSamples            "El número de muestras configurado es menor o igual a cero."

#define EUT_DataInconsistency        (ut_error_code_start - 27)
#define charEUT_DataInconsistency     "Existe una inconsistencia en los datos."

#define EUT_FunctionNotAvailable        (ut_error_code_start - 28)
#define charEUT_FunctionNotAvailable    "Error function not available."

#define EUT_NULLPointer        (ut_error_code_start - 29)
#define charEUT_NULLPointer    "Error, acceso a puntero de memoria NULL."

#define EUT_RecursiveAcquire        (ut_error_code_start - 30)
#define charEUT_RecursiveAcquire   "Error, Recursive Acquire at critical section."

#define EUT_RecursiveRelease        (ut_error_code_start - 31)
#define charEUT_RecursiveRelease    "Error, Recursive Release at critical section."

#define EUT_Acquire        (ut_error_code_start - 32)
#define charEUT_Acquire    "Error acquiring critical section ."

#define EUT_DeleteAcquire        (ut_error_code_start - 33)
#define charEUT_DeleteAcquire    "Error deleting component whitout acquiring critical section."

#define EUT_IdThreadNULL        (ut_error_code_start - 34)
#define charEUT_IdThreadNULL    "Error Thread handle is NULL."

#define EUT_ThreadResume        (ut_error_code_start - 35)
#define charEUT_ThreadResume    "Error starting thread."

#define EUT_PtrAccess_NULL			      (ut_error_code_start - 36)
#define charEUT_PtrAccess_NULL         "ERROR: Acceso a puntero NULL."

#define EUT_IdVirtualChannel           (ut_error_code_start - 37)
#define charEUT_IdVirtualChannel       "Error en el identificador del canal virtual"

#define EUT_AmplifierType           (ut_error_code_start - 38)
#define charEUT_AmplifierType       "Error, el tipo de amplificador seleccionado para la recepcción no es compatible"

#define EUT_HWConfig           (ut_error_code_start - 39)
#define charEUT_HWConfig       "Error, no existe información del hardware"

#define EUT_DataFormat           (ut_error_code_start - 40)
#define charEUT_DataFormat       "Error en el formato de datos configurado."

#define EUT_HWGate_Type           (ut_error_code_start - 41)
#define charEUT_HWGate_Type       "Error, el tipo de puerta hardware es incompatible con el modo de adquisición"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

//int ST_GetError (int error_code, char *str);

#endif
