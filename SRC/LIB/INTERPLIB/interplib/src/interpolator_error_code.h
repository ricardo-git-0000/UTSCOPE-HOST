#ifndef interpolator_error_codeH
#define interpolator_error_codeH

#define interpolator_error_code_start     -500

#define EINTP_NONE                   0

#define EINTP_PathFile               (interpolator_error_code_start - 1)
#define charEINTP_PathFile           "Error accessing path or file"

#define EINTP_Parameter              (interpolator_error_code_start - 2)
#define charEINTP_Parameter          "Error: Parámetro fuera de rango."

#define EINTP_NoMemory               (interpolator_error_code_start - 3)
#define charEINTP_NoMemory           "Error en la reserva de memoria dinámica"

#define EINTP_MathFunction           (interpolator_error_code_start - 4)
#define charEINTP_MathFunction       "Error en el cálculo de una función matemática."

#define EINTP_RecursiveAcquire       (interpolator_error_code_start - 5)
#define charEINTP_RecursiveAcquire   "Error, Recursive Acquire at critical section."

#define EINTP_RecursiveRelease       (interpolator_error_code_start - 6)
#define charEINTP_RecursiveRelease   "Error, Recursive Release at critical section."

#define EINTP_Acquire                (interpolator_error_code_start - 7)
#define charEINTP_Acquire            "Error acquiring critical section ."

#define EINTP_DeleteAcquire          (interpolator_error_code_start - 8)
#define charEINTP_DeleteAcquire      "Error deleting component whitout acquiring critical section ."

#define EINTP_IdThreadNULL           (interpolator_error_code_start - 9)
#define charEINTP_IdThreadNULL       "Error deleting component whitout acquiring critical section ."

#define EINTP_DataInconsistency       (interpolator_error_code_start - 10)
#define charEINTP_DataInconsistency    "Error, Existe una inconsistencia en los datos."

#define EINTP_PtrAccess_NULL			      (interpolator_error_code_start - 11)
#define charEINTP_PtrAccess_NULL         "ERROR: Acceso a puntero NULL."

#define EINTP_NoInterpolator                (interpolator_error_code_start - 12)
#define charEINTP_NoInterpolator             "Error, el interpolador no existe"

#define EINTP_NoInterpolatorAvailable                (interpolator_error_code_start - 13)
#define charEINTP_NoInterpolatorAvailable             "Error, no hay interpoladores disponibles"

#endif