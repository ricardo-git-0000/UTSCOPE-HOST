
namespace UTView.GUI
{
	partial class Form_SWGateScanMeasure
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
            System.Windows.Forms.DataVisualization.Charting.ChartArea chartArea1 = new System.Windows.Forms.DataVisualization.Charting.ChartArea();
            System.Windows.Forms.DataVisualization.Charting.Legend legend1 = new System.Windows.Forms.DataVisualization.Charting.Legend();
            System.Windows.Forms.DataVisualization.Charting.Series series1 = new System.Windows.Forms.DataVisualization.Charting.Series();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_SWGateScanMeasure));
            this.timer = new System.Windows.Forms.Timer(this.components);
            this.folderBrowserDialog = new System.Windows.Forms.FolderBrowserDialog();
            this.backgroundWorker1 = new System.ComponentModel.BackgroundWorker();
            this.panel1 = new System.Windows.Forms.Panel();
            this.groupBox_EMA = new System.Windows.Forms.GroupBox();
            this.checkBox_EMA = new System.Windows.Forms.CheckBox();
            this.numericUpDown_EMA = new System.Windows.Forms.NumericUpDown();
            this.checkBox_SMA = new System.Windows.Forms.CheckBox();
            this.numericUpDown_AVR = new System.Windows.Forms.NumericUpDown();
            this.pictureBox = new System.Windows.Forms.PictureBox();
            this.groupBox_Encoder = new System.Windows.Forms.GroupBox();
            this.radioButton_Enc1 = new System.Windows.Forms.RadioButton();
            this.radioButton_Enc0 = new System.Windows.Forms.RadioButton();
            this.button_ResetEncoder = new System.Windows.Forms.Button();
            this.textBox_EncoderValue = new System.Windows.Forms.TextBox();
            this.button_Save = new System.Windows.Forms.Button();
            this.textBox_Value = new System.Windows.Forms.TextBox();
            this.textBox_Average = new System.Windows.Forms.TextBox();
            this.textBox_Maximmum = new System.Windows.Forms.TextBox();
            this.textBox_Minimum = new System.Windows.Forms.TextBox();
            this.panel2 = new System.Windows.Forms.Panel();
            this.chart = new System.Windows.Forms.DataVisualization.Charting.Chart();
            this.panel4 = new System.Windows.Forms.Panel();
            this.label4 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.label1 = new System.Windows.Forms.Label();
            this.panel3 = new System.Windows.Forms.Panel();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.numericUpDown_IndexPipe = new System.Windows.Forms.NumericUpDown();
            this.label_indexPipe = new System.Windows.Forms.Label();
            this.textBox_PipeName = new System.Windows.Forms.TextBox();
            this.button_NewPipe = new System.Windows.Forms.Button();
            this.groupBox_PART = new System.Windows.Forms.GroupBox();
            this.numericUpDown_IndexPart = new System.Windows.Forms.NumericUpDown();
            this.label_PartIndex = new System.Windows.Forms.Label();
            this.textBox_PartName = new System.Windows.Forms.TextBox();
            this.button_NewPart = new System.Windows.Forms.Button();
            this.groupBox_LINE = new System.Windows.Forms.GroupBox();
            this.numericUpDown_IndexAcq = new System.Windows.Forms.NumericUpDown();
            this.radioButton_ELBOW = new System.Windows.Forms.RadioButton();
            this.label_IndexAcq = new System.Windows.Forms.Label();
            this.radioButton_STRAIGHT = new System.Windows.Forms.RadioButton();
            this.textBox_LineName = new System.Windows.Forms.TextBox();
            this.label_Path = new System.Windows.Forms.Label();
            this.textBox_Path = new System.Windows.Forms.TextBox();
            this.panel1.SuspendLayout();
            this.groupBox_EMA.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_EMA)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_AVR)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox)).BeginInit();
            this.groupBox_Encoder.SuspendLayout();
            this.panel2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.chart)).BeginInit();
            this.panel4.SuspendLayout();
            this.panel3.SuspendLayout();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexPipe)).BeginInit();
            this.groupBox_PART.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexPart)).BeginInit();
            this.groupBox_LINE.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexAcq)).BeginInit();
            this.SuspendLayout();
            // 
            // timer
            // 
            this.timer.Tick += new System.EventHandler(this.timer_Tick);
            // 
            // panel1
            // 
            this.panel1.Controls.Add(this.groupBox_EMA);
            this.panel1.Controls.Add(this.pictureBox);
            this.panel1.Controls.Add(this.groupBox_Encoder);
            this.panel1.Controls.Add(this.button_Save);
            this.panel1.Dock = System.Windows.Forms.DockStyle.Left;
            this.panel1.Location = new System.Drawing.Point(0, 0);
            this.panel1.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel1.Name = "panel1";
            this.panel1.Size = new System.Drawing.Size(219, 507);
            this.panel1.TabIndex = 23;
            // 
            // groupBox_EMA
            // 
            this.groupBox_EMA.Controls.Add(this.checkBox_EMA);
            this.groupBox_EMA.Controls.Add(this.numericUpDown_EMA);
            this.groupBox_EMA.Controls.Add(this.checkBox_SMA);
            this.groupBox_EMA.Controls.Add(this.numericUpDown_AVR);
            this.groupBox_EMA.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox_EMA.Location = new System.Drawing.Point(7, 310);
            this.groupBox_EMA.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_EMA.Name = "groupBox_EMA";
            this.groupBox_EMA.Padding = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_EMA.Size = new System.Drawing.Size(205, 102);
            this.groupBox_EMA.TabIndex = 34;
            this.groupBox_EMA.TabStop = false;
            this.groupBox_EMA.Text = "Filters";
            // 
            // checkBox_EMA
            // 
            this.checkBox_EMA.AutoSize = true;
            this.checkBox_EMA.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.checkBox_EMA.Location = new System.Drawing.Point(18, 30);
            this.checkBox_EMA.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_EMA.Name = "checkBox_EMA";
            this.checkBox_EMA.Size = new System.Drawing.Size(70, 24);
            this.checkBox_EMA.TabIndex = 34;
            this.checkBox_EMA.Text = "EMA";
            this.checkBox_EMA.UseVisualStyleBackColor = true;
            this.checkBox_EMA.CheckedChanged += new System.EventHandler(this.checkBox_EMA_CheckedChanged);
            // 
            // numericUpDown_EMA
            // 
            this.numericUpDown_EMA.DecimalPlaces = 2;
            this.numericUpDown_EMA.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_EMA.Increment = new decimal(new int[] {
            1,
            0,
            0,
            131072});
            this.numericUpDown_EMA.Location = new System.Drawing.Point(91, 29);
            this.numericUpDown_EMA.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_EMA.Maximum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_EMA.Name = "numericUpDown_EMA";
            this.numericUpDown_EMA.Size = new System.Drawing.Size(102, 26);
            this.numericUpDown_EMA.TabIndex = 32;
            this.numericUpDown_EMA.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_EMA.ValueChanged += new System.EventHandler(this.numericUpDown_EMA_ValueChanged);
            // 
            // checkBox_SMA
            // 
            this.checkBox_SMA.AutoSize = true;
            this.checkBox_SMA.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.checkBox_SMA.Location = new System.Drawing.Point(18, 64);
            this.checkBox_SMA.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_SMA.Name = "checkBox_SMA";
            this.checkBox_SMA.Size = new System.Drawing.Size(70, 24);
            this.checkBox_SMA.TabIndex = 35;
            this.checkBox_SMA.Text = "SMA";
            this.checkBox_SMA.UseVisualStyleBackColor = true;
            this.checkBox_SMA.CheckedChanged += new System.EventHandler(this.checkBox_SMA_CheckedChanged);
            // 
            // numericUpDown_AVR
            // 
            this.numericUpDown_AVR.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_AVR.Location = new System.Drawing.Point(91, 62);
            this.numericUpDown_AVR.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_AVR.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_AVR.Name = "numericUpDown_AVR";
            this.numericUpDown_AVR.Size = new System.Drawing.Size(102, 26);
            this.numericUpDown_AVR.TabIndex = 33;
            this.numericUpDown_AVR.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_AVR.ValueChanged += new System.EventHandler(this.numericUpDown_SMA_ValueChanged);
            // 
            // pictureBox
            // 
            this.pictureBox.Image = global::UTView.Properties.Resources.Logo_red70;
            this.pictureBox.Location = new System.Drawing.Point(7, 8);
            this.pictureBox.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.pictureBox.Name = "pictureBox";
            this.pictureBox.Size = new System.Drawing.Size(205, 124);
            this.pictureBox.SizeMode = System.Windows.Forms.PictureBoxSizeMode.StretchImage;
            this.pictureBox.TabIndex = 25;
            this.pictureBox.TabStop = false;
            // 
            // groupBox_Encoder
            // 
            this.groupBox_Encoder.Controls.Add(this.radioButton_Enc1);
            this.groupBox_Encoder.Controls.Add(this.radioButton_Enc0);
            this.groupBox_Encoder.Controls.Add(this.button_ResetEncoder);
            this.groupBox_Encoder.Controls.Add(this.textBox_EncoderValue);
            this.groupBox_Encoder.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox_Encoder.Location = new System.Drawing.Point(7, 139);
            this.groupBox_Encoder.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_Encoder.Name = "groupBox_Encoder";
            this.groupBox_Encoder.Padding = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_Encoder.Size = new System.Drawing.Size(205, 166);
            this.groupBox_Encoder.TabIndex = 2;
            this.groupBox_Encoder.TabStop = false;
            this.groupBox_Encoder.Text = "Encoder";
            // 
            // radioButton_Enc1
            // 
            this.radioButton_Enc1.AutoSize = true;
            this.radioButton_Enc1.Checked = true;
            this.radioButton_Enc1.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.radioButton_Enc1.Location = new System.Drawing.Point(122, 79);
            this.radioButton_Enc1.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.radioButton_Enc1.Name = "radioButton_Enc1";
            this.radioButton_Enc1.Size = new System.Drawing.Size(77, 24);
            this.radioButton_Enc1.TabIndex = 16;
            this.radioButton_Enc1.TabStop = true;
            this.radioButton_Enc1.Text = "Enc B";
            this.radioButton_Enc1.UseVisualStyleBackColor = true;
            this.radioButton_Enc1.CheckedChanged += new System.EventHandler(this.radioButton_Enc1_CheckedChanged);
            this.radioButton_Enc1.TextChanged += new System.EventHandler(this.radioButton_STRAIGHT_CheckedChanged);
            // 
            // radioButton_Enc0
            // 
            this.radioButton_Enc0.AutoSize = true;
            this.radioButton_Enc0.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.radioButton_Enc0.Location = new System.Drawing.Point(14, 79);
            this.radioButton_Enc0.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.radioButton_Enc0.Name = "radioButton_Enc0";
            this.radioButton_Enc0.Size = new System.Drawing.Size(77, 24);
            this.radioButton_Enc0.TabIndex = 16;
            this.radioButton_Enc0.Text = "Enc A";
            this.radioButton_Enc0.UseVisualStyleBackColor = true;
            this.radioButton_Enc0.CheckedChanged += new System.EventHandler(this.radioButton_Enc0_CheckedChanged);
            this.radioButton_Enc0.TextChanged += new System.EventHandler(this.radioButton_ELBO_CheckedChanged);
            // 
            // button_ResetEncoder
            // 
            this.button_ResetEncoder.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_ResetEncoder.Location = new System.Drawing.Point(14, 112);
            this.button_ResetEncoder.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.button_ResetEncoder.Name = "button_ResetEncoder";
            this.button_ResetEncoder.Size = new System.Drawing.Size(182, 45);
            this.button_ResetEncoder.TabIndex = 7;
            this.button_ResetEncoder.Text = "Reset Encoder";
            this.button_ResetEncoder.UseVisualStyleBackColor = true;
            this.button_ResetEncoder.Click += new System.EventHandler(this.button_ResetEncoder_Click);
            // 
            // textBox_EncoderValue
            // 
            this.textBox_EncoderValue.BackColor = System.Drawing.SystemColors.ActiveCaptionText;
            this.textBox_EncoderValue.Font = new System.Drawing.Font("Microsoft Sans Serif", 14F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_EncoderValue.ForeColor = System.Drawing.Color.White;
            this.textBox_EncoderValue.Location = new System.Drawing.Point(9, 30);
            this.textBox_EncoderValue.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_EncoderValue.Name = "textBox_EncoderValue";
            this.textBox_EncoderValue.ReadOnly = true;
            this.textBox_EncoderValue.Size = new System.Drawing.Size(186, 39);
            this.textBox_EncoderValue.TabIndex = 27;
            this.textBox_EncoderValue.Text = "8888 mm";
            this.textBox_EncoderValue.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // button_Save
            // 
            this.button_Save.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_Save.Image = global::UTView.Properties.Resources.floppy2_16;
            this.button_Save.ImageAlign = System.Drawing.ContentAlignment.TopCenter;
            this.button_Save.Location = new System.Drawing.Point(7, 422);
            this.button_Save.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.button_Save.Name = "button_Save";
            this.button_Save.Size = new System.Drawing.Size(205, 62);
            this.button_Save.TabIndex = 7;
            this.button_Save.Text = "Save";
            this.button_Save.TextAlign = System.Drawing.ContentAlignment.BottomCenter;
            this.button_Save.UseVisualStyleBackColor = true;
            this.button_Save.Click += new System.EventHandler(this.button_Save_Click);
            // 
            // textBox_Value
            // 
            this.textBox_Value.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_Value.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Value.Location = new System.Drawing.Point(76, 4);
            this.textBox_Value.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_Value.Name = "textBox_Value";
            this.textBox_Value.Size = new System.Drawing.Size(168, 35);
            this.textBox_Value.TabIndex = 2;
            this.textBox_Value.Text = "8888 mm";
            this.textBox_Value.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // textBox_Average
            // 
            this.textBox_Average.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_Average.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Average.Location = new System.Drawing.Point(777, 4);
            this.textBox_Average.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_Average.Name = "textBox_Average";
            this.textBox_Average.Size = new System.Drawing.Size(168, 35);
            this.textBox_Average.TabIndex = 3;
            this.textBox_Average.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // textBox_Maximmum
            // 
            this.textBox_Maximmum.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_Maximmum.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Maximmum.Location = new System.Drawing.Point(547, 4);
            this.textBox_Maximmum.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_Maximmum.Name = "textBox_Maximmum";
            this.textBox_Maximmum.Size = new System.Drawing.Size(168, 35);
            this.textBox_Maximmum.TabIndex = 4;
            this.textBox_Maximmum.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // textBox_Minimum
            // 
            this.textBox_Minimum.BackColor = System.Drawing.SystemColors.InactiveCaption;
            this.textBox_Minimum.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Minimum.Location = new System.Drawing.Point(309, 4);
            this.textBox_Minimum.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_Minimum.Name = "textBox_Minimum";
            this.textBox_Minimum.Size = new System.Drawing.Size(168, 35);
            this.textBox_Minimum.TabIndex = 5;
            this.textBox_Minimum.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            // 
            // panel2
            // 
            this.panel2.Controls.Add(this.chart);
            this.panel2.Controls.Add(this.panel4);
            this.panel2.Controls.Add(this.panel3);
            this.panel2.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel2.Location = new System.Drawing.Point(219, 0);
            this.panel2.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel2.Name = "panel2";
            this.panel2.Size = new System.Drawing.Size(1073, 507);
            this.panel2.TabIndex = 24;
            // 
            // chart
            // 
            chartArea1.AxisX.LineColor = System.Drawing.Color.Gray;
            chartArea1.Name = "ChartArea1";
            this.chart.ChartAreas.Add(chartArea1);
            this.chart.Dock = System.Windows.Forms.DockStyle.Fill;
            legend1.Name = "Legend1";
            this.chart.Legends.Add(legend1);
            this.chart.Location = new System.Drawing.Point(0, 46);
            this.chart.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.chart.Name = "chart";
            series1.ChartArea = "ChartArea1";
            series1.ChartType = System.Windows.Forms.DataVisualization.Charting.SeriesChartType.Line;
            series1.Legend = "Legend1";
            series1.Name = "Series1";
            this.chart.Series.Add(series1);
            this.chart.Size = new System.Drawing.Size(1073, 307);
            this.chart.TabIndex = 3;
            this.chart.Text = "chart1";
            // 
            // panel4
            // 
            this.panel4.Controls.Add(this.label4);
            this.panel4.Controls.Add(this.label3);
            this.panel4.Controls.Add(this.label2);
            this.panel4.Controls.Add(this.label1);
            this.panel4.Controls.Add(this.textBox_Minimum);
            this.panel4.Controls.Add(this.textBox_Maximmum);
            this.panel4.Controls.Add(this.textBox_Value);
            this.panel4.Controls.Add(this.textBox_Average);
            this.panel4.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel4.Location = new System.Drawing.Point(0, 0);
            this.panel4.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel4.Name = "panel4";
            this.panel4.Size = new System.Drawing.Size(1073, 46);
            this.panel4.TabIndex = 2;
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label4.Location = new System.Drawing.Point(7, 12);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(63, 25);
            this.label4.TabIndex = 26;
            this.label4.Text = "Value";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label3.Location = new System.Drawing.Point(722, 12);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(47, 25);
            this.label3.TabIndex = 26;
            this.label3.Text = "Avr.";
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label2.Location = new System.Drawing.Point(485, 12);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(55, 25);
            this.label2.TabIndex = 26;
            this.label2.Text = "Max.";
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label1.Location = new System.Drawing.Point(252, 12);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(49, 25);
            this.label1.TabIndex = 26;
            this.label1.Text = "Min.";
            // 
            // panel3
            // 
            this.panel3.Controls.Add(this.groupBox1);
            this.panel3.Controls.Add(this.groupBox_PART);
            this.panel3.Controls.Add(this.groupBox_LINE);
            this.panel3.Controls.Add(this.label_Path);
            this.panel3.Controls.Add(this.textBox_Path);
            this.panel3.Dock = System.Windows.Forms.DockStyle.Bottom;
            this.panel3.Location = new System.Drawing.Point(0, 353);
            this.panel3.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel3.Name = "panel3";
            this.panel3.Size = new System.Drawing.Size(1073, 154);
            this.panel3.TabIndex = 0;
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.numericUpDown_IndexPipe);
            this.groupBox1.Controls.Add(this.label_indexPipe);
            this.groupBox1.Controls.Add(this.textBox_PipeName);
            this.groupBox1.Controls.Add(this.button_NewPipe);
            this.groupBox1.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox1.Location = new System.Drawing.Point(3, 4);
            this.groupBox1.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Padding = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox1.Size = new System.Drawing.Size(360, 106);
            this.groupBox1.TabIndex = 29;
            this.groupBox1.TabStop = false;
            this.groupBox1.Text = "Pipeline";
            // 
            // numericUpDown_IndexPipe
            // 
            this.numericUpDown_IndexPipe.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_IndexPipe.Location = new System.Drawing.Point(73, 71);
            this.numericUpDown_IndexPipe.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_IndexPipe.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexPipe.Name = "numericUpDown_IndexPipe";
            this.numericUpDown_IndexPipe.Size = new System.Drawing.Size(98, 26);
            this.numericUpDown_IndexPipe.TabIndex = 26;
            this.numericUpDown_IndexPipe.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.numericUpDown_IndexPipe.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexPipe.ValueChanged += new System.EventHandler(this.numericUpDown_IndexPipe_ValueChanged);
            // 
            // label_indexPipe
            // 
            this.label_indexPipe.AutoSize = true;
            this.label_indexPipe.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_indexPipe.Location = new System.Drawing.Point(12, 70);
            this.label_indexPipe.Name = "label_indexPipe";
            this.label_indexPipe.Size = new System.Drawing.Size(60, 25);
            this.label_indexPipe.TabIndex = 25;
            this.label_indexPipe.Text = "Index";
            // 
            // textBox_PipeName
            // 
            this.textBox_PipeName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_PipeName.Location = new System.Drawing.Point(17, 31);
            this.textBox_PipeName.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_PipeName.Name = "textBox_PipeName";
            this.textBox_PipeName.Size = new System.Drawing.Size(329, 30);
            this.textBox_PipeName.TabIndex = 24;
            this.textBox_PipeName.Text = "PIPE";
            this.textBox_PipeName.TextChanged += new System.EventHandler(this.textBox_PipeName_TextChanged);
            this.textBox_PipeName.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.textBox_PipeName_KeyPress);
            // 
            // button_NewPipe
            // 
            this.button_NewPipe.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_NewPipe.Location = new System.Drawing.Point(178, 69);
            this.button_NewPipe.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.button_NewPipe.Name = "button_NewPipe";
            this.button_NewPipe.Size = new System.Drawing.Size(169, 30);
            this.button_NewPipe.TabIndex = 20;
            this.button_NewPipe.Text = "New Pipeline";
            this.button_NewPipe.UseVisualStyleBackColor = true;
            this.button_NewPipe.Click += new System.EventHandler(this.button_NewPipe_Click);
            // 
            // groupBox_PART
            // 
            this.groupBox_PART.Controls.Add(this.numericUpDown_IndexPart);
            this.groupBox_PART.Controls.Add(this.label_PartIndex);
            this.groupBox_PART.Controls.Add(this.textBox_PartName);
            this.groupBox_PART.Controls.Add(this.button_NewPart);
            this.groupBox_PART.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox_PART.Location = new System.Drawing.Point(370, 4);
            this.groupBox_PART.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_PART.Name = "groupBox_PART";
            this.groupBox_PART.Padding = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_PART.Size = new System.Drawing.Size(360, 106);
            this.groupBox_PART.TabIndex = 30;
            this.groupBox_PART.TabStop = false;
            this.groupBox_PART.Text = "Pipeline Part";
            // 
            // numericUpDown_IndexPart
            // 
            this.numericUpDown_IndexPart.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_IndexPart.Location = new System.Drawing.Point(73, 71);
            this.numericUpDown_IndexPart.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_IndexPart.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexPart.Name = "numericUpDown_IndexPart";
            this.numericUpDown_IndexPart.Size = new System.Drawing.Size(94, 25);
            this.numericUpDown_IndexPart.TabIndex = 26;
            this.numericUpDown_IndexPart.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.numericUpDown_IndexPart.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexPart.ValueChanged += new System.EventHandler(this.numericUpDown_IndexPart_ValueChanged);
            // 
            // label_PartIndex
            // 
            this.label_PartIndex.AutoSize = true;
            this.label_PartIndex.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_PartIndex.Location = new System.Drawing.Point(12, 70);
            this.label_PartIndex.Name = "label_PartIndex";
            this.label_PartIndex.Size = new System.Drawing.Size(60, 25);
            this.label_PartIndex.TabIndex = 25;
            this.label_PartIndex.Text = "Index";
            // 
            // textBox_PartName
            // 
            this.textBox_PartName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_PartName.Location = new System.Drawing.Point(17, 31);
            this.textBox_PartName.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_PartName.Name = "textBox_PartName";
            this.textBox_PartName.Size = new System.Drawing.Size(326, 30);
            this.textBox_PartName.TabIndex = 24;
            this.textBox_PartName.Text = "PART";
            this.textBox_PartName.TextChanged += new System.EventHandler(this.textBox_PartName_TextChanged);
            this.textBox_PartName.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.textBox_PartName_KeyPress);
            // 
            // button_NewPart
            // 
            this.button_NewPart.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_NewPart.Location = new System.Drawing.Point(174, 69);
            this.button_NewPart.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.button_NewPart.Name = "button_NewPart";
            this.button_NewPart.Size = new System.Drawing.Size(169, 30);
            this.button_NewPart.TabIndex = 23;
            this.button_NewPart.Text = "New Part";
            this.button_NewPart.UseVisualStyleBackColor = true;
            this.button_NewPart.Click += new System.EventHandler(this.button_NewPart_Click);
            // 
            // groupBox_LINE
            // 
            this.groupBox_LINE.Controls.Add(this.numericUpDown_IndexAcq);
            this.groupBox_LINE.Controls.Add(this.radioButton_ELBOW);
            this.groupBox_LINE.Controls.Add(this.label_IndexAcq);
            this.groupBox_LINE.Controls.Add(this.radioButton_STRAIGHT);
            this.groupBox_LINE.Controls.Add(this.textBox_LineName);
            this.groupBox_LINE.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.groupBox_LINE.Location = new System.Drawing.Point(737, 4);
            this.groupBox_LINE.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_LINE.Name = "groupBox_LINE";
            this.groupBox_LINE.Padding = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.groupBox_LINE.Size = new System.Drawing.Size(321, 106);
            this.groupBox_LINE.TabIndex = 31;
            this.groupBox_LINE.TabStop = false;
            this.groupBox_LINE.Text = "Acquisition Line";
            // 
            // numericUpDown_IndexAcq
            // 
            this.numericUpDown_IndexAcq.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.numericUpDown_IndexAcq.Location = new System.Drawing.Point(187, 71);
            this.numericUpDown_IndexAcq.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.numericUpDown_IndexAcq.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexAcq.Name = "numericUpDown_IndexAcq";
            this.numericUpDown_IndexAcq.Size = new System.Drawing.Size(123, 25);
            this.numericUpDown_IndexAcq.TabIndex = 22;
            this.numericUpDown_IndexAcq.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
            this.numericUpDown_IndexAcq.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDown_IndexAcq.ValueChanged += new System.EventHandler(this.numericUpDown_IndexAcq_ValueChanged);
            // 
            // radioButton_ELBOW
            // 
            this.radioButton_ELBOW.AutoSize = true;
            this.radioButton_ELBOW.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.radioButton_ELBOW.Location = new System.Drawing.Point(235, 36);
            this.radioButton_ELBOW.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.radioButton_ELBOW.Name = "radioButton_ELBOW";
            this.radioButton_ELBOW.Size = new System.Drawing.Size(77, 24);
            this.radioButton_ELBOW.TabIndex = 16;
            this.radioButton_ELBOW.Text = "Elbow";
            this.radioButton_ELBOW.UseVisualStyleBackColor = true;
            this.radioButton_ELBOW.CheckedChanged += new System.EventHandler(this.radioButton_ELBO_CheckedChanged);
            this.radioButton_ELBOW.TextChanged += new System.EventHandler(this.radioButton_ELBO_CheckedChanged);
            // 
            // label_IndexAcq
            // 
            this.label_IndexAcq.AutoSize = true;
            this.label_IndexAcq.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_IndexAcq.Location = new System.Drawing.Point(12, 70);
            this.label_IndexAcq.Name = "label_IndexAcq";
            this.label_IndexAcq.Size = new System.Drawing.Size(160, 25);
            this.label_IndexAcq.TabIndex = 17;
            this.label_IndexAcq.Text = "Acquisition Index";
            // 
            // radioButton_STRAIGHT
            // 
            this.radioButton_STRAIGHT.AutoSize = true;
            this.radioButton_STRAIGHT.Checked = true;
            this.radioButton_STRAIGHT.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.radioButton_STRAIGHT.Location = new System.Drawing.Point(146, 36);
            this.radioButton_STRAIGHT.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.radioButton_STRAIGHT.Name = "radioButton_STRAIGHT";
            this.radioButton_STRAIGHT.Size = new System.Drawing.Size(90, 24);
            this.radioButton_STRAIGHT.TabIndex = 16;
            this.radioButton_STRAIGHT.TabStop = true;
            this.radioButton_STRAIGHT.Text = "Straight";
            this.radioButton_STRAIGHT.UseVisualStyleBackColor = true;
            this.radioButton_STRAIGHT.CheckedChanged += new System.EventHandler(this.radioButton_STRAIGHT_CheckedChanged);
            this.radioButton_STRAIGHT.TextChanged += new System.EventHandler(this.radioButton_STRAIGHT_CheckedChanged);
            // 
            // textBox_LineName
            // 
            this.textBox_LineName.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_LineName.Location = new System.Drawing.Point(17, 31);
            this.textBox_LineName.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_LineName.Name = "textBox_LineName";
            this.textBox_LineName.Size = new System.Drawing.Size(122, 30);
            this.textBox_LineName.TabIndex = 15;
            this.textBox_LineName.Text = "TOP12";
            this.textBox_LineName.TextChanged += new System.EventHandler(this.textBox_LineName_TextChanged);
            this.textBox_LineName.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.textBox_LineName_KeyPress);
            // 
            // label_Path
            // 
            this.label_Path.AutoSize = true;
            this.label_Path.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_Path.Location = new System.Drawing.Point(6, 120);
            this.label_Path.Name = "label_Path";
            this.label_Path.Size = new System.Drawing.Size(80, 20);
            this.label_Path.TabIndex = 28;
            this.label_Path.Text = "File Path";
            // 
            // textBox_Path
            // 
            this.textBox_Path.Font = new System.Drawing.Font("Microsoft Sans Serif", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.textBox_Path.Location = new System.Drawing.Point(93, 116);
            this.textBox_Path.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.textBox_Path.Name = "textBox_Path";
            this.textBox_Path.ReadOnly = true;
            this.textBox_Path.Size = new System.Drawing.Size(964, 26);
            this.textBox_Path.TabIndex = 26;
            this.textBox_Path.Click += new System.EventHandler(this.textBox_Path_Click);
            // 
            // Form_SWGateScanMeasure
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1292, 507);
            this.Controls.Add(this.panel2);
            this.Controls.Add(this.panel1);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.Name = "Form_SWGateScanMeasure";
            this.Text = "Thickness Measurement";
            this.TopMost = true;
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_Closing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_Closed);
            this.VisibleChanged += new System.EventHandler(this.Form_SWGateScanMeasure_VisibleChanged);
            this.panel1.ResumeLayout(false);
            this.groupBox_EMA.ResumeLayout(false);
            this.groupBox_EMA.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_EMA)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_AVR)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.pictureBox)).EndInit();
            this.groupBox_Encoder.ResumeLayout(false);
            this.groupBox_Encoder.PerformLayout();
            this.panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.chart)).EndInit();
            this.panel4.ResumeLayout(false);
            this.panel4.PerformLayout();
            this.panel3.ResumeLayout(false);
            this.panel3.PerformLayout();
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexPipe)).EndInit();
            this.groupBox_PART.ResumeLayout(false);
            this.groupBox_PART.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexPart)).EndInit();
            this.groupBox_LINE.ResumeLayout(false);
            this.groupBox_LINE.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_IndexAcq)).EndInit();
            this.ResumeLayout(false);

		}

		#endregion
		private System.Windows.Forms.Timer timer;
		private System.Windows.Forms.FolderBrowserDialog folderBrowserDialog;
		private System.ComponentModel.BackgroundWorker backgroundWorker1;
		private System.Windows.Forms.Panel panel1;
		private System.Windows.Forms.Button button_Save;
		private System.Windows.Forms.TextBox textBox_Value;
		private System.Windows.Forms.TextBox textBox_Average;
		private System.Windows.Forms.TextBox textBox_Maximmum;
		private System.Windows.Forms.TextBox textBox_Minimum;
		private System.Windows.Forms.Panel panel2;
		private System.Windows.Forms.Panel panel3;
		private System.Windows.Forms.CheckBox checkBox_EMA;
		private System.Windows.Forms.NumericUpDown numericUpDown_IndexAcq;
		private System.Windows.Forms.CheckBox checkBox_SMA;
		private System.Windows.Forms.NumericUpDown numericUpDown_EMA;
		private System.Windows.Forms.Label label_IndexAcq;
		private System.Windows.Forms.NumericUpDown numericUpDown_AVR;
		private System.Windows.Forms.GroupBox groupBox1;
		private System.Windows.Forms.NumericUpDown numericUpDown_IndexPipe;
		private System.Windows.Forms.Label label_indexPipe;
		private System.Windows.Forms.TextBox textBox_PipeName;
		private System.Windows.Forms.Button button_NewPipe;
		private System.Windows.Forms.GroupBox groupBox_PART;
		private System.Windows.Forms.NumericUpDown numericUpDown_IndexPart;
		private System.Windows.Forms.Label label_PartIndex;
		private System.Windows.Forms.TextBox textBox_PartName;
		private System.Windows.Forms.Button button_NewPart;
		private System.Windows.Forms.GroupBox groupBox_LINE;
		private System.Windows.Forms.RadioButton radioButton_ELBOW;
		private System.Windows.Forms.RadioButton radioButton_STRAIGHT;
		private System.Windows.Forms.TextBox textBox_LineName;
		private System.Windows.Forms.Label label_Path;
		private System.Windows.Forms.TextBox textBox_Path;
		private System.Windows.Forms.TextBox textBox_EncoderValue;
		private System.Windows.Forms.Button button_ResetEncoder;
		private System.Windows.Forms.RadioButton radioButton_Enc0;
		private System.Windows.Forms.RadioButton radioButton_Enc1;
		private System.Windows.Forms.GroupBox groupBox_Encoder;
		private System.Windows.Forms.DataVisualization.Charting.Chart chart;
		private System.Windows.Forms.Panel panel4;
		private System.Windows.Forms.PictureBox pictureBox;
		private System.Windows.Forms.GroupBox groupBox_EMA;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.Label label1;
	}
}