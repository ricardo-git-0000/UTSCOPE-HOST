using APIUT_Wrapper;
using System;
using System.Drawing;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows.Forms;

namespace UTSCOPE_Wrapper
{
	public enum ProgressBarDisplayText
	{
		Percentage,
		CustomText
	}

	internal class CustomProgressBar : ProgressBar
	{
		//Property to set to decide whether to print a % or Text
		public ProgressBarDisplayText DisplayStyle { get; set; }

		//Property to hold the custom text
		public String CustomText { get; set; }

		public CustomProgressBar()
		{
			// Modify the ControlStyles flags
			//http://msdn.microsoft.com/en-us/library/system.windows.forms.controlstyles.aspx
			SetStyle(ControlStyles.UserPaint | ControlStyles.AllPaintingInWmPaint, true);
		}

		protected override void OnPaint(PaintEventArgs e)
		{
			Rectangle rect = ClientRectangle;
			Graphics g = e.Graphics;

			ProgressBarRenderer.DrawHorizontalBar(g, rect);
			rect.Inflate(-3, -3);
			if (Value > 0)
			{
				// As we doing this ourselves we need to draw the chunks on the progress bar
				Rectangle clip = new Rectangle(rect.X, rect.Y, (int)Math.Round(((float)Value / Maximum) * rect.Width), rect.Height);
				ProgressBarRenderer.DrawHorizontalChunks(g, clip);
			}

			// Set the Display text (Either a % amount or our custom text
			string text = DisplayStyle == ProgressBarDisplayText.Percentage ? ((float)Value * 100 / (float)Maximum).ToString("N0") + " %" : CustomText;


			//using (Font f = new Font(FontFamily.GenericSerif, 10))
			using (Font f = new Font("Microsoft Sans Serif", 8, FontStyle.Bold))
			{
				SizeF len = g.MeasureString(text, f);
				// Calculate the location of the text (the middle of progress bar)
				// Point location = new Point(Convert.ToInt32((rect.Width / 2) - (len.Width / 2)), Convert.ToInt32((rect.Height / 2) - (len.Height / 2)));
				Point location = new Point(Convert.ToInt32((Width / 2) - len.Width / 2), Convert.ToInt32((Height / 2) - len.Height / 2));
				// The commented-out code will centre the text into the highlighted area only. This will centre the text regardless of the highlighted area.
				// Draw the custom text
				g.DrawString(text, f, Brushes.Black, location);
			}
		}
	}

	[ComVisible(true)]
	public interface IUTSCOPE
	{
		Int32 OpenSys(String ip_address, Int32 tcp_port, Int32 udp_port);
		Int32 SetNoHardware(Int32 data);
	}

	static class Constants
    {
        public const int FILE_PROCESS_LOAD = 0;
        public const int FILE_PROCESS_SAVE = 1;
        public const int FILE_PROCESS_SAVE_PART = 2;
    }

	public class Thread_SaveFileAcquisition : UTSCOPE
	{
		#region Fields

		private String acq_file_ = "";
		private Int32 error_ = 0;
		private Thread handle_;

		#endregion Fields

		#region Properties

		public Int32 Error { get => error_; }
		public Thread Handle { get => handle_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Thread_SaveFileAcquisition(String file)
		{
			acq_file_ = file;
			handle_ = new Thread(ThreadProcess);
			handle_.Start();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ThreadProcess()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			try
			{
				error_ = APIUT.UT_SaveFileAcquisition(acq_file_);
			}
			catch (ThreadAbortException)
			{
			}
			catch (Exception excepcion)
			{
				TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			finally
			{
				handle_ = null;
			}
		}

		#endregion Private Methods
	}

	[ComVisible(true)]
    public partial class UTSCOPE
    {
        #region Fields

        private const int WRAPPER_ERROR = -1;

        private static FormStatusProgress_OpenSys progress_bar_;
		public static bool dll_file_exists_ = false;

        private static String ip_address_ = "192.168.2.10";
		private static Int32 tcp_port_ = 5001;
		private static Int32 udp_port_ = 6008;

		private static bool message_box_enabled_ = true;

		#endregion Fields

		#region Property

        public static String IPAddress { get => ip_address_; set => ip_address_ = value; }
        public static Int32 TCP_Port { get => tcp_port_; set => tcp_port_ = value; }
        public static Int32 UDP_Port { get => udp_port_; set => udp_port_ = value; }

		#endregion Property

		#region Members (UTSCOPE Wrapper Functions)

		#region System Functions

		public UTSCOPE() { }

		// _____________________________________________________________________________
		// ------ System Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SendEthernetConfigPort(String file)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SendEthernetConfigPort(Byte[] data)
		{
			Int32 result = WRAPPER_ERROR;
			//FormStatusProgress_LoadFileAcquisition form = null;

			if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SendEthernetConfigPort() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SendEthernetConfigPort(data, data.Length);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SendEthernetConfigPort() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SaveFileConfig_EthernetLog(String file)
        */
        // -----------------------------------------------------------------------------
        public static Int32 SaveFileConfig_EthernetLog(String file_log)
        {
            Int32 result = WRAPPER_ERROR;
            //FormStatusProgress_LoadFileAcquisition form = null;

            if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveFileConfig_EthernetLog() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SaveFileConfig_EthernetLog(file_log);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveFileConfig_EthernetLog() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_LoadFileAcquisition(String file)
        */
        // -----------------------------------------------------------------------------
        public static void LoadFileAcquisition(String file, Func<String, Int32> end_function)
		{
			FormStatusProgress_FileAcquisition form = null;

			if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_LoadFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return;
			}
			try
			{
				form = new FormStatusProgress_FileAcquisition("Progress Loading Acquisition File", file, 0, end_function);
				form.Show();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_LoadFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_UpdateScanData(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 UpdateScanData(Func<Int32, Int32> end_function, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			FormStatusProgress_UpdateScanData form = null;

			if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_UpdateScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				form = new FormStatusProgress_UpdateScanData("Progress Updating Scan Data", 0, end_function, id_vch);
				form.Show();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_UpdateScanData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_UpdateScanData_SWGate(Int32 id_vch)
        */
        // -----------------------------------------------------------------------------
        public static Int32 UpdateScanData_SWGate(Func<Int32, Int32> end_function, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            FormStatusProgress_UpdateScanData form = null;

            if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_UpdateScanData_SWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                form = new FormStatusProgress_UpdateScanData("Progress Updating Scan Data", 1, end_function, id_vch);
                form.Show();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_UpdateScanData_SWGate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UpdateScanData_Progress(StringBuilder str, ref Int32 progress_auxiliar, ref Int32 progress_trigger)
        */
        // -----------------------------------------------------------------------------
        public static Int32 UpdateScanData_Progress(ref string progress_message, ref Int32 trigger_line, ref Int32 auxiliar_line)
		{
			Int32 result = WRAPPER_ERROR;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_UpdateScanData_Progress() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			result = APIUT.UT_UpdateScanData_Progress(str, ref auxiliar_line, ref trigger_line);
			progress_message = str.ToString();
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_OpenSys(char* ip_address, Int32 tcp_port, Int32 udp_port)
        */
		// -----------------------------------------------------------------------------
		public static Int32 OpenSys(String ip_address, Int32 tcp_port, Int32 udp_port)
        {
            Int32 result = WRAPPER_ERROR;
			AutoResetEvent signal = null;
			//String progress_text = "";
			//Thread_OpenSys thread = null;

			if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_OpenSys() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
				IPAddress = ip_address;
				TCP_Port = tcp_port;
				UDP_Port = udp_port;
				signal = new AutoResetEvent(false);
				progress_bar_ = new FormStatusProgress_OpenSys(signal, "Progress Connecting UT Equipment", ip_address_, tcp_port_, udp_port_);
				progress_bar_.Show();
				while (!signal.WaitOne(100)) Application.DoEvents();				
				result = progress_bar_.Error;

				//signal.WaitOne();
				//thread = new Thread_OpenSys(ip_address, tcp_port, udp_port);

				//while (thread != null && thread.Handle != null && thread.Handle.IsAlive)
				//            {
				//	progress_bar_.IncProgress();
				//	Application.DoEvents();
				//                if (progress_bar_.IsDisposed) return thread.Error;
				//	Thread.Sleep(90);
				//            }
			}
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_OpenSys_Progress() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
    //        finally
    //        {
				//progress_bar_.Close();
				//if (thread != null)                    
    //            {
    //                if (thread.Handle != null && thread.Handle.IsAlive)
    //                {
				//		thread.Handle.Abort();
				//		thread.Handle.Join();
    //                }
    //                result = thread.Error;
    //                if (result < 0)
    //                {
    //                    if (message_box_enabled_ && GetError(result, ref progress_text) == 1)
    //                    {
    //                        message_box_enabled_ = false;
    //                        TopMostMessageBox.Show(progress_text, "UT_OpenSys() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
    //                        message_box_enabled_ = true;
    //                    }
    //                }
    //                else
    //                {
    //                    IPAddress = ip_address;
    //                    TCP_Port = tcp_port;
    //                    UDP_Port = udp_port;
    //                }
    //            }
    //        }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_OpenSys_Progress(ref string progress_message)
        */
		// -----------------------------------------------------------------------------
		public static Int32 OpenSys_Progress(ref string progress_message)
        {
            Int32 result = WRAPPER_ERROR;
            StringBuilder str = new StringBuilder(255);

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_OpenSys_Progress() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            //result = APIUT.UT_OpenSys_Progress(str);
            progress_message = str.ToString();
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_CloseSys()
        */
        // -----------------------------------------------------------------------------
        public static Int32 CloseSys()
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CloseSys() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_CloseSys();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_CloseSys() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_CloseSys() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoBandwidthSystem();
        */
		// -----------------------------------------------------------------------------
		public static Int32 InfoBandwidthSystem()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoBandwidthSystem() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_InfoBandwidthSystem();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoBandwidthSystem() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoBandwidthSystem() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_ResetBandwidthSystem();
        */
		// -----------------------------------------------------------------------------
		public static void ResetBandwidthSystem()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ResetBandwidthSystem() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				APIUT.UT_ResetBandwidthSystem();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ResetBandwidthSystem() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_SetLowFrequencySystem();
        */
		// -----------------------------------------------------------------------------
		public static void SetLowFrequencySystem()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetLowFrequencySystem() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				APIUT.UT_SetLowFrequencySystem();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetLowFrequencySystem() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_SetStandardFrequencySystem();
        */
		// -----------------------------------------------------------------------------
		public static void SetStandardFrequencySystem()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetStandardFrequencySystem() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				APIUT.UT_SetStandardFrequencySystem();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetStandardFrequencySystem() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_LoadXMLFileConfig(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 LoadXMLFileConfig(String file)
		{
		Int32 result = WRAPPER_ERROR;
		String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_LoadXMLFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_LoadXMLFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_LoadXMLFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_LoadXMLFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SaveXMLFileConfig(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SaveXMLFileConfig(String file)
		{
		Int32 result = WRAPPER_ERROR;
		String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveXMLFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SaveXMLFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveXMLFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SaveXMLFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_LoadFileConfig(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 LoadFileConfig(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_LoadFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_LoadFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_LoadFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_LoadFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SaveFileConfig(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SaveFileConfig(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SaveFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SaveFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_LoadBinFileAcquisition(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 LoadACQFileAcquisition(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_LoadACQFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_LoadACQFileAcquisition(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_LoadACQFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_LoadACQFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SaveACQFileAcquisition(String file);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SaveACQFileAcquisition(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveACQFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SaveACQFileAcquisition(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveACQFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SaveACQFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoUTChannelName(StringBuilder data, Int32 size_mem, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static String InfoUTChannelName(Int32 ch)
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoUTChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = APIUT.UT_InfoUTChannelName(str, str.Capacity, ch);
				result_str = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoUTChannelName() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoUTChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoUTChannelIsEmitter(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static bool InfoUTChannelIsEmitter(Int32 ch)
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoUTChannelIsEmitter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_InfoUTChannelIsEmitter(ch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoUTChannelIsEmitter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoUTChannelIsEmitter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoUTChannelIsReceiver(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static bool InfoUTChannelIsReceiver(Int32 ch)
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoUTChannelIsReceiver() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_InfoUTChannelIsReceiver(ch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoUTChannelIsReceiver() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoUTChannelIsReceiver() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoUTConnectorsNumber();
        */
		// -----------------------------------------------------------------------------
		public static Int32 InfoUTConnectorsNumber()
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoUTConnectorsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_InfoUTConnectorsNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoUTConnectorsNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoUTConnectorsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_InfoLibraryVersion(StringBuilder data, Int32 size_mem);
        */
		// -----------------------------------------------------------------------------
		public static String InfoLibraryVersion()
		{
		StringBuilder str = new StringBuilder(255);
		Int32 result = WRAPPER_ERROR;
		String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_InfoLibraryVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = APIUT.UT_InfoLibraryVersion(str, str.Capacity);
				result_str = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_InfoLibraryVersion() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_InfoLibraryVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetDSC_HWVersion(ref Int32 branch, ref Int32 major, ref Int32 minor);
        */
		// -----------------------------------------------------------------------------
		public static String GetDSC_HWVersion()
		{
			Int32 result = WRAPPER_ERROR, branch=0, major = 0, minor = 0;
			String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetDSC_HWVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = APIUT.UT_GetDSC_HWVersion(ref branch, ref major, ref minor);
				result_str = String.Format("{0}.{1}.{2}", branch, major, minor);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetDSC_HWVersion() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetDSC_HWVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetDSC_SWVersion(ref Int32 branch, ref Int32 major, ref Int32 minor);
        */
		// -----------------------------------------------------------------------------
		public static String GetDSC_SWVersion()
		{
			Int32 result = WRAPPER_ERROR, branch = 0, major = 0, minor = 0;
			String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetDSC_SWVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = APIUT.UT_GetDSC_SWVersion(ref branch, ref major, ref minor);
				result_str = String.Format("{0}.{1}.{2}", branch, major, minor);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetDSC_SWVersion() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetDSC_SWVersion() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetNoHardware(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetNoHardware(Int32 data)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetNoHardware() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetNoHardware(data);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetNoHardware() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetNoHardware() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetNoHardware()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetNoHardware()
        {
            Int32 result = WRAPPER_ERROR;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetNoHardware() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetNoHardware();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetNoHardware() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSignalTest(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSignalTest(bool data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSignalTest() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSignalTest(data ? 1 : 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSignalTest() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSignalTest() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSignalTest()
        */
		// -----------------------------------------------------------------------------
		public static bool GetSignalTest()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSignalTest() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetSignalTest();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSignalTest() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetError(Int32 error_code, ref string error_message)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetError(Int32 error_code, ref string error_message)
        {
            Int32 result = WRAPPER_ERROR;
            StringBuilder str = new StringBuilder(255);

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetError() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetError(error_code, str);
                error_message = str.ToString();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetError() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_SetFileLogEnabled(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static void SetFileLogEnabled(bool data)
        {
            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetFileLogEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return;
            }
            try
            {
                APIUT.UT_SetFileLogEnabled(data ? 1 : 0);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetFileLogEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetFileLogPath(String data);
        */
		// -----------------------------------------------------------------------------
		public static bool SetFileLogPath(String data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetFileLogPath() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_SetFileLogPath(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetFileLogPath() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetFileLogPath() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_SetFileScanDataEnabled(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static void SetFileScanDataEnabled(bool data)
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetFileScanDataEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return;
			}
			try
			{
				APIUT.UT_SetFileScanDataEnabled(data ? 1 : 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetFileScanDataEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}		
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_PrintFileConfig(String file)
        */
		// -----------------------------------------------------------------------------
		public static Int32 PrintFileConfig(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_PrintFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_PrintFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_PrintFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_PrintFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemory_BufferDifraScope()
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemory_BufferDifraScope()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemory_BufferDifraScope() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemory_BufferDifraScope();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemory_BufferDifraScope() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemoryUsed_BufferDifraScope()
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemoryUsed_BufferDifraScope()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemoryUsed_BufferDifraScope() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemoryUsed_BufferDifraScope();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemoryUsed_BufferDifraScope() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemoryUsed_BufferAcquisitions()
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemoryUsed_BufferAcquisitions()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemoryUsed_BufferAcquisitions() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemoryUsed_BufferAcquisitions();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemoryUsed_BufferAcquisitions() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemoryUsed_BufferAcquisitionsNumber()
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemoryUsed_BufferAcquisitionsNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemoryUsed_BufferAcquisitionsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemoryUsed_BufferAcquisitionsNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemoryUsed_BufferAcquisitionsNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemory_AcquisitionDataChannel()
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemory_AcquisitionDataChannel()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemory_AcquisitionDataChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemory_AcquisitionDataChannel();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemory_AcquisitionDataChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemoryUsed_BufferFrames(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemoryUsed_BufferFrames(Int32 id_vch)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemoryUsed_BufferFrames() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemoryUsed_BufferFrames(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemoryUsed_BufferFrames() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetMemoryUsed_BufferFramesNumber(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetMemoryUsed_BufferFramesNumber(Int32 id_vch)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMemoryUsed_BufferFramesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMemoryUsed_BufferFramesNumber(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMemoryUsed_BufferFramesNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetNetConfig(String ip_address, Int32 tcp_port, Int32 udp_port);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetNetConfig(String ip_address, Int32 tcp_port, Int32 udp_port)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetNetConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetNetConfig(ip_address, tcp_port, udp_port);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetNetConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetNetConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetNetConfig(StringBuilder ip_address, ref Int32 tcp_port, ref Int32 udp_port);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetNetConfig(ref String ip_address, ref Int32 tcp_port, ref Int32 udp_port)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetNetConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetNetConfig(str, ref tcp_port, ref udp_port);
				ip_address = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetNetConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetNetConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.ST_GetLastTemperature(Int32 data)
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetServerLogEnabled(bool data)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetServerLogEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetServerLogEnabled(data ? 1 : 0);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetServerLogEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        MessageBox.Show(error_msg, "UT_SetServerLogEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetServerLogEnabled()
        */
        // -----------------------------------------------------------------------------
        public static bool GetServerLogEnabled(Int32 data)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetServerLogEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetServerLogEnabled();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetServerLogEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        MessageBox.Show(error_msg, "UT_GetServerLogEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result == 1;
        }

        #endregion System Functions

        #region Acquisition Data Functions

        // _____________________________________________________________________________
        // ------ Acqusition Data Functions
        // =============================================================================

        // ------ Control Acquisition Functions ----------------------------------------

        // -----------------------------------------------------------------------------
        /**
        void APIUT.UT_SetAuxiliaryIndex(Int32 data)
        */
        // -----------------------------------------------------------------------------
        public static void SetAuxiliaryStartIndex(Int32 data)
        {
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAuxiliaryStartIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            try
            {
                APIUT.UT_SetAuxiliaryStartIndex(data);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAuxiliaryStartIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            finally
            {
            }
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferLastIndex(ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetBufferLastIndex(ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = ""; 

			
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferLastIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferLastIndex(ref index_trigger, ref index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferLastIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferLastIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}    
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_SetLeftShift(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static void SetLeftShift(bool data)
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetLeftShift() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return;
			}
			try
			{
				APIUT.UT_SetLeftShift(data ? 1 : 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetLeftShift() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEndScan()
        */
		// -----------------------------------------------------------------------------
		public static bool GetEndScan()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEndScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetEndScan();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEndScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEndScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAScanDataNumber(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAScanDataNumber(Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanDataNumber(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanDataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SaveFileAcquisition(String file)
        */
        // -----------------------------------------------------------------------------
        public static void SaveFileAcquisition(String file, Func<String, Int32> end_function = null)
        {
            FormStatusProgress_FileAcquisition form = null;

            if (!dll_file_exists_ && !(UTSCOPE.dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return;
            }
            try
            {
                form = new FormStatusProgress_FileAcquisition("Progress Saving Acquisition File", file, 1, end_function);
                form.Show();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SaveFileAcquisition(String file)
        */
        // -----------------------------------------------------------------------------
  //      public static Int32 SaveFileAcquisition(String file)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	//Int32 trigger_line = 0, auxiliar_line = 0;
		//	String error_msg = "";
		//	//Thread_LoadFileAcquisition thread = null;
		//	//FormStatusProgress_LoadFileAcquisition form = null;

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SaveFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		//using (FormStatusProgress_LoadFileAcquisition form = new FormStatusProgress_LoadFileAcquisition(100))
		//		//using (Thread_LoadFileAcquisition thread = new Thread_LoadFileAcquisition(file))
		//		//{
		//		//	form = new FormStatusProgress_SaveFileAcquisition();
		//		//	form.SetMessage("Saving Scan Data...");
		//		//	form.Show();
		//		//	thread = new Thread_SaveFileAcquisition(file);

		//		//	while (thread != null && thread.Handle != null && thread.Handle.IsAlive)
		//		//	{
		//		//		if ((result = UpdateScanData_Progress(ref progress_text, ref trigger_line, ref auxiliar_line)) < 0) return result;
		//		//		form.SetProgress(trigger_line, auxiliar_line, progress_text);
		//		//		Application.DoEvents();
		//		//		if (form.IsDisposed) return thread.Error;
		//		//	}
		//		//}

		//		result = APIUT.UT_SaveFileAcquisition(file);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_SaveFileAcquisition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//	}
		//	finally
		//	{
		//		if (result < 0)
		//		{
		//			if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
		//			{
		//				message_box_enabled_ = false;
		//				TopMostMessageBox.Show(error_msg, "UT_SaveFileAcquisition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_Acquiring()
        */
		// -----------------------------------------------------------------------------
		public static bool Acquiring()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Acquiring() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_Acquiring();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_Acquiring() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_Acquiring() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_Start()
        */
		// -----------------------------------------------------------------------------
		public static Int32 Start()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Start() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_Start();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_Start() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_Start() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_Pause()
        */
        // -----------------------------------------------------------------------------
        public static Int32 Pause()
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Pause() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_Pause();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_Pause() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_Pause() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_Continue()
        */
        // -----------------------------------------------------------------------------
        public static Int32 Continue()
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Continue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_Continue();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_Continue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_Continue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        void APIUT.UT_BufferClear()
        */
        // -----------------------------------------------------------------------------
        public static void BufferClear()
        {
            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_BufferClear() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return;
            }
            try
            {
                APIUT.UT_BufferClear();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_BufferClear() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_StartMode(Int32 mode, Int32 auxiliary_start_index)
        */
        // -----------------------------------------------------------------------------
        public static Int32 StartMode(Int32 mode, Int32 auxiliary_start_index = 0)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_StartMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_StartMode(mode, auxiliary_start_index);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_StartMode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_StartMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_Stop()
        */
		// -----------------------------------------------------------------------------
		public static Int32 Stop()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Stop() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_Stop();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_Stop() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_Stop() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		// ------ Automatic Acquire Acquisition Functions -------------------------

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ACQ_StartPRF()
        */
		// -----------------------------------------------------------------------------
		public static Int32 ACQ_StartPRF()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_StartPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ACQ_StartPRF();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_StartPRF() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ACQ_StartPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ACQ_StartExternalTrigger()
        */
		// -----------------------------------------------------------------------------
		public static Int32 ACQ_StartExternalTrigger()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_StartExternalTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ACQ_StartExternalTrigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_StartExternalTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ACQ_StartExternalTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ACQ_GetBufferAcquisitionNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ACQ_GetBufferAcquisitionNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_GetBufferAcquisitionNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ACQ_GetBufferAcquisitionNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_GetBufferAcquisitionNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_ACQ_ClearMemory();
        */
		// -----------------------------------------------------------------------------
		public static void ACQ_ClearMemory()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_ClearMemory() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				APIUT.UT_ACQ_ClearMemory();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_ClearMemory() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ACQ_GetBuffer_1(ref Int16 data, UInt32 size_data, ref UInt32 counter, ref UInt32 time_stamp, ref UInt16 status, Int32 timeut_ms, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ACQ_GetBuffer_1(ref Int16[] data, ref UInt32 counter, ref UInt32 time_stamp, ref UInt16 status, Int32 timeut_ms, Int32 id_vch)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_GetBuffer_1() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ACQ_GetBuffer_1(ref data[0], (UInt32)data.Length, ref counter, ref time_stamp, ref status, timeut_ms, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_GetBuffer_1() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ACQ_GetBuffer_1() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ACQ_GetBuffer_2(ref Int16 data, UInt32 size_data, ref UInt32 counter, ref UInt32 time_stamp, ref UInt16 status, Int32 timeut_ms, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ACQ_GetBuffer_2(ref Int16[] data, ref UInt32 counter, ref UInt32 time_stamp, ref Int16[] hw_gate_peak, ref Int16[] hw_gate_peak_pos, ref Int16[] hw_gate_alarm, ref Int16[] sw_gate_peak, ref Int16[] sw_gate_peak_pos, ref Int16[] sw_gate_alarm, ref UInt16 status, Int32 timeut_ms, Int32 id_vch)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ACQ_GetBuffer_2() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ACQ_GetBuffer_2(ref data[0], (UInt32)data.Length, ref counter, ref time_stamp, ref hw_gate_peak[0], ref hw_gate_peak_pos[0], ref hw_gate_alarm[0], ref sw_gate_peak[0], ref sw_gate_peak_pos[0], ref sw_gate_alarm[0], ref status, timeut_ms, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ACQ_GetBuffer_2() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ACQ_GetBuffer_2() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		// ------ Automatic Scan Acquisition Functions -------------------------

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_StartPRFScan()
        */
		// -----------------------------------------------------------------------------
		public static Int32 StartPRFScan()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_StartPRFScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_StartPRFScan();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_StartPRFScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_StartPRFScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_StartEncoderScan(Int32 id_encoder)
        */
		// -----------------------------------------------------------------------------
		public static Int32 StartEncoderScan(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_StartEncoderScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_StartEncoderScan(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_StartEncoderScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_StartEncoderScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAScanDataFormat(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAScanDataFormat(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAScanDataFormat(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanDataFormat() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAScanDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAScanDataFormat()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAScanDataFormat()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAScanDataFormat();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanDataFormat() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAScanDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateDataFormat(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateDataFormat(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateDataFormat(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateDataFormat() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateDataFormat()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateDataFormat()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAScanDataFormat();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateDataFormat() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateDataFormat() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		// ------ Manual User Trigger Acquisition Functions ----------------------------

		// -----------------------------------------------------------------------------
		/**
        int APIUT.UT_Trigger()
        */
		// -----------------------------------------------------------------------------
		public static Int32 Trigger()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_Trigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_Trigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_Trigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_Trigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferAScanData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferAScanData(ref Int16[] data, ref UInt32 n_data, Int32 index_trigger, Int32 index_auxiliar, Int32 id_vch = -1)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
				result = APIUT.UT_GetBufferAScanData(ref data[0], (UInt32)data.Length, ref n_data, (UInt32)index_trigger, (UInt32)index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAScanData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetBufferAScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
			}
			return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferAScanData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferAScanData_int8(ref SByte[] data, ref UInt32 n_data, Int32 index_trigger, Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAScanData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferAScanData_int8(ref data[0], (UInt32)data.Length, ref n_data, (UInt32)index_trigger, (UInt32)index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAScanData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferAScanData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		/nt32 APIUT.UT_GetBufferAScanLastData(ref Int16 data, Int32 size_data, ref UInt32 n_data, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferAScanLastData(ref Int16[] data, ref UInt32 n_data, ref Int32 index_trigger, ref Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_trg = 0, idx_aux = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAScanLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_GetBufferAScanLastData(ref data[0], (UInt32)data.Length, ref n_data, ref idx_trg, ref idx_aux, id_vch)) >= 0)
				{
					index_trigger = Convert.ToInt32(idx_trg);
					index_auxiliar = Convert.ToInt32(idx_aux);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAScanLastData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferAScanLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
		/nt32 APIUT.UT_GetBufferAScanLastData_int8(ref SByte data, Int32 size_data, ref UInt32 n_data, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferAScanLastData_int8(ref SByte[] data, ref UInt32 n_data, ref Int32 index_trigger, ref Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_trg = 0, idx_aux = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAScanLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_GetBufferAScanLastData_int8(ref data[0], (UInt32)data.Length, ref n_data, ref idx_trg, ref idx_aux, id_vch)) >= 0)
				{
					index_trigger = Convert.ToInt32(idx_trg);
					index_auxiliar = Convert.ToInt32(idx_aux);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAScanLastData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferAScanLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanData(ref Int16 data, Int32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanData(ref Int16[] data, ref UInt32 n_data, Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferBScanData(ref data[0], (UInt32)data.Length, ref n_data, (UInt32)index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanData_int8(ref SByte data, Int32 size_data, ref UInt32 n_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanData_int8(ref SByte[] data, ref UInt32 n_data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferBScanData_int8(ref data[0], (UInt32)data.Length, ref n_data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanLastData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanLastData(ref Int16[] data, ref UInt32 n_data, ref Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_aux = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_GetBufferBScanLastData(ref data[0], (UInt32)data.Length, ref n_data, ref idx_aux, id_vch)) >= 0)
					index_auxiliar = Convert.ToInt32(idx_aux);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanLastData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanLastData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, ref UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanLastData_int8(ref SByte[] data, ref UInt32 n_data, ref Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_aux = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_GetBufferBScanLastData_int8(ref data[0], (UInt32)data.Length, ref n_data, ref idx_aux, id_vch)) >= 0)
					index_auxiliar = Convert.ToInt32(idx_aux);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanLastData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanTriggerData(ref Int16 data, UInt32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanTriggerData(ref Int16[] data, ref UInt32 n_data, Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanTriggerData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferBScanTriggerData(ref data[0], (UInt32)data.Length, ref n_data, (UInt32)index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanTriggerData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanTriggerData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferBScanTriggerData_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, UInt32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferBScanTriggerData_int8(ref SByte[] data, ref UInt32 n_data, Int32 index_auxiliar, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferBScanTriggerData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferBScanTriggerData_int8(ref data[0], (UInt32)data.Length, ref n_data, (UInt32)index_auxiliar, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferBScanTriggerData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferBScanTriggerData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_LoadBScanTriggerData(Int32 index_auxiliar, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		//public static Int32 LoadBScanTriggerData(ref Int16[] data, ref UInt32 n_data, Int32 index_auxiliar, Int32 id_vch = -1)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_LoadBScanTriggerData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		result = APIUT.UT_LoadBScanTriggerData(index_auxiliar, id_vch);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_LoadBScanTriggerData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//	}
		//	finally
		//	{
		//		if (result < 0)
		//		{
		//			if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
		//			{
		//				message_box_enabled_ = false;
		//				TopMostMessageBox.Show(error_msg, "UT_LoadBScanTriggerData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}		
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanHWGatePeakADValue_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanHWGatePeakADValue_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanHWGatePeakADValue_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanHWGatePeakADValue_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanHWGatePeakADValue_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanHWGate_PeakADValue(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanHWGate_PeakADValue(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanHWGate_PeakADValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanHWGate_PeakADValue(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanHWGate_PeakADValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanHWGate_PeakADValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanHWGate_PeakADValue_int8(ref SByte data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanHWGate_PeakADValue_int8(ref SByte[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanHWGate_PeakADValue_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanHWGate_PeakADValue_int8(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanHWGate_PeakADValue_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanHWGate_PeakADValue_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanHWGatePositionSample_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanHWGatePositionSample_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanHWGatePositionSample_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanHWGatePositionSample_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanHWGatePositionSample_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanHWGate_PositionSample(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanHWGate_PositionSample(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanHWGate_PositionSample() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanHWGate_PositionSample(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanHWGate_PositionSample() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanHWGate_PositionSample() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanHWGateAlarm_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanHWGateAlarm_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanHWGateAlarm_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanHWGateAlarm_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanHWGateAlarm_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanHWGate_Alarm(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanHWGate_Alarm(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanHWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanHWGate_Alarm(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanHWGate_Alarm() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanHWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanSWGatePeakADValue_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanSWGatePeakADValue_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanSWGatePeakADValue_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanSWGatePeakADValue_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanSWGatePeakADValue_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanSWGate_PeakADValue(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanSWGate_PeakADValue(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanSWGate_PeakADValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanSWGate_PeakADValue(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanSWGate_PeakADValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanSWGate_PeakADValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanSWGatePositionSample_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanSWGatePositionSample_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanSWGatePositionSample_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanSWGatePositionSample_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanSWGatePositionSample_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanSWGate_PositionSample(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanSWGate_PositionSample(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanSWGate_PositionSample() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanSWGate_PositionSample(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanSWGate_PositionSample() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanSWGate_PositionSample() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetCScanSWGateAlarm_DataNumber(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetCScanSWGateAlarm_DataNumber(Int32 id_gate, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetCScanSWGateAlarm_DataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetCScanSWGateAlarm_DataNumber(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetCScanSWGateAlarm_DataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferCScanSWGate_Alarm(ref Int16 data, UInt32 size_data, ref UInt32 n_data, Int32 gate, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferCScanSWGate_Alarm(ref Int16[] data, ref UInt32 n_data, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferCScanSWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferCScanSWGate_Alarm(ref data[0], (UInt32)data.Length, ref n_data, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferCScanSWGate_Alarm() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferCScanSWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferHWGate(ref Int16 ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferHWGate(ref Int16 ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferHWGate(ref ptr_peak_ad_value, ref ptr_position, ref ptr_start_sample, ref peak_value, ref position_time, ref position_distance, ref ptr_alarm, (UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWGate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferHWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferHWGate_int8(ref SByte ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferHWGate_int8(ref SByte ptr_peak_ad_value, ref Int16 ptr_position, ref Int16 ptr_start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 ptr_alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWGate_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferHWGate_int8(ref ptr_peak_ad_value, ref ptr_position, ref ptr_start_sample, ref peak_value, ref position_time, ref position_distance, ref ptr_alarm, (UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWGate_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferHWGate_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferSWGate_Alarm(UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1);
        */
		// -----------------------------------------------------------------------------
		public static bool GetBufferSWGate_Alarm(Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferSWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetBufferSWGate_Alarm((UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferSWGate_Alarm() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferSWGate_Alarm() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferSWGate(ref Int16 peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref Int16 end_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1);
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetBufferSWGate(ref Int16 peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref Int16 end_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferSWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferSWGate(ref peak_ad_value, ref position_sample, ref start_sample, ref end_sample, ref peak_value, ref position_time, ref position_distance, ref alarm, (UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferSWGate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferSWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferSWGate_MultiplePeaks(ref Int16[] peak_ad_value, ref Int16[] position_sample, ref Int16 start_sample, ref float[] peak_value, ref float[] position_time, ref float[] position_distance, ref Int16 alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1);
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetBufferSWGate_MultiplePeaks(ref Int16[] peak_ad_value, ref Int16[] position_sample, ref Int16 start_sample, ref float[] peak_value, ref float[] position_time, ref float[] position_distance, ref Int16 alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 n_peaks, result = WRAPPER_ERROR;
			String error_msg = "";

			if (peak_ad_value == null || position_sample == null || peak_value == null || position_time == null || position_distance == null) return result;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferSWGate_MultiplePeaks() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				n_peaks = peak_ad_value.Length;
				if (n_peaks != position_sample.Length || n_peaks != peak_value.Length || n_peaks != position_time.Length || n_peaks != position_distance.Length)
				{
					if (message_box_enabled_)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show("Error output parameter length", "UT_GetBufferSWGate_MultiplePeaks() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
					return result;
				}
				result = APIUT.UT_GetBufferSWGate_MultiplePeaks(ref peak_ad_value[0], ref position_sample[0], ref start_sample, ref peak_value[0], ref position_time[0], ref position_distance[0], ref alarm, n_peaks, (UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferSWGate_MultiplePeaks() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferSWGate_MultiplePeaks() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferSWGateValue(ref float ptr_peak, ref float ptr_position, ref Int16 ptr_start_sample, ref Int16 ptr_alarm, UInt32 index_trigger, UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferSWGateValue(ref float ptr_peak, ref float ptr_position, ref Int16 ptr_start_sample, ref Int16 ptr_alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferSWGateValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferSWGateValue(ref ptr_peak, ref ptr_position, ref ptr_start_sample, ref ptr_alarm, (UInt32)index_trigger, (UInt32)index_auxiliar, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferSWGateValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferSWGateValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}		
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferHWGateLastData(ref Int16 peak_ad_value, ref Int16 position_sample, ref UInt16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref UInt16 alarm, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferHWGateLastData(ref Int16 peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_aux = 0, idx_trg = 0;
			UInt16 v_alarm = 0, v_start = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWGateLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferHWGateLastData(ref peak_ad_value, ref position_sample, ref v_start, ref peak_value, ref position_time, ref position_distance, ref v_alarm, ref idx_trg, ref idx_aux, id_gate, id_vch);
				index_trigger = (Int32)idx_trg;
				index_auxiliar = (Int32)idx_aux;
				start_sample = (Int16)v_start;
				alarm = (Int16)v_alarm;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWGateLastData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferHWGateLastData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferHWGateLastData_int8(ref SByte peak_ad_value, ref Int16 position_sample, ref UInt16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref UInt16 alarm, ref UInt32 index_trigger, ref UInt32 index_auxiliar, Int32 id_gate, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferHWGateLastData_int8(ref SByte peak_ad_value, ref Int16 position_sample, ref Int16 start_sample, ref float peak_value, ref float position_time, ref float position_distance, ref Int16 alarm, Int32 index_trigger, Int32 index_auxiliar, Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			UInt32 idx_aux = 0, idx_trg = 0;
			UInt16 v_alarm = 0, v_start = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWGateLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferHWGateLastData_int8(ref peak_ad_value, ref position_sample, ref v_start, ref peak_value, ref position_time, ref position_distance, ref v_alarm, ref idx_trg, ref idx_aux, id_gate, id_vch);
				index_trigger = (Int32)idx_trg;
				index_auxiliar = (Int32)idx_aux;
				start_sample = (Int16)v_start;
				alarm = (Int16)v_alarm;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWGateLastData_int8() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetBufferHWGateLastData_int8() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTriggerErrorLast(ref UInt32 index_trg, ref UInt32 index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt16 GetBufferTriggerErrorLast(Int32 id_vch = 0)
        {
            UInt16 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTriggerErrorLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTriggerErrorLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTriggerErrorLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTriggerError(UInt32 index_trg, UInt32 index_aux, int id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt16 GetBufferTriggerError(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt16 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTriggerError() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTriggerError(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTriggerError() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTimeStampLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferTimeStampLast(Int32 id_vch = 0)
        {
            UInt32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTimeStampLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTimeStampLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTimeStampLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTimeStamp(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferTimeStamp(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTimeStamp() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTimeStamp(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTimeStamp() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferAcqCounterLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferAcqCounterLast(Int32 id_vch = 0)
        {
            UInt32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAcqCounterLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferAcqCounterLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAcqCounterLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferAcqCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferAcqCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt32 result = 0;
            
            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferAcqCounter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferAcqCounter(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferAcqCounter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTrgCounterLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferTrgCounterLast(Int32 id_vch = 0)
        {
            UInt32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTrgCounterLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTrgCounterLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTrgCounterLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferTrgCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferTrgCounter(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferTrgCounter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferTrgCounter(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferTrgCounter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt16 APIUT.UT_GetBufferHWFreeMemoryLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt16 GetBufferHWFreeMemoryLast(Int32 id_vch = 0)
        {
            UInt16 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWFreeMemoryLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferHWFreeMemoryLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWFreeMemoryLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetBufferUserTagLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferUserTagLast(Int32 id_vch = 0)
        {
            UInt32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWFreeMemoryLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferHWFreeMemoryLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferUserTagLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt16 APIUT.UT_GetBufferHWFreeMemory(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt16 GetBufferHWFreeMemory(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt16 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferHWFreeMemory() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferHWFreeMemory(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferHWFreeMemory() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetBufferUserTag(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferUserTag(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferUserTag() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferUserTag(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferUserTag() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferEncoderValue(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetBufferEncoderValue(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch = 0)
        {
            Int32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferEncoderValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferEncoderValue(index_trg, index_aux, id_encoder, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferEncoderValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferEncoderValueLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_encoder, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetBufferEncoderValueLast(Int32 id_encoder, Int32 id_vch = 0)
        {
            Int32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferEncoderValueLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferEncoderValueLast(ref idx_trg, ref idx_aux, id_encoder, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferEncoderValueLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetBufferEncoderIndex(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferEncoderIndex(UInt32 index_trg, UInt32 index_aux, Int32 id_encoder, Int32 id_vch = 0)
        {
            UInt32 result = 0;
            
            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferEncoderIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferEncoderIndex(index_trg, index_aux, id_encoder, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferEncoderIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetBufferEncoderIndexLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_encoder, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetBufferEncoderIndexLast(Int32 id_encoder, Int32 id_vch = 0)
        {
            UInt32 result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferEncoderIndexLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetBufferEncoderIndexLast(ref idx_trg, ref idx_aux, id_encoder, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferEncoderIndexLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetTriggerErrorPRFCounter();
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetTriggerErrorPRFCounter()
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerErrorPRFCounter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetTriggerErrorPRFCounter();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerErrorPRFCounter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetTriggerErrorNoArmedCounter();
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetTriggerErrorNoArmedCounter()
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerErrorNoArmedCounter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetTriggerErrorNoArmedCounter();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerErrorNoArmedCounter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        UInt32 APIUT.UT_GetTriggerErrorNoMemoryCounter();
        */
        // -----------------------------------------------------------------------------
        public static UInt32 GetTriggerErrorNoMemoryCounter()
        {
            UInt32 result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerErrorNoMemoryCounter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetTriggerErrorNoMemoryCounter();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerErrorNoMemoryCounter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Byte APIUT.UT_GetBufferDataLostLast(ref UInt32 index_trg, ref UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static bool GetBufferDataLostLast(Int32 id_vch = 0)
        {
            Byte result = 0;
            UInt32 idx_aux = 0, idx_trg = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferDataLostLast() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return true;
            }
            try
            {
                result = APIUT.UT_GetBufferDataLostLast(ref idx_trg, ref idx_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferDataLostLast() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetBufferDataLost(UInt32 index_trg, UInt32 index_aux, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static bool GetBufferDataLost(UInt32 index_trg, UInt32 index_aux, Int32 id_vch = 0)
        {
            Byte result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferDataLost() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return true;
            }
            try
            {
                result = APIUT.UT_GetBufferDataLost(index_trg, index_aux, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferDataLost() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result == 1;
        }

        #endregion Acquisition Data Functions

        #region Acquisition Parameters Functions

        // _____________________________________________________________________________
        // ------ Acquisition Parameters Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetGain(float data, Int32 id_vch)
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetGain(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetGain(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetGain(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetGain(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetGain(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAcqMode(Int32 data, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAcqMode(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAcqMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAcqMode(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAcqMode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAcqMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAcqMode(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAcqMode(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcqMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcqMode(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcqMode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcqMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAttenuator(Int32 data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAttenuator(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "SetAttenuator() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAttenuator(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "SetAttenuator() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "SetAttenuator() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAttenuator(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetAttenuator(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAttenuator() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetAttenuator(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAttenuator() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAttenuator() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTriggerLevelEnable(Int32 data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTriggerLevelEnable(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTriggerLevelEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTriggerLevelEnable(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTriggerLevelEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTriggerLevelEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTriggerLevel(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTriggerLevel(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTriggerLevel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTriggerLevel(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTriggerLevel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTriggerLevel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetMaterialVelocity(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetMaterialVelocity(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetMaterialVelocity() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetMaterialVelocity(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetMaterialVelocity() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetMaterialVelocity() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetMaterialVelocity(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetMaterialVelocity(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMaterialVelocity() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMaterialVelocity(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMaterialVelocity() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetMaterialVelocity() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetMaterialVelocityType(String material, Int32 material_velocity_type, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetMaterialVelocityType(String material, Int32 material_velocity_type, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetMaterialVelocityType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetMaterialVelocityType(material, material_velocity_type, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetMaterialVelocityType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetMaterialVelocityType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetMaterialVelocityType(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetMaterialVelocityType(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMaterialVelocityType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMaterialVelocityType(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMaterialVelocityType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetMaterialVelocityType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetMaterial(String data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetMaterial(String data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetMaterial() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetMaterial(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetMaterial() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetMaterial() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetMaterial(StringBuilder data, Int32 size_mem, Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetMaterial(ref string data, Int32 id_vch = -1)
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMaterial() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				result = APIUT.UT_GetMaterial(str, data.Length, id_vch);
				data = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMaterial() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetMaterial() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetPRF(float data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPRF(float data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetPRF(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetPRF() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetPRF()
        */
		// -----------------------------------------------------------------------------
		public static float GetPRF()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetPRF();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPRF() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSwPRF(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSwPRF(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSwPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSwPRF(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSwPRF() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSwPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSwPRF()
        */
		// -----------------------------------------------------------------------------
		public static float GetSwPRF()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSwPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSwPRF();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSwPRF() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSwPRF() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_SetAcqDistance(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float SetAcqDistance(float data, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAcqDistance(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAcqDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetAcqDistance(Int32 ch);
        */
		// -----------------------------------------------------------------------------
		public static float GetAcqDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcqDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcqDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_SetAcqTime(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float SetAcqTime(float data, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAcqTime(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAcqTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetAcqTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetAcqTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcqTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcqTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAcqDelayTime(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAcqDelayTime(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAcqDelayTime(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAcqDelayTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetAcqDelayTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetAcqDelayTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcqDelayTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcqDelayTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAcqDelayDistance(float data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAcqDelayDistance(float data, Int32 id_vch = -1)
		{
			Int32 tgc_size=0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAcqDelayDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAcqDelayDistance(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAcqDelayDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGC() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGC() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetAcqDelayDistance(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetAcqDelayDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcqDelayDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcqDelayDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcqDelayDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcqDelayDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTriggerSource(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTriggerSource(Int32 data)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTriggerSource() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetTriggerSource(data);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTriggerSource() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetTriggerSource() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTriggerSource()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTriggerSource()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerSource() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTriggerSource();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerSource() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTriggerSource() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTriggerLevelEnable(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTriggerLevelEnable(Int32 id_vch = -1)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg  = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerLevelEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetTriggerLevelEnable(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerLevelEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetTriggerLevelEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetTriggerLevel(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetTriggerLevel(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerLevel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTriggerLevel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerLevel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTriggerLevel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSamplesTime(ref float samples_time, Int32 size_data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSamplesTime(ref float[] samples_time, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSamplesTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSamplesTime(ref samples_time[0], samples_time.Length, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSamplesTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSamplesTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSamplesDistance(float[] samples_distance, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSamplesDistance(ref float[] samples_distance, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSamplesDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSamplesDistance(ref samples_distance[0], samples_distance.Length, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSamplesDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSamplesDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTriggerEntryPoint(ref float x_coordinate, Int32 size_data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTriggerEntryPoint(ref float[] x_coordinate)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTriggerEntryPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTriggerEntryPoint(ref x_coordinate[0], x_coordinate.Length);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTriggerEntryPoint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTriggerEntryPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAuxiliarEntryPoint(ref float coordinate_auxiliar_line, Int32 size_data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAuxiliarEntryPoint(ref float[] coordinate_auxiliar_line)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAuxiliarEntryPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAuxiliarEntryPoint(ref coordinate_auxiliar_line[0], coordinate_auxiliar_line.Length);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAuxiliarEntryPoint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAuxiliarEntryPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

        #endregion Acquisition Parameters Functions

        #region Digital Signal Processing Functions

        // _____________________________________________________________________________
        // ------ Digital Signal Processing Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetWaveletEnable(Int32 data, Int32 ch)
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetWaveletEnable(bool data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetWaveletEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetWaveletEnable(data ? 1 : 0, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetWaveletEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetWaveletEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetWaveletEnable(Int32 ch)
        */
        // -----------------------------------------------------------------------------
        public static bool GetWaveletEnable(Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetWaveletEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetWaveletEnable(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetWaveletEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetWaveletEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetSamplingFrequency(Int32 data, Int32 ch)
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetSamplingFrequency(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSamplingFrequency(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSamplingFrequency(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSamplingFrequency(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSamplingFrequency(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAutoSamplingFrequency(Int32 data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAutoSamplingFrequency(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAutoSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAutoSamplingFrequency(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAutoSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAutoSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAutoSamplingFrequency(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetAutoSamplingFrequency(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAutoSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetAutoSamplingFrequency(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAutoSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAutoSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetDownSamplingFactor(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetDownSamplingFactor(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetDownSamplingFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetDownSamplingFactor(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetDownSamplingFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetDownSamplingFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetProcessingType(Int32 type, Int32 n_signals, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetProcessingType(Int32 type, Int32 n_signals, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetProcessingType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetProcessingType(type, n_signals, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetProcessingType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetProcessingType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetProcessingType(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetProcessingType(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetProcessingType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetProcessingType(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetProcessingType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetProcessingType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetProcessingNSignals(Int32 type, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetProcessingNSignals(Int32 type, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetProcessingNSignals() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetProcessingNSignals(type, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetProcessingNSignals() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetProcessingNSignals() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAverageNSignalsRegister(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAverageNSignalsRegister(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAverageNSignalsRegister() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAverageNSignalsRegister(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAverageNSignalsRegister() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAverageNSignalsRegister() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEMIFilterNSignalsRegister(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEMIFilterNSignalsRegister(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEMIFilterNSignalsRegister() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEMIFilterNSignalsRegister(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEMIFilterNSignalsRegister() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEMIFilterNSignalsRegister() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetReductionFactor(Int32 data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetReductionFactor(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetReductionFactor(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetReductionFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetReductionFactor(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetReductionFactor(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetReductionFactor(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetReductionFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWRFFilterLimitLow(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWRFFilterLimitLow(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWRFFilterLimitLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWRFFilterLimitLow(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWRFFilterLimitLow() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWRFFilterLimitLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWRFFilterLimitLow()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWRFFilterLimitLow()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWRFFilterLimitLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWRFFilterLimitLow();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWRFFilterLimitLow() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWRFFilterLimitLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWRFFilterEnable(Int32 data, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWRFFilterEnable(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWRFFilterEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWRFFilterEnable(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWRFFilterEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWRFFilterEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWRFFilterEnable(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetHWRFFilterEnable(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWRFFilterEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetHWRFFilterEnable(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWRFFilterEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWRFFilterEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWRFFilter(float low_frequency, float high_frequency, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWRFFilter(float low_frequency, float high_frequency, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWRFFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWRFFilter(low_frequency, high_frequency, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWRFFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWRFFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWRFFilterLow(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWRFFilterLow(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWRFFilterLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWRFFilterLow(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWRFFilterLow() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWRFFilterLow() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWRFFilterHigh(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWRFFilterHigh(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWRFFilterHigh() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWRFFilterHigh(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWRFFilterHigh() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWRFFilterHigh() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetSMAFilter(ref Int32 enabled, ref Int32 kernel, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static bool GetSMAFilter(ref Int32 kernel, Int32 id_vch = -1)
        {
            Int32 enabled = 0, result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSMAFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetSMAFilter(ref enabled, ref kernel, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSMAFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return enabled == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetEMAFilter(ref Int32 enabled, ref float factor, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static bool GetEMAFilter(ref float factor, Int32 id_vch = -1)
        {
            Int32 enabled = 0, result = 0;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEMAFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetEMAFilter(ref enabled, ref factor, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEMAFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return enabled == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetEMAFilter(Int32 enabled, float factor, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetEMAFilter(bool enabled, float factor, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEMAFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetEMAFilter(enabled ? 1 : 0, factor, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEMAFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetSMAFilter(Int32 enabled, Int32 kernel, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetSMAFilter(bool enabled, Int32 kernel, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSMAFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetSMAFilter(enabled ? 1 : 0, kernel, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSMAFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentEnabled(Int32 data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentEnabled(bool data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentEnabled(data ? 1 : 0, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentThreshold(float data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentThreshold(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentThreshold() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentThreshold(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentThreshold() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentThreshold() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentStartDistance(float data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentStartDistance(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentStartDistance(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentStartTime(float data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentStartTime(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentStartTime(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentEndDistance(float data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentEndDistance(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentEndDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentEndDistance(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentEndDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentEndDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAScanAlignmentEndTime(float data, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAScanAlignmentEndTime(float data, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAScanAlignmentEndTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAScanAlignmentEndTime(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAScanAlignmentEndTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAScanAlignmentEndTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetAScanAlignmentEnabled(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static bool GetAScanAlignmentEnabled(Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentEnabled(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        float APIUT.UT_GetAScanAlignmentThreshold(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentThreshold(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentThreshold() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentThreshold(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentThreshold() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentThreshold() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        float APIUT.UT_GetAScanAlignmentStartDistance(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentStartDistance(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentStartDistance(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        float APIUT.UT_GetAScanAlignmentStartTime(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentStartTime(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentStartTime(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetAScanAlignmentStartSamples(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentStartSamples(Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentStartSamples(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentStartSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        float APIUT.UT_GetAScanAlignmentEndDistance(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentEndDistance(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentEndDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentEndDistance(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentEndDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentEndDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        float APIUT.UT_GetAScanAlignmentEndTime(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentEndTime(Int32 id_vch = -1)
        {
            float result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentEndTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentEndTime(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentEndTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentEndTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetAScanAlignmentEndSamples(Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static float GetAScanAlignmentEndSamples(Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAScanAlignmentEndSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetAScanAlignmentEndSamples(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAScanAlignmentEndSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAScanAlignmentEndSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        
        #endregion Digital Signal Processing Functions

        #region Virtual Channels Functions

        // _____________________________________________________________________________
        // ------ Virtual Channels Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_AddVirtualChannel(String name, Int32 tx, Int32 rx, Int32 pe_tr)
        */
        // -----------------------------------------------------------------------------
        public static Int32 AddVirtualChannel(String name, Int32 tx, Int32 rx, bool pe_tr)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_AddVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_AddVirtualChannel(name, tx, rx, pe_tr ? 1 : 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_AddVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_AddVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_DeleteVirtualChannel(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 DeleteVirtualChannel(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DeleteVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_DeleteVirtualChannel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_DeleteVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_DeleteVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_DeleteVirtualChannelName(String name)
        */
		// -----------------------------------------------------------------------------
		public static Int32 DeleteVirtualChannelName(String name)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DeleteVirtualChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_DeleteVirtualChannelName(name);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_DeleteVirtualChannelName() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_DeleteVirtualChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_DeleteVirtualChannels()
        */
		// -----------------------------------------------------------------------------
		public static Int32 DeleteVirtualChannels()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DeleteVirtualChannels() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_DeleteVirtualChannels();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_DeleteVirtualChannels() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_DeleteVirtualChannels() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetVirtualChannelsNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetVirtualChannelsNumber()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetVirtualChannelsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetVirtualChannelsNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetVirtualChannelsNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetVirtualChannelsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetVirtualChannelName(StringBuilder name, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static String GetVirtualChannelName(Int32 id_vch = -1)
		{
			String result = "", error_msg = "";
			Int32 data_int = 0;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetVirtualChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((data_int = APIUT.UT_GetVirtualChannelName(str, id_vch)) >= 0)
					result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetVirtualChannelName() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (data_int < 0)
				{
					if (message_box_enabled_ && GetError(data_int, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetVirtualChannelName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTXVirtualChannel(Int32 ind)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTXVirtualChannel(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTXVirtualChannel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTXVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetRXVirtualChannel(Int32 ind)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetRXVirtualChannel(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetRXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetRXVirtualChannel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetRXVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetRXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTXRXVirtualChannel(Int32 tx, Int32 rx, Int32 pe_tr, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTXRXVirtualChannel(Int32 tx, Int32 rx, Int32 pe_tr, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTXRXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTXRXVirtualChannel(tx, rx, pe_tr, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTXRXVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTXRXVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetVirtualChannelMode(Int32 ind)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetVirtualChannelMode(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetVirtualChannelMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetVirtualChannelMode(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetVirtualChannelMode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetVirtualChannelMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetVirtualChannelMode(Int32 data, Int32 ind)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetVirtualChannelMode(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetVirtualChannelMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetVirtualChannelMode(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetVirtualChannelMode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetVirtualChannelMode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSelectedVirtualChannel(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSelectedVirtualChannel(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSelectedVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSelectedVirtualChannel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSelectedVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSelectedVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSelectedVirtualChannel()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSelectedVirtualChannel()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSelectedVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSelectedVirtualChannel();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSelectedVirtualChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSelectedVirtualChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CopyChannel(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 CopyChannel(Int32 id_vch)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CopyChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CopyChannel(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CopyChannel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_CopyChannel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion Virtual Channels Functions

		#region TGC Curve Functions

		// _____________________________________________________________________________
		// ------ TGC Curve Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCEnable(Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCEnable(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCEnable(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCEnable(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCEnable(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetTGCEnable(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_DeleteTGCPoint(Int32 point, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool DeleteTGCPoint(Int32 point, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DeleteTGCPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_DeleteTGCPoint(point, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_DeleteTGCPoint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_DeleteTGCPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_AddTGCPoint(Int32 point, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool AddTGCPoint(Int32 point, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_AddTGCPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_AddTGCPoint(point, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_AddTGCPoint() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_AddTGCPoint() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_AddTGCPointTime(float time, float gain, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool AddTGCPointTime(float time, float gain, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_AddTGCPointTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_AddTGCPointTime(time, gain, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_AddTGCPointTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_AddTGCPointTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_AddTGCPointDistance(float distance, float gain, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool AddTGCPointDistance(float distance, float gain, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_AddTGCPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_AddTGCPointDistance(distance, gain, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_AddTGCPointDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_AddTGCPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCType(Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCType(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCType(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCType(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCType(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCType(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCSoftwareEnabled(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCSoftwareEnabled(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSoftwareEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCSoftwareEnabled(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSoftwareEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSoftwareEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCHardwareEnabled(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCHardwareEnabled(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCHardwareEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCHardwareEnabled(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCHardwareEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCHardwareEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCConfigType(Int32 data, Int32 id_vch = -1)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCConfigType(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCConfigType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCConfigType(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCConfigType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCConfigType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCConfigType(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCConfigType(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCConfigType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCConfigType(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCConfigType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCConfigType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCPointTime(float time, float gain, Int32 point, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCPointTime(float time, float gain, Int32 point, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCPointTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCPointTime(time, gain, point, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCPointTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCPointTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCPointDistance(float distance, float gain, Int32 point, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCPointDistance(float distance, float gain, Int32 point, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCPointDistance(distance, gain, point, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCPointDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCSlopeDistance(float start_point_distance, float start_gain, float end_gain, float width_distance, float slope, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCSlopeDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCSlopeDistance(start_point_distance, start_gain, end_gain, width_distance, slope, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCSlopeDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCSlopeDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCCurveDistance(float[] distance, float[] gain, UInt16 n_points, int id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCCurveDistance(float[] distance, float[] gain, Int32 id_vch = -1)
		{
			Int32 n_points, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCCurveDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((n_points = distance.Length) == gain.Length)
					result = APIUT.UT_SetTGCCurveDistance(distance, gain, n_points, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCCurveDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCCurveDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPointsTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCPointsTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCPtos_PointsNumber(id_vch)) > 0)
				{
					if (tgc_time == null || tgc_gain == null || tgc_time.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_time, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCPointsTime(ref tgc_time[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPointsTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCPtos_PointsNumber(id_vch)) > 0)
				{
					if (tgc_distance == null || tgc_gain == null || tgc_distance.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_distance, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCPointsDistance(ref tgc_distance[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPointsDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPointsTGCTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPointsTGCTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPointsTGCTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCPtoCfgPointsNumber(id_vch)) > 0)
				{
					if (tgc_time == null || tgc_gain == null || tgc_time.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_time, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCPtoCfgPointsTime(ref tgc_time[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPointsTGCTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetPointsTGCTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetPointsTGCTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPtoCfgPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCPtoCfgPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPtoCfgPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCPtos_PointsNumber(id_vch)) > 0)
				{
					if (tgc_distance == null || tgc_gain == null || tgc_distance.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_distance, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCPtoCfgPointsDistance(ref tgc_distance[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPtoCfgPointsDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPtoCfgPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPtoCfgPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPtos_PointsNumber(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCPtos_PointsNumber(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPtos_PointsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCPtos_PointsNumber(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPtos_PointsNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPtos_PointsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCInterpolatedPointsNumber(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCInterpolatedPointsNumber(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCInterpolatedPointsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCInterpolatedPointsNumber(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCInterpolatedPointsNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCInterpolatedPointsNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCInterpolatedPointsTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCInterpolatedPointsTime(ref float[] tgc_time, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCInterpolatedPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCInterpolatedPointsNumber(id_vch)) > 0)
				{
					if (tgc_time == null || tgc_gain == null || tgc_time.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_time, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCPointsDistance(ref tgc_time[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCInterpolatedPointsTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCInterpolatedPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGCInterpolatedPointsTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCInterpolatedPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 size_data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCInterpolatedPointsDistance(ref float[] tgc_distance, ref float[] tgc_gain, Int32 id_vch = -1)
		{
			Int32 tgc_size = 0, result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCInterpolatedPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((tgc_size = APIUT.UT_GetTGCInterpolatedPointsNumber(id_vch)) > 0)
				{
					if (tgc_distance == null || tgc_gain == null || tgc_distance.Length != tgc_size || tgc_gain.Length != tgc_size)
					{
						Array.Resize(ref tgc_distance, tgc_size);
						Array.Resize(ref tgc_gain, tgc_size);
					}
					result = APIUT.UT_GetTGCInterpolatedPointsDistance(ref tgc_distance[0], ref tgc_gain[0], tgc_size, id_vch);
				}
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCInterpolatedPointsDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCInterpolatedPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
				if (tgc_size < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(tgc_size), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetTGCInterpolatedPointsDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPointsTGCSize(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		//public static Int32 GetPointsTGCSize(Int32 id_vch = -1)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPointsTGCSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		result = APIUT.UT_GetPointsTGCSize(id_vch);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPointsTGCSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//	}
		//	finally
		//	{
		//		if (result < 0)
		//		{
		//			if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
		//			{
		//				message_box_enabled_ = false;
		//				TopMostMessageBox.Show(error_msg, "UT_GetPointsTGCSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSlopeTGCSize(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSlopeTGCSize(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSlopeTGCSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSlopeTGCSize(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSlopeTGCSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSlopeTGCSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCLinkedEchoStartEnable(Int32 data, Int32 id_gate, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCLinkedEchoStartEnable(bool data, Int32 id_gate = 0, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCLinkedEchoStartEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCLinkedEchoStartEnable(data ? 1 : 0, id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCLinkedEchoStartEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCLinkedEchoStartEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCLinkedEchoStartEnable(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCLinkedEchoStartEnable(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCLinkedEchoStartEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCLinkedEchoStartEnable(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCLinkedEchoStartEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCLinkedEchoStartEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCLinkedEchoStartDistance(float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCLinkedEchoStartDistance(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCLinkedEchoStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCLinkedEchoStartDistance(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCLinkedEchoStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCLinkedEchoStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetTGCLinkedEchoStartDistance(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetTGCLinkedEchoStartDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCLinkedEchoStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCLinkedEchoStartDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCLinkedEchoStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCLinkedEchoStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCExtended(Int32 extended_start, Int32 extended_end, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCExtended(bool extended_start, bool extended_end, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCExtended(extended_start ? 1 : 0, extended_end ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCExtended() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCSlopeExtendedStartGain(Int32 data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCSlopeExtendedStartGain(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCSlopeExtendedStartGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCSlopeExtendedStartGain(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCSlopeExtendedStartGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCSlopeExtendedStartGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetTGCSlopeExtendedEndGain(Int32 data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetTGCSlopeExtendedEndGain(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetTGCSlopeExtendedEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTGCSlopeExtendedEndGain(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetTGCSlopeExtendedEndGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetTGCSlopeExtendedEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPointsStartExtended(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCPointsStartExtended(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPointsStartExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCPointsStartExtended(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPointsStartExtended() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsStartExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPointsEndExtended(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCPointsEndExtended(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPointsEndExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCPointsEndExtended(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPointsEndExtended() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsEndExtended() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCSlopeExtendedStartGain(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool GetTGCSlopeExtendedStartGain(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSlopeExtendedStartGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result == 1;
			}
			try
			{
				result = APIUT.UT_GetTGCSlopeExtendedStartGain(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSlopeExtendedStartGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSlopeExtendedStartGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCSlopeExtendedEndGain(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCSlopeExtendedEndGain(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSlopeExtendedEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCSlopeExtendedEndGain(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSlopeExtendedEndGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSlopeExtendedEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCSlopeStartPointDistance(ref float distance, ref float gain, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCSlopeStartPointDistance(ref float distance, ref float gain, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSlopeStartPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCSlopeStartPointDistance(ref distance, ref gain, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSlopeStartPointDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSlopeStartPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetTGCSlopeEndGain(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetTGCSlopeEndGain(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSlopeEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCSlopeEndGain(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSlopeEndGain() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSlopeEndGain() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetTGCPointsStartPointDistance(ref float distance, ref float gain, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetTGCPointsStartPointDistance(ref float distance, ref float gain, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCPointsStartPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCPointsStartPointDistance(ref distance, ref gain, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCPointsStartPointDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCPointsStartPointDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetTGCSlope(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetTGCSlope(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCSlope() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCSlope(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCSlope() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCSlope() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetTGCWidthDistance(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetTGCWidthDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetTGCWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTGCWidthDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetTGCWidthDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetTGCWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_TGCReset(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 TGCReset(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_TGCReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_TGCReset(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_TGCReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_TGCReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_TGCPrintFileConfig(String file);
        */
		// -----------------------------------------------------------------------------
		public static Int32 TGCPrintFileConfig(String file)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_TGCPrintFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_TGCPrintFileConfig(file);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_TGCPrintFileConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_TGCPrintFileConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion TGC Curve Functions

		#region Pulser Functions

		// _____________________________________________________________________________
		// ------ Pulser Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetPulserEnable(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPulserEnable(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetPulserEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetPulserEnable(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetPulserEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetPulserEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPulserEnable()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPulserEnable()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPulserEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetPulserEnable();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPulserEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetPulserEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetPulseWidth(float pulse_width, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPulseWidth(float data, Int32 id_vch = -1)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetPulseWidth(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPulseWidth(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPulseWidth(Int32 id_vch = -1)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetPulseWidth(id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetPulsesNumber(Int32 n_pulses, Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPulsesNumber(Int32 data, Int32 id_vch = -1)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetPulsesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetPulsesNumber(data, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetPulsesNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetPulsesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPulsesNumber(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPulsesNumber(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPulsesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetPulsesNumber(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPulsesNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetPulsesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetPulseAmplitude(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetPulseAmplitude(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetPulseAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetPulseAmplitude(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetPulseAmplitude() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetPulseAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPulseAmplitude()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPulseAmplitude()
		{
			Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPulseAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetPulseAmplitude();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPulseAmplitude() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetPulseAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetPulseAmplitudeCode()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetPulseAmplitudeCode()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetPulseAmplitudeCode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetPulseAmplitudeCode();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetPulseAmplitudeCode() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetPulseAmplitudeCode() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAutoPulseWidth(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAutoPulseWidth(Int32 data)
		{
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAutoPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAutoPulseWidth(data);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAutoPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAutoPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAutoPulseWidth()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAutoPulseWidth()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAutoPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAutoPulseWidth();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAutoPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAutoPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetExternalTriggerMask(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetExternalTriggerMask(bool data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetExternalTriggerMask() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetExternalTriggerMask(data ? 1 : 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetExternalTriggerMask() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetExternalTriggerMask() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetExternalTriggerMask()
        */
		// -----------------------------------------------------------------------------
		public static bool GetExternalTriggerMask()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetExternalTriggerMask() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetExternalTriggerMask();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetExternalTriggerMask() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetExternalTriggerMask() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}

		#endregion Pulser Functions

		#region UT Probe Parameters

		// _____________________________________________________________________________
		// ------ UT Probe Parameters
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetProbeFrequency(float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetProbeFrequency(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetProbeFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetTransducerFrequency(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetProbeFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetProbeFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetProbeFrequency(Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetProbeFrequency(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetProbeFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetTransducerFrequency(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetProbeFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetProbeFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion UT Probe Parameters

		#region Hardware Gates Functions

		// _____________________________________________________________________________
		// ------ Hardware Gates Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateEnable(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateEnable(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateEnable(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateEnable(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateType(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateType(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "SetHWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateType(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "SetHWGateType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "SetHWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateType(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateType(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateType(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateFirstLinked(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateFirstLinked(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateFirstLinked(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateFirstLinked() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateFirstLinked(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateFirstLinked(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateFirstLinked(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateFirstLinked() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateStartDistance(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateStartDistance(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateStartDistance(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateStartTime(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateStartTime(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateStartTime(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateStartSamples(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateStartSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWGateStartDistance(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWGateStartDistance(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateStartDistance(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWGateStartTime(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWGateStartTime(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateStartTime(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateStartSamples(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateStartSamples(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateStartSamples(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateStartSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateWidthDistance(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateWidthDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateWidthTime(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateWidthTime(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateWidthTime(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateWidthTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateWidthSamples(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateWidthSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWGateWidthDistance(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWGateWidthDistance(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateWidthDistance(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateWidthDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWGateWidthTime(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWGateWidthTime(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateWidthTime(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateWidthTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateWidthSamples(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateWidthSamples(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateWidthSamples(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateWidthSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetHWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetHWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetHWGateThresholdValue(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateThresholdValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetHWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetHWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		//public static Int32 SetHWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetHWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		result = APIUT.UT_SetHWGateThresholdAD(id_gate, data, id_vch);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_SetHWGateThresholdAD() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//	}
		//	finally
		//	{
		//		if (result < 0)
		//		{
		//			if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
		//			{
		//				message_box_enabled_ = false;
		//				TopMostMessageBox.Show(error_msg, "UT_SetHWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetHWGateThresholdValue(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetHWGateThresholdValue(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateThresholdValue(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateThresholdValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			//finally
			//{
			//	if (result < 0)
			//	{
			//		if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
			//		{
			//			message_box_enabled_ = false;
			//			TopMostMessageBox.Show(error_msg, "UT_GetHWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
			//			message_box_enabled_ = true;
			//		}
			//	}
			//}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetHWGateThresholdAD(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetHWGateThresholdAD(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetHWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetHWGateThresholdAD(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetHWGateThresholdAD() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			//finally
			//{
			//	if (result < 0)
			//	{
			//		if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
			//		{
			//			message_box_enabled_ = false;
			//			TopMostMessageBox.Show(error_msg, "UT_GetHWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
			//			message_box_enabled_ = true;
			//		}
			//	}
			//}
			return result;
		}

		#endregion Hardware Gates Functions

		#region Software Gates Functions

		// _____________________________________________________________________________
		// ------ Software Gates Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateEnable(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateEnable(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateEnable(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSWGateEnable(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateEnable(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateEnable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateEnable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateType(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateType(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "SetSWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateType(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "SetSWGateType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "SetSWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateType(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSWGateType(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateType(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateStartDistance(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateStartDistance(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateStartDistance(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateStartTime(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateStartTime(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateStartTime(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateStartSamples(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateStartSamples(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateStartSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSWGateStartDistance(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSWGateStartDistance(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateStartDistance(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateStartDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateStartDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSWGateStartTime(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSWGateStartTime(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateStartTime(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateStartTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateStartTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateStartSamples(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSWGateStartSamples(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateStartSamples(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateStartSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateStartSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateWidthDistance(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateWidthDistance(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateWidthDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateWidthTime(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateWidthTime(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateWidthTime(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateWidthTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateWidthSamples(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateWidthSamples(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateWidthSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSWGateWidthDistance(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSWGateWidthDistance(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateWidthDistance(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateWidthDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateWidthDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSWGateWidthTime(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSWGateWidthTime(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateWidthTime(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateWidthTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateWidthTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateWidthSamples(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSWGateWidthSamples(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateWidthSamples(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateWidthSamples() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateWidthSamples() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateThresholdValue(Int32 id_gate, float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateThresholdValue(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateThresholdValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateThresholdAD(Int32 id_gate, Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateThresholdAD(id_gate, data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateThresholdAD() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetSWGateThresholdValue(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static float GetSWGateThresholdValue(Int32 id_gate, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateThresholdValue(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateThresholdValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			//finally
			//{
			//	if (result < 0)
			//	{
			//		if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
			//		{
			//			message_box_enabled_ = false;
			//			TopMostMessageBox.Show(error_msg, "UT_GetSWGateThresholdValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
			//			message_box_enabled_ = true;
			//		}
			//	}
			//}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateThresholdAD(Int32 id_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetSWGateThresholdAD(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetSWGateThresholdAD(id_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateThresholdAD() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			//finally
			//{
			//	if (result < 0)
			//	{
			//		if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
			//		{
			//			message_box_enabled_ = false;
			//			TopMostMessageBox.Show(error_msg, "UT_GetSWGateThresholdAD() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
			//			message_box_enabled_ = true;
			//		}
			//	}
			//}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetSWGateFirstLinked(Int32 id_gate, Int32 id_linked_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetSWGateFirstLinked(Int32 id_gate, bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetSWGateFirstLinked(id_gate, data ? 0 : -1, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateFirstLinked() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetSWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetSWGateFirstLinked(Int32 id_gate, out Int32 id_linked_gate, Int32 id_vch)
        */
		// -----------------------------------------------------------------------------
		public static bool GetSWGateFirstLinked(Int32 id_gate, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";
			Int32 id_linked_gate = 0;

			id_linked_gate = -1;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetSWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetSWGateFirstLinked(id_gate, out id_linked_gate, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetSWGateFirstLinked() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetSWGateFirstLinked() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return id_linked_gate >= 0;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SWGateRangeListDistanceAdd(float start, float end, float startTrg, float endTrg, float startAux, float endAux, Int32 id_gate, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";
            
            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SWGateRangeListDistanceAdd() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SWGateRangeListDistanceAdd(start, end, startTrg, endTrg, startAux, endAux, id_gate, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SWGateRangeListDistanceAdd() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SWGateRangeListDistanceAdd() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SWGateRangeListClear(Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SWGateRangeListClear(Int32 id_gate, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SWGateRangeListClear() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SWGateRangeListClear(id_gate, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SWGateRangeListClear() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SWGateRangeListClear() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SWGateCreateRangeImage(Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SWGateCreateRangeImage(Int32 id_gate, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SWGateCreateRangeImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SWGateCreateRangeImage(id_gate, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SWGateCreateRangeImage() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SWGateCreateRangeImage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetSWGateRangeListEnabled(Int32 data, Int32 id_gate, Int32 id_vch);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetSWGateRangeListEnabled(bool data, Int32 id_gate, Int32 id_vch = -1)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetSWGateRangeListEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetSWGateRangeListEnabled(data ? 1 : 0, id_gate, id_vch);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetSWGateRangeListEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetSWGateRangeListEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }

        #endregion Software Gates Functions

        #region Encoder Functions

        // _____________________________________________________________________________
        // ------ Encoder Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_RDEncoderValue(ref Int32 data, Int32 id_encoder);
        */
        // -----------------------------------------------------------------------------
        public static Int32 RDEncoderValue(ref Int32 data, Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RDEncoderValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RDEncoderValue(ref data, id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RDEncoderValue() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_RDEncoderValue() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RDEncoderIndex(ref UInt32 data, Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 RDEncoderIndex(ref UInt32 data, Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RDEncoderIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RDEncoderIndex(ref data, id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RDEncoderIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_RDEncoderIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderZero(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderZero(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderZero() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderZero(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderZero() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderZero() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAllEncoderZero();
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAllEncoderZero()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAllEncoderZero() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAllEncoderZero();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAllEncoderZero() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAllEncoderZero() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderSign(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderSign(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderSign() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderSign(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderSign() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderSign() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderSign(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderSign(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderSign() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderSign(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderSign() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (result < -1)
				{
					if (message_box_enabled_ && GetError(result, ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderSign() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderTrigger(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderTrigger(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderTrigger(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderTrigger();
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderTrigger()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderTrigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderValueAuxiliar(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderValueAuxiliar(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderValueAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderValueAuxiliar(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderValueAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderValueAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderValueAuxiliar();
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderValueAuxiliar()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderValueAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderValueAuxiliar();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderValueAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderValueAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderIndexAuxiliar(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderIndexAuxiliar(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderIndexAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderIndexAuxiliar(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderIndexAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderIndexAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderIndexAuxiliar();
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderIndexAuxiliar()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderIndexAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderIndexAuxiliar();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderIndexAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderIndexAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderAuxiliarType();
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderAuxiliarType()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderAuxiliarType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderAuxiliarType();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderAuxiliarType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderAuxiliarType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetAuxiliarEncoderEnabled(Int32 data);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetAuxiliarEncoderEnabled(bool data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAuxiliarEncoderEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetAuxiliarEncoderEnabled(data ? 1: 0);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAuxiliarEncoderEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetAuxiliarEncoderEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAuxiliarEncoderEnabled(void);
        */
		// -----------------------------------------------------------------------------
		public static bool GetAuxiliarEncoderEnabled()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAuxiliarEncoderEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetAuxiliarEncoderEnabled();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAuxiliarEncoderEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAuxiliarEncoderEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetAuxiliarAxisEnabled(Int32 data);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetAuxiliarAxisEnabled(bool data)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetAuxiliarAxisEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetAuxiliarAxisEnabled(data ? 1 : 0);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetAuxiliarAxisEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetAuxiliarAxisEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetAuxiliarAxisEnabled(void);
        */
        // -----------------------------------------------------------------------------
        public static bool GetAuxiliarAxisEnabled()
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAuxiliarAxisEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
                result = APIUT.UT_GetAuxiliarAxisEnabled();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAuxiliarAxisEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetAuxiliarAxisEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result == 1;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetEncoderCalibration(Int32 data, Int32 id_encoder);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetEncoderCalibration(Int32 data, Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderCalibration() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderCalibration(data, id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderCalibration() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderCalibration() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderCalibration(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderCalibration(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderCalibration() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderCalibration(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderCalibration() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderCalibration() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderScanResolution(float data, Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderScanResolution(float data, Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderScanResolution() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderScanResolution(data, id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderScanResolution() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderScanResolution() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetEncoderScanResolution(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static float GetEncoderScanResolution(Int32 id_encoder)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderScanResolution() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderScanResolution(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderScanResolution() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderScanResolution() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetEncoderScanResolutionSteps(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetEncoderScanResolutionSteps(Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderScanResolutionSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderScanResolutionSteps(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderScanResolutionSteps() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderScanResolutionSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetEncoderScanLength(float data, Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetEncoderScanLength(float data, Int32 id_encoder)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderScanLength() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetEncoderScanLength(data, id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderScanLength() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetEncoderScanLength() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetEncoderScanLength(Int32 id_encoder);
        */
		// -----------------------------------------------------------------------------
		public static float GetEncoderScanLength(Int32 id_encoder)
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderScanLength() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetEncoderScanLength(id_encoder);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderScanLength() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetEncoderScanLength() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetLastEncoderSteps(Int32 id_encoder, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetLastEncoderSteps(Int32 id_encoder, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetLastEncoderSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetLastEncoderSteps(id_encoder, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetLastEncoderSteps() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetLastEncoderIndex(Int32 id_encoder, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetLastEncoderIndex(Int32 id_encoder, Int32 id_vch = -1)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetLastEncoderIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetLastEncoderIndex(id_encoder, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetLastEncoderIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetLastEncoderPosition(Int32 id_encoder, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetLastEncoderPosition(Int32 id_encoder, Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetLastEncoderPosition() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetLastEncoderPosition(id_encoder, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetLastEncoderPosition() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetBufferScanEncoder(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetBufferScanEncoder(Int32 id_encoder, Int32 index_trg, Int32 index_aux)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferScanEncoder() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferScanEncoder(id_encoder, (UInt32)index_trg, (UInt32)index_aux);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferScanEncoder() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetBufferScanEncoderDistance(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);
        */
		// -----------------------------------------------------------------------------
		public static float GetBufferScanEncoderDistance(Int32 id_encoder, Int32 index_trg, Int32 index_aux)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferScanEncoderDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferScanEncoderDistance(id_encoder, (UInt32)index_trg, (UInt32)index_aux);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferScanEncoderDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_GetBufferScanEncoderDistance(Int32 id_encoder, UInt32 index_trg, UInt32 index_aux);
        */
		// -----------------------------------------------------------------------------
		public static UInt32 GetBufferScanEncoderIndex(Int32 id_encoder, Int32 index_trg, Int32 index_aux)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetBufferScanEncoderIndex() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetBufferScanEncoderIndex(id_encoder, (UInt32)index_trg, (UInt32)index_aux);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetBufferScanEncoderIndex() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetEncoderStepTableEnabled(UInt16 index_sel, v encoder_sel, Int32 index_offset, Int32 index_start, Int32 index_end, UInt32 index_interval, UInt16 reset_encoder_enabled, UInt32 filter_encoder_value, UInt16 log_enabled);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetEncoderStepTableEnabled(UInt16 index_sel, UInt16 encoder_sel, Int32 index_offset, Int32 index_start, Int32 index_end, UInt32 index_interval, UInt16 reset_encoder_enabled, UInt32 filter_encoder_value, UInt16 log_enabled)
        {
            Int32 result = 0;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderStepTableEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetEncoderStepTableEnabled(index_sel, encoder_sel, index_offset, index_start, index_end, index_interval, reset_encoder_enabled, filter_encoder_value, log_enabled);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderStepTableEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetEncoderStepTableEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetEncoderStepTableDisabled();
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetEncoderStepTableDisabled()
        {
            Int32 result = 0;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderStepTableDisabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetEncoderStepTableDisabled();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderStepTableDisabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetEncoderStepTableDisabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetEncoderStepTable(short[] table_encoder_steps, short[] table_start_lines, UInt16 n_data);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetEncoderStepTable(short[] tableEncoderSteps, short[] tableStartLines)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetEncoderStepTable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
				if (tableStartLines != null || tableStartLines.Length > 0)
					result = APIUT.UT_SetEncoderStepTable(tableEncoderSteps, null, (UInt16)tableEncoderSteps.Length);
				else if (tableStartLines.Length != tableEncoderSteps.Length)
				{
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(@"Error, size encoder value ({tableStartLines.Length}) and start lines ({tableStartLines.Length}) is different", "UT_SetEncoderStepTable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
					return result;
                }
				else
					result = APIUT.UT_SetEncoderStepTable(tableEncoderSteps, tableStartLines, (UInt16)tableEncoderSteps.Length);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetEncoderStepTable() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetEncoderStepTable() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetEncoderStepTableConfig(ref UInt16 index_sel, ref UInt16 encoder_sel, ref Int32 index_offset, ref Int32 index_start, ref Int32 index_end, ref UInt32 index_interval, ref UInt16 reset_encoder_enabled, ref UInt32 filter_encoder_value, ref UInt16 log_enabled);
        */
        // -----------------------------------------------------------------------------
        public static bool GetEncoderStepTableConfig(ref UInt16 index_sel, ref UInt16 encoder_sel, ref Int32 index_offset, ref Int32 index_start, ref Int32 index_end, ref UInt32 index_interval, ref UInt16 reset_encoder_enabled, ref UInt32 filter_encoder_value, ref UInt16 log_enabled)
        {
            Int32 result = 0;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetEncoderStepTableConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return false;
            }
            try
            {
				result = APIUT.UT_GetEncoderStepTableConfig(ref index_sel, ref encoder_sel, ref index_offset, ref index_start, ref index_end, ref index_interval, ref reset_encoder_enabled, ref filter_encoder_value, ref log_enabled);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetEncoderStepTableConfig() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetEncoderStepTableConfig() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result == 1;
        }

        #endregion Encoder Functions

        #region Scan Functions

        // _____________________________________________________________________________
        // ------ Scan Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetScanLinesTrigger()
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetScanLinesTrigger()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanLinesTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanLinesTrigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanLinesTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanLinesTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanLinesAuxiliar()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanLinesAuxiliar()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanLinesAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanLinesAuxiliar();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanLinesAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanLinesAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        int APIUT.UT_SetScanResolutionTrigger(float data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanResolutionTrigger(float data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanResolutionTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanResolutionTrigger(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanResolutionTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanResolutionTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetScanResolutionTrigger()
        */
		// -----------------------------------------------------------------------------
		public static float GetScanResolutionTrigger()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanResolutionTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanResolutionTrigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanResolutionTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanResolutionTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanResolutionTriggerSteps()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanResolutionTriggerSteps()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanResolutionTriggerSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanResolutionTriggerSteps();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanResolutionTriggerSteps() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanResolutionTriggerSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        int APIUT.UT_SetScanResolutionAuxiliar(float data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanResolutionAuxiliar(float data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanResolutionAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanResolutionAuxiliar(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanResolutionAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanResolutionAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetScanResolutionAuxiliar()
        */
		// -----------------------------------------------------------------------------
		public static float GetScanResolutionAuxiliar()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanResolutionAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanResolutionAuxiliar();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanResolutionAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanResolutionAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanResolutionAuxiliarSteps()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanResolutionAuxiliarSteps()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanResolutionAuxiliarSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanResolutionAuxiliarSteps();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanResolutionAuxiliarSteps() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanResolutionAuxiliarSteps() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        int APIUT.UT_SetScanLengthTrigger(float data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanLengthTrigger(float data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanLengthTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanLengthTrigger(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanLengthTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanLengthTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetScanLengthTrigger()
        */
		// -----------------------------------------------------------------------------
		public static float GetScanLengthTrigger()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanLengthTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanLengthTrigger();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanLengthTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanLengthTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        int APIUT.UT_SetScanLengthAuxiliar(float data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanLengthAuxiliar(float data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanLengthAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanLengthAuxiliar(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanLengthAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanLengthAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetScanLengthAuxiliar()
        */
		// -----------------------------------------------------------------------------
		public static float GetScanLengthAuxiliar()
		{
			float result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanLengthAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanLengthAuxiliar();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanLengthAuxiliar() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanLengthAuxiliar() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetAcquisitionsToEndLine()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetAcquisitionsToEndLine()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetAcquisitionsToEndLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetAcquisitionsToEndLine();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetAcquisitionsToEndLine() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetAcquisitionsToEndLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanAuxiliarEnabled()
        */
		// -----------------------------------------------------------------------------
		//public static bool GetScanAuxiliarEnabled()
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanAuxiliarEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return false;
		//	}
		//	try
		//	{
		//		result = APIUT.UT_GetScanAuxiliarEnabled();
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanAuxiliarEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
		//				TopMostMessageBox.Show(error_msg, "UT_GetScanAuxiliarEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result == 1;
		//}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetScanAuxiliarEnabled(Int32 data)
        */
		// -----------------------------------------------------------------------------
		//public static Int32 SetScanAuxiliarEnabled(Int32 data)
		//{
		//	Int32 result = WRAPPER_ERROR;
		//	String error_msg = "";

		//	if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanAuxiliarEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//			message_box_enabled_ = true;
		//		}
		//		return result;
		//	}
		//	try
		//	{
		//		result = APIUT.UT_SetScanAuxiliarEnabled(data);
		//	}
		//	catch (Exception excepcion)
		//	{
		//		if (message_box_enabled_)
		//		{
		//			message_box_enabled_ = false;
		//			TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanAuxiliarEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
		//				TopMostMessageBox.Show(error_msg, "UT_SetScanAuxiliarEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
		//				message_box_enabled_ = true;
		//			}
		//		}
		//	}
		//	return result;
		//}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetScanCarriageReturn(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanCarriageReturn(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanCarriageReturn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanCarriageReturn(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanCarriageReturn() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanCarriageReturn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanCarriageReturn()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanCarriageReturn()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanCarriageReturn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanCarriageReturn();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanCarriageReturn() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanCarriageReturn() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetScanStartLeft(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanStartLeft(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanStartLeft() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanStartLeft(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanStartLeft() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanStartLeft() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanStartLeft()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanStartLeft()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanStartLeft() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanStartLeft();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanStartLeft() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanStartLeft() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetScanStartUp(Int32 data)
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetScanStartUp(Int32 data)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetScanStartUp() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetScanStartUp(data);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetScanStartUp() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetScanStartUp() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetScanStartUp()
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetScanStartUp()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetScanStartUp() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetScanStartUp();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetScanStartUp() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetScanStartUp() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_SetOffsetLine(Int32 data);
        */
        // -----------------------------------------------------------------------------
        public static Int32 SetOffsetLine(Int32 data)
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetOffsetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_SetOffsetLine(data);
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_SetOffsetLine() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_SetOffsetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_GetOffsetLine();
        */
        // -----------------------------------------------------------------------------
        public static Int32 GetOffsetLine()
        {
            Int32 result = WRAPPER_ERROR;
            String error_msg = "";

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetOffsetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_GetOffsetLine();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_GetOffsetLine() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
                        TopMostMessageBox.Show(error_msg, "UT_GetOffsetLine() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                        message_box_enabled_ = true;
                    }
                }
            }
            return result;
        }

        #endregion Scan Functions

        #region Range Functions

        // _____________________________________________________________________________
        // ------ Range Functions
        // =============================================================================

        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_RangeMaxPulseAmplitude()
        */
        // -----------------------------------------------------------------------------
        public static float RangeMaxPulseAmplitude()
        {
            float result = WRAPPER_ERROR;

            if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxPulseAmplitude() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
                return result;
            }
            try
            {
                result = APIUT.UT_RangeMaxPulseAmplitude();
            }
            catch (Exception excepcion)
            {
                if (message_box_enabled_)
                {
                    message_box_enabled_ = false;
                    TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxPulseAmplitude() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    message_box_enabled_ = true;
                }
            }
            return result;
        }
        // -----------------------------------------------------------------------------
        /**
        Int32 APIUT.UT_RangeMaxAcqDistance(Int32 ch)
        */
        // -----------------------------------------------------------------------------
        public static float RangeMaxAcqDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxAcqDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxAcqDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinAcqDistance(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinAcqDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinAcqDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinAcqDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxAcqTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxAcqTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxAcqTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxAcqTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinAcqTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinAcqTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinAcqTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinAcqTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxAcqDelayDistance(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxAcqDelayDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxAcqDelayDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxAcqDelayDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxAcqDelayDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxAcqDelayTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxAcqDelayTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxAcqDelayTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxAcqDelayTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinAcqDelayDistance(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinAcqDelayDistance(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinAcqDelayDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinAcqDelayDistance(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinAcqDelayDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinAcqDelayTime(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinAcqDelayTime(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinAcqDelayTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinAcqDelayTime(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinAcqDelayTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinSignalAmplitude_AScan(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinSignalAmplitude_AScan(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinSignalAmplitude_AScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinSignalAmplitude_AScan(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinSignalAmplitude_AScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxSignalAmplitude_AScan(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxSignalAmplitude_AScan(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxSignalAmplitude_AScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxSignalAmplitude_AScan(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxSignalAmplitude_AScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinSignalAmplitude_HWGate(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinSignalAmplitude_HWGate(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinSignalAmplitude_HWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinSignalAmplitude_HWGate(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinSignalAmplitude_HWGate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxSignalAmplitude_HWGate(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxSignalAmplitude_HWGate(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxSignalAmplitude_HWGate() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxSignalAmplitude_HWGate(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxSignalAmplitude_HWGate() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMinSignalAmplitude_FSH(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinSignalAmplitude_FSH(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinSignalAmplitude_FSH() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinSignalAmplitude_FSH(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinSignalAmplitude_FSH() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMaxSignalAmplitude_FSH(Int32 ch)
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxSignalAmplitude_FSH(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxSignalAmplitude_FSH() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxSignalAmplitude_FSH(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxSignalAmplitude_FSH() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeEncodersNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeEncodersNumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeEncodersNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeEncodersNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeEncodersNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeHWGatesNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeHWGatesNumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeHWGatesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeHWGatesNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeHWGatesNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeSWGatesNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeSWGatesNumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeSWGatesNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeSWGatesNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeSWGatesNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxDecimationFactor()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxDecimationFactor()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxDecimationFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxDecimationFactor();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxDecimationFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinDecimationFactor()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinDecimationFactor()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinDecimationFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinDecimationFactor();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinDecimationFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMaxRFFilter()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxRFFilter()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxRFFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxRFFilter();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxRFFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMinRFFilter()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinRFFilter()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinRFFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinRFFilter();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinRFFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxReductionFactor()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxReductionFactor()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxReductionFactor();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxReductionFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMinPulseWidth()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinPulseWidth()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinPulseWidth();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMaxPulseWidth()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxPulseWidth()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxPulseWidth() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxPulseWidth();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxPulseWidth() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinReductionFactor()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinReductionFactor()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinReductionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinReductionFactor();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinReductionFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxAverageNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxAverageNumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxAverageNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxAverageNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxAverageNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinAverageNumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinAverageNumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinAverageNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinAverageNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinAverageNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMaxEMINumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMaxEMINumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxEMINumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxEMINumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxEMINumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_RangeMinEMINumber()
        */
		// -----------------------------------------------------------------------------
		public static Int32 RangeMinEMINumber()
		{
			Int32 result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinEMINumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinEMINumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinEMINumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMaxTransducerFrequency()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMaxTransducerFrequency()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMaxTransducerFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMaxTransducerFrequency();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMaxTransducerFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_RangeMinTransducerFrequency()
        */
		// -----------------------------------------------------------------------------
		public static float RangeMinTransducerFrequency()
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_RangeMinTransducerFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_RangeMinTransducerFrequency();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_RangeMinTransducerFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetMaxAcqTime(Int32 acq_mode, float sampling_frequency, Int32 processing_type, out Int32 code_limit)
        */
		// -----------------------------------------------------------------------------
		public static float GetMaxAcqTime(Int32 acq_mode, float sampling_frequency, Int32 processing_type, out Int32 code_limit)
		{
			float result = WRAPPER_ERROR;

			code_limit = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMaxAcqTime() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMaxAcqTime(acq_mode, sampling_frequency, processing_type, out code_limit);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMaxAcqTime() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        float APIUT.UT_GetMaxAcqDistance(Int32 id_vch, Int32 acq_mode, float sampling_frequency, Int32 processing_type)
        */
		// -----------------------------------------------------------------------------
		public static float GetMaxAcqDistance(Int32 id_vch, Int32 acq_mode, float sampling_frequency, Int32 processing_type)
		{
			float result = WRAPPER_ERROR;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetMaxAcqDistance() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetMaxAcqDistance(id_vch, acq_mode, sampling_frequency, processing_type);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetMaxAcqDistance() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckAcqTime_Video(Int32 id_vch, out Int32 code_limit, out float max_acq_time);
        */
		// -----------------------------------------------------------------------------
		public static bool CheckAcqTime_Video(out Int32 code_limit, out float max_acq_time, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			max_acq_time = 0;
			code_limit = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckAcqTime_Video() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckAcqTime_Video(id_vch, out code_limit, out max_acq_time);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckAcqTime_Video() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckAcqDistance_Video(Int32 id_vch, out Int32 code_limit, out float max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		public static bool CheckAcqDistance_Video(out Int32 code_limit, out float max_acq_distance, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			max_acq_distance = 0;
			code_limit = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckAcqDistance_Video() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckAcqDistance_Video(id_vch, out code_limit, out max_acq_distance);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckAcqDistance_Video() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckTransducerFrequency(Int32 id_vch, float transducer_frequency, out float auto_sampling_frequency);
        */
		// -----------------------------------------------------------------------------
		public static bool CheckTransducerFrequency(float transducer_frequency, out float auto_sampling_frequency, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			auto_sampling_frequency = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckTransducerFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckTransducerFrequency(id_vch, transducer_frequency, out auto_sampling_frequency);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckTransducerFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckSamplingFrequency(Int32 id_vch, float sampling_frequency, out float max_acq_time, out float max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		public static bool CheckSamplingFrequency(float sampling_frequency, out float max_acq_time, out float max_acq_distance, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			max_acq_time = 0;
			max_acq_distance = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckSamplingFrequency(id_vch, sampling_frequency, out max_acq_time, out max_acq_distance);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckDownSamplingFactor(Int32 id_vch, Int32 down_sampling_factor, out float max_acq_time, out float max_acq_distance);
        */
		// -----------------------------------------------------------------------------
		public static bool CheckDownSamplingFactor(Int32 down_sampling_factor, out float max_acq_time, out float max_acq_distance, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			max_acq_time = 0;
			max_acq_distance = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckDownSamplingFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckDownSamplingFactor(id_vch, down_sampling_factor, out max_acq_time, out max_acq_distance);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckDownSamplingFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CheckAcqModeVIDEO(Int32 id_vch, out float max_acq_time, out float max_acq_distance);;
        */
		// -----------------------------------------------------------------------------
		public static bool CheckAcqModeVIDEO(out float max_acq_time, out float max_acq_distance, Int32 id_vch = -1)
		{
			int result = WRAPPER_ERROR;

			max_acq_time = 0;
			max_acq_distance = 0;
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CheckAcqModeVIDEO() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_CheckAcqModeVIDEO(id_vch, out max_acq_time, out max_acq_distance);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CheckAcqModeVIDEO() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result == 1;
		}
		
		#endregion Range Functions

		#region System Configuration

		// _____________________________________________________________________________
		// ------ System Configuration
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgExternalTrigger()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgExternalTrigger()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgExternalTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgExternalTrigger() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgExternalTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgEncoderTrigger()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgEncoderTrigger()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgEncoderTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgEncoderTrigger() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgEncoderTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgPRFTrigger()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgPRFTrigger()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgPRFTrigger() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgPRFTrigger() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgPRFTrigger() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgTOFDSoftware()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgTOFDSoftware()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgTOFDSoftware() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgTOFDSoftware() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgTOFDSoftware() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgTGCCurve()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgTGCCurve()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgTGCCurve() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgTGCCurve() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgTGCCurve() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgBScan()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgBScan()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgBScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgBScan() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgBScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgCScan()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgCScan()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgCScan() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgCScan() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgCScan() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgReport()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgReport()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgReport() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgReport() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgReport() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgEncoder(Int32 id_encoder)
        */
		// -----------------------------------------------------------------------------
		public static bool CfgEncoder(Int32 id_encoder)
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgEncoder() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgEncoder(id_encoder) == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgEncoder() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgPulseBurst()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgPulseBurst()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgPulseBurst() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgPulseBurst() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgPulseBurst() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgEMIFilter()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgEMIFilter()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgEMIFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgEMIFilter() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgEMIFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgFIRFilter()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgFIRFilter()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgFIRFilter() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgFIRFilter() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgFIRFilter() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgAverage()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgAverage()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgAverage() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgAverage() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgAverage() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgCompressionFactor()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgCompressionFactor()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgCompressionFactor() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgCompressionFactor() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgCompressionFactor() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgTriggerLevel()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgTriggerLevel()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgTriggerLevel() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgTriggerLevel() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgTriggerLevel() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_CfgSamplingFrequency()
        */
		// -----------------------------------------------------------------------------
		public static bool CfgSamplingFrequency()
		{
			bool result = false;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_CfgSamplingFrequency() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_CfgSamplingFrequency() == 1;
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_CfgSamplingFrequency() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}

		#endregion System Configuration

		#region Logarithmic Functions

		// _____________________________________________________________________________
		// ------ Logarithmic Dynamic Range Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_SetAllChannelsEnabled()
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_SetAllChannelsEnabled()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_SetAllChannelsEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_SetAllChannelsEnabled();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_SetAllChannelsEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_SetAllChannelsEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_SetEnabled(Int32 data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_SetEnabled(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_SetEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_SetEnabled(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_SetEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_SetEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetEnabled(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool ALOG_GetEnabled(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_ALOG_GetEnabled(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetEnabled() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetEnabled() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetAmplifierType(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_GetAmplifierType(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetAmplifierType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_GetAmplifierType(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetAmplifierType() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetAmplifierType() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_SetSmoothing(Int32 data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_SetSmoothing(Int32 data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_SetSmoothing() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_SetSmoothing(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_SetSmoothing() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_SetSmoothing() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetSmoothingNumber(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_GetSmoothingNumber(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetSmoothingNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_GetSmoothingNumber(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetSmoothingNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetSmoothingNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetSmoothingName(StringBuilder data, Int32 size_mem, Int32 id_alog, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static String ALOG_GetSmoothingName(Int32 id_alog, Int32 id_vch = -1)
		{
			StringBuilder str = new StringBuilder(255);
			Int32 result = WRAPPER_ERROR;
			String result_str = "", error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetSmoothingName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result_str;
			}
			try
			{
				result = APIUT.UT_ALOG_GetSmoothingName(str, str.Capacity, id_alog, id_vch);
				result_str = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetSmoothingName() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetSmoothingName() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result_str;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetSmoothing(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_GetSmoothing(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetSmoothing() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_GetSmoothing(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetSmoothing() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetSmoothing() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_SetDynamicRange(float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_SetDynamicRange(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_SetDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_SetDynamicRange(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_SetDynamicRange() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_SetDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ALOG_GetDynamicRange(ref float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ALOG_GetDynamicRange(ref float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ALOG_GetDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ALOG_GetDynamicRange(ref data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_ALOG_GetDynamicRange() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_ALOG_GetDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetLogarithmicRepresentation(Int32 data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetLogarithmicRepresentation(bool data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetLogarithmicRepresentation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetLogarithmicRepresentation(data ? 1 : 0, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetLogarithmicRepresentation() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetLogarithmicRepresentation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetLogarithmicRepresentation(Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static bool GetLogarithmicRepresentation(Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetLogarithmicRepresentation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return false;
			}
			try
			{
				result = APIUT.UT_GetLogarithmicRepresentation(id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetLogarithmicRepresentation() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_GetLogarithmicRepresentation() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result == 1;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_SetLogDynamicRange(float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static Int32 SetLogarithmicDynamicRange(float data, Int32 id_vch = -1)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_SetLogDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_SetLogDynamicRange(data, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_SetLogDynamicRange() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_SetLogDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetLogDynamicRange(ref float data, Int32 id_vch);
        */
		// -----------------------------------------------------------------------------
		public static float GetLogarithmicDynamicRange(Int32 id_vch = -1)
		{
			float result = WRAPPER_ERROR;
			Int32 data_int = 0;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetLogDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				data_int = APIUT.UT_GetLogDynamicRange(ref result, id_vch);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_GetLogDynamicRange() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			finally
			{
				if (data_int < 0)
				{
					if (message_box_enabled_ && GetError(Convert.ToInt32(result), ref error_msg) == 1)
					{
						message_box_enabled_ = false;
						TopMostMessageBox.Show(error_msg, "UT_GetLogDynamicRange() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion Logarithmic Functions

		#region NDT Kit Functions

		// _____________________________________________________________________________
		// ------ NDT Kit Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_NDTKit_Save(String file, Int32 id_vch, Int32 id_gate)
        */
		// -----------------------------------------------------------------------------
		public static Int32 NDTKit_Save(String file, Int32 id_vch, Int32 id_gate)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_NDTKit_Save() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_NDTKit_Save(file, id_vch, id_gate);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					TopMostMessageBox.Show(excepcion.ToString(), "UT_NDTKit_Save() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						TopMostMessageBox.Show(error_msg, "UT_NDTKit_Save() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}

		#endregion NDT Kit Functions

		#region UTSCOPE Statistics Functions

		// _____________________________________________________________________________
		// ------ UTSCOPE Statistics Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ServerSendData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ServerSendData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ServerSendData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ServerSendData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ServerSendData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ServerReceiveData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ServerReceiveData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ServerReceiveData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ServerReceiveData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ServerReceiveData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ClientSendData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ClientSendData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ClientSendData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ClientSendData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ClientSendData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ClientReceiveData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ClientReceiveData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ClientReceiveData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ClientReceiveData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ClientReceiveData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_EthernetData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_EthernetData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_EthernetData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_EthernetData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_EthernetData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_TimesRate_EthernetData(StringBuilder data);
        */
		// -----------------------------------------------------------------------------
		public static String TimesRate_EthernetData()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_TimesRate_EthernetData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_TimesRate_EthernetData(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_TimesRate_EthernetData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ImageAcq(Int32 port);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ImageAcq()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ImageAcq() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ImageAcq(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ImageAcq() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_TimeOn_ImageAcq(Int32 port);
        */
		// -----------------------------------------------------------------------------
		public static String TimeOn_ImageAcq()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_TimeOn_ImageAcq() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_TimeOn_ImageAcq(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_TimeOn_ImageAcq() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_DataRate_ImageRead(Int32 port);
        */
		// -----------------------------------------------------------------------------
		public static String DataRate_ImageRead()
		{
			StringBuilder str = new StringBuilder(255);
			String result = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_DataRate_ImageRead() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				APIUT.UT_DataRate_ImageRead(str);
				result = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_DataRate_ImageRead() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        void APIUT.UT_StatisticsReset();
        */
		// -----------------------------------------------------------------------------
		public static void StatisticsReset()
		{
			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_StatisticsReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			try
			{
				APIUT.UT_StatisticsReset();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_StatisticsReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
		}

		#endregion UTSCOPE Statistics Functions

		#region UTSCOPE Server Functions

		// _____________________________________________________________________________
		// ------ UTSCOPE Server Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ServerOpen(Int32 port, String external_app);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ServerOpen(Int32 port, String external_app = "")
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerOpen(port, external_app);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerOpen() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ServerOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ServerClose();
        */
		// -----------------------------------------------------------------------------
		public static Int32 ServerClose()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerClose() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerClose();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerClose() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ServerOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ServerReset();
        */
		// -----------------------------------------------------------------------------
		public static Int32 ServerReset()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerReset();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ServerOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ServerSendLog(StringBuilder message, ref Int32 type);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ServerSendLog(ref string message, ref Int32 type)
		{
			Int32 result = 0;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerSendLog() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_ServerSendLog(str, ref type)) > 0)
					message = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerSendLog() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ServerReceiveLog(StringBuilder message, ref Int32 type);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ServerReceiveLog(ref string message, ref Int32 type)
		{
			Int32 result = 0;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReceiveLog() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_ServerReceiveLog(str, ref type)) > 0)
					message = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReceiveLog() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetServerPort();
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetServerPort()
		{
			Int32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetServerPort() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetServerPort();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_GetServerPort() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerSendBufferDataNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerSendBufferDataNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerSendBufferDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerSendBufferDataNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerSendBufferDataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerReceiveBufferDataNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerReceiveBufferDataNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReceiveBufferDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerReceiveBufferDataNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReceiveBufferDataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerSentDataSize();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerSentDataSize()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerSentDataSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerSentDataSize();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerSentDataSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerSentData();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerSentData(ref UInt32 n_data_frames, ref UInt32 n_data_struct, ref UInt32 n_data_files)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerSentData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerSentData(ref n_data_frames, ref n_data_struct, ref n_data_files);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerSentData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerReceivedDataSize();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerReceivedDataSize()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReceivedDataSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerReceivedDataSize();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReceivedDataSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerReceivedData();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerReceivedData()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReceivedData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerReceivedData();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReceivedData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerSendBufferLogNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerSendBufferLogNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerSendBufferLogNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerSendBufferLogNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerSendBufferLogNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ServerReceiveBufferLogNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ServerReceiveBufferLogNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ServerReceiveBufferLogNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ServerReceiveBufferLogNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ServerReceiveBufferLogNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}

		#endregion UTSCOPE Server Functions

		#region UTSCOPE Client Functions

		// _____________________________________________________________________________
		// ------ UTSCOPE Client Functions
		// =============================================================================

		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ClientOpen(String ip_address, Int32 port);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ClientOpen(String ip_address, Int32 port)
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientOpen(ip_address, port);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientOpen() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ClientOpen() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ClientClose();
        */
		// -----------------------------------------------------------------------------
		public static Int32 ClientClose()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientClose() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientClose();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientClose() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ClientClose() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ClientReset();
        */
		// -----------------------------------------------------------------------------
		public static Int32 ClientReset()
		{
			Int32 result = WRAPPER_ERROR;
			String error_msg = "";

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientReset();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReset() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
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
						MessageBox.Show(error_msg, "UT_ClientReset() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
						message_box_enabled_ = true;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ClientSendLog(StringBuilder message, ref Int32 type);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ClientSendLog(ref string message, ref Int32 type)
		{
			Int32 result = 0;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientSendLog() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_ClientSendLog(str, ref type)) > 0)
					message = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientSendLog() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_ClientReceiveLog(StringBuilder message, ref Int32 type);
        */
		// -----------------------------------------------------------------------------
		public static Int32 ClientReceiveLog(ref string message, ref Int32 type)
		{
			Int32 result = 0;
			StringBuilder str = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReceiveLog() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				if ((result = APIUT.UT_ClientReceiveLog(str, ref type)) > 0)
					message = str.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReceiveLog() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        Int32 APIUT.UT_GetClientInfo(StringBuilder ip_address, ref Int32 tcp_port);
        */
		// -----------------------------------------------------------------------------
		public static Int32 GetClientInfo(ref string ip_address, ref Int32 tcp_port)
		{
			Int32 result = 0;
			StringBuilder ptr_src = new StringBuilder(255);

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_GetClientInfo() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_GetClientInfo(ptr_src, ref tcp_port);
				ip_address = ptr_src.ToString();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_GetClientInfo() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientSendBufferDataNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientSendBufferDataNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientSendBufferDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientSendBufferDataNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientSendBufferDataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientReceiveBufferDataNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientReceiveBufferDataNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReceiveBufferDataNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientReceiveBufferDataNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReceiveBufferDataNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientSentDataSize();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientSentDataSize()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientSentDataSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientSentDataSize();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientSentDataSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientSentData();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientSentData(ref UInt32 n_data_frames, ref UInt32 n_data_struct, ref UInt32 n_data_files)
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientSentData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientSentData(ref n_data_frames, ref n_data_struct, ref n_data_files);
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientSentData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientReceivedDataSize();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientReceivedDataSize()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReceivedDataSize() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientReceivedDataSize();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReceivedDataSize() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientReceivedData();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientReceivedData()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReceivedData() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientReceivedData();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReceivedData() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientSendBufferLogNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientSendBufferLogNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientSendBufferLogNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientSendBufferLogNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientSendBufferLogNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
        UInt32 APIUT.UT_ClientReceiveBufferLogNumber();
        */
		// -----------------------------------------------------------------------------
		public static UInt32 ClientReceiveBufferLogNumber()
		{
			UInt32 result = 0;

			if (!dll_file_exists_ && !(dll_file_exists_ = File.Exists(APIUT.dll_path_)))
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show("DLL File not found: " + APIUT.dll_path_, "UT_ClientReceiveBufferLogNumber() Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
				return result;
			}
			try
			{
				result = APIUT.UT_ClientReceiveBufferLogNumber();
			}
			catch (Exception excepcion)
			{
				if (message_box_enabled_)
				{
					message_box_enabled_ = false;
					MessageBox.Show(excepcion.ToString(), "UT_ClientReceiveBufferLogNumber() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
					message_box_enabled_ = true;
				}
			}
			return result;
		}

		#endregion UTSCOPE Client Functions

		#endregion Members (UTSCOPE Wrapper Functions)
	}
}
