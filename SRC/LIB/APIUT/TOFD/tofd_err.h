#ifndef tofd_errH
#define tofd_errH

#define tofd_offset 0

// OK, resultado de la operacion correcto, no se ha producido ningun error.
#define ETOFD_NONE            0

// Error, PCS value is greater than TOF distance.
#define ETOFD_PCS             (tofd_offset - 1)
#define charETOFD_PCS 	      "PCS value is greater than TOF distance."

//Error en la reserva de memoria
#define ETOFD_MEM             (tofd_offset - 2)
#define charETOFD_MEM         "Error en la reserva de memoria dinámica"

// Error, rango de datos no valido
#define ETOFD_RANGE           (tofd_offset - 3)
#define charETOFD_RANGE       "Error: Rango de datos no válido"

#define ETOFD_NoDataToCalc           (tofd_offset - 4)
#define charETOFD_NoDataToCalc       "Error: No data for the calculation."

#define ETOFD_NoResult           (tofd_offset - 5)
#define charETOFD_NoResult       "Error: There is not any calculation result."

#endif

