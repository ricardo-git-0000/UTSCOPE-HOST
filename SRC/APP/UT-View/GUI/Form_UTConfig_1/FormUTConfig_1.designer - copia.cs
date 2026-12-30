namespace UTView.GUI
{
	partial class FormUTConfig_1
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
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormUTConfig_1));
			this.panel_Top = new System.Windows.Forms.Panel();
			this.panel_TabControl = new System.Windows.Forms.Panel();
			this.tabControl = new System.Windows.Forms.TabControl();
			this.tabPage_Pulser = new System.Windows.Forms.TabPage();
			this.tabPage_Acquisition = new System.Windows.Forms.TabPage();
			this.tabPage_UTProbe = new System.Windows.Forms.TabPage();
			this.tabPage_DSP = new System.Windows.Forms.TabPage();
			this.tabPage_HWGate = new System.Windows.Forms.TabPage();
			this.tabPage_TGC = new System.Windows.Forms.TabPage();
			this.tabPage_SWGate = new System.Windows.Forms.TabPage();
			this.statusStrip_MemorySize = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel_NAcquisitions = new System.Windows.Forms.ToolStripStatusLabel();
			this.statusStrip_DataNumber = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel1 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel2 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel3 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel4 = new System.Windows.Forms.ToolStripStatusLabel();
			this.colorDialog = new System.Windows.Forms.ColorDialog();
			this.groupBox_UTConfig = new System.Windows.Forms.GroupBox();
			this.panel_Top.SuspendLayout();
			this.panel_TabControl.SuspendLayout();
			this.tabControl.SuspendLayout();
			this.statusStrip_MemorySize.SuspendLayout();
			this.statusStrip_DataNumber.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel_Top
			// 
			this.panel_Top.Controls.Add(this.groupBox_UTConfig);
			this.panel_Top.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel_Top.Location = new System.Drawing.Point(0, 0);
			this.panel_Top.Name = "panel_Top";
			this.panel_Top.Size = new System.Drawing.Size(543, 180);
			this.panel_Top.TabIndex = 1;
			// 
			// panel_TabControl
			// 
			this.panel_TabControl.Controls.Add(this.tabControl);
			this.panel_TabControl.Dock = System.Windows.Forms.DockStyle.Fill;
			this.panel_TabControl.Location = new System.Drawing.Point(0, 180);
			this.panel_TabControl.Name = "panel_TabControl";
			this.panel_TabControl.Size = new System.Drawing.Size(543, 328);
			this.panel_TabControl.TabIndex = 4;
			// 
			// tabControl
			// 
			this.tabControl.Controls.Add(this.tabPage_Pulser);
			this.tabControl.Controls.Add(this.tabPage_Acquisition);
			this.tabControl.Controls.Add(this.tabPage_UTProbe);
			this.tabControl.Controls.Add(this.tabPage_DSP);
			this.tabControl.Controls.Add(this.tabPage_HWGate);
			this.tabControl.Controls.Add(this.tabPage_TGC);
			this.tabControl.Controls.Add(this.tabPage_SWGate);
			this.tabControl.Dock = System.Windows.Forms.DockStyle.Fill;
			this.tabControl.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.tabControl.Location = new System.Drawing.Point(0, 0);
			this.tabControl.Multiline = true;
			this.tabControl.Name = "tabControl";
			this.tabControl.SelectedIndex = 0;
			this.tabControl.Size = new System.Drawing.Size(543, 328);
			this.tabControl.SizeMode = System.Windows.Forms.TabSizeMode.FillToRight;
			this.tabControl.TabIndex = 1;
			this.tabControl.SelectedIndexChanged += new System.EventHandler(this.tabControl_SelectedIndexChanged);
			// 
			// tabPage_Pulser
			// 
			this.tabPage_Pulser.Location = new System.Drawing.Point(4, 25);
			this.tabPage_Pulser.Name = "tabPage_Pulser";
			this.tabPage_Pulser.Size = new System.Drawing.Size(535, 299);
			this.tabPage_Pulser.TabIndex = 1;
			this.tabPage_Pulser.Text = "Pulser";
			this.tabPage_Pulser.UseVisualStyleBackColor = true;
			// 
			// tabPage_Acquisition
			// 
			this.tabPage_Acquisition.Location = new System.Drawing.Point(4, 25);
			this.tabPage_Acquisition.Name = "tabPage_Acquisition";
			this.tabPage_Acquisition.Size = new System.Drawing.Size(535, 299);
			this.tabPage_Acquisition.TabIndex = 4;
			this.tabPage_Acquisition.Text = "Acquisition";
			this.tabPage_Acquisition.UseVisualStyleBackColor = true;
			// 
			// tabPage_UTProbe
			// 
			this.tabPage_UTProbe.BackColor = System.Drawing.Color.Transparent;
			this.tabPage_UTProbe.Location = new System.Drawing.Point(4, 25);
			this.tabPage_UTProbe.Name = "tabPage_UTProbe";
			this.tabPage_UTProbe.Size = new System.Drawing.Size(535, 299);
			this.tabPage_UTProbe.TabIndex = 6;
			this.tabPage_UTProbe.Text = "UT Probe";
			this.tabPage_UTProbe.UseVisualStyleBackColor = true;
			// 
			// tabPage_DSP
			// 
			this.tabPage_DSP.BackColor = System.Drawing.Color.Transparent;
			this.tabPage_DSP.ForeColor = System.Drawing.SystemColors.HotTrack;
			this.tabPage_DSP.Location = new System.Drawing.Point(4, 25);
			this.tabPage_DSP.Name = "tabPage_DSP";
			this.tabPage_DSP.Size = new System.Drawing.Size(535, 299);
			this.tabPage_DSP.TabIndex = 3;
			this.tabPage_DSP.Text = "DSP";
			this.tabPage_DSP.UseVisualStyleBackColor = true;
			// 
			// tabPage_HWGate
			// 
			this.tabPage_HWGate.BackColor = System.Drawing.SystemColors.Menu;
			this.tabPage_HWGate.Location = new System.Drawing.Point(4, 25);
			this.tabPage_HWGate.Name = "tabPage_HWGate";
			this.tabPage_HWGate.Size = new System.Drawing.Size(535, 299);
			this.tabPage_HWGate.TabIndex = 7;
			this.tabPage_HWGate.Text = "HW Gate";
			// 
			// tabPage_TGC
			// 
			this.tabPage_TGC.Location = new System.Drawing.Point(4, 25);
			this.tabPage_TGC.Name = "tabPage_TGC";
			this.tabPage_TGC.Size = new System.Drawing.Size(535, 299);
			this.tabPage_TGC.TabIndex = 5;
			this.tabPage_TGC.Text = "TGC";
			this.tabPage_TGC.UseVisualStyleBackColor = true;
			// 
			// tabPage_SWGate
			// 
			this.tabPage_SWGate.BackColor = System.Drawing.SystemColors.Menu;
			this.tabPage_SWGate.Location = new System.Drawing.Point(4, 25);
			this.tabPage_SWGate.Name = "tabPage_SWGate";
			this.tabPage_SWGate.Size = new System.Drawing.Size(535, 299);
			this.tabPage_SWGate.TabIndex = 8;
			this.tabPage_SWGate.Text = "SW Gate";
			// 
			// statusStrip_MemorySize
			// 
			this.statusStrip_MemorySize.Font = new System.Drawing.Font("Arial Narrow", 9F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.statusStrip_MemorySize.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_MemorySize.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_NAcquisitions});
			this.statusStrip_MemorySize.Location = new System.Drawing.Point(0, 478);
			this.statusStrip_MemorySize.Name = "statusStrip_MemorySize";
			this.statusStrip_MemorySize.Size = new System.Drawing.Size(543, 30);
			this.statusStrip_MemorySize.TabIndex = 5;
			this.statusStrip_MemorySize.Text = "statusStrip1";
			// 
			// toolStripStatusLabel_NAcquisitions
			// 
			this.toolStripStatusLabel_NAcquisitions.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_NAcquisitions.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_NAcquisitions.Name = "toolStripStatusLabel_NAcquisitions";
			this.toolStripStatusLabel_NAcquisitions.Size = new System.Drawing.Size(93, 24);
			this.toolStripStatusLabel_NAcquisitions.Text = "n_acquisitions";
			// 
			// statusStrip_DataNumber
			// 
			this.statusStrip_DataNumber.Font = new System.Drawing.Font("Arial Narrow", 9F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.statusStrip_DataNumber.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_DataNumber.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel1,
            this.toolStripStatusLabel2,
            this.toolStripStatusLabel3,
            this.toolStripStatusLabel4});
			this.statusStrip_DataNumber.Location = new System.Drawing.Point(0, 448);
			this.statusStrip_DataNumber.Name = "statusStrip_DataNumber";
			this.statusStrip_DataNumber.Size = new System.Drawing.Size(543, 30);
			this.statusStrip_DataNumber.TabIndex = 6;
			this.statusStrip_DataNumber.Text = "statusStrip1";
			// 
			// toolStripStatusLabel1
			// 
			this.toolStripStatusLabel1.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel1.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel1.Name = "toolStripStatusLabel1";
			this.toolStripStatusLabel1.Size = new System.Drawing.Size(93, 24);
			this.toolStripStatusLabel1.Text = "n_acquisitions";
			// 
			// toolStripStatusLabel2
			// 
			this.toolStripStatusLabel2.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel2.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel2.Name = "toolStripStatusLabel2";
			this.toolStripStatusLabel2.Size = new System.Drawing.Size(73, 24);
			this.toolStripStatusLabel2.Text = "n_focallaw";
			// 
			// toolStripStatusLabel3
			// 
			this.toolStripStatusLabel3.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel3.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel3.Name = "toolStripStatusLabel3";
			this.toolStripStatusLabel3.Size = new System.Drawing.Size(61, 24);
			this.toolStripStatusLabel3.Text = "n_ascan";
			// 
			// toolStripStatusLabel4
			// 
			this.toolStripStatusLabel4.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel4.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel4.Margin = new System.Windows.Forms.Padding(3, 3, 3, 2);
			this.toolStripStatusLabel4.Name = "toolStripStatusLabel4";
			this.toolStripStatusLabel4.Padding = new System.Windows.Forms.Padding(3, 0, 3, 0);
			this.toolStripStatusLabel4.Size = new System.Drawing.Size(80, 25);
			this.toolStripStatusLabel4.Text = "n_samples";
			// 
			// groupBox_UTConfig
			// 
			this.groupBox_UTConfig.Dock = System.Windows.Forms.DockStyle.Top;
			this.groupBox_UTConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_UTConfig.Location = new System.Drawing.Point(0, 0);
			this.groupBox_UTConfig.Name = "groupBox_UTConfig";
			this.groupBox_UTConfig.Padding = new System.Windows.Forms.Padding(0);
			this.groupBox_UTConfig.Size = new System.Drawing.Size(543, 174);
			this.groupBox_UTConfig.TabIndex = 3;
			this.groupBox_UTConfig.TabStop = false;
			this.groupBox_UTConfig.Text = "Ultrasound Config";
			// 
			// FormUTConfig_1
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(543, 508);
			this.Controls.Add(this.statusStrip_DataNumber);
			this.Controls.Add(this.statusStrip_MemorySize);
			this.Controls.Add(this.panel_TabControl);
			this.Controls.Add(this.panel_Top);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "FormUTConfig_1";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Acquisition Parameters Config";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormConfig_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormConfig_FormClosed);
			this.Shown += new System.EventHandler(this.FormConfig_Shown);
			this.panel_Top.ResumeLayout(false);
			this.panel_TabControl.ResumeLayout(false);
			this.tabControl.ResumeLayout(false);
			this.statusStrip_MemorySize.ResumeLayout(false);
			this.statusStrip_MemorySize.PerformLayout();
			this.statusStrip_DataNumber.ResumeLayout(false);
			this.statusStrip_DataNumber.PerformLayout();
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		#endregion
		private System.Windows.Forms.Panel panel_Top;
		private System.Windows.Forms.Panel panel_TabControl;
		private System.Windows.Forms.TabControl tabControl;
		private System.Windows.Forms.TabPage tabPage_Pulser;
		private System.Windows.Forms.StatusStrip statusStrip_MemorySize;
		private System.Windows.Forms.TabPage tabPage_DSP;
		private System.Windows.Forms.TabPage tabPage_Acquisition;
		private System.Windows.Forms.TabPage tabPage_TGC;
		private System.Windows.Forms.TabPage tabPage_UTProbe;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_NAcquisitions;
		private System.Windows.Forms.StatusStrip statusStrip_DataNumber;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel1;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel2;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel3;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel4;
		private System.Windows.Forms.TabPage tabPage_HWGate;
		private System.Windows.Forms.ColorDialog colorDialog;
		private System.Windows.Forms.TabPage tabPage_SWGate;
		private System.Windows.Forms.GroupBox groupBox_UTConfig;
	}
}