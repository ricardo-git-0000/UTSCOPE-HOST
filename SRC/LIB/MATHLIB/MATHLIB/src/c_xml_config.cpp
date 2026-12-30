// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <time.h>
#include <io.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_xml_config.h"
#include "xml_err.h"
#include "math_error_code.h"
#include "log.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_Config class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_Config::CXML_Config(string file_name)
    : CXML()
{
    if (file_name == "") LoadConfig((char*)MATH_FILE_CONFIG_DEFAULT);
    else LoadConfig((char*)file_name.c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_Config::LoadConfig(string file_name)
{
    int id_frontend = 0, id = 0;
    bool is_frontend = false, multiplexed = false;

    error_ = EMATH_FILE;
    ResetData(&config_);

    // Check for existence.  
    if (_access((char*)file_name.c_str(), 0) == 0)
    {
        // Check for read-write permission.  
        if (_access((char*)file_name.c_str(), 6) == 0)
        {
            CXML::LoadFile(file_name);
            GetData();
        }
    }
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_Config::GetData(void)
{
    pugi::xml_node nodes = CXML::doc_.child(eMathLib_Config);

    GetAttribute_Int32(&nodes.first_child().first_attribute(), pNameARMA_MAT_PREALLOC, &config_.def_ARMA_MAT_PREALLOC);
    GetAttribute_Int32(&nodes.first_child().first_attribute(), pNameARMA_OPENMP_THRESHOLD, &config_.def_ARMA_OPENMP_THRESHOLD);
    GetAttribute_Int32(&nodes.first_child().first_attribute(), pNameARMA_OPENMP_THREADS, &config_.def_ARMA_OPENMP_THREADS);
    GetAttribute_Int32(&nodes.first_child().first_attribute(), pNameARMA_WARN_LEVEL, &config_.def_ARMA_WARN_LEVEL);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_OPTIMISE_BAND, &config_.def_ARMA_OPTIMISE_BAND);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_OPTIMISE_SYM, &config_.def_ARMA_OPTIMISE_SYM);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_OPTIMISE_INVEXPR, &config_.def_ARMA_OPTIMISE_INVEXPR);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_CHECK_CONFORMANCE, &config_.def_ARMA_CHECK_CONFORMANCE);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_CHECK_NONFINITE, &config_.def_ARMA_CHECK_NONFINITE);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_LAPACK, &config_.def_ARMA_USE_LAPACK);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_BLAS, &config_.def_ARMA_USE_BLAS);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_NEWARP, &config_.def_ARMA_USE_NEWARP);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_ARPACK, &config_.def_ARMA_USE_ARPACK);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_SUPERLU, &config_.def_ARMA_USE_SUPERLU);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_HDF5, &config_.def_ARMA_USE_HDF5);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_STD_MUTEX, &config_.def_ARMA_USE_STD_MUTEX);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_OPENMP, &config_.def_ARMA_USE_OPENMP);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_USE_FFTW3, &config_.def_ARMA_USE_FFTW3);
    GetAttribute_Bool(&nodes.first_child().first_attribute(), pNameARMA_64BIT_WORD, &config_.def_ARMA_64BIT_WORD);
    GetAttribute_String(&nodes.first_child().first_attribute(), pNameARMA_SUPERLU_INCLUDE_DIR, &config_.def_ARMA_SUPERLU_INCLUDE_DIR);
    return EXML_NONE;
}
// -----------------------------------------------------------------------------
/*

*/
// -----------------------------------------------------------------------------
int CXML_Config::ResetData(TXML_Config *data)
{
    if (data != NULL)
    {
        data->def_ARMA_WARN_LEVEL.Set(2);
        data->def_ARMA_USE_LAPACK.Set(true);
        data->def_ARMA_USE_BLAS.Set(true);
        data->def_ARMA_USE_NEWARP.Set(true);
        data->def_ARMA_USE_ARPACK.Set(false);
        data->def_ARMA_USE_SUPERLU.Set(false);
        data->def_ARMA_SUPERLU_INCLUDE_DIR.Set("");
        data->def_ARMA_USE_ATLAS.Set(false);
        data->def_ARMA_USE_HDF5.Set(false);
        data->def_ARMA_USE_FFTW3.Set(false);
        data->def_ARMA_USE_OPENMP.Set(false);
        data->def_ARMA_USE_STD_MUTEX.Set(true);
        data->def_ARMA_64BIT_WORD.Set(true);
        data->def_ARMA_OPTIMISE_BAND.Set(true);
        data->def_ARMA_OPTIMISE_SYM.Set(true);
        data->def_ARMA_OPTIMISE_INVEXPR.Set(true);
        data->def_ARMA_CHECK_CONFORMANCE.Set(true);
        data->def_ARMA_CHECK_NONFINITE.Set(true);
        data->def_ARMA_MAT_PREALLOC.Set(16);
        data->def_ARMA_OPENMP_THRESHOLD.Set(320);
        data->def_ARMA_OPENMP_THREADS.Set(8);
    }
    return EMATH_NONE;
}
