#ifndef c_interpolatorH
#define c_interpolatorH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <Menus.hpp>

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <ExtDlgs.hpp>
#endif

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_interpolator_type.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define INTP_VERSION_MAJOR		"1"
#define INTP_VERSION_MINOR		"0"
#define INTP_VERSION_RELEASE	"0"
#define INTP_VERSION_BUILD		"3"
#define INTP_VERSION_DATE		"(03/09/2022)"

#define INTP_VERSION_SIZE		30

#define INTERPOLATOR_ANGULAR           0 
#define INTERPOLATOR_ANGULAR_SQUARE    1
#define INTERPOLATOR_SQUARE            2

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

// _____________________________________________________________________________
// ------ CXML_CONFIG class
// _____________________________________________________________________________
// =============================================================================
class CInterpolator
{
private:

   bool enabled_;
   bool interpolator_updated_;
   int handle_;
   int n_samples_;
   int n_ascan_;
   int type_;
   bool image_filter_mean_;
   bool image_filter_median_;
   bool image_filter_median_mean_;
   int image_filter_mean_kernel_x_;
   int image_filter_mean_kernel_y_;
   int image_filter_median_kernel_x_;
   int image_filter_median_kernel_y_;

   int start_paint_ascan_zoomed_;
	int end_paint_ascan_zoomed_;
   int start_paint_sample_zoomed_;
	int end_paint_sample_zoomed_;
	int n_paint_ascan_zoomed_;
	int n_paint_samples_zoomed_;

   bool orthogonal_data_format_orientation_; // view_lines_horizontal_ = true  : Las señales se representan en horizontal
                                             // view_lines_horizontal_ = false : Las señales se representan en vertical
   bool data_format_rows_; // data_format_lines_ = true  : Los datos se almacenan por señales
                           // data_format_lines_ = false : Los datos se almacenan por muestras

   vector<float> entry_point_axis_line_;
   vector<float> entry_point_axis_data_;
   vector<float> entry_point_angle_;
   vector<float> entry_point_angle_sin_;
   vector<float> entry_point_angle_cos_;
   vector<unsigned short> line_to_position_;

   vector<int> first_cutting_vertical_line_;
   vector<int> last_cutting_vertical_line_;

   int y_pixel_min_;
   int y_pixel_max_;
   int x_pixel_min_;
   int x_pixel_max_;

   bool interpolate_;
   bool zoomed_;
   bool horizontal_mirror_;
   bool vertical_mirror_;

   float a_;
   float b_;
   float sw_gain_;
   float start_range_;
   vector<float> samples_distance_;
   int x_size_canvas_;
   int y_size_canvas_;
   bool aspect_ratio_;
   bool signed_data_;

   unsigned int n_data_image_;

   vector<unsigned char> bitmap_;

   T_Interpolator image_;
   T_Interpolator image_zoomed_;

   float zoomed_factor_;
   float zoomed_factor_delta_;
   int x_pixel_center_;
   int y_pixel_center_;

   // SQUARE ANGULAR IMAGE
   float sqr_entry_point_angle_sin_;
   float sqr_entry_point_angle_cos_;
   float sqr_entry_point_axis_data_;
   float sqr_start_axis_data_;
   float sqr_end_axis_data_;

   int sqr_first_cutting_vertical_line_;
   int sqr_last_cutting_vertical_line_;

   float sqr_vf;
   float sqr_vi;
   vector<float> sqr_samples_distance_canvas_;

   // Variables auxiliares
   vector<float> vi;
   vector<float> vf;
   vector<float> hi;
   //vector<int> hi_int;
   vector<float> hf;
   vector<vector<float> > samples_distance_canvas_;
   vector<float> a;
   float sqr_a;
   vector<float> b;
   vector<float> ai;
   vector<float> bi;
   vector<float> af;
   vector<float> bf;
   vector<float> ap;
   float sqr_ap;
   vector<int> lines_cutting_ascan;
   TDatosInterpoladorGenerico interpolator_data;

   vector<int> n_lines_block_;
   vector<unsigned long> offset_block_;
   int n_parallel_lines_;
   int n_parallel_lines_block_;
   int n_bf_parallel_lines_block_;
   int n_beamformers_;

   int move_image_x_;
   int move_image_y_;
   int last_move_x_;
   int last_move_y_;

   vector<unsigned char> filt_image_;

public:

   // -- c_math.cpp
   void QuickSort(unsigned char* array, int low, int high);

   int ImageFilteringMedian(unsigned char* image);

   int ImageFilteringMean(unsigned char* image);

   int ImageFilteringMedianMean(unsigned char* image);
   // -- c_math.cpp

   CInterpolator (bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows);

   int SetLineToPosition(unsigned short* data, int n_data);

   int DelPinToChannel(void);

   int SetInterpolatorEnabled(bool data);

   int EnableImageFilterMean(int kernel_x, int kernel_y);

   int SetImageFilterMean(bool enabled, int kernel_x, int kernel_y);

   int DisableImageFilterMean(void);

   int EnableImageFilterMedian(int kernel_x, int kernel_y);

   int SetImageFilterMedian(bool enabled, int kernel_x, int kernel_y);

   int DisableImageFilterMedian(void);

   bool GetImageFilterMean(void) { return image_filter_mean_ || image_filter_median_mean_; }

   bool GetImageFilterMedian(void) { return image_filter_median_ || image_filter_median_mean_;}

   int GetImageFilterMeanKernel(int* kernel_x, int* kernel_y);

   int GetImageFilterMedianKernel(int* kernel_x, int* kernel_y);

   int SetSignedData(bool data);

   bool GetInterpolatorEnabled(void) {return enabled_;}

   void SetHandle (int data) {handle_ = data;}

   int GetHandle (void) {return handle_;}

   int IsHandle (int data) {return data == handle_ ? 1 : 0;}

   int Config (bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows);

   void SetInterpolate (bool data);

   bool GetInterpolate(void) {return interpolate_;}

   int GetType(void) {return type_;}

   int UpdateResizeCanvas (void);
   int ResizeCanvas (int x_size_canvas, int y_size_canvas);

   int SetSizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance);
   int SetSizeData (int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis);
   int UpdateResizeData (void);
   int ResizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance);
   int ResizeData (int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis);

   int StartMoveImage(int move_image_x, int move_image_y);
   int MoveImage(int x, int y);

   int Zoom (int x_pixel_center, int y_pixel_center, float zoomed_factor);
   int ZoomIn (int x_pixel_center, int y_pixel_center);
   int ZoomOut (int x_pixel_center, int y_pixel_center);
   int Zoom(int x_start_position, int x_end_position, int y_start_position, int y_end_position);
   int Zoom_X(int x_start_position, int x_end_position);
   int Zoom_Y(int y_start_position, int y_end_position);
   int Zoom_XY(int x_start_position, int x_end_position, int y_start_position, int y_end_position);
   //int ZoomIn(int start_paint_ascan, int end_paint_ascan, int start_paint_sample, int end_paint_sample);
   int ZoomReset (void);
   bool Zoomed(void) {return zoomed_;}

   int HorizontalMirror (T_Interpolator *img);
   int SetHorizontalMirror (bool data);
   bool GetHorizontalMirror (void) {return horizontal_mirror_;}

   int VerticalMirror (T_Interpolator *img);
   int SetVerticalMirror (bool data);
   bool GetVerticalMirror (void) {return vertical_mirror_;}

   int SetAspectRatio (bool data);
   bool GetAspectRatio (void) {return aspect_ratio_;}

   int SetOrthogonalDataOrientation (bool data);
   bool GetOrthogonalDataOrientation (void) {return orthogonal_data_format_orientation_;}

   int HorizontalVerticalMirror (T_Interpolator *img);

   int GetData (  vector<TDatosInterpoladorGenerico> &interpolator,
                  vector<vector<T_Point> > &pixel_to_position,
                  vector<vector<T_Point> > &position_to_pixel_xy,
                  vector<vector<T_Point> > &position_to_pixel_yx);

   int GetSampleIndex (int samples, int line);
   int SetBeamformer (int n_parallel_lines, int n_beamformers);
   void SetParallelLinesBlock(int data) {n_parallel_lines_block_ = data;}

   int PixelPosition_NonOrthogonal (T_Interpolator *img);
   int PositionPixel (T_Interpolator *img);
   int PositionPixel_HorizontalMirror (T_Interpolator *img);
   int PositionPixel_VerticalMirror (T_Interpolator *img);
   int PositionPixel_HorizontalVerticalMirror (T_Interpolator *img);

   int PixelPosition_Orthogonal (T_Interpolator *img);
   //int PositionPixel_Orthogonal (T_Interpolator *img);
   //int PositionPixel_Orthogonal_HorizontalMirror (T_Interpolator *img);
   //int PositionPixel_Orthogonal_VerticalMirror (T_Interpolator *img);
   //int PositionPixel_Orthogonal_HorizontalVerticalMirror (T_Interpolator *img);

   int Interpolator_Orthogonal (T_Interpolator *img);

   int Interpolator_NonOrthogonal (T_Interpolator *img);

   int Interpolator (T_Interpolator *img, int x_size_canvas, int y_size_canvas);
   int Interpolator_Angular (T_Interpolator *img, int x_size_canvas, int y_size_canvas);
   int Interpolator_SquareAngular (T_Interpolator *img, int x_size_canvas, int y_size_canvas);
   int Interpolator_Square (T_Interpolator *img, int x_size_canvas, int y_size_canvas);

   int InterpolateImage (void);
   int InterpolateZoom (int x_start_position, int x_end_position, int y_start_position, int y_end_position);

   int PrintData (char *file_name, vector<TDatosInterpoladorGenerico> &data);

   int PrintMatrixPoint (char *file_name, vector<vector<T_Point> > &data);

   void SetPaletteSignalAmplitude(float range_min, float range_max);

   void SetPaletteCoefficients(float a, float b);

   int Paint_int16 (unsigned char *image, unsigned long size_image, short int *data, unsigned long n_data);
   int Paint_int8 (unsigned char *image, unsigned long size_image, __int8 *data, unsigned long n_data);

   int ImageRender_int16 (short int *data, unsigned long n_data);
   int ImageRender_int8 (__int8 *data, unsigned long n_data);
   
   int GetLine (short int *image, int size_image, short int *line, int size_line, int id_line);

   int PaintLine (unsigned char *line, unsigned long size_line, int id_line);

   int GetPixelToPosition_X (int pixel_x, int pixel_y);
   int GetPixelToPosition_Y (int pixel_x, int pixel_y);
   int GetPixelToPosition (int pixel_x, int pixel_y, int *position_x, int *position_y);

   int GetPixelToDataIndex(int pixel_x, int pixel_y, int* position_x, int* position_y, int* sample_index);
   int GetPositionToDataIndex(int position_x, int position_y);

   int GetSizeLinePositionToPixel_XY (int position_x);
   int GetLinePositionToPixel_XY (int *x, int *y, int size_mem, int position_x);

   int GetSizeLinePositionToPixel_YX (int position_y);
   int GetLinePositionToPixel_YX (int *x, int *y, int size_mem, int position_y);

   //int GetPositionToPixel_X (int position_x, int position_y);
   //int GetPositionToPixel_Y (int position_x, int position_y);
   int GetPositionToPixel (int position_x, int position_y, int *pixel_x, int *pixel_y, bool position_zoom=true);
   int GetPositionYToPixel(unsigned short * position_y, int* pixel_x, int* pixel_y, int n_data, bool position_zoom);
   int GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index);

   int GetCanvasPixelMin_X (void) {return x_pixel_min_;}
   int GetCanvasPixelMax_X (void) {return x_pixel_max_;}
   int GetCanvasPixelMin_Y (void) {return y_pixel_min_;}
   int GetCanvasPixelMax_Y (void) {return y_pixel_max_;}
   int GetCanvasSize_X (void) {return x_size_canvas_;}
   int GetCanvasSize_Y (void) {return y_size_canvas_;}

   int GetImageSize_X (void) {return image_.n_paint_lines;}
   int GetImageSize_Y (void) {return image_.n_paint_samples;}

   int GetAxisLimits (float *x_axis_min, float *x_axis_max, float *y_axis_min, float *y_axis_max);//, float *path_min, float *path_max, float *data_min, float *data_max);
   int GetImageLimits (int *x_start, int *x_end, int *y_start, int *y_end, int *x_size, int *y_size);

   bool AllowMove(void);
};

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

#endif
