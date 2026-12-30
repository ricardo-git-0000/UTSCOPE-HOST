namespace UTGraph
{
	partial class FormHistogram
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
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle1 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle2 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle3 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle4 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataGridViewCellStyle dataGridViewCellStyle5 = new System.Windows.Forms.DataGridViewCellStyle();
			System.Windows.Forms.DataVisualization.Charting.ChartArea chartArea1 = new System.Windows.Forms.DataVisualization.Charting.ChartArea();
			System.Windows.Forms.DataVisualization.Charting.Legend legend1 = new System.Windows.Forms.DataVisualization.Charting.Legend();
			System.Windows.Forms.DataVisualization.Charting.Series series1 = new System.Windows.Forms.DataVisualization.Charting.Series();
			System.Windows.Forms.DataVisualization.Charting.DataPoint dataPoint1 = new System.Windows.Forms.DataVisualization.Charting.DataPoint(0D, 2D);
			System.Windows.Forms.DataVisualization.Charting.DataPoint dataPoint2 = new System.Windows.Forms.DataVisualization.Charting.DataPoint(4D, 1D);
			System.Windows.Forms.DataVisualization.Charting.DataPoint dataPoint3 = new System.Windows.Forms.DataVisualization.Charting.DataPoint(2D, 2D);
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormHistogram));
			this.backgroundWorker1 = new System.ComponentModel.BackgroundWorker();
			this.panel5 = new System.Windows.Forms.Panel();
			this.groupBox_Defects = new System.Windows.Forms.GroupBox();
			this.groupBox_DetectSetup = new System.Windows.Forms.GroupBox();
			this.dataGridView = new System.Windows.Forms.DataGridView();
			this.Id = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.NPoints = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.Area = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.MaxDistance = new System.Windows.Forms.DataGridViewTextBoxColumn();
			this.panel_Threshold = new System.Windows.Forms.Panel();
			this.label_Threshold = new System.Windows.Forms.Label();
			this.groupBox_DefectReference = new System.Windows.Forms.GroupBox();
			this.checkBox_EnableReference = new System.Windows.Forms.CheckBox();
			this.button_CopyReference = new System.Windows.Forms.Button();
			this.panel6 = new System.Windows.Forms.Panel();
			this.label12 = new System.Windows.Forms.Label();
			this.textBox_RefStdDev = new System.Windows.Forms.TextBox();
			this.radioButton_RefMin = new System.Windows.Forms.RadioButton();
			this.label11 = new System.Windows.Forms.Label();
			this.textBox_RefMin = new System.Windows.Forms.TextBox();
			this.radioButton_RefMedian = new System.Windows.Forms.RadioButton();
			this.radioButton_RefMax = new System.Windows.Forms.RadioButton();
			this.radioButton_RefMean = new System.Windows.Forms.RadioButton();
			this.radioButton_RefMode = new System.Windows.Forms.RadioButton();
			this.label7 = new System.Windows.Forms.Label();
			this.label8 = new System.Windows.Forms.Label();
			this.label9 = new System.Windows.Forms.Label();
			this.label10 = new System.Windows.Forms.Label();
			this.textBox_RefMode = new System.Windows.Forms.TextBox();
			this.textBox_RefMedian = new System.Windows.Forms.TextBox();
			this.textBox_RefMean = new System.Windows.Forms.TextBox();
			this.textBox_RefMax = new System.Windows.Forms.TextBox();
			this.panel7 = new System.Windows.Forms.Panel();
			this.chart = new System.Windows.Forms.DataVisualization.Charting.Chart();
			this.button_NewPolygon = new System.Windows.Forms.Button();
			this.panel4 = new System.Windows.Forms.Panel();
			this.panel3 = new System.Windows.Forms.Panel();
			this.checkBox_MaxPalette = new System.Windows.Forms.CheckBox();
			this.radioButton_Median = new System.Windows.Forms.RadioButton();
			this.radioButton_Max = new System.Windows.Forms.RadioButton();
			this.radioButton_Mean = new System.Windows.Forms.RadioButton();
			this.radioButton_Mode = new System.Windows.Forms.RadioButton();
			this.label5 = new System.Windows.Forms.Label();
			this.label4 = new System.Windows.Forms.Label();
			this.label3 = new System.Windows.Forms.Label();
			this.label2 = new System.Windows.Forms.Label();
			this.textBox_Mode = new System.Windows.Forms.TextBox();
			this.textBox_Median = new System.Windows.Forms.TextBox();
			this.textBox_Mean = new System.Windows.Forms.TextBox();
			this.textBox_Max = new System.Windows.Forms.TextBox();
			this.panel2 = new System.Windows.Forms.Panel();
			this.checkBox_MinPalette = new System.Windows.Forms.CheckBox();
			this.label1 = new System.Windows.Forms.Label();
			this.textBox_Min = new System.Windows.Forms.TextBox();
			this.label6 = new System.Windows.Forms.Label();
			this.textBox_StdDev = new System.Windows.Forms.TextBox();
			this.panel5.SuspendLayout();
			this.groupBox_Defects.SuspendLayout();
			this.groupBox_DetectSetup.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.dataGridView)).BeginInit();
			this.panel_Threshold.SuspendLayout();
			this.groupBox_DefectReference.SuspendLayout();
			this.panel6.SuspendLayout();
			this.panel7.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.chart)).BeginInit();
			this.panel4.SuspendLayout();
			this.panel3.SuspendLayout();
			this.panel2.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel5
			// 
			this.panel5.Controls.Add(this.groupBox_Defects);
			this.panel5.Dock = System.Windows.Forms.DockStyle.Right;
			this.panel5.Location = new System.Drawing.Point(556, 0);
			this.panel5.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel5.Name = "panel5";
			this.panel5.Size = new System.Drawing.Size(559, 505);
			this.panel5.TabIndex = 26;
			// 
			// groupBox_Defects
			// 
			this.groupBox_Defects.Controls.Add(this.groupBox_DetectSetup);
			this.groupBox_Defects.Controls.Add(this.groupBox_DefectReference);
			this.groupBox_Defects.Dock = System.Windows.Forms.DockStyle.Fill;
			this.groupBox_Defects.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Defects.Location = new System.Drawing.Point(0, 0);
			this.groupBox_Defects.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.groupBox_Defects.Name = "groupBox_Defects";
			this.groupBox_Defects.Padding = new System.Windows.Forms.Padding(3, 9, 3, 2);
			this.groupBox_Defects.Size = new System.Drawing.Size(559, 505);
			this.groupBox_Defects.TabIndex = 15;
			this.groupBox_Defects.TabStop = false;
			this.groupBox_Defects.Text = "Defect Detection";
			// 
			// groupBox_DetectSetup
			// 
			this.groupBox_DetectSetup.Controls.Add(this.dataGridView);
			this.groupBox_DetectSetup.Controls.Add(this.panel_Threshold);
			this.groupBox_DetectSetup.Dock = System.Windows.Forms.DockStyle.Fill;
			this.groupBox_DetectSetup.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_DetectSetup.ForeColor = System.Drawing.SystemColors.Highlight;
			this.groupBox_DetectSetup.Location = new System.Drawing.Point(3, 188);
			this.groupBox_DetectSetup.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.groupBox_DetectSetup.Name = "groupBox_DetectSetup";
			this.groupBox_DetectSetup.Padding = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.groupBox_DetectSetup.Size = new System.Drawing.Size(553, 315);
			this.groupBox_DetectSetup.TabIndex = 18;
			this.groupBox_DetectSetup.TabStop = false;
			this.groupBox_DetectSetup.Text = "Detected Defects";
			// 
			// dataGridView
			// 
			this.dataGridView.AutoSizeColumnsMode = System.Windows.Forms.DataGridViewAutoSizeColumnsMode.Fill;
			dataGridViewCellStyle1.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			dataGridViewCellStyle1.BackColor = System.Drawing.SystemColors.Control;
			dataGridViewCellStyle1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			dataGridViewCellStyle1.ForeColor = System.Drawing.SystemColors.WindowText;
			dataGridViewCellStyle1.SelectionBackColor = System.Drawing.SystemColors.Highlight;
			dataGridViewCellStyle1.SelectionForeColor = System.Drawing.SystemColors.HighlightText;
			dataGridViewCellStyle1.WrapMode = System.Windows.Forms.DataGridViewTriState.True;
			this.dataGridView.ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
			this.dataGridView.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
			this.dataGridView.Columns.AddRange(new System.Windows.Forms.DataGridViewColumn[] {
            this.Id,
            this.NPoints,
            this.Area,
            this.MaxDistance});
			this.dataGridView.Dock = System.Windows.Forms.DockStyle.Fill;
			this.dataGridView.Location = new System.Drawing.Point(3, 53);
			this.dataGridView.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.dataGridView.Name = "dataGridView";
			this.dataGridView.RowHeadersWidth = 25;
			this.dataGridView.RowTemplate.Height = 24;
			this.dataGridView.Size = new System.Drawing.Size(547, 260);
			this.dataGridView.TabIndex = 21;
			this.dataGridView.SelectionChanged += new System.EventHandler(this.dataGridView_SelectionChanged);
			// 
			// Id
			// 
			dataGridViewCellStyle2.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.Id.DefaultCellStyle = dataGridViewCellStyle2;
			this.Id.FillWeight = 40F;
			this.Id.HeaderText = "Id";
			this.Id.MinimumWidth = 6;
			this.Id.Name = "Id";
			// 
			// NPoints
			// 
			dataGridViewCellStyle3.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.NPoints.DefaultCellStyle = dataGridViewCellStyle3;
			this.NPoints.HeaderText = "N. Points";
			this.NPoints.MinimumWidth = 6;
			this.NPoints.Name = "NPoints";
			// 
			// Area
			// 
			dataGridViewCellStyle4.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.Area.DefaultCellStyle = dataGridViewCellStyle4;
			this.Area.HeaderText = "Area";
			this.Area.MinimumWidth = 6;
			this.Area.Name = "Area";
			// 
			// MaxDistance
			// 
			dataGridViewCellStyle5.Alignment = System.Windows.Forms.DataGridViewContentAlignment.MiddleCenter;
			this.MaxDistance.DefaultCellStyle = dataGridViewCellStyle5;
			this.MaxDistance.HeaderText = "Max. Distance";
			this.MaxDistance.MinimumWidth = 6;
			this.MaxDistance.Name = "MaxDistance";
			// 
			// panel_Threshold
			// 
			this.panel_Threshold.Controls.Add(this.label_Threshold);
			this.panel_Threshold.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel_Threshold.Location = new System.Drawing.Point(3, 18);
			this.panel_Threshold.Name = "panel_Threshold";
			this.panel_Threshold.Size = new System.Drawing.Size(547, 35);
			this.panel_Threshold.TabIndex = 20;
			// 
			// label_Threshold
			// 
			this.label_Threshold.AutoSize = true;
			this.label_Threshold.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label_Threshold.Location = new System.Drawing.Point(3, 6);
			this.label_Threshold.Name = "label_Threshold";
			this.label_Threshold.Size = new System.Drawing.Size(81, 17);
			this.label_Threshold.TabIndex = 3;
			this.label_Threshold.Text = "Threshold";
			// 
			// groupBox_DefectReference
			// 
			this.groupBox_DefectReference.Controls.Add(this.checkBox_EnableReference);
			this.groupBox_DefectReference.Controls.Add(this.button_CopyReference);
			this.groupBox_DefectReference.Controls.Add(this.panel6);
			this.groupBox_DefectReference.Dock = System.Windows.Forms.DockStyle.Top;
			this.groupBox_DefectReference.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_DefectReference.ForeColor = System.Drawing.SystemColors.Highlight;
			this.groupBox_DefectReference.Location = new System.Drawing.Point(3, 28);
			this.groupBox_DefectReference.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.groupBox_DefectReference.Name = "groupBox_DefectReference";
			this.groupBox_DefectReference.Padding = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.groupBox_DefectReference.Size = new System.Drawing.Size(553, 160);
			this.groupBox_DefectReference.TabIndex = 14;
			this.groupBox_DefectReference.TabStop = false;
			this.groupBox_DefectReference.Text = "Reference";
			// 
			// checkBox_EnableReference
			// 
			this.checkBox_EnableReference.AutoSize = true;
			this.checkBox_EnableReference.Enabled = false;
			this.checkBox_EnableReference.ForeColor = System.Drawing.SystemColors.ControlText;
			this.checkBox_EnableReference.Location = new System.Drawing.Point(9, 62);
			this.checkBox_EnableReference.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.checkBox_EnableReference.Name = "checkBox_EnableReference";
			this.checkBox_EnableReference.Size = new System.Drawing.Size(160, 21);
			this.checkBox_EnableReference.TabIndex = 20;
			this.checkBox_EnableReference.Text = "Enable Reference";
			this.checkBox_EnableReference.UseVisualStyleBackColor = true;
			this.checkBox_EnableReference.CheckedChanged += new System.EventHandler(this.checkBox_EnableReference_CheckedChanged);
			// 
			// button_CopyReference
			// 
			this.button_CopyReference.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_CopyReference.ForeColor = System.Drawing.SystemColors.ControlText;
			this.button_CopyReference.Location = new System.Drawing.Point(7, 27);
			this.button_CopyReference.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.button_CopyReference.Name = "button_CopyReference";
			this.button_CopyReference.Size = new System.Drawing.Size(540, 30);
			this.button_CopyReference.TabIndex = 18;
			this.button_CopyReference.Text = "Copy Reference";
			this.button_CopyReference.UseVisualStyleBackColor = true;
			this.button_CopyReference.Click += new System.EventHandler(this.button_CopyReference_Click);
			// 
			// panel6
			// 
			this.panel6.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel6.Controls.Add(this.label12);
			this.panel6.Controls.Add(this.textBox_RefStdDev);
			this.panel6.Controls.Add(this.radioButton_RefMin);
			this.panel6.Controls.Add(this.label11);
			this.panel6.Controls.Add(this.textBox_RefMin);
			this.panel6.Controls.Add(this.radioButton_RefMedian);
			this.panel6.Controls.Add(this.radioButton_RefMax);
			this.panel6.Controls.Add(this.radioButton_RefMean);
			this.panel6.Controls.Add(this.radioButton_RefMode);
			this.panel6.Controls.Add(this.label7);
			this.panel6.Controls.Add(this.label8);
			this.panel6.Controls.Add(this.label9);
			this.panel6.Controls.Add(this.label10);
			this.panel6.Controls.Add(this.textBox_RefMode);
			this.panel6.Controls.Add(this.textBox_RefMedian);
			this.panel6.Controls.Add(this.textBox_RefMean);
			this.panel6.Controls.Add(this.textBox_RefMax);
			this.panel6.Location = new System.Drawing.Point(7, 89);
			this.panel6.Margin = new System.Windows.Forms.Padding(4);
			this.panel6.Name = "panel6";
			this.panel6.Size = new System.Drawing.Size(539, 61);
			this.panel6.TabIndex = 17;
			// 
			// label12
			// 
			this.label12.AutoSize = true;
			this.label12.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label12.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label12.Location = new System.Drawing.Point(5, 32);
			this.label12.Name = "label12";
			this.label12.Size = new System.Drawing.Size(88, 17);
			this.label12.TabIndex = 23;
			this.label12.Text = "St. Deviation";
			// 
			// textBox_RefStdDev
			// 
			this.textBox_RefStdDev.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefStdDev.ForeColor = System.Drawing.Color.Red;
			this.textBox_RefStdDev.Location = new System.Drawing.Point(99, 30);
			this.textBox_RefStdDev.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefStdDev.Name = "textBox_RefStdDev";
			this.textBox_RefStdDev.ReadOnly = true;
			this.textBox_RefStdDev.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefStdDev.TabIndex = 22;
			this.textBox_RefStdDev.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// radioButton_RefMin
			// 
			this.radioButton_RefMin.AutoSize = true;
			this.radioButton_RefMin.Enabled = false;
			this.radioButton_RefMin.Location = new System.Drawing.Point(76, 5);
			this.radioButton_RefMin.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_RefMin.Name = "radioButton_RefMin";
			this.radioButton_RefMin.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_RefMin.Size = new System.Drawing.Size(17, 16);
			this.radioButton_RefMin.TabIndex = 21;
			this.radioButton_RefMin.TabStop = true;
			this.radioButton_RefMin.UseVisualStyleBackColor = true;
			this.radioButton_RefMin.CheckedChanged += new System.EventHandler(this.radioButtonReference_Changed);
			// 
			// label11
			// 
			this.label11.AutoSize = true;
			this.label11.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label11.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label11.Location = new System.Drawing.Point(5, 5);
			this.label11.Name = "label11";
			this.label11.Size = new System.Drawing.Size(63, 17);
			this.label11.TabIndex = 20;
			this.label11.Text = "Minimum";
			// 
			// textBox_RefMin
			// 
			this.textBox_RefMin.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefMin.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_RefMin.Location = new System.Drawing.Point(99, 2);
			this.textBox_RefMin.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefMin.Name = "textBox_RefMin";
			this.textBox_RefMin.ReadOnly = true;
			this.textBox_RefMin.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefMin.TabIndex = 19;
			this.textBox_RefMin.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// radioButton_RefMedian
			// 
			this.radioButton_RefMedian.AutoSize = true;
			this.radioButton_RefMedian.Enabled = false;
			this.radioButton_RefMedian.Location = new System.Drawing.Point(423, 33);
			this.radioButton_RefMedian.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_RefMedian.Name = "radioButton_RefMedian";
			this.radioButton_RefMedian.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_RefMedian.Size = new System.Drawing.Size(17, 16);
			this.radioButton_RefMedian.TabIndex = 15;
			this.radioButton_RefMedian.TabStop = true;
			this.radioButton_RefMedian.UseVisualStyleBackColor = true;
			this.radioButton_RefMedian.CheckedChanged += new System.EventHandler(this.radioButtonReference_Changed);
			// 
			// radioButton_RefMax
			// 
			this.radioButton_RefMax.AutoSize = true;
			this.radioButton_RefMax.Enabled = false;
			this.radioButton_RefMax.Location = new System.Drawing.Point(261, 5);
			this.radioButton_RefMax.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_RefMax.Name = "radioButton_RefMax";
			this.radioButton_RefMax.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_RefMax.Size = new System.Drawing.Size(17, 16);
			this.radioButton_RefMax.TabIndex = 16;
			this.radioButton_RefMax.TabStop = true;
			this.radioButton_RefMax.UseVisualStyleBackColor = true;
			this.radioButton_RefMax.CheckedChanged += new System.EventHandler(this.radioButtonReference_Changed);
			// 
			// radioButton_RefMean
			// 
			this.radioButton_RefMean.AutoSize = true;
			this.radioButton_RefMean.Enabled = false;
			this.radioButton_RefMean.Location = new System.Drawing.Point(261, 33);
			this.radioButton_RefMean.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_RefMean.Name = "radioButton_RefMean";
			this.radioButton_RefMean.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_RefMean.Size = new System.Drawing.Size(17, 16);
			this.radioButton_RefMean.TabIndex = 17;
			this.radioButton_RefMean.TabStop = true;
			this.radioButton_RefMean.UseVisualStyleBackColor = true;
			this.radioButton_RefMean.CheckedChanged += new System.EventHandler(this.radioButtonReference_Changed);
			// 
			// radioButton_RefMode
			// 
			this.radioButton_RefMode.AutoSize = true;
			this.radioButton_RefMode.Checked = true;
			this.radioButton_RefMode.Enabled = false;
			this.radioButton_RefMode.Location = new System.Drawing.Point(423, 5);
			this.radioButton_RefMode.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_RefMode.Name = "radioButton_RefMode";
			this.radioButton_RefMode.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_RefMode.Size = new System.Drawing.Size(17, 16);
			this.radioButton_RefMode.TabIndex = 18;
			this.radioButton_RefMode.TabStop = true;
			this.radioButton_RefMode.UseVisualStyleBackColor = true;
			this.radioButton_RefMode.CheckedChanged += new System.EventHandler(this.radioButtonReference_Changed);
			// 
			// label7
			// 
			this.label7.AutoSize = true;
			this.label7.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label7.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label7.Location = new System.Drawing.Point(369, 5);
			this.label7.Name = "label7";
			this.label7.Size = new System.Drawing.Size(43, 17);
			this.label7.TabIndex = 11;
			this.label7.Text = "Mode";
			// 
			// label8
			// 
			this.label8.AutoSize = true;
			this.label8.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label8.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label8.Location = new System.Drawing.Point(369, 32);
			this.label8.Name = "label8";
			this.label8.Size = new System.Drawing.Size(54, 17);
			this.label8.TabIndex = 12;
			this.label8.Text = "Median";
			// 
			// label9
			// 
			this.label9.AutoSize = true;
			this.label9.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label9.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label9.Location = new System.Drawing.Point(195, 32);
			this.label9.Name = "label9";
			this.label9.Size = new System.Drawing.Size(43, 17);
			this.label9.TabIndex = 13;
			this.label9.Text = "Mean";
			// 
			// label10
			// 
			this.label10.AutoSize = true;
			this.label10.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label10.ForeColor = System.Drawing.SystemColors.ControlText;
			this.label10.Location = new System.Drawing.Point(195, 5);
			this.label10.Name = "label10";
			this.label10.Size = new System.Drawing.Size(66, 17);
			this.label10.TabIndex = 14;
			this.label10.Text = "Maximum";
			// 
			// textBox_RefMode
			// 
			this.textBox_RefMode.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefMode.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_RefMode.Location = new System.Drawing.Point(445, 2);
			this.textBox_RefMode.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefMode.Name = "textBox_RefMode";
			this.textBox_RefMode.ReadOnly = true;
			this.textBox_RefMode.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefMode.TabIndex = 7;
			this.textBox_RefMode.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_RefMedian
			// 
			this.textBox_RefMedian.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefMedian.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_RefMedian.Location = new System.Drawing.Point(445, 30);
			this.textBox_RefMedian.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefMedian.Name = "textBox_RefMedian";
			this.textBox_RefMedian.ReadOnly = true;
			this.textBox_RefMedian.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefMedian.TabIndex = 8;
			this.textBox_RefMedian.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_RefMean
			// 
			this.textBox_RefMean.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefMean.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_RefMean.Location = new System.Drawing.Point(284, 30);
			this.textBox_RefMean.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefMean.Name = "textBox_RefMean";
			this.textBox_RefMean.ReadOnly = true;
			this.textBox_RefMean.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefMean.TabIndex = 9;
			this.textBox_RefMean.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_RefMax
			// 
			this.textBox_RefMax.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_RefMax.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_RefMax.Location = new System.Drawing.Point(284, 2);
			this.textBox_RefMax.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_RefMax.Name = "textBox_RefMax";
			this.textBox_RefMax.ReadOnly = true;
			this.textBox_RefMax.Size = new System.Drawing.Size(80, 23);
			this.textBox_RefMax.TabIndex = 10;
			this.textBox_RefMax.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// panel7
			// 
			this.panel7.Controls.Add(this.chart);
			this.panel7.Controls.Add(this.button_NewPolygon);
			this.panel7.Controls.Add(this.panel4);
			this.panel7.Dock = System.Windows.Forms.DockStyle.Fill;
			this.panel7.Location = new System.Drawing.Point(0, 0);
			this.panel7.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel7.Name = "panel7";
			this.panel7.Size = new System.Drawing.Size(556, 505);
			this.panel7.TabIndex = 27;
			// 
			// chart
			// 
			chartArea1.Name = "ChartArea1";
			this.chart.ChartAreas.Add(chartArea1);
			this.chart.Dock = System.Windows.Forms.DockStyle.Fill;
			legend1.Name = "Legend1";
			this.chart.Legends.Add(legend1);
			this.chart.Location = new System.Drawing.Point(0, 36);
			this.chart.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.chart.Name = "chart";
			this.chart.PaletteCustomColors = new System.Drawing.Color[] {
        System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(128)))), ((int)(((byte)(128))))),
        System.Drawing.Color.Navy,
        System.Drawing.Color.FromArgb(((int)(((byte)(192)))), ((int)(((byte)(0)))), ((int)(((byte)(0)))))};
			series1.ChartArea = "ChartArea1";
			series1.IsXValueIndexed = true;
			series1.Legend = "Legend1";
			series1.Name = "Series1";
			series1.Points.Add(dataPoint1);
			series1.Points.Add(dataPoint2);
			series1.Points.Add(dataPoint3);
			this.chart.Series.Add(series1);
			this.chart.Size = new System.Drawing.Size(556, 366);
			this.chart.TabIndex = 23;
			this.chart.Text = "Histogram";
			// 
			// button_NewPolygon
			// 
			this.button_NewPolygon.Dock = System.Windows.Forms.DockStyle.Top;
			this.button_NewPolygon.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_NewPolygon.Location = new System.Drawing.Point(0, 0);
			this.button_NewPolygon.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.button_NewPolygon.Name = "button_NewPolygon";
			this.button_NewPolygon.Size = new System.Drawing.Size(556, 36);
			this.button_NewPolygon.TabIndex = 22;
			this.button_NewPolygon.Text = "New Image Polygon";
			this.button_NewPolygon.UseVisualStyleBackColor = true;
			this.button_NewPolygon.Click += new System.EventHandler(this.button_NewPolygon_Click);
			// 
			// panel4
			// 
			this.panel4.Controls.Add(this.panel3);
			this.panel4.Controls.Add(this.panel2);
			this.panel4.Controls.Add(this.label6);
			this.panel4.Controls.Add(this.textBox_StdDev);
			this.panel4.Dock = System.Windows.Forms.DockStyle.Bottom;
			this.panel4.Location = new System.Drawing.Point(0, 402);
			this.panel4.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel4.Name = "panel4";
			this.panel4.Size = new System.Drawing.Size(556, 103);
			this.panel4.TabIndex = 13;
			// 
			// panel3
			// 
			this.panel3.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel3.Controls.Add(this.checkBox_MaxPalette);
			this.panel3.Controls.Add(this.radioButton_Median);
			this.panel3.Controls.Add(this.radioButton_Max);
			this.panel3.Controls.Add(this.radioButton_Mean);
			this.panel3.Controls.Add(this.radioButton_Mode);
			this.panel3.Controls.Add(this.label5);
			this.panel3.Controls.Add(this.label4);
			this.panel3.Controls.Add(this.label3);
			this.panel3.Controls.Add(this.label2);
			this.panel3.Controls.Add(this.textBox_Mode);
			this.panel3.Controls.Add(this.textBox_Median);
			this.panel3.Controls.Add(this.textBox_Mean);
			this.panel3.Controls.Add(this.textBox_Max);
			this.panel3.Location = new System.Drawing.Point(200, 4);
			this.panel3.Margin = new System.Windows.Forms.Padding(4);
			this.panel3.Name = "panel3";
			this.panel3.Size = new System.Drawing.Size(349, 90);
			this.panel3.TabIndex = 13;
			// 
			// checkBox_MaxPalette
			// 
			this.checkBox_MaxPalette.AutoSize = true;
			this.checkBox_MaxPalette.ForeColor = System.Drawing.SystemColors.HotTrack;
			this.checkBox_MaxPalette.Location = new System.Drawing.Point(5, 2);
			this.checkBox_MaxPalette.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.checkBox_MaxPalette.Name = "checkBox_MaxPalette";
			this.checkBox_MaxPalette.Size = new System.Drawing.Size(160, 21);
			this.checkBox_MaxPalette.TabIndex = 19;
			this.checkBox_MaxPalette.Text = "Change Max. Palette";
			this.checkBox_MaxPalette.UseVisualStyleBackColor = true;
			this.checkBox_MaxPalette.CheckedChanged += new System.EventHandler(this.checkBox_MaxPalette_CheckedChanged);
			// 
			// radioButton_Median
			// 
			this.radioButton_Median.AutoSize = true;
			this.radioButton_Median.Enabled = false;
			this.radioButton_Median.Location = new System.Drawing.Point(233, 62);
			this.radioButton_Median.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_Median.Name = "radioButton_Median";
			this.radioButton_Median.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_Median.Size = new System.Drawing.Size(17, 16);
			this.radioButton_Median.TabIndex = 15;
			this.radioButton_Median.TabStop = true;
			this.radioButton_Median.UseVisualStyleBackColor = true;
			this.radioButton_Median.CheckedChanged += new System.EventHandler(this.PaletteMaxChange);
			// 
			// radioButton_Max
			// 
			this.radioButton_Max.AutoSize = true;
			this.radioButton_Max.Enabled = false;
			this.radioButton_Max.Location = new System.Drawing.Point(72, 33);
			this.radioButton_Max.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_Max.Name = "radioButton_Max";
			this.radioButton_Max.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_Max.Size = new System.Drawing.Size(17, 16);
			this.radioButton_Max.TabIndex = 16;
			this.radioButton_Max.TabStop = true;
			this.radioButton_Max.UseVisualStyleBackColor = true;
			this.radioButton_Max.CheckedChanged += new System.EventHandler(this.PaletteMaxChange);
			// 
			// radioButton_Mean
			// 
			this.radioButton_Mean.AutoSize = true;
			this.radioButton_Mean.Enabled = false;
			this.radioButton_Mean.Location = new System.Drawing.Point(72, 62);
			this.radioButton_Mean.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_Mean.Name = "radioButton_Mean";
			this.radioButton_Mean.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_Mean.Size = new System.Drawing.Size(17, 16);
			this.radioButton_Mean.TabIndex = 17;
			this.radioButton_Mean.TabStop = true;
			this.radioButton_Mean.UseVisualStyleBackColor = true;
			this.radioButton_Mean.CheckedChanged += new System.EventHandler(this.PaletteMaxChange);
			// 
			// radioButton_Mode
			// 
			this.radioButton_Mode.AutoSize = true;
			this.radioButton_Mode.Checked = true;
			this.radioButton_Mode.Enabled = false;
			this.radioButton_Mode.Location = new System.Drawing.Point(233, 33);
			this.radioButton_Mode.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.radioButton_Mode.Name = "radioButton_Mode";
			this.radioButton_Mode.RightToLeft = System.Windows.Forms.RightToLeft.Yes;
			this.radioButton_Mode.Size = new System.Drawing.Size(17, 16);
			this.radioButton_Mode.TabIndex = 18;
			this.radioButton_Mode.TabStop = true;
			this.radioButton_Mode.UseVisualStyleBackColor = true;
			this.radioButton_Mode.CheckedChanged += new System.EventHandler(this.PaletteMaxChange);
			// 
			// label5
			// 
			this.label5.AutoSize = true;
			this.label5.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label5.Location = new System.Drawing.Point(179, 32);
			this.label5.Name = "label5";
			this.label5.Size = new System.Drawing.Size(43, 17);
			this.label5.TabIndex = 11;
			this.label5.Text = "Mode";
			// 
			// label4
			// 
			this.label4.AutoSize = true;
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label4.Location = new System.Drawing.Point(179, 60);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(54, 17);
			this.label4.TabIndex = 12;
			this.label4.Text = "Median";
			// 
			// label3
			// 
			this.label3.AutoSize = true;
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label3.Location = new System.Drawing.Point(5, 60);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(43, 17);
			this.label3.TabIndex = 13;
			this.label3.Text = "Mean";
			// 
			// label2
			// 
			this.label2.AutoSize = true;
			this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label2.Location = new System.Drawing.Point(5, 33);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(66, 17);
			this.label2.TabIndex = 14;
			this.label2.Text = "Maximum";
			// 
			// textBox_Mode
			// 
			this.textBox_Mode.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Mode.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_Mode.Location = new System.Drawing.Point(255, 30);
			this.textBox_Mode.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_Mode.Name = "textBox_Mode";
			this.textBox_Mode.ReadOnly = true;
			this.textBox_Mode.Size = new System.Drawing.Size(80, 23);
			this.textBox_Mode.TabIndex = 7;
			this.textBox_Mode.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_Median
			// 
			this.textBox_Median.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Median.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_Median.Location = new System.Drawing.Point(255, 57);
			this.textBox_Median.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_Median.Name = "textBox_Median";
			this.textBox_Median.ReadOnly = true;
			this.textBox_Median.Size = new System.Drawing.Size(80, 23);
			this.textBox_Median.TabIndex = 8;
			this.textBox_Median.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_Mean
			// 
			this.textBox_Mean.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Mean.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_Mean.Location = new System.Drawing.Point(93, 57);
			this.textBox_Mean.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_Mean.Name = "textBox_Mean";
			this.textBox_Mean.ReadOnly = true;
			this.textBox_Mean.Size = new System.Drawing.Size(80, 23);
			this.textBox_Mean.TabIndex = 9;
			this.textBox_Mean.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// textBox_Max
			// 
			this.textBox_Max.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Max.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_Max.Location = new System.Drawing.Point(93, 30);
			this.textBox_Max.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_Max.Name = "textBox_Max";
			this.textBox_Max.ReadOnly = true;
			this.textBox_Max.Size = new System.Drawing.Size(80, 23);
			this.textBox_Max.TabIndex = 10;
			this.textBox_Max.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// panel2
			// 
			this.panel2.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel2.Controls.Add(this.checkBox_MinPalette);
			this.panel2.Controls.Add(this.label1);
			this.panel2.Controls.Add(this.textBox_Min);
			this.panel2.Location = new System.Drawing.Point(11, 4);
			this.panel2.Margin = new System.Windows.Forms.Padding(4);
			this.panel2.Name = "panel2";
			this.panel2.Size = new System.Drawing.Size(185, 61);
			this.panel2.TabIndex = 12;
			// 
			// checkBox_MinPalette
			// 
			this.checkBox_MinPalette.AutoSize = true;
			this.checkBox_MinPalette.ForeColor = System.Drawing.SystemColors.HotTrack;
			this.checkBox_MinPalette.Location = new System.Drawing.Point(5, 2);
			this.checkBox_MinPalette.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.checkBox_MinPalette.Name = "checkBox_MinPalette";
			this.checkBox_MinPalette.Size = new System.Drawing.Size(157, 21);
			this.checkBox_MinPalette.TabIndex = 11;
			this.checkBox_MinPalette.Text = "Change Min. Palette";
			this.checkBox_MinPalette.UseVisualStyleBackColor = true;
			this.checkBox_MinPalette.CheckedChanged += new System.EventHandler(this.checkBox_MinPalette_CheckedChanged);
			// 
			// label1
			// 
			this.label1.AutoSize = true;
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label1.Location = new System.Drawing.Point(5, 33);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(63, 17);
			this.label1.TabIndex = 10;
			this.label1.Text = "Minimum";
			// 
			// textBox_Min
			// 
			this.textBox_Min.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Min.ForeColor = System.Drawing.Color.FromArgb(((int)(((byte)(0)))), ((int)(((byte)(0)))), ((int)(((byte)(192)))));
			this.textBox_Min.Location = new System.Drawing.Point(99, 30);
			this.textBox_Min.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_Min.Name = "textBox_Min";
			this.textBox_Min.ReadOnly = true;
			this.textBox_Min.Size = new System.Drawing.Size(80, 23);
			this.textBox_Min.TabIndex = 9;
			this.textBox_Min.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// label6
			// 
			this.label6.AutoSize = true;
			this.label6.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label6.Location = new System.Drawing.Point(17, 71);
			this.label6.Name = "label6";
			this.label6.Size = new System.Drawing.Size(88, 17);
			this.label6.TabIndex = 11;
			this.label6.Text = "St. Deviation";
			// 
			// textBox_StdDev
			// 
			this.textBox_StdDev.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_StdDev.ForeColor = System.Drawing.Color.Red;
			this.textBox_StdDev.Location = new System.Drawing.Point(112, 69);
			this.textBox_StdDev.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.textBox_StdDev.Name = "textBox_StdDev";
			this.textBox_StdDev.ReadOnly = true;
			this.textBox_StdDev.Size = new System.Drawing.Size(80, 23);
			this.textBox_StdDev.TabIndex = 10;
			this.textBox_StdDev.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// FormHistogram
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(1115, 505);
			this.Controls.Add(this.panel7);
			this.Controls.Add(this.panel5);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.Name = "FormHistogram";
			this.Text = "Histogram";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_FormClosed);
			this.Load += new System.EventHandler(this.FormHistogram_Load);
			this.Shown += new System.EventHandler(this.Form_Shown);
			this.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.FormHistogram_KeyPress);
			this.panel5.ResumeLayout(false);
			this.groupBox_Defects.ResumeLayout(false);
			this.groupBox_DetectSetup.ResumeLayout(false);
			((System.ComponentModel.ISupportInitialize)(this.dataGridView)).EndInit();
			this.panel_Threshold.ResumeLayout(false);
			this.panel_Threshold.PerformLayout();
			this.groupBox_DefectReference.ResumeLayout(false);
			this.groupBox_DefectReference.PerformLayout();
			this.panel6.ResumeLayout(false);
			this.panel6.PerformLayout();
			this.panel7.ResumeLayout(false);
			((System.ComponentModel.ISupportInitialize)(this.chart)).EndInit();
			this.panel4.ResumeLayout(false);
			this.panel4.PerformLayout();
			this.panel3.ResumeLayout(false);
			this.panel3.PerformLayout();
			this.panel2.ResumeLayout(false);
			this.panel2.PerformLayout();
			this.ResumeLayout(false);

		}

		#endregion
		private System.ComponentModel.BackgroundWorker backgroundWorker1;
		private System.Windows.Forms.Panel panel5;
		private System.Windows.Forms.GroupBox groupBox_Defects;
		private System.Windows.Forms.GroupBox groupBox_DetectSetup;
		private System.Windows.Forms.GroupBox groupBox_DefectReference;
		private System.Windows.Forms.CheckBox checkBox_EnableReference;
		private System.Windows.Forms.Button button_CopyReference;
		private System.Windows.Forms.Panel panel6;
		private System.Windows.Forms.Label label12;
		private System.Windows.Forms.TextBox textBox_RefStdDev;
		private System.Windows.Forms.RadioButton radioButton_RefMin;
		private System.Windows.Forms.Label label11;
		private System.Windows.Forms.TextBox textBox_RefMin;
		private System.Windows.Forms.RadioButton radioButton_RefMedian;
		private System.Windows.Forms.RadioButton radioButton_RefMax;
		private System.Windows.Forms.RadioButton radioButton_RefMean;
		private System.Windows.Forms.RadioButton radioButton_RefMode;
		private System.Windows.Forms.Label label7;
		private System.Windows.Forms.Label label8;
		private System.Windows.Forms.Label label9;
		private System.Windows.Forms.Label label10;
		private System.Windows.Forms.TextBox textBox_RefMode;
		private System.Windows.Forms.TextBox textBox_RefMedian;
		private System.Windows.Forms.TextBox textBox_RefMean;
		private System.Windows.Forms.TextBox textBox_RefMax;
		private System.Windows.Forms.Panel panel7;
		private System.Windows.Forms.Panel panel4;
		private System.Windows.Forms.Panel panel3;
		private System.Windows.Forms.CheckBox checkBox_MaxPalette;
		private System.Windows.Forms.RadioButton radioButton_Median;
		private System.Windows.Forms.RadioButton radioButton_Max;
		private System.Windows.Forms.RadioButton radioButton_Mean;
		private System.Windows.Forms.RadioButton radioButton_Mode;
		private System.Windows.Forms.Label label5;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.TextBox textBox_Mode;
		private System.Windows.Forms.TextBox textBox_Median;
		private System.Windows.Forms.TextBox textBox_Mean;
		private System.Windows.Forms.TextBox textBox_Max;
		private System.Windows.Forms.Panel panel2;
		private System.Windows.Forms.CheckBox checkBox_MinPalette;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TextBox textBox_Min;
		private System.Windows.Forms.Label label6;
		private System.Windows.Forms.TextBox textBox_StdDev;
		private System.Windows.Forms.DataVisualization.Charting.Chart chart;
		private System.Windows.Forms.Button button_NewPolygon;
		private System.Windows.Forms.Panel panel_Threshold;
		private System.Windows.Forms.Label label_Threshold;
		private System.Windows.Forms.DataGridView dataGridView;
		private System.Windows.Forms.DataGridViewTextBoxColumn Id;
		private System.Windows.Forms.DataGridViewTextBoxColumn NPoints;
		private System.Windows.Forms.DataGridViewTextBoxColumn Area;
		private System.Windows.Forms.DataGridViewTextBoxColumn MaxDistance;
	}
}