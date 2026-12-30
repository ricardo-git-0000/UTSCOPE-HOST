#ifndef ur_error_codeH
#define ur_error_codeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define ur_error_code_start            -19000

#define EUR_NONE                       0

#define EUR_Parameter                      (ur_error_code_start - 1)
#define charEUR_Parameter                  "Error: Rango de datos no válido"

#define EUR_NoConnected               (ur_error_code_start - 2)
#define charEUR_NoConnected           "Error de comunicación con el Robot"

#define EUR_NoMemory                   (ur_error_code_start - 3)
#define charEUR_NoMemory 	            "Error en la reserva de memoria"

#define EUR_Timeout                   (ur_error_code_start - 4)
#define charEUR_Timeout 	            "Error, salida por tmeout"

#define EUR_DataInconsistency                   (ur_error_code_start - 5)
#define charEUR_DataInconsistency 	            "Error, inconsistencia en los datos"

#define EUROBOT_LOAD_NOT_FILE              (ur_error_code_start - 6)
#define charEUROBOT_LOAD_NOT_FILE 	       "URobot: Error, no existe el programa que se desea cargar"

#define EUROBOT_LOAD_FAIL                  (ur_error_code_start - 7)
#define charEUROBOT_LOAD_FAIL 	               "URobot: Error durante la carga del programa"

#define EUROBOT_UNKNOWN                    (ur_error_code_start - 8)
#define charEUROBOT_UNKNOWN 	            "URobot: Error respuesta desconocida"

#define EUROBOT_STATUS_POWER_OFF                 (ur_error_code_start - 9)
#define charEUROBOT_STATUS_POWER_OFF 	          "URobot Status: Power OFF"

#define EUROBOT_STATUS_SAFETY_PROTECTIVE_STOP                 (ur_error_code_start - 10)
#define charEUROBOT_STATUS_SAFETY_PROTECTIVE_STOP 	          "URobot Status: Safety Protective Stop"

#define EUROBOT_STATUS_SAFETY_EMERGENCY_STOP                 (ur_error_code_start - 11)
#define charEUROBOT_STATUS_SAFETY_EMERGENCY_STOP 	          "URobot Status: Safety Emergency Stop"

#define EUROBOT_STATUS_SAFETY_UNKNOWN                 (ur_error_code_start - 12)
#define charEUROBOT_STATUS_SAFETY_UNKNOWN 	          "URobot Status: Unknown"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

#endif
