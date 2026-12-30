using System;
using System.Runtime.InteropServices;
using System.Text;

namespace INTERPLIB_Wrapper
{
    public class INTERPLIB
	{
        #region Fields

        public const string dll_path_ = @"interplib_x64.dll";

		#endregion Fields

		#region Property

		public string DLLPath {get => dll_path_;}

		#endregion Property

		#region Members (INTERP.DLL Functions)

		#region Interpolator Functions

		// _____________________________________________________________________________
		// ------ Interpolator Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        int ST_GetError(int error_code, char* str);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetError(Int32 error_code, StringBuilder str);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Create(int size_ratio, int orthogonal_data_format_orientation, int data_format_rows);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_Create(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Delete(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_Delete(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ResizeCanvas (int x_canvas_size, int y_canvas_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ResizeCanvas (Int32 x_canvas_size, Int32 y_canvas_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ResizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ResizeData(Int32 n_samples, Int32 n_lines, float start_range, float[] entry_point_axis_line, float[] entry_point_axis_data, float[] entry_point_angle, float[] samples_distance, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
		int INTP_ResizeDataSquare(int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, int handle);        
		*/
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ResizeDataSquare(Int32 n_samples, Int32 n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetInterpolatorEnabled(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetInterpolatorEnabled(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetInterpolatorEnabled(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetInterpolatorEnabled(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ImageRender(short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ImageRender(Int16[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetLine(short int* image, int size_image, short int* line, int size_line, int id_line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetLine(Int16[] image, Int32 size_image, Int16[] line, Int32 size_line, Int32 id_line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Paint(unsigned char* image, unsigned long size_image, short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_Paint_int16(Byte[] image, UInt32 size_image, Int16[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Paint(unsigned char* image, unsigned long size_image, short int* data, unsigned long n_data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_Paint_int8(Byte[] image, UInt32 size_image, SByte[] data, UInt32 n_data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_PaintLine(unsigned char* line, unsigned long size_line, int id_line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_PaintLine(Byte[] line, UInt32 size_line, Int32 id_line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetPaletteSignalAmplitude(float range_min, float range_max, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetPaletteSignalAmplitude(float range_min, float range_max, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int int INTP_SetPaletteCoefficients(float a, float b, int handle)
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetPaletteCoefficients(float a, float b, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_Config(int size_ratio, int orthogonal_data_format_orientation, int data_format_rows, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_Config(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetInterpolate(bool data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetInterpolate(bool data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPixelToPosition(int pixel_x, int pixel_y, int* position_x, int* position_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetPixelToPosition(Int32 pixel_x, Int32 pixel_y, ref Int32 position_x, ref Int32 position_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionToPixel(int position_x, int position_y, int* pixel_x, int* pixel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetPositionToPixel(Int32 position_x, Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetPositionToValue(Int32 position_x, Int32 position_y, ref float value_x, ref float value_y, ref float value_path, ref Int32 sample_index, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetXYLinePositionToPixel(int position_x, int* pixel_x, int* pixel_y, int size_mem, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetXYLinePositionToPixel(Int32 position_x, ref Int32 pixel_x, ref Int32 pixel_y, int size_mem, int handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetXYLinePositionToPixelSize(int position_x, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetXYLinePositionToPixelSize(Int32 position_x, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetYXLinePositionToPixel(int position_y, int* pixel_x, int* pixel_y, int size_mem, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetYXLinePositionToPixel(Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 size_mem, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetYXLinePositionToPixelSize(int position_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetYXLinePositionToPixelSize(Int32 position_y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetCanvasLimits (int *x_pixel_min, int *x_pixel_max, int *y_pixel_min, int *y_pixel_max, int *x_canvas_size, int *y_canvas_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetCanvasLimits(ref Int32 x_pixel_min, ref Int32 x_pixel_max, ref Int32 y_pixel_min, ref Int32 y_pixel_max, ref Int32 x_canvas_size, ref int y_canvas_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetImageLimits(int *x_data_min, int *x_data_max, int *y_data_min, int *y_data_max, int *x_image_size, int *y_image_size, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetImageLimits(ref Int32 x_data_min, ref Int32 x_data_max, ref Int32 y_data_min, ref Int32 y_data_max, ref Int32 x_image_size, ref Int32 y_image_size, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAxisLimits(float* x_axis_min, float* x_axis_max, float* y_axis_min, float* y_axis_max, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetAxisLimits(ref float x_axis_min, ref float x_axis_max, ref float y_axis_min, ref float y_axis_max, Int32 handle);//, ref float path_min, ref float path_max, ref float data_min, ref float data_max, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomIn(int x_pixel_center, int y_pixel_center, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ZoomIn(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomOut(int x_pixel_center, int y_pixel_center, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ZoomOut(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_ZoomReset(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_ZoomReset(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetHorizontalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetHorizontalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetHorizontalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetHorizontalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetVerticalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetVerticalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetVerticalMirror(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetVerticalMirror(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetAspectRatio(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetAspectRatio(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAspectRatio(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetAspectRatio(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetOrthogonalDataOrientation(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetOrthogonalDataOrientation(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetAspectRatio(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetOrthogonalDataOrientation(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetSampleIndex(int sample, int line, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetSampleIndex(Int32 sample, Int32 line, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetBeamformer(int n_parallel_lines, int n_beamformers, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetBeamformer(Int32 n_parallel_lines, Int32 n_beamformers, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_GetType(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_GetType(Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_SetSignedData(int data, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_SetSignedData(Int32 data, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_MoveImage(int x, int y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_MoveImage(Int32 x, Int32 y, Int32 handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_StartMoveImage(int move_image_x, int move_image_y, int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_StartMoveImage(int move_image_x, int move_image_y, int handle);

		// -----------------------------------------------------------------------------
		/**
        int INTP_AllowMove(int handle);
        */
		// -----------------------------------------------------------------------------
		[DllImport(dll_path_)]
		public static extern Int32 INTP_AllowMove(int handle);

		#endregion Interpolator Functions

		#endregion Members (INTERP.DLL Functions)
	}
}
