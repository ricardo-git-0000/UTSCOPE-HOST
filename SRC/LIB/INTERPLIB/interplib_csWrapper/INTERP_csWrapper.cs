using INTERPLIB_Wrapper;
using System;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows.Forms;

namespace INTERP_Wrapper
{
	[ComVisible(true)]
	public interface IINTERP
	{
		Int32 OpenSys(String ip_address, Int32 tcp_port, Int32 udp_port);
		Int32 SetNoHardware(Int32 data);
	}

	[ComVisible(true)]
    public partial class INTERP
    {
        #region Fields

        private const int WRAPPER_ERROR = -1;

        public static bool dll_file_exists_ = false;

		private static bool message_box_enabled_ = true;

		#endregion Fields

		#region Property

		#endregion Property

		#region Private Methods

		private static bool IsAssemblyDebugBuild()
		{
			object[] result;
			Assembly dll = Assembly.Load(INTERPLIB.dll_path_);
			result = dll.GetCustomAttributes(false);
						   //.OfType<DebuggableAttribute>()
						   //.Select(da => da.IsJITTrackingEnabled)
						   //.FirstOrDefault();
			return true;
		}

		#endregion Private Methods

		#region Members (INTERP Wrapper Functions)

		#region Interpolator

		// _____________________________________________________________________________
		// ------ Interpolator
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_InfoLibraryVersion(StringBuilder data, Int32 size_mem);
        */
		// -----------------------------------------------------------------------------
		public static String InfoLibraryVersion()
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_InfoLibraryVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = INTERPLIB.INTP_InfoLibraryVersion(str, str.Capacity);
				result_str = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_InfoLibraryVersion() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_InfoLibraryVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetError(Int32 error_code, ref string error_message)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetError(Int32 error_code, ref string error_message)
		{
			Int32 result = WRAPPER_ERROR;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetError() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetError(error_code, str);
				error_message = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetError() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Create(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows)
        */
		// -----------------------------------------------------------------------------
		public static Int32 Create(bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			//IsAssemblyDebugBuild();
			
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Create() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}

			//object[] kk;
			//String full_path = Path.GetFullPath(INTERPLIB.dll_path_);
			//Assembly dll = Assembly.LoadFile(full_path);
			//kk = dll.GetCustomAttributes(false);

			//full_path = Path.GetFullPath("mathlib_x64.dll");
			//dll = Assembly.LoadFile(full_path);
			//kk = dll.GetCustomAttributes(false);

			//bool k0= kk.OfType<DebuggableAttribute>().Select(da => da.IsJITTrackingEnabled).FirstOrDefault();

			//String k00 = kk.OfType<AssemblyTitleAttribute>().Select(da => da.Title).FirstOrDefault();

			//foreach (var attribute in dll.GetCustomAttributes(false))
			//{
			//	var k1 = attribute as DebuggableAttribute;
			//	if (k1 != null)
			//	{
			//		bool bo = k1.IsJITTrackingEnabled;
			//	}

			//	var k2 = attribute as AssemblyTitleAttribute;
			//	if (k2 != null)
			//	{
			//		String s2 = k2.Title;
			//	}
			//}

			//kk = dll.GetCustomAttributes(typeof(AssemblyTitleAttribute), true);
			//AssemblyTitleAttribute kkk = (AssemblyTitleAttribute)kk[0];


			////AssemblyDescriptionAttribute assemblyAttr =
			////	GetAssemblyAttribute<AssemblyDescriptionAttribute>(assembly);
			////if (assemblyAttr != null) Description =
			////	assemblyAttr.Description;

			////AssemblyCompanyAttribute companyAttr =
			////	GetAssemblyAttribute<AssemblyCompanyAttribute>(assembly);
			////if (companyAttr != null) Company = companyAttr.Company;

			////AssemblyProductAttribute productAttr =
			////	GetAssemblyAttribute<AssemblyProductAttribute>(assembly);
			////if (productAttr != null) Product = productAttr.Product;

			////AssemblyCopyrightAttribute copyrightAttr =
			////	GetAssemblyAttribute<AssemblyCopyrightAttribute>(assembly);
			////if (copyrightAttr != null) Copyright = copyrightAttr.Copyright;

			////AssemblyTrademarkAttribute trademarkAttr =
			////	GetAssemblyAttribute<AssemblyTrademarkAttribute>(assembly);
			////if (trademarkAttr != null) Trademark = trademarkAttr.Trademark;

			////AssemblyVersion = assembly.GetName().Version.ToString();

			////AssemblyFileVersionAttribute fileVersionAttr =
			////	GetAssemblyAttribute<AssemblyFileVersionAttribute>(assembly);
			////if (fileVersionAttr != null) FileVersion =
			////	fileVersionAttr.Version;

			////GuidAttribute guidAttr = GetAssemblyAttribute<GuidAttribute>(assembly);
			////if (guidAttr != null) Guid = guidAttr.Value;

			////NeutralResourcesLanguageAttribute languageAttr =
			////	GetAssemblyAttribute<NeutralResourcesLanguageAttribute>(assembly);
			////if (languageAttr != null) NeutralLanguage =
			////	languageAttr.CultureName;

			////ComVisibleAttribute comAttr =
			////	GetAssemblyAttribute<ComVisibleAttribute>(assembly);
			////if (comAttr != null) IsComVisible = comAttr.Value;

			////full_path = Path.GetFullPath("libopenblas.dll");
			////dll = Assembly.LoadFile(full_path);
			////kk = dll.GetCustomAttributes(false);

			try
			{
				//MessageBox.Show("Start", "INTP_Create() Create", MessageBoxButtons.OK, MessageBoxIcon.Error);
				result = INTERPLIB.INTP_Create(size_ratio ? 1 : 0, orthogonal_data_format_orientation ? 1 : 0, data_format_rows ? 1 : 0);
				//MessageBox.Show("Stop", "INTP_Create() Create", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Create() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Create() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Delete(Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 Delete(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Delete() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Delete(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Delete() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Delete() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ResizeCanvas(Int32 x_canvas_size, Int32 y_canvas_size, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 ResizeCanvas (Int32 x_canvas_size, Int32 y_canvas_size, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ResizeCanvas() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ResizeCanvas(x_canvas_size, y_canvas_size, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ResizeCanvas() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ResizeCanvas() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ResizeData(Int32 n_samples, Int32 n_ascan, float start_range, float[] entry_point_axis_line, float[] entry_point_axis_data, float[] entry_point_angle, float[] samples_distance, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 ResizeData(float start_range, float[] entry_point_axis_line, float[] entry_point_axis_data, float[] entry_point_angle, float[] samples_distance, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ResizeData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if (entry_point_axis_line.Length != entry_point_axis_data.Length || entry_point_axis_line.Length != entry_point_angle.Length)
				{
					MessageBox.Show("Different number of Entry Points coordinates", "INTP_ResizeData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					return -1;
				}
				result = INTERPLIB.INTP_ResizeData(samples_distance.Length, entry_point_axis_line.Length, start_range, entry_point_axis_line, entry_point_axis_data, entry_point_angle, samples_distance, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ResizeData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ResizeData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ResizeDataSquare(Int32 n_samples, Int32 n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 ResizeDataSquare(Int32 n_samples, Int32 n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ResizeDataSquare() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ResizeDataSquare(n_samples, n_lines, start_samples_axis, resolution_samples_axis, start_lines_axis, resolution_lines_axis, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ResizeDataSquare() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ResizeDataSquare() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetInterpolatorEnabled(Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static bool GetInterpolatorEnabled(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetInterpolatorEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_GetInterpolatorEnabled(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetInterpolatorEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetInterpolatorEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetInterpolatorEnabled(Int32 data, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetInterpolatorEnabled(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetInterpolatorEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetInterpolatorEnabled(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetInterpolatorEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetInterpolatorEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ImageRender(Int16[] data, UInt32 n_data, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 ImageRender(Int16[] data, UInt32 n_data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ImageRender() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ImageRender(data, n_data, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ImageRender() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ImageRender() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetLine(Int16[] image, Int32 size_image, Int16[] line, Int16 size_line, Int32 id_line, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetLine(Int16[] image, Int16[] line, Int32 id_line, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (image == null) return 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetLine(image, image.Length, line, line.Length, id_line, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetLine() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Paint_int16(Byte[] image, UInt32 size_image, Int16[] data, UInt32 n_data, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 Paint_int16(Byte[] image, UInt32 size_image, Int16[] data, UInt32 n_data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Paint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Paint_int16(image, size_image, data, n_data, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Paint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Paint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Paint_int8(SByte[] image, UInt32 size_image, Byte[] data, UInt32 n_data, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 Paint_int8(Byte[] image, UInt32 size_image, SByte[] data, UInt32 n_data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Paint_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Paint_int8(image, size_image, data, n_data, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Paint_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Paint_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_PaintLine(Byte[] line, UInt32 size_line, Int32 id_line, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 PaintLine(Byte[] line, UInt32 size_line, Int32 id_line, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_PaintLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_PaintLine(line, size_line, id_line, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_PaintLine() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_PaintLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetPaletteSignalAmplitude(float range_min, float range_max, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPaletteSignalAmplitude(float range_min, float range_max, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetPaletteSignalAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetPaletteSignalAmplitude(range_min, range_max, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetPaletteSignalAmplitude() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetPaletteSignalAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetPaletteCoefficients(float a, float b, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPaletteCoefficients(float a, float b, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetPaletteCoefficients() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetPaletteCoefficients(a, b, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetPaletteCoefficients() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetPaletteCoefficients() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Config(Int32 size_ratio, Int32 orthogonal_data_format_orientation, Int32 data_format_rows, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 Config(bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Config() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Config(size_ratio ? 1 : 0, orthogonal_data_format_orientation ? 1 : 0, data_format_rows ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Config() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Config() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetInterpolate(bool data, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetInterpolate(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetInterpolate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetInterpolate(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetInterpolate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetInterpolate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetInterpolate(Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static bool GetInterpolate(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetInterpolate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_GetInterpolate(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetInterpolate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetInterpolate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPixelToPosition(Int32 pixel_x, Int32 pixel_y, ref Int32 position_x, ref Int32 position_y, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPixelToPosition(Point pixel, ref Point position, Int32 handle)
		{
			Int32 position_x = 0, position_y = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetPixelToPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetPixelToPosition(pixel.X, pixel.Y, ref position_x, ref position_y, handle);
				position.X = position_x;
				position.Y = position_y;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetPixelToPosition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetPixelToPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPixelToDataIndex(Int32 pixel_x, Int32 pixel_y, ref Int32 position_x, ref Int32 position_y, ref Int32 sample_index, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPixelToDataIndex(Point pixel, ref Point position, Int32 handle)
		{
			Int32 position_x = 0, position_y = 0, sample_index = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "GetPixelToDataIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetPixelToDataIndex(pixel.X, pixel.Y, ref position_x, ref position_y, ref sample_index, handle);
				position.X = position_x;
				position.Y = position_y;
				result = sample_index;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "GetPixelToDataIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "GetPixelToDataIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPositionToDataIndex(Int32 position_x, Int32 position_y, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPositionToDataIndex(Point position, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "GetPositionToDataIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetPositionToDataIndex(position.X, position.Y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "GetPositionToDataIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "GetPositionToDataIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetAxisLimits(ref float x_axis_min, ref float x_axis_max, ref float y_axis_min, ref float y_axis_max, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAxisLimits(ref float x_axis_min, ref float x_axis_max, ref float y_axis_min, ref float y_axis_max, Int32 handle)//, ref float path_min, ref float path_max, ref float data_min, ref float data_max, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetAxisLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetAxisLimits(ref x_axis_min, ref x_axis_max, ref y_axis_min, ref y_axis_max, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetAxisLimits() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetAxisLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPositionToPixel(Int32 position_x, Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 position_zoom, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPositionToPixel(Point position, ref Point pixel, bool position_zoom, Int32 handle)
		{
			Int32 pixel_x = 0, pixel_y = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetPositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetPositionToPixel(position.X, position.Y, ref pixel_x, ref pixel_y, position_zoom ? 1: 0, handle);
				pixel.X = pixel_x;
				pixel.Y = pixel_y;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetPositionToPixel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetPositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPositionYToPixel(Int16[] position_y, ref Int32 pixel_x, ref Int32 pixel_y, Int32 n_data, Int32 position_zoom, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPositionYToPixel(UInt16[] position_y, ref Point[] pixel, bool position_zoom, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetPositionYToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				//pixel_x = new Int32[position_y.Length];
				//pixel_y = new Int32[position_y.Length];
				//result = INTERPLIB.INTP_GetPositionYToPixel(position_y, ref pixel_x[0], ref pixel_y[0], position_y.Length, position_zoom ? 1 : 0, handle);
				//for (i=0; i< position_y.Length && i<pixel.Length; i++)
				//{
				//	pixel[i].X = pixel_x[i];
				//	pixel[i].Y = pixel_y[i];
				//}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetPositionYToPixel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetPositionYToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetPositionToValue(Int32 position_x, Int32 position_y, ref float value_x, ref float value_y, ref float value_path, ref Int32 sample_index, Int32 handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPositionToValue(Point position, ref float value_x, ref float value_y, ref float value_path, ref Int32 sample_index, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetPositionToValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetPositionToValue(position.X, position.Y, ref value_x, ref value_y, ref value_path, ref sample_index, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetPositionToValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetPositionToValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}		
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetXYLinePositionToPixel(Int32 position_x, ref Int32 pixel_x, ref Int32 pixel_y, int size_mem, int handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetXYLinePositionToPixel(Int32 position_x, ref Point[] line, int handle)
		{
			Int32 i, n_points = 0, result = WRAPPER_ERROR;
			Int32[] line_x = new Int32[1], line_y = new Int32[1];
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetXYLinePositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = 0;
				if (line != null && (n_points = INTERPLIB.INTP_GetXYLinePositionToPixelSize(position_x, handle)) > 0)
				{
					Array.Resize(ref line_x, n_points);
					Array.Resize(ref line_y, n_points);
					if (line.Length != n_points) Array.Resize(ref line, n_points);
					result = INTERPLIB.INTP_GetXYLinePositionToPixel(position_x, ref line_x[0], ref line_y[0], n_points, handle);
					if (result > 0 && result <= n_points)
					{
						line = new Point[result];
						for (i = 0; i < result; i++)
						{
							line[i].X = line_x[i];
							line[i].Y = line_y[i];
						}
					}
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetXYLinePositionToPixel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetXYLinePositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetYXLinePositionToPixel(Int32 position_y, ref Int32 pixel_x, ref Int32 pixel_y, int size_mem, int handle)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetYXLinePositionToPixel(Int32 position_y, ref Point[] line, int handle)
		{
			Int32 i, n_points = 0, result = WRAPPER_ERROR;
			Int32[] line_x = new Int32[1], line_y = new Int32[1];
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetYXLinePositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = 0;
				if (line != null && (n_points = INTERPLIB.INTP_GetYXLinePositionToPixelSize(position_y, handle)) > 0)
				{
					Array.Resize(ref line_x, n_points);
					Array.Resize(ref line_y, n_points);
					if (line.Length != n_points) Array.Resize(ref line, n_points);
					result = INTERPLIB.INTP_GetYXLinePositionToPixel(position_y, ref line_x[0], ref line_y[0], n_points, handle);
					if (result > 0 && result <= n_points)
					{
						line = new Point[result];
						for (i = 0; i < result; i++)
						{
							line[i].X = line_x[i];
							line[i].Y = line_y[i];
						}
					}
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetYXLinePositionToPixel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetYXLinePositionToPixel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetCanvasLimits(ref Int32 x_pixel_min, ref Int32 x_pixel_max, ref Int32 y_pixel_min, ref Int32 y_pixel_max, ref Int32 x_canvas_size, ref Int32 y_canvas_size, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetCanvasLimits(ref Int32 x_pixel_min, ref Int32 x_pixel_max, ref Int32 y_pixel_min, ref Int32 y_pixel_max, ref Int32 x_canvas_size, ref Int32 y_canvas_size, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetCanvasLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetCanvasLimits(ref x_pixel_min, ref x_pixel_max, ref y_pixel_min, ref y_pixel_max, ref x_canvas_size, ref y_canvas_size, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetCanvasLimits() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetCanvasLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetImageLimits(ref Int32 x_data_min, ref Int32 x_data_max, ref Int32 y_data_min, ref Int32 y_data_max, ref Int32 x_image_size, ref Int32 y_image_size, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetImageLimits(ref Int32 x_data_min, ref Int32 x_data_max, ref Int32 y_data_min, ref Int32 y_data_max, ref Int32 x_image_size, ref Int32 y_image_size, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetImageLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetImageLimits(ref x_data_min, ref x_data_max, ref y_data_min, ref y_data_max, ref x_image_size, ref y_image_size, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetImageLimits() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetImageLimits() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ZoomIn(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ZoomIn(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ZoomIn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ZoomIn(x_pixel_center, y_pixel_center, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ZoomIn() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ZoomIn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		//// -----------------------------------------------------------------------------
		///**
		//      Int32 INTERPLIB.INTP_ZoomInPosition(Int32 start_paint_line, Int32 end_paint_line, Int32 start_paint_sample, Int32 end_paint_sample, Int32 handle);
		//      */
		//// -----------------------------------------------------------------------------
		//public static Int32 ZoomInPosition(Int32 start_paint_line, Int32 end_paint_line, Int32 start_paint_sample, Int32 end_paint_sample, Int32 handle)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ZoomInPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		result = INTERPLIB.INTP_ZoomInPosition(start_paint_line, end_paint_line, start_paint_sample, end_paint_sample, handle);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			MessageBox.Show(excepcion.ToString(), "INTP_ZoomInPosition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//	}
		//	finally
		//	{
		//		if (result < 0)
		//		{
		//			if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
		//			{
		//				message_box_enabled_ = false;
		//				MessageBox.Show(error_msg, "INTP_ZoomInPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Zoom(Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 Zoom(Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Zoom() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Zoom(x_start_position, x_end_position, y_start_position, y_end_position, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Zoom() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Zoom() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Zoom_X(Int32 x_start_position, Int32 x_end_position, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 Zoom_X(Int32 x_start_position, Int32 x_end_position, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Zoom_X() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Zoom_X(x_start_position, x_end_position, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Zoom_X() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Zoom_X() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Zoom_Y(Int32 y_start_position, Int32 y_end_position, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 Zoom_Y(Int32 y_start_position, Int32 y_end_position, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Zoom_Y() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Zoom_Y(y_start_position, y_end_position, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Zoom_Y() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Zoom_Y() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_Zoom_XY((Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 Zoom_XY(Int32 x_start_position, Int32 x_end_position, Int32 y_start_position, Int32 y_end_position, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_Zoom_XY() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_Zoom_XY(x_start_position, x_end_position, y_start_position, y_end_position, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_Zoom_XY() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_Zoom_XY() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ZoomOut(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ZoomOut(Int32 x_pixel_center, Int32 y_pixel_center, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ZoomOut() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ZoomOut(x_pixel_center, y_pixel_center, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ZoomOut() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ZoomOut() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_ZoomReset(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ZoomReset(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_ZoomReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_ZoomReset(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_ZoomReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_ZoomReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetHorizontalMirror(Int32 data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHorizontalMirror(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetHorizontalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetHorizontalMirror(data ? 1: 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetHorizontalMirror() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetHorizontalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetHorizontalMirror(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetHorizontalMirror(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetHorizontalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_GetHorizontalMirror(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetHorizontalMirror() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetHorizontalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetVerticalMirror(Int32 data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetVerticalMirror(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetVerticalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetVerticalMirror(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetVerticalMirror() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetVerticalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetVerticalMirror(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetVerticalMirror(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetVerticalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_GetVerticalMirror(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetVerticalMirror() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetVerticalMirror() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetAspectRatio(Int32 data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool SetAspectRatio(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetAspectRatio() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_SetAspectRatio(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetAspectRatio() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetAspectRatio() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetAspectRatio(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetAspectRatio(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetAspectRatio() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_GetAspectRatio(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetAspectRatio() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetAspectRatio() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetOrthogonalDataOrientation(Int32 data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool SetOrthogonalDataOrientation(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetOrthogonalDataOrientation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_SetOrthogonalDataOrientation(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetOrthogonalDataOrientation() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetOrthogonalDataOrientation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetOrthogonalDataOrientation(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetOrthogonalDataOrientation(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetOrthogonalDataOrientation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1 ? true : false;
			}
			try
			{
				result = INTERPLIB.INTP_GetOrthogonalDataOrientation(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetOrthogonalDataOrientation() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetOrthogonalDataOrientation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1 ? true : false;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetSampleIndex(Int32 sample, Int32 line, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSampleIndex(Int32 sample, Int32 line, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetSampleIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetSampleIndex(sample, line, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetSampleIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetSampleIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_SetBeamformer(Int32 n_parallel_lines, Int32 n_beamformers, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetBeamformer(Int32 n_parallel_lines, Int32 n_beamformers, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetBeamformer() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_SetBeamformer(n_parallel_lines, n_beamformers, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetBeamformer() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetBeamformer() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void INTERPLIB.INTP_SetParallelLinesBlock(Int32 data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static void SetParallelLinesBlock(Int32 data, Int32 handle)
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetParallelLinesBlock() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return;
			}
			try
			{
				INTERPLIB.INTP_SetParallelLinesBlock(data, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetParallelLinesBlock() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}		
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetType(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetType(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = INTERPLIB.INTP_GetType(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 INTERPLIB.INTP_GetType(Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static bool AllowMove(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_AllowMove(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}		
		// -----------------------------------------------------------------------------
		/**
		
        */
		// -----------------------------------------------------------------------------
		public static bool IsSquare(Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_GetType(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 2;
		}
		// -----------------------------------------------------------------------------
		/**
		
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSignedData(bool data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetSignedData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_SetSignedData(data ? 1 : 0, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetSignedData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetSignedData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_MoveImage(Int32 x, Int32 y, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 MoveImage(Int32 x, Int32 y, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_MoveImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_MoveImage(x, y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_MoveImage() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_MoveImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_StartMoveImage(int move_image_x, int move_image_y, int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 StartMoveImage(int move_image_x, int move_image_y, int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_StartMoveImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_StartMoveImage(move_image_x, move_image_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_StartMoveImage() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_StartMoveImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_EnableImageFilterMean(Int32 kernel_x, Int32 kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 EnableImageFilterMean(Int32 kernel_x, Int32 kernel_y, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_EnableImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_EnableImageFilterMean(kernel_x, kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_EnableImageFilterMean() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_EnableImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_EnableImageFilterMedian(Int32 kernel_x, Int32 kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 EnableImageFilterMedian(Int32 kernel_x, Int32 kernel_y, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_EnableImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_EnableImageFilterMedian(kernel_x, kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_EnableImageFilterMedian() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_EnableImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_DisableImageFilterMean(int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 DisableImageFilterMean(int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_DisableImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_DisableImageFilterMean(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_DisableImageFilterMean() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_DisableImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_DisableImageFilterMedian(int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 DisableImageFilterMedian(int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_DisableImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_DisableImageFilterMedian(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_DisableImageFilterMedian() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_DisableImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_SetImageFilterMean(Int32 enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetImageFilterMean(bool enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_SetImageFilterMean(enabled ? 1 : 0, kernel_x, kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetImageFilterMean() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_SetImageFilterMedian(Int32 enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetImageFilterMedian(bool enabled, Int32 kernel_x, Int32 kernel_y, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_SetImageFilterMedian(enabled ? 1 : 0, kernel_x, kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetImageFilterMedian() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_GetImageFilterMedian(int handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetImageFilterMedian(int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_GetImageFilterMedian(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetImageFilterMedian() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetImageFilterMedian() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_GetImageFilterMean(int handle);
        */
		// -----------------------------------------------------------------------------
		public static bool GetImageFilterMean(int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = INTERPLIB.INTP_GetImageFilterMean(handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetImageFilterMean() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetImageFilterMean() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_GetImageFilterMeanKernel(ref Int32 kernel_x, ref Int32 kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetImageFilterMeanKernel(ref Int32 kernel_x, ref Int32 kernel_y, int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetImageFilterMeanKernel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_GetImageFilterMeanKernel(ref kernel_x, ref kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetImageFilterMeanKernel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetImageFilterMeanKernel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_GetImageFilterMedianKernel(int* kernel_x, int* kernel_y, int handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetImageFilterMedianKernel(ref Int32 kernel_x, ref Int32 kernel_y, int handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_GetImageFilterMedianKernel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_GetImageFilterMedianKernel(ref kernel_x, ref kernel_y, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_GetImageFilterMedianKernel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_GetImageFilterMedianKernel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		Int32 INTERP.INTP_SetLineToPosition(UInt16[] data, Int32 n_data, Int32 handle);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetLineToPosition(UInt16[] data, Int32 handle)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_SetLineToPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return -1;
			}
			try
			{
				result = INTERPLIB.INTP_SetLineToPosition(data, data.Length, handle);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_SetLineToPosition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						MessageBox.Show(error_msg, "INTP_SetLineToPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion Interpolator

		#region Interpolator Statistics Functions

		// _____________________________________________________________________________
		// ------ Interpolator Statistics Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        void INTERP.INTP_CreateStatistics();
        */
		// -----------------------------------------------------------------------------
		public static void CreateStatistics()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_CreateStatistics() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				INTERPLIB.INTP_CreateStatistics();
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_CreateStatistics() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        void INTERP.INTP_DeleteStatistics();
        */
		// -----------------------------------------------------------------------------
		public static void DeleteStatistics()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_DeleteStatistics() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				INTERPLIB.INTP_DeleteStatistics();
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_DeleteStatistics() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        void INTERP.INTP_StatisticsReset();
        */
		// -----------------------------------------------------------------------------
		public static void StatisticsReset()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_StatisticsReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				INTERPLIB.INTP_StatisticsReset();
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_StatisticsReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        void INTERP.INTP_DataRate_ImagePaint(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ImagePaint()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(INTERPLIB.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + INTERPLIB.dll_path_, "INTP_DataRate_ImagePaint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				INTERPLIB.INTP_DataRate_ImagePaint(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "INTP_DataRate_ImagePaint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}

		#endregion Interpolator Statistics Functions

		#endregion Members (UTSCOPE Wrapper Functions)
	}
}

