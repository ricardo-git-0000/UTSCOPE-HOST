using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Imaging;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Runtime.InteropServices.ComTypes;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using static System.Net.Mime.MediaTypeNames;

namespace UTViewConnect
{
    public partial class Form_UTViewClient : Form
    {
        #region Constants

        public const Int32 BUFFER_IMAGE_SIZE = 1024 * 1024 * 10;
        public const Int32 IMG_FRAME_START_POSITION = 8;
        public const Int32 IMG_FRAME_TYPE = 4;

        #endregion Constants

        #region Data Types
        public enum T_ReadImage_Status
        {
            TCPClient_ReadImage_HEADER,
            TCPClient_ReadImage_FOOTER,
            TCPClient_ReadImage_IMG,
            TCPClient_ReadImage_WaitingImage,
            TCPClient_ReadImage_WaitingConnected,
        }

        #endregion Data Types

        #region Fields

        private String last_send_log_message_ = "";
        private Int32 count_same_send_message_ = 0;
        private String last_receive_log_message_ = "";
        private Int32 count_same_receive_message_ = 0;
        //private FormMain form_main_ = null;
        private static UTViewClient client_ = null;
        private static Task task_receive_;
        private static CancellationTokenSource token_src_;
        private static PictureBox picture_box_;
        //private static Panel panel_picture_box_;
        private static Bitmap bitmap_;
        //private static Bitmap image_canvas_;
        private static BitmapData bitmap_data_;

        #endregion Fields

        #region Properties

        #endregion Properties

        public Form_UTViewClient()
        {
            //form_main_ = form_main;
            InitializeComponent();
            //panel_picture_box_ = new Panel
            //{
            //    Dock = DockStyle.Fill,
            //    Name = "panel_picture_box_",
            //    BorderStyle = BorderStyle.Fixed3D,
            //    //BackColor = Color.White,
            //    //TabIndex = 0,
            //    //TabStop = false,
            //};
            //splitContainer.Panel2.Controls.Add(panel_picture_box_);
            picture_box_ = new PictureBox
            {
                SizeMode = PictureBoxSizeMode.AutoSize,
                Dock = DockStyle.Fill,
                Name = "picture_box_",
                BorderStyle = BorderStyle.Fixed3D,
                BackColor = Color.White,
                TabIndex = 0,
                TabStop = false,
            };
            picture_box_.Paint += new PaintEventHandler(PictureBox_Paint);
            splitContainer.Panel2.Controls.Add(picture_box_);
        }

        private void button_Connect_Click(object sender, EventArgs e)
        {
            Int32 port;
            String app_name = "";

            if (client_ != null && client_.Running)
            {
                if (client_.Connected)
                {
                    token_src_.Cancel();
                    client_.Close();
                    button_Connect.Text = "Connect";
                }
                else
                {
                    if (Int32.TryParse(textBox_ServerPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out port))
                    {
                        //if (form_main_ != null) form_main_.XMLAPP.GetControl_APPConfig(Constants.app_APP_CLIENT_EXTERNAL_APP, out app_name);
                        client_.Connect(ipAddressControl.Text, port, app_name);
                        button_Connect.Text = "Disconnect";
                        token_src_ = new CancellationTokenSource();
                        task_receive_ = Task.Run(() => Receive(token_src_.Token), token_src_.Token);
                        timer.Enabled = true;
                    }
                    else MessageBox.Show("'Port' Parameter is not valid", "Parameter Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
                //timer.Enabled = false;
            }
            else
            {
                if (Int32.TryParse(textBox_ServerPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out port))
                {
                    //if (form_main_ != null) form_main_.XMLAPP.GetControl_APPConfig(Constants.app_APP_CLIENT_EXTERNAL_APP, out app_name);
                    client_ = new UTViewClient(ipAddressControl.Text, port, app_name);
                    //client_.PositionFrameSize = 2;
                    token_src_ = new CancellationTokenSource();
                    task_receive_ = Task.Run(() => Receive(token_src_.Token), token_src_.Token);
                    button_Connect.Text = "Disconnect";
                    timer.Enabled = true;
                }
                else MessageBox.Show("'Port' Parameter is not valid", "Parameter Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
            }
        }

        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private static async void Receive(CancellationToken token)
        {
            Byte[] frame;
            T_ReadImage_Status status = T_ReadImage_Status.TCPClient_ReadImage_WaitingConnected;
            //FormPictureBox form;

            try
            {
                if (client_ != null)
                {
                    //using (form = new FormPictureBox())
                    {
                        //form.Show();
                        do
                        {
                            switch (status)
                            {
                                case T_ReadImage_Status.TCPClient_ReadImage_WaitingConnected:
                                    if (client_.StreamData != null && client_.Connected) status = T_ReadImage_Status.TCPClient_ReadImage_HEADER;
                                    break;

                                case T_ReadImage_Status.TCPClient_ReadImage_HEADER:
                                    if (client_.ReadFrame(out frame))
                                    {
                                        Paint(frame);
                                    }
                                    break;
                            }
                            //form.Update();
                        }
                        while (!token.IsCancellationRequested);
                        //form.Close();
                    }
                }
            }
            catch (ObjectDisposedException e)
            {

            }
        }

        private new static void Paint(Byte[] frame)
        {
            int i, j, size, type, n_pixels_x, n_pixels_y, n_palette_data, n_palette_entries, idx = IMG_FRAME_START_POSITION;
            Byte[] pixels = new Byte[1];
            Byte[] palette_data = new Byte[1];
            ColorPalette palette;

            if (frame.Length < idx + 2) return;
            type = BitConverter.ToInt16(frame, idx);
            idx += 2;
            if (type != IMG_FRAME_TYPE) return;

            if (frame.Length < idx + 2) return;
            n_pixels_x = BitConverter.ToInt16(frame, idx);
            idx += 2;
            if (frame.Length < idx + 2) return;
            n_pixels_y = BitConverter.ToInt16(frame, idx);
            idx += 2;
            if (frame.Length < idx + 4) return;
            size = BitConverter.ToInt32(frame, idx);
            idx += 4;
            if (size == n_pixels_x * n_pixels_y)
            {
                if (size > 0)
                {
                    pixels = new Byte[size];
                    if (frame.Length < idx + pixels.Length) return;
                    Array.Copy(frame, idx, pixels, 0, pixels.Length);
                    //if (picturebox.Image != null) picturebox.Image.Dispose();
                    //picturebox.Image = bmp.Clone(new Rectangle(0, 0, bmp.Width, bmp.Height), PixelFormat.DontCare);
                }
                idx += size;
                if (frame.Length < idx + 2) return;
                n_palette_data = BitConverter.ToInt16(frame, idx);
                idx += 2;
                n_palette_entries = n_palette_data / 3;
                if (n_palette_entries > 0)
                {
                    palette_data = new Byte[n_palette_data];
                    if (frame.Length < idx + palette_data.Length) return;
                    Array.Copy(frame, idx, palette_data, 0, palette_data.Length);
                }
                bitmap_ = new Bitmap(n_pixels_x, n_pixels_y, PixelFormat.Format8bppIndexed);
                if (n_palette_entries == bitmap_.Palette.Entries.Count())
                {
                    palette = bitmap_.Palette;
                    for (i = j = 0; i < n_palette_data - 3; i += 3, j++)
                    {
                        palette.Entries[j] = Color.FromArgb(palette_data[i], palette_data[i + 1], palette_data[i + 2]);
                    }
                    bitmap_.Palette = palette;
                }
                bitmap_data_ = bitmap_.LockBits(new Rectangle(0, 0, bitmap_.Width, bitmap_.Height), ImageLockMode.ReadWrite, bitmap_.PixelFormat);
                Marshal.Copy(pixels, 0, bitmap_data_.Scan0, pixels.Length);
                bitmap_.UnlockBits(bitmap_data_);
                picture_box_.Invalidate();
            }
        }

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

        private void timer_Tick(object sender, EventArgs e)
		{
			String unit = "", format = "";
            UInt64 data_uint = 0;
			float data_float;
            UTViewClient.T_Log log;

			if (client_ == null)
			{
                token_src_.Cancel();
                button_Connect.Text = "Connect";
                timer.Enabled = false;
                //Thread.Sleep(500);
            }
            else
			{
				if (!client_.Running)
				{
                    token_src_.Cancel();
                    button_Connect.Text = "Connect";
                    while (client_.RDLog(out log)) Log(richTextBox_Log, log.message, log.type, log.time_stamp);
                    timer.Enabled = false;
                    //Thread.Sleep(500);
                }
                if (client_.RDLog(out log)) Log(richTextBox_Log, log.message, log.type, log.time_stamp);

                data_uint = client_.ReceivedData;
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
                toolStripStatusLabel_ReceivedData.Text = data_float.ToString(format) + unit;
                toolStripStatusLabel_ReceiveFrames.Text = client_ == null ? "0 Frames" : client_.ReceivedFrames.ToString("N0") + " Frames";
                toolStripStatusLabel_RateFrame.Text = client_ == null ? "0 Frames/s" : client_.RateFrame.ToString(format) + " Frames/s";

                data_float = client_ == null ? 0 : client_.RateData;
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
                toolStripStatusLabel_RateData.Text = client_ == null ? "0 B/s" : data_float.ToString(format) + unit;
            }
		}

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_SITAUClient_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_SITAUClient_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

        #endregion Event Handlers

        private void PictureBox_Paint(object sender, PaintEventArgs e)
        {
            if (bitmap_ != null)
            {
                e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
                if (checkBox_AutoSize.Checked) e.Graphics.DrawImage(bitmap_, e.ClipRectangle);
                else e.Graphics.DrawImage(bitmap_, 0, 0, bitmap_.Width, bitmap_.Height);
            }
        }

        private void button_Play_Click(object sender, EventArgs e)
        {
            if (client_ != null) client_.Send(Types.CMD_WR_PLAY);
        }

        private void button_STOP_Click(object sender, EventArgs e)
        {
            if (client_ != null) client_.Send(Types.CMD_WR_STOP);
        }

        private void button_PAUSE_Click(object sender, EventArgs e)
        {
            if (client_ != null) client_.Send(Types.CMD_WR_PAUSE);
        }

        private void button_CONTINUE_Click(object sender, EventArgs e)
        {
            if (client_ != null) client_.Send(Types.CMD_WR_CONTINUE);
        }

        private void button_CONFIG_Click(object sender, EventArgs e)
        {
            byte[] buffer = null;
            OpenFileDialog dialog = new OpenFileDialog();

            dialog.Filter = "Config Files | *.utc";
            dialog.Title = "Load UT Config File Dialog";
            if (client_ != null && dialog.ShowDialog() == DialogResult.OK && dialog.FileName != "")
            {
                using (FileStream fs = File.OpenRead(dialog.FileName))
                using (BinaryReader binaryReader = new BinaryReader(fs))
                {
                    buffer = binaryReader.ReadBytes((int)fs.Length);
                }
                client_.Send(Types.STX_CMD + Types.CMD_WR_CONFIG + Types.SEP_CMD + Types.ETX_CMD, buffer);
            }
        }

        private void button_ACQ_FILE_Click(object sender, EventArgs e)
        {
            OpenFileDialog dialog = new OpenFileDialog();

            dialog.Filter = "Acquisition Files | *.bin";
            dialog.Title = "Load Acquisition File Dialog";
            if (client_ != null && dialog.ShowDialog() == DialogResult.OK && dialog.FileName != "")
            {
                client_.Send(Types.CMD_WR_ACQUISITION_FILE, (new List<string> { dialog.FileName }).ToArray());
            }
        }

        private void button_CONFIG_FILE_Click(object sender, EventArgs e)
        {
            OpenFileDialog dialog = new OpenFileDialog();

            dialog.Filter = "Config Files | *.utc";
            dialog.Title = "Load UT Config File Dialog";
            if (client_ != null && dialog.ShowDialog() == DialogResult.OK && dialog.FileName != "")
            {
                client_.Send(Types.CMD_WR_CONFIG, dialog.FileName);
            }
        }
    }
}
