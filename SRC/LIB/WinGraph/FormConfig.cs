using System;
using System.Drawing;
using System.Windows.Forms;

namespace UTGraph
{
    // -----------------------------------------------------------------------------
    /**
     @file ProgressBar.cs

     @brief Este archivo contiene la implementación de la clase 'Form_StatusProgress'
     
     @author (rg) Ricardo González

     <pre>
     MODIFICATION HISTORY:

     Ver   Who  Date     Changes
     ----- ---- -------- -----------------------------------------------------------
     1.00a (rg) 09/24/18 First release
     </pre>
    */

    public partial class FormConfig : Form
	{
		#region Fields

		private GroupBox groupBox3;
		private GroupBox groupBox4;
		private GroupBox groupBox_MeasureCursor_1;
		private RadioButton radioButton_MeasureCursorPathRange_1;
		private RadioButton radioButton_MeasureCursorDataValue_1;
		private RadioButton radioButton_MeasureCursorCoordinatesValue_1;
		private CheckBox checkBox_MeasureCursorEnabled_1;
		private GroupBox groupBox_MeasureCursor_2;
		private RadioButton radioButton_MeasureCursorPathRange_2;
		private RadioButton radioButton_MeasureCursorDataValue_2;
		private RadioButton radioButton_MeasureCursorCoordinatesValue_2;
		private ColorDialog colorDialog;
		private GroupBox groupBox9;
		private GroupBox groupBox_Cursor_2;
		private Label label2;
		private NumericUpDown numericUpDown_CursorWidth_2;
		private Panel panel_CursorColor_2;
		private CheckBox checkBox_CursorEnabled_2;
		private GroupBox groupBox_Cursor_1;
		private Label label1;
		private NumericUpDown numericUpDown_CursorWidth_1;
		private Panel panel_CursorColor_1;
		private CheckBox checkBox_CursorEnabled_1;
		private GroupBox groupBox_SelectorCursor;
		private FontDialog fontDialog;
		private Label label4;
		private NumericUpDown numericUpDown_SelectorCursorWidth;
		private Panel panel_SelectorCursorColor;
		private CheckBox checkBox_SelectorCursor;
		private TextBox textBox_CoordinatesValue;
		private TextBox textBox_DataValue;
		private TextBox textBox_PathRange;
		private CheckBox checkBox_MeasureCursorEnabled_2;
		private GroupBox groupBox_Measure_2;
		private CheckBox checkBox_PathRange_2;
		private CheckBox checkBox_CoordinatesPosition_2;
		private CheckBox checkBox_CoordinatesValue_2;
		private CheckBox checkBox_DataRaw_2;
		private CheckBox checkBox_DataValue_2;
		private GroupBox groupBox_Measure_1;
		private CheckBox checkBox_DataRaw_1;
		private CheckBox checkBox_CoordinatesPosition_1;
		private CheckBox checkBox_PathRange_1;
		private CheckBox checkBox_CoordinatesValue_1;
		private CheckBox checkBox_DataValue_1;
		private RadioButton radioButton_MeasureCursorDataRaw_1;
		private RadioButton radioButton_MeasureCursorCoordinatesPosition_1;
		private RadioButton radioButton_MeasureCursorDataRaw_2;
		private RadioButton radioButton_MeasureCursorCoordinatesPosition_2;
		private TextBox textBox_CoordinatesPosition;
		private TextBox textBox_DataRaw;

		CGraph_Image image_ = null;
		bool gui_controls_enabled_ = true;

		#endregion

		#region Properties

		#endregion

		#region Members 

		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public FormConfig(CGraph_Image image)
        {
			image_ = image;
			InitializeComponent();
        }
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        private void Button_Cancel_Click(object sender, EventArgs e)
        {
            if (MessageBox.Show("Do you want to cancel the progress?", "Confirm", MessageBoxButtons.YesNo) == DialogResult.Yes)
            {
                this.Close();
                this.Dispose();
            }
        }
        // -----------------------------------------------------------------------------
        /**
        
        */
        // -----------------------------------------------------------------------------
        public void SetProgress(int value, string str)
        {
            Update();
        }

		#endregion

		private void InitializeComponent()
		{
			this.groupBox3 = new System.Windows.Forms.GroupBox();
			this.groupBox_Measure_2 = new System.Windows.Forms.GroupBox();
			this.checkBox_PathRange_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesPosition_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesValue_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataRaw_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataValue_2 = new System.Windows.Forms.CheckBox();
			this.groupBox_Measure_1 = new System.Windows.Forms.GroupBox();
			this.checkBox_DataRaw_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesPosition_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_PathRange_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesValue_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataValue_1 = new System.Windows.Forms.CheckBox();
			this.groupBox4 = new System.Windows.Forms.GroupBox();
			this.groupBox_MeasureCursor_1 = new System.Windows.Forms.GroupBox();
			this.radioButton_MeasureCursorPathRange_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataRaw_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataValue_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesPosition_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesValue_1 = new System.Windows.Forms.RadioButton();
			this.checkBox_MeasureCursorEnabled_1 = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasureCursor_2 = new System.Windows.Forms.GroupBox();
			this.radioButton_MeasureCursorPathRange_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataRaw_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataValue_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesPosition_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesValue_2 = new System.Windows.Forms.RadioButton();
			this.checkBox_MeasureCursorEnabled_2 = new System.Windows.Forms.CheckBox();
			this.colorDialog = new System.Windows.Forms.ColorDialog();
			this.groupBox9 = new System.Windows.Forms.GroupBox();
			this.groupBox_Cursor_2 = new System.Windows.Forms.GroupBox();
			this.label2 = new System.Windows.Forms.Label();
			this.numericUpDown_CursorWidth_2 = new System.Windows.Forms.NumericUpDown();
			this.panel_CursorColor_2 = new System.Windows.Forms.Panel();
			this.checkBox_CursorEnabled_2 = new System.Windows.Forms.CheckBox();
			this.groupBox_Cursor_1 = new System.Windows.Forms.GroupBox();
			this.label1 = new System.Windows.Forms.Label();
			this.numericUpDown_CursorWidth_1 = new System.Windows.Forms.NumericUpDown();
			this.panel_CursorColor_1 = new System.Windows.Forms.Panel();
			this.checkBox_CursorEnabled_1 = new System.Windows.Forms.CheckBox();
			this.groupBox_SelectorCursor = new System.Windows.Forms.GroupBox();
			this.label4 = new System.Windows.Forms.Label();
			this.numericUpDown_SelectorCursorWidth = new System.Windows.Forms.NumericUpDown();
			this.panel_SelectorCursorColor = new System.Windows.Forms.Panel();
			this.checkBox_SelectorCursor = new System.Windows.Forms.CheckBox();
			this.fontDialog = new System.Windows.Forms.FontDialog();
			this.textBox_CoordinatesValue = new System.Windows.Forms.TextBox();
			this.textBox_DataValue = new System.Windows.Forms.TextBox();
			this.textBox_PathRange = new System.Windows.Forms.TextBox();
			this.textBox_CoordinatesPosition = new System.Windows.Forms.TextBox();
			this.textBox_DataRaw = new System.Windows.Forms.TextBox();
			this.groupBox3.SuspendLayout();
			this.groupBox_Measure_2.SuspendLayout();
			this.groupBox_Measure_1.SuspendLayout();
			this.groupBox4.SuspendLayout();
			this.groupBox_MeasureCursor_1.SuspendLayout();
			this.groupBox_MeasureCursor_2.SuspendLayout();
			this.groupBox9.SuspendLayout();
			this.groupBox_Cursor_2.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).BeginInit();
			this.groupBox_Cursor_1.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).BeginInit();
			this.groupBox_SelectorCursor.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SelectorCursorWidth)).BeginInit();
			this.SuspendLayout();
			// 
			// groupBox3
			// 
			this.groupBox3.Controls.Add(this.groupBox_Measure_2);
			this.groupBox3.Controls.Add(this.groupBox_Measure_1);
			this.groupBox3.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox3.Location = new System.Drawing.Point(12, 12);
			this.groupBox3.Name = "groupBox3";
			this.groupBox3.Size = new System.Drawing.Size(354, 157);
			this.groupBox3.TabIndex = 1;
			this.groupBox3.TabStop = false;
			this.groupBox3.Text = "Measures Bar View";
			// 
			// groupBox_Measure_2
			// 
			this.groupBox_Measure_2.Controls.Add(this.checkBox_PathRange_2);
			this.groupBox_Measure_2.Controls.Add(this.checkBox_CoordinatesPosition_2);
			this.groupBox_Measure_2.Controls.Add(this.checkBox_CoordinatesValue_2);
			this.groupBox_Measure_2.Controls.Add(this.checkBox_DataRaw_2);
			this.groupBox_Measure_2.Controls.Add(this.checkBox_DataValue_2);
			this.groupBox_Measure_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_2.Location = new System.Drawing.Point(180, 22);
			this.groupBox_Measure_2.Name = "groupBox_Measure_2";
			this.groupBox_Measure_2.Size = new System.Drawing.Size(168, 128);
			this.groupBox_Measure_2.TabIndex = 3;
			this.groupBox_Measure_2.TabStop = false;
			this.groupBox_Measure_2.Text = "Cursor 2";
			// 
			// checkBox_PathRange_2
			// 
			this.checkBox_PathRange_2.AutoSize = true;
			this.checkBox_PathRange_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_PathRange_2.Location = new System.Drawing.Point(6, 105);
			this.checkBox_PathRange_2.Name = "checkBox_PathRange_2";
			this.checkBox_PathRange_2.Size = new System.Drawing.Size(105, 21);
			this.checkBox_PathRange_2.TabIndex = 0;
			this.checkBox_PathRange_2.Text = "Path Range";
			this.checkBox_PathRange_2.UseVisualStyleBackColor = true;
			this.checkBox_PathRange_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesPosition_2
			// 
			this.checkBox_CoordinatesPosition_2.AutoSize = true;
			this.checkBox_CoordinatesPosition_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesPosition_2.Location = new System.Drawing.Point(6, 45);
			this.checkBox_CoordinatesPosition_2.Name = "checkBox_CoordinatesPosition_2";
			this.checkBox_CoordinatesPosition_2.Size = new System.Drawing.Size(160, 21);
			this.checkBox_CoordinatesPosition_2.TabIndex = 0;
			this.checkBox_CoordinatesPosition_2.Text = "Coordinates Position";
			this.checkBox_CoordinatesPosition_2.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesPosition_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesValue_2
			// 
			this.checkBox_CoordinatesValue_2.AutoSize = true;
			this.checkBox_CoordinatesValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesValue_2.Location = new System.Drawing.Point(6, 25);
			this.checkBox_CoordinatesValue_2.Name = "checkBox_CoordinatesValue_2";
			this.checkBox_CoordinatesValue_2.Size = new System.Drawing.Size(146, 21);
			this.checkBox_CoordinatesValue_2.TabIndex = 0;
			this.checkBox_CoordinatesValue_2.Text = "Coordinates Value";
			this.checkBox_CoordinatesValue_2.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesValue_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataRaw_2
			// 
			this.checkBox_DataRaw_2.AutoSize = true;
			this.checkBox_DataRaw_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataRaw_2.Location = new System.Drawing.Point(6, 85);
			this.checkBox_DataRaw_2.Name = "checkBox_DataRaw_2";
			this.checkBox_DataRaw_2.Size = new System.Drawing.Size(91, 21);
			this.checkBox_DataRaw_2.TabIndex = 0;
			this.checkBox_DataRaw_2.Text = "Data Raw";
			this.checkBox_DataRaw_2.UseVisualStyleBackColor = true;
			this.checkBox_DataRaw_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataValue_2
			// 
			this.checkBox_DataValue_2.AutoSize = true;
			this.checkBox_DataValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataValue_2.Location = new System.Drawing.Point(6, 65);
			this.checkBox_DataValue_2.Name = "checkBox_DataValue_2";
			this.checkBox_DataValue_2.Size = new System.Drawing.Size(100, 21);
			this.checkBox_DataValue_2.TabIndex = 0;
			this.checkBox_DataValue_2.Text = "Data Value";
			this.checkBox_DataValue_2.UseVisualStyleBackColor = true;
			this.checkBox_DataValue_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_Measure_1
			// 
			this.groupBox_Measure_1.Controls.Add(this.checkBox_DataRaw_1);
			this.groupBox_Measure_1.Controls.Add(this.checkBox_CoordinatesPosition_1);
			this.groupBox_Measure_1.Controls.Add(this.checkBox_PathRange_1);
			this.groupBox_Measure_1.Controls.Add(this.checkBox_CoordinatesValue_1);
			this.groupBox_Measure_1.Controls.Add(this.checkBox_DataValue_1);
			this.groupBox_Measure_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_1.Location = new System.Drawing.Point(6, 22);
			this.groupBox_Measure_1.Name = "groupBox_Measure_1";
			this.groupBox_Measure_1.Size = new System.Drawing.Size(168, 128);
			this.groupBox_Measure_1.TabIndex = 4;
			this.groupBox_Measure_1.TabStop = false;
			this.groupBox_Measure_1.Text = "Cursor 1";
			// 
			// checkBox_DataRaw_1
			// 
			this.checkBox_DataRaw_1.AutoSize = true;
			this.checkBox_DataRaw_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataRaw_1.Location = new System.Drawing.Point(6, 85);
			this.checkBox_DataRaw_1.Name = "checkBox_DataRaw_1";
			this.checkBox_DataRaw_1.Size = new System.Drawing.Size(91, 21);
			this.checkBox_DataRaw_1.TabIndex = 2;
			this.checkBox_DataRaw_1.Text = "Data Raw";
			this.checkBox_DataRaw_1.UseVisualStyleBackColor = true;
			this.checkBox_DataRaw_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesPosition_1
			// 
			this.checkBox_CoordinatesPosition_1.AutoSize = true;
			this.checkBox_CoordinatesPosition_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesPosition_1.Location = new System.Drawing.Point(6, 45);
			this.checkBox_CoordinatesPosition_1.Name = "checkBox_CoordinatesPosition_1";
			this.checkBox_CoordinatesPosition_1.Size = new System.Drawing.Size(160, 21);
			this.checkBox_CoordinatesPosition_1.TabIndex = 1;
			this.checkBox_CoordinatesPosition_1.Text = "Coordinates Position";
			this.checkBox_CoordinatesPosition_1.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesPosition_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_PathRange_1
			// 
			this.checkBox_PathRange_1.AutoSize = true;
			this.checkBox_PathRange_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_PathRange_1.Location = new System.Drawing.Point(6, 105);
			this.checkBox_PathRange_1.Name = "checkBox_PathRange_1";
			this.checkBox_PathRange_1.Size = new System.Drawing.Size(105, 21);
			this.checkBox_PathRange_1.TabIndex = 0;
			this.checkBox_PathRange_1.Text = "Path Range";
			this.checkBox_PathRange_1.UseVisualStyleBackColor = true;
			this.checkBox_PathRange_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesValue_1
			// 
			this.checkBox_CoordinatesValue_1.AutoSize = true;
			this.checkBox_CoordinatesValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesValue_1.Location = new System.Drawing.Point(6, 25);
			this.checkBox_CoordinatesValue_1.Name = "checkBox_CoordinatesValue_1";
			this.checkBox_CoordinatesValue_1.Size = new System.Drawing.Size(146, 21);
			this.checkBox_CoordinatesValue_1.TabIndex = 0;
			this.checkBox_CoordinatesValue_1.Text = "Coordinates Value";
			this.checkBox_CoordinatesValue_1.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesValue_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataValue_1
			// 
			this.checkBox_DataValue_1.AutoSize = true;
			this.checkBox_DataValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataValue_1.Location = new System.Drawing.Point(6, 65);
			this.checkBox_DataValue_1.Name = "checkBox_DataValue_1";
			this.checkBox_DataValue_1.Size = new System.Drawing.Size(100, 21);
			this.checkBox_DataValue_1.TabIndex = 0;
			this.checkBox_DataValue_1.Text = "Data Value";
			this.checkBox_DataValue_1.UseVisualStyleBackColor = true;
			this.checkBox_DataValue_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox4
			// 
			this.groupBox4.Controls.Add(this.groupBox_MeasureCursor_1);
			this.groupBox4.Controls.Add(this.groupBox_MeasureCursor_2);
			this.groupBox4.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox4.Location = new System.Drawing.Point(12, 180);
			this.groupBox4.Name = "groupBox4";
			this.groupBox4.Size = new System.Drawing.Size(354, 193);
			this.groupBox4.TabIndex = 1;
			this.groupBox4.TabStop = false;
			this.groupBox4.Text = "Measures Cursor View";
			// 
			// groupBox_MeasureCursor_1
			// 
			this.groupBox_MeasureCursor_1.Controls.Add(this.radioButton_MeasureCursorPathRange_1);
			this.groupBox_MeasureCursor_1.Controls.Add(this.radioButton_MeasureCursorDataRaw_1);
			this.groupBox_MeasureCursor_1.Controls.Add(this.radioButton_MeasureCursorDataValue_1);
			this.groupBox_MeasureCursor_1.Controls.Add(this.radioButton_MeasureCursorCoordinatesPosition_1);
			this.groupBox_MeasureCursor_1.Controls.Add(this.radioButton_MeasureCursorCoordinatesValue_1);
			this.groupBox_MeasureCursor_1.Controls.Add(this.checkBox_MeasureCursorEnabled_1);
			this.groupBox_MeasureCursor_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureCursor_1.Location = new System.Drawing.Point(6, 30);
			this.groupBox_MeasureCursor_1.Name = "groupBox_MeasureCursor_1";
			this.groupBox_MeasureCursor_1.Size = new System.Drawing.Size(166, 155);
			this.groupBox_MeasureCursor_1.TabIndex = 1;
			this.groupBox_MeasureCursor_1.TabStop = false;
			this.groupBox_MeasureCursor_1.Text = "Cursor 1";
			// 
			// radioButton_MeasureCursorPathRange_1
			// 
			this.radioButton_MeasureCursorPathRange_1.AutoSize = true;
			this.radioButton_MeasureCursorPathRange_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorPathRange_1.Location = new System.Drawing.Point(6, 130);
			this.radioButton_MeasureCursorPathRange_1.Name = "radioButton_MeasureCursorPathRange_1";
			this.radioButton_MeasureCursorPathRange_1.Size = new System.Drawing.Size(104, 21);
			this.radioButton_MeasureCursorPathRange_1.TabIndex = 3;
			this.radioButton_MeasureCursorPathRange_1.TabStop = true;
			this.radioButton_MeasureCursorPathRange_1.Text = "Path Range";
			this.radioButton_MeasureCursorPathRange_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataRaw_1
			// 
			this.radioButton_MeasureCursorDataRaw_1.AutoSize = true;
			this.radioButton_MeasureCursorDataRaw_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataRaw_1.Location = new System.Drawing.Point(6, 110);
			this.radioButton_MeasureCursorDataRaw_1.Name = "radioButton_MeasureCursorDataRaw_1";
			this.radioButton_MeasureCursorDataRaw_1.Size = new System.Drawing.Size(90, 21);
			this.radioButton_MeasureCursorDataRaw_1.TabIndex = 3;
			this.radioButton_MeasureCursorDataRaw_1.TabStop = true;
			this.radioButton_MeasureCursorDataRaw_1.Text = "Data Raw";
			this.radioButton_MeasureCursorDataRaw_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataValue_1
			// 
			this.radioButton_MeasureCursorDataValue_1.AutoSize = true;
			this.radioButton_MeasureCursorDataValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataValue_1.Location = new System.Drawing.Point(6, 90);
			this.radioButton_MeasureCursorDataValue_1.Name = "radioButton_MeasureCursorDataValue_1";
			this.radioButton_MeasureCursorDataValue_1.Size = new System.Drawing.Size(99, 21);
			this.radioButton_MeasureCursorDataValue_1.TabIndex = 3;
			this.radioButton_MeasureCursorDataValue_1.TabStop = true;
			this.radioButton_MeasureCursorDataValue_1.Text = "Data Value";
			this.radioButton_MeasureCursorDataValue_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesPosition_1
			// 
			this.radioButton_MeasureCursorCoordinatesPosition_1.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesPosition_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesPosition_1.Location = new System.Drawing.Point(6, 70);
			this.radioButton_MeasureCursorCoordinatesPosition_1.Name = "radioButton_MeasureCursorCoordinatesPosition_1";
			this.radioButton_MeasureCursorCoordinatesPosition_1.Size = new System.Drawing.Size(145, 21);
			this.radioButton_MeasureCursorCoordinatesPosition_1.TabIndex = 3;
			this.radioButton_MeasureCursorCoordinatesPosition_1.TabStop = true;
			this.radioButton_MeasureCursorCoordinatesPosition_1.Text = "Coordinates Value";
			this.radioButton_MeasureCursorCoordinatesPosition_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesValue_1
			// 
			this.radioButton_MeasureCursorCoordinatesValue_1.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesValue_1.Location = new System.Drawing.Point(6, 50);
			this.radioButton_MeasureCursorCoordinatesValue_1.Name = "radioButton_MeasureCursorCoordinatesValue_1";
			this.radioButton_MeasureCursorCoordinatesValue_1.Size = new System.Drawing.Size(145, 21);
			this.radioButton_MeasureCursorCoordinatesValue_1.TabIndex = 3;
			this.radioButton_MeasureCursorCoordinatesValue_1.TabStop = true;
			this.radioButton_MeasureCursorCoordinatesValue_1.Text = "Coordinates Value";
			this.radioButton_MeasureCursorCoordinatesValue_1.UseVisualStyleBackColor = true;
			// 
			// checkBox_MeasureCursorEnabled_1
			// 
			this.checkBox_MeasureCursorEnabled_1.AutoSize = true;
			this.checkBox_MeasureCursorEnabled_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_MeasureCursorEnabled_1.Location = new System.Drawing.Point(6, 25);
			this.checkBox_MeasureCursorEnabled_1.Name = "checkBox_MeasureCursorEnabled_1";
			this.checkBox_MeasureCursorEnabled_1.Size = new System.Drawing.Size(82, 21);
			this.checkBox_MeasureCursorEnabled_1.TabIndex = 0;
			this.checkBox_MeasureCursorEnabled_1.Text = "Enabled";
			this.checkBox_MeasureCursorEnabled_1.UseVisualStyleBackColor = true;
			this.checkBox_MeasureCursorEnabled_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_MeasureCursor_2
			// 
			this.groupBox_MeasureCursor_2.Controls.Add(this.radioButton_MeasureCursorPathRange_2);
			this.groupBox_MeasureCursor_2.Controls.Add(this.radioButton_MeasureCursorDataRaw_2);
			this.groupBox_MeasureCursor_2.Controls.Add(this.radioButton_MeasureCursorDataValue_2);
			this.groupBox_MeasureCursor_2.Controls.Add(this.radioButton_MeasureCursorCoordinatesPosition_2);
			this.groupBox_MeasureCursor_2.Controls.Add(this.radioButton_MeasureCursorCoordinatesValue_2);
			this.groupBox_MeasureCursor_2.Controls.Add(this.checkBox_MeasureCursorEnabled_2);
			this.groupBox_MeasureCursor_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureCursor_2.Location = new System.Drawing.Point(180, 30);
			this.groupBox_MeasureCursor_2.Name = "groupBox_MeasureCursor_2";
			this.groupBox_MeasureCursor_2.Size = new System.Drawing.Size(168, 155);
			this.groupBox_MeasureCursor_2.TabIndex = 1;
			this.groupBox_MeasureCursor_2.TabStop = false;
			this.groupBox_MeasureCursor_2.Text = "Cursor 2";
			// 
			// radioButton_MeasureCursorPathRange_2
			// 
			this.radioButton_MeasureCursorPathRange_2.AutoSize = true;
			this.radioButton_MeasureCursorPathRange_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorPathRange_2.Location = new System.Drawing.Point(6, 130);
			this.radioButton_MeasureCursorPathRange_2.Name = "radioButton_MeasureCursorPathRange_2";
			this.radioButton_MeasureCursorPathRange_2.Size = new System.Drawing.Size(104, 21);
			this.radioButton_MeasureCursorPathRange_2.TabIndex = 3;
			this.radioButton_MeasureCursorPathRange_2.TabStop = true;
			this.radioButton_MeasureCursorPathRange_2.Text = "Path Range";
			this.radioButton_MeasureCursorPathRange_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataRaw_2
			// 
			this.radioButton_MeasureCursorDataRaw_2.AutoSize = true;
			this.radioButton_MeasureCursorDataRaw_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataRaw_2.Location = new System.Drawing.Point(6, 110);
			this.radioButton_MeasureCursorDataRaw_2.Name = "radioButton_MeasureCursorDataRaw_2";
			this.radioButton_MeasureCursorDataRaw_2.Size = new System.Drawing.Size(90, 21);
			this.radioButton_MeasureCursorDataRaw_2.TabIndex = 3;
			this.radioButton_MeasureCursorDataRaw_2.TabStop = true;
			this.radioButton_MeasureCursorDataRaw_2.Text = "Data Raw";
			this.radioButton_MeasureCursorDataRaw_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataValue_2
			// 
			this.radioButton_MeasureCursorDataValue_2.AutoSize = true;
			this.radioButton_MeasureCursorDataValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataValue_2.Location = new System.Drawing.Point(6, 90);
			this.radioButton_MeasureCursorDataValue_2.Name = "radioButton_MeasureCursorDataValue_2";
			this.radioButton_MeasureCursorDataValue_2.Size = new System.Drawing.Size(99, 21);
			this.radioButton_MeasureCursorDataValue_2.TabIndex = 3;
			this.radioButton_MeasureCursorDataValue_2.TabStop = true;
			this.radioButton_MeasureCursorDataValue_2.Text = "Data Value";
			this.radioButton_MeasureCursorDataValue_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesPosition_2
			// 
			this.radioButton_MeasureCursorCoordinatesPosition_2.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesPosition_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesPosition_2.Location = new System.Drawing.Point(6, 70);
			this.radioButton_MeasureCursorCoordinatesPosition_2.Name = "radioButton_MeasureCursorCoordinatesPosition_2";
			this.radioButton_MeasureCursorCoordinatesPosition_2.Size = new System.Drawing.Size(159, 21);
			this.radioButton_MeasureCursorCoordinatesPosition_2.TabIndex = 3;
			this.radioButton_MeasureCursorCoordinatesPosition_2.TabStop = true;
			this.radioButton_MeasureCursorCoordinatesPosition_2.Text = "Coordinates Position";
			this.radioButton_MeasureCursorCoordinatesPosition_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesValue_2
			// 
			this.radioButton_MeasureCursorCoordinatesValue_2.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesValue_2.Location = new System.Drawing.Point(6, 50);
			this.radioButton_MeasureCursorCoordinatesValue_2.Name = "radioButton_MeasureCursorCoordinatesValue_2";
			this.radioButton_MeasureCursorCoordinatesValue_2.Size = new System.Drawing.Size(145, 21);
			this.radioButton_MeasureCursorCoordinatesValue_2.TabIndex = 3;
			this.radioButton_MeasureCursorCoordinatesValue_2.TabStop = true;
			this.radioButton_MeasureCursorCoordinatesValue_2.Text = "Coordinates Value";
			this.radioButton_MeasureCursorCoordinatesValue_2.UseVisualStyleBackColor = true;
			this.radioButton_MeasureCursorCoordinatesValue_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_MeasureCursorEnabled_2
			// 
			this.checkBox_MeasureCursorEnabled_2.AutoSize = true;
			this.checkBox_MeasureCursorEnabled_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_MeasureCursorEnabled_2.Location = new System.Drawing.Point(6, 25);
			this.checkBox_MeasureCursorEnabled_2.Name = "checkBox_MeasureCursorEnabled_2";
			this.checkBox_MeasureCursorEnabled_2.Size = new System.Drawing.Size(82, 21);
			this.checkBox_MeasureCursorEnabled_2.TabIndex = 0;
			this.checkBox_MeasureCursorEnabled_2.Text = "Enabled";
			this.checkBox_MeasureCursorEnabled_2.UseVisualStyleBackColor = true;
			this.checkBox_MeasureCursorEnabled_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox9
			// 
			this.groupBox9.Controls.Add(this.groupBox_Cursor_2);
			this.groupBox9.Controls.Add(this.groupBox_Cursor_1);
			this.groupBox9.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox9.Location = new System.Drawing.Point(372, 13);
			this.groupBox9.Name = "groupBox9";
			this.groupBox9.Size = new System.Drawing.Size(267, 156);
			this.groupBox9.TabIndex = 4;
			this.groupBox9.TabStop = false;
			this.groupBox9.Text = "Measure Cursors Style";
			// 
			// groupBox_Cursor_2
			// 
			this.groupBox_Cursor_2.Controls.Add(this.label2);
			this.groupBox_Cursor_2.Controls.Add(this.numericUpDown_CursorWidth_2);
			this.groupBox_Cursor_2.Controls.Add(this.panel_CursorColor_2);
			this.groupBox_Cursor_2.Controls.Add(this.checkBox_CursorEnabled_2);
			this.groupBox_Cursor_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Cursor_2.Location = new System.Drawing.Point(137, 30);
			this.groupBox_Cursor_2.Name = "groupBox_Cursor_2";
			this.groupBox_Cursor_2.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Cursor_2.TabIndex = 5;
			this.groupBox_Cursor_2.TabStop = false;
			this.groupBox_Cursor_2.Text = "Cursor 2";
			// 
			// label2
			// 
			this.label2.AutoSize = true;
			this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label2.Location = new System.Drawing.Point(6, 80);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(44, 17);
			this.label2.TabIndex = 4;
			this.label2.Text = "Width";
			// 
			// numericUpDown_CursorWidth_2
			// 
			this.numericUpDown_CursorWidth_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_CursorWidth_2.Location = new System.Drawing.Point(56, 78);
			this.numericUpDown_CursorWidth_2.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_CursorWidth_2.Name = "numericUpDown_CursorWidth_2";
			this.numericUpDown_CursorWidth_2.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_CursorWidth_2.TabIndex = 3;
			this.numericUpDown_CursorWidth_2.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_CursorWidth_2.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_CursorColor_2
			// 
			this.panel_CursorColor_2.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_CursorColor_2.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_CursorColor_2.Location = new System.Drawing.Point(7, 52);
			this.panel_CursorColor_2.Name = "panel_CursorColor_2";
			this.panel_CursorColor_2.Size = new System.Drawing.Size(105, 20);
			this.panel_CursorColor_2.TabIndex = 1;
			this.panel_CursorColor_2.DoubleClick += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_CursorEnabled_2
			// 
			this.checkBox_CursorEnabled_2.AutoSize = true;
			this.checkBox_CursorEnabled_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CursorEnabled_2.Location = new System.Drawing.Point(6, 25);
			this.checkBox_CursorEnabled_2.Name = "checkBox_CursorEnabled_2";
			this.checkBox_CursorEnabled_2.Size = new System.Drawing.Size(82, 21);
			this.checkBox_CursorEnabled_2.TabIndex = 0;
			this.checkBox_CursorEnabled_2.Text = "Enabled";
			this.checkBox_CursorEnabled_2.UseVisualStyleBackColor = true;
			this.checkBox_CursorEnabled_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_Cursor_1
			// 
			this.groupBox_Cursor_1.Controls.Add(this.label1);
			this.groupBox_Cursor_1.Controls.Add(this.numericUpDown_CursorWidth_1);
			this.groupBox_Cursor_1.Controls.Add(this.panel_CursorColor_1);
			this.groupBox_Cursor_1.Controls.Add(this.checkBox_CursorEnabled_1);
			this.groupBox_Cursor_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Cursor_1.Location = new System.Drawing.Point(10, 30);
			this.groupBox_Cursor_1.Name = "groupBox_Cursor_1";
			this.groupBox_Cursor_1.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Cursor_1.TabIndex = 4;
			this.groupBox_Cursor_1.TabStop = false;
			this.groupBox_Cursor_1.Text = "Cursor 2";
			// 
			// label1
			// 
			this.label1.AutoSize = true;
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label1.Location = new System.Drawing.Point(6, 80);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(44, 17);
			this.label1.TabIndex = 4;
			this.label1.Text = "Width";
			// 
			// numericUpDown_CursorWidth_1
			// 
			this.numericUpDown_CursorWidth_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_CursorWidth_1.Location = new System.Drawing.Point(56, 78);
			this.numericUpDown_CursorWidth_1.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_CursorWidth_1.Name = "numericUpDown_CursorWidth_1";
			this.numericUpDown_CursorWidth_1.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_CursorWidth_1.TabIndex = 3;
			this.numericUpDown_CursorWidth_1.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_CursorWidth_1.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_CursorColor_1
			// 
			this.panel_CursorColor_1.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_CursorColor_1.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_CursorColor_1.Location = new System.Drawing.Point(7, 52);
			this.panel_CursorColor_1.Name = "panel_CursorColor_1";
			this.panel_CursorColor_1.Size = new System.Drawing.Size(105, 20);
			this.panel_CursorColor_1.TabIndex = 1;
			this.panel_CursorColor_1.DoubleClick += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_CursorEnabled_1
			// 
			this.checkBox_CursorEnabled_1.AutoSize = true;
			this.checkBox_CursorEnabled_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CursorEnabled_1.Location = new System.Drawing.Point(6, 25);
			this.checkBox_CursorEnabled_1.Name = "checkBox_CursorEnabled_1";
			this.checkBox_CursorEnabled_1.Size = new System.Drawing.Size(82, 21);
			this.checkBox_CursorEnabled_1.TabIndex = 0;
			this.checkBox_CursorEnabled_1.Text = "Enabled";
			this.checkBox_CursorEnabled_1.UseVisualStyleBackColor = true;
			this.checkBox_CursorEnabled_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_SelectorCursor
			// 
			this.groupBox_SelectorCursor.Controls.Add(this.label4);
			this.groupBox_SelectorCursor.Controls.Add(this.numericUpDown_SelectorCursorWidth);
			this.groupBox_SelectorCursor.Controls.Add(this.panel_SelectorCursorColor);
			this.groupBox_SelectorCursor.Controls.Add(this.checkBox_SelectorCursor);
			this.groupBox_SelectorCursor.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_SelectorCursor.Location = new System.Drawing.Point(372, 180);
			this.groupBox_SelectorCursor.Name = "groupBox_SelectorCursor";
			this.groupBox_SelectorCursor.Size = new System.Drawing.Size(267, 108);
			this.groupBox_SelectorCursor.TabIndex = 5;
			this.groupBox_SelectorCursor.TabStop = false;
			this.groupBox_SelectorCursor.Text = "Selector Cursors Style";
			// 
			// label4
			// 
			this.label4.AutoSize = true;
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label4.Location = new System.Drawing.Point(14, 80);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(44, 17);
			this.label4.TabIndex = 8;
			this.label4.Text = "Width";
			// 
			// numericUpDown_SelectorCursorWidth
			// 
			this.numericUpDown_SelectorCursorWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_SelectorCursorWidth.Location = new System.Drawing.Point(66, 78);
			this.numericUpDown_SelectorCursorWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_SelectorCursorWidth.Name = "numericUpDown_SelectorCursorWidth";
			this.numericUpDown_SelectorCursorWidth.Size = new System.Drawing.Size(182, 22);
			this.numericUpDown_SelectorCursorWidth.TabIndex = 7;
			this.numericUpDown_SelectorCursorWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_SelectorCursorWidth.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_SelectorCursorColor
			// 
			this.panel_SelectorCursorColor.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_SelectorCursorColor.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_SelectorCursorColor.Location = new System.Drawing.Point(15, 52);
			this.panel_SelectorCursorColor.Name = "panel_SelectorCursorColor";
			this.panel_SelectorCursorColor.Size = new System.Drawing.Size(234, 20);
			this.panel_SelectorCursorColor.TabIndex = 6;
			this.panel_SelectorCursorColor.DoubleClick += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_SelectorCursor
			// 
			this.checkBox_SelectorCursor.AutoSize = true;
			this.checkBox_SelectorCursor.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_SelectorCursor.Location = new System.Drawing.Point(14, 25);
			this.checkBox_SelectorCursor.Name = "checkBox_SelectorCursor";
			this.checkBox_SelectorCursor.Size = new System.Drawing.Size(82, 21);
			this.checkBox_SelectorCursor.TabIndex = 5;
			this.checkBox_SelectorCursor.Text = "Enabled";
			this.checkBox_SelectorCursor.UseVisualStyleBackColor = true;
			this.checkBox_SelectorCursor.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// textBox_CoordinatesValue
			// 
			this.textBox_CoordinatesValue.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_CoordinatesValue.Location = new System.Drawing.Point(12, 379);
			this.textBox_CoordinatesValue.Name = "textBox_CoordinatesValue";
			this.textBox_CoordinatesValue.Size = new System.Drawing.Size(627, 26);
			this.textBox_CoordinatesValue.TabIndex = 6;
			this.textBox_CoordinatesValue.Text = "Coordinates Value";
			this.textBox_CoordinatesValue.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_CoordinatesValue.TextChanged += new System.EventHandler(this.textBox_CoordinatesValue_TextChanged);
			this.textBox_CoordinatesValue.DoubleClick += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_DataValue
			// 
			this.textBox_DataValue.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_DataValue.Location = new System.Drawing.Point(12, 443);
			this.textBox_DataValue.Name = "textBox_DataValue";
			this.textBox_DataValue.Size = new System.Drawing.Size(627, 26);
			this.textBox_DataValue.TabIndex = 6;
			this.textBox_DataValue.Text = "Data Value";
			this.textBox_DataValue.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_DataValue.DoubleClick += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_PathRange
			// 
			this.textBox_PathRange.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_PathRange.Location = new System.Drawing.Point(12, 507);
			this.textBox_PathRange.Name = "textBox_PathRange";
			this.textBox_PathRange.Size = new System.Drawing.Size(627, 26);
			this.textBox_PathRange.TabIndex = 6;
			this.textBox_PathRange.Text = "Path Range";
			this.textBox_PathRange.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_PathRange.DoubleClick += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_CoordinatesPosition
			// 
			this.textBox_CoordinatesPosition.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_CoordinatesPosition.Location = new System.Drawing.Point(12, 411);
			this.textBox_CoordinatesPosition.Name = "textBox_CoordinatesPosition";
			this.textBox_CoordinatesPosition.Size = new System.Drawing.Size(627, 26);
			this.textBox_CoordinatesPosition.TabIndex = 6;
			this.textBox_CoordinatesPosition.Text = "Coordinates Position";
			this.textBox_CoordinatesPosition.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_CoordinatesPosition.DoubleClick += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_DataRaw
			// 
			this.textBox_DataRaw.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_DataRaw.Location = new System.Drawing.Point(11, 475);
			this.textBox_DataRaw.Name = "textBox_DataRaw";
			this.textBox_DataRaw.Size = new System.Drawing.Size(627, 26);
			this.textBox_DataRaw.TabIndex = 6;
			this.textBox_DataRaw.Text = "Data Raw";
			this.textBox_DataRaw.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_DataRaw.DoubleClick += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// FormConfig
			// 
			this.ClientSize = new System.Drawing.Size(650, 553);
			this.Controls.Add(this.textBox_PathRange);
			this.Controls.Add(this.textBox_DataRaw);
			this.Controls.Add(this.textBox_DataValue);
			this.Controls.Add(this.textBox_CoordinatesPosition);
			this.Controls.Add(this.textBox_CoordinatesValue);
			this.Controls.Add(this.groupBox_SelectorCursor);
			this.Controls.Add(this.groupBox9);
			this.Controls.Add(this.groupBox4);
			this.Controls.Add(this.groupBox3);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
			this.Name = "FormConfig";
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormConfig_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormConfig_FormClosed);
			this.Shown += new System.EventHandler(this.FormConfig_Shown);
			this.groupBox3.ResumeLayout(false);
			this.groupBox_Measure_2.ResumeLayout(false);
			this.groupBox_Measure_2.PerformLayout();
			this.groupBox_Measure_1.ResumeLayout(false);
			this.groupBox_Measure_1.PerformLayout();
			this.groupBox4.ResumeLayout(false);
			this.groupBox_MeasureCursor_1.ResumeLayout(false);
			this.groupBox_MeasureCursor_1.PerformLayout();
			this.groupBox_MeasureCursor_2.ResumeLayout(false);
			this.groupBox_MeasureCursor_2.PerformLayout();
			this.groupBox9.ResumeLayout(false);
			this.groupBox_Cursor_2.ResumeLayout(false);
			this.groupBox_Cursor_2.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).EndInit();
			this.groupBox_Cursor_1.ResumeLayout(false);
			this.groupBox_Cursor_1.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).EndInit();
			this.groupBox_SelectorCursor.ResumeLayout(false);
			this.groupBox_SelectorCursor.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SelectorCursorWidth)).EndInit();
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		public void UpdateControls()
		{
			bool enabled;
			Color color;
			bool gui_controls_enabled = gui_controls_enabled_;

			gui_controls_enabled_ = false;

			if (image_.MeasureCursor_1 != null)
			{
				textBox_CoordinatesValue.Font = image_.MeasureCursor_1.FontMeasure_CoordinatesValue;
				textBox_CoordinatesPosition.Font = image_.MeasureCursor_1.FontMeasure_CoordinatesPosition;
				textBox_DataValue.Font = image_.MeasureCursor_1.FontMeasure_DataValue;
				textBox_DataRaw.Font = image_.MeasureCursor_1.FontMeasure_DataRaw;
				textBox_PathRange.Font = image_.MeasureCursor_1.FontMeasure_PathRange;
			}
			else if (image_.MeasureCursor_2 != null)
			{
				textBox_CoordinatesValue.Font = image_.MeasureCursor_2.FontMeasure_CoordinatesValue;
				textBox_CoordinatesPosition.Font = image_.MeasureCursor_2.FontMeasure_CoordinatesPosition;
				textBox_DataValue.Font = image_.MeasureCursor_2.FontMeasure_DataValue;
				textBox_DataRaw.Font = image_.MeasureCursor_2.FontMeasure_DataRaw;
				textBox_PathRange.Font = image_.MeasureCursor_2.FontMeasure_PathRange;
			}

			if (image_.MeasureCursor_1 != null)
			{
				enabled = image_.MeasureCursor_1.Enabled;
				color = image_.MeasureCursor_1.Color;

				groupBox_Measure_1.ForeColor = color;
				checkBox_CoordinatesValue_1.ForeColor = color;
				checkBox_CoordinatesPosition_1.ForeColor = color;
				checkBox_DataValue_1.ForeColor = color;
				checkBox_DataRaw_1.ForeColor = color;
				checkBox_PathRange_1.ForeColor = color;

				groupBox_MeasureCursor_1.ForeColor = color;
				checkBox_MeasureCursorEnabled_1.ForeColor = color;
				radioButton_MeasureCursorCoordinatesValue_1.ForeColor = color;
				radioButton_MeasureCursorCoordinatesPosition_1.ForeColor = color;
				radioButton_MeasureCursorDataValue_1.ForeColor = color;
				radioButton_MeasureCursorDataRaw_1.ForeColor = color;
				radioButton_MeasureCursorPathRange_1.ForeColor = color;

				checkBox_CursorEnabled_1.ForeColor = color;
				panel_CursorColor_1.BackColor = color;
				numericUpDown_CursorWidth_1.ForeColor = color;
				numericUpDown_CursorWidth_1.Value = image_.MeasureCursor_1.SizePen;

				checkBox_CursorEnabled_1.Checked = enabled;

				checkBox_CoordinatesValue_1.Checked = image_.MeasureCursor_1.EnableMeasure_CoordinatesValue;
				checkBox_CoordinatesPosition_1.Checked = image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition;
				checkBox_DataValue_1.Checked = image_.MeasureCursor_1.EnableMeasure_DataValue;
				checkBox_DataRaw_1.Checked = image_.MeasureCursor_1.EnableMeasure_DataRaw;
				checkBox_PathRange_1.Checked = image_.MeasureCursor_1.EnableMeasure_PathRange;

				checkBox_CoordinatesValue_1.Enabled = enabled;
				checkBox_CoordinatesPosition_1.Enabled = enabled;
				checkBox_DataValue_1.Enabled = enabled;
				checkBox_DataRaw_1.Enabled = enabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_1.Enabled = false;
				else checkBox_PathRange_1.Enabled = enabled;

				checkBox_MeasureCursorEnabled_1.Enabled = enabled;
				radioButton_MeasureCursorCoordinatesValue_1.Enabled = enabled;
				radioButton_MeasureCursorCoordinatesPosition_1.Enabled = enabled;
				radioButton_MeasureCursorDataValue_1.Enabled = enabled;
				radioButton_MeasureCursorDataRaw_1.Enabled = enabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) radioButton_MeasureCursorPathRange_1.Enabled = false;
				else radioButton_MeasureCursorPathRange_1.Enabled = enabled;

				panel_CursorColor_1.Enabled = enabled;
				numericUpDown_CursorWidth_1.Enabled = enabled;
			}

			if (image_.MeasureCursor_2 != null)
			{
				enabled = image_.MeasureCursor_2.Enabled;
				color = image_.MeasureCursor_2.Color;

				groupBox_Measure_2.ForeColor = color;
				checkBox_CoordinatesValue_2.ForeColor = color;
				checkBox_CoordinatesPosition_2.ForeColor = color;
				checkBox_DataValue_2.ForeColor = color;
				checkBox_DataRaw_2.ForeColor = color;
				checkBox_PathRange_2.ForeColor = color;

				groupBox_MeasureCursor_2.ForeColor = color;
				checkBox_MeasureCursorEnabled_2.ForeColor = color;
				radioButton_MeasureCursorCoordinatesValue_2.ForeColor = color;
				radioButton_MeasureCursorCoordinatesPosition_2.ForeColor = color;
				radioButton_MeasureCursorDataValue_2.ForeColor = color;
				radioButton_MeasureCursorDataRaw_2.ForeColor = color;
				radioButton_MeasureCursorPathRange_2.ForeColor = color;

				checkBox_CursorEnabled_2.ForeColor = color;
				panel_CursorColor_2.BackColor = color;
				numericUpDown_CursorWidth_2.ForeColor = color;
				numericUpDown_CursorWidth_2.Value = image_.MeasureCursor_2.SizePen;

				checkBox_CursorEnabled_2.Checked = enabled;

				checkBox_CoordinatesValue_2.Checked = image_.MeasureCursor_2.EnableMeasure_CoordinatesValue;
				checkBox_CoordinatesPosition_2.Checked = image_.MeasureCursor_2.EnableMeasure_CoordinatesPosition;
				checkBox_DataValue_2.Checked = image_.MeasureCursor_2.EnableMeasure_DataValue;
				checkBox_DataRaw_2.Checked = image_.MeasureCursor_2.EnableMeasure_DataRaw;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_2.Checked = false;
				else checkBox_PathRange_2.Checked = image_.MeasureCursor_2.EnableMeasure_PathRange;

				checkBox_CoordinatesValue_2.Enabled = enabled;
				checkBox_CoordinatesPosition_2.Enabled = enabled;
				checkBox_DataValue_2.Enabled = enabled;
				checkBox_DataRaw_2.Enabled = enabled;
				checkBox_PathRange_2.Enabled = enabled;

				checkBox_MeasureCursorEnabled_2.Enabled = enabled;
				radioButton_MeasureCursorCoordinatesValue_2.Enabled = enabled;
				radioButton_MeasureCursorCoordinatesPosition_2.Enabled = enabled;
				radioButton_MeasureCursorDataValue_2.Enabled = enabled;
				radioButton_MeasureCursorDataRaw_2.Enabled = enabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) radioButton_MeasureCursorPathRange_2.Enabled = false;
				else radioButton_MeasureCursorPathRange_2.Enabled = enabled;

				panel_CursorColor_2.Enabled = enabled;
				numericUpDown_CursorWidth_2.Enabled = enabled;
			}

			textBox_CoordinatesPosition.Top = textBox_CoordinatesValue.Bottom + 3;
			textBox_DataValue.Top = textBox_CoordinatesPosition.Bottom + 3;
			textBox_DataRaw.Top = textBox_DataValue.Bottom + 3;
			textBox_PathRange.Top = textBox_DataValue.Bottom + 3;
			Height = textBox_PathRange.Bottom + 50;

			gui_controls_enabled_ = gui_controls_enabled;

		}

		public void UpdateConfig()
		{
			if (image_.MeasureCursor_1 != null)
			{
				image_.MeasureCursor_1.Enabled = checkBox_CursorEnabled_1.Checked;
				image_.MeasureCursor_1.FontMeasure_CoordinatesValue = textBox_CoordinatesValue.Font;
				image_.MeasureCursor_1.FontMeasure_CoordinatesPosition = textBox_CoordinatesPosition.Font;
				image_.MeasureCursor_1.FontMeasure_DataValue = textBox_DataValue.Font;
				image_.MeasureCursor_1.FontMeasure_DataRaw = textBox_DataRaw.Font;
				image_.MeasureCursor_1.FontMeasure_PathRange = textBox_PathRange.Font;
				image_.MeasureCursor_1.SetColor(panel_CursorColor_1.BackColor);
				image_.MeasureCursor_1.SizePen = Convert.ToInt32(numericUpDown_CursorWidth_1.Value);

				image_.MeasureCursor_1.EnableMeasure_CoordinatesValue = checkBox_CoordinatesValue_1.Checked;
				image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition = checkBox_CoordinatesPosition_1.Checked;
				image_.MeasureCursor_1.EnableMeasure_DataValue = checkBox_DataValue_1.Checked;
				image_.MeasureCursor_1.EnableMeasure_DataRaw = checkBox_DataRaw_1.Checked;
				image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition = checkBox_DataRaw_1.Checked;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) image_.MeasureCursor_1.EnableMeasure_PathRange = false;
				else image_.MeasureCursor_1.EnableMeasure_PathRange = checkBox_PathRange_1.Checked;
			}

			if (image_.MeasureCursor_2 != null)
			{
				image_.MeasureCursor_2.Enabled = checkBox_CursorEnabled_2.Checked;
				image_.MeasureCursor_2.FontMeasure_CoordinatesValue = textBox_CoordinatesValue.Font;
				image_.MeasureCursor_2.FontMeasure_CoordinatesPosition = textBox_CoordinatesPosition.Font;
				image_.MeasureCursor_2.FontMeasure_DataValue = textBox_DataValue.Font;
				image_.MeasureCursor_2.FontMeasure_DataRaw = textBox_DataRaw.Font;
				image_.MeasureCursor_2.FontMeasure_PathRange = textBox_PathRange.Font;
				image_.MeasureCursor_2.SetColor(panel_CursorColor_2.BackColor);
				image_.MeasureCursor_2.SizePen = Convert.ToInt32(numericUpDown_CursorWidth_2.Value);

				image_.MeasureCursor_2.EnableMeasure_CoordinatesValue = checkBox_CoordinatesValue_2.Checked;
				image_.MeasureCursor_2.EnableMeasure_CoordinatesPosition = checkBox_CoordinatesPosition_2.Checked;
				image_.MeasureCursor_2.EnableMeasure_DataValue = checkBox_DataValue_2.Checked;
				image_.MeasureCursor_2.EnableMeasure_DataRaw = checkBox_DataRaw_2.Checked;
				image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition = checkBox_DataRaw_1.Checked;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) image_.MeasureCursor_2.EnableMeasure_PathRange = false;
				else image_.MeasureCursor_2.EnableMeasure_PathRange = checkBox_PathRange_2.Checked;
			}

			if (image_.MeasureDiffCursor != null)
			{
				image_.MeasureDiffCursor.Enabled = checkBox_CursorEnabled_1.Checked  && checkBox_CursorEnabled_2.Checked;
				image_.MeasureDiffCursor.FontMeasure_CoordinatesValue = textBox_CoordinatesValue.Font;
				image_.MeasureDiffCursor.FontMeasure_CoordinatesPosition = textBox_CoordinatesPosition.Font;
				image_.MeasureDiffCursor.FontMeasure_DataValue = textBox_DataValue.Font;
				image_.MeasureDiffCursor.FontMeasure_DataRaw = textBox_DataRaw.Font;
				image_.MeasureDiffCursor.FontMeasure_PathRange = textBox_PathRange.Font;
				//image_.MeasureDiffCursor.SetColor(panel_CursorColor_2.BackColor);
				//image_.MeasureDiffCursor.SizePen = Convert.ToInt32(numericUpDown_CursorWidth_2.Value);

				image_.MeasureDiffCursor.EnableMeasure_CoordinatesValue = checkBox_CoordinatesValue_1.Checked && checkBox_CoordinatesValue_2.Checked;
				image_.MeasureDiffCursor.EnableMeasure_CoordinatesPosition = checkBox_CoordinatesPosition_1.Checked && checkBox_CoordinatesPosition_2.Checked;
				image_.MeasureDiffCursor.EnableMeasure_DataValue = checkBox_DataValue_1.Checked && checkBox_DataValue_2.Checked;
				image_.MeasureDiffCursor.EnableMeasure_DataRaw = checkBox_DataRaw_1.Checked && checkBox_DataRaw_2.Checked;
				image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition = checkBox_DataRaw_1.Checked && checkBox_DataRaw_2.Checked;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) image_.MeasureDiffCursor.EnableMeasure_PathRange = false;
				else image_.MeasureDiffCursor.EnableMeasure_PathRange = checkBox_PathRange_1.Checked && checkBox_PathRange_2.Checked;
			}
			image_.UpdateCursorsConfig();
		}

		#region Event Handlers

		private void FormConfig_Shown(object sender, EventArgs e)
		{
			UpdateControls();
		}

		private void textBox_Font_DoubleClick(object sender, EventArgs e)
		{
			if (!gui_controls_enabled_) return;

			fontDialog.ShowColor = false;

			fontDialog.Font = ((TextBox)sender).Font;
			//fontDialog.Color = ((TextBox)sender).ForeColor;

			if (fontDialog.ShowDialog() != DialogResult.Cancel)
			{
				((TextBox)sender).Font = fontDialog.Font;
				//((TextBox)sender).ForeColor = fontDialog.Color;
			}
			UpdateConfig();
			UpdateControls();
		}

		private void panel_Color_DoubleClick(object sender, EventArgs e)
		{
			if (!gui_controls_enabled_) return;

			colorDialog.AllowFullOpen = false;
			// Allows the user to get help. (The default is false.)
			colorDialog.ShowHelp = true;
			// Sets the initial color select to the current text color.
			colorDialog.Color = ((Panel)sender).ForeColor;

			// Update the text box color if the user clicks OK 
			if (colorDialog.ShowDialog() == DialogResult.OK)
				((Panel)sender).BackColor = colorDialog.Color;

			UpdateConfig();
			UpdateControls();
		}

		private void ValueChanged(object sender, EventArgs e)
		{
			if (!gui_controls_enabled_) return;
			UpdateConfig();
			UpdateControls();
		}

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormConfig_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormConfig_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers

		private void textBox_CoordinatesValue_TextChanged(object sender, EventArgs e)
		{

		}
	}
}
