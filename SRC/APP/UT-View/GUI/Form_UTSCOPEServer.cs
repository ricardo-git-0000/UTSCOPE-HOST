using UTSCOPE_Wrapper;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Linq;
using System.Windows.Forms;
using UTView.TOOLS;
using System.Security.Policy;

namespace UTView.GUI
{
	public partial class Form_UTSCOPEServer : Form
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private String last_send_log_message_ = "";
		private Int32 count_same_send_message_ = 0;
		private String last_receive_log_message_ = "";
		private Int32 count_same_receive_message_ = 0;
		FormMain form_main_ = null;

		#endregion Fields

		#region Properties

		#endregion Properties

		public Form_UTSCOPEServer(FormMain form_main)
		{
			form_main_ = form_main;
			InitializeComponent();
		}

		private void button_Connect_Click(object sender, EventArgs e)
		{
			Int32 value;
			String app_name = "";

			if (Int32.TryParse(textBox_ServerPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out value))
			{
				UTSCOPE.ServerOpen(value);
			}
		}

		private void timer_Tick(object sender, EventArgs e)
		{
			String message = "", unit = "", format = "", str = "";
			Int32 type = 0;
			Color color;
			String line_file, str_date = DateTime.Now.ToString();
			DateTime date_value = (Convert.ToDateTime(str_date.ToString()));
			List<string> my_list;
			UInt32 data_uint = 0, data_uint_1 = 0, data_uint_2 = 0, data_uint_3 = 0;
			float data_float;

			if (UTSCOPE.ServerSendLog(ref message, ref type) > 0)
			{
				switch (type)
				{
					case 2: color = Color.Red; break;
					case 1: color = Color.Orange; break;
					default: color = Color.Black; break;
				}

				richTextBox_SendLog.SelectionStart = richTextBox_SendLog.TextLength;
				richTextBox_SendLog.SelectionLength = 0;

				if (richTextBox_SendLog.Lines.Length > 2 && message == last_send_log_message_)
				{
					count_same_send_message_++;
					my_list = richTextBox_SendLog.Lines.ToList();
					my_list.RemoveAt(my_list.Count - 2);
					richTextBox_SendLog.Clear();
					richTextBox_SendLog.Lines = my_list.ToArray();
					line_file = "[" + date_value.Hour.ToString("D2") + ":" +
						date_value.Minute.ToString("D2") + ":" +
						date_value.Second.ToString("D2") + "] " +
						"[" + count_same_send_message_.ToString() + "] " + message;
				}
				else
				{
					line_file = "[" + date_value.Hour.ToString("D2") + ":" +
						date_value.Minute.ToString("D2") + ":" +
						date_value.Second.ToString("D2") + "] " + message;
					count_same_send_message_ = 0;
				}

				richTextBox_SendLog.SelectionColor = color;
				richTextBox_SendLog.AppendText(line_file);
				richTextBox_SendLog.SelectionColor = richTextBox_SendLog.ForeColor;
				richTextBox_SendLog.Refresh();
				last_send_log_message_ = message;
			}

			if (UTSCOPE.ServerReceiveLog(ref message, ref type) > 0)
			{
				switch (type)
				{
					case 2: color = Color.Red; break;
					case 1: color = Color.Orange; break;
					default: color = Color.Black; break;
				}

				richTextBox_ReceiveLog.SelectionStart = richTextBox_ReceiveLog.TextLength;
				richTextBox_ReceiveLog.SelectionLength = 0;

				if (richTextBox_ReceiveLog.Lines.Length > 2 && message == last_receive_log_message_)
				{
					count_same_receive_message_++;
					my_list = richTextBox_ReceiveLog.Lines.ToList();
					my_list.RemoveAt(my_list.Count - 2);
					richTextBox_ReceiveLog.Clear();
					richTextBox_ReceiveLog.Lines = my_list.ToArray();
					line_file = "[" + date_value.Hour.ToString("D2") + ":" +
						date_value.Minute.ToString("D2") + ":" +
						date_value.Second.ToString("D2") + "] " +
						"[" + count_same_receive_message_.ToString() + "] " + message;
				}
				else
				{
					line_file = "[" + date_value.Hour.ToString("D2") + ":" +
						date_value.Minute.ToString("D2") + ":" +
						date_value.Second.ToString("D2") + "] " + message;
					count_same_receive_message_ = 0;
				}

				richTextBox_ReceiveLog.SelectionColor = color;
				richTextBox_ReceiveLog.AppendText(line_file);
				richTextBox_ReceiveLog.SelectionColor = richTextBox_ReceiveLog.ForeColor;
				richTextBox_ReceiveLog.Refresh();
				last_receive_log_message_ = message;
			}

			data_uint = UTSCOPE.ServerSentDataSize();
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

			toolStripStatusLabel_SentDataSize.Text = data_float.ToString(format) + unit;
			data_uint = UTSCOPE.ServerSentData(ref data_uint_1, ref data_uint_2, ref data_uint_3);
			if (data_uint_1 > 0) str += "Frames(" + data_uint_1.ToString() + ") ";
			if (data_uint_2 > 0) str += "Images(" + data_uint_2.ToString() + ") ";
			if (data_uint_3 > 0) str += "Files(" + data_uint_3.ToString() + ")";
			toolStripStatusLabel_SentData.Text = str;
			toolStripStatusLabel_SendBufferLog.Text = UTSCOPE.ServerSendBufferLogNumber().ToString();
			toolStripStatusLabel_SendBufferData.Text = UTSCOPE.ServerSendBufferDataNumber().ToString();
			toolStripStatusLabel_RateSend.Text = UTSCOPE.DataRate_ServerSendData().ToString();

			data_uint = UTSCOPE.ServerReceivedDataSize();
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
			toolStripStatusLabel_ReceivedDataSize.Text = data_float.ToString(format) + unit;
			toolStripStatusLabel_ReceivedData.Text = UTSCOPE.ServerReceivedData().ToString();
			toolStripStatusLabel_ReceiveBufferLog.Text = UTSCOPE.ServerReceiveBufferLogNumber().ToString();
			toolStripStatusLabel_ReceiveBufferData.Text = UTSCOPE.ServerReceiveBufferDataNumber().ToString();
			toolStripStatusLabel_RateReceive.Text = UTSCOPE.DataRate_ServerReceiveData().ToString();
		}

		private void Form_SITAUServer_Shown(object sender, EventArgs e)
		{
			textBox_ServerPort.Text = UTSCOPE.GetServerPort().ToString();
		}

		private void panel1_Paint(object sender, PaintEventArgs e)
		{

		}

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_Closed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_Closing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

        #endregion Event Handlers

        private void checkBox_LogEnabled_CheckedChanged(object sender, EventArgs e)
        {
            UTSCOPE.SetServerLogEnabled(checkBox_LogEnabled.Checked);
        }

        private void button_SendLogClear_Click(object sender, EventArgs e)
        {
            richTextBox_SendLog.Clear();
        }

        private void button_ReceiveLogClear_Click(object sender, EventArgs e)
        {
            richTextBox_ReceiveLog.Clear();
        }
    }
}
