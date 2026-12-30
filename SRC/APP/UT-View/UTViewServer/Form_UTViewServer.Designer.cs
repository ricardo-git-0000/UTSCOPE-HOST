namespace UTView
{
	partial class Form_UTViewServer
	{
		/// <summary>
		/// Required designer variable.
		/// </summary>
		private System.ComponentModel.IContainer components = null;

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null))
			{
				components.Dispose();
			}
			base.Dispose(disposing);
		}

		#region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_UTViewServer));
            this.panel1 = new System.Windows.Forms.Panel();
            this.checkBox_LogEnabled = new System.Windows.Forms.CheckBox();
            this.button_Connect = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.textBox_ServerPort = new System.Windows.Forms.TextBox();
            this.timer = new System.Windows.Forms.Timer(this.components);
            this.statusStrip_Receive = new System.Windows.Forms.StatusStrip();
            this.toolStripStatusLabel_Receive = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_SentData = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_SentFrames = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_LabetRateReceive = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_RateData = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_RateFrame = new System.Windows.Forms.ToolStripStatusLabel();
            this.panel6 = new System.Windows.Forms.Panel();
            this.panel2 = new System.Windows.Forms.Panel();
            this.richTextBox_Log = new System.Windows.Forms.RichTextBox();
            this.panel3 = new System.Windows.Forms.Panel();
            this.panel4 = new System.Windows.Forms.Panel();
            this.textBox1 = new System.Windows.Forms.TextBox();
            this.panel5 = new System.Windows.Forms.Panel();
            this.button1 = new System.Windows.Forms.Button();
            this.panel1.SuspendLayout();
            this.statusStrip_Receive.SuspendLayout();
            this.panel6.SuspendLayout();
            this.panel2.SuspendLayout();
            this.panel3.SuspendLayout();
            this.panel4.SuspendLayout();
            this.panel5.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.checkBox_LogEnabled);
            this.panel1.Controls.Add(this.button_Connect);
            this.panel1.Controls.Add(this.label1);
            this.panel1.Controls.Add(this.textBox_ServerPort);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel1.Location = new System.Drawing.Point(0, 0);
            this.panel1.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(1117, 58);
            this.panel1.TabIndex = 10;
            // 
            // checkBox_LogEnabled
            // 
            this.checkBox_LogEnabled.AutoSize = true;
            this.checkBox_LogEnabled.Location = new System.Drawing.Point(376, 18);
            this.checkBox_LogEnabled.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_LogEnabled.Name = "checkBox_LogEnabled";
            this.checkBox_LogEnabled.Size = new System.Drawing.Size(154, 24);
            this.checkBox_LogEnabled.TabIndex = 13;
            this.checkBox_LogEnabled.Text = "Log File Enabled";
            this.checkBox_LogEnabled.UseVisualStyleBackColor = true;
            // 
            // button_Connect
            // 
            this.button_Connect.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_Connect.Location = new System.Drawing.Point(222, 10);
            this.button_Connect.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.button_Connect.Name = "button_Connect";
            this.button_Connect.Size = new System.Drawing.Size(132, 38);
            this.button_Connect.TabIndex = 12;
            this.button_Connect.Text = "Connect";
            this.button_Connect.UseVisualStyleBackColor = true;
            this.button_Connect.Click += new System.EventHandler(this.button_Connect_Click);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(14, 19);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(72, 20);
            this.label1.TabIndex = 11;
            this.label1.Text = "TCP Port";
            // 
            // textBox_ServerPort
            // 
            this.textBox_ServerPort.Location = new System.Drawing.Point(93, 15);
            this.textBox_ServerPort.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.textBox_ServerPort.Name = "textBox_ServerPort";
            this.textBox_ServerPort.Size = new System.Drawing.Size(112, 26);
            this.textBox_ServerPort.TabIndex = 10;
            // 
            // timer
            // 
            this.timer.Enabled = true;
            this.timer.Tick += new System.EventHandler(this.timer_Tick);
            // 
            // statusStrip_Receive
            // 
            this.statusStrip_Receive.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.statusStrip_Receive.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_Receive,
            this.toolStripStatusLabel_SentData,
            this.toolStripStatusLabel_SentFrames,
            this.toolStripStatusLabel_LabetRateReceive,
            this.toolStripStatusLabel_RateData,
            this.toolStripStatusLabel_RateFrame});
            this.statusStrip_Receive.Location = new System.Drawing.Point(0, 552);
            this.statusStrip_Receive.Name = "statusStrip_Receive";
            this.statusStrip_Receive.Padding = new System.Windows.Forms.Padding(1, 0, 16, 0);
            this.statusStrip_Receive.Size = new System.Drawing.Size(1117, 39);
            this.statusStrip_Receive.TabIndex = 37;
            // 
            // toolStripStatusLabel_Receive
            // 
            this.toolStripStatusLabel_Receive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_Receive.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
            this.toolStripStatusLabel_Receive.Font = new System.Drawing.Font("Segoe UI", 10F, System.Drawing.FontStyle.Bold);
            this.toolStripStatusLabel_Receive.Name = "toolStripStatusLabel_Receive";
            this.toolStripStatusLabel_Receive.Size = new System.Drawing.Size(69, 32);
            this.toolStripStatusLabel_Receive.Text = "SEND";
            // 
            // toolStripStatusLabel_SentData
            // 
            this.toolStripStatusLabel_SentData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_SentData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_SentData.Name = "toolStripStatusLabel_SentData";
            this.toolStripStatusLabel_SentData.Size = new System.Drawing.Size(101, 32);
            this.toolStripStatusLabel_SentData.Text = "888,88 MB";
            // 
            // toolStripStatusLabel_SentFrames
            // 
            this.toolStripStatusLabel_SentFrames.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_SentFrames.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_SentFrames.Name = "toolStripStatusLabel_SentFrames";
            this.toolStripStatusLabel_SentFrames.Size = new System.Drawing.Size(76, 32);
            this.toolStripStatusLabel_SentFrames.Text = "888888";
            // 
            // toolStripStatusLabel_LabetRateReceive
            // 
            this.toolStripStatusLabel_LabetRateReceive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_LabetRateReceive.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
            this.toolStripStatusLabel_LabetRateReceive.Name = "toolStripStatusLabel_LabetRateReceive";
            this.toolStripStatusLabel_LabetRateReceive.Size = new System.Drawing.Size(51, 32);
            this.toolStripStatusLabel_LabetRateReceive.Text = "Rate";
            // 
            // toolStripStatusLabel_RateData
            // 
            this.toolStripStatusLabel_RateData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_RateData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_RateData.Name = "toolStripStatusLabel_RateData";
            this.toolStripStatusLabel_RateData.Size = new System.Drawing.Size(92, 32);
            this.toolStripStatusLabel_RateData.Text = "888 MB/s";
            // 
            // toolStripStatusLabel_RateFrame
            // 
            this.toolStripStatusLabel_RateFrame.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_RateFrame.BorderStyle = System.Windows.Forms.Border3DStyle.SunkenOuter;
            this.toolStripStatusLabel_RateFrame.Name = "toolStripStatusLabel_RateFrame";
            this.toolStripStatusLabel_RateFrame.Size = new System.Drawing.Size(115, 32);
            this.toolStripStatusLabel_RateFrame.Text = "888 Frame/s";
            // 
            // panel6
            // 
            this.panel6.Controls.Add(this.panel2);
            this.panel6.Controls.Add(this.panel3);
            this.panel6.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel6.Location = new System.Drawing.Point(0, 58);
            this.panel6.Name = "panel6";
            this.panel6.Size = new System.Drawing.Size(1117, 494);
            this.panel6.TabIndex = 38;
            // 
            // panel2
            // 
            this.panel2.Controls.Add(this.richTextBox_Log);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel2.Location = new System.Drawing.Point(0, 32);
            this.panel2.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(1117, 462);
            this.panel2.TabIndex = 34;
            // 
            // richTextBox_Log
            // 
            this.richTextBox_Log.BackColor = System.Drawing.SystemColors.InactiveBorder;
            this.richTextBox_Log.Dock = System.Windows.Forms.DockStyle.Fill;
            this.richTextBox_Log.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.richTextBox_Log.Location = new System.Drawing.Point(0, 0);
            this.richTextBox_Log.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.richTextBox_Log.Name = "richTextBox_Log";
            this.richTextBox_Log.Size = new System.Drawing.Size(1117, 462);
            this.richTextBox_Log.TabIndex = 31;
            this.richTextBox_Log.Text = "";
            // 
            // panel3
            // 
            this.panel3.Controls.Add(this.panel4);
            this.panel3.Controls.Add(this.panel5);
            this.panel3.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel3.Location = new System.Drawing.Point(0, 0);
            this.panel3.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel3.Name = "panel3";
            this.panel3.Size = new System.Drawing.Size(1117, 32);
            this.panel3.TabIndex = 33;
            // 
            // panel4
            // 
            this.panel4.Controls.Add(this.textBox1);
            this.panel4.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel4.Location = new System.Drawing.Point(132, 0);
            this.panel4.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel4.Name = "panel4";
            this.panel4.Size = new System.Drawing.Size(985, 32);
            this.panel4.TabIndex = 31;
            // 
            // textBox1
            // 
            this.textBox1.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox1.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.textBox1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.textBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox1.Location = new System.Drawing.Point(0, 0);
            this.textBox1.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.textBox1.Name = "textBox1";
            this.textBox1.ReadOnly = true;
            this.textBox1.Size = new System.Drawing.Size(985, 30);
            this.textBox1.TabIndex = 30;
            this.textBox1.Text = "Server Log";
            this.textBox1.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // panel5
            // 
            this.panel5.Controls.Add(this.button1);
            this.panel5.Dock = System.Windows.Forms.DockStyle.Left;
            this.panel5.Location = new System.Drawing.Point(0, 0);
            this.panel5.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel5.Name = "panel5";
            this.panel5.Size = new System.Drawing.Size(132, 32);
            this.panel5.TabIndex = 30;
            // 
            // button1
            // 
            this.button1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.button1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button1.Location = new System.Drawing.Point(0, 0);
            this.button1.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.button1.Name = "button1";
            this.button1.Size = new System.Drawing.Size(132, 32);
            this.button1.TabIndex = 32;
            this.button1.Text = "Clear";
            this.button1.UseVisualStyleBackColor = true;
            // 
            // Form_UTViewServer
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1117, 591);
            this.Controls.Add(this.panel6);
            this.Controls.Add(this.statusStrip_Receive);
            this.Controls.Add(this.panel1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.Name = "Form_UTViewServer";
            this.Text = "UT-View Server";
            this.TopMost = true;
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_TCPServer_FormClosing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_TCPServer_FormClosed);
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            this.statusStrip_Receive.ResumeLayout(false);
            this.statusStrip_Receive.PerformLayout();
            this.panel6.ResumeLayout(false);
            this.panel2.ResumeLayout(false);
            this.panel3.ResumeLayout(false);
            this.panel4.ResumeLayout(false);
            this.panel4.PerformLayout();
            this.panel5.ResumeLayout(false);
            this.ResumeLayout(false);
            this.PerformLayout();

		}

		#endregion

		private System.Windows.Forms.Panel panel1;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TextBox textBox_ServerPort;
		private System.Windows.Forms.Button button_Connect;
		private System.Windows.Forms.Timer timer;
        private System.Windows.Forms.CheckBox checkBox_LogEnabled;
        private System.Windows.Forms.StatusStrip statusStrip_Receive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Receive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SentData;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SentFrames;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabetRateReceive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateData;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateFrame;
        private System.Windows.Forms.Panel panel6;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.RichTextBox richTextBox_Log;
        private System.Windows.Forms.Panel panel3;
        private System.Windows.Forms.Panel panel4;
        private System.Windows.Forms.TextBox textBox1;
        private System.Windows.Forms.Panel panel5;
        private System.Windows.Forms.Button button1;
    }
}