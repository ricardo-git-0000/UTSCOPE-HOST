namespace UTView.GUI
{
	partial class Form_SITAUServer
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
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_SITAUServer));
			this.panel1 = new System.Windows.Forms.Panel();
			this.button_Connect = new System.Windows.Forms.Button();
			this.label1 = new System.Windows.Forms.Label();
			this.textBox_ServerPort = new System.Windows.Forms.TextBox();
			this.timer = new System.Windows.Forms.Timer(this.components);
			this.splitContainer = new System.Windows.Forms.SplitContainer();
			this.richTextBox_SendLog = new System.Windows.Forms.RichTextBox();
			this.statusStrip_Send = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel_LabelSent = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_SentDataSize = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_SentData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabelSendBufferData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_SendBufferData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabelSendBufferLog = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_SendBufferLog = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabelRateSend = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_RateSend = new System.Windows.Forms.ToolStripStatusLabel();
			this.textBox_SendLog = new System.Windows.Forms.TextBox();
			this.richTextBox_ReceiveLog = new System.Windows.Forms.RichTextBox();
			this.textBox_ReceiveLog = new System.Windows.Forms.TextBox();
			this.statusStrip_Receive = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel_Receive = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_ReceivedDataSize = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_ReceivedData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabelReceiveBufferData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_ReceiveBufferData = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabelReceiveBufferLog = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_ReceiveBufferLog = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_LabetRateReceive = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel_RateReceive = new System.Windows.Forms.ToolStripStatusLabel();
			this.panel1.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.splitContainer)).BeginInit();
			this.splitContainer.Panel1.SuspendLayout();
			this.splitContainer.Panel2.SuspendLayout();
			this.splitContainer.SuspendLayout();
			this.statusStrip_Send.SuspendLayout();
			this.statusStrip_Receive.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel1
			// 
			this.panel1.Controls.Add(this.button_Connect);
			this.panel1.Controls.Add(this.label1);
			this.panel1.Controls.Add(this.textBox_ServerPort);
			this.panel1.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel1.Location = new System.Drawing.Point(0, 0);
			this.panel1.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel1.Name = "panel1";
			this.panel1.Size = new System.Drawing.Size(993, 46);
			this.panel1.TabIndex = 10;
			this.panel1.Paint += new System.Windows.Forms.PaintEventHandler(this.panel1_Paint);
			// 
			// button_Connect
			// 
			this.button_Connect.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_Connect.Location = new System.Drawing.Point(197, 8);
			this.button_Connect.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.button_Connect.Name = "button_Connect";
			this.button_Connect.Size = new System.Drawing.Size(117, 30);
			this.button_Connect.TabIndex = 12;
			this.button_Connect.Text = "Connect";
			this.button_Connect.UseVisualStyleBackColor = true;
			this.button_Connect.Click += new System.EventHandler(this.button_Connect_Click);
			// 
			// label1
			// 
			this.label1.AutoSize = true;
			this.label1.Location = new System.Drawing.Point(12, 15);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(65, 17);
			this.label1.TabIndex = 11;
			this.label1.Text = "TCP Port";
			// 
			// textBox_ServerPort
			// 
			this.textBox_ServerPort.Location = new System.Drawing.Point(83, 12);
			this.textBox_ServerPort.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_ServerPort.Name = "textBox_ServerPort";
			this.textBox_ServerPort.Size = new System.Drawing.Size(100, 22);
			this.textBox_ServerPort.TabIndex = 10;
			// 
			// timer
			// 
			this.timer.Enabled = true;
			this.timer.Tick += new System.EventHandler(this.timer_Tick);
			// 
			// splitContainer
			// 
			this.splitContainer.Dock = System.Windows.Forms.DockStyle.Fill;
			this.splitContainer.Location = new System.Drawing.Point(0, 46);
			this.splitContainer.Name = "splitContainer";
			this.splitContainer.Orientation = System.Windows.Forms.Orientation.Horizontal;
			// 
			// splitContainer.Panel1
			// 
			this.splitContainer.Panel1.Controls.Add(this.richTextBox_SendLog);
			this.splitContainer.Panel1.Controls.Add(this.statusStrip_Send);
			this.splitContainer.Panel1.Controls.Add(this.textBox_SendLog);
			// 
			// splitContainer.Panel2
			// 
			this.splitContainer.Panel2.Controls.Add(this.richTextBox_ReceiveLog);
			this.splitContainer.Panel2.Controls.Add(this.textBox_ReceiveLog);
			this.splitContainer.Panel2.Controls.Add(this.statusStrip_Receive);
			this.splitContainer.Size = new System.Drawing.Size(993, 427);
			this.splitContainer.SplitterDistance = 250;
			this.splitContainer.SplitterWidth = 8;
			this.splitContainer.TabIndex = 24;
			// 
			// richTextBox_SendLog
			// 
			this.richTextBox_SendLog.BackColor = System.Drawing.SystemColors.InactiveBorder;
			this.richTextBox_SendLog.Dock = System.Windows.Forms.DockStyle.Fill;
			this.richTextBox_SendLog.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.richTextBox_SendLog.Location = new System.Drawing.Point(0, 26);
			this.richTextBox_SendLog.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.richTextBox_SendLog.Name = "richTextBox_SendLog";
			this.richTextBox_SendLog.Size = new System.Drawing.Size(993, 191);
			this.richTextBox_SendLog.TabIndex = 30;
			this.richTextBox_SendLog.Text = "";
			// 
			// statusStrip_Send
			// 
			this.statusStrip_Send.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_Send.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_LabelSent,
            this.toolStripStatusLabel_SentDataSize,
            this.toolStripStatusLabel_SentData,
            this.toolStripStatusLabel_LabelSendBufferData,
            this.toolStripStatusLabel_SendBufferData,
            this.toolStripStatusLabel_LabelSendBufferLog,
            this.toolStripStatusLabel_SendBufferLog,
            this.toolStripStatusLabel_LabelRateSend,
            this.toolStripStatusLabel_RateSend});
			this.statusStrip_Send.Location = new System.Drawing.Point(0, 217);
			this.statusStrip_Send.Name = "statusStrip_Send";
			this.statusStrip_Send.Size = new System.Drawing.Size(993, 33);
			this.statusStrip_Send.TabIndex = 29;
			// 
			// toolStripStatusLabel_LabelSent
			// 
			this.toolStripStatusLabel_LabelSent.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelSent.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
			this.toolStripStatusLabel_LabelSent.Font = new System.Drawing.Font("Segoe UI", 10F, System.Drawing.FontStyle.Bold);
			this.toolStripStatusLabel_LabelSent.Name = "toolStripStatusLabel_LabelSent";
			this.toolStripStatusLabel_LabelSent.Size = new System.Drawing.Size(59, 27);
			this.toolStripStatusLabel_LabelSent.Text = "SEND";
			// 
			// toolStripStatusLabel_SentDataSize
			// 
			this.toolStripStatusLabel_SentDataSize.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_SentDataSize.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_SentDataSize.Name = "toolStripStatusLabel_SentDataSize";
			this.toolStripStatusLabel_SentDataSize.Size = new System.Drawing.Size(82, 27);
			this.toolStripStatusLabel_SentDataSize.Text = "888,88 MB";
			// 
			// toolStripStatusLabel_SentData
			// 
			this.toolStripStatusLabel_SentData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_SentData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_SentData.Name = "toolStripStatusLabel_SentData";
			this.toolStripStatusLabel_SentData.Size = new System.Drawing.Size(193, 27);
			this.toolStripStatusLabel_SentData.Text = "Frames(88888) Files(88888)";
			// 
			// toolStripStatusLabel_LabelSendBufferData
			// 
			this.toolStripStatusLabel_LabelSendBufferData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelSendBufferData.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabelSendBufferData.Font = new System.Drawing.Font("Segoe UI", 9F);
			this.toolStripStatusLabel_LabelSendBufferData.Name = "toolStripStatusLabel_LabelSendBufferData";
			this.toolStripStatusLabel_LabelSendBufferData.Size = new System.Drawing.Size(89, 27);
			this.toolStripStatusLabel_LabelSendBufferData.Text = "Buffer Data";
			// 
			// toolStripStatusLabel_SendBufferData
			// 
			this.toolStripStatusLabel_SendBufferData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_SendBufferData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_SendBufferData.Name = "toolStripStatusLabel_SendBufferData";
			this.toolStripStatusLabel_SendBufferData.Size = new System.Drawing.Size(61, 27);
			this.toolStripStatusLabel_SendBufferData.Text = "888888";
			// 
			// toolStripStatusLabel_LabelSendBufferLog
			// 
			this.toolStripStatusLabel_LabelSendBufferLog.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelSendBufferLog.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabelSendBufferLog.Font = new System.Drawing.Font("Segoe UI", 9F);
			this.toolStripStatusLabel_LabelSendBufferLog.Name = "toolStripStatusLabel_LabelSendBufferLog";
			this.toolStripStatusLabel_LabelSendBufferLog.Size = new System.Drawing.Size(82, 27);
			this.toolStripStatusLabel_LabelSendBufferLog.Text = "Buffer Log";
			// 
			// toolStripStatusLabel_SendBufferLog
			// 
			this.toolStripStatusLabel_SendBufferLog.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_SendBufferLog.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_SendBufferLog.Name = "toolStripStatusLabel_SendBufferLog";
			this.toolStripStatusLabel_SendBufferLog.Size = new System.Drawing.Size(61, 27);
			this.toolStripStatusLabel_SendBufferLog.Text = "888888";
			// 
			// toolStripStatusLabel_LabelRateSend
			// 
			this.toolStripStatusLabel_LabelRateSend.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelRateSend.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabelRateSend.Name = "toolStripStatusLabel_LabelRateSend";
			this.toolStripStatusLabel_LabelRateSend.Size = new System.Drawing.Size(43, 27);
			this.toolStripStatusLabel_LabelRateSend.Text = "Rate";
			// 
			// toolStripStatusLabel_RateSend
			// 
			this.toolStripStatusLabel_RateSend.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_RateSend.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_RateSend.Name = "toolStripStatusLabel_RateSend";
			this.toolStripStatusLabel_RateSend.Size = new System.Drawing.Size(75, 27);
			this.toolStripStatusLabel_RateSend.Text = "888 MB/s";
			// 
			// textBox_SendLog
			// 
			this.textBox_SendLog.BackColor = System.Drawing.SystemColors.InactiveCaption;
			this.textBox_SendLog.Dock = System.Windows.Forms.DockStyle.Top;
			this.textBox_SendLog.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_SendLog.Location = new System.Drawing.Point(0, 0);
			this.textBox_SendLog.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_SendLog.Name = "textBox_SendLog";
			this.textBox_SendLog.ReadOnly = true;
			this.textBox_SendLog.Size = new System.Drawing.Size(993, 26);
			this.textBox_SendLog.TabIndex = 27;
			this.textBox_SendLog.Text = "SITAU Server Send Log";
			this.textBox_SendLog.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// richTextBox_ReceiveLog
			// 
			this.richTextBox_ReceiveLog.BackColor = System.Drawing.SystemColors.InactiveBorder;
			this.richTextBox_ReceiveLog.Dock = System.Windows.Forms.DockStyle.Fill;
			this.richTextBox_ReceiveLog.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.richTextBox_ReceiveLog.Location = new System.Drawing.Point(0, 26);
			this.richTextBox_ReceiveLog.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.richTextBox_ReceiveLog.Name = "richTextBox_ReceiveLog";
			this.richTextBox_ReceiveLog.Size = new System.Drawing.Size(993, 110);
			this.richTextBox_ReceiveLog.TabIndex = 29;
			this.richTextBox_ReceiveLog.Text = "";
			// 
			// textBox_ReceiveLog
			// 
			this.textBox_ReceiveLog.BackColor = System.Drawing.SystemColors.InactiveCaption;
			this.textBox_ReceiveLog.Dock = System.Windows.Forms.DockStyle.Top;
			this.textBox_ReceiveLog.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_ReceiveLog.Location = new System.Drawing.Point(0, 0);
			this.textBox_ReceiveLog.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_ReceiveLog.Name = "textBox_ReceiveLog";
			this.textBox_ReceiveLog.ReadOnly = true;
			this.textBox_ReceiveLog.Size = new System.Drawing.Size(993, 26);
			this.textBox_ReceiveLog.TabIndex = 28;
			this.textBox_ReceiveLog.Text = "SITAU Server Receive Log";
			this.textBox_ReceiveLog.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// statusStrip_Receive
			// 
			this.statusStrip_Receive.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_Receive.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_Receive,
            this.toolStripStatusLabel_ReceivedDataSize,
            this.toolStripStatusLabel_ReceivedData,
            this.toolStripStatusLabel_LabelReceiveBufferData,
            this.toolStripStatusLabel_ReceiveBufferData,
            this.toolStripStatusLabel_LabelReceiveBufferLog,
            this.toolStripStatusLabel_ReceiveBufferLog,
            this.toolStripStatusLabel_LabetRateReceive,
            this.toolStripStatusLabel_RateReceive});
			this.statusStrip_Receive.Location = new System.Drawing.Point(0, 136);
			this.statusStrip_Receive.Name = "statusStrip_Receive";
			this.statusStrip_Receive.Size = new System.Drawing.Size(993, 33);
			this.statusStrip_Receive.TabIndex = 16;
			// 
			// toolStripStatusLabel_Receive
			// 
			this.toolStripStatusLabel_Receive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_Receive.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
			this.toolStripStatusLabel_Receive.Font = new System.Drawing.Font("Segoe UI", 10F, System.Drawing.FontStyle.Bold);
			this.toolStripStatusLabel_Receive.Name = "toolStripStatusLabel_Receive";
			this.toolStripStatusLabel_Receive.Size = new System.Drawing.Size(79, 27);
			this.toolStripStatusLabel_Receive.Text = "RECEIVE";
			// 
			// toolStripStatusLabel_ReceivedDataSize
			// 
			this.toolStripStatusLabel_ReceivedDataSize.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_ReceivedDataSize.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_ReceivedDataSize.Name = "toolStripStatusLabel_ReceivedDataSize";
			this.toolStripStatusLabel_ReceivedDataSize.Size = new System.Drawing.Size(82, 27);
			this.toolStripStatusLabel_ReceivedDataSize.Text = "888,88 MB";
			// 
			// toolStripStatusLabel_ReceivedData
			// 
			this.toolStripStatusLabel_ReceivedData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_ReceivedData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_ReceivedData.Name = "toolStripStatusLabel_ReceivedData";
			this.toolStripStatusLabel_ReceivedData.Size = new System.Drawing.Size(53, 27);
			this.toolStripStatusLabel_ReceivedData.Text = "88888";
			// 
			// toolStripStatusLabel_LabelReceiveBufferData
			// 
			this.toolStripStatusLabel_LabelReceiveBufferData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelReceiveBufferData.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabelReceiveBufferData.Font = new System.Drawing.Font("Segoe UI", 9F);
			this.toolStripStatusLabel_LabelReceiveBufferData.Name = "toolStripStatusLabel_LabelReceiveBufferData";
			this.toolStripStatusLabel_LabelReceiveBufferData.Size = new System.Drawing.Size(89, 27);
			this.toolStripStatusLabel_LabelReceiveBufferData.Text = "Buffer Data";
			// 
			// toolStripStatusLabel_ReceiveBufferData
			// 
			this.toolStripStatusLabel_ReceiveBufferData.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_ReceiveBufferData.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_ReceiveBufferData.Name = "toolStripStatusLabel_ReceiveBufferData";
			this.toolStripStatusLabel_ReceiveBufferData.Size = new System.Drawing.Size(61, 27);
			this.toolStripStatusLabel_ReceiveBufferData.Text = "888888";
			// 
			// toolStripStatusLabel_LabelReceiveBufferLog
			// 
			this.toolStripStatusLabel_LabelReceiveBufferLog.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabelReceiveBufferLog.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabelReceiveBufferLog.Font = new System.Drawing.Font("Segoe UI", 9F);
			this.toolStripStatusLabel_LabelReceiveBufferLog.Name = "toolStripStatusLabel_LabelReceiveBufferLog";
			this.toolStripStatusLabel_LabelReceiveBufferLog.Size = new System.Drawing.Size(82, 27);
			this.toolStripStatusLabel_LabelReceiveBufferLog.Text = "Buffer Log";
			// 
			// toolStripStatusLabel_ReceiveBufferLog
			// 
			this.toolStripStatusLabel_ReceiveBufferLog.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_ReceiveBufferLog.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_ReceiveBufferLog.Name = "toolStripStatusLabel_ReceiveBufferLog";
			this.toolStripStatusLabel_ReceiveBufferLog.Size = new System.Drawing.Size(61, 27);
			this.toolStripStatusLabel_ReceiveBufferLog.Text = "888888";
			// 
			// toolStripStatusLabel_LabetRateReceive
			// 
			this.toolStripStatusLabel_LabetRateReceive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_LabetRateReceive.BorderStyle = System.Windows.Forms.Border3DStyle.RaisedOuter;
			this.toolStripStatusLabel_LabetRateReceive.Name = "toolStripStatusLabel_LabetRateReceive";
			this.toolStripStatusLabel_LabetRateReceive.Size = new System.Drawing.Size(43, 27);
			this.toolStripStatusLabel_LabetRateReceive.Text = "Rate";
			// 
			// toolStripStatusLabel_RateReceive
			// 
			this.toolStripStatusLabel_RateReceive.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_RateReceive.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_RateReceive.Name = "toolStripStatusLabel_RateReceive";
			this.toolStripStatusLabel_RateReceive.Size = new System.Drawing.Size(75, 27);
			this.toolStripStatusLabel_RateReceive.Text = "888 MB/s";
			// 
			// Form_SITAUServer
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(993, 473);
			this.Controls.Add(this.splitContainer);
			this.Controls.Add(this.panel1);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.Name = "Form_SITAUServer";
			this.Text = "SITAU Server";
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_SITAUServer_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_SITAUServer_FormClosed);
			this.Shown += new System.EventHandler(this.Form_SITAUServer_Shown);
			this.panel1.ResumeLayout(false);
			this.panel1.PerformLayout();
			this.splitContainer.Panel1.ResumeLayout(false);
			this.splitContainer.Panel1.PerformLayout();
			this.splitContainer.Panel2.ResumeLayout(false);
			this.splitContainer.Panel2.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.splitContainer)).EndInit();
			this.splitContainer.ResumeLayout(false);
			this.statusStrip_Send.ResumeLayout(false);
			this.statusStrip_Send.PerformLayout();
			this.statusStrip_Receive.ResumeLayout(false);
			this.statusStrip_Receive.PerformLayout();
			this.ResumeLayout(false);

		}

		#endregion

		private System.Windows.Forms.Panel panel1;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TextBox textBox_ServerPort;
		private System.Windows.Forms.Button button_Connect;
		private System.Windows.Forms.Timer timer;
		private System.Windows.Forms.SplitContainer splitContainer;
		private System.Windows.Forms.StatusStrip statusStrip_Send;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelSent;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SentDataSize;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelSendBufferData;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SendBufferData;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelSendBufferLog;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SendBufferLog;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelRateSend;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateSend;
		private System.Windows.Forms.TextBox textBox_SendLog;
		private System.Windows.Forms.RichTextBox richTextBox_ReceiveLog;
		private System.Windows.Forms.TextBox textBox_ReceiveLog;
		private System.Windows.Forms.StatusStrip statusStrip_Receive;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Receive;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceivedDataSize;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelReceiveBufferData;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceiveBufferData;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabelReceiveBufferLog;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceiveBufferLog;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_LabetRateReceive;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_RateReceive;
		private System.Windows.Forms.RichTextBox richTextBox_SendLog;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_SentData;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_ReceivedData;
	}
}