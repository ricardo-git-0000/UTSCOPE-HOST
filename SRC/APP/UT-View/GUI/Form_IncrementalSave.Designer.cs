namespace UTView.GUI
{
	partial class FormIncrementalSave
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormIncrementalSave));
            this.textBox_FileName = new System.Windows.Forms.TextBox();
            this.label_FileName = new System.Windows.Forms.Label();
            this.panel_B = new System.Windows.Forms.Panel();
            this.checkBox_Time = new System.Windows.Forms.CheckBox();
            this.checkBox_Date = new System.Windows.Forms.CheckBox();
            this.numericUpDown_IndexAcq = new System.Windows.Forms.NumericUpDown();
            this.label_IndexAcq = new System.Windows.Forms.Label();
            this.panel_BL = new System.Windows.Forms.Panel();
            this.toolStrip = new System.Windows.Forms.ToolStrip();
            this.toolStripButton_SaveAcquisition = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
            this.label_Path = new System.Windows.Forms.Label();
            this.textBox_Path = new System.Windows.Forms.TextBox();
            this.folderBrowserDialog = new System.Windows.Forms.FolderBrowserDialog();
            this.textBox_FullFileName = new System.Windows.Forms.TextBox();
            this.panel_B.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexAcq)).BeginInit();
            this.panel_BL.SuspendLayout();
            this.toolStrip.SuspendLayout();
            this.SuspendLayout();
            // 
            // textBox_FileName
            // 
            this.textBox_FileName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10.2F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_FileName.Location = new System.Drawing.Point(117, 38);
            this.textBox_FileName.Name = "textBox_FileName";
            this.textBox_FileName.Size = new System.Drawing.Size(720, 27);
            this.textBox_FileName.TabIndex = 0;
            this.textBox_FileName.Text = "Acquisition";
            this.textBox_FileName.TextChanged += new System.EventHandler(this.UpdateFileNameEvent);
            // 
            // label_FileName
            // 
            this.label_FileName.AutoSize = true;
            this.label_FileName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10.2F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_FileName.Location = new System.Drawing.Point(9, 41);
            this.label_FileName.Name = "label_FileName";
            this.label_FileName.Size = new System.Drawing.Size(94, 20);
            this.label_FileName.TabIndex = 9;
            this.label_FileName.Text = "File Name";
            // 
            // panel_B
            // 
            this.panel_B.Controls.Add(this.checkBox_Time);
            this.panel_B.Controls.Add(this.checkBox_Date);
            this.panel_B.Controls.Add(this.numericUpDown_IndexAcq);
            this.panel_B.Controls.Add(this.label_IndexAcq);
            this.panel_B.Controls.Add(this.panel_BL);
            this.panel_B.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_B.Location = new System.Drawing.Point(0, 0);
            this.panel_B.Name = "panel_B";
            this.panel_B.Size = new System.Drawing.Size(848, 32);
            this.panel_B.TabIndex = 14;
            // 
            // checkBox_Time
            // 
            this.checkBox_Time.AutoSize = true;
            this.checkBox_Time.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.checkBox_Time.Location = new System.Drawing.Point(171, 6);
            this.checkBox_Time.Name = "checkBox_Time";
            this.checkBox_Time.Size = new System.Drawing.Size(61, 21);
            this.checkBox_Time.TabIndex = 28;
            this.checkBox_Time.Text = "Time";
            this.checkBox_Time.UseVisualStyleBackColor = true;
            this.checkBox_Time.CheckedChanged += new System.EventHandler(this.UpdateFileNameEvent);
            // 
            // checkBox_Date
            // 
            this.checkBox_Date.AutoSize = true;
            this.checkBox_Date.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.checkBox_Date.Location = new System.Drawing.Point(95, 6);
            this.checkBox_Date.Name = "checkBox_Date";
            this.checkBox_Date.Size = new System.Drawing.Size(60, 21);
            this.checkBox_Date.TabIndex = 29;
            this.checkBox_Date.Text = "Date";
            this.checkBox_Date.UseVisualStyleBackColor = true;
            this.checkBox_Date.CheckedChanged += new System.EventHandler(this.UpdateFileNameEvent);
            // 
            // numericUpDown_IndexAcq
            // 
            this.numericUpDown_IndexAcq.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_IndexAcq.Location = new System.Drawing.Point(778, 5);
            this.numericUpDown_IndexAcq.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexAcq.Name = "numericUpDown_IndexAcq";
            this.numericUpDown_IndexAcq.Size = new System.Drawing.Size(62, 22);
            this.numericUpDown_IndexAcq.TabIndex = 27;
            this.numericUpDown_IndexAcq.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.numericUpDown_IndexAcq.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexAcq.ValueChanged += new System.EventHandler(this.UpdateFileNameEvent);
            // 
            // label_IndexAcq
            // 
            this.label_IndexAcq.AutoSize = true;
            this.label_IndexAcq.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_IndexAcq.Location = new System.Drawing.Point(659, 7);
            this.label_IndexAcq.Name = "label_IndexAcq";
            this.label_IndexAcq.Size = new System.Drawing.Size(113, 17);
            this.label_IndexAcq.TabIndex = 26;
            this.label_IndexAcq.Text = "Acquisition Index";
            // 
            // panel_BL
            // 
            this.panel_BL.Controls.Add(this.toolStrip);
            this.panel_BL.Dock = System.Windows.Forms.DockStyle.Left;
            this.panel_BL.Location = new System.Drawing.Point(0, 0);
            this.panel_BL.Name = "panel_BL";
            this.panel_BL.Size = new System.Drawing.Size(68, 32);
            this.panel_BL.TabIndex = 14;
            // 
            // toolStrip
            // 
            this.toolStrip.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.toolStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripButton_SaveAcquisition,
            this.toolStripSeparator1});
            this.toolStrip.Location = new System.Drawing.Point(0, 0);
            this.toolStrip.Name = "toolStrip";
            this.toolStrip.Size = new System.Drawing.Size(68, 27);
            this.toolStrip.TabIndex = 14;
            this.toolStrip.Text = "toolStrip1";
            // 
            // toolStripButton_SaveAcquisition
            // 
            this.toolStripButton_SaveAcquisition.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_SaveAcquisition.Image = global::UTView.Properties.Resources.floppy2_16;
            this.toolStripButton_SaveAcquisition.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_SaveAcquisition.Name = "toolStripButton_SaveAcquisition";
            this.toolStripButton_SaveAcquisition.Size = new System.Drawing.Size(29, 24);
            this.toolStripButton_SaveAcquisition.Text = "toolStripButton1";
            this.toolStripButton_SaveAcquisition.Click += new System.EventHandler(this.toolStripButton_SaveAcquisition_Click);
            // 
            // toolStripSeparator1
            // 
            this.toolStripSeparator1.Name = "toolStripSeparator1";
            this.toolStripSeparator1.Size = new System.Drawing.Size(6, 27);
            // 
            // label_Path
            // 
            this.label_Path.AutoSize = true;
            this.label_Path.Font = new System.Drawing.Font("Microsoft Sans Serif", 10.2F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_Path.Location = new System.Drawing.Point(9, 105);
            this.label_Path.Name = "label_Path";
            this.label_Path.Size = new System.Drawing.Size(84, 20);
            this.label_Path.TabIndex = 32;
            this.label_Path.Text = "File Path";
            // 
            // textBox_Path
            // 
            this.textBox_Path.Font = new System.Drawing.Font("Microsoft Sans Serif", 10.2F, System.Drawing.FontStyle.Italic, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Path.Location = new System.Drawing.Point(117, 102);
            this.textBox_Path.Name = "textBox_Path";
            this.textBox_Path.ReadOnly = true;
            this.textBox_Path.Size = new System.Drawing.Size(720, 27);
            this.textBox_Path.TabIndex = 31;
            this.textBox_Path.Click += new System.EventHandler(this.textBox_Path_Click);
            // 
            // textBox_FullFileName
            // 
            this.textBox_FullFileName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10.2F, System.Drawing.FontStyle.Italic, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_FullFileName.Location = new System.Drawing.Point(117, 66);
            this.textBox_FullFileName.Name = "textBox_FullFileName";
            this.textBox_FullFileName.ReadOnly = true;
            this.textBox_FullFileName.Size = new System.Drawing.Size(720, 27);
            this.textBox_FullFileName.TabIndex = 33;
            // 
            // FormIncrementalSave
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(848, 135);
            this.Controls.Add(this.textBox_FullFileName);
            this.Controls.Add(this.label_Path);
            this.Controls.Add(this.textBox_Path);
            this.Controls.Add(this.panel_B);
            this.Controls.Add(this.label_FileName);
            this.Controls.Add(this.textBox_FileName);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Name = "FormIncrementalSave";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
            this.Text = "Incremental Save";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormIncrementalSave_FormClosing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormIncrementalSave_FormClosed);
            this.VisibleChanged += new System.EventHandler(this.FormIncrementalSave_VisibleChanged);
            this.panel_B.ResumeLayout(false);
            this.panel_B.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexAcq)).EndInit();
            this.panel_BL.ResumeLayout(false);
            this.panel_BL.PerformLayout();
            this.toolStrip.ResumeLayout(false);
            this.toolStrip.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

		}

		#endregion

		private System.Windows.Forms.TextBox textBox_FileName;
		private System.Windows.Forms.Label label_FileName;
		private System.Windows.Forms.Panel panel_B;
		private System.Windows.Forms.Panel panel_BL;
		private System.Windows.Forms.ToolStrip toolStrip;
		private System.Windows.Forms.ToolStripButton toolStripButton_SaveAcquisition;
		private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
        private System.Windows.Forms.Label label_Path;
        private System.Windows.Forms.TextBox textBox_Path;
        private System.Windows.Forms.FolderBrowserDialog folderBrowserDialog;
        private System.Windows.Forms.TextBox textBox_FullFileName;
        private System.Windows.Forms.CheckBox checkBox_Time;
        private System.Windows.Forms.CheckBox checkBox_Date;
        private System.Windows.Forms.NumericUpDown numericUpDown_IndexAcq;
        private System.Windows.Forms.Label label_IndexAcq;
    }
}