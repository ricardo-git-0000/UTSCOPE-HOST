using IPAddressControlLib;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Imaging;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTSCOPE_Wrapper;
using UTView.GUI;
using UTViewConnect;
using static UTView.UTViewServer;
using static UTViewConnect.Form_UTViewClient;

namespace UTView
{
	public partial class Form_UTViewServer : Form
	{
        #region Constants

        public const Int32 IMG_FRAME_TYPE = 4;

        #endregion Constants

        #region Data Types

        #endregion Data Types

        #region Callbacks

        private static Func<bool, Int32> Callback_Play = null;

        #endregion Callbacks

        #region Fields

        private static FormMain form_main_ = null;
        private String last_send_log_message_ = "";
		private Int32 count_same_send_message_ = 0;
		private String last_receive_log_message_ = "";
		private Int32 count_same_receive_message_ = 0;
		private static UTViewServer server_ = null;
        UInt16 frame_counter_ = 0;
        private static Task task_receive_;
        private static CancellationTokenSource token_src_;

        public static Func<int> EndServerSavingFileAcquisition { get; private set; }

        #endregion Fields

        #region Properties

        #endregion Properties

        public Form_UTViewServer(FormMain form_main)
		{
			form_main_ = form_main;
            InitializeComponent();
            EndServerSavingFileAcquisition = EndServerSavingFileAcquisitionFunction;

            textBox_ServerPort.Text = UTViewServer.PORT_DEFAULT.ToString();
        }

		public void button_Connect_Click(object sender=null, EventArgs e = null)
		{
            Int32 port;
            String app_name = "";

            if (server_ != null && server_.Running)
            {
                server_.Close();
                button_Connect.Text = "Connect";
                //if (form_main_ != null) form_main_.RenderFunction(null);
            }
            else if (Int32.TryParse(textBox_ServerPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out port))
			{
                //if (form_main_ != null) form_main_.XMLAPP.GetControl_APPConfig(Constants.app_APP_SERVER_EXTERNAL_APP, out app_name);
                Connect(port, app_name);
                //token_src_ = new CancellationTokenSource();
                //task_receive_ = Task.Run(() => Receive(token_src_.Token), token_src_.Token);
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Connect(Int32 port=-1, String external_app="")
        {
            if (port < 0) port = UTViewServer.PORT_DEFAULT;
            if (server_ != null) server_.Connect(port, external_app);
            else
            {
                server_ = new UTViewServer(port, external_app);
                //if (form_main_ != null) server_.SetCallback_Play(form_main_.Start);
            }
            button_Connect.Text = "Disconnect";
            //if (form_main_ != null) form_main_.RenderFunction(SendImage);
            frame_counter_ = 0;
            timer.Enabled = true;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        //    public Int32 SendImage(Byte[] data, Int32 n_pixels_x, Int32 n_pixels_y)
        //    {
        //        byte[] bytes, buffer;

        //        if (server_ != null && server_.Connected && data.Length > 0)
        //        {
        //if (n_pixels_x * n_pixels_y != data.Length)
        //                Log(richTextBox_Log, $"\rError Image Size ({data.Length}) different from ({n_pixels_x} x {n_pixels_y})", UTViewServer.LOG_ERROR);
        //else
        //{
        //                buffer = BitConverter.GetBytes((Int16)0x1234);
        //                bytes = BitConverter.GetBytes((Int32)data.Length + 8 + 4);
        //                buffer = buffer.Concat(bytes).ToArray();
        //                bytes = BitConverter.GetBytes((Int16)n_pixels_x);
        //                buffer = buffer.Concat(bytes).ToArray();
        //                bytes = BitConverter.GetBytes((Int16)n_pixels_y);
        //                buffer = buffer.Concat(bytes).ToArray();
        //                buffer = buffer.Concat(data).ToArray();
        //                bytes = BitConverter.GetBytes((Int16)0x4321);
        //                buffer = buffer.Concat(bytes).ToArray();
        //                server_.Send(buffer);
        //            }
        //        }
        //        return 0;
        //    }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        //public Int32 SendImage(Byte[] data, Int32 n_pixels_x, Int32 n_pixels_y, Byte[] palette)
        //{
        //    byte[] bytes, buffer;

        //    if (server_ != null && server_.Connected && data.Length > 0)
        //    {
        //        if (n_pixels_x * n_pixels_y != data.Length)
        //            Log(richTextBox_Log, $"\rError Image Size ({data.Length}) different from ({n_pixels_x} x {n_pixels_y})", UTViewServer.LOG_ERROR);
        //        else
        //        {
        //            buffer = BitConverter.GetBytes((Int16)0x1234);

        //            bytes = BitConverter.GetBytes((Int32)data.Length + palette.Length + 2 * 6 + 4 * 2);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            bytes = BitConverter.GetBytes((UInt16)frame_counter_);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            bytes = BitConverter.GetBytes((Int16)IMG_FRAME_TYPE);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            bytes = BitConverter.GetBytes((Int16)n_pixels_x);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            bytes = BitConverter.GetBytes((Int16)n_pixels_y);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            bytes = BitConverter.GetBytes((Int32)data.Length);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            buffer = buffer.Concat(data).ToArray();

        //            bytes = BitConverter.GetBytes((Int16)palette.Length);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            buffer = buffer.Concat(palette).ToArray();

        //            bytes = BitConverter.GetBytes((Int16)0x4321);
        //            buffer = buffer.Concat(bytes).ToArray();

        //            server_.Send(buffer);
        //            frame_counter_++;
        //        }
        //    }
        //    return 0;
        //}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        //public Int32 SendImage(Bitmap bitmap)
        //{
        //    byte[] bytes, buffer;
        //    Int32 size = bitmap.Width * bitmap.Height;
        //    BitmapData bmpdata = null;

        //    if (server_ != null && server_.Connected && size > 0)
        //    {

        //        try
        //        {
        //            bmpdata = bitmap.LockBits(new Rectangle(0, 0, bitmap.Width, bitmap.Height), ImageLockMode.ReadOnly, bitmap.PixelFormat);
        //            int numbytes = bitmap.Width * bitmap.Height;
        //            byte[] bytedata = new byte[numbytes];
        //            Marshal.Copy(bmpdata.Scan0, bytedata, 0, numbytes);

        //            buffer = BitConverter.GetBytes((Int16)0x1234);
        //            bytes = BitConverter.GetBytes((Int32)size + 8 + 4);
        //            buffer = buffer.Concat(bytes).ToArray();
        //            bytes = BitConverter.GetBytes((Int16)bitmap.Width);
        //            buffer = buffer.Concat(bytes).ToArray();
        //            bytes = BitConverter.GetBytes((Int16)bitmap.Height);
        //            buffer = buffer.Concat(bytes).ToArray();
        //            buffer = buffer.Concat(bytedata).ToArray();
        //            bytes = BitConverter.GetBytes((Int16)0x4321);
        //            buffer = buffer.Concat(bytes).ToArray();
        //            server_.Send(buffer);
        //        }
        //        finally
        //        {
        //            if (bmpdata != null)
        //                bitmap.UnlockBits(bmpdata);
        //        }
        //    }
        //    return 0;
        //}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public bool SendCommand(String command, String parameter = null)
        {
            if (server_ != null && server_.Connected)
            {
                return server_.Send(command, parameter) >= 0;
            }
            return false;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public bool SendCommand(string[] cmd, string[] arg)
        {
            if (server_ != null && server_.Connected)
            {
                return server_.Send(cmd, arg) >= 0;
            }
            return false;
        }
        private void timer_Tick(object sender, EventArgs e)
		{
            String unit = "", format = "";
			String str_date = DateTime.Now.ToString();
			DateTime date_value = (Convert.ToDateTime(str_date.ToString()));
			ulong data_uint = 0;
			float data_float;
			UTViewServer.T_Log log;
            Types.T_RxCommand command;// = new Types.T_RxCommand { code = Types.CMD_NONE };

            if (server_ == null)
            {
                button_Connect.Text = "Connect";
				//if (form_main_ != null) form_main_.RenderFunction(null);
                timer.Enabled = false;
            }
            else
            {
                if (!server_.Running)
                {
                    button_Connect.Text = "Connect";
                    while (server_.RDLog(out log)) Log(richTextBox_Log, log.message, log.type, log.time_stamp);
                    //if (form_main_ != null) form_main_.RenderFunction(null);
					timer.Enabled = false;
                    //Thread.Sleep(500);
                }
                else
                {
                    if (server_.Receive(out command))
                    {
                        timer.Enabled = false;
                        Command(command);
                        timer.Enabled = true;
                    }
                }
                if (server_.RDLog(out log)) Log(richTextBox_Log, log.message, log.type, log.time_stamp);
                data_uint = server_.SentData;
                if (data_uint < 1024)
                {
                    data_float = (float)data_uint;
                    unit = " B";
                    format = "N0";
                }
                else if (data_uint < 1048576)
                {
                    data_float = (float)data_uint / 1024;
                    unit = " KB";
                    format = "N2";
                }
                else
                {
                    data_float = (float)data_uint / 1048576;
                    unit = " MB";
                    format = "N2";
                }
                toolStripStatusLabel_SentData.Text = data_float.ToString(format) + unit;
                toolStripStatusLabel_SentFrames.Text = server_ == null ? "0 Frames" : server_.SentFrames.ToString("N0") + " Frames";
                toolStripStatusLabel_RateFrame.Text = server_ == null ? "0 Frames/s" : server_.RateFrame.ToString(format) + " Frames/s";

                data_float = server_ == null ? 0 : server_.RateData;
                if (data_float < 1024)
                {
                    unit = " B/s";
                    format = "N0";
                }
                else if (data_float < 1048576)
                {
                    data_float /= 1024;
                    unit = " KB/s";
                    format = "N2";
                }
                else
                {
                    data_float /= 1048576;
                    unit = " MB/s";
                    format = "N2";
                }
                toolStripStatusLabel_RateData.Text = server_ == null ? "0 B/s" : data_float.ToString(format) + unit;
            }
        }
        // -----------------------------------------------------------------------------
        /**
		 
		*/
        // -----------------------------------------------------------------------------
        private Int32 EndServerSavingFileAcquisitionFunction()
        {
            SendCommand(Types.CMD_END_SAVE_ACQUISITION);
            return 0;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public static void Command(Types.T_RxCommand command)
        {
            string strArg, acqFile = "";
            bool stop = false;
            int data_int, auxiliary_start_index = 0;
            short[] encoderStepTableStartLines = null, encoderStepTable = null;
            bool encoderStepTableEnabled = false;
            bool encoderStepTableSend = false;
            UInt16 encoderStepTableIndexSelected = 0;
            UInt16 encoderStepTableEncoderSelected = 0;
            Int32 encoderStepTableIndexOffset = 0;
            Int32 encoderStepTableIndexStart = 0;
            Int32 encoderStepTableIndexEnd = 0;
            UInt32 encoderStepTableIndexInterval = 1;
            UInt16 encoderStepTableResetEncoderEnabled = 0;
            UInt32 filterEncoderValue = 0;
            UInt16 logEnabled = 0;

            if (form_main_ == null) return;
            foreach (String cmd in command.cmd)
            {
                switch (cmd)
                {
                    case Types.CMD_WR_PLAY:
                        if (command.argsNamed.Count > 0)
                        {
                            foreach (var arg in command.argsNamed)
                            {
                                if (arg.Key.Contains(Types.CMD_ARG_GATE))
                                {
                                    if (arg.Key.Contains(Types.CMD_ARG_SW_GATE_RANGE_LIST_ENABLED))
                                    {
                                        // Handle the SWGateRangeListEnabled value
                                    }
                                }
                                switch (arg.Key)
                                {
                                    case Types.CMD_ARG_AUXILIARY_START_LINE:
                                        if (int.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out auxiliary_start_index))
                                        {
                                            //UTSCOPE.SetAuxiliaryStartIndex(auxiliary_start_index);
                                        }
                                        break;
                                    case Types.CMD_ARG_TRIGGER_LENGTH:
                                        if (float.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out float trigger_length))
                                        {
                                            if (UTSCOPE.GetScanLengthTrigger() != trigger_length)
                                            {
                                                UTSCOPE.SetScanLengthTrigger(Convert.ToSingle(trigger_length));
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_TRIGGER_RESOLUTION:
                                        if (float.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out float trigger_resolution))
                                        {
                                            if (UTSCOPE.GetScanResolutionTrigger() != trigger_resolution)
                                            {
                                                UTSCOPE.SetScanResolutionTrigger(Convert.ToSingle(trigger_resolution));
                                                stop = true;
                                            }
                                        }                                        
                                        break;
                                    case Types.CMD_ARG_AUXILIARY_LENGTH:
                                        if (float.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out float auxiliary_length))
                                        {
                                            if (UTSCOPE.GetScanLengthAuxiliar() != auxiliary_length)
                                            {
                                                UTSCOPE.SetScanLengthAuxiliar(Convert.ToSingle(auxiliary_length));
                                                stop = true;
                                            }
                                        }                                        
                                        break;
                                    case Types.CMD_ARG_AUXILIARY_RESOLUTION:
                                        if (float.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out float auxiliary_resolution))
                                        {
                                            if (UTSCOPE.GetScanResolutionAuxiliar() != auxiliary_resolution)
                                            {
                                                UTSCOPE.SetScanResolutionAuxiliar(Convert.ToSingle(auxiliary_resolution));
                                                stop = true;
                                            }
                                        }                                        
                                        break;
                                    case Types.CMD_ARG_TRIGGER_SOURCE:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {
                                                UTSCOPE.SetTriggerSource(data_int);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_SCAN_TRIGGER_DIRECTION:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {
                                                UTSCOPE.SetScanCarriageReturn(data_int);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_SCAN_TRIGGER_AXIS_START:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {                                              
                                                UTSCOPE.SetScanStartUp(data_int);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_SCAN_AUXILIARY_AXIS_START:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {
                                                UTSCOPE.SetScanStartLeft(data_int);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_TRIGGER_ENCODER:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {
                                                UTSCOPE.SetEncoderTrigger(data_int);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_AUXILIARY_ENABLED:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            //if ((UTSCOPE.GetScanAuxiliarEnabled() ? 1 : 0) != data_int)
                                            {
                                                UTSCOPE.SetAuxiliarEncoderEnabled(data_int == 1);
                                                stop = true;
                                            }
                                        }                                        
                                        break;
                                    case Types.CMD_ARG_AUXILIARY_ENCODER:
                                        if (int.TryParse((string)arg.Value, out data_int))
                                        {
                                            if (data_int >= 0)
                                            {
                                                if (data_int > 1) UTSCOPE.SetEncoderIndexAuxiliar(data_int - 2);
                                                else UTSCOPE.SetEncoderValueAuxiliar(data_int - 1);
                                                stop = true;
                                            }
                                        }
                                        break;
                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_ENABLED:
                                        if (Int32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
                                        {
                                            if (data_int == 0) UTSCOPE.SetEncoderStepTableDisabled();
                                        }
                                        break;
                                    case Types.CMD_ARG_FILE: acqFile = (string)arg.Value; break;
                                }

                            }
                            form_main_.form_scan_config_.UpdateValue();
                            form_main_.StartAcquisition(auxiliary_start_index, stop, true, acqFile);                            
                        }
                        else if (command.argsNamed != null && command.argsNamed.Count > 0 && command.args[0].Length > 0)
                        {
                            form_main_.StartAcquisition(0, true, true, command.args[0]);
                        }
                        break;
                    case Types.CMD_WR_STOP:
                        form_main_.StopAcquisition();
                        break;
                    case Types.CMD_WR_PAUSE:
                        form_main_.Pause();
                        break;
                    case Types.CMD_WR_CONTINUE:
                        if (command.argsNamed.Count > 0)
                        {
                            auxiliary_start_index = 0;
                            foreach (var arg in command.argsNamed)
                            {
                                switch (arg.Key)
                                {
                                    case Types.CMD_ARG_AUXILIARY_START_LINE:
                                        int.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out auxiliary_start_index);
                                        break;
                                }

                            }                            
                        }
                        form_main_.Continue(auxiliary_start_index);
                        break;
                    case Types.CMD_WR_CONFIG:
                        //File.WriteAllBytes("UTViewServer.utc", command.data);
                        form_main_.LoadFileConfig("UTViewServer.utc");
                        break;
                    case Types.CMD_WR_SCAN_CONFIG:
                        break;
                    case Types.CMD_WR_CLOSE:
                        //File.WriteAllBytes("UTViewServer.utc", command.data);
                        form_main_.Close();
                        break;
                    //case Types.CMD_WR_CONFIG:
                    //    if (form_main_ != null)
                    //    {
                    //        //last_index = Array.FindLastIndex(command.data, b => b != 0);
                    //        //form_main_.LoadFileConfig(Encoding.ASCII.GetString(command.data, 0, last_index < command.data.Length ? last_index + 1 : last_index).ToString());
                    //    }
                    //    break;
                    case Types.CMD_WR_ACQUISITION_FILE:
                        if (form_main_ != null)
                        {
                            //last_index = Array.FindLastIndex(command.data, b => b != 0);
                            //form_main_.SaveFileAcquisition(Encoding.ASCII.GetString(command.data, 0, last_index < command.data.Length ? last_index + 1 : last_index).ToString(), EndServerSavingFileAcquisition);
                        }
                        break;
                    case Types.CMD_WR_ENCODER:
                        if (command.argsNamed.Count > 0)
                        {
                            encoderStepTableEnabled = UTSCOPE.GetEncoderStepTableConfig(ref encoderStepTableIndexSelected, 
                                ref encoderStepTableEncoderSelected, ref encoderStepTableIndexOffset, ref encoderStepTableIndexStart, 
                                ref encoderStepTableIndexEnd, ref encoderStepTableIndexInterval, ref encoderStepTableResetEncoderEnabled,
                                ref filterEncoderValue, ref logEnabled);
                            foreach (var arg in command.argsNamed)
                            {
                                switch (arg.Key)
                                {
                                    case Types.CMD_ARG_ENCODER_STEP_TABLE:

                                        if (arg.Value.ToString().Contains(Types.STX_ARG_ARRAY) &&
                                            arg.Value.ToString().Contains(Types.SEP_ARG_ARRAY) &&
                                            arg.Value.ToString().Contains(Types.ETX_ARG_ARRAY))
                                        {
                                            encoderStepTable = arg.Value.ToString().Trim()
                                                .TrimStart(Types.STX_ARG_ARRAY)
                                                .TrimEnd(Types.ETX_ARG_ARRAY)
                                                .Split(new[] { Types.SEP_ARG_ARRAY }, StringSplitOptions.RemoveEmptyEntries)
                                                .Select(short.Parse)
                                                .ToArray();
                                            encoderStepTableSend = true;
                                            //UTSCOPE.SetEncoderStepTable(ushort_array);
                                        }                                        
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_START_LINES:

                                        if (arg.Value.ToString().Contains(Types.STX_ARG_ARRAY) &&
                                            arg.Value.ToString().Contains(Types.SEP_ARG_ARRAY) &&
                                            arg.Value.ToString().Contains(Types.ETX_ARG_ARRAY))
                                        {
                                            encoderStepTableStartLines = arg.Value.ToString().Trim()
                                                .TrimStart(Types.STX_ARG_ARRAY)
                                                .TrimEnd(Types.ETX_ARG_ARRAY)
                                                .Split(new[] { Types.SEP_ARG_ARRAY }, StringSplitOptions.RemoveEmptyEntries)
                                                .Select(short.Parse)
                                                .ToArray();
                                            encoderStepTableSend = true;
                                            //UTSCOPE.SetEncoderStepTableStartLines(ushort_array);
                                        }
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_ENABLED:
                                        if (Int32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int))
                                            encoderStepTableEnabled = data_int == 1;
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_ENCODER_SELECTED:
                                        UInt16.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableEncoderSelected);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_INDEX_SELECTED:
                                        UInt16.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableIndexSelected);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_INDEX_OFFSET:
                                        Int32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableIndexOffset);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_INDEX_START:
                                        Int32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableIndexStart);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_INDEX_END:
                                        Int32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableIndexEnd);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_INDEX_INTERVAL:
                                        UInt32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableIndexInterval);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_RESET_ENCODER_ENABLED:
                                        UInt16.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out encoderStepTableResetEncoderEnabled);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_FILTER_ENCODER_VALUE:
                                        UInt32.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out filterEncoderValue);
                                        break;

                                    case Types.CMD_ARG_ENCODER_STEP_TABLE_LOG_ENABLED:
                                        UInt16.TryParse((string)arg.Value, NumberStyles.Any, CultureInfo.InvariantCulture, out logEnabled);
                                        break;
                                }
                            }
                            if (encoderStepTableSend)
                                UTSCOPE.SetEncoderStepTable(encoderStepTable, encoderStepTableStartLines);

                            if (encoderStepTableEnabled)
                                UTSCOPE.SetEncoderStepTableEnabled(encoderStepTableIndexSelected, encoderStepTableEncoderSelected, encoderStepTableIndexOffset,
                                    encoderStepTableIndexStart, encoderStepTableIndexEnd, encoderStepTableIndexInterval, encoderStepTableResetEncoderEnabled, filterEncoderValue, logEnabled);
                            else UTSCOPE.SetEncoderStepTableDisabled();
                        }

                        break;

                }
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void Log(RichTextBox rich_text, String message, Int32 type, bool time_stamp = true)
        {
			Color color;
            String line_file = "", str_date = DateTime.Now.ToString();
            DateTime date_value = (Convert.ToDateTime(str_date.ToString()));
            List<string> my_list;
			bool new_line = false;

            switch (type)
			{
				case 2: color = Color.Red; break;
				case 1: color = Color.Orange; break;
				default: color = Color.Black; break;
			}

            rich_text.SelectionStart = rich_text.TextLength;
            rich_text.SelectionLength = 0;

            if (time_stamp && (new_line = message[0] == 0x0D || message[0] == 0x0A))
            {
                message = message.Substring(1);
                if (message.Length > 0 && message[0] == 0x0D || message[0] == 0x0A)
                    message = message.Substring(1);
            }
            if (rich_text.Lines.Length > 2 && message == last_send_log_message_)
			{
                count_same_send_message_++;
				my_list = rich_text.Lines.ToList();
				if (my_list.Count > 0) my_list.RemoveAt(my_list.Count - 1);
                rich_text.Clear();
                rich_text.Lines = my_list.ToArray();				
                if (rich_text.Lines.Count() > 0) line_file = "\r";
				else line_file = "";
                line_file += "[" + date_value.Hour.ToString("D2") + ":" +
					date_value.Minute.ToString("D2") + ":" +
					date_value.Second.ToString("D2") + "] " +
					"[" + count_same_send_message_.ToString() + "] " + message;
			}
            else
			{
                //if (time_stamp && (new_line = message[0] == 0x0D || message[0] == 0x0A))
                //{
                //    message = message.Substring(1);
                //    if (message.Length > 0 && message[0] == 0x0D || message[0] == 0x0A)
                //        message = message.Substring(1);
                //}
                if (time_stamp)
				{
                    if (new_line && rich_text.Lines.Count() > 0) line_file = "\r";
                    else line_file = "";
                    line_file += "[" + date_value.Hour.ToString("D2") + ":" +
                    date_value.Minute.ToString("D2") + ":" +
                    date_value.Second.ToString("D2") + "] " + message;
                }
                else line_file = message;
                count_same_send_message_ = 0;
			}

            rich_text.SelectionColor = color;
            rich_text.AppendText(line_file);
            rich_text.SelectionColor = rich_text.ForeColor;
            rich_text.Refresh();
			last_send_log_message_ = message;
		}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private static async void Receive(CancellationToken token)
        {
            //Byte[] frame;
            //T_ReadImage_Status status = T_ReadImage_Status.TCPClient_ReadImage_WaitingConnected;
            Types.T_RxCommand command;// = new Types.T_RxCommand { code = UTViewConnect.Types.CMD_NONE };

            try
            {
                if (server_ != null)
                {
                    do
                    {
                        if (server_.Receive(out command))
                        {
                            Command(command);
                        }

                        //switch (status)
                        //{
                        //    case T_ReadImage_Status.TCPClient_ReadImage_WaitingConnected:
                        //        if (server_.StreamData != null && server_.Connected) status = T_ReadImage_Status.TCPClient_ReadImage_HEADER;
                        //        break;

                        //    case T_ReadImage_Status.TCPClient_ReadImage_HEADER:
                        //        if (server_.ReadFrame(out frame))
                        //        {
                        //            //Paint(frame);
                        //        }
                        //        break;
                        //}
                    }
                    while (!token.IsCancellationRequested);
                }
            }
            catch (ObjectDisposedException e)
            {

            }
        }

        #region Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Form_TCPServer_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_TCPServer_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

        #endregion Event Handlers

        #region Callbacks

        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        //public void SetCallback_Play(Func<bool, Int32> callback)
        //{
        //    Callback_Play = callback;
        //    if (server_ != null) server_.SetCallback_Play(callback);
        //}

        #endregion Callbacks
    }
}
