// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <time.h>
#include <io.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_xml_wavelet.h"
#include "xml_err.h"
#include "math_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_WAVELET class Methods
// _____________________________________________________________________________
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_WAVELET::CXML_WAVELET()
    : CXML()
{
    if ((error_ = GetError()) != EMATH_NONE) GetData();

    //int id_frontend = 0, id = 0;
    //bool is_frontend = false, multiplexed = false;

    //error_ = EMATH_FILE;

    //// Check for existence.  
    //if (_access((char*)file_name.c_str(), 0) == 0)
    //{
    //    // Check for read-write permission.  
    //    if (_access((char*)file_name.c_str(), 6) == 0)
    //    {
    //        CXML::LoadFile(file_name);
    //        GetData();
    //    }
    //}
}// 
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_WAVELET::CXML_WAVELET(string file_name)
    : CXML(file_name)
{
    if ((error_ = GetError()) == EMATH_NONE) GetData();
    
    //int id_frontend = 0, id = 0;
    //bool is_frontend = false, multiplexed = false;

    //error_ = EMATH_FILE;

    //// Check for existence.  
    //if (_access((char*)file_name.c_str(), 0) == 0)
    //{
    //    // Check for read-write permission.  
    //    if (_access((char*)file_name.c_str(), 6) == 0)
    //    {
    //        CXML::LoadFile(file_name);
    //        GetData();
    //    }
    //}
}
// -----------------------------------------------------------------------------
/*

*/
// -----------------------------------------------------------------------------
int CXML_WAVELET::ResetData(TXML_WAVELET* data)
{
    if (data != NULL)
    {
        data->coefficients.clear();
        data->factor.Set(1);
        data->low_frequency.Set(0);
        data->high_frequency.Set(20);
        data->weighting_factor.Set(1);
    }
    return EMATH_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_WAVELET::GetData(void)
{
    pugi::xml_node nodes = CXML::doc_.child(eWAVELET);
    pugi::xml_node node, node_base;
    //TXML_WAVELET fir_struct;
    //int i, max_coefficients = 0;

    //n_coefficients_.Set(0);
    logarithmic_enabled_.Set(false);
    fir_enabled_after_.Set(false);
    fir_enabled_before_.Set(false);
    hilbert_enabled_.Set(false);
    gain_db_after_.Set(0);
    gain_db_before_.Set(0);
    hilbert_.clear();
    db5_.lowFilter.clear();
	db5_.highFilter.clear();
    db5_.thresholds.clear();
    ResetData(&fir_after_);
    ResetData(&fir_before_);

    for (node_base = nodes; node_base != NULL; node_base = node_base.next_sibling())
    {
        if (strcmp(node_base.name(), eWAVELET) == 0)
        {
            for (node = node_base.first_child(); node; node = node.next_sibling())
            {
                //if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &n_coefficients_)) {}
                if (GetAttribute_Bool(&node.first_attribute(), pNameLogarithmic, &logarithmic_enabled_)) {}
                else if (GetAttribute_Bool(&node.first_attribute(), pNameAfterFIREnabled, &fir_enabled_after_)) {}
                else if (GetAttribute_Bool(&node.first_attribute(), pNameBeforeFIREnabled, &fir_enabled_before_)) {}
                else if (GetAttribute_Bool(&node.first_attribute(), pNameHilbertEnabled, &hilbert_enabled_)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameAfterGain_dB, &gain_db_after_)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameBeforeGain_dB, &gain_db_before_)) {}
            }
        }
    }

    //node = nodes.first_child();
    //GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &n_coefficients_);
    //node = node.next_sibling();
    //GetAttribute_Bool(&node.first_attribute(), pNameLogarithmic, &logarithmic_enabled_);

    for (node_base = nodes.child(eWAVELET_db5); node_base != NULL; node_base = node_base.next_sibling())
    {
        if (strcmp(node_base.name(), eWAVELET_db5) == 0)
        {
            for (node = node_base.first_child(); node; node = node.next_sibling())
            {
                if (GetAttribute_ArrayDouble(&node.first_attribute(), pNameHighWavelet_db5, db5_.highFilter)) {}
                else if (GetAttribute_ArrayDouble(&node.first_attribute(), pNameHighWavelet_db5, db5_.highFilter)) {}
                else if (GetAttribute_ArrayDouble(&node.first_attribute(), pNameThresholdsWavelet_db5, db5_.thresholds)) {}                
            }
        }
    }

    if (fir_enabled_after_.Value())
    {
        for (node_base = nodes.child(eAfterFIR); node_base != NULL; node_base = node_base.next_sibling())
        {
            if (strcmp(node_base.name(), eAfterFIR) == 0)
            {
                for (node = node_base.first_child(); node; node = node.next_sibling())
                {
                    if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, fir_after_.coefficients)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRFactor, &fir_after_.factor)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRLowFrequency, &fir_after_.low_frequency)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRHighFrequency, &fir_after_.high_frequency)) {}
                    else if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &fir_after_.n_coefficients)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRWeightingFactor, &fir_after_.weighting_factor)) {}
                }
            }
        }
    }
    if (fir_enabled_before_.Value())
    {
        for (node_base = nodes.child(eBeforeFIR); node_base != NULL; node_base = node_base.next_sibling())
        {
            if (strcmp(node_base.name(), eBeforeFIR) == 0)
            {
                for (node = node_base.first_child(); node; node = node.next_sibling())
                {
                    if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, fir_before_.coefficients)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRFactor, &fir_before_.factor)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRLowFrequency, &fir_before_.low_frequency)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRHighFrequency, &fir_before_.high_frequency)) {}
                    else if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &fir_before_.n_coefficients)) {}
                    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRWeightingFactor, &fir_before_.weighting_factor)) {}
                }
            }
        }
    }

    //if (hilbert_enabled_.Value())
    {
        node_base = nodes.child(eHILBERT);
        if (strcmp(node_base.name(), eHILBERT) == 0)
        {
            for (node = node_base.first_child(); node; node = node.next_sibling())
            {
                if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, hilbert_)) {}
            }
            //ResetData(&hilbert_);
            //for (node = node_base.first_child(); node; node = node.next_sibling())
            //{
            //    if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, hilbert_.coefficients)) {}
            //    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRFactor, &hilbert_.factor)) {}
            //    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRLowFrequency, &hilbert_.low_frequency)) {}
            //    else if (GetAttribute_Float(&node.first_attribute(), pNameFIRHighFrequency, &hilbert_.high_frequency)) {}
            //    else if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &hilbert_.n_coefficients)) {}
            //}
        }
    }
    return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//template<typename T>
//int CXML_WAVELET::Coefficients(vector<T>& coefficients)
//{
//    if (fir_.coefficients.size() > 0)
//    {
//        coefficients.assign(fir_.coefficients.begin(), fir_.coefficients.end());
//        return (int)coefficients.size();
//    }
//    return 0;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//template<typename T>
//int CXML_WAVELET::Hilbert(vector<T>& coefficients)
//{
//    if (hilbert_.coefficients.size() > 0) coefficients.assign(hilbert_.coefficients.begin(), hilbert_.coefficients.end());
//    else coefficients.clear();
//    return (int)coefficients.size();
//}