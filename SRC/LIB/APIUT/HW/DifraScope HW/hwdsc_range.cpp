//---------------------------------------------------------------------------
#include "hwdsc_range.h"
#include "hwdsc_reg.h"
#include "hwdsc_config.h"
#include "hwdsc.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMaxRFFilter (void)
{
   if (gb_dsc_bandwidth_system == 1)
	   return DSC_MAX_LF_FIRFilter_Frequency;
   else return DSC_MAX_STD_FIRFilter_Frequency;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMinRFFilter (void)
{
   if (gb_dsc_bandwidth_system == 1)
	   return DSC_MIN_LF_FIRFilter_Frequency;
   return DSC_MIN_STD_FIRFilter_Frequency;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_RangeMaxDecimationFactor (void)
{
   if (gb_dsc_bandwidth_system == 2) return DSC_MAX_STD_DecimationFactor;
   else if (gb_dsc_bandwidth_system == 1) return DSC_MAX_LF_DecimationFactor;
   else return DSC_MAX_DecimationFactor;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int DSC_RangeMinDecimationFactor (void)
{
   if (gb_dsc_bandwidth_system == 1)
	   return DSC_MIN_LF_DecimationFactor;
   return DSC_MIN_STD_DecimationFactor;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMaxSamplingFrequency (void)
{
   return (float)DSC_FCLK / (float)DSC_RangeMinDecimationFactor();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMinSamplingFrequency (void)
{
   return (float)DSC_FCLK / (float)DSC_RangeMaxDecimationFactor();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMaxPulseWidth (void)
{
   if (gb_dsc_bandwidth_system == 2)
	   return DSC_MAX_STD_PulseWidth;
   return DSC_MAX_LF_PulseWidth;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float DSC_RangeMinPulseWidth (void)
{
   return DSC_MIN_STD_PulseWidth;
}


