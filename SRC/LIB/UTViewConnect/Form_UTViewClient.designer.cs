namespace UTViewConnect
{
	partial class Form_UTViewClient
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_UTViewClient));
            this.panel1 = new System.Windows.Forms.Panel();
            this.flowLayoutPanel1 = new System.Windows.Forms.FlowLayoutPanel();
            this.checkBox_AutoSize = new System.Windows.Forms.CheckBox();
            this.ipAddressControl = new IPAddressControlLib.IPAddressControl();
            this.label_IPServer = new System.Windows.Forms.Label();
            this.button_Connect = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.textBox_ServerPort = new System.Windows.Forms.TextBox();
            this.timer = new System.Windows.Forms.Timer(this.components);
            this.statusStrip_Receive = new System.Windows.Forms.StatusStrip();
            this.toolStripStatusLabel_Receive = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_ReceivedData = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_ReceiveFrames = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_LabetRateReceive = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_RateData = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_RateFrame = new System.Windows.Forms.ToolStripStatusLabel();
            this.panel7 = new System.Windows.Forms.Panel();
            this.button_CONFIG = new System.Windows.Forms.Button();
            this.button_CONTINUE = new System.Windows.Forms.Button();
            this.button_PAUSE = new System.Windows.Forms.Button();
            this.button_STOP = new System.Windows.Forms.Button();
            this.button_PLAY = new System.Windows.Forms.Button();
            this.splitContainer = new System.Windows.Forms.SplitContainer();
            this.panel6 = new System.Windows.Forms.Panel();
            this.panel2 = new System.Windows.Forms.Panel();
            this.richTextBox_Log = new System.Windows.Forms.RichTextBox();
            this.panel3 = new System.Windows.Forms.Panel();
            this.panel4 = new System.Windows.Forms.Panel();
            this.textBox1 = new System.Windows.Forms.TextBox();
            this.panel5 = new System.Windows.Forms.Panel();
            this.button1 = new System.Windows.Forms.Button();
            this.button_ACQ_FILE = new System.Windows.Forms.Button();
            this.button_CONFIG_FILE = new System.Windows.Forms.Button();
            this.panel1.SuspendLayout();
            this.statusStrip_Receive.SuspendLayout();
            this.panel7.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer)).BeginInit();
            this.splitContainer.Panel1.SuspendLayout();
            this.splitContainer.SuspendLayout();
            this.panel6.SuspendLayout();
            this.panel2.SuspendLayout();
            this.panel3.SuspendLayout();
            this.panel4.SuspendLayout();
            this.panel5.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.flowLayoutPanel1);
            this.panel1.Controls.Add(this.checkBox_AutoSize);
            this.panel1.Controls.Add(this.ipAddressControl);
            this.panel1.Controls.Add(this.label_IPServer);
            this.panel1.Controls.Add(this.button_Connect);
            this.panel1.Controls.Add(this.label1);
            this.panel1.Controls.Add(this.textBox_ServerPort);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel1.Location = new System.Drawing.Point(0, 0);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(937, 58);
            this.panel1.TabIndex = 10;
            // 
            // flowLayoutPanel1
            // 
            this.flowLayoutPanel1.Location = new System.Drawing.Point(840, 36);
            this.flowLayoutPanel1.Name = "flowLayoutPanel1";
            this.flowLayoutPanel1.Size = new System.Drawing.Size(200, 100);
            this.flowLayoutPanel1.TabIndex = 17;
            // 
            // checkBox_AutoSize
            // 
            this.checkBox_AutoSize.AutoSize = true;
            this.checkBox_AutoSize.Location = new System.Drawing.Point(689, 19);
            this.checkBox_AutoSize.Name = "checkBox_AutoSize";
            this.checkBox_AutoSize.Size = new System.Drawing.Size(104, 24);
            this.checkBox_AutoSize.TabIndex = 16;
            this.checkBox_AutoSize.Text = "Auto Size";
            this.checkBox_AutoSize.UseVisualStyleBackColor = true;
            // 
            // ipAddressControl
            // 
            this.ipAddressControl.AllowInternalTab = false;
            this.ipAddressControl.AutoHeight = true;
            this.ipAddressControl.BackColor = System.Drawing.SystemColors.Window;
            this.ipAddressControl.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
            this.ipAddressControl.Cursor = System.Windows.Forms.Cursors.IBeam;
            this.ipAddressControl.Location = new System.Drawing.Point(96, 18);
            this.ipAddressControl.Margin = new System.Windows.Forms.Padding(6);
            this.ipAddressControl.MinimumSize = new System.Drawing.Size(126, 26);
            this.ipAddressControl.Name = "ipAddressControl";
            this.ipAddressControl.ReadOnly = false;
            this.ipAddressControl.Size = new System.Drawing.Size(144, 26);
            this.ipAddressControl.TabIndex = 15;
            this.ipAddressControl.Text = "127.0.0.1";
            // 
            // label_IPServer
            // 
            this.label_IPServer.AutoSize = true;
            this.label_IPServer.Location = new System.Drawing.Point(14, 19);
            this.label_IPServer.Name = "label_IPServer";
            this.label_IPServer.Size = new System.Drawing.Size(74, 20);
            this.label_IPServer.TabIndex = 14;
            this.label_IPServer.Text = "IP Server";
            // 
            // button_Connect
            // 
            this.button_Connect.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_Connect.Location = new System.Drawing.Point(530, 12);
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
            this.label1.Location = new System.Drawing.Point(330, 20);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(72, 20);
            this.label1.TabIndex = 11;
            this.label1.Text = "TCP Port";
            // 
            // textBox_ServerPort
            // 
            this.textBox_ServerPort.Location = new System.Drawing.Point(411, 15);
            this.textBox_ServerPort.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.textBox_ServerPort.Name = "textBox_ServerPort";
            this.textBox_ServerPort.Size = new System.Drawing.Size(112, 26);
            this.textBox_ServerPort.TabIndex = 10;
            this.textBox_ServerPort.Text = "49444";
            // 
            // timer
            // 
            this.timer.Tick += new System.EventHandler(this.timer_Tick);
            // 
            // statusStrip_Receive
            // 
            this.statusStrip_Receive.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.statusStrip_Receive.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_Receive,
            this.toolStripStatusLabel_ReceivedData,
            this.toolStripStatusLabel_ReceiveFrames,
            this.toolStripStatusLabel_LabetRateReceive,
            this.toolStripStatusLabel_RateData,
            this.toolStripStatusLabel_RateFrame});
            this.statusStrip_Receive.Location = new System.Drawing.Point(0, 523);
            this.statusStrip_Receive.Name = "statusStrip_Receive";
            this.statusStrip_Receive.Padding = new System.Windows.Forms.Padding(1, 0, 16, 0);
            this.statusStrip_Receive.Size = new System.Drawing.Size(937, 39);
            this.statusStrip_Receive.TabIndex = 36;
            // 
            // toolStripStatusLabel_Receive
            // 
            this.toolStripStatusLabel_Receive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_Receive.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
            this.toolStripStatusLabel_Receive.Font = new System.Drawing.Font("Segoe UI", 10F, System.Drawing.FontStyle.Bold);
            this.toolStripStatusLabel_Receive.Name = "toolStripStatusLabel_Receive";
            this.toolStripStatusLabel_Receive.Size = new System.Drawing.Size(93, 32);
            this.toolStripStatusLabel_Receive.Text = "RECEIVE";
            // 
            // toolStripStatusLabel_ReceivedData
            // 
            this.toolStripStatusLabel_ReceivedData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_ReceivedData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_ReceivedData.Name = "toolStripStatusLabel_ReceivedData";
            this.toolStripStatusLabel_ReceivedData.Size = new System.Drawing.Size(101, 32);
            this.toolStripStatusLabel_ReceivedData.Text = "888,88 MB";
            // 
            // toolStripStatusLabel_ReceiveFrames
            // 
            this.toolStripStatusLabel_ReceiveFrames.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_ReceiveFrames.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_ReceiveFrames.Name = "toolStripStatusLabel_ReceiveFrames";
            this.toolStripStatusLabel_ReceiveFrames.Size = new System.Drawing.Size(76, 32);
            this.toolStripStatusLabel_ReceiveFrames.Text = "888888";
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
            // panel7
            // 
            this.panel7.Controls.Add(this.button_CONFIG_FILE);
            this.panel7.Controls.Add(this.button_ACQ_FILE);
            this.panel7.Controls.Add(this.button_CONFIG);
            this.panel7.Controls.Add(this.button_CONTINUE);
            this.panel7.Controls.Add(this.button_PAUSE);
            this.panel7.Controls.Add(this.button_STOP);
            this.panel7.Controls.Add(this.button_PLAY);
            this.panel7.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel7.Location = new System.Drawing.Point(0, 58);
            this.panel7.Name = "panel7";
            this.panel7.Size = new System.Drawing.Size(937, 48);
            this.panel7.TabIndex = 40;
            // 
            // button_CONFIG
            // 
            this.button_CONFIG.Location = new System.Drawing.Point(433, 6);
            this.button_CONFIG.Name = "button_CONFIG";
            this.button_CONFIG.Size = new System.Drawing.Size(124, 36);
            this.button_CONFIG.TabIndex = 0;
            this.button_CONFIG.Text = "CONFIG";
            this.button_CONFIG.UseVisualStyleBackColor = true;
            this.button_CONFIG.Click += new System.EventHandler(this.button_CONFIG_Click);
            // 
            // button_CONTINUE
            // 
            this.button_CONTINUE.Location = new System.Drawing.Point(303, 6);
            this.button_CONTINUE.Name = "button_CONTINUE";
            this.button_CONTINUE.Size = new System.Drawing.Size(124, 36);
            this.button_CONTINUE.TabIndex = 0;
            this.button_CONTINUE.Text = "CONTINUE";
            this.button_CONTINUE.UseVisualStyleBackColor = true;
            this.button_CONTINUE.Click += new System.EventHandler(this.button_CONTINUE_Click);
            // 
            // button_PAUSE
            // 
            this.button_PAUSE.Location = new System.Drawing.Point(206, 6);
            this.button_PAUSE.Name = "button_PAUSE";
            this.button_PAUSE.Size = new System.Drawing.Size(91, 36);
            this.button_PAUSE.TabIndex = 0;
            this.button_PAUSE.Text = "PAUSE";
            this.button_PAUSE.UseVisualStyleBackColor = true;
            this.button_PAUSE.Click += new System.EventHandler(this.button_PAUSE_Click);
            // 
            // button_STOP
            // 
            this.button_STOP.Location = new System.Drawing.Point(109, 6);
            this.button_STOP.Name = "button_STOP";
            this.button_STOP.Size = new System.Drawing.Size(91, 36);
            this.button_STOP.TabIndex = 0;
            this.button_STOP.Text = "STOP";
            this.button_STOP.UseVisualStyleBackColor = true;
            this.button_STOP.Click += new System.EventHandler(this.button_STOP_Click);
            // 
            // button_PLAY
            // 
            this.button_PLAY.Location = new System.Drawing.Point(12, 6);
            this.button_PLAY.Name = "button_PLAY";
            this.button_PLAY.Size = new System.Drawing.Size(91, 36);
            this.button_PLAY.TabIndex = 0;
            this.button_PLAY.Text = "PLAY";
            this.button_PLAY.UseVisualStyleBackColor = true;
            this.button_PLAY.Click += new System.EventHandler(this.button_Play_Click);
            // 
            // splitContainer
            // 
            this.splitContainer.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer.Location = new System.Drawing.Point(0, 106);
            this.splitContainer.Name = "splitContainer";
            // 
            // splitContainer.Panel1
            // 
            this.splitContainer.Panel1.Controls.Add(this.panel6);
            this.splitContainer.Panel1MinSize = 50;
            this.splitContainer.Panel2MinSize = 50;
            this.splitContainer.Size = new System.Drawing.Size(937, 417);
            this.splitContainer.SplitterDistance = 550;
            this.splitContainer.TabIndex = 41;
            // 
            // panel6
            // 
            this.panel6.Controls.Add(this.panel2);
            this.panel6.Controls.Add(this.panel3);
            this.panel6.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel6.Location = new System.Drawing.Point(0, 0);
            this.panel6.Name = "panel6";
            this.panel6.Size = new System.Drawing.Size(550, 417);
            this.panel6.TabIndex = 38;
            // 
            // panel2
            // 
            this.panel2.Controls.Add(this.richTextBox_Log);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel2.Location = new System.Drawing.Point(0, 32);
            this.panel2.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(550, 385);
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
            this.richTextBox_Log.Size = new System.Drawing.Size(550, 385);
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
            this.panel3.Size = new System.Drawing.Size(550, 32);
            this.panel3.TabIndex = 33;
            // 
            // panel4
            // 
            this.panel4.Controls.Add(this.textBox1);
            this.panel4.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel4.Location = new System.Drawing.Point(132, 0);
            this.panel4.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel4.Name = "panel4";
            this.panel4.Size = new System.Drawing.Size(418, 32);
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
            this.textBox1.Size = new System.Drawing.Size(418, 30);
            this.textBox1.TabIndex = 30;
            this.textBox1.Text = "Client Log";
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
            // button_ACQ_FILE
            // 
            this.button_ACQ_FILE.Location = new System.Drawing.Point(693, 6);
            this.button_ACQ_FILE.Name = "button_ACQ_FILE";
            this.button_ACQ_FILE.Size = new System.Drawing.Size(124, 36);
            this.button_ACQ_FILE.TabIndex = 0;
            this.button_ACQ_FILE.Text = "ACQ. FILE";
            this.button_ACQ_FILE.UseVisualStyleBackColor = true;
            this.button_ACQ_FILE.Click += new System.EventHandler(this.button_ACQ_FILE_Click);
            // 
            // button_CONFIG_FILE
            // 
            this.button_CONFIG_FILE.Location = new System.Drawing.Point(563, 6);
            this.button_CONFIG_FILE.Name = "button_CONFIG_FILE";
            this.button_CONFIG_FILE.Size = new System.Drawing.Size(124, 36);
            this.button_CONFIG_FILE.TabIndex = 0;
            this.button_CONFIG_FILE.Text = "CONFIG FILE";
            this.button_CONFIG_FILE.UseVisualStyleBackColor = true;
            this.button_CONFIG_FILE.Click += new System.EventHandler(this.button_CONFIG_FILE_Click);
            // 
            // Form_UTViewClient
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(937, 562);
            this.Controls.Add(this.splitContainer);
            this.Controls.Add(this.panel7);
            this.Controls.Add(this.statusStrip_Receive);
            this.Controls.Add(this.panel1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.Name = "Form_UTViewClient";
            this.Text = "UT-View Client";
            this.TopMost = true;
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_SITAUClient_FormClosing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_SITAUClient_FormClosed);
            this.panel1.ResumeLayout(false);
            this.panel1.PerformLayout();
            this.statusStrip_Receive.ResumeLayout(false);
            this.statusStrip_Receive.PerformLayout();
            this.panel7.ResumeLayout(false);
            this.splitContainer.Panel1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer)).EndInit();
            this.splitContainer.ResumeLayout(false);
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
		private System.Windows.Forms.Label label_IPServer;
		private IPAddressControlLib.IPAddressControl ipAddressControl;
        private System.Windows.Forms.StatusStrip statusStrip_Receive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Receive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceivedData;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceiveFrames;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabetRateReceive;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateData;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateFrame;
        private System.Windows.Forms.CheckBox checkBox_AutoSize;
        private System.Windows.Forms.FlowLayoutPanel flowLayoutPanel1;
        private System.Windows.Forms.Panel panel7;
        private System.Windows.Forms.Button button_PLAY;
        private System.Windows.Forms.SplitContainer splitContainer;
        private System.Windows.Forms.Panel panel6;
        private System.Windows.Forms.Panel panel2;
        private System.Windows.Forms.RichTextBox richTextBox_Log;
        private System.Windows.Forms.Panel panel3;
        private System.Windows.Forms.Panel panel4;
        private System.Windows.Forms.TextBox textBox1;
        private System.Windows.Forms.Panel panel5;
        private System.Windows.Forms.Button button1;
        private System.Windows.Forms.Button button_STOP;
        private System.Windows.Forms.Button button_PAUSE;
        private System.Windows.Forms.Button button_CONTINUE;
        private System.Windows.Forms.Button button_CONFIG;
        private System.Windows.Forms.Button button_ACQ_FILE;
        private System.Windows.Forms.Button button_CONFIG_FILE;
    }
}