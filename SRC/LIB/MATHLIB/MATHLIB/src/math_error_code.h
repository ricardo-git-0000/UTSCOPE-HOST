#ifndef mathlib_error_codeH
#define mathlib_error_codeH

#define math_error_code_start     -500

#define EMATH_NONE                   0

#define EMATH_PathFile               (math_error_code_start - 1)
#define charEMATH_PathFile           "Error accessing path or file"

#define EMATH_Parameter              (math_error_code_start - 2)
#define charEMATH_Parameter          "Error: Parámetro fuera de rango."

#define EMATH_NoMemory               (math_error_code_start - 3)
#define charEMATH_NoMemory           "Error en la reserva de memoria dinámica"

#define EMATH_MathFunction           (math_error_code_start - 4)
#define charEMATH_MathFunction       "Error en el cálculo de una función matemática."

#define EMATH_RecursiveAcquire       (math_error_code_start - 5)
#define charEMATH_RecursiveAcquire   "Error, Recursive Acquire at critical section."

#define EMATH_RecursiveRelease       (math_error_code_start - 6)
#define charEMATH_RecursiveRelease   "Error, Recursive Release at critical section."

#define EMATH_Acquire                (math_error_code_start - 7)
#define charEMATH_Acquire            "Error acquiring critical section ."

#define EMATH_DeleteAcquire          (math_error_code_start - 8)
#define charEMATH_DeleteAcquire      "Error deleting component whitout acquiring critical section ."

#define EMATH_IdThreadNULL           (math_error_code_start - 9)
#define charEMATH_IdThreadNULL       "Error deleting component whitout acquiring critical section ."

#define EMATH_DataInconsistency       (math_error_code_start - 10)
#define charEMATH_DataInconsistency    "Error, Existe una inconsistencia en los datos."

#define EMATH_PtrAccess_NULL			      (math_error_code_start - 11)
#define charEMATH_PtrAccess_NULL         "ERROR: Acceso a puntero NULL."

#define EMATH_NoInterpolator                (math_error_code_start - 12)
#define charEMATH_NoInterpolator             "Error, el interpolador no existe"

#define EMATH_NoInterpolatorAvailable                (math_error_code_start - 13)
#define charEMATH_NoInterpolatorAvailable             "Error, no hay interpoladores disponibles"

#define EMATH_FILE                       (math_error_code_start - 14)
#define charEMATH_FILE                   "Error accessing a file"

#endif