// -----------------------------------------------------------------------------
/**
 @file interplib.cpp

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

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "interplib.h"
#include "c_interpolator.h"
#include "c_interpolator_type.h"
#include "log.h"
#include "interpolator_error_code.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

vector<CInterpolator *> gb_interpolator;
int gb_next_handle = 0;
int gb_handle[INTP_MAX_HANDLE];

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Create (int size_ratio, int orthogonal_data_format_orientation, int data_format_rows)
{
CInterpolator *interpolator = NULL;
int i, handle = -1;

   INTP_LogOpen();
   if (gb_interpolator.size() == 0)
   {
      for (i=0; i<INTP_MAX_HANDLE; i++) gb_handle[i] = -1;
   } 

   for (i=0; i<INTP_MAX_HANDLE && handle == -1; i++)
   {
      if (gb_handle[i] == -1) handle = i;
   }
   if (handle < 0) return ELOG(charEINTP_NoInterpolatorAvailable, EINTP_NoInterpolatorAvailable);

   interpolator = new CInterpolator(size_ratio == 1, orthogonal_data_format_orientation == 1, data_format_rows == 1);
   interpolator->SetHandle(handle);
   gb_interpolator.push_back(interpolator);
   gb_handle[handle] = (int)gb_interpolator.size() - 1;

   return handle;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Delete (int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      delete gb_interpolator[gb_handle[handle]];
      gb_interpolator[gb_handle[handle]] = NULL;
      gb_interpolator.erase(gb_interpolator.begin() + gb_handle[handle]);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ResizeCanvas (int x_canvas_size, int y_canvas_size, int handle)
{
int result, id;

   if (handle < INTP_MAX_HANDLE)
   {
      id = gb_handle[handle];
      if (id >= 0 && id < gb_interpolator.size()) 
      {
         if ((result = gb_interpolator[id]->ResizeCanvas (x_canvas_size, y_canvas_size)) < 0)
            return RLOG(result);
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ResizeData (int n_samples, int n_ascan, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance, int handle)
{
int result, id;

   if (handle < INTP_MAX_HANDLE)
   {
      id = gb_handle[handle];
      if (id >= 0 && id < gb_interpolator.size()) 
      {
         if ((result = gb_interpolator[id]->ResizeData ( n_samples,
                  n_ascan,
                  start_range,
                  entry_point_axis_line,
                  entry_point_axis_data,
                  entry_point_angle,
                  samples_distance)) < 0)
         return RLOG(result);
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ResizeDataSquare(int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, int handle)
{
int result, id;

   if (handle < INTP_MAX_HANDLE)
   {
      id = gb_handle[handle];
      if (id >= 0 && id < gb_interpolator.size()) 
      {
         if ((result = gb_interpolator[id]->ResizeData (n_samples, n_lines, start_samples_axis, resolution_samples_axis, start_lines_axis, resolution_lines_axis)) < 0)
         return RLOG(result);
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetInterpolatorEnabled (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetInterpolatorEnabled (data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetSignedData (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetSignedData (data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetInterpolatorEnabled (int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      return gb_interpolator[gb_handle[handle]]->GetInterpolatorEnabled() ? 1 : 0;
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ImageRender (short int *data, unsigned long n_data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->ImageRender_int16 (data, n_data)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetLine (short int *image, int size_image, short int *line, int size_line, int id_line, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetLine (image, size_image, line, size_line, id_line)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Paint_int16 (unsigned char *image, unsigned long size_image, short int *data, unsigned long n_data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Paint_int16 (image, size_image, data, n_data)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Paint_int8 (unsigned char *image, unsigned long size_image, __int8 *data, unsigned long n_data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Paint_int8 (image, size_image, data, n_data)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int _TYPE INTP_PaintLine (unsigned char *line, unsigned long size_line, int id_line, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->PaintLine (line, size_line, id_line)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetPaletteSignalAmplitude(float range_min, float range_max, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      gb_interpolator[gb_handle[handle]]->SetPaletteSignalAmplitude(range_min, range_max);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetPaletteCoefficients(float a, float b, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      gb_interpolator[gb_handle[handle]]->SetPaletteCoefficients(a, b);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Config (int size_ratio, int orthogonal_data_format_orientation, int data_format_rows, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Config (size_ratio, orthogonal_data_format_orientation, data_format_rows)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetInterpolate(int data, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      gb_interpolator[gb_handle[handle]]->SetInterpolate (data == 1);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetInterpolate(int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
      return gb_interpolator[gb_handle[handle]]->GetInterpolate() ? 1 : 0;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPixelToPosition (int pixel_x, int pixel_y, int *position_x, int *position_y, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPixelToPosition (pixel_x, pixel_y, position_x, position_y)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPixelToDataIndex(int pixel_x, int pixel_y, int* position_x, int* position_y, int* sample_index, int handle)
{
   int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPixelToDataIndex(pixel_x, pixel_y, position_x, position_y, sample_index)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPositionToDataIndex(int position_x, int position_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPositionToDataIndex(position_x, position_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPositionToPixel (int position_x, int position_y, int *pixel_x, int *pixel_y, int position_zoom, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPositionToPixel (position_x, position_y, pixel_x, pixel_y, position_zoom == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPositionYToPixel(unsigned short * position_y, int* pixel_x, int* pixel_y, int n_data, bool position_zoom, int handle)
{
   int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPositionYToPixel(position_y, pixel_x, pixel_y, n_data, position_zoom == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetPositionToValue (position_x, position_y, value_x, value_y, value_path, sample_index)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetXYLinePositionToPixel (int position_x, int *pixel_x, int *pixel_y, int size_mem, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      return gb_interpolator[gb_handle[handle]]->GetLinePositionToPixel_XY (pixel_x, pixel_y, size_mem, position_x);
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetXYLinePositionToPixelSize (int position_x, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      return gb_interpolator[gb_handle[handle]]->GetSizeLinePositionToPixel_XY (position_x);
   return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetYXLinePositionToPixel (int position_y, int *pixel_x, int *pixel_y, int size_mem, int handle)
{
int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetLinePositionToPixel_YX (pixel_x, pixel_y, size_mem, position_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetYXLinePositionToPixelSize (int position_y, int handle)
{
int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetSizeLinePositionToPixel_YX (position_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetCanvasLimits (int *x_pixel_min, int *x_pixel_max, int *y_pixel_min, int *y_pixel_max, int *x_canvas_size, int *y_canvas_size, int handle)
{
CInterpolator *interpolator = NULL;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      interpolator = gb_interpolator[gb_handle[handle]];
   if (interpolator != NULL)
   {
      if (x_pixel_min != NULL) *x_pixel_min = interpolator->GetCanvasPixelMin_X();
      if (x_pixel_max != NULL) *x_pixel_max = interpolator->GetCanvasPixelMax_X();
      if (y_pixel_min != NULL) *y_pixel_min = interpolator->GetCanvasPixelMin_Y();
      if (y_pixel_max != NULL) *y_pixel_max = interpolator->GetCanvasPixelMax_Y();
      if (x_canvas_size != NULL) *x_canvas_size = interpolator->GetCanvasSize_X();
      if (y_canvas_size != NULL) *y_canvas_size = interpolator->GetCanvasSize_Y();   
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetImageLimits (int *x_data_min, int *x_data_max, int *y_data_min, int *y_data_max, int *x_image_size, int *y_image_size, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetImageLimits (x_data_min, x_data_max, y_data_min, y_data_max, x_image_size, y_image_size)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetAxisLimits (float *x_axis_min, float *x_axis_max, float *y_axis_min, float *y_axis_max, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetAxisLimits (x_axis_min, x_axis_max, y_axis_min, y_axis_max)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ZoomIn (int x_pixel_center, int y_pixel_center, int handle)
{
int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->ZoomIn (x_pixel_center, y_pixel_center)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int INTP_ZoomInPosition(int start_paint_line, int end_paint_line, int start_paint_sample, int end_paint_sample, int handle)
//{
//   int result = EINTP_NONE;
//
//   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
//   {
//      if ((result = gb_interpolator[gb_handle[handle]]->ZoomIn(start_paint_line, end_paint_line, start_paint_sample, end_paint_sample)) < 0)
//         return RLOG(result);
//   }
//   return result;
//}
int INTP_Zoom(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Zoom(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Zoom_X(int x_start_position, int x_end_position, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Zoom_X(x_start_position, x_end_position)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Zoom_Y(int y_start_position, int y_end_position, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Zoom_Y(y_start_position, y_end_position)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Zoom_XY(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->Zoom_XY(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ZoomOut (int x_pixel_center, int y_pixel_center, int handle)
{
int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->ZoomOut (x_pixel_center, y_pixel_center)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_ZoomReset (int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->ZoomReset()) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_Zoomed(int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
      return gb_interpolator[gb_handle[handle]]->Zoomed() ? 1 : 0;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_AllowMove(int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
      return gb_interpolator[gb_handle[handle]]->AllowMove() ? 1 : 0;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetHorizontalMirror (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetHorizontalMirror(data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetHorizontalMirror (int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      result = gb_interpolator[gb_handle[handle]]->GetHorizontalMirror() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetVerticalMirror (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetVerticalMirror(data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetVerticalMirror (int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      result = gb_interpolator[gb_handle[handle]]->GetVerticalMirror() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetAspectRatio (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetAspectRatio(data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetAspectRatio (int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      result = gb_interpolator[gb_handle[handle]]->GetAspectRatio() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetOrthogonalDataOrientation (int data, int handle)
{
int result;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetOrthogonalDataOrientation(data == 1)) < 0)
         return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetOrthogonalDataOrientation (int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      result = gb_interpolator[gb_handle[handle]]->GetOrthogonalDataOrientation() ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetSampleIndex (int sample, int line, int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      result = gb_interpolator[gb_handle[handle]]->GetSampleIndex(sample, line);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetBeamformer (int n_parallel_lines, int n_beamformers, int handle)
{
int result = 0;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
      if ((result = gb_interpolator[gb_handle[handle]]->SetBeamformer (n_parallel_lines, n_beamformers)) < 0)
         return RLOG(result);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void INTP_SetParallelLinesBlock(int data, int handle)
{
   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
      gb_interpolator[gb_handle[handle]]->SetParallelLinesBlock(data);
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetType (int handle)
{
int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size()) 
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetType()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_MoveImage(int x, int y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->MoveImage(x, y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_StartMoveImage(int move_image_x, int move_image_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->StartMoveImage(move_image_x, move_image_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_EnableImageFilterMean(int kernel_x, int kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->EnableImageFilterMean(kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_EnableImageFilterMedian(int kernel_x, int kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->EnableImageFilterMedian(kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_DisableImageFilterMean(int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->DisableImageFilterMean()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_DisableImageFilterMedian(int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->DisableImageFilterMedian()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetImageFilterMean(int enabled, int kernel_x, int kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetImageFilterMean(enabled ? 1 : 0, kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetImageFilterMedian(int enabled, int kernel_x, int kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetImageFilterMedian(enabled ? 1 : 0, kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetImageFilterMedian(int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetImageFilterMedian()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetImageFilterMean(int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetImageFilterMean()) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetImageFilterMedianKernel(int *kernel_x, int *kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetImageFilterMedianKernel(kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_GetImageFilterMeanKernel(int* kernel_x, int* kernel_y, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->GetImageFilterMeanKernel(kernel_x, kernel_y)) < 0)
         return RLOG(result);
   }
   return result;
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
int INTP_InfoLibraryVersion(char* data, int mem_size)
{
   if (mem_size < INTP_VERSION_SIZE) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   strcpy(data, INTP_VERSION_MAJOR);
   strcat(data, ".");
   strcat(data, INTP_VERSION_MINOR);
   strcat(data, ".");
   strcat(data, INTP_VERSION_RELEASE);
   strcat(data, ".");
   strcat(data, INTP_VERSION_BUILD);
   strcat(data, " ");
   strcat(data, INTP_VERSION_DATE);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int INTP_SetLineToPosition(unsigned short* data, int n_data, int handle)
{
   int result = EINTP_NONE;

   if (handle < INTP_MAX_HANDLE && gb_handle[handle] >= 0 && gb_handle[handle] < gb_interpolator.size())
   {
      if ((result = gb_interpolator[gb_handle[handle]]->SetLineToPosition(data, n_data)) < 0)
         return RLOG(result);
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void INTP_LogOpen(void)
{
   char str[255];

   INTP_InfoLibraryVersion(str, 255);
   LOG_Open(str);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void INTP_LogClose(void)
{
   LOG_Close();
}





