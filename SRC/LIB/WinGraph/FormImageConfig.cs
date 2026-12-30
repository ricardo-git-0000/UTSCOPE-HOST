using System;
using System.Drawing;
using System.Windows.Forms;
using System.Windows.Forms.VisualStyles;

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

    public partial class FormImageConfig : Form
	{
		#region Fields

		private GroupBox groupBox_MeasuresBarView;
		private GroupBox groupBox_MeasuresCursorsView;
		private ColorDialog colorDialog;
		private FontDialog fontDialog;
		private TextBox textBox_CoordinatesValue;
		private TextBox textBox_DataValue;
		private TextBox textBox_PathRange;
		private GroupBox groupBox_Measure_2_AlignHorizontal;
		private CheckBox checkBox_CoordinatesPosition_2;
		private CheckBox checkBox_CoordinatesValue_2;
		private CheckBox checkBox_DataRaw_2;
		private CheckBox checkBox_DataValue_2;
		private GroupBox groupBox_Measure_1_AlignHorizontal;
		private CheckBox checkBox_DataRaw_1;
		private CheckBox checkBox_CoordinatesPosition_1;
		private CheckBox checkBox_CoordinatesValue_1;
		private CheckBox checkBox_DataValue_1;
		private TextBox textBox_CoordinatesPosition;
		private TextBox textBox_DataRaw;

		CGraph_Image image_ = null;
		private GroupBox groupBox_Measure_Diff_AlignHorizontal;
		private CheckBox checkBox_CoordinatesPosition_Diff;
		private CheckBox checkBox_CoordinatesValue_Diff;
		private CheckBox checkBox_DataRaw_Diff;
		private CheckBox checkBox_DataValue_Diff;
		private CheckBox checkBox_Distance;
		private TextBox textBox_Distance;
		private CheckBox checkBox_PathRange_Diff;
		private CheckBox checkBox_PathRange_2;
		private CheckBox checkBox_PathRange_1;
		private Panel panel_MeasureCursorsStyle;
		private GroupBox groupBox_SelectorCursor_AlignHorizontal;
		private Label label4;
		private NumericUpDown numericUpDown_SelectorCursorWidth;
		private Panel panel_SelectorCursorColor;
		private CheckBox checkBox_SelectorCursor;
		private GroupBox groupBox_MeasureCursorsStyle_AlignHorizontal;
		private GroupBox groupBox_Cursor_Diff;
		private Label label3;
		private NumericUpDown numericUpDown_CursorWidth_Diff;
		private Panel panel_CursorColor_Diff;
		private CheckBox checkBox_CursorEnabled_Diff;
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
		private GroupBox groupBox_MeasureCursor_1_AlignHorizontal;
		private RadioButton radioButton_MeasureCursorPathRange_1;
		private RadioButton radioButton_MeasureCursorDataRaw_1;
		private RadioButton radioButton_MeasureCursorDataValue_1;
		private RadioButton radioButton_MeasureCursorCoordinatesPosition_1;
		private RadioButton radioButton_MeasureCursorCoordinatesValue_1;
		private CheckBox checkBox_MeasureCursorEnabled_1;
		private GroupBox groupBox_MeasureCursor_2_AlignHorizontal;
		private RadioButton radioButton_MeasureCursorPathRange_2;
		private RadioButton radioButton_MeasureCursorDataRaw_2;
		private RadioButton radioButton_MeasureCursorDataValue_2;
		private RadioButton radioButton_MeasureCursorCoordinatesPosition_2;
		private RadioButton radioButton_MeasureCursorCoordinatesValue_2;
		private CheckBox checkBox_MeasureCursorEnabled_2;
		private Button button_Default;
		bool gui_controls_enabled_ = true;
		private CheckBox checkBox_GateLinesEnabled;
		private CheckBox checkBox_GatePointsEnabled;
		private GroupBox groupBox_Gate;
		private Func<bool, Int32> set_gate_lines_enabled_ = null;
		private Func<bool, Int32> set_gate_points_enabled_ = null;
		private Func<bool> get_gate_lines_enabled_ = null;
		private Func<bool> get_gate_points_enabled_ = null;

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Members 

		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public FormImageConfig(CGraph_Image image)
        {
			image_ = image;
			InitializeComponent();
			UpdateRawDataMeasureEnabled();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void GateLinesEnabledFunction(Func<bool, Int32> set_function, Func<bool> get_function)
		{
			if (set_function != null)
			{
				set_gate_lines_enabled_ = set_function;
				//checkBox_GateLinesEnabled.Checked = gate_lines_enabled_ != null;
				UpdateMeasureControlsPosition();
			}
			if (get_function != null) get_gate_lines_enabled_ = get_function;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void GatePointsEnabledFunction(Func<bool, Int32> set_function, Func<bool> get_function)
		{
			if (set_function != null)
			{
				set_gate_points_enabled_ = set_function;
				//checkBox_GatePointsEnabled.Checked = gate_points_enabled_ != null;
				UpdateMeasureControlsPosition();
			}
			if (get_function != null) get_gate_points_enabled_ = get_function;
		}
		// -----------------------------------------------------------------------------
		/**
        
        */
		// -----------------------------------------------------------------------------
		public void UpdateRawDataMeasureEnabled()
		{
			if (image_ != null)
			{
				if (image_.MeasureCursor_1 != null)
				{
					checkBox_CoordinatesPosition_1.Enabled = image_.MeasureCursor_1.RawDataMeasureEnabled;
					checkBox_DataRaw_1.Enabled = image_.MeasureCursor_1.RawDataMeasureEnabled;
				}
				if (image_.MeasureCursor_2 != null)
				{
					checkBox_CoordinatesPosition_2.Enabled = image_.MeasureCursor_2.RawDataMeasureEnabled;
					checkBox_DataRaw_2.Enabled = image_.MeasureCursor_2.RawDataMeasureEnabled;
				}
				if (image_.MeasureCursor_1 != null && image_.MeasureCursor_2 != null)
				{
					checkBox_CoordinatesPosition_Diff.Enabled = image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
					checkBox_DataRaw_Diff.Enabled = image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
				}
				UpdateMeasureControlsPosition();
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdateMeasureControlsPosition()
		{
			Int32 top = 0;

			checkBox_PathRange_1.Visible = false;
			if (image_.MeasureCursor_1 != null && image_.MeasureCursor_1.RawDataMeasureEnabled)
			{
				checkBox_CoordinatesPosition_1.Visible = true;
				checkBox_DataRaw_1.Visible = true;
				groupBox_Measure_1_AlignHorizontal.Height = checkBox_DataRaw_1.Bottom + 5;
			}
			else
			{
				checkBox_CoordinatesPosition_1.Visible = false;
				checkBox_DataRaw_1.Visible = false;
				groupBox_Measure_1_AlignHorizontal.Height = checkBox_DataValue_1.Bottom + 5;
			}

			checkBox_PathRange_2.Visible = false;
			if (image_.MeasureCursor_2 != null && image_.MeasureCursor_2.RawDataMeasureEnabled)
			{
				checkBox_CoordinatesPosition_2.Visible = true;
				checkBox_DataRaw_2.Visible = true;
				groupBox_Measure_2_AlignHorizontal.Height = checkBox_DataRaw_2.Bottom + 5;
			}
			else
			{
				checkBox_CoordinatesPosition_2.Visible = false;
				checkBox_DataRaw_2.Visible = false;
				groupBox_Measure_2_AlignHorizontal.Height = checkBox_DataValue_2.Bottom + 5;
			}

			checkBox_PathRange_Diff.Visible = false;
			if (image_.MeasureCursor_1 != null && image_.MeasureCursor_2 != null && image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled)
			{
				checkBox_CoordinatesPosition_Diff.Visible = true;
				checkBox_DataRaw_Diff.Visible = true;
				groupBox_Measure_Diff_AlignHorizontal.Height = checkBox_DataRaw_Diff.Bottom + 5;
			}
			else
			{
				checkBox_CoordinatesPosition_Diff.Visible = false;
				checkBox_DataRaw_Diff.Visible = false;
				groupBox_Measure_Diff_AlignHorizontal.Height = checkBox_Distance.Bottom + 5;
			}

			groupBox_MeasuresBarView.Height = groupBox_Measure_Diff_AlignHorizontal.Bottom + 5;
			panel_MeasureCursorsStyle.Top = groupBox_MeasuresBarView.Bottom + 5;
			groupBox_MeasuresCursorsView.Top = panel_MeasureCursorsStyle.Bottom + 5;

			radioButton_MeasureCursorPathRange_1.Visible = false;
			if (image_.MeasureCursor_1 != null && image_.MeasureCursor_1.RawDataMeasureEnabled)
			{
				radioButton_MeasureCursorCoordinatesPosition_1.Visible = true;
				radioButton_MeasureCursorDataRaw_1.Visible = true;
				groupBox_MeasureCursor_1_AlignHorizontal.Height = radioButton_MeasureCursorDataRaw_1.Bottom + 5;
			}
			else
			{
				radioButton_MeasureCursorCoordinatesPosition_1.Visible = false;
				radioButton_MeasureCursorDataRaw_1.Visible = false;
				groupBox_MeasureCursor_1_AlignHorizontal.Height = radioButton_MeasureCursorDataValue_1.Bottom + 5;
			}

			radioButton_MeasureCursorPathRange_2.Visible = false;
			if (image_.MeasureCursor_2 != null && image_.MeasureCursor_2.RawDataMeasureEnabled)
			{
				radioButton_MeasureCursorCoordinatesPosition_2.Visible = true;
				radioButton_MeasureCursorDataRaw_2.Visible = true;
				groupBox_MeasureCursor_2_AlignHorizontal.Height = radioButton_MeasureCursorDataRaw_1.Bottom + 5;
			}
			else
			{
				radioButton_MeasureCursorCoordinatesPosition_2.Visible = false;
				radioButton_MeasureCursorDataRaw_2.Visible = false;
				groupBox_MeasureCursor_2_AlignHorizontal.Height = radioButton_MeasureCursorDataValue_2.Bottom + 5;
			}

			groupBox_MeasuresCursorsView.Height = groupBox_MeasureCursor_1_AlignHorizontal.Bottom + 5;

			if (set_gate_lines_enabled_ != null || set_gate_points_enabled_ != null)
			{
				groupBox_Gate.Visible = true;
				checkBox_GateLinesEnabled.Visible = set_gate_lines_enabled_ != null;
				checkBox_GatePointsEnabled.Visible = set_gate_points_enabled_ != null;
				groupBox_Gate.Top = groupBox_MeasuresCursorsView.Bottom + 5;
				top = groupBox_Gate.Bottom + 5;
			}
			else top = groupBox_MeasuresCursorsView.Bottom + 5;

			textBox_CoordinatesValue.Top = top;// groupBox_MeasuresCursorsView.Bottom + 5;
			textBox_DataValue.Top = textBox_CoordinatesValue.Bottom + 5;
			textBox_Distance.Top = textBox_DataValue.Bottom + 5;

			textBox_PathRange.Visible = false;
			if (image_.MeasureCursor_1 != null && image_.MeasureCursor_2 != null && image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled)
			{
				textBox_CoordinatesPosition.Visible = true;
				textBox_DataRaw.Visible = true;
				textBox_CoordinatesPosition.Top = textBox_Distance.Bottom + 5;
				textBox_DataRaw.Top = textBox_CoordinatesPosition.Bottom + 5;
				Height = textBox_DataRaw.Bottom + 35;
			}
			else
			{
				textBox_CoordinatesPosition.Visible = false;
				textBox_DataRaw.Visible = false;
				Height = textBox_Distance.Bottom + 35;
			}

			AlignHorizontalCenterControls(groupBox_MeasuresBarView);
			AlignHorizontalCenterControls(panel_MeasureCursorsStyle);
			AlignHorizontalCenterControls(groupBox_MeasuresCursorsView);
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
			this.groupBox_MeasuresBarView = new System.Windows.Forms.GroupBox();
			this.groupBox_Measure_Diff_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.checkBox_Distance = new System.Windows.Forms.CheckBox();
			this.checkBox_PathRange_Diff = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesPosition_Diff = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesValue_Diff = new System.Windows.Forms.CheckBox();
			this.checkBox_DataRaw_Diff = new System.Windows.Forms.CheckBox();
			this.checkBox_DataValue_Diff = new System.Windows.Forms.CheckBox();
			this.groupBox_Measure_2_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.checkBox_PathRange_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesPosition_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesValue_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataRaw_2 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataValue_2 = new System.Windows.Forms.CheckBox();
			this.groupBox_Measure_1_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.checkBox_DataRaw_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesPosition_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_PathRange_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_CoordinatesValue_1 = new System.Windows.Forms.CheckBox();
			this.checkBox_DataValue_1 = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasuresCursorsView = new System.Windows.Forms.GroupBox();
			this.groupBox_MeasureCursor_1_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.radioButton_MeasureCursorPathRange_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataRaw_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataValue_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesPosition_1 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesValue_1 = new System.Windows.Forms.RadioButton();
			this.checkBox_MeasureCursorEnabled_1 = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasureCursor_2_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.radioButton_MeasureCursorPathRange_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataRaw_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorDataValue_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesPosition_2 = new System.Windows.Forms.RadioButton();
			this.radioButton_MeasureCursorCoordinatesValue_2 = new System.Windows.Forms.RadioButton();
			this.checkBox_MeasureCursorEnabled_2 = new System.Windows.Forms.CheckBox();
			this.colorDialog = new System.Windows.Forms.ColorDialog();
			this.fontDialog = new System.Windows.Forms.FontDialog();
			this.textBox_CoordinatesValue = new System.Windows.Forms.TextBox();
			this.textBox_DataValue = new System.Windows.Forms.TextBox();
			this.textBox_PathRange = new System.Windows.Forms.TextBox();
			this.textBox_CoordinatesPosition = new System.Windows.Forms.TextBox();
			this.textBox_DataRaw = new System.Windows.Forms.TextBox();
			this.textBox_Distance = new System.Windows.Forms.TextBox();
			this.panel_MeasureCursorsStyle = new System.Windows.Forms.Panel();
			this.groupBox_SelectorCursor_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.label4 = new System.Windows.Forms.Label();
			this.numericUpDown_SelectorCursorWidth = new System.Windows.Forms.NumericUpDown();
			this.panel_SelectorCursorColor = new System.Windows.Forms.Panel();
			this.checkBox_SelectorCursor = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasureCursorsStyle_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.groupBox_Cursor_Diff = new System.Windows.Forms.GroupBox();
			this.label3 = new System.Windows.Forms.Label();
			this.numericUpDown_CursorWidth_Diff = new System.Windows.Forms.NumericUpDown();
			this.panel_CursorColor_Diff = new System.Windows.Forms.Panel();
			this.checkBox_CursorEnabled_Diff = new System.Windows.Forms.CheckBox();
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
			this.button_Default = new System.Windows.Forms.Button();
			this.checkBox_GateLinesEnabled = new System.Windows.Forms.CheckBox();
			this.checkBox_GatePointsEnabled = new System.Windows.Forms.CheckBox();
			this.groupBox_Gate = new System.Windows.Forms.GroupBox();
			this.groupBox_MeasuresBarView.SuspendLayout();
			this.groupBox_Measure_Diff_AlignHorizontal.SuspendLayout();
			this.groupBox_Measure_2_AlignHorizontal.SuspendLayout();
			this.groupBox_Measure_1_AlignHorizontal.SuspendLayout();
			this.groupBox_MeasuresCursorsView.SuspendLayout();
			this.groupBox_MeasureCursor_1_AlignHorizontal.SuspendLayout();
			this.groupBox_MeasureCursor_2_AlignHorizontal.SuspendLayout();
			this.panel_MeasureCursorsStyle.SuspendLayout();
			this.groupBox_SelectorCursor_AlignHorizontal.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SelectorCursorWidth)).BeginInit();
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.SuspendLayout();
			this.groupBox_Cursor_Diff.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_Diff)).BeginInit();
			this.groupBox_Cursor_2.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).BeginInit();
			this.groupBox_Cursor_1.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).BeginInit();
			this.groupBox_Gate.SuspendLayout();
			this.SuspendLayout();
			// 
			// groupBox_MeasuresBarView
			// 
			this.groupBox_MeasuresBarView.Controls.Add(this.groupBox_Measure_Diff_AlignHorizontal);
			this.groupBox_MeasuresBarView.Controls.Add(this.groupBox_Measure_2_AlignHorizontal);
			this.groupBox_MeasuresBarView.Controls.Add(this.groupBox_Measure_1_AlignHorizontal);
			this.groupBox_MeasuresBarView.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasuresBarView.Location = new System.Drawing.Point(12, 53);
			this.groupBox_MeasuresBarView.Name = "groupBox_MeasuresBarView";
			this.groupBox_MeasuresBarView.Size = new System.Drawing.Size(580, 186);
			this.groupBox_MeasuresBarView.TabIndex = 1;
			this.groupBox_MeasuresBarView.TabStop = false;
			this.groupBox_MeasuresBarView.Text = "Measures Bar View";
			// 
			// groupBox_Measure_Diff_AlignHorizontal
			// 
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_Distance);
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_PathRange_Diff);
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesPosition_Diff);
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesValue_Diff);
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_DataRaw_Diff);
			this.groupBox_Measure_Diff_AlignHorizontal.Controls.Add(this.checkBox_DataValue_Diff);
			this.groupBox_Measure_Diff_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_Diff_AlignHorizontal.Location = new System.Drawing.Point(397, 22);
			this.groupBox_Measure_Diff_AlignHorizontal.Name = "groupBox_Measure_Diff_AlignHorizontal";
			this.groupBox_Measure_Diff_AlignHorizontal.Size = new System.Drawing.Size(168, 157);
			this.groupBox_Measure_Diff_AlignHorizontal.TabIndex = 3;
			this.groupBox_Measure_Diff_AlignHorizontal.TabStop = false;
			this.groupBox_Measure_Diff_AlignHorizontal.Text = "Cursor Difference";
			// 
			// checkBox_Distance
			// 
			this.checkBox_Distance.AutoSize = true;
			this.checkBox_Distance.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_Distance.Location = new System.Drawing.Point(6, 65);
			this.checkBox_Distance.Name = "checkBox_Distance";
			this.checkBox_Distance.Size = new System.Drawing.Size(82, 20);
			this.checkBox_Distance.TabIndex = 1;
			this.checkBox_Distance.Text = "Distance";
			this.checkBox_Distance.UseVisualStyleBackColor = true;
			this.checkBox_Distance.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_PathRange_Diff
			// 
			this.checkBox_PathRange_Diff.AutoSize = true;
			this.checkBox_PathRange_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_PathRange_Diff.Location = new System.Drawing.Point(6, 125);
			this.checkBox_PathRange_Diff.Name = "checkBox_PathRange_Diff";
			this.checkBox_PathRange_Diff.Size = new System.Drawing.Size(100, 20);
			this.checkBox_PathRange_Diff.TabIndex = 0;
			this.checkBox_PathRange_Diff.Text = "Path Range";
			this.checkBox_PathRange_Diff.UseVisualStyleBackColor = true;
			this.checkBox_PathRange_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesPosition_Diff
			// 
			this.checkBox_CoordinatesPosition_Diff.AutoSize = true;
			this.checkBox_CoordinatesPosition_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesPosition_Diff.Location = new System.Drawing.Point(6, 85);
			this.checkBox_CoordinatesPosition_Diff.Name = "checkBox_CoordinatesPosition_Diff";
			this.checkBox_CoordinatesPosition_Diff.Size = new System.Drawing.Size(153, 20);
			this.checkBox_CoordinatesPosition_Diff.TabIndex = 0;
			this.checkBox_CoordinatesPosition_Diff.Text = "Coordinates Position";
			this.checkBox_CoordinatesPosition_Diff.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesPosition_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesValue_Diff
			// 
			this.checkBox_CoordinatesValue_Diff.AutoSize = true;
			this.checkBox_CoordinatesValue_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesValue_Diff.Location = new System.Drawing.Point(6, 25);
			this.checkBox_CoordinatesValue_Diff.Name = "checkBox_CoordinatesValue_Diff";
			this.checkBox_CoordinatesValue_Diff.Size = new System.Drawing.Size(140, 20);
			this.checkBox_CoordinatesValue_Diff.TabIndex = 0;
			this.checkBox_CoordinatesValue_Diff.Text = "Coordinates Value";
			this.checkBox_CoordinatesValue_Diff.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesValue_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataRaw_Diff
			// 
			this.checkBox_DataRaw_Diff.AutoSize = true;
			this.checkBox_DataRaw_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataRaw_Diff.Location = new System.Drawing.Point(6, 105);
			this.checkBox_DataRaw_Diff.Name = "checkBox_DataRaw_Diff";
			this.checkBox_DataRaw_Diff.Size = new System.Drawing.Size(88, 20);
			this.checkBox_DataRaw_Diff.TabIndex = 0;
			this.checkBox_DataRaw_Diff.Text = "Data Raw";
			this.checkBox_DataRaw_Diff.UseVisualStyleBackColor = true;
			this.checkBox_DataRaw_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataValue_Diff
			// 
			this.checkBox_DataValue_Diff.AutoSize = true;
			this.checkBox_DataValue_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataValue_Diff.Location = new System.Drawing.Point(6, 45);
			this.checkBox_DataValue_Diff.Name = "checkBox_DataValue_Diff";
			this.checkBox_DataValue_Diff.Size = new System.Drawing.Size(96, 20);
			this.checkBox_DataValue_Diff.TabIndex = 0;
			this.checkBox_DataValue_Diff.Text = "Data Value";
			this.checkBox_DataValue_Diff.UseVisualStyleBackColor = true;
			this.checkBox_DataValue_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_Measure_2_AlignHorizontal
			// 
			this.groupBox_Measure_2_AlignHorizontal.Controls.Add(this.checkBox_PathRange_2);
			this.groupBox_Measure_2_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesPosition_2);
			this.groupBox_Measure_2_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesValue_2);
			this.groupBox_Measure_2_AlignHorizontal.Controls.Add(this.checkBox_DataRaw_2);
			this.groupBox_Measure_2_AlignHorizontal.Controls.Add(this.checkBox_DataValue_2);
			this.groupBox_Measure_2_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_2_AlignHorizontal.Location = new System.Drawing.Point(206, 22);
			this.groupBox_Measure_2_AlignHorizontal.Name = "groupBox_Measure_2_AlignHorizontal";
			this.groupBox_Measure_2_AlignHorizontal.Size = new System.Drawing.Size(168, 158);
			this.groupBox_Measure_2_AlignHorizontal.TabIndex = 3;
			this.groupBox_Measure_2_AlignHorizontal.TabStop = false;
			this.groupBox_Measure_2_AlignHorizontal.Text = "Cursor 2";
			// 
			// checkBox_PathRange_2
			// 
			this.checkBox_PathRange_2.AutoSize = true;
			this.checkBox_PathRange_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_PathRange_2.Location = new System.Drawing.Point(6, 105);
			this.checkBox_PathRange_2.Name = "checkBox_PathRange_2";
			this.checkBox_PathRange_2.Size = new System.Drawing.Size(100, 20);
			this.checkBox_PathRange_2.TabIndex = 0;
			this.checkBox_PathRange_2.Text = "Path Range";
			this.checkBox_PathRange_2.UseVisualStyleBackColor = true;
			this.checkBox_PathRange_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesPosition_2
			// 
			this.checkBox_CoordinatesPosition_2.AutoSize = true;
			this.checkBox_CoordinatesPosition_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesPosition_2.Location = new System.Drawing.Point(6, 65);
			this.checkBox_CoordinatesPosition_2.Name = "checkBox_CoordinatesPosition_2";
			this.checkBox_CoordinatesPosition_2.Size = new System.Drawing.Size(153, 20);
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
			this.checkBox_CoordinatesValue_2.Size = new System.Drawing.Size(140, 20);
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
			this.checkBox_DataRaw_2.Size = new System.Drawing.Size(88, 20);
			this.checkBox_DataRaw_2.TabIndex = 0;
			this.checkBox_DataRaw_2.Text = "Data Raw";
			this.checkBox_DataRaw_2.UseVisualStyleBackColor = true;
			this.checkBox_DataRaw_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataValue_2
			// 
			this.checkBox_DataValue_2.AutoSize = true;
			this.checkBox_DataValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataValue_2.Location = new System.Drawing.Point(6, 45);
			this.checkBox_DataValue_2.Name = "checkBox_DataValue_2";
			this.checkBox_DataValue_2.Size = new System.Drawing.Size(96, 20);
			this.checkBox_DataValue_2.TabIndex = 0;
			this.checkBox_DataValue_2.Text = "Data Value";
			this.checkBox_DataValue_2.UseVisualStyleBackColor = true;
			this.checkBox_DataValue_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_Measure_1_AlignHorizontal
			// 
			this.groupBox_Measure_1_AlignHorizontal.Controls.Add(this.checkBox_DataRaw_1);
			this.groupBox_Measure_1_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesPosition_1);
			this.groupBox_Measure_1_AlignHorizontal.Controls.Add(this.checkBox_PathRange_1);
			this.groupBox_Measure_1_AlignHorizontal.Controls.Add(this.checkBox_CoordinatesValue_1);
			this.groupBox_Measure_1_AlignHorizontal.Controls.Add(this.checkBox_DataValue_1);
			this.groupBox_Measure_1_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_1_AlignHorizontal.Location = new System.Drawing.Point(10, 22);
			this.groupBox_Measure_1_AlignHorizontal.Name = "groupBox_Measure_1_AlignHorizontal";
			this.groupBox_Measure_1_AlignHorizontal.Size = new System.Drawing.Size(168, 158);
			this.groupBox_Measure_1_AlignHorizontal.TabIndex = 4;
			this.groupBox_Measure_1_AlignHorizontal.TabStop = false;
			this.groupBox_Measure_1_AlignHorizontal.Text = "Cursor 1";
			// 
			// checkBox_DataRaw_1
			// 
			this.checkBox_DataRaw_1.AutoSize = true;
			this.checkBox_DataRaw_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataRaw_1.Location = new System.Drawing.Point(6, 85);
			this.checkBox_DataRaw_1.Name = "checkBox_DataRaw_1";
			this.checkBox_DataRaw_1.Size = new System.Drawing.Size(88, 20);
			this.checkBox_DataRaw_1.TabIndex = 2;
			this.checkBox_DataRaw_1.Text = "Data Raw";
			this.checkBox_DataRaw_1.UseVisualStyleBackColor = true;
			this.checkBox_DataRaw_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_CoordinatesPosition_1
			// 
			this.checkBox_CoordinatesPosition_1.AutoSize = true;
			this.checkBox_CoordinatesPosition_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CoordinatesPosition_1.Location = new System.Drawing.Point(6, 65);
			this.checkBox_CoordinatesPosition_1.Name = "checkBox_CoordinatesPosition_1";
			this.checkBox_CoordinatesPosition_1.Size = new System.Drawing.Size(153, 20);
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
			this.checkBox_PathRange_1.Size = new System.Drawing.Size(100, 20);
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
			this.checkBox_CoordinatesValue_1.Size = new System.Drawing.Size(140, 20);
			this.checkBox_CoordinatesValue_1.TabIndex = 0;
			this.checkBox_CoordinatesValue_1.Text = "Coordinates Value";
			this.checkBox_CoordinatesValue_1.UseVisualStyleBackColor = true;
			this.checkBox_CoordinatesValue_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// checkBox_DataValue_1
			// 
			this.checkBox_DataValue_1.AutoSize = true;
			this.checkBox_DataValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_DataValue_1.Location = new System.Drawing.Point(6, 45);
			this.checkBox_DataValue_1.Name = "checkBox_DataValue_1";
			this.checkBox_DataValue_1.Size = new System.Drawing.Size(96, 20);
			this.checkBox_DataValue_1.TabIndex = 0;
			this.checkBox_DataValue_1.Text = "Data Value";
			this.checkBox_DataValue_1.UseVisualStyleBackColor = true;
			this.checkBox_DataValue_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_MeasuresCursorsView
			// 
			this.groupBox_MeasuresCursorsView.Controls.Add(this.groupBox_MeasureCursor_1_AlignHorizontal);
			this.groupBox_MeasuresCursorsView.Controls.Add(this.groupBox_MeasureCursor_2_AlignHorizontal);
			this.groupBox_MeasuresCursorsView.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasuresCursorsView.Location = new System.Drawing.Point(12, 397);
			this.groupBox_MeasuresCursorsView.Name = "groupBox_MeasuresCursorsView";
			this.groupBox_MeasuresCursorsView.Size = new System.Drawing.Size(580, 183);
			this.groupBox_MeasuresCursorsView.TabIndex = 1;
			this.groupBox_MeasuresCursorsView.TabStop = false;
			this.groupBox_MeasuresCursorsView.Text = "Measures Cursor View";
			// 
			// groupBox_MeasureCursor_1_AlignHorizontal
			// 
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorPathRange_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorDataRaw_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorDataValue_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorCoordinatesPosition_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorCoordinatesValue_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Controls.Add(this.checkBox_MeasureCursorEnabled_1);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureCursor_1_AlignHorizontal.Location = new System.Drawing.Point(103, 21);
			this.groupBox_MeasureCursor_1_AlignHorizontal.Name = "groupBox_MeasureCursor_1_AlignHorizontal";
			this.groupBox_MeasureCursor_1_AlignHorizontal.Size = new System.Drawing.Size(166, 155);
			this.groupBox_MeasureCursor_1_AlignHorizontal.TabIndex = 4;
			this.groupBox_MeasureCursor_1_AlignHorizontal.TabStop = false;
			this.groupBox_MeasureCursor_1_AlignHorizontal.Text = "Cursor 1";
			// 
			// radioButton_MeasureCursorPathRange_1
			// 
			this.radioButton_MeasureCursorPathRange_1.AutoSize = true;
			this.radioButton_MeasureCursorPathRange_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorPathRange_1.Location = new System.Drawing.Point(6, 130);
			this.radioButton_MeasureCursorPathRange_1.Name = "radioButton_MeasureCursorPathRange_1";
			this.radioButton_MeasureCursorPathRange_1.Size = new System.Drawing.Size(99, 20);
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
			this.radioButton_MeasureCursorDataRaw_1.Size = new System.Drawing.Size(87, 20);
			this.radioButton_MeasureCursorDataRaw_1.TabIndex = 3;
			this.radioButton_MeasureCursorDataRaw_1.TabStop = true;
			this.radioButton_MeasureCursorDataRaw_1.Text = "Data Raw";
			this.radioButton_MeasureCursorDataRaw_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataValue_1
			// 
			this.radioButton_MeasureCursorDataValue_1.AutoSize = true;
			this.radioButton_MeasureCursorDataValue_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataValue_1.Location = new System.Drawing.Point(6, 70);
			this.radioButton_MeasureCursorDataValue_1.Name = "radioButton_MeasureCursorDataValue_1";
			this.radioButton_MeasureCursorDataValue_1.Size = new System.Drawing.Size(95, 20);
			this.radioButton_MeasureCursorDataValue_1.TabIndex = 3;
			this.radioButton_MeasureCursorDataValue_1.TabStop = true;
			this.radioButton_MeasureCursorDataValue_1.Text = "Data Value";
			this.radioButton_MeasureCursorDataValue_1.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesPosition_1
			// 
			this.radioButton_MeasureCursorCoordinatesPosition_1.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesPosition_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesPosition_1.Location = new System.Drawing.Point(6, 90);
			this.radioButton_MeasureCursorCoordinatesPosition_1.Name = "radioButton_MeasureCursorCoordinatesPosition_1";
			this.radioButton_MeasureCursorCoordinatesPosition_1.Size = new System.Drawing.Size(139, 20);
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
			this.radioButton_MeasureCursorCoordinatesValue_1.Size = new System.Drawing.Size(139, 20);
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
			this.checkBox_MeasureCursorEnabled_1.Size = new System.Drawing.Size(80, 20);
			this.checkBox_MeasureCursorEnabled_1.TabIndex = 0;
			this.checkBox_MeasureCursorEnabled_1.Text = "Enabled";
			this.checkBox_MeasureCursorEnabled_1.UseVisualStyleBackColor = true;
			this.checkBox_MeasureCursorEnabled_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_MeasureCursor_2_AlignHorizontal
			// 
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorPathRange_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorDataRaw_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorDataValue_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorCoordinatesPosition_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.radioButton_MeasureCursorCoordinatesValue_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Controls.Add(this.checkBox_MeasureCursorEnabled_2);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureCursor_2_AlignHorizontal.Location = new System.Drawing.Point(277, 21);
			this.groupBox_MeasureCursor_2_AlignHorizontal.Name = "groupBox_MeasureCursor_2_AlignHorizontal";
			this.groupBox_MeasureCursor_2_AlignHorizontal.Size = new System.Drawing.Size(168, 155);
			this.groupBox_MeasureCursor_2_AlignHorizontal.TabIndex = 5;
			this.groupBox_MeasureCursor_2_AlignHorizontal.TabStop = false;
			this.groupBox_MeasureCursor_2_AlignHorizontal.Text = "Cursor 2";
			// 
			// radioButton_MeasureCursorPathRange_2
			// 
			this.radioButton_MeasureCursorPathRange_2.AutoSize = true;
			this.radioButton_MeasureCursorPathRange_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorPathRange_2.Location = new System.Drawing.Point(6, 130);
			this.radioButton_MeasureCursorPathRange_2.Name = "radioButton_MeasureCursorPathRange_2";
			this.radioButton_MeasureCursorPathRange_2.Size = new System.Drawing.Size(99, 20);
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
			this.radioButton_MeasureCursorDataRaw_2.Size = new System.Drawing.Size(87, 20);
			this.radioButton_MeasureCursorDataRaw_2.TabIndex = 3;
			this.radioButton_MeasureCursorDataRaw_2.TabStop = true;
			this.radioButton_MeasureCursorDataRaw_2.Text = "Data Raw";
			this.radioButton_MeasureCursorDataRaw_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorDataValue_2
			// 
			this.radioButton_MeasureCursorDataValue_2.AutoSize = true;
			this.radioButton_MeasureCursorDataValue_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorDataValue_2.Location = new System.Drawing.Point(6, 70);
			this.radioButton_MeasureCursorDataValue_2.Name = "radioButton_MeasureCursorDataValue_2";
			this.radioButton_MeasureCursorDataValue_2.Size = new System.Drawing.Size(95, 20);
			this.radioButton_MeasureCursorDataValue_2.TabIndex = 3;
			this.radioButton_MeasureCursorDataValue_2.TabStop = true;
			this.radioButton_MeasureCursorDataValue_2.Text = "Data Value";
			this.radioButton_MeasureCursorDataValue_2.UseVisualStyleBackColor = true;
			// 
			// radioButton_MeasureCursorCoordinatesPosition_2
			// 
			this.radioButton_MeasureCursorCoordinatesPosition_2.AutoSize = true;
			this.radioButton_MeasureCursorCoordinatesPosition_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_MeasureCursorCoordinatesPosition_2.Location = new System.Drawing.Point(6, 90);
			this.radioButton_MeasureCursorCoordinatesPosition_2.Name = "radioButton_MeasureCursorCoordinatesPosition_2";
			this.radioButton_MeasureCursorCoordinatesPosition_2.Size = new System.Drawing.Size(152, 20);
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
			this.radioButton_MeasureCursorCoordinatesValue_2.Size = new System.Drawing.Size(139, 20);
			this.radioButton_MeasureCursorCoordinatesValue_2.TabIndex = 3;
			this.radioButton_MeasureCursorCoordinatesValue_2.TabStop = true;
			this.radioButton_MeasureCursorCoordinatesValue_2.Text = "Coordinates Value";
			this.radioButton_MeasureCursorCoordinatesValue_2.UseVisualStyleBackColor = true;
			// 
			// checkBox_MeasureCursorEnabled_2
			// 
			this.checkBox_MeasureCursorEnabled_2.AutoSize = true;
			this.checkBox_MeasureCursorEnabled_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_MeasureCursorEnabled_2.Location = new System.Drawing.Point(6, 25);
			this.checkBox_MeasureCursorEnabled_2.Name = "checkBox_MeasureCursorEnabled_2";
			this.checkBox_MeasureCursorEnabled_2.Size = new System.Drawing.Size(80, 20);
			this.checkBox_MeasureCursorEnabled_2.TabIndex = 0;
			this.checkBox_MeasureCursorEnabled_2.Text = "Enabled";
			this.checkBox_MeasureCursorEnabled_2.UseVisualStyleBackColor = true;
			this.checkBox_MeasureCursorEnabled_2.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// textBox_CoordinatesValue
			// 
			this.textBox_CoordinatesValue.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_CoordinatesValue.Location = new System.Drawing.Point(12, 595);
			this.textBox_CoordinatesValue.Name = "textBox_CoordinatesValue";
			this.textBox_CoordinatesValue.Size = new System.Drawing.Size(577, 26);
			this.textBox_CoordinatesValue.TabIndex = 6;
			this.textBox_CoordinatesValue.Text = "Coordinates Value";
			this.textBox_CoordinatesValue.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_CoordinatesValue.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_DataValue
			// 
			this.textBox_DataValue.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_DataValue.Location = new System.Drawing.Point(12, 627);
			this.textBox_DataValue.Name = "textBox_DataValue";
			this.textBox_DataValue.Size = new System.Drawing.Size(577, 26);
			this.textBox_DataValue.TabIndex = 6;
			this.textBox_DataValue.Text = "Data Value";
			this.textBox_DataValue.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_DataValue.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_PathRange
			// 
			this.textBox_PathRange.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_PathRange.Location = new System.Drawing.Point(11, 755);
			this.textBox_PathRange.Name = "textBox_PathRange";
			this.textBox_PathRange.Size = new System.Drawing.Size(577, 26);
			this.textBox_PathRange.TabIndex = 6;
			this.textBox_PathRange.Text = "Path Range";
			this.textBox_PathRange.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_PathRange.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_CoordinatesPosition
			// 
			this.textBox_CoordinatesPosition.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_CoordinatesPosition.Location = new System.Drawing.Point(12, 691);
			this.textBox_CoordinatesPosition.Name = "textBox_CoordinatesPosition";
			this.textBox_CoordinatesPosition.Size = new System.Drawing.Size(577, 26);
			this.textBox_CoordinatesPosition.TabIndex = 6;
			this.textBox_CoordinatesPosition.Text = "Coordinates Position";
			this.textBox_CoordinatesPosition.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_CoordinatesPosition.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_DataRaw
			// 
			this.textBox_DataRaw.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_DataRaw.Location = new System.Drawing.Point(11, 723);
			this.textBox_DataRaw.Name = "textBox_DataRaw";
			this.textBox_DataRaw.Size = new System.Drawing.Size(578, 26);
			this.textBox_DataRaw.TabIndex = 6;
			this.textBox_DataRaw.Text = "Data Raw";
			this.textBox_DataRaw.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_DataRaw.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// textBox_Distance
			// 
			this.textBox_Distance.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.textBox_Distance.Location = new System.Drawing.Point(11, 659);
			this.textBox_Distance.Name = "textBox_Distance";
			this.textBox_Distance.Size = new System.Drawing.Size(577, 26);
			this.textBox_Distance.TabIndex = 7;
			this.textBox_Distance.Text = "Distance";
			this.textBox_Distance.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.textBox_Distance.Click += new System.EventHandler(this.textBox_Font_DoubleClick);
			// 
			// panel_MeasureCursorsStyle
			// 
			this.panel_MeasureCursorsStyle.Controls.Add(this.groupBox_SelectorCursor_AlignHorizontal);
			this.panel_MeasureCursorsStyle.Controls.Add(this.groupBox_MeasureCursorsStyle_AlignHorizontal);
			this.panel_MeasureCursorsStyle.Location = new System.Drawing.Point(0, 247);
			this.panel_MeasureCursorsStyle.Name = "panel_MeasureCursorsStyle";
			this.panel_MeasureCursorsStyle.Size = new System.Drawing.Size(598, 144);
			this.panel_MeasureCursorsStyle.TabIndex = 8;
			// 
			// groupBox_SelectorCursor_AlignHorizontal
			// 
			this.groupBox_SelectorCursor_AlignHorizontal.Controls.Add(this.label4);
			this.groupBox_SelectorCursor_AlignHorizontal.Controls.Add(this.numericUpDown_SelectorCursorWidth);
			this.groupBox_SelectorCursor_AlignHorizontal.Controls.Add(this.panel_SelectorCursorColor);
			this.groupBox_SelectorCursor_AlignHorizontal.Controls.Add(this.checkBox_SelectorCursor);
			this.groupBox_SelectorCursor_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_SelectorCursor_AlignHorizontal.Location = new System.Drawing.Point(409, 25);
			this.groupBox_SelectorCursor_AlignHorizontal.Name = "groupBox_SelectorCursor_AlignHorizontal";
			this.groupBox_SelectorCursor_AlignHorizontal.Size = new System.Drawing.Size(180, 108);
			this.groupBox_SelectorCursor_AlignHorizontal.TabIndex = 7;
			this.groupBox_SelectorCursor_AlignHorizontal.TabStop = false;
			this.groupBox_SelectorCursor_AlignHorizontal.Text = "Selector Cursor Style";
			// 
			// label4
			// 
			this.label4.AutoSize = true;
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label4.Location = new System.Drawing.Point(6, 78);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(41, 16);
			this.label4.TabIndex = 8;
			this.label4.Text = "Width";
			// 
			// numericUpDown_SelectorCursorWidth
			// 
			this.numericUpDown_SelectorCursorWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_SelectorCursorWidth.Location = new System.Drawing.Point(56, 76);
			this.numericUpDown_SelectorCursorWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_SelectorCursorWidth.Name = "numericUpDown_SelectorCursorWidth";
			this.numericUpDown_SelectorCursorWidth.Size = new System.Drawing.Size(118, 22);
			this.numericUpDown_SelectorCursorWidth.TabIndex = 7;
			this.numericUpDown_SelectorCursorWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_SelectorCursorWidth.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_SelectorCursorColor
			// 
			this.panel_SelectorCursorColor.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_SelectorCursorColor.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_SelectorCursorColor.Location = new System.Drawing.Point(7, 48);
			this.panel_SelectorCursorColor.Name = "panel_SelectorCursorColor";
			this.panel_SelectorCursorColor.Size = new System.Drawing.Size(167, 20);
			this.panel_SelectorCursorColor.TabIndex = 6;
			this.panel_SelectorCursorColor.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_SelectorCursor
			// 
			this.checkBox_SelectorCursor.AutoSize = true;
			this.checkBox_SelectorCursor.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_SelectorCursor.Location = new System.Drawing.Point(6, 21);
			this.checkBox_SelectorCursor.Name = "checkBox_SelectorCursor";
			this.checkBox_SelectorCursor.Size = new System.Drawing.Size(80, 20);
			this.checkBox_SelectorCursor.TabIndex = 5;
			this.checkBox_SelectorCursor.Text = "Enabled";
			this.checkBox_SelectorCursor.UseVisualStyleBackColor = true;
			this.checkBox_SelectorCursor.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_MeasureCursorsStyle_AlignHorizontal
			// 
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Controls.Add(this.groupBox_Cursor_Diff);
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Controls.Add(this.groupBox_Cursor_2);
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Controls.Add(this.groupBox_Cursor_1);
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Location = new System.Drawing.Point(12, 3);
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Name = "groupBox_MeasureCursorsStyle_AlignHorizontal";
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Size = new System.Drawing.Size(391, 136);
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.TabIndex = 6;
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.TabStop = false;
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.Text = "Measure Cursors Style";
			// 
			// groupBox_Cursor_Diff
			// 
			this.groupBox_Cursor_Diff.Controls.Add(this.label3);
			this.groupBox_Cursor_Diff.Controls.Add(this.numericUpDown_CursorWidth_Diff);
			this.groupBox_Cursor_Diff.Controls.Add(this.panel_CursorColor_Diff);
			this.groupBox_Cursor_Diff.Controls.Add(this.checkBox_CursorEnabled_Diff);
			this.groupBox_Cursor_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Cursor_Diff.Location = new System.Drawing.Point(263, 22);
			this.groupBox_Cursor_Diff.Name = "groupBox_Cursor_Diff";
			this.groupBox_Cursor_Diff.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Cursor_Diff.TabIndex = 5;
			this.groupBox_Cursor_Diff.TabStop = false;
			this.groupBox_Cursor_Diff.Text = "Cursor Diff.";
			// 
			// label3
			// 
			this.label3.AutoSize = true;
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label3.Location = new System.Drawing.Point(6, 78);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(41, 16);
			this.label3.TabIndex = 4;
			this.label3.Text = "Width";
			// 
			// numericUpDown_CursorWidth_Diff
			// 
			this.numericUpDown_CursorWidth_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_CursorWidth_Diff.Location = new System.Drawing.Point(56, 75);
			this.numericUpDown_CursorWidth_Diff.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_CursorWidth_Diff.Name = "numericUpDown_CursorWidth_Diff";
			this.numericUpDown_CursorWidth_Diff.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_CursorWidth_Diff.TabIndex = 3;
			this.numericUpDown_CursorWidth_Diff.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_CursorWidth_Diff.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_CursorColor_Diff
			// 
			this.panel_CursorColor_Diff.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_CursorColor_Diff.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_CursorColor_Diff.Location = new System.Drawing.Point(7, 48);
			this.panel_CursorColor_Diff.Name = "panel_CursorColor_Diff";
			this.panel_CursorColor_Diff.Size = new System.Drawing.Size(105, 20);
			this.panel_CursorColor_Diff.TabIndex = 1;
			this.panel_CursorColor_Diff.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_CursorEnabled_Diff
			// 
			this.checkBox_CursorEnabled_Diff.AutoSize = true;
			this.checkBox_CursorEnabled_Diff.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CursorEnabled_Diff.Location = new System.Drawing.Point(6, 21);
			this.checkBox_CursorEnabled_Diff.Name = "checkBox_CursorEnabled_Diff";
			this.checkBox_CursorEnabled_Diff.Size = new System.Drawing.Size(80, 20);
			this.checkBox_CursorEnabled_Diff.TabIndex = 0;
			this.checkBox_CursorEnabled_Diff.Text = "Enabled";
			this.checkBox_CursorEnabled_Diff.UseVisualStyleBackColor = true;
			this.checkBox_CursorEnabled_Diff.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_Cursor_2
			// 
			this.groupBox_Cursor_2.Controls.Add(this.label2);
			this.groupBox_Cursor_2.Controls.Add(this.numericUpDown_CursorWidth_2);
			this.groupBox_Cursor_2.Controls.Add(this.panel_CursorColor_2);
			this.groupBox_Cursor_2.Controls.Add(this.checkBox_CursorEnabled_2);
			this.groupBox_Cursor_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Cursor_2.Location = new System.Drawing.Point(137, 22);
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
			this.label2.Location = new System.Drawing.Point(6, 78);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(41, 16);
			this.label2.TabIndex = 4;
			this.label2.Text = "Width";
			// 
			// numericUpDown_CursorWidth_2
			// 
			this.numericUpDown_CursorWidth_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_CursorWidth_2.Location = new System.Drawing.Point(56, 75);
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
			this.panel_CursorColor_2.Location = new System.Drawing.Point(7, 48);
			this.panel_CursorColor_2.Name = "panel_CursorColor_2";
			this.panel_CursorColor_2.Size = new System.Drawing.Size(105, 20);
			this.panel_CursorColor_2.TabIndex = 1;
			this.panel_CursorColor_2.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_CursorEnabled_2
			// 
			this.checkBox_CursorEnabled_2.AutoSize = true;
			this.checkBox_CursorEnabled_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CursorEnabled_2.Location = new System.Drawing.Point(6, 21);
			this.checkBox_CursorEnabled_2.Name = "checkBox_CursorEnabled_2";
			this.checkBox_CursorEnabled_2.Size = new System.Drawing.Size(80, 20);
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
			this.groupBox_Cursor_1.Location = new System.Drawing.Point(10, 22);
			this.groupBox_Cursor_1.Name = "groupBox_Cursor_1";
			this.groupBox_Cursor_1.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Cursor_1.TabIndex = 4;
			this.groupBox_Cursor_1.TabStop = false;
			this.groupBox_Cursor_1.Text = "Cursor 1";
			// 
			// label1
			// 
			this.label1.AutoSize = true;
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label1.Location = new System.Drawing.Point(6, 78);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(41, 16);
			this.label1.TabIndex = 4;
			this.label1.Text = "Width";
			// 
			// numericUpDown_CursorWidth_1
			// 
			this.numericUpDown_CursorWidth_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_CursorWidth_1.Location = new System.Drawing.Point(56, 75);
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
			this.panel_CursorColor_1.Location = new System.Drawing.Point(7, 48);
			this.panel_CursorColor_1.Name = "panel_CursorColor_1";
			this.panel_CursorColor_1.Size = new System.Drawing.Size(105, 20);
			this.panel_CursorColor_1.TabIndex = 1;
			this.panel_CursorColor_1.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_CursorEnabled_1
			// 
			this.checkBox_CursorEnabled_1.AutoSize = true;
			this.checkBox_CursorEnabled_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_CursorEnabled_1.Location = new System.Drawing.Point(6, 21);
			this.checkBox_CursorEnabled_1.Name = "checkBox_CursorEnabled_1";
			this.checkBox_CursorEnabled_1.Size = new System.Drawing.Size(80, 20);
			this.checkBox_CursorEnabled_1.TabIndex = 0;
			this.checkBox_CursorEnabled_1.Text = "Enabled";
			this.checkBox_CursorEnabled_1.UseVisualStyleBackColor = true;
			this.checkBox_CursorEnabled_1.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// button_Default
			// 
			this.button_Default.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_Default.Location = new System.Drawing.Point(12, 12);
			this.button_Default.Name = "button_Default";
			this.button_Default.Size = new System.Drawing.Size(580, 38);
			this.button_Default.TabIndex = 14;
			this.button_Default.Text = "Default";
			this.button_Default.UseVisualStyleBackColor = true;
			this.button_Default.Click += new System.EventHandler(this.button_Default_Click);
			// 
			// checkBox_GateLinesEnabled
			// 
			this.checkBox_GateLinesEnabled.AutoSize = true;
			this.checkBox_GateLinesEnabled.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_GateLinesEnabled.Location = new System.Drawing.Point(17, 21);
			this.checkBox_GateLinesEnabled.Name = "checkBox_GateLinesEnabled";
			this.checkBox_GateLinesEnabled.Size = new System.Drawing.Size(147, 20);
			this.checkBox_GateLinesEnabled.TabIndex = 0;
			this.checkBox_GateLinesEnabled.Text = "Gate Lines Enabled";
			this.checkBox_GateLinesEnabled.UseVisualStyleBackColor = true;
			this.checkBox_GateLinesEnabled.Visible = false;
			this.checkBox_GateLinesEnabled.CheckedChanged += new System.EventHandler(this.checkBox_GateLinesEnabled_CheckedChanged);
			// 
			// checkBox_GatePointsEnabled
			// 
			this.checkBox_GatePointsEnabled.AutoSize = true;
			this.checkBox_GatePointsEnabled.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_GatePointsEnabled.Location = new System.Drawing.Point(213, 21);
			this.checkBox_GatePointsEnabled.Name = "checkBox_GatePointsEnabled";
			this.checkBox_GatePointsEnabled.Size = new System.Drawing.Size(152, 20);
			this.checkBox_GatePointsEnabled.TabIndex = 0;
			this.checkBox_GatePointsEnabled.Text = "Gate Points Enabled";
			this.checkBox_GatePointsEnabled.UseVisualStyleBackColor = true;
			this.checkBox_GatePointsEnabled.Visible = false;
			this.checkBox_GatePointsEnabled.CheckedChanged += new System.EventHandler(this.checkBox_GatePointsEnabled_CheckedChanged);
			// 
			// groupBox_Gate
			// 
			this.groupBox_Gate.Controls.Add(this.checkBox_GatePointsEnabled);
			this.groupBox_Gate.Controls.Add(this.checkBox_GateLinesEnabled);
			this.groupBox_Gate.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Gate.Location = new System.Drawing.Point(12, 586);
			this.groupBox_Gate.Name = "groupBox_Gate";
			this.groupBox_Gate.Size = new System.Drawing.Size(581, 51);
			this.groupBox_Gate.TabIndex = 15;
			this.groupBox_Gate.TabStop = false;
			this.groupBox_Gate.Text = "Gates";
			this.groupBox_Gate.Visible = false;
			// 
			// FormImageConfig
			// 
			this.ClientSize = new System.Drawing.Size(600, 795);
			this.Controls.Add(this.groupBox_Gate);
			this.Controls.Add(this.button_Default);
			this.Controls.Add(this.panel_MeasureCursorsStyle);
			this.Controls.Add(this.textBox_Distance);
			this.Controls.Add(this.textBox_PathRange);
			this.Controls.Add(this.textBox_DataRaw);
			this.Controls.Add(this.textBox_DataValue);
			this.Controls.Add(this.textBox_CoordinatesPosition);
			this.Controls.Add(this.textBox_CoordinatesValue);
			this.Controls.Add(this.groupBox_MeasuresCursorsView);
			this.Controls.Add(this.groupBox_MeasuresBarView);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
			this.Name = "FormImageConfig";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormConfig_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormConfig_FormClosed);
			this.Shown += new System.EventHandler(this.FormConfig_Shown);
			this.groupBox_MeasuresBarView.ResumeLayout(false);
			this.groupBox_Measure_Diff_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Measure_Diff_AlignHorizontal.PerformLayout();
			this.groupBox_Measure_2_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Measure_2_AlignHorizontal.PerformLayout();
			this.groupBox_Measure_1_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Measure_1_AlignHorizontal.PerformLayout();
			this.groupBox_MeasuresCursorsView.ResumeLayout(false);
			this.groupBox_MeasureCursor_1_AlignHorizontal.ResumeLayout(false);
			this.groupBox_MeasureCursor_1_AlignHorizontal.PerformLayout();
			this.groupBox_MeasureCursor_2_AlignHorizontal.ResumeLayout(false);
			this.groupBox_MeasureCursor_2_AlignHorizontal.PerformLayout();
			this.panel_MeasureCursorsStyle.ResumeLayout(false);
			this.groupBox_SelectorCursor_AlignHorizontal.ResumeLayout(false);
			this.groupBox_SelectorCursor_AlignHorizontal.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SelectorCursorWidth)).EndInit();
			this.groupBox_MeasureCursorsStyle_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Cursor_Diff.ResumeLayout(false);
			this.groupBox_Cursor_Diff.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_Diff)).EndInit();
			this.groupBox_Cursor_2.ResumeLayout(false);
			this.groupBox_Cursor_2.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).EndInit();
			this.groupBox_Cursor_1.ResumeLayout(false);
			this.groupBox_Cursor_1.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).EndInit();
			this.groupBox_Gate.ResumeLayout(false);
			this.groupBox_Gate.PerformLayout();
			this.ResumeLayout(false);
			this.PerformLayout();

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Default()
		{
			bool gui_controls_enabled = gui_controls_enabled_;

			gui_controls_enabled_ = false;

			panel_CursorColor_1.BackColor = Color.Blue;
			numericUpDown_CursorWidth_1.Value = 1;
			checkBox_CursorEnabled_1.Checked = true;

			panel_CursorColor_2.BackColor = Color.Red;
			numericUpDown_CursorWidth_2.Value = 1;
			checkBox_CursorEnabled_2.Checked = true;

			panel_CursorColor_Diff.BackColor = Color.Black;
			numericUpDown_CursorWidth_Diff.Value = 1;
			checkBox_CursorEnabled_Diff.Checked = true;

			panel_SelectorCursorColor.BackColor = Color.DarkOliveGreen;
			numericUpDown_SelectorCursorWidth.Value = 1;
			checkBox_SelectorCursor.Checked = true;

			textBox_CoordinatesValue.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			textBox_DataValue.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			textBox_Distance.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			textBox_CoordinatesPosition.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			textBox_DataRaw.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			textBox_PathRange.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);

			checkBox_CoordinatesValue_1.Checked = true;
			checkBox_DataValue_1.Checked = true;
			checkBox_CoordinatesPosition_1.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled;
			checkBox_DataRaw_1.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled;
			checkBox_PathRange_1.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled;

			checkBox_CoordinatesValue_2.Checked = true;
			checkBox_DataValue_2.Checked = true;
			checkBox_CoordinatesPosition_2.Checked = image_.MeasureCursor_2.RawDataMeasureEnabled;
			checkBox_DataRaw_2.Checked = image_.MeasureCursor_2.RawDataMeasureEnabled;
			checkBox_PathRange_2.Checked = image_.MeasureCursor_2.RawDataMeasureEnabled;

			checkBox_CoordinatesValue_Diff.Checked = true;
			checkBox_DataValue_Diff.Checked = true;
			checkBox_CoordinatesPosition_Diff.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
			checkBox_DataRaw_Diff.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
			checkBox_PathRange_Diff.Checked = image_.MeasureCursor_1.RawDataMeasureEnabled && image_.MeasureCursor_2.RawDataMeasureEnabled;

			UpdateMeasureControlsPosition();
			UpdateConfig();

			gui_controls_enabled_ = gui_controls_enabled;

		}

		public void UpdateControls()
		{
			bool enabled;
			Color color;
			bool gui_controls_enabled = gui_controls_enabled_;

			gui_controls_enabled_ = false;

			if (get_gate_lines_enabled_ != null) checkBox_GateLinesEnabled.Checked = get_gate_lines_enabled_();
			if (get_gate_points_enabled_ != null) checkBox_GatePointsEnabled.Checked = get_gate_points_enabled_();
			if (image_.MeasureCursor_1 != null)
			{
				textBox_CoordinatesValue.Font = image_.MeasureCursor_1.FontMeasure_CoordinatesValue;
				textBox_CoordinatesPosition.Font = image_.MeasureCursor_1.FontMeasure_CoordinatesPosition;
				textBox_DataValue.Font = image_.MeasureCursor_1.FontMeasure_DataValue;
				textBox_DataRaw.Font = image_.MeasureCursor_1.FontMeasure_DataRaw;
				textBox_PathRange.Font = image_.MeasureCursor_1.FontMeasure_PathRange;
			}
			if (image_.MeasureCursor_2 != null)
			{
				textBox_CoordinatesValue.Font = image_.MeasureCursor_2.FontMeasure_CoordinatesValue;
				textBox_CoordinatesPosition.Font = image_.MeasureCursor_2.FontMeasure_CoordinatesPosition;
				textBox_DataValue.Font = image_.MeasureCursor_2.FontMeasure_DataValue;
				textBox_DataRaw.Font = image_.MeasureCursor_2.FontMeasure_DataRaw;
				textBox_PathRange.Font = image_.MeasureCursor_2.FontMeasure_PathRange;
			}
			if (image_.MeasureCursor_Diff != null)
			{
				textBox_CoordinatesValue.Font = image_.MeasureCursor_Diff.FontMeasure_CoordinatesValue;
				textBox_CoordinatesPosition.Font = image_.MeasureCursor_Diff.FontMeasure_CoordinatesPosition;
				textBox_DataValue.Font = image_.MeasureCursor_Diff.FontMeasure_DataValue;
				textBox_DataRaw.Font = image_.MeasureCursor_Diff.FontMeasure_DataRaw;
				textBox_PathRange.Font = image_.MeasureCursor_Diff.FontMeasure_PathRange;
				textBox_Distance.Font = image_.MeasureCursor_Diff.FontMeasure_Distance;
			}

			if (image_.MeasureCursor_1 != null)
			{
				enabled = image_.MeasureCursor_1.Enabled;
				color = image_.MeasureCursor_1.Color;

				groupBox_Measure_1_AlignHorizontal.ForeColor = color;
				checkBox_CoordinatesValue_1.ForeColor = color;
				checkBox_CoordinatesPosition_1.ForeColor = color;
				checkBox_DataValue_1.ForeColor = color;
				checkBox_DataRaw_1.ForeColor = color;
				checkBox_PathRange_1.ForeColor = color;

				groupBox_MeasureCursor_1_AlignHorizontal.ForeColor = color;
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
				checkBox_CoordinatesPosition_1.Checked = image_.MeasureCursor_1.EnableMeasure_CoordinatesPosition && image_.MeasureCursor_1.RawDataMeasureEnabled;
				checkBox_DataValue_1.Checked = image_.MeasureCursor_1.EnableMeasure_DataValue;
				checkBox_DataRaw_1.Checked = image_.MeasureCursor_1.EnableMeasure_DataRaw && image_.MeasureCursor_1.RawDataMeasureEnabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_1.Checked = false;
				else checkBox_PathRange_1.Checked = image_.MeasureCursor_1.EnableMeasure_PathRange;

				checkBox_CoordinatesValue_1.Enabled = enabled; 
				checkBox_CoordinatesPosition_1.Enabled = enabled && image_.MeasureCursor_1.RawDataMeasureEnabled;
				checkBox_DataValue_1.Enabled = enabled;
				checkBox_DataRaw_1.Enabled = enabled && image_.MeasureCursor_1.RawDataMeasureEnabled;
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

				groupBox_Measure_2_AlignHorizontal.ForeColor = color;
				checkBox_CoordinatesValue_2.ForeColor = color;
				checkBox_CoordinatesPosition_2.ForeColor = color;
				checkBox_DataValue_2.ForeColor = color;
				checkBox_DataRaw_2.ForeColor = color;
				checkBox_PathRange_2.ForeColor = color;

				groupBox_MeasureCursor_2_AlignHorizontal.ForeColor = color;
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
				checkBox_CoordinatesPosition_2.Checked = image_.MeasureCursor_2.EnableMeasure_CoordinatesPosition && image_.MeasureCursor_2.RawDataMeasureEnabled;
				checkBox_DataValue_2.Checked = image_.MeasureCursor_2.EnableMeasure_DataValue;
				checkBox_DataRaw_2.Checked = image_.MeasureCursor_2.EnableMeasure_DataRaw && image_.MeasureCursor_2.RawDataMeasureEnabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_2.Checked = false;
				else checkBox_PathRange_2.Checked = image_.MeasureCursor_2.EnableMeasure_PathRange;

				checkBox_CoordinatesValue_2.Enabled = enabled;
				checkBox_CoordinatesPosition_2.Enabled = enabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
				checkBox_DataValue_2.Enabled = enabled;
				checkBox_DataRaw_2.Enabled = enabled && image_.MeasureCursor_2.RawDataMeasureEnabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_2.Enabled = false;
				else checkBox_PathRange_2.Enabled = enabled;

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

			if (image_.MeasureCursor_Diff != null)
			{
				enabled = image_.MeasureCursor_Diff.Enabled;
				color = image_.MeasureCursor_Diff.Color;

				groupBox_Measure_Diff_AlignHorizontal.ForeColor = color;
				checkBox_CoordinatesValue_Diff.ForeColor = color;
				checkBox_CoordinatesPosition_Diff.ForeColor = color;
				checkBox_DataValue_Diff.ForeColor = color;
				checkBox_DataRaw_Diff.ForeColor = color;
				checkBox_PathRange_Diff.ForeColor = color;
				checkBox_Distance.ForeColor = color;

				//groupBox_MeasureCursor_Diff.ForeColor = color;
				//checkBox_MeasureCursorEnabled_2.ForeColor = color;
				//radioButton_MeasureCursorCoordinatesValue_2.ForeColor = color;
				//radioButton_MeasureCursorCoordinatesPosition_2.ForeColor = color;
				//radioButton_MeasureCursorDataValue_2.ForeColor = color;
				//radioButton_MeasureCursorDataRaw_2.ForeColor = color;
				//radioButton_MeasureCursorPathRange_2.ForeColor = color;

				checkBox_CursorEnabled_Diff.ForeColor = color;
				panel_CursorColor_Diff.BackColor = color;
				numericUpDown_CursorWidth_Diff.ForeColor = color;
				numericUpDown_CursorWidth_Diff.Value = image_.MeasureCursor_Diff.SizePen;

				checkBox_CursorEnabled_Diff.Checked = enabled;

				checkBox_CoordinatesValue_Diff.Checked = image_.MeasureCursor_Diff.EnableMeasure_CoordinatesValue;
				checkBox_CoordinatesPosition_Diff.Checked = image_.MeasureCursor_Diff.EnableMeasure_CoordinatesPosition;
				checkBox_DataValue_Diff.Checked = image_.MeasureCursor_Diff.EnableMeasure_DataValue;
				checkBox_DataRaw_Diff.Checked = image_.MeasureCursor_Diff.EnableMeasure_DataRaw;
				checkBox_Distance.Checked = image_.MeasureCursor_Diff.EnableMeasure_Distance;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_Diff.Checked = false;
				else checkBox_PathRange_Diff.Checked = image_.MeasureCursor_Diff.EnableMeasure_PathRange;

				checkBox_CoordinatesValue_Diff.Enabled = enabled;
				checkBox_CoordinatesPosition_Diff.Enabled = enabled;
				checkBox_DataValue_Diff.Enabled = enabled;
				checkBox_DataRaw_Diff.Enabled = enabled;
				checkBox_Distance.Enabled = enabled;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) checkBox_PathRange_Diff.Enabled = false;
				else checkBox_PathRange_Diff.Enabled = enabled;

				//checkBox_MeasureCursorEnabled_Diff.Enabled = enabled;
				//radioButton_MeasureCursorCoordinatesValue_2.Enabled = enabled;
				//radioButton_MeasureCursorCoordinatesPosition_2.Enabled = enabled;
				//radioButton_MeasureCursorDataValue_2.Enabled = enabled;
				//radioButton_MeasureCursorDataRaw_2.Enabled = enabled;
				//if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) radioButton_MeasureCursorPathRange_2.Enabled = false;
				//else radioButton_MeasureCursorPathRange_2.Enabled = enabled;

				panel_CursorColor_Diff.Enabled = enabled;
				numericUpDown_CursorWidth_Diff.Enabled = enabled;
			}

			if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) textBox_PathRange.Enabled = false;
			textBox_DataValue.Top = textBox_CoordinatesValue.Bottom + 3;
			textBox_Distance.Top = textBox_DataValue.Bottom + 3;
			textBox_CoordinatesPosition.Top = textBox_Distance.Bottom + 3;
			textBox_DataRaw.Top = textBox_CoordinatesPosition.Bottom + 3;
			textBox_PathRange.Top = textBox_DataRaw.Bottom + 3;
			if (image_.MeasureCursor_1.RawDataMeasureEnabled) Height = textBox_Distance.Bottom + 50;
			else Height = textBox_Distance.Bottom + 50;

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
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) image_.MeasureCursor_2.EnableMeasure_PathRange = false;
				else image_.MeasureCursor_2.EnableMeasure_PathRange = checkBox_PathRange_2.Checked;
			}

			if (image_.MeasureCursor_Diff != null)
			{
				image_.MeasureCursor_Diff.Enabled = checkBox_CursorEnabled_Diff.Checked;
				image_.MeasureCursor_Diff.FontMeasure_CoordinatesValue = textBox_CoordinatesValue.Font;
				image_.MeasureCursor_Diff.FontMeasure_CoordinatesPosition = textBox_CoordinatesPosition.Font;
				image_.MeasureCursor_Diff.FontMeasure_DataValue = textBox_DataValue.Font;
				image_.MeasureCursor_Diff.FontMeasure_DataRaw = textBox_DataRaw.Font;
				image_.MeasureCursor_Diff.FontMeasure_PathRange = textBox_PathRange.Font;
				image_.MeasureCursor_Diff.FontMeasure_Distance = textBox_Distance.Font;
				image_.MeasureCursor_Diff.SetColor(panel_CursorColor_Diff.BackColor);
				image_.MeasureCursor_Diff.SizePen = Convert.ToInt32(numericUpDown_CursorWidth_Diff.Value);

				image_.MeasureCursor_Diff.EnableMeasure_CoordinatesValue = checkBox_CoordinatesValue_Diff.Checked;
				image_.MeasureCursor_Diff.EnableMeasure_CoordinatesPosition = checkBox_CoordinatesPosition_Diff.Checked;
				image_.MeasureCursor_Diff.EnableMeasure_DataValue = checkBox_DataValue_Diff.Checked;
				image_.MeasureCursor_Diff.EnableMeasure_DataRaw = checkBox_DataRaw_Diff.Checked;
				image_.MeasureCursor_Diff.EnableMeasure_Distance = checkBox_Distance.Checked;
				if (image_.GetType() == Constants.INTERPOLATOR_SQUARE) image_.MeasureCursor_Diff.EnableMeasure_PathRange = false;
				else image_.MeasureCursor_Diff.EnableMeasure_PathRange = checkBox_PathRange_Diff.Checked && checkBox_PathRange_2.Checked;
			}
			image_.UpdateCursorsConfig();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignHorizontalCenterControls(Control control)
		{
			Int32 i, offset, last_right, total_width, n_controls = 0;

			foreach (Control item in control.Controls) if (item.Name.Contains(Constants.gui_ALIGN_HORIZONTAL)) n_controls++;
			if (n_controls > 0)
			{
				total_width = 0;
				foreach (Control item in control.Controls) if (item.Name.Contains(Constants.gui_ALIGN_HORIZONTAL)) total_width += item.Width;
				offset = Convert.ToInt32((control.Width - total_width) / (n_controls + 1));

				last_right = 0;
				for (i = control.Controls.Count-1; i >= 0; i--)
				{
					if (control.Controls[i].Name.Contains(Constants.gui_ALIGN_HORIZONTAL))
					{
						control.Controls[i].Left = last_right + offset;
						last_right = control.Controls[i].Right;
						control.Controls[i].Top = control.DisplayRectangle.Top + (control.Height - control.Controls[i].Height - control.DisplayRectangle.Top) / 2;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignVerticalCenterControls(Control control)
		{
			Int32 offset, last_bottom, total_height, n_controls = 0;

			foreach (Control item in control.Controls) if (item.Name.Contains(Constants.gui_ALIGN_VERTICAL)) n_controls++;
			if (n_controls > 0)
			{
				total_height = 0;
				foreach (Control item in control.Controls) if (item.Name.Contains(Constants.gui_ALIGN_VERTICAL)) total_height += item.Height;
				offset = Convert.ToInt32((control.DisplayRectangle.Height - total_height) / (n_controls + 1));

				last_bottom = control.DisplayRectangle.Top;
				foreach (Control item in control.Controls)
				{
					if (item.Name.Contains(Constants.gui_ALIGN_VERTICAL))
					{
						item.Top = last_bottom + offset;
						last_bottom = item.Bottom;
					}
				}
			}
		}
		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormConfig_Shown(object sender, EventArgs e)
		{
			UpdateControls();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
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
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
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
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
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
		private void button_Default_Click(object sender, EventArgs e)
		{
			Default();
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

		private void checkBox_GateLinesEnabled_CheckedChanged(object sender, EventArgs e)
		{
			if (set_gate_lines_enabled_ != null) set_gate_lines_enabled_(checkBox_GateLinesEnabled.Checked);
		}

		private void checkBox_GatePointsEnabled_CheckedChanged(object sender, EventArgs e)
		{
			if (set_gate_points_enabled_ != null) set_gate_points_enabled_(checkBox_GatePointsEnabled.Checked);
		}
	}
}
