using System;
using System.Runtime.InteropServices;
using System.Text;

namespace INTERPLIB_Wrapper
{
    public class INTERPLIB
	{
        #region Fields

        public const string dll_path_ = @"interplib_x64.dll";
		//public const string dll_path_ = @"interplib_x86.dll";

		#endregion Fields

		#region Property

		//public string DLLPath {get => dll_path_;}

		#endregion Property

		#region Members (INTERP.DLL Functions)

		#region Interpolator Functions

		// _____________________________________________________________________________
		// ------ Interpolator Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int INTP_InfoLibraryVersion(char* data, Int32 mem_size);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_InfoLibraryVersion(StringBuilder data, Int32 size_mem);       
		
		// -----------------------------------------------------------------------------
		/**
        int ST_GetError(int error_code, char* str);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetError(Int32 error_code, StringBuilder str);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Create(int size_ratio, int orthogonal_data_format_orientation, int data_format_rows);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Create(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Delete(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Delete(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ResizeCanvas (int x_canvas_size, int y_canvas_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ResizeCanvas (Int32 x_canvas_size, Int32 y_canvas_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ResizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ResizeData(Int32 n_samples, Int32 n_lines, float start_range, float[] entry_point_axis_line, float[] entry_point_axis_data, float[] entry_point_angle, float[] samples_distance, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
		int INTP_ResizeDataSquare(int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, int handle);        
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ResizeDataSquare(Int32 n_samples, Int32 n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetInterpolatorEnabled(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetInterpolatorEnabled(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetInterpolatorEnabled(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetInterpolatorEnabled(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ImageRender(short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ImageRender(Int16[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetLine(short int* image, int size_image, short int* line, int size_line, int id_line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetLine(Int16[] image, Int32 size_image, Int16[] line, Int32 size_line, Int32 id_line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Paint(unsigned char* image, unsigned long size_image, short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Paint_int16(Byte[] image, UInt32 size_image, Int16[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Paint(unsigned char* image, unsigned long size_image, short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Paint_int8(Byte[] image, UInt32 size_image, SByte[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_PaintLine(unsigned char* line, unsigned long size_line, int id_line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_PaintLine(Byte[] line, UInt32 size_line, Int32 id_line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetPaletteSignalAmplitude(float range_min, float range_max, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetPaletteSignalAmplitude(float range_min, float range_max, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int int INTP_SetPaletteCoefficients(float a, float b, int handle)
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetPaletteCoefficients(float a, float b, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Config(int size_ratio, int orthogonal_data_format_orientation, int data_format_rows, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Config(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetInterpolate(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetInterpolate(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetInterpolate(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetInterpolate(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPixelToPosition(int pixel_x, int pixel_y, int* position_x, int* position_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPixelToPosition(Int32 pixel_x, Int32 pixel_y, ref Int32 position_x, ref Int32 position_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPixelToDataIndex(int pixel_x, int pixel_y, int* position_x, int* position_y, int* sample_index, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPixelToDataIndex(Int32 pixel_x, Int32 pixel_y, ref Int32 position_x, ref Int32 position_y, ref Int32 sample_index, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionToDataIndex(int position_x, int position_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPositionToDataIndex(Int32 position_x, Int32 position_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionToPixel(int position_x, int position_y, int* pixel_x, int* pixel_y, int position_zoom, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPositionToPixel(Int32 position_x, Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 position_zoom, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionYToPixel(unsigned short *position_y, int* pixel_x, int* pixel_y, int n_data, int position_zoom, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPositionYToPixel(UInt16[] position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 n_data, Int32 position_zoom, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetPositionToValue(Int32 position_x, Int32 position_y, ref float value_x, ref float value_y, ref float value_path, ref Int32 sample_index, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetXYLinePositionToPixel(int position_x, int* pixel_x, int* pixel_y, int size_mem, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetXYLinePositionToPixel(Int32 position_x, ref Int32 pixel_x, ref Int32 pixel_y, int size_mem, int handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetXYLinePositionToPixelSize(int position_x, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetXYLinePositionToPixelSize(Int32 position_x, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetYXLinePositionToPixel(int position_y, int* pixel_x, int* pixel_y, int size_mem, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetYXLinePositionToPixel(Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 size_mem, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetYXLinePositionToPixelSize(int position_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetYXLinePositionToPixelSize(Int32 position_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetCanvasLimits (int *x_pixel_min, int *x_pixel_max, int *y_pixel_min, int *y_pixel_max, int *x_canvas_size, int *y_canvas_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetCanvasLimits(ref Int32 x_pixel_min, ref Int32 x_pixel_max, ref Int32 y_pixel_min, ref Int32 y_pixel_max, ref Int32 x_canvas_size, ref int y_canvas_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageLimits(int *x_data_min, int *x_data_max, int *y_data_min, int *y_data_max, int *x_image_size, int *y_image_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetImageLimits(ref Int32 x_data_min, ref Int32 x_data_max, ref Int32 y_data_min, ref Int32 y_data_max, ref Int32 x_image_size, ref Int32 y_image_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAxisLimits(float* x_axis_min, float* x_axis_max, float* y_axis_min, float* y_axis_max, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetAxisLimits(ref float x_axis_min, ref float x_axis_max, ref float y_axis_min, ref float y_axis_max, Int32 handle);//, ref float path_min, ref float path_max, ref float data_min, ref float data_max, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomIn(int x_pixel_center, int y_pixel_center, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ZoomIn(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Zoom(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Zoom(Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Zoom_X(int x_start_position, int x_end_position, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Zoom_X(Int32 x_start_position, Int32 x_end_position, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Zoom_Y(int y_start_position, int y_end_position, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Zoom_Y(Int32 y_start_position, Int32 y_end_position, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Zoom_XY(int x_start_position, int x_end_position, int y_start_position, int y_end_position, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_Zoom_XY(Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomOut(int x_pixel_center, int y_pixel_center, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ZoomOut(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomReset(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_ZoomReset(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetHorizontalMirror(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetHorizontalMirror(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetHorizontalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetHorizontalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetVerticalMirror(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetVerticalMirror(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetVerticalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetVerticalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetAspectRatio(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetAspectRatio(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAspectRatio(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetAspectRatio(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetOrthogonalDataOrientation(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetOrthogonalDataOrientation(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAspectRatio(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetOrthogonalDataOrientation(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetSampleIndex(int sample, int line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetSampleIndex(Int32 sample, Int32 line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetBeamformer(int n_parallel_lines, int n_beamformers, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetBeamformer(Int32 n_parallel_lines, Int32 n_beamformers, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        void INTP_SetParallelLinesBlock(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void INTP_SetParallelLinesBlock(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetType(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetType(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetSignedData(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetSignedData(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_MoveImage(int x, int y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_MoveImage(Int32 x, Int32 y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_StartMoveImage(int move_image_x, int move_image_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_StartMoveImage(Int32 move_image_x, Int32 move_image_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_AllowMove(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_AllowMove(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_EnableImageFilterMean(int kernel_x, int kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_EnableImageFilterMean(Int32 kernel_x, Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_EnableImageFilterMedian(int kernel_x, int kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_EnableImageFilterMedian(Int32 kernel_x, Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_DisableImageFilterMean(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_DisableImageFilterMean(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_DisableImageFilterMedian(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_DisableImageFilterMedian(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetImageFilterMean(int enabled, int kernel_x, int kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetImageFilterMean(Int32 enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetImageFilterMedian(int enabled, int kernel_x, int kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetImageFilterMedian(Int32 enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageFilterMedian(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetImageFilterMedian(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageFilterMean(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetImageFilterMean(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageFilterMedianKernel(int* kernel_x, int* kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetImageFilterMedianKernel(ref Int32 kernel_x, ref Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageFilterMeanKernel(int *kernel_x, int *kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_GetImageFilterMeanKernel(ref Int32 kernel_x, ref Int32 kernel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetLineToPosition(unsigned short* data, int n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern Int32 INTP_SetLineToPosition(UInt16[] data, Int32 n_data, Int32 handle);

		#endregion Interpolator Functions

		#region Interpolator Statistics Functions

		// _____________________________________________________________________________
		// ------ Interpolator Statistics Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
		void INTP_CreateStatistics(void);
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void INTP_CreateStatistics();

		// -----------------------------------------------------------------------------
		/**
        void INTP_DeleteStatistics(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void INTP_DeleteStatistics();

		// -----------------------------------------------------------------------------
		/**
        void INTP_StatisticsReset(void);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void INTP_StatisticsReset();

		// -----------------------------------------------------------------------------
		/**
        void INTP_DataRate_ImagePaint(char* data);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_, CallingConvention = CallingConvention.Cdecl)]
		public static extern void INTP_DataRate_ImagePaint(StringBuilder data);

		#endregion Interpolator Statistics Functions

		#endregion Members (INTERP.DLL Functions)
	}
}
