namespace UTView.IMAGE
{
	partial class FormConfigImageView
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
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormConfigImageView));
			this.groupBox_CScanConfig = new System.Windows.Forms.GroupBox();
			this.radioButton_CScanVertical = new System.Windows.Forms.RadioButton();
			this.radioButton_CScanTab = new System.Windows.Forms.RadioButton();
			this.panel1 = new System.Windows.Forms.Panel();
			this.label2 = new System.Windows.Forms.Label();
			this.label1 = new System.Windows.Forms.Label();
			this.tabControl1 = new System.Windows.Forms.TabControl();
			this.tabPage1 = new System.Windows.Forms.TabPage();
			this.label4 = new System.Windows.Forms.Label();
			this.tabPage2 = new System.Windows.Forms.TabPage();
			this.label3 = new System.Windows.Forms.Label();
			this.groupBox_BScanConfig = new System.Windows.Forms.GroupBox();
			this.panel7 = new System.Windows.Forms.Panel();
			this.label7 = new System.Windows.Forms.Label();
			this.radioButton_BScanWithAScan = new System.Windows.Forms.RadioButton();
			this.radioButton_BScan = new System.Windows.Forms.RadioButton();
			this.panel4 = new System.Windows.Forms.Panel();
			this.label5 = new System.Windows.Forms.Label();
			this.label6 = new System.Windows.Forms.Label();
			this.groupBox_AScanConfig = new System.Windows.Forms.GroupBox();
			this.panel10 = new System.Windows.Forms.Panel();
			this.label14 = new System.Windows.Forms.Label();
			this.label13 = new System.Windows.Forms.Label();
			this.label15 = new System.Windows.Forms.Label();
			this.label12 = new System.Windows.Forms.Label();
			this.panel8 = new System.Windows.Forms.Panel();
			this.label11 = new System.Windows.Forms.Label();
			this.label10 = new System.Windows.Forms.Label();
			this.label8 = new System.Windows.Forms.Label();
			this.label9 = new System.Windows.Forms.Label();
			this.radioButton_AScanSingleRow = new System.Windows.Forms.RadioButton();
			this.radioButton_AScanMultiplesRows = new System.Windows.Forms.RadioButton();
			this.backgroundWorker1 = new System.ComponentModel.BackgroundWorker();
			this.groupBox_VCHImage = new System.Windows.Forms.GroupBox();
			this.panel_CScan = new System.Windows.Forms.Panel();
			this.checkBox_CScan = new System.Windows.Forms.CheckBox();
			this.panel_BScan = new System.Windows.Forms.Panel();
			this.checkBox_BScan = new System.Windows.Forms.CheckBox();
			this.panel_AScan = new System.Windows.Forms.Panel();
			this.checkBox_AScan = new System.Windows.Forms.CheckBox();
			this.groupBox_CScanConfig.SuspendLayout();
			this.panel1.SuspendLayout();
			this.tabControl1.SuspendLayout();
			this.tabPage1.SuspendLayout();
			this.tabPage2.SuspendLayout();
			this.groupBox_BScanConfig.SuspendLayout();
			this.panel7.SuspendLayout();
			this.panel4.SuspendLayout();
			this.groupBox_AScanConfig.SuspendLayout();
			this.panel10.SuspendLayout();
			this.panel8.SuspendLayout();
			this.groupBox_VCHImage.SuspendLayout();
			this.panel_CScan.SuspendLayout();
			this.panel_BScan.SuspendLayout();
			this.panel_AScan.SuspendLayout();
			this.SuspendLayout();
			// 
			// groupBox_CScanConfig
			// 
			this.groupBox_CScanConfig.Controls.Add(this.radioButton_CScanVertical);
			this.groupBox_CScanConfig.Controls.Add(this.radioButton_CScanTab);
			this.groupBox_CScanConfig.Controls.Add(this.panel1);
			this.groupBox_CScanConfig.Controls.Add(this.tabControl1);
			this.groupBox_CScanConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_CScanConfig.Location = new System.Drawing.Point(12, 540);
			this.groupBox_CScanConfig.Name = "groupBox_CScanConfig";
			this.groupBox_CScanConfig.Size = new System.Drawing.Size(562, 185);
			this.groupBox_CScanConfig.TabIndex = 12;
			this.groupBox_CScanConfig.TabStop = false;
			this.groupBox_CScanConfig.Text = "C-Scan Config View";
			// 
			// radioButton_CScanVertical
			// 
			this.radioButton_CScanVertical.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_CScanVertical.Location = new System.Drawing.Point(293, 20);
			this.radioButton_CScanVertical.Name = "radioButton_CScanVertical";
			this.radioButton_CScanVertical.Size = new System.Drawing.Size(259, 45);
			this.radioButton_CScanVertical.TabIndex = 14;
			this.radioButton_CScanVertical.TabStop = true;
			this.radioButton_CScanVertical.Text = "C-Scan Images in Vertical Parallel Position";
			this.radioButton_CScanVertical.UseVisualStyleBackColor = true;
			this.radioButton_CScanVertical.CheckedChanged += new System.EventHandler(this.radioButton_CScanVertical_CheckedChanged);
			// 
			// radioButton_CScanTab
			// 
			this.radioButton_CScanTab.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_CScanTab.Location = new System.Drawing.Point(8, 20);
			this.radioButton_CScanTab.Name = "radioButton_CScanTab";
			this.radioButton_CScanTab.Size = new System.Drawing.Size(236, 45);
			this.radioButton_CScanTab.TabIndex = 14;
			this.radioButton_CScanTab.TabStop = true;
			this.radioButton_CScanTab.Text = "C-Scan Tabs";
			this.radioButton_CScanTab.UseVisualStyleBackColor = true;
			this.radioButton_CScanTab.CheckedChanged += new System.EventHandler(this.radioButton_CScanTab_CheckedChanged);
			// 
			// panel1
			// 
			this.panel1.Controls.Add(this.label2);
			this.panel1.Controls.Add(this.label1);
			this.panel1.Location = new System.Drawing.Point(293, 66);
			this.panel1.Name = "panel1";
			this.panel1.Size = new System.Drawing.Size(260, 102);
			this.panel1.TabIndex = 13;
			// 
			// label2
			// 
			this.label2.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(192)))), ((int)(((byte)(192)))), ((int)(((byte)(255)))));
			this.label2.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label2.Dock = System.Windows.Forms.DockStyle.Fill;
			this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label2.Location = new System.Drawing.Point(130, 0);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(130, 102);
			this.label2.TabIndex = 15;
			this.label2.Text = "Position C-Scan Image";
			this.label2.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label1
			// 
			this.label1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(192)))), ((int)(((byte)(255)))), ((int)(((byte)(255)))));
			this.label1.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label1.Dock = System.Windows.Forms.DockStyle.Left;
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label1.Location = new System.Drawing.Point(0, 0);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(130, 102);
			this.label1.TabIndex = 13;
			this.label1.Text = "Amplitude C-Scan Image";
			this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// tabControl1
			// 
			this.tabControl1.Controls.Add(this.tabPage1);
			this.tabControl1.Controls.Add(this.tabPage2);
			this.tabControl1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.tabControl1.Location = new System.Drawing.Point(8, 66);
			this.tabControl1.Name = "tabControl1";
			this.tabControl1.SelectedIndex = 0;
			this.tabControl1.Size = new System.Drawing.Size(260, 102);
			this.tabControl1.TabIndex = 12;
			// 
			// tabPage1
			// 
			this.tabPage1.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(192)))), ((int)(((byte)(255)))), ((int)(((byte)(255)))));
			this.tabPage1.Controls.Add(this.label4);
			this.tabPage1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.tabPage1.Location = new System.Drawing.Point(4, 25);
			this.tabPage1.Name = "tabPage1";
			this.tabPage1.Padding = new System.Windows.Forms.Padding(3);
			this.tabPage1.Size = new System.Drawing.Size(252, 73);
			this.tabPage1.TabIndex = 0;
			this.tabPage1.Text = "Amplitude C-Scan";
			// 
			// label4
			// 
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label4.Location = new System.Drawing.Point(70, 5);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(103, 60);
			this.label4.TabIndex = 1;
			this.label4.Text = "Amplitude C-Scan Image";
			this.label4.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// tabPage2
			// 
			this.tabPage2.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(192)))), ((int)(((byte)(192)))), ((int)(((byte)(255)))));
			this.tabPage2.Controls.Add(this.label3);
			this.tabPage2.Location = new System.Drawing.Point(4, 25);
			this.tabPage2.Name = "tabPage2";
			this.tabPage2.Padding = new System.Windows.Forms.Padding(3);
			this.tabPage2.Size = new System.Drawing.Size(252, 73);
			this.tabPage2.TabIndex = 1;
			this.tabPage2.Text = "Position C-Scan";
			// 
			// label3
			// 
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label3.Location = new System.Drawing.Point(70, 5);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(103, 60);
			this.label3.TabIndex = 0;
			this.label3.Text = "Position C-Scan Image";
			this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// groupBox_BScanConfig
			// 
			this.groupBox_BScanConfig.Controls.Add(this.panel7);
			this.groupBox_BScanConfig.Controls.Add(this.radioButton_BScanWithAScan);
			this.groupBox_BScanConfig.Controls.Add(this.radioButton_BScan);
			this.groupBox_BScanConfig.Controls.Add(this.panel4);
			this.groupBox_BScanConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_BScanConfig.Location = new System.Drawing.Point(12, 349);
			this.groupBox_BScanConfig.Name = "groupBox_BScanConfig";
			this.groupBox_BScanConfig.Size = new System.Drawing.Size(562, 185);
			this.groupBox_BScanConfig.TabIndex = 12;
			this.groupBox_BScanConfig.TabStop = false;
			this.groupBox_BScanConfig.Text = "B-Scan Config View";
			// 
			// panel7
			// 
			this.panel7.BackColor = System.Drawing.Color.Transparent;
			this.panel7.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.panel7.Controls.Add(this.label7);
			this.panel7.Location = new System.Drawing.Point(12, 66);
			this.panel7.Name = "panel7";
			this.panel7.Size = new System.Drawing.Size(260, 102);
			this.panel7.TabIndex = 15;
			// 
			// label7
			// 
			this.label7.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(192)))), ((int)(((byte)(255)))));
			this.label7.Dock = System.Windows.Forms.DockStyle.Fill;
			this.label7.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label7.Location = new System.Drawing.Point(0, 0);
			this.label7.Name = "label7";
			this.label7.Size = new System.Drawing.Size(258, 100);
			this.label7.TabIndex = 1;
			this.label7.Text = "B-Scan Image";
			this.label7.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// radioButton_BScanWithAScan
			// 
			this.radioButton_BScanWithAScan.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_BScanWithAScan.Location = new System.Drawing.Point(293, 20);
			this.radioButton_BScanWithAScan.Name = "radioButton_BScanWithAScan";
			this.radioButton_BScanWithAScan.Size = new System.Drawing.Size(259, 45);
			this.radioButton_BScanWithAScan.TabIndex = 14;
			this.radioButton_BScanWithAScan.TabStop = true;
			this.radioButton_BScanWithAScan.Text = "B-Scan Image and Vertical A-Scan Signal";
			this.radioButton_BScanWithAScan.UseVisualStyleBackColor = true;
			this.radioButton_BScanWithAScan.CheckedChanged += new System.EventHandler(this.radioButton1_CheckedChanged);
			// 
			// radioButton_BScan
			// 
			this.radioButton_BScan.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_BScan.Location = new System.Drawing.Point(12, 20);
			this.radioButton_BScan.Name = "radioButton_BScan";
			this.radioButton_BScan.Size = new System.Drawing.Size(134, 45);
			this.radioButton_BScan.TabIndex = 14;
			this.radioButton_BScan.TabStop = true;
			this.radioButton_BScan.Text = "B-Scan Image";
			this.radioButton_BScan.UseVisualStyleBackColor = true;
			this.radioButton_BScan.CheckedChanged += new System.EventHandler(this.radioButton2_CheckedChanged);
			// 
			// panel4
			// 
			this.panel4.Controls.Add(this.label5);
			this.panel4.Controls.Add(this.label6);
			this.panel4.Location = new System.Drawing.Point(293, 66);
			this.panel4.Name = "panel4";
			this.panel4.Size = new System.Drawing.Size(260, 102);
			this.panel4.TabIndex = 13;
			// 
			// label5
			// 
			this.label5.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(192)))), ((int)(((byte)(255)))));
			this.label5.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label5.Dock = System.Windows.Forms.DockStyle.Fill;
			this.label5.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label5.Location = new System.Drawing.Point(59, 0);
			this.label5.Name = "label5";
			this.label5.Size = new System.Drawing.Size(201, 102);
			this.label5.TabIndex = 14;
			this.label5.Text = "B-Scan Image";
			this.label5.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label6
			// 
			this.label6.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label6.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label6.Dock = System.Windows.Forms.DockStyle.Left;
			this.label6.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label6.Location = new System.Drawing.Point(0, 0);
			this.label6.Name = "label6";
			this.label6.Size = new System.Drawing.Size(59, 102);
			this.label6.TabIndex = 13;
			this.label6.Text = "Vertical A-Scan Signal";
			this.label6.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// groupBox_AScanConfig
			// 
			this.groupBox_AScanConfig.Controls.Add(this.panel10);
			this.groupBox_AScanConfig.Controls.Add(this.panel8);
			this.groupBox_AScanConfig.Controls.Add(this.radioButton_AScanSingleRow);
			this.groupBox_AScanConfig.Controls.Add(this.radioButton_AScanMultiplesRows);
			this.groupBox_AScanConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_AScanConfig.Location = new System.Drawing.Point(12, 161);
			this.groupBox_AScanConfig.Name = "groupBox_AScanConfig";
			this.groupBox_AScanConfig.Size = new System.Drawing.Size(562, 185);
			this.groupBox_AScanConfig.TabIndex = 12;
			this.groupBox_AScanConfig.TabStop = false;
			this.groupBox_AScanConfig.Text = "A-Scan Config View";
			// 
			// panel10
			// 
			this.panel10.BackColor = System.Drawing.Color.Transparent;
			this.panel10.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.panel10.Controls.Add(this.label14);
			this.panel10.Controls.Add(this.label13);
			this.panel10.Controls.Add(this.label15);
			this.panel10.Controls.Add(this.label12);
			this.panel10.Location = new System.Drawing.Point(293, 66);
			this.panel10.Name = "panel10";
			this.panel10.Size = new System.Drawing.Size(260, 102);
			this.panel10.TabIndex = 16;
			// 
			// label14
			// 
			this.label14.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label14.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label14.Dock = System.Windows.Forms.DockStyle.Left;
			this.label14.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label14.Location = new System.Drawing.Point(184, 0);
			this.label14.Name = "label14";
			this.label14.Size = new System.Drawing.Size(74, 100);
			this.label14.TabIndex = 19;
			this.label14.Text = "Horizontal A-Scan Signal VCH n";
			this.label14.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label13
			// 
			this.label13.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label13.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label13.Dock = System.Windows.Forms.DockStyle.Left;
			this.label13.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label13.Location = new System.Drawing.Point(148, 0);
			this.label13.Name = "label13";
			this.label13.Size = new System.Drawing.Size(36, 100);
			this.label13.TabIndex = 18;
			this.label13.Text = "...";
			this.label13.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label15
			// 
			this.label15.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label15.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label15.Dock = System.Windows.Forms.DockStyle.Left;
			this.label15.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label15.Location = new System.Drawing.Point(74, 0);
			this.label15.Name = "label15";
			this.label15.Size = new System.Drawing.Size(74, 100);
			this.label15.TabIndex = 17;
			this.label15.Text = "Horizontal A-Scan Signal VCH 2";
			this.label15.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label12
			// 
			this.label12.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label12.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label12.Dock = System.Windows.Forms.DockStyle.Left;
			this.label12.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label12.Location = new System.Drawing.Point(0, 0);
			this.label12.Name = "label12";
			this.label12.Size = new System.Drawing.Size(74, 100);
			this.label12.TabIndex = 14;
			this.label12.Text = "Horizontal A-Scan Signal VCH 1";
			this.label12.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// panel8
			// 
			this.panel8.BackColor = System.Drawing.Color.Transparent;
			this.panel8.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.panel8.Controls.Add(this.label11);
			this.panel8.Controls.Add(this.label10);
			this.panel8.Controls.Add(this.label8);
			this.panel8.Controls.Add(this.label9);
			this.panel8.Location = new System.Drawing.Point(12, 66);
			this.panel8.Name = "panel8";
			this.panel8.Size = new System.Drawing.Size(260, 102);
			this.panel8.TabIndex = 15;
			// 
			// label11
			// 
			this.label11.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label11.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label11.Dock = System.Windows.Forms.DockStyle.Top;
			this.label11.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label11.Location = new System.Drawing.Point(0, 75);
			this.label11.Name = "label11";
			this.label11.Size = new System.Drawing.Size(258, 25);
			this.label11.TabIndex = 16;
			this.label11.Text = "Horizontal A-Scan Signal VCH n";
			this.label11.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label10
			// 
			this.label10.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label10.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label10.Dock = System.Windows.Forms.DockStyle.Top;
			this.label10.Font = new System.Drawing.Font("Microsoft Sans Serif", 12F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label10.Location = new System.Drawing.Point(0, 50);
			this.label10.Name = "label10";
			this.label10.Size = new System.Drawing.Size(258, 25);
			this.label10.TabIndex = 15;
			this.label10.Text = "...";
			this.label10.TextAlign = System.Drawing.ContentAlignment.TopCenter;
			// 
			// label8
			// 
			this.label8.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label8.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label8.Dock = System.Windows.Forms.DockStyle.Top;
			this.label8.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label8.Location = new System.Drawing.Point(0, 25);
			this.label8.Name = "label8";
			this.label8.Size = new System.Drawing.Size(258, 25);
			this.label8.TabIndex = 14;
			this.label8.Text = "Horizontal A-Scan Signal VCH 2";
			this.label8.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// label9
			// 
			this.label9.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(255)))), ((int)(((byte)(192)))));
			this.label9.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
			this.label9.Dock = System.Windows.Forms.DockStyle.Top;
			this.label9.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label9.Location = new System.Drawing.Point(0, 0);
			this.label9.Name = "label9";
			this.label9.Size = new System.Drawing.Size(258, 25);
			this.label9.TabIndex = 13;
			this.label9.Text = "Horizontal A-Scan Signal VCH 1";
			this.label9.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
			// 
			// radioButton_AScanSingleRow
			// 
			this.radioButton_AScanSingleRow.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_AScanSingleRow.Location = new System.Drawing.Point(293, 20);
			this.radioButton_AScanSingleRow.Name = "radioButton_AScanSingleRow";
			this.radioButton_AScanSingleRow.Size = new System.Drawing.Size(259, 45);
			this.radioButton_AScanSingleRow.TabIndex = 14;
			this.radioButton_AScanSingleRow.TabStop = true;
			this.radioButton_AScanSingleRow.Text = "Horizontal A-Scan Signals On Single Row";
			this.radioButton_AScanSingleRow.UseVisualStyleBackColor = true;
			this.radioButton_AScanSingleRow.CheckedChanged += new System.EventHandler(this.radioButton3_CheckedChanged);
			// 
			// radioButton_AScanMultiplesRows
			// 
			this.radioButton_AScanMultiplesRows.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_AScanMultiplesRows.Location = new System.Drawing.Point(12, 20);
			this.radioButton_AScanMultiplesRows.Name = "radioButton_AScanMultiplesRows";
			this.radioButton_AScanMultiplesRows.Size = new System.Drawing.Size(256, 45);
			this.radioButton_AScanMultiplesRows.TabIndex = 14;
			this.radioButton_AScanMultiplesRows.TabStop = true;
			this.radioButton_AScanMultiplesRows.Text = "Horizontal A-Scan Signals On Multiple Rows";
			this.radioButton_AScanMultiplesRows.UseVisualStyleBackColor = true;
			this.radioButton_AScanMultiplesRows.CheckedChanged += new System.EventHandler(this.radioButton4_CheckedChanged);
			// 
			// groupBox_VCHImage
			// 
			this.groupBox_VCHImage.Controls.Add(this.panel_CScan);
			this.groupBox_VCHImage.Controls.Add(this.panel_BScan);
			this.groupBox_VCHImage.Controls.Add(this.panel_AScan);
			this.groupBox_VCHImage.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_VCHImage.Location = new System.Drawing.Point(12, 12);
			this.groupBox_VCHImage.Name = "groupBox_VCHImage";
			this.groupBox_VCHImage.Size = new System.Drawing.Size(562, 143);
			this.groupBox_VCHImage.TabIndex = 18;
			this.groupBox_VCHImage.TabStop = false;
			this.groupBox_VCHImage.Text = "Virtual Channel Image Config View";
			// 
			// panel_CScan
			// 
			this.panel_CScan.BackColor = System.Drawing.Color.PaleGreen;
			this.panel_CScan.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_CScan.Controls.Add(this.checkBox_CScan);
			this.panel_CScan.Location = new System.Drawing.Point(16, 100);
			this.panel_CScan.Name = "panel_CScan";
			this.panel_CScan.Size = new System.Drawing.Size(536, 31);
			this.panel_CScan.TabIndex = 2;
			// 
			// checkBox_CScan
			// 
			this.checkBox_CScan.AutoSize = true;
			this.checkBox_CScan.Location = new System.Drawing.Point(16, 3);
			this.checkBox_CScan.Name = "checkBox_CScan";
			this.checkBox_CScan.Size = new System.Drawing.Size(82, 21);
			this.checkBox_CScan.TabIndex = 0;
			this.checkBox_CScan.Text = "C-Scan";
			this.checkBox_CScan.UseVisualStyleBackColor = true;
			this.checkBox_CScan.CheckedChanged += new System.EventHandler(this.checkBox_CScan_CheckedChanged);
			// 
			// panel_BScan
			// 
			this.panel_BScan.BackColor = System.Drawing.Color.LightCoral;
			this.panel_BScan.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_BScan.Controls.Add(this.checkBox_BScan);
			this.panel_BScan.Location = new System.Drawing.Point(16, 63);
			this.panel_BScan.Name = "panel_BScan";
			this.panel_BScan.Size = new System.Drawing.Size(536, 31);
			this.panel_BScan.TabIndex = 1;
			// 
			// checkBox_BScan
			// 
			this.checkBox_BScan.AutoSize = true;
			this.checkBox_BScan.Location = new System.Drawing.Point(16, 3);
			this.checkBox_BScan.Name = "checkBox_BScan";
			this.checkBox_BScan.Size = new System.Drawing.Size(82, 21);
			this.checkBox_BScan.TabIndex = 0;
			this.checkBox_BScan.Text = "B-Scan";
			this.checkBox_BScan.UseVisualStyleBackColor = true;
			this.checkBox_BScan.CheckedChanged += new System.EventHandler(this.checkBox_BScan_CheckedChanged);
			// 
			// panel_AScan
			// 
			this.panel_AScan.BackColor = System.Drawing.SystemColors.ActiveCaption;
			this.panel_AScan.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_AScan.Controls.Add(this.checkBox_AScan);
			this.panel_AScan.Location = new System.Drawing.Point(16, 26);
			this.panel_AScan.Name = "panel_AScan";
			this.panel_AScan.Size = new System.Drawing.Size(536, 31);
			this.panel_AScan.TabIndex = 0;
			// 
			// checkBox_AScan
			// 
			this.checkBox_AScan.AutoSize = true;
			this.checkBox_AScan.Location = new System.Drawing.Point(16, 3);
			this.checkBox_AScan.Name = "checkBox_AScan";
			this.checkBox_AScan.Size = new System.Drawing.Size(82, 21);
			this.checkBox_AScan.TabIndex = 0;
			this.checkBox_AScan.Text = "A-Scan";
			this.checkBox_AScan.UseVisualStyleBackColor = true;
			this.checkBox_AScan.CheckedChanged += new System.EventHandler(this.checkBox_AScan_CheckedChanged);
			// 
			// FormConfigImageView
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(586, 726);
			this.Controls.Add(this.groupBox_VCHImage);
			this.Controls.Add(this.groupBox_AScanConfig);
			this.Controls.Add(this.groupBox_BScanConfig);
			this.Controls.Add(this.groupBox_CScanConfig);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "FormConfigImageView";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Image View Config";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormConfigImageView_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormConfigImageView_FormClosed);
			this.Load += new System.EventHandler(this.FormConfigImageView_Load);
			this.VisibleChanged += new System.EventHandler(this.FormConfigImageView_VisibleChanged);
			this.groupBox_CScanConfig.ResumeLayout(false);
			this.panel1.ResumeLayout(false);
			this.tabControl1.ResumeLayout(false);
			this.tabPage1.ResumeLayout(false);
			this.tabPage2.ResumeLayout(false);
			this.groupBox_BScanConfig.ResumeLayout(false);
			this.panel7.ResumeLayout(false);
			this.panel4.ResumeLayout(false);
			this.groupBox_AScanConfig.ResumeLayout(false);
			this.panel10.ResumeLayout(false);
			this.panel8.ResumeLayout(false);
			this.groupBox_VCHImage.ResumeLayout(false);
			this.panel_CScan.ResumeLayout(false);
			this.panel_CScan.PerformLayout();
			this.panel_BScan.ResumeLayout(false);
			this.panel_BScan.PerformLayout();
			this.panel_AScan.ResumeLayout(false);
			this.panel_AScan.PerformLayout();
			this.ResumeLayout(false);

		}

		#endregion

		private System.Windows.Forms.GroupBox groupBox_CScanConfig;
		private System.Windows.Forms.RadioButton radioButton_CScanVertical;
		private System.Windows.Forms.RadioButton radioButton_CScanTab;
		private System.Windows.Forms.Panel panel1;
		private System.Windows.Forms.TabControl tabControl1;
		private System.Windows.Forms.TabPage tabPage1;
		private System.Windows.Forms.Label label4;
		private System.Windows.Forms.GroupBox groupBox_BScanConfig;
		private System.Windows.Forms.RadioButton radioButton_BScanWithAScan;
		private System.Windows.Forms.RadioButton radioButton_BScan;
		private System.Windows.Forms.Panel panel4;
		private System.Windows.Forms.Panel panel7;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.TabPage tabPage2;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.Label label7;
		private System.Windows.Forms.Label label5;
		private System.Windows.Forms.Label label6;
		private System.Windows.Forms.GroupBox groupBox_AScanConfig;
		private System.Windows.Forms.Panel panel8;
		private System.Windows.Forms.Label label9;
		private System.Windows.Forms.RadioButton radioButton_AScanSingleRow;
		private System.Windows.Forms.RadioButton radioButton_AScanMultiplesRows;
		private System.Windows.Forms.Label label11;
		private System.Windows.Forms.Label label10;
		private System.Windows.Forms.Label label8;
		private System.Windows.Forms.Panel panel10;
		private System.Windows.Forms.Label label12;
		private System.Windows.Forms.Label label14;
		private System.Windows.Forms.Label label13;
		private System.Windows.Forms.Label label15;
		private System.ComponentModel.BackgroundWorker backgroundWorker1;
		private System.Windows.Forms.GroupBox groupBox_VCHImage;
		private System.Windows.Forms.Panel panel_CScan;
		private System.Windows.Forms.CheckBox checkBox_CScan;
		private System.Windows.Forms.Panel panel_BScan;
		private System.Windows.Forms.CheckBox checkBox_BScan;
		private System.Windows.Forms.Panel panel_AScan;
		private System.Windows.Forms.CheckBox checkBox_AScan;
	}
}