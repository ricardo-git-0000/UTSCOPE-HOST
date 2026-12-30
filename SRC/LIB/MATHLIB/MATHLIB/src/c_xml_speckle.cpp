// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <time.h>
#include <io.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_xml_speckle.h"
#include "xml_err.h"
#include "math_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_SPECKLE class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CXML_SPECKLE::CXML_SPECKLE(string file_name)
	   : CXML()
{
int id_frontend = 0, id = 0;
bool is_frontend = false, multiplexed = false;

    error_ = EMATH_FILE;
    fir_.clear();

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
}
// -----------------------------------------------------------------------------
/*

*/
// -----------------------------------------------------------------------------
int CXML_SPECKLE::ResetData(TXML_SPECKLE* data)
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
int CXML_SPECKLE::GetData(void)
{
    pugi::xml_node nodes = CXML::doc_.child(eFIRCompounding);
    pugi::xml_node node, node_base;
    TXML_SPECKLE fir_struct;
    int i, max_coefficients = 0;

    n_coefficients_.Set(0);
    logarithmic_enabled_.Set(false);
    
    for (node_base = nodes; node_base != NULL; node_base = node_base.next_sibling())
    {
        if (strcmp(node_base.name(), eFIRCompounding) == 0)
        {
            for (node = node_base.first_child(); node; node = node.next_sibling())
            {
                if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &n_coefficients_)) {}
                else if (GetAttribute_Bool(&node.first_attribute(), pNameLogarithmic, &logarithmic_enabled_)) {}
            }
        }
    }

    //node = nodes.first_child();
    //GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &n_coefficients_);
    //node = node.next_sibling();
    //GetAttribute_Bool(&node.first_attribute(), pNameLogarithmic, &logarithmic_enabled_);

    for (node_base = nodes.child(eFIR); node_base != NULL; node_base = node_base.next_sibling())
    {
        if (strcmp(node_base.name(), eFIR) == 0)
        {
            ResetData(&fir_struct);
            for (node = node_base.first_child(); node; node = node.next_sibling())
            {
                if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, fir_struct.coefficients)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameFIRFactor, &fir_struct.factor)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameFIRLowFrequency, &fir_struct.low_frequency)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameFIRHighFrequency, &fir_struct.high_frequency)) {}
                else if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &fir_struct.n_coefficients)) {}
                else if (GetAttribute_Float(&node.first_attribute(), pNameFIRWeightingFactor, &fir_struct.weighting_factor)) {}                
            }
            if (n_coefficients_.Value() > 0) fir_struct.n_coefficients.Set(n_coefficients_.Value());
            else
            {
                if (max_coefficients < fir_struct.n_coefficients.Value()) max_coefficients = fir_struct.n_coefficients.Value();
            }
            fir_.push_back(fir_struct);
        }
    }

    node_base = nodes.child(eHILBERT);
    if (strcmp(node_base.name(), eHILBERT) == 0)
    {
        ResetData(&hilbert_);
        for (node = node_base.first_child(); node; node = node.next_sibling())
        {
            if (GetAttribute_ArrayFloat(&node.first_attribute(), pNameFIRCoefficients, hilbert_.coefficients)) {}
            else if (GetAttribute_Float(&node.first_attribute(), pNameFIRFactor, &hilbert_.factor)) {}
            else if (GetAttribute_Float(&node.first_attribute(), pNameFIRLowFrequency, &hilbert_.low_frequency)) {}
            else if (GetAttribute_Float(&node.first_attribute(), pNameFIRHighFrequency, &hilbert_.high_frequency)) {}
            else if (GetAttribute_Int32(&node.first_attribute(), pNameFIRCoeficcientsNumber, &hilbert_.n_coefficients)) {}
        }
    }
    if (n_coefficients_.Value() == 0)
    {
        n_coefficients_.Set(max_coefficients);
        for (i = 0; i < fir_.size(); i++) fir_[i].n_coefficients.Set(max_coefficients);
    }
    return EXML_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_SPECKLE::Coefficients(vector<float> &coefficients, int id_fir)
{
    if (id_fir >= 0 && id_fir < fir_.size() && fir_[id_fir].coefficients.size() > 0)
    {
        coefficients.assign(fir_[id_fir].coefficients.begin(), fir_[id_fir].coefficients.end());
        return (int)coefficients.size();
    }
    return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CXML_SPECKLE::Hilbert(vector<float>& coefficients)
{
    if (hilbert_.coefficients.size() > 0) coefficients.assign(hilbert_.coefficients.begin(), hilbert_.coefficients.end());
    else coefficients.clear();
    return (int)coefficients.size();
}
