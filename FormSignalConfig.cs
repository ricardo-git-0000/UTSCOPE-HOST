using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;
using static UTGraph.CView;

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

    public partial class FormSignalConfig : Form
	{
		#region Fields
		private ColorDialog colorDialog;
		private FontDialog fontDialog;

		private CheckBox sample_raw_measures_cursor_1_ = null;
		private CheckBox amplitude_raw_measures_cursor_1_ = null;
		private CheckBox sample_raw_measures_cursor_2_ = null;
		private CheckBox amplitude_raw_measures_cursor_2_ = null;
		private TextBox sample_raw_measures_style_ = null;
		private TextBox amplitude_raw_measures_style_ = null;
		private TextBox hw_gate_measures_style_ = null;
		private TextBox sw_gate_measures_style_ = null;

		private List<CheckBox> sample_measures_cursor_1_ = new List<CheckBox>();
		private List<CheckBox> amplitude_measures_cursor_1_ = new List<CheckBox>();
		private List<CheckBox> sample_measures_cursor_2_ = new List<CheckBox>();
		private List<CheckBox> amplitude_measures_cursor_2_ = new List<CheckBox>();
		private List<TextBox> sample_measures_style_ = new List<TextBox>();
		private List<TextBox> amplitude_measures_style_ = new List<TextBox>();

		private Font font_default = new Font("Arial", 8, FontStyle.Regular);

		CGraph_Signal signal_graph_ = null;
		CSignal signal_ = null;
		bool gui_controls_enabled_ = true;
		private bool raw_data_measure_ = false;
		private Panel panel_2;
		private GroupBox groupBox_AScan_AlignHorizontal;
		private GroupBox groupBox_Signal;
		private Label label_Signal;
		private Label label_Background;
		private Label label3;
		private NumericUpDown numericUpDown_SignalWidth;
		private Panel panel_SignalColor;
		private Panel panel_BackColor;
		private GroupBox groupBox_Grid;
		private Label label_GridWidth;
		private NumericUpDown numericUpDown_GridWidth;
		private Panel panel_GridColor;
		private CheckBox checkBox_GridEnabled;
		private GroupBox groupBox_MeasureStyle_AlignHorizontal;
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
		private GroupBox groupBox_MeasureFont;
		private Panel panel_1;
		private GroupBox groupBox_Gates_AlignHorizontal;
		private GroupBox groupBox_SWGate;
		private Label label4;
		private NumericUpDown numericUpDown_SWGateWidth;
		private CheckBox checkBox_SWGateEnabled;
		private GroupBox groupBox_HWGate;
		private Label label7;
		private NumericUpDown numericUpDown_HWGateWidth;
		private CheckBox checkBox_HWGateEnabled;
		private GroupBox groupBox_MeasuresView_AlignHorizontal;
		private GroupBox groupBox_Measure_2;
		private GroupBox groupBox_Measure_1;
		private Button button_Default;
		private CView view_ = null;

		#endregion

		#region Properties

		#endregion

		#region Members 

		// -----------------------------------------------------------------------------
		/**
	
		*/
		// -----------------------------------------------------------------------------
		public FormSignalConfig(CGraph_Signal signal_graph, CSignal signal, CView view)
        {
			signal_graph_ = signal_graph;
			signal_ = signal;
			view_ = view;
			InitializeComponent();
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
			this.colorDialog = new System.Windows.Forms.ColorDialog();
			this.fontDialog = new System.Windows.Forms.FontDialog();
			this.panel_2 = new System.Windows.Forms.Panel();
			this.groupBox_AScan_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.groupBox_Signal = new System.Windows.Forms.GroupBox();
			this.label_Signal = new System.Windows.Forms.Label();
			this.label_Background = new System.Windows.Forms.Label();
			this.label3 = new System.Windows.Forms.Label();
			this.numericUpDown_SignalWidth = new System.Windows.Forms.NumericUpDown();
			this.panel_SignalColor = new System.Windows.Forms.Panel();
			this.panel_BackColor = new System.Windows.Forms.Panel();
			this.groupBox_Grid = new System.Windows.Forms.GroupBox();
			this.label_GridWidth = new System.Windows.Forms.Label();
			this.numericUpDown_GridWidth = new System.Windows.Forms.NumericUpDown();
			this.panel_GridColor = new System.Windows.Forms.Panel();
			this.checkBox_GridEnabled = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasureStyle_AlignHorizontal = new System.Windows.Forms.GroupBox();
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
			this.groupBox_MeasureFont = new System.Windows.Forms.GroupBox();
			this.panel_1 = new System.Windows.Forms.Panel();
			this.groupBox_Gates_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.groupBox_SWGate = new System.Windows.Forms.GroupBox();
			this.label4 = new System.Windows.Forms.Label();
			this.numericUpDown_SWGateWidth = new System.Windows.Forms.NumericUpDown();
			this.checkBox_SWGateEnabled = new System.Windows.Forms.CheckBox();
			this.groupBox_HWGate = new System.Windows.Forms.GroupBox();
			this.label7 = new System.Windows.Forms.Label();
			this.numericUpDown_HWGateWidth = new System.Windows.Forms.NumericUpDown();
			this.checkBox_HWGateEnabled = new System.Windows.Forms.CheckBox();
			this.groupBox_MeasuresView_AlignHorizontal = new System.Windows.Forms.GroupBox();
			this.groupBox_Measure_2 = new System.Windows.Forms.GroupBox();
			this.groupBox_Measure_1 = new System.Windows.Forms.GroupBox();
			this.button_Default = new System.Windows.Forms.Button();
			this.panel_2.SuspendLayout();
			this.groupBox_AScan_AlignHorizontal.SuspendLayout();
			this.groupBox_Signal.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SignalWidth)).BeginInit();
			this.groupBox_Grid.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_GridWidth)).BeginInit();
			this.groupBox_MeasureStyle_AlignHorizontal.SuspendLayout();
			this.groupBox_Cursor_2.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).BeginInit();
			this.groupBox_Cursor_1.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).BeginInit();
			this.panel_1.SuspendLayout();
			this.groupBox_Gates_AlignHorizontal.SuspendLayout();
			this.groupBox_SWGate.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SWGateWidth)).BeginInit();
			this.groupBox_HWGate.SuspendLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_HWGateWidth)).BeginInit();
			this.groupBox_MeasuresView_AlignHorizontal.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel_2
			// 
			this.panel_2.Controls.Add(this.groupBox_AScan_AlignHorizontal);
			this.panel_2.Controls.Add(this.groupBox_MeasureStyle_AlignHorizontal);
			this.panel_2.Location = new System.Drawing.Point(5, 235);
			this.panel_2.Name = "panel_2";
			this.panel_2.Size = new System.Drawing.Size(548, 151);
			this.panel_2.TabIndex = 10;
			// 
			// groupBox_AScan_AlignHorizontal
			// 
			this.groupBox_AScan_AlignHorizontal.Controls.Add(this.groupBox_Signal);
			this.groupBox_AScan_AlignHorizontal.Controls.Add(this.groupBox_Grid);
			this.groupBox_AScan_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_AScan_AlignHorizontal.Location = new System.Drawing.Point(277, 7);
			this.groupBox_AScan_AlignHorizontal.Name = "groupBox_AScan_AlignHorizontal";
			this.groupBox_AScan_AlignHorizontal.Size = new System.Drawing.Size(257, 137);
			this.groupBox_AScan_AlignHorizontal.TabIndex = 10;
			this.groupBox_AScan_AlignHorizontal.TabStop = false;
			this.groupBox_AScan_AlignHorizontal.Text = "A-Scan";
			// 
			// groupBox_Signal
			// 
			this.groupBox_Signal.Controls.Add(this.label_Signal);
			this.groupBox_Signal.Controls.Add(this.label_Background);
			this.groupBox_Signal.Controls.Add(this.label3);
			this.groupBox_Signal.Controls.Add(this.numericUpDown_SignalWidth);
			this.groupBox_Signal.Controls.Add(this.panel_SignalColor);
			this.groupBox_Signal.Controls.Add(this.panel_BackColor);
			this.groupBox_Signal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Signal.Location = new System.Drawing.Point(131, 22);
			this.groupBox_Signal.Name = "groupBox_Signal";
			this.groupBox_Signal.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Signal.TabIndex = 5;
			this.groupBox_Signal.TabStop = false;
			this.groupBox_Signal.Text = "Signal";
			// 
			// label_Signal
			// 
			this.label_Signal.AutoSize = true;
			this.label_Signal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_Signal.Location = new System.Drawing.Point(6, 29);
			this.label_Signal.Name = "label_Signal";
			this.label_Signal.Size = new System.Drawing.Size(47, 17);
			this.label_Signal.TabIndex = 4;
			this.label_Signal.Text = "Signal";
			// 
			// label_Background
			// 
			this.label_Background.AutoSize = true;
			this.label_Background.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_Background.Location = new System.Drawing.Point(6, 55);
			this.label_Background.Name = "label_Background";
			this.label_Background.Size = new System.Drawing.Size(39, 17);
			this.label_Background.TabIndex = 4;
			this.label_Background.Text = "Back";
			// 
			// label3
			// 
			this.label3.AutoSize = true;
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label3.Location = new System.Drawing.Point(6, 80);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(44, 17);
			this.label3.TabIndex = 4;
			this.label3.Text = "Width";
			// 
			// numericUpDown_SignalWidth
			// 
			this.numericUpDown_SignalWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_SignalWidth.Location = new System.Drawing.Point(56, 78);
			this.numericUpDown_SignalWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_SignalWidth.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_SignalWidth.Name = "numericUpDown_SignalWidth";
			this.numericUpDown_SignalWidth.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_SignalWidth.TabIndex = 3;
			this.numericUpDown_SignalWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_SignalWidth.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_SignalWidth.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_SignalColor
			// 
			this.panel_SignalColor.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_SignalColor.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_SignalColor.Location = new System.Drawing.Point(57, 26);
			this.panel_SignalColor.Name = "panel_SignalColor";
			this.panel_SignalColor.Size = new System.Drawing.Size(50, 20);
			this.panel_SignalColor.TabIndex = 1;
			this.panel_SignalColor.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// panel_BackColor
			// 
			this.panel_BackColor.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_BackColor.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_BackColor.Location = new System.Drawing.Point(57, 52);
			this.panel_BackColor.Name = "panel_BackColor";
			this.panel_BackColor.Size = new System.Drawing.Size(50, 20);
			this.panel_BackColor.TabIndex = 1;
			this.panel_BackColor.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// groupBox_Grid
			// 
			this.groupBox_Grid.Controls.Add(this.label_GridWidth);
			this.groupBox_Grid.Controls.Add(this.numericUpDown_GridWidth);
			this.groupBox_Grid.Controls.Add(this.panel_GridColor);
			this.groupBox_Grid.Controls.Add(this.checkBox_GridEnabled);
			this.groupBox_Grid.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Grid.Location = new System.Drawing.Point(5, 22);
			this.groupBox_Grid.Name = "groupBox_Grid";
			this.groupBox_Grid.Size = new System.Drawing.Size(120, 108);
			this.groupBox_Grid.TabIndex = 4;
			this.groupBox_Grid.TabStop = false;
			this.groupBox_Grid.Text = "Grid";
			// 
			// label_GridWidth
			// 
			this.label_GridWidth.AutoSize = true;
			this.label_GridWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_GridWidth.Location = new System.Drawing.Point(6, 80);
			this.label_GridWidth.Name = "label_GridWidth";
			this.label_GridWidth.Size = new System.Drawing.Size(44, 17);
			this.label_GridWidth.TabIndex = 4;
			this.label_GridWidth.Text = "Width";
			// 
			// numericUpDown_GridWidth
			// 
			this.numericUpDown_GridWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_GridWidth.Location = new System.Drawing.Point(56, 78);
			this.numericUpDown_GridWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_GridWidth.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_GridWidth.Name = "numericUpDown_GridWidth";
			this.numericUpDown_GridWidth.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_GridWidth.TabIndex = 3;
			this.numericUpDown_GridWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_GridWidth.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_GridWidth.ValueChanged += new System.EventHandler(this.ValueChanged);
			// 
			// panel_GridColor
			// 
			this.panel_GridColor.BackgroundImageLayout = System.Windows.Forms.ImageLayout.Center;
			this.panel_GridColor.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_GridColor.Location = new System.Drawing.Point(7, 52);
			this.panel_GridColor.Name = "panel_GridColor";
			this.panel_GridColor.Size = new System.Drawing.Size(105, 20);
			this.panel_GridColor.TabIndex = 1;
			this.panel_GridColor.Click += new System.EventHandler(this.panel_Color_DoubleClick);
			// 
			// checkBox_GridEnabled
			// 
			this.checkBox_GridEnabled.AutoSize = true;
			this.checkBox_GridEnabled.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_GridEnabled.Location = new System.Drawing.Point(6, 25);
			this.checkBox_GridEnabled.Name = "checkBox_GridEnabled";
			this.checkBox_GridEnabled.Size = new System.Drawing.Size(82, 21);
			this.checkBox_GridEnabled.TabIndex = 0;
			this.checkBox_GridEnabled.Text = "Enabled";
			this.checkBox_GridEnabled.UseVisualStyleBackColor = true;
			this.checkBox_GridEnabled.CheckedChanged += new System.EventHandler(this.ValueChanged);
			// 
			// groupBox_MeasureStyle_AlignHorizontal
			// 
			this.groupBox_MeasureStyle_AlignHorizontal.Controls.Add(this.groupBox_Cursor_2);
			this.groupBox_MeasureStyle_AlignHorizontal.Controls.Add(this.groupBox_Cursor_1);
			this.groupBox_MeasureStyle_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureStyle_AlignHorizontal.Location = new System.Drawing.Point(14, 7);
			this.groupBox_MeasureStyle_AlignHorizontal.Name = "groupBox_MeasureStyle_AlignHorizontal";
			this.groupBox_MeasureStyle_AlignHorizontal.Size = new System.Drawing.Size(257, 137);
			this.groupBox_MeasureStyle_AlignHorizontal.TabIndex = 9;
			this.groupBox_MeasureStyle_AlignHorizontal.TabStop = false;
			this.groupBox_MeasureStyle_AlignHorizontal.Text = "Measure Cursors Style";
			// 
			// groupBox_Cursor_2
			// 
			this.groupBox_Cursor_2.Controls.Add(this.label2);
			this.groupBox_Cursor_2.Controls.Add(this.numericUpDown_CursorWidth_2);
			this.groupBox_Cursor_2.Controls.Add(this.panel_CursorColor_2);
			this.groupBox_Cursor_2.Controls.Add(this.checkBox_CursorEnabled_2);
			this.groupBox_Cursor_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Cursor_2.Location = new System.Drawing.Point(132, 23);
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
			this.numericUpDown_CursorWidth_2.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_CursorWidth_2.Name = "numericUpDown_CursorWidth_2";
			this.numericUpDown_CursorWidth_2.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_CursorWidth_2.TabIndex = 3;
			this.numericUpDown_CursorWidth_2.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_CursorWidth_2.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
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
			this.panel_CursorColor_2.Click += new System.EventHandler(this.panel_Color_DoubleClick);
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
			this.groupBox_Cursor_1.Location = new System.Drawing.Point(6, 23);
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
			this.numericUpDown_CursorWidth_1.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_CursorWidth_1.Name = "numericUpDown_CursorWidth_1";
			this.numericUpDown_CursorWidth_1.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_CursorWidth_1.TabIndex = 3;
			this.numericUpDown_CursorWidth_1.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_CursorWidth_1.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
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
			this.panel_CursorColor_1.Click += new System.EventHandler(this.panel_Color_DoubleClick);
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
			// groupBox_MeasureFont
			// 
			this.groupBox_MeasureFont.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasureFont.Location = new System.Drawing.Point(5, 392);
			this.groupBox_MeasureFont.Name = "groupBox_MeasureFont";
			this.groupBox_MeasureFont.Size = new System.Drawing.Size(627, 128);
			this.groupBox_MeasureFont.TabIndex = 11;
			this.groupBox_MeasureFont.TabStop = false;
			this.groupBox_MeasureFont.Text = "Measure Style";
			// 
			// panel_1
			// 
			this.panel_1.Controls.Add(this.groupBox_Gates_AlignHorizontal);
			this.panel_1.Controls.Add(this.groupBox_MeasuresView_AlignHorizontal);
			this.panel_1.Location = new System.Drawing.Point(5, 56);
			this.panel_1.Name = "panel_1";
			this.panel_1.Size = new System.Drawing.Size(642, 173);
			this.panel_1.TabIndex = 12;
			// 
			// groupBox_Gates_AlignHorizontal
			// 
			this.groupBox_Gates_AlignHorizontal.Controls.Add(this.groupBox_SWGate);
			this.groupBox_Gates_AlignHorizontal.Controls.Add(this.groupBox_HWGate);
			this.groupBox_Gates_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Gates_AlignHorizontal.Location = new System.Drawing.Point(374, 7);
			this.groupBox_Gates_AlignHorizontal.Name = "groupBox_Gates_AlignHorizontal";
			this.groupBox_Gates_AlignHorizontal.Size = new System.Drawing.Size(257, 137);
			this.groupBox_Gates_AlignHorizontal.TabIndex = 11;
			this.groupBox_Gates_AlignHorizontal.TabStop = false;
			this.groupBox_Gates_AlignHorizontal.Text = "Gates";
			// 
			// groupBox_SWGate
			// 
			this.groupBox_SWGate.Controls.Add(this.label4);
			this.groupBox_SWGate.Controls.Add(this.numericUpDown_SWGateWidth);
			this.groupBox_SWGate.Controls.Add(this.checkBox_SWGateEnabled);
			this.groupBox_SWGate.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_SWGate.Location = new System.Drawing.Point(132, 34);
			this.groupBox_SWGate.Name = "groupBox_SWGate";
			this.groupBox_SWGate.Size = new System.Drawing.Size(120, 85);
			this.groupBox_SWGate.TabIndex = 5;
			this.groupBox_SWGate.TabStop = false;
			this.groupBox_SWGate.Text = "SW Gate";
			// 
			// label4
			// 
			this.label4.AutoSize = true;
			this.label4.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label4.Location = new System.Drawing.Point(6, 55);
			this.label4.Name = "label4";
			this.label4.Size = new System.Drawing.Size(44, 17);
			this.label4.TabIndex = 4;
			this.label4.Text = "Width";
			// 
			// numericUpDown_SWGateWidth
			// 
			this.numericUpDown_SWGateWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_SWGateWidth.Location = new System.Drawing.Point(56, 53);
			this.numericUpDown_SWGateWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_SWGateWidth.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_SWGateWidth.Name = "numericUpDown_SWGateWidth";
			this.numericUpDown_SWGateWidth.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_SWGateWidth.TabIndex = 3;
			this.numericUpDown_SWGateWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_SWGateWidth.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_SWGateWidth.ValueChanged += new System.EventHandler(this.ValueChanged_SWGates);
			// 
			// checkBox_SWGateEnabled
			// 
			this.checkBox_SWGateEnabled.AutoSize = true;
			this.checkBox_SWGateEnabled.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_SWGateEnabled.Location = new System.Drawing.Point(6, 25);
			this.checkBox_SWGateEnabled.Name = "checkBox_SWGateEnabled";
			this.checkBox_SWGateEnabled.Size = new System.Drawing.Size(82, 21);
			this.checkBox_SWGateEnabled.TabIndex = 0;
			this.checkBox_SWGateEnabled.Text = "Enabled";
			this.checkBox_SWGateEnabled.UseVisualStyleBackColor = true;
			this.checkBox_SWGateEnabled.CheckedChanged += new System.EventHandler(this.ValueChanged_SWGates);
			// 
			// groupBox_HWGate
			// 
			this.groupBox_HWGate.Controls.Add(this.label7);
			this.groupBox_HWGate.Controls.Add(this.numericUpDown_HWGateWidth);
			this.groupBox_HWGate.Controls.Add(this.checkBox_HWGateEnabled);
			this.groupBox_HWGate.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_HWGate.Location = new System.Drawing.Point(6, 34);
			this.groupBox_HWGate.Name = "groupBox_HWGate";
			this.groupBox_HWGate.Size = new System.Drawing.Size(120, 85);
			this.groupBox_HWGate.TabIndex = 4;
			this.groupBox_HWGate.TabStop = false;
			this.groupBox_HWGate.Text = "HW Gate";
			// 
			// label7
			// 
			this.label7.AutoSize = true;
			this.label7.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label7.Location = new System.Drawing.Point(6, 55);
			this.label7.Name = "label7";
			this.label7.Size = new System.Drawing.Size(44, 17);
			this.label7.TabIndex = 4;
			this.label7.Text = "Width";
			// 
			// numericUpDown_HWGateWidth
			// 
			this.numericUpDown_HWGateWidth.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.numericUpDown_HWGateWidth.Location = new System.Drawing.Point(56, 53);
			this.numericUpDown_HWGateWidth.Maximum = new decimal(new int[] {
            20,
            0,
            0,
            0});
			this.numericUpDown_HWGateWidth.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_HWGateWidth.Name = "numericUpDown_HWGateWidth";
			this.numericUpDown_HWGateWidth.Size = new System.Drawing.Size(55, 22);
			this.numericUpDown_HWGateWidth.TabIndex = 3;
			this.numericUpDown_HWGateWidth.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			this.numericUpDown_HWGateWidth.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
			this.numericUpDown_HWGateWidth.ValueChanged += new System.EventHandler(this.ValueChanged_HWGates);
			// 
			// checkBox_HWGateEnabled
			// 
			this.checkBox_HWGateEnabled.AutoSize = true;
			this.checkBox_HWGateEnabled.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.checkBox_HWGateEnabled.Location = new System.Drawing.Point(6, 25);
			this.checkBox_HWGateEnabled.Name = "checkBox_HWGateEnabled";
			this.checkBox_HWGateEnabled.Size = new System.Drawing.Size(82, 21);
			this.checkBox_HWGateEnabled.TabIndex = 0;
			this.checkBox_HWGateEnabled.Text = "Enabled";
			this.checkBox_HWGateEnabled.UseVisualStyleBackColor = true;
			this.checkBox_HWGateEnabled.CheckedChanged += new System.EventHandler(this.ValueChanged_HWGates);
			// 
			// groupBox_MeasuresView_AlignHorizontal
			// 
			this.groupBox_MeasuresView_AlignHorizontal.Controls.Add(this.groupBox_Measure_2);
			this.groupBox_MeasuresView_AlignHorizontal.Controls.Add(this.groupBox_Measure_1);
			this.groupBox_MeasuresView_AlignHorizontal.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_MeasuresView_AlignHorizontal.Location = new System.Drawing.Point(14, 7);
			this.groupBox_MeasuresView_AlignHorizontal.Name = "groupBox_MeasuresView_AlignHorizontal";
			this.groupBox_MeasuresView_AlignHorizontal.Size = new System.Drawing.Size(354, 157);
			this.groupBox_MeasuresView_AlignHorizontal.TabIndex = 10;
			this.groupBox_MeasuresView_AlignHorizontal.TabStop = false;
			this.groupBox_MeasuresView_AlignHorizontal.Text = "Measures View";
			// 
			// groupBox_Measure_2
			// 
			this.groupBox_Measure_2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_2.Location = new System.Drawing.Point(179, 22);
			this.groupBox_Measure_2.Name = "groupBox_Measure_2";
			this.groupBox_Measure_2.Size = new System.Drawing.Size(168, 128);
			this.groupBox_Measure_2.TabIndex = 3;
			this.groupBox_Measure_2.TabStop = false;
			this.groupBox_Measure_2.Text = "Cursor 2";
			// 
			// groupBox_Measure_1
			// 
			this.groupBox_Measure_1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_Measure_1.Location = new System.Drawing.Point(5, 22);
			this.groupBox_Measure_1.Name = "groupBox_Measure_1";
			this.groupBox_Measure_1.Size = new System.Drawing.Size(168, 128);
			this.groupBox_Measure_1.TabIndex = 4;
			this.groupBox_Measure_1.TabStop = false;
			this.groupBox_Measure_1.Text = "Cursor 1";
			// 
			// button_Default
			// 
			this.button_Default.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_Default.Location = new System.Drawing.Point(5, 12);
			this.button_Default.Name = "button_Default";
			this.button_Default.Size = new System.Drawing.Size(642, 38);
			this.button_Default.TabIndex = 13;
			this.button_Default.Text = "Default";
			this.button_Default.UseVisualStyleBackColor = true;
			this.button_Default.Click += new System.EventHandler(this.button_Default_Click);
			// 
			// FormSignalConfig
			// 
			this.ClientSize = new System.Drawing.Size(659, 535);
			this.Controls.Add(this.button_Default);
			this.Controls.Add(this.panel_1);
			this.Controls.Add(this.groupBox_MeasureFont);
			this.Controls.Add(this.panel_2);
			this.Cursor = System.Windows.Forms.Cursors.Default;
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Name = "FormSignalConfig";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Measure Cursor Config";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.FormSignalConfig_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.FormSignalConfig_FormClosed);
			this.Shown += new System.EventHandler(this.FormSignalConfig_Shown);
			this.panel_2.ResumeLayout(false);
			this.groupBox_AScan_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Signal.ResumeLayout(false);
			this.groupBox_Signal.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SignalWidth)).EndInit();
			this.groupBox_Grid.ResumeLayout(false);
			this.groupBox_Grid.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_GridWidth)).EndInit();
			this.groupBox_MeasureStyle_AlignHorizontal.ResumeLayout(false);
			this.groupBox_Cursor_2.ResumeLayout(false);
			this.groupBox_Cursor_2.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_2)).EndInit();
			this.groupBox_Cursor_1.ResumeLayout(false);
			this.groupBox_Cursor_1.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_CursorWidth_1)).EndInit();
			this.panel_1.ResumeLayout(false);
			this.groupBox_Gates_AlignHorizontal.ResumeLayout(false);
			this.groupBox_SWGate.ResumeLayout(false);
			this.groupBox_SWGate.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_SWGateWidth)).EndInit();
			this.groupBox_HWGate.ResumeLayout(false);
			this.groupBox_HWGate.PerformLayout();
			((System.ComponentModel.ISupportInitialize)(this.numericUpDown_HWGateWidth)).EndInit();
			this.groupBox_MeasuresView_AlignHorizontal.ResumeLayout(false);
			this.ResumeLayout(false);

		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void RawDataMeasureEnabled(bool data)
		{
			raw_data_measure_ = data;
			UpdateMeasureControls(signal_);
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdateMeasureControls(CSignal signal)
		{
			sample_measures_cursor_1_.Clear();
			sample_measures_cursor_2_.Clear();
			sample_measures_style_.Clear();

			amplitude_measures_cursor_1_.Clear();
			amplitude_measures_cursor_2_.Clear();
			amplitude_measures_style_.Clear();

			if (raw_data_measure_)
			{
				sample_raw_measures_cursor_1_ = new CheckBox { Text = "Sample Raw", AutoSize = true, Font = font_default };
				sample_raw_measures_cursor_1_.CheckedChanged += new EventHandler(ValueChanged);
				sample_raw_measures_cursor_2_ = new CheckBox { Text = "Sample Raw", AutoSize = true, Font = font_default };
				sample_raw_measures_cursor_2_.CheckedChanged += new EventHandler(ValueChanged);
				sample_raw_measures_style_ = new TextBox { Text = "Sample raw", TextAlign = HorizontalAlignment.Center, Font = font_default };
				sample_raw_measures_style_.Click += new EventHandler(textBox_Font_Click);

				amplitude_raw_measures_cursor_1_ = new CheckBox { Text = "Amplitude Raw", AutoSize = true, Font = font_default };
				amplitude_raw_measures_cursor_1_.CheckedChanged += new EventHandler(ValueChanged);
				amplitude_raw_measures_cursor_2_ = new CheckBox { Text = "Amplitude Raw", AutoSize = true, Font = font_default };
				amplitude_raw_measures_cursor_2_.CheckedChanged += new EventHandler(ValueChanged);
				amplitude_raw_measures_style_ = new TextBox { Text = "Amplitude raw", TextAlign = HorizontalAlignment.Center, Font = font_default };
				amplitude_raw_measures_style_.Click += new EventHandler(textBox_Font_Click);
			}

			//if (hw_gate_meaure_ != null || hw_gate_meaure_diff_ != null)
			if (view_ != null)
			{
				hw_gate_measures_style_ = new TextBox { Text = "HW Gate Measures", TextAlign = HorizontalAlignment.Center, Font = font_default };
				hw_gate_measures_style_.Click += new EventHandler(textBox_Font_Click);
			}
			//if (sw_gate_meaure_ != null || sw_gate_meaure_diff_ != null)
			if (view_ != null)
			{
				sw_gate_measures_style_ = new TextBox { Text = "SW Gate Measures", TextAlign = HorizontalAlignment.Center, Font = font_default };
				sw_gate_measures_style_.Click += new EventHandler(textBox_Font_Click);
			}

			foreach (CMeasure item in signal.MeasureCursor_1.SignalSampleValue())
			{
				sample_measures_cursor_1_.Add(new CheckBox { Text = item.Name, AutoSize = true, Font = font_default });
				sample_measures_cursor_2_.Add(new CheckBox { Text = item.Name, AutoSize = true, Font = font_default });
				sample_measures_style_.Add(new TextBox { Text = item.Name, TextAlign = HorizontalAlignment.Center, Font = font_default });
			}
			//foreach (CSignal.T_Value item in signal.SampleMeasures)
			//{
			//	sample_measures_cursor_1_.Add(new CheckBox { Text = item.name, AutoSize = true, Font = font_default });
			//	sample_measures_cursor_2_.Add(new CheckBox { Text = item.name, AutoSize = true, Font = font_default });
			//	sample_measures_style_.Add(new TextBox { Text = item.name, TextAlign = HorizontalAlignment.Center, Font = font_default });
			//}
			foreach (CheckBox item in sample_measures_cursor_1_) item.CheckedChanged += new EventHandler(ValueChanged);
			foreach (CheckBox item in sample_measures_cursor_2_) item.CheckedChanged += new EventHandler(ValueChanged);

			foreach (CMeasure item in signal.MeasureCursor_1.SignalAmplitudeValue())
			{
				amplitude_measures_cursor_1_.Add(new CheckBox { Text = item.Name, AutoSize = true, Font = font_default });
				amplitude_measures_cursor_2_.Add(new CheckBox { Text = item.Name, AutoSize = true, Font = font_default });
				amplitude_measures_style_.Add(new TextBox { Text = item.Name, TextAlign = HorizontalAlignment.Center, Font = font_default });
			}
			//foreach (CSignal.T_Value item in signal.AmplitudeMeasures)
			//{
			//	amplitude_measures_cursor_1_.Add(new CheckBox { Text = item.name, AutoSize = true, Font = font_default });
			//	amplitude_measures_cursor_2_.Add(new CheckBox { Text = item.name, AutoSize = true, Font = font_default });
			//	amplitude_measures_style_.Add(new TextBox { Text = item.name, TextAlign = HorizontalAlignment.Center, Font = font_default });
			//}
			foreach (CheckBox item in amplitude_measures_cursor_1_) item.CheckedChanged += new EventHandler(ValueChanged);
			foreach (CheckBox item in amplitude_measures_cursor_2_) item.CheckedChanged += new EventHandler(ValueChanged);

			//top = groupBox_Measure_1.DisplayRectangle.Top;
			while (groupBox_Measure_1.Controls.Count > 0) groupBox_Measure_1.Controls.RemoveAt(0);
			groupBox_Measure_1.Controls.Add(sample_raw_measures_cursor_1_);
			groupBox_Measure_1.Controls.Add(amplitude_raw_measures_cursor_1_);
			foreach (CheckBox item in sample_measures_cursor_1_) groupBox_Measure_1.Controls.Add(item);
			foreach (CheckBox item in amplitude_measures_cursor_1_) groupBox_Measure_1.Controls.Add(item);

			//top = groupBox_Measure_2.DisplayRectangle.Top;
			while (groupBox_Measure_2.Controls.Count > 0) groupBox_Measure_2.Controls.RemoveAt(0);
			groupBox_Measure_2.Controls.Add(sample_raw_measures_cursor_2_);
			groupBox_Measure_2.Controls.Add(amplitude_raw_measures_cursor_2_);
			foreach (CheckBox item in sample_measures_cursor_2_) groupBox_Measure_2.Controls.Add(item);
			foreach (CheckBox item in amplitude_measures_cursor_2_) groupBox_Measure_2.Controls.Add(item);

			while (groupBox_MeasureFont.Controls.Count > 0) groupBox_MeasureFont.Controls.RemoveAt(0);
			groupBox_MeasureFont.Controls.Add(sample_raw_measures_style_);
			groupBox_MeasureFont.Controls.Add(amplitude_raw_measures_style_);
			groupBox_MeasureFont.Controls.Add(hw_gate_measures_style_);
			groupBox_MeasureFont.Controls.Add(sw_gate_measures_style_);
			foreach (TextBox item in sample_measures_style_)
			{
				groupBox_MeasureFont.Controls.Add(item);
				item.Click += new EventHandler(textBox_Font_Click);
			}
			foreach (TextBox item in amplitude_measures_style_)
			{
				groupBox_MeasureFont.Controls.Add(item);
				item.Click += new EventHandler(textBox_Font_Click);
			}

			UpdateMeasureControlsPosition();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdateMeasureControlsPosition()
		{
			Int32 top, width = 0, left = 6;

			top = groupBox_Measure_1.DisplayRectangle.Top;

			if (sample_raw_measures_cursor_1_ != null)
			{
				sample_raw_measures_cursor_1_.Left = left;
				sample_raw_measures_cursor_1_.Top = top;
				top = sample_raw_measures_cursor_1_.Bottom;
				width = width < sample_raw_measures_cursor_1_.Width ? sample_raw_measures_cursor_1_.Width : width;
			}

			if (amplitude_raw_measures_cursor_1_ != null)
			{
				amplitude_raw_measures_cursor_1_.Left = left;
				amplitude_raw_measures_cursor_1_.Top = top;
				top = amplitude_raw_measures_cursor_1_.Bottom;
				width = width < amplitude_raw_measures_cursor_1_.Width ? amplitude_raw_measures_cursor_1_.Width : width;
			}

			foreach (CheckBox item in sample_measures_cursor_1_)
			{
				item.Left = left;
				item.Top = top;
				top = item.Bottom;// Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Height);
				width = width < item.Width ? item.Width : width;
			}

			foreach (CheckBox item in amplitude_measures_cursor_1_)
			{
				item.Left = left;
				item.Top = top;
				top = item.Bottom;// Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Height);
				width = width < item.Width ? item.Width : width;
			}

			top = groupBox_Measure_2.DisplayRectangle.Top;

			if (sample_raw_measures_cursor_2_ != null)
			{
				sample_raw_measures_cursor_2_.Left = left;
				sample_raw_measures_cursor_2_.Top = top;
				top = sample_raw_measures_cursor_2_.Bottom;
				width = width < sample_raw_measures_cursor_2_.Width ? sample_raw_measures_cursor_2_.Width : width;
			}

			if (amplitude_raw_measures_cursor_2_ != null)
			{
				amplitude_raw_measures_cursor_2_.Left = left;
				amplitude_raw_measures_cursor_2_.Top = top;
				top = amplitude_raw_measures_cursor_2_.Bottom;
				width = width < amplitude_raw_measures_cursor_2_.Width ? amplitude_raw_measures_cursor_2_.Width : width;
			}

			foreach (CheckBox item in sample_measures_cursor_2_)
			{
				//groupBox_Measure_2.Controls.Add(item);
				item.Left = left;
				item.Top = top;
				top = item.Bottom;// Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Height);
				width = width < item.Width ? item.Width : width;
			}

			foreach (CheckBox item in amplitude_measures_cursor_2_)
			{
				//groupBox_Measure_2.Controls.Add(item);
				item.Left = left;
				item.Top = top;
				top = item.Bottom;// Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Height);
				width = width < item.Width ? item.Width : width;
			}

			groupBox_Measure_1.Width = width + 2 * left;
			groupBox_Measure_2.Width = groupBox_Measure_1.Width;
			groupBox_Measure_1.Height = top + 5;
			groupBox_Measure_2.Height = groupBox_Measure_1.Height;
			groupBox_Measure_2.Left = groupBox_Measure_1.Right + 5;

			groupBox_MeasuresView_AlignHorizontal.Width = groupBox_Measure_2.Right + groupBox_Measure_1.Left;
			groupBox_MeasuresView_AlignHorizontal.Height = groupBox_Measure_2.Bottom + 5;

			//groupBox_MeasureStyle.Left = groupBox_MeasuresView.Right + 5;
			//if (groupBox_MeasuresView.Height > groupBox_MeasureStyle.Height)
			//	groupBox_MeasureStyle.Top = groupBox_MeasuresView.Top + (groupBox_MeasuresView.Height - groupBox_MeasureStyle.Height) / 2;
			//else groupBox_MeasuresView.Top = groupBox_MeasureStyle.Top + (groupBox_MeasureStyle.Height - groupBox_MeasuresView.Height) / 2;

			//groupBox_AScan.Left = groupBox_MeasureStyle.Right + 5;
			//if (groupBox_MeasureStyle.Height > groupBox_AScan.Height)
			//	groupBox_AScan.Top = groupBox_MeasureStyle.Top + (groupBox_MeasureStyle.Height - groupBox_AScan.Height) / 2;
			//else groupBox_MeasureStyle.Top = groupBox_AScan.Top + (groupBox_AScan.Height - groupBox_MeasureStyle.Height) / 2;

			groupBox_Gates_AlignHorizontal.Visible = false;
			//if (view_ != null && view_.view_signal_.hw_gate.Length > 0)
			{
				groupBox_Gates_AlignHorizontal.Visible = true;
				groupBox_HWGate.Visible = true;
				groupBox_SWGate.Visible = true;
				groupBox_Gates_AlignHorizontal.Left = groupBox_MeasuresView_AlignHorizontal.Right + 5;
			}
			//if (view_ != null && view_.view_signal_.sw_gate.Length > 0)
			//{
			//	groupBox_Gates.Visible = true;
			//	groupBox_SWGate.Visible = true;
			//	groupBox_Gates.Left = groupBox_AScan.Right + 5;
			//}
			if (groupBox_SWGate.Visible && !groupBox_HWGate.Visible) groupBox_Gates_AlignHorizontal.Width = groupBox_SWGate.Right + 5;
			else if (!groupBox_SWGate.Visible && groupBox_HWGate.Visible)
			{
				groupBox_HWGate.Left = groupBox_SWGate.Left;
				groupBox_Gates_AlignHorizontal.Width = groupBox_SWGate.Right + 5;
			}

			//if (groupBox_Gates.Visible)
			//{
			//	groupBox_MeasureFont.Width = groupBox_Gates.Right - groupBox_MeasuresView.Left;
			//	groupBox_MeasureFont.Left = groupBox_MeasuresView.Left;
			//	groupBox_MeasureFont.Top = groupBox_MeasuresView.Bottom > groupBox_Gates.Bottom ? groupBox_MeasuresView.Bottom : groupBox_Gates.Bottom;
			//	groupBox_MeasureFont.Top += 5;
			//}
			//else
			//{
			//	groupBox_MeasureFont.Width = groupBox_AScan.Right - groupBox_MeasuresView.Left;
			//	groupBox_MeasureFont.Left = groupBox_MeasuresView.Left;
			//	groupBox_MeasureFont.Top = groupBox_MeasuresView.Bottom > groupBox_AScan.Bottom ? groupBox_MeasuresView.Bottom : groupBox_AScan.Bottom;
			//	groupBox_MeasureFont.Top += 5;
			//}

			panel_1.Top = button_Default.Bottom + 5;
			panel_1.Width = groupBox_Gates_AlignHorizontal.Width + groupBox_MeasuresView_AlignHorizontal.Width + 14;
			panel_1.Height = groupBox_Gates_AlignHorizontal.Height > groupBox_MeasuresView_AlignHorizontal.Height ? groupBox_Gates_AlignHorizontal.Height : groupBox_MeasuresView_AlignHorizontal.Height;
			panel_1.Height += 10;

			panel_2.Top = panel_1.Bottom + 3;
			panel_2.Left = panel_1.Left;
			panel_2.Width = groupBox_AScan_AlignHorizontal.Width + groupBox_MeasureStyle_AlignHorizontal.Width + 14;
			panel_2.Height = groupBox_AScan_AlignHorizontal.Height > groupBox_MeasureStyle_AlignHorizontal.Height ? groupBox_AScan_AlignHorizontal.Height : groupBox_MeasureStyle_AlignHorizontal.Height;
			panel_2.Height += 10;

			if (panel_1.Width > panel_2.Width) panel_2.Width = panel_1.Width;
			else panel_1.Width = panel_2.Width;

			AlignHorizontalCenterControls(panel_1);
			AlignHorizontalCenterControls(panel_2);

			button_Default.Width = panel_2.Width;
			groupBox_MeasureFont.Width = panel_2.Width;
			groupBox_MeasureFont.Left = panel_2.Left;
			groupBox_MeasureFont.Top = panel_2.Bottom + 3;

			groupBox_MeasureFont.Top = panel_2.Bottom + 5;
			top = groupBox_MeasureFont.DisplayRectangle.Top;

			if (sample_raw_measures_style_ != null)
			{
				sample_raw_measures_style_.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				sample_raw_measures_style_.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * sample_raw_measures_style_.Left;
				sample_raw_measures_style_.Top = top + 5;
				top = sample_raw_measures_style_.Bottom;
			}

			if (amplitude_raw_measures_style_ != null)
			{
				amplitude_raw_measures_style_.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				amplitude_raw_measures_style_.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * amplitude_raw_measures_style_.Left;
				amplitude_raw_measures_style_.Top = top + 5;
				top = amplitude_raw_measures_style_.Bottom;
			}

			if (hw_gate_measures_style_ != null)
			{
				hw_gate_measures_style_.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				hw_gate_measures_style_.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * hw_gate_measures_style_.Left;
				hw_gate_measures_style_.Top = top + 5;
				top = hw_gate_measures_style_.Bottom;
				groupBox_HWGate.Visible = true;
			}
			else groupBox_HWGate.Visible = false;

			if (sw_gate_measures_style_ != null)
			{
				sw_gate_measures_style_.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				sw_gate_measures_style_.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * sw_gate_measures_style_.Left;
				sw_gate_measures_style_.Top = top + 5;
				top = sw_gate_measures_style_.Bottom;
				groupBox_SWGate.Visible = true;
			}
			else groupBox_SWGate.Visible = false;

			foreach (TextBox item in sample_measures_style_)
			{
				item.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				item.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * item.Left;
				item.Top = top + 5;
				top = item.Bottom;
			}

			foreach (TextBox item in amplitude_measures_style_)
			{
				item.Left = groupBox_MeasureFont.DisplayRectangle.Left + 5;
				item.Width = groupBox_MeasureFont.DisplayRectangle.Right - 2 * item.Left;
				item.Top = top + 5;
				top = item.Bottom;
			}

			groupBox_MeasureFont.Height = top + 5;

			Width = groupBox_MeasureFont.Right + 20;
			Height = groupBox_MeasureFont.Bottom + 50;
		}


		public void UpdateControls()
		{
			bool enabled, data_bool = false;
			Color color;
			bool gui_controls_enabled = gui_controls_enabled_;
			Int32 i;
			Font font = null;

			gui_controls_enabled_ = false;

			panel_GridColor.BackColor = signal_.GridColor;
			numericUpDown_GridWidth.Value = signal_.GridSizePen;
			checkBox_GridEnabled.Checked = signal_.GridVisible;

			panel_SignalColor.BackColor = signal_.SignalColor;
			numericUpDown_SignalWidth.Value = signal_.SignalWidth;

			//numericUpDown_SWGateWidth.Value = sw_gate_meaure_ != null && sw_gate_meaure_.Count > 0 ? sw_gate_meaure_[0].PenWidth : 1;
			//numericUpDown_HWGateWidth.Value = hw_gate_meaure_ != null && hw_gate_meaure_.Count > 0 ? hw_gate_meaure_[0].PenWidth : 1;
			if (view_ != null)
			{
				//enabled = false;
				//for (i = 0; i < view_.view_signal_.sw_gate.Length; i++)
				//{
				//	if (view_.view_signal_.sw_gate[i].view.size_pen <= 0) view_.view_signal_.sw_gate[i].view.size_pen = 1;
				//	enabled = enabled ? true : view_.view_signal_.sw_gate[i].enabled; 
				//}
				checkBox_SWGateEnabled.Checked = view_.SWGate_Enabled(signal_.OrthogonalDataFormatOrientation);// enabled;
				//enabled = false;
				//for (i = 0; i < view_.view_signal_.hw_gate.Length; i++)
				//{
				//	if (view_.view_signal_.hw_gate[i].view.size_pen <= 0) view_.view_signal_.hw_gate[i].view.size_pen = 1;
				//	enabled = enabled ? true : view_.view_signal_.hw_gate[i].enabled;
				//}
				checkBox_HWGateEnabled.Checked = view_.SWGate_Enabled(signal_.OrthogonalDataFormatOrientation); //enabled;
				numericUpDown_SWGateWidth.Value = view_.SWGate_SizePen(signal_.OrthogonalDataFormatOrientation);//.view_signal_.sw_gate.Length > 0 ? view_.view_signal_.sw_gate[0].view.size_pen : 1;
				numericUpDown_HWGateWidth.Value = view_.HWGate_SizePen(signal_.OrthogonalDataFormatOrientation);//.view_signal_.hw_gate.Length > 0 ? view_.view_signal_.hw_gate[0].view.size_pen : 1;
			}

			panel_BackColor.BackColor = signal_.BackColor;

			if (sample_raw_measures_style_ != null)
			{
				font = signal_.GetSignalSampleRawMeasureFont();
				sample_raw_measures_style_.Font = font != null ? font : sample_raw_measures_style_.Font;
			}
			
			if (amplitude_raw_measures_style_ != null)
			{
				font = signal_.GetSignalAmplitudeRawMeasureFont();
				amplitude_raw_measures_style_.Font = font != null ? font : amplitude_raw_measures_style_.Font;
			}

			if (view_ != null)
			{
				hw_gate_measures_style_.Font = view_.HWGate_Font(signal_.OrthogonalDataFormatOrientation);//.hw_gate[0].font;
				sw_gate_measures_style_.Font = view_.SWGate_Font(signal_.OrthogonalDataFormatOrientation);//.view_signal_.sw_gate[0].font;
				//if (view_.view_signal_.hw_gate.Length > 0) hw_gate_measures_style_.Font = view_.view_signal_.hw_gate[0].font;
				//if (view_.view_signal_.sw_gate.Length > 0) sw_gate_measures_style_.Font = view_.view_signal_.sw_gate[0].font;
			}

			for (i = 0; i < sample_measures_style_.Count; i++)
			{
				font = signal_.GetSignalSampleMeasureFont(sample_measures_style_[i].Text);
				sample_measures_style_[i].Font = font != null ? font : sample_measures_style_[i].Font;
			}
			for (i = 0; i < amplitude_measures_style_.Count; i++)
			{
				font = signal_.GetSignalAmplitudeMeasureFont(amplitude_measures_style_[i].Text);
				amplitude_measures_style_[i].Font = font != null ? font : amplitude_measures_style_[i].Font;
			}

			if (signal_.MeasureCursor_1 != null)
			{
				enabled = signal_.MeasureCursor_1.Enabled;
				color = signal_.MeasureCursor_1.Color;

				if (sample_raw_measures_cursor_1_ != null) sample_raw_measures_cursor_1_.Checked = signal_.GetSignalSampleRawMeasureEnabled(1);
				if (amplitude_raw_measures_cursor_1_ != null) amplitude_raw_measures_cursor_1_.Checked = signal_.GetSignalAmplitudeRawMeasureEnabled(1);
				for (i = 0; i < sample_measures_cursor_1_.Count; i++)
				{
					signal_.GetSignalSampleMeasureEnabled(sample_measures_cursor_1_[i].Text, out data_bool, 1);
					sample_measures_cursor_1_[i].Checked = data_bool;
				}
				for (i = 0; i < amplitude_measures_cursor_1_.Count; i++)
				{
					signal_.GetSignalAmplitudeMeasureEnabled(amplitude_measures_cursor_1_[i].Text, out data_bool, 1);
					amplitude_measures_cursor_1_[i].Checked = data_bool;
				}					

				groupBox_Measure_1.ForeColor = color;
				if (sample_raw_measures_cursor_1_ != null) sample_raw_measures_cursor_1_.ForeColor = color;
				if (amplitude_raw_measures_cursor_1_ != null) amplitude_raw_measures_cursor_1_.ForeColor = color;
				foreach (CheckBox item in sample_measures_cursor_1_) item.ForeColor = color;
				foreach (CheckBox item in amplitude_measures_cursor_1_) item.ForeColor = color;

				checkBox_CursorEnabled_1.ForeColor = color;
				panel_CursorColor_1.BackColor = color;
				numericUpDown_CursorWidth_1.ForeColor = color;
				numericUpDown_CursorWidth_1.Value = signal_.MeasureCursor_1.SizePen;

				checkBox_CursorEnabled_1.Checked = enabled;

				panel_CursorColor_1.Enabled = enabled;
				numericUpDown_CursorWidth_1.Enabled = enabled;
				groupBox_Measure_1.Enabled = enabled;
			}

			if (signal_.MeasureCursor_2 != null)
			{
				enabled = signal_.MeasureCursor_2.Enabled;
				color = signal_.MeasureCursor_2.Color;

				if (sample_raw_measures_cursor_2_ != null) sample_raw_measures_cursor_2_.Checked = signal_.GetSignalSampleRawMeasureEnabled(2);
				if (amplitude_raw_measures_cursor_2_ != null) amplitude_raw_measures_cursor_2_.Checked = signal_.GetSignalAmplitudeRawMeasureEnabled(2);
				for (i = 0; i < sample_measures_cursor_2_.Count; i++)
				{
					sample_measures_cursor_2_[i].Checked = signal_.GetSignalSampleMeasureEnabled(sample_measures_cursor_2_[i].Text, out data_bool, 2);
					sample_measures_cursor_2_[i].Checked = data_bool;
				}
					
				for (i = 0; i < amplitude_measures_cursor_2_.Count; i++)
				{
					amplitude_measures_cursor_2_[i].Checked = signal_.GetSignalAmplitudeMeasureEnabled(amplitude_measures_cursor_2_[i].Text, out data_bool, 2);
					amplitude_measures_cursor_2_[i].Checked = data_bool;
				}					

				groupBox_Measure_2.ForeColor = color;
				if (sample_raw_measures_cursor_2_ != null) sample_raw_measures_cursor_2_.ForeColor = color;
				if (amplitude_raw_measures_cursor_2_ != null) amplitude_raw_measures_cursor_2_.ForeColor = color;
				foreach (CheckBox item in sample_measures_cursor_2_) item.ForeColor = color;
				foreach (CheckBox item in amplitude_measures_cursor_2_) item.ForeColor = color;

				checkBox_CursorEnabled_2.ForeColor = color;
				panel_CursorColor_2.BackColor = color;
				numericUpDown_CursorWidth_2.ForeColor = color;
				numericUpDown_CursorWidth_2.Value = signal_.MeasureCursor_2.SizePen;

				checkBox_CursorEnabled_2.Checked = enabled;

				panel_CursorColor_2.Enabled = enabled;
				numericUpDown_CursorWidth_2.Enabled = enabled;
			}

			gui_controls_enabled_ = gui_controls_enabled;

		}

		public void UpdateConfig()
		{
			Font font;

			signal_.GridColor = panel_GridColor.BackColor;
			signal_.GridSizePen = Convert.ToInt32(numericUpDown_GridWidth.Value);
			signal_.GridVisible = checkBox_GridEnabled.Checked;

			signal_.SignalColor = panel_SignalColor.BackColor;
			signal_.BackColor = panel_BackColor.BackColor;
			signal_.SignalWidth = Convert.ToInt32(numericUpDown_SignalWidth.Value);

			if (view_ != null)
			{
				view_.SWGate_SizePen(Convert.ToInt32(numericUpDown_SWGateWidth.Value), signal_.OrthogonalDataFormatOrientation);
				view_.HWGate_SizePen(Convert.ToInt32(numericUpDown_HWGateWidth.Value), signal_.OrthogonalDataFormatOrientation);
				view_.SWGate_Font(sw_gate_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
				view_.HWGate_Font(hw_gate_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
				view_.SWGate_Enabled(checkBox_SWGateEnabled.Checked, signal_.OrthogonalDataFormatOrientation);
				view_.HWGate_Enabled(checkBox_HWGateEnabled.Checked, signal_.OrthogonalDataFormatOrientation);
				view_.ClearAmplitudeMeasure();
				foreach (TextBox item in sample_measures_style_)
				{
					if ((font = signal_.GetSignalSampleMeasureFont(item.Text)) != null)
						view_.AddAmplitudeMeasure(new CView.T_VIEW_Measure { font = font, name = item.Text });
				}

				view_.ClearSampleMeasure();
				foreach (TextBox item in amplitude_measures_style_)
				{
					if ((font = signal_.GetSignalSampleMeasureFont(item.Text)) != null)
						view_.AddSampleMeasure(new CView.T_VIEW_Measure { font = font, name = item.Text });
				}
			}

			UpdateConfig_MeasureCursor_1();
			UpdateConfig_MeasureCursor_2();
			UpdateConfig_MeasureDiff();

			signal_graph_.UpdateMeasurePosition();

			if (view_ != null) view_.UpdateView();
		}
		public void UpdateConfig_MeasureCursor_1()
		{
			Int32 i;

			if (signal_.MeasureCursor_1 != null)
			{
				foreach (TextBox item in sample_measures_style_) signal_.MeasureCursor_1.SignalSampleMeasureFont(item.Text, item.Font);
				foreach (TextBox item in amplitude_measures_style_) signal_.MeasureCursor_1.SignalAmplitudeMeasureFont(item.Text, item.Font);
				if (raw_data_measure_)
				{
					signal_.SetSignalSampleRawMeasureEnabled(sample_raw_measures_cursor_1_.Checked, 1);
					signal_.SetSignalAmplitudeRawMeasureEnabled(amplitude_raw_measures_cursor_1_.Checked, 1);
				}
				for (i = 0; i < sample_measures_cursor_1_.Count; i++) signal_.SetSignalSampleMeasureEnabled(sample_measures_cursor_1_[i].Text, sample_measures_cursor_1_[i].Checked, 1);
				for (i = 0; i < amplitude_measures_cursor_1_.Count; i++) signal_.SetSignalAmplitudeMeasureEnabled(amplitude_measures_cursor_1_[i].Text, amplitude_measures_cursor_1_[i].Checked, 1);

				if (view_ != null)
				{
					view_.MeasureCursor_1_Enabled(checkBox_CursorEnabled_1.Checked);
					view_.MeasureCursor_1_Color(panel_CursorColor_1.BackColor);
					view_.MeasureCursor_1_SizePen(Convert.ToInt32(numericUpDown_CursorWidth_1.Value));

					if (signal_ != null)						
					{
						if (sample_raw_measures_style_ != null) 
							view_.MeasureCursor_1_SampleRawFont(sample_raw_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
						if (sample_raw_measures_cursor_1_ != null)
							view_.MeasureCursor_1_SampleRawEnabled(sample_raw_measures_cursor_1_.Checked, signal_.OrthogonalDataFormatOrientation);
						if (amplitude_raw_measures_style_ != null)
							view_.MeasureCursor_1_AmplitudeRawFont(amplitude_raw_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
						if (amplitude_raw_measures_cursor_1_ != null)
							view_.MeasureCursor_1_AmplitudeRawEnabled(amplitude_raw_measures_cursor_1_.Checked, signal_.OrthogonalDataFormatOrientation);
					}
				}
			}
			signal_graph_.UpdateMeasurePosition();

			if (view_ != null) view_.Update_MeasureCursor_1();
		}

		public void UpdateConfig_MeasureCursor_2()
		{
			Int32 i;

			if (signal_.MeasureCursor_2 != null)
			{
				foreach (TextBox item in sample_measures_style_) signal_.MeasureCursor_2.SignalSampleMeasureFont(item.Text, item.Font);
				foreach (TextBox item in amplitude_measures_style_) signal_.MeasureCursor_2.SignalAmplitudeMeasureFont(item.Text, item.Font);
				if (raw_data_measure_)
				{
					signal_.SetSignalSampleRawMeasureEnabled(sample_raw_measures_cursor_2_.Checked, 2);
					signal_.SetSignalAmplitudeRawMeasureEnabled(amplitude_raw_measures_cursor_2_.Checked, 2);
				}
				for (i = 0; i < sample_measures_cursor_2_.Count; i++) signal_.SetSignalSampleMeasureEnabled(sample_measures_cursor_2_[i].Text, sample_measures_cursor_2_[i].Checked, 2);
				for (i = 0; i < amplitude_measures_cursor_2_.Count; i++) signal_.SetSignalAmplitudeMeasureEnabled(amplitude_measures_cursor_2_[i].Text, amplitude_measures_cursor_2_[i].Checked, 2);

				if (view_ != null)
				{
					view_.MeasureCursor_2_Enabled(checkBox_CursorEnabled_2.Checked);
					view_.MeasureCursor_2_Color(panel_CursorColor_2.BackColor);
					view_.MeasureCursor_2_SizePen(Convert.ToInt32(numericUpDown_CursorWidth_2.Value));

					if (signal_ != null)
					{
						if (sample_raw_measures_style_ != null) 
							view_.MeasureCursor_2_SampleRawFont(sample_raw_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
						if (amplitude_raw_measures_style_ != null)
							view_.MeasureCursor_2_AmplitudeRawFont(amplitude_raw_measures_style_.Font, signal_.OrthogonalDataFormatOrientation);
						if (sample_raw_measures_cursor_2_ != null)
							view_.MeasureCursor_2_SampleRawEnabled(sample_raw_measures_cursor_2_.Checked, signal_.OrthogonalDataFormatOrientation);
						if (amplitude_raw_measures_cursor_2_ != null)
							view_.MeasureCursor_2_AmplitudeRawEnabled(amplitude_raw_measures_cursor_2_.Checked, signal_.OrthogonalDataFormatOrientation);
					}
				}
			}
			signal_graph_.UpdateMeasurePosition();

			if (view_ != null) view_.Update_MeasureCursor_2();
		}
		public void UpdateConfig_MeasureDiff()
		{
			Int32 i;

			if (signal_.MeasureDiff != null)
			{
				if (sample_raw_measures_style_ != null) signal_.MeasureDiff.SampleRawMeasureFont(sample_raw_measures_style_.Font);
				if (amplitude_raw_measures_style_ != null) signal_.MeasureDiff.AmplitudeRawMeasureFont(amplitude_raw_measures_style_.Font);
				foreach (TextBox item in sample_measures_style_) signal_.MeasureDiff.SampleMeasureFont(item.Text, item.Font);
				foreach (TextBox item in amplitude_measures_style_) signal_.MeasureDiff.AmplitudeMeasureFont(item.Text, item.Font);
				//signal_.MeasureDiff.SetColor(panel_CursorColor_1.BackColor);

				if (sample_raw_measures_cursor_1_ != null) 
					signal_.MeasureDiff.SampleRawMeasureEnabled(sample_raw_measures_cursor_1_.Checked && sample_raw_measures_cursor_2_.Checked);
				if (amplitude_raw_measures_cursor_1_ != null) 
					signal_.MeasureDiff.AmplitudeRawMeasureEnabled(amplitude_raw_measures_cursor_1_.Checked && amplitude_raw_measures_cursor_2_.Checked);
				for (i = 0; i < sample_measures_cursor_1_.Count; i++) 
					signal_.MeasureDiff.SampleMeasureEnabled(sample_measures_cursor_1_[i].Text, sample_measures_cursor_1_[i].Checked && sample_measures_cursor_2_[i].Checked);
				for (i = 0; i < amplitude_measures_cursor_1_.Count; i++) 
					signal_.MeasureDiff.AmplitudeMeasureEnabled(amplitude_measures_cursor_1_[i].Text, amplitude_measures_cursor_1_[i].Checked && amplitude_measures_cursor_2_[i].Checked);
			}
		}

		public void UpdateConfig_HWGates()
		{
			if (view_ != null)
			{
				view_.HWGate_SizePen(Convert.ToInt32(numericUpDown_HWGateWidth.Value), signal_.OrthogonalDataFormatOrientation);
				view_.HWGate_Enabled(checkBox_HWGateEnabled.Checked, signal_.OrthogonalDataFormatOrientation);
				//for (i = 0; i < view_.view_signal_.hw_gate.Length; i++)
				//{
				//	view_.HWGate_SizePen(Convert.ToInt32(numericUpDown_HWGateWidth.Value), i);
				//	view_.HWGate_Enabled(checkBox_HWGateEnabled.Checked, i);
				//}
				view_.Update_HWGates();
			}
		}
		public void UpdateConfig_SWGates()
		{
			if (view_ != null)
			{
				view_.SWGate_SizePen(Convert.ToInt32(numericUpDown_SWGateWidth.Value), signal_.OrthogonalDataFormatOrientation);
				view_.SWGate_Enabled(checkBox_SWGateEnabled.Checked, signal_.OrthogonalDataFormatOrientation);
				//for (i = 0; i < view_.view_signal_.sw_gate.Length; i++)
				//{
				//	view_.SWGate_SizePen(Convert.ToInt32(numericUpDown_SWGateWidth.Value), i);
				//	view_.SWGate_Enabled(checkBox_SWGateEnabled.Checked, i);
				//}
				view_.Update_SWGates();
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Default()
		{
			Color color;
			bool enabled, gui_controls_enabled = gui_controls_enabled_;
			Int32 i;

			gui_controls_enabled_ = false;

			panel_GridColor.BackColor = Color.LightGray;
			numericUpDown_GridWidth.Value = 1;
			checkBox_GridEnabled.Checked = true;

			panel_SignalColor.BackColor = Color.Black;
			panel_BackColor.BackColor = Color.White;
			numericUpDown_SignalWidth.Value = 1;

			checkBox_SWGateEnabled.Checked = true;
			checkBox_HWGateEnabled.Checked = true;
			numericUpDown_SWGateWidth.Value = 2;
			numericUpDown_HWGateWidth.Value = 2;

			if (sample_raw_measures_style_ != null)
				sample_raw_measures_style_.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);

			if (amplitude_raw_measures_style_ != null)
				amplitude_raw_measures_style_.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);

			hw_gate_measures_style_.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			sw_gate_measures_style_.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);

			for (i = 0; i < sample_measures_style_.Count; i++)
				sample_measures_style_[i].Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
			for (i = 0; i < amplitude_measures_style_.Count; i++)
				amplitude_measures_style_[i].Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);

			if (signal_.MeasureCursor_1 != null)
			{
				enabled = true;
				color = Color.Blue;
				if (sample_raw_measures_cursor_1_ != null) sample_raw_measures_cursor_1_.Checked = enabled;
				if (amplitude_raw_measures_cursor_1_ != null) amplitude_raw_measures_cursor_1_.Checked = enabled;
				for (i = 0; i < sample_measures_cursor_1_.Count; i++) sample_measures_cursor_1_[i].Checked = enabled;
				for (i = 0; i < amplitude_measures_cursor_1_.Count; i++) amplitude_measures_cursor_1_[i].Checked = enabled;

				groupBox_Measure_1.ForeColor = color;
				if (sample_raw_measures_cursor_1_ != null) sample_raw_measures_cursor_1_.ForeColor = color;
				if (amplitude_raw_measures_cursor_1_ != null) amplitude_raw_measures_cursor_1_.ForeColor = color;
				foreach (CheckBox item in sample_measures_cursor_1_) item.ForeColor = color;
				foreach (CheckBox item in amplitude_measures_cursor_1_) item.ForeColor = color;

				checkBox_CursorEnabled_1.ForeColor = color;
				panel_CursorColor_1.BackColor = color;
				numericUpDown_CursorWidth_1.ForeColor = color;
				numericUpDown_CursorWidth_1.Value = 1;

				checkBox_CursorEnabled_1.Checked = enabled;
				panel_CursorColor_1.Enabled = enabled;
				numericUpDown_CursorWidth_1.Enabled = enabled;
				groupBox_Measure_1.Enabled = enabled;
			}

			if (signal_.MeasureCursor_2 != null)
			{
				enabled = true;
				color = Color.Red;

				if (sample_raw_measures_cursor_2_ != null) sample_raw_measures_cursor_2_.Checked = enabled;
				if (amplitude_raw_measures_cursor_2_ != null) amplitude_raw_measures_cursor_2_.Checked = enabled;
				for (i = 0; i < sample_measures_cursor_2_.Count; i++) sample_measures_cursor_2_[i].Checked = enabled;
				for (i = 0; i < amplitude_measures_cursor_2_.Count; i++) amplitude_measures_cursor_2_[i].Checked = enabled;

				groupBox_Measure_2.ForeColor = color;
				if (sample_raw_measures_cursor_2_ != null) sample_raw_measures_cursor_2_.ForeColor = color;
				if (amplitude_raw_measures_cursor_2_ != null) amplitude_raw_measures_cursor_2_.ForeColor = color;
				foreach (CheckBox item in sample_measures_cursor_2_) item.ForeColor = color;
				foreach (CheckBox item in amplitude_measures_cursor_2_) item.ForeColor = color;

				checkBox_CursorEnabled_2.ForeColor = color;
				panel_CursorColor_2.BackColor = color;
				numericUpDown_CursorWidth_2.ForeColor = color;
				numericUpDown_CursorWidth_2.Value = 1;

				checkBox_CursorEnabled_2.Checked = enabled;

				panel_CursorColor_2.Enabled = enabled;
				numericUpDown_CursorWidth_2.Enabled = enabled;
			}

			UpdateMeasureControlsPosition();
			UpdateConfig();

			gui_controls_enabled_ = gui_controls_enabled;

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
				//foreach (Control item in control.Controls)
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

		private void FormSignalConfig_Shown(object sender, EventArgs e)
		{
			UpdateControls();
			UpdateMeasureControlsPosition();
		}

		private void textBox_Font_Click(object sender, EventArgs e)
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
			UpdateMeasureControlsPosition();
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
		private void ValueChanged_HWGates(object sender, EventArgs e)
		{
			bool gui_controls_enabled = gui_controls_enabled_;

			if (!gui_controls_enabled_) return;
			gui_controls_enabled_ = false;
			UpdateConfig_HWGates();
			UpdateControls();
			gui_controls_enabled_ = gui_controls_enabled;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ValueChanged_SWGates(object sender, EventArgs e)
		{
			bool gui_controls_enabled = gui_controls_enabled_;

			if (!gui_controls_enabled_) return;
			gui_controls_enabled_ = false;
			UpdateConfig_SWGates();
			UpdateControls();
			gui_controls_enabled_ = gui_controls_enabled;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormSignalConfig_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormSignalConfig_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers

		private void button_Default_Click(object sender, EventArgs e)
		{
			Default();
		}
	}
}
