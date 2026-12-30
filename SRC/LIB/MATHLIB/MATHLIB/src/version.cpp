// -----------------------------------------------------------------------------
/**
 @file version.cpp

 @brief Este archivo contiene la implementación de las funciones de interpolación de una imagen UT.
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <stdio.h>
#include <string.h>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "version.h"
#include "mathlib.h"
#include "math_error_code.h"
//#include "log.h"
#include "armadillo"
#include "openblas_config.h"
#include "arma_version.hpp"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================
// -----------------------------------------------------------------------------
/**
 Devuelve la versión de la librería.

 @param[out] data    Puntero a la zona de memoria donde se devuelve la cadena de caracteres
                     que contiene la versión de la librería.
                     El tamaño mínimo de la memoria necesaria para devolver los datos de la versión es de 20 Bytes.

 @param[in] mem_size Tamaño de la memoria disponible en el puntero 'data'.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
void MATH_LibraryVersion(char* version)
{
    sprintf(version, "%s.%s.%s.%s %s", MATH_VERSION_MAJOR, MATH_VERSION_MINOR, MATH_VERSION_RELEASE, MATH_VERSION_BUILD, MATH_VERSION_DATE);


    //strcpy(version, MATH_VERSION_MAJOR);
    //strcat(version, ".");
    //strcat(version, MATH_VERSION_MINOR);
    //strcat(version, ".");
    //strcat(version, MATH_VERSION_RELEASE);
    //strcat(version, ".");
    //strcat(version, MATH_VERSION_BUILD);
    //strcat(version, " ");
    //strcat(version, MATH_VERSION_DATE);
    //return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la versión de la librería.

 @param[out] data    Puntero a la zona de memoria donde se devuelve la cadena de caracteres
                     que contiene la versión de la librería.
                     El tamaño mínimo de la memoria necesaria para devolver los datos de la versión es de 20 Bytes.

 @param[in] mem_size Tamaño de la memoria disponible en el puntero 'data'.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
void MATH_AlgebraLibraryVersion(char* version)
{
    sprintf(version, "%d.%d.%d - %s", ARMA_VERSION_MAJOR, ARMA_VERSION_MINOR, ARMA_VERSION_PATCH, ARMA_VERSION_NAME);
    //return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**
 Devuelve la versión de la librería.

 @param[out] data    Puntero a la zona de memoria donde se devuelve la cadena de caracteres
                     que contiene la versión de la librería.
                     El tamaño mínimo de la memoria necesaria para devolver los datos de la versión es de 20 Bytes.

 @param[in] mem_size Tamaño de la memoria disponible en el puntero 'data'.

 @return Ver códigos de error.
*/
// -----------------------------------------------------------------------------
void MATH_BLASLibraryVersion(char* version)
{
    arma::arma_config cfg;

    if (cfg.blas) sprintf(version, "%s", OPENBLAS_VERSION);
    //if (cfg.blas) strcpy(version, OPENBLAS_VERSION);
    else sprintf(version, "NONE");
    //return EMATH_NONE;
}
