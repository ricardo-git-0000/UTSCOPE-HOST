#ifndef ndtkit_error_codeH
#define ndtkit_error_codeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define ndtkit_error_code_start            -10000

#define ENDTKIT_NONE                  0

#define ENDTKIT_Parameter                    (ndtkit_error_code_start - 1)
#define charENDTKIT_Parameter                "Error: Rango de datos no válido"

#define ENDTKIT_NoMemory                     (ndtkit_error_code_start - 2)
#define charENDTKIT_NoMemory                 "Error en la reserva de memoria dinámica"

#define ENDTKIT_DataInconsistency            (ndtkit_error_code_start - 3)
#define charENDTKIT_DataInconsistency        "Error, inconsistencia entre los datos"

#define ENDTKIT_NoHeader		               (ndtkit_error_code_start - 4)
#define charENDTKIT_NoHeader	               "Error, no se encuentra la palabra de inicio de trama en el buffer"

#define ENDTKIT_File                         (ndtkit_error_code_start - 5)
#define charENDTKIT_File                     "Error de archivo, acceso al archivo incorrecto"

#define ENDTKIT_NLinesTrg                    (ndtkit_error_code_start - 6)
#define charENDTKIT_NLinesTrg                "Error de configuración NDTKit_SetScan(), el parámetro 'n_lines_trg' no ha sido configurado correctamente."

#define ENDTKIT_NLinesAux                    (ndtkit_error_code_start - 7)
#define charENDTKIT_NLinesAux                "Error de configuración NDTKit_SetScan(), el parámetro 'n_lines_aux' no ha sido configurado correctamente."

#define ENDTKIT_ResolutionTrg                    (ndtkit_error_code_start - 8)
#define charENDTKIT_ResolutionTrg                "Error de configuración NDTKit_SetScan(), el parámetro 'resolution_trg' no ha sido configurado correctamente."

#define ENDTKIT_ResolutionAux                    (ndtkit_error_code_start - 9)
#define charENDTKIT_ResolutionAux                "Error de configuración NDTKit_SetScan(), el parámetro 'resolution_aux' no ha sido configurado correctamente."

#define ENDTKIT_NSamples                    (ndtkit_error_code_start - 10)
#define charENDTKIT_NSamples                "Error de configuración NDTKit_SetAcqRange(), el parámetro 'n_samples' no ha sido configurado correctamente."

#define ENDTKIT_AcqTime                    (ndtkit_error_code_start - 11)
#define charENDTKIT_AcqTime                "Error de configuración NDTKit_SetAcqRange(), el parámetro 'acq_time' no ha sido configurado correctamente."

#define ENDTKIT_USVelocity                    (ndtkit_error_code_start - 12)
#define charENDTKIT_USVelocity                "Error de configuración NDTKit_SetUSVelocity()."

#define ENDTKIT_AcqMode                    (ndtkit_error_code_start - 13)
#define charENDTKIT_AcqMode                "Error de configuración NDTKit_SetAcqMode()."

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

int NDTKit_GetErrorCode(int error_code, char* str);

#endif
