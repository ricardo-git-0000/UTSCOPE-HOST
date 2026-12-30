#ifndef interplibH
#define interplibH

// _____________________________________________________________________________
// ------ C O N S T A N T   D E F I N I T I O N
// =============================================================================

#ifdef _WIN32
#ifdef _DLLCode
#define _TYPE __declspec (dllexport)
#else
#define _TYPE __declspec (dllimport)
#endif
#endif

// _____________________________________________________________________________
// ------ F U N C T I O N S   P R O T O T Y P E
// =============================================================================

#ifdef __cplusplus
extern "C"
{
#endif

// _____________________________________________________________________________
// ------ Interpolator Functions
// =============================================================================

int _TYPE INTP_InfoLibraryVersion(char* data, int mem_size);
      
int _TYPE INTP_GetError (int error_code, char *str);

int _TYPE INTP_Create (int size_ratio, int orthogonal_data_format_orientation, int data_format_rows);

int _TYPE INTP_Config (int size_ratio, int orthogonal_data_format_orientation, int data_format_rows, int handle);

int _TYPE INTP_Delete (int handle);

int _TYPE INTP_GetType (int handle);

int _TYPE INTP_ResizeCanvas (int x_canvas_size, int y_canvas_size, int handle);

int _TYPE INTP_ResizeData (int n_samples, int n_ascan, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance, int handle);

int _TYPE INTP_ResizeDataSquare(int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, int handle);

int _TYPE INTP_SetInterpolatorEnabled (int data, int handle);

int _TYPE INTP_GetInterpolatorEnabled (int handle);

int _TYPE INTP_SetSignedData (int data, int handle);

int _TYPE INTP_ImageRender (short int *data, unsigned long n_data, int handle);

int _TYPE INTP_GetLine (short int *image, int size_image, short int *line, int size_line, int id_line, int handle);

int _TYPE INTP_Paint_int16 (unsigned char *image, unsigned long size_image, short int *data, unsigned long n_data, int handle);

int _TYPE INTP_Paint_int8 (unsigned char *image, unsigned long size_image, __int8 *data, unsigned long n_data, int handle);

int _TYPE INTP_PaintLine (unsigned char *line, unsigned long size_line, int id_line, int handle);

int _TYPE INTP_SetPaletteSignalAmplitude(float range_min, float range_max, int handle);

int _TYPE INTP_SetPaletteCoefficients(float a, float b, int handle);

int _TYPE INTP_SetInterpolate(int data, int handle);

int _TYPE INTP_GetInterpolate(int handle);

int _TYPE INTP_GetPixelToPosition (int pixel_x, int pixel_y, int *position_x, int *position_y, int handle);

int _TYPE INTP_GetPixelToDataIndex(int pixel_x, int pixel_y, int* position_x, int* position_y, int* sample_index, int handle);

int _TYPE INTP_GetPositionToDataIndex(int position_x, int position_y, int handle);

int _TYPE INTP_GetPositionToPixel (int position_x, int position_y, int *pixel_x, int *pixel_y, int position_zoom, int handle);

int _TYPE INTP_GetPositionYToPixel(unsigned short* position_y, int* pixel_x, int* pixel_y, int n_data, bool position_zoom, int handle);

int _TYPE INTP_GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index, int handle);

int _TYPE INTP_GetXYLinePositionToPixel (int position_x, int *pixel_x, int *pixel_y, int size_mem, int handle);

int _TYPE INTP_GetXYLinePositionToPixelSize (int position_x, int handle);

int _TYPE INTP_GetYXLinePositionToPixel (int position_y, int *pixel_x, int *pixel_y, int size_mem, int handle);

int _TYPE INTP_GetYXLinePositionToPixelSize (int position_y, int handle);

int _TYPE INTP_GetCanvasLimits (int *x_pixel_min, int *x_pixel_max, int *y_pixel_min, int *y_pixel_max, int *x_canvas_size, int *y_canvas_size, int handle);

int _TYPE INTP_GetImageLimits (int *x_data_min, int *x_data_max, int *y_data_min, int *y_data_max, int *x_image_size, int *y_image_size, int handle);

int _TYPE INTP_GetAxisLimits (float *x_axis_min, float *x_axis_max, float *y_axis_min, float *y_axis_max, int handle);

int _TYPE INTP_ZoomIn (int x_pixel_center, int y_pixel_center, int handle);

int _TYPE INTP_Zoom(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle);

int _TYPE INTP_Zoom_X(int x_start_position, int x_end_position, int handle);

int _TYPE INTP_Zoom_Y(int y_start_position, int y_end_position, int handle);

int _TYPE INTP_Zoom_XY(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle);

int _TYPE INTP_ZoomOut (int x_pixel_center, int y_pixel_center, int handle);

int _TYPE INTP_ZoomReset (int handle);

int _TYPE INTP_Zoomed(int handle);

int _TYPE INTP_AllowMove(int handle);

int _TYPE INTP_SetHorizontalMirror (int data, int handle);

int _TYPE INTP_GetHorizontalMirror (int handle);

int _TYPE INTP_SetVerticalMirror (int data, int handle);

int _TYPE INTP_GetVerticalMirror (int handle);

int _TYPE INTP_SetAspectRatio (int data, int handle);

int _TYPE INTP_GetAspectRatio (int handle);

int _TYPE INTP_SetOrthogonalDataOrientation (int data, int handle);

int _TYPE INTP_GetOrthogonalDataOrientation (int handle);

int _TYPE INTP_GetSampleIndex (int sample, int line, int handle);

int _TYPE INTP_SetBeamformer (int n_parallel_lines, int n_beamformers, int handle);

void _TYPE INTP_SetParallelLinesBlock(int data, int handle);

int _TYPE INTP_MoveImage(int x, int y, int handle);

int _TYPE INTP_StartMoveImage(int move_image_x, int move_image_y, int handle);

int _TYPE INTP_EnableImageFilterMean(int kernel_x, int kernel_y, int handle);

int _TYPE INTP_DisableImageFilterMean(int handle);

int _TYPE INTP_EnableImageFilterMedian(int kernel_x, int kernel_y, int handle);

int _TYPE INTP_DisableImageFilterMedian(int handle);

int _TYPE INTP_SetImageFilterMean(int enabled, int kernel_x, int kernel_y, int handle);

int _TYPE INTP_SetImageFilterMedian(int enabled, int kernel_x, int kernel_y, int handle);

int _TYPE INTP_GetImageFilterMedian(int handle);

int _TYPE INTP_GetImageFilterMean(int handle);

int _TYPE INTP_GetImageFilterMedianKernel(int* kernel_x, int* kernel_y, int handle);

int _TYPE INTP_GetImageFilterMeanKernel(int* kernel_x, int* kernel_y, int handle);

int _TYPE INTP_SetLineToPosition(unsigned short* data, int n_data, int handle);

void INTP_LogOpen(void);

void INTP_LogClose(void);

// _____________________________________________________________________________
// ------ SITAU Statistics Functions
// =============================================================================

void _TYPE INTP_CreateStatistics(void);

void _TYPE INTP_DeleteStatistics(void);

void _TYPE INTP_StatisticsReset(void);

void _TYPE INTP_DataRate_ImagePaint(char* data);

#ifdef __cplusplus
}
#endif

#endif
