#ifndef tgc_error_codeH
#define tgc_error_codeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define tgc_error_code_start           -1000

#define ETGC_NONE                      0

#define ETGC_Parameter                 (tgc_error_code_start - 1)
#define charETGC_Parameter             "Error: Rango de datos no válido"

#define ETGC_NoMemory                  (tgc_error_code_start - 2)
#define charETGC_NoMemory              "Error en la reserva de memoria dinámica"

#define ETGC_File                      (tgc_error_code_start - 3)
#define charETGC_File                  "Error accessing file"

#define ETGC_DataInconsistency         (tgc_error_code_start - 4)
#define charETGC_DataInconsistency     "Error, inconsistencia entre los datos"

#define ETGC_PtrAccess_NULL			   (tgc_error_code_start - 5)
#define charETGC_PtrAccess_NULL        "ERROR: Acceso a puntero NULL."

#define ETGC_MathFunction              (tgc_error_code_start - 6)
#define charETGC_MathFunction          "Error en el cálculo de una función matemática."

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

int ST_GetTGCErrorCode (int error_code, char *str);

#endif
