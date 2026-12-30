#ifndef errhwH
#define errhwH

#define EHW_OFFSET			         -100

/* OK, resultado de la operacion correcto, no se ha producido ningun error. */
#define EHW_NONE                    0

/* Error de registro HW, numero de canal, el canal al que se desea acceder esta fuera de
rango. */
#define EHW_CANAL                   EHW_OFFSET - 1

/* Error al abrir el interface de conexión con el Ultrascope. */
#define EHW_INTERFACEOPEN           EHW_OFFSET - 2

/* Error de registro HW, rango, la variable pasada como parametro esta fuera de rango. */
#define EHW_RANGO                   EHW_OFFSET - 3

/* Error al abrir el archivo de configuracion, para los registros HW. */
#define EHW_FILE                    EHW_OFFSET - 4
#define charEHW_FILE             "Error de archivo, acceso al archivo incorrecto"


#endif


