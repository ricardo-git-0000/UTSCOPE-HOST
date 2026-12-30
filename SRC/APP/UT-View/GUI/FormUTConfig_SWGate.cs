using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Printing;
using System.IO;
using System.Windows.Forms;
using UTSCOPE_Wrapper;
using UTView.JSON;
using UTView.TOOLS;
using WinControl;

namespace UTView.GUI
{
    public class FormUTConfig_SWGate : FormBase
    {
		#region Data Types

		public struct T_GUISWGate
		{
			public Color color;
			public CheckBox checkbox_enabled;
			public Panel panel_color;

			public GroupBox groupbox_gate_linked;
			public RadioButton radiobutton_independent;
			public RadioButton radiobutton_linked;

			public GroupBox groupbox_detection_type;
			public RadioButton radiobutton_minimum;
			public RadioButton radiobutton_maximum;
			public RadioButton radiobutton_positive_edge;
			public RadioButton radiobutton_negative_edge;
			public RadioButton radiobutton_maximum_peak;
			public RadioButton radiobutton_multiple_peak;

            public GroupBox groupbox_range;
            public CheckBox checkbox_range_enabled;
            public GUIControl start;
			public GUIControl width;
            public Button button_range;
            public Button open_file_button;
            public Label user_file_name;

            public GUIControl threshold;
		}

		#endregion Data Types

		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;
		private TabControl tabcontrol_ = null;
		private ColorDialog color_dialog_ = null;
        private OpenFileDialog open_file_dialog_ = new OpenFileDialog();

        private T_GUISWGate[] gui_gate;

		private FormUTConfig form_config_ = null;

		XMLAPPConfig xml_ = null;
		private String unit_ = "mm";
        private IJSONService<T_JSONGateList> _jsonGate;
        private String filePath_ = "GateList.json";

        #endregion Fields

        #region Properties

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public FormUTConfig_SWGate(Control.ControlCollection main_control, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) :
			base(main_control, display_rectangle, form_main)
		{
		Int32 i, n_gates, width=0, height=0;
		List<float> array_float = new List<float>();		
		Size size;

            GUIControlEnabled = false;

			form_config_ = form_config;
			if (FormMain != null) xml_ = new XMLAPPConfig(FormMain.XMLFile_APP);

			PanelMain.Padding = new Padding(0, 5, 0, 0);
			tabcontrol_ = new TabControl
			{
				Appearance = TabAppearance.Buttons,
				Dock = DockStyle.Fill,
				DrawMode = TabDrawMode.OwnerDrawFixed,
			};
			tabcontrol_.DrawItem += tabControl_DrawItem;
			tabcontrol_.TabPages.Clear();
			if ((n_gates = UTSCOPE.RangeSWGatesNumber()) < 0) n_gates = 1;

			gui_gate = new T_GUISWGate[n_gates];

			PanelMain.Controls.Add(tabcontrol_);
			for (i = 0; i < n_gates; i++)
			{
				tabcontrol_.TabPages.Add(new TabPage(String.Format("SW Gate {0}", i)));
				size = TabPage_Create(tabcontrol_.TabPages[tabcontrol_.TabPages.Count-1], ref gui_gate[i], i);
				if (size.Width > width) width = size.Width;
				if (size.Height > height) height = size.Height;
			}

			UpdateValue();

			// Panel Main Resize

			PanelMain.Width = width + PanelMain.Padding.Left + PanelMain.Padding.Right;
			PanelMain.Height = height + tabcontrol_.ItemSize.Height + PanelMain.Padding.Top + PanelMain.Padding.Bottom;

			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Size TabPage_Create (TabPage main_control, ref T_GUISWGate gui, Int32 id_gate)
		{
		Int32 i, data_int;
		List<float> array_float = new List<float>();
		Size result = new Size(0, 0);
		Color color;
		UTGraph.TOOLS.XMLViewConfiguration xml = null;

			if (FormMain != null) xml = new UTGraph.TOOLS.XMLViewConfiguration(FormMain.XMLFile_IMG);

			// Enabled
			gui.checkbox_enabled = new CheckBox
			{
				Name = String.Format("checkbox_enabled{0}_", id_gate),
				Text = "Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(5, 10)
			};
			gui.checkbox_enabled.CheckedChanged += new EventHandler(Set_GateEnabled);
			main_control.Controls.Add(gui.checkbox_enabled);

			// Color Panel
			gui.panel_color = new Panel
			{
				Name = String.Format("panel_color{0}_", id_gate),
				Text = "",
				BorderStyle = BorderStyle.Fixed3D,
				Location = new Point(gui.checkbox_enabled.Right + 5, gui.checkbox_enabled.Top),
				Height = gui.checkbox_enabled.Height,
				//Dock = DockStyle.None,
				//Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
			};
			gui.panel_color.Click += this.Color_Change;
			main_control.Controls.Add(gui.panel_color);

			if (xml != null && xml.GetColor(UTGraph.Constants.sASCAN_HORIZONTAL_CONFIG, String.Format("{0} {1}", UTGraph.Constants.app_SW_GATE, id_gate), out color))
				gui.color = gui.panel_color.BackColor = color;

            // Gate Range Value
            gui.groupbox_range = new GroupBox
            {
                Name = String.Format("groupbox_range{0}_", id_gate),
                Text = "Range Value",
                AutoSize = false,
                Font = font_checkbox_,
                Location = new Point(gui.checkbox_enabled.Left, gui.checkbox_enabled.Bottom + 5)
            };
            main_control.Controls.Add(gui.groupbox_range);
            
			// Enabled
            gui.checkbox_range_enabled = new CheckBox
            {
                Name = String.Format("checkbox_range_enabled{0}_", id_gate),
                Text = "Enabled range",
                AutoSize = true,
				Checked = true,
                ForeColor = color_checkbox_,
                Font = font_checkbox_,
                Location = new Point(gui.groupbox_range.DisplayRectangle.Left + 5, gui.groupbox_range.DisplayRectangle.Top + 5)
            };
            gui.checkbox_range_enabled.CheckedChanged += new EventHandler(Set_GateRangeEnabled);
			//gui.checkbox_range_enabled.Visible = false;
			gui.checkbox_range_enabled.Checked = true;
            gui.groupbox_range.Controls.Add(gui.checkbox_range_enabled);

            // Range List Button
            gui.button_range = new Button
            {
                Name = String.Format("button_range_{0}", id_gate),
                Text = "Range List",
                AutoSize = true,
                ForeColor = Color.Black,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
                Location = new Point(gui.checkbox_range_enabled.Right + 5, gui.checkbox_range_enabled.Top - 3),
                Width = 100,
            };
            gui.button_range.Click += new EventHandler(Set_LoadGateRangeList);
			//gui.button_range.Visible = false;
			gui.groupbox_range.Controls.Add(gui.button_range);

            // Load Range List
            gui.open_file_button = new Button
            {
                Name = "open_file_button",
                Image = Properties.Resources.folder1_16,
                Width = 22,
                Height = 22,
                Location = new Point(gui.button_range.Right, gui.button_range.Top - 2),
            };
            gui.open_file_button.Click += new EventHandler(open_file_button_Click);
            gui.groupbox_range.Controls.Add(gui.open_file_button);

            // User Range List File
            gui.user_file_name = new Label
            {
                Name = "user_file_name_",
                AutoSize = true,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Text = Path.GetFileName(filePath_),
                Location = new Point(gui.open_file_button.Right + 3, gui.open_file_button.Top + 4),
            };
            main_control.Controls.Add(gui.user_file_name);

            // Start
            gui.start = new GUIControl(gui.groupbox_range.Controls, "Start", "mm", gui.checkbox_range_enabled.Left, gui.button_range.Bottom + 5, 0, 2000, 2);
			gui.start.OnChangeEvent(Set_GateStart);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, out data_int))
				gui.start.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.start.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, out data_int)) gui.start.SetStepIndex(data_int);

            // Width
            gui.width = new GUIControl(gui.groupbox_range.Controls, "Width", "mm", gui.start.Right + 5, gui.start.Top(), 0, 2000, 2);
			gui.width.OnChangeEvent(Set_GateWidth);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, out data_int))
				gui.width.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.width.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, out data_int)) gui.width.SetStepIndex(data_int);

            gui.groupbox_range.Width = gui.width.Right + 5;
            gui.groupbox_range.Height = gui.width.Bottom + 5;
			gui.button_range.Width = gui.groupbox_range.Width - gui.button_range.Left - gui.open_file_button.Width - 8;
            gui.open_file_button.Left = gui.button_range.Right + 3;
            gui.open_file_button.Top = gui.button_range.Top + 1;

            // Threshold
            gui.threshold = new GUIControl(main_control.Controls, "Threshold", "%", gui.groupbox_range.Right + 5, gui.groupbox_range.Top + gui.width.Top(), 0, 100, 1);
			gui.threshold.OnChangeEvent(Set_GateThreshold);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, out data_int))
				gui.threshold.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.threshold.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, out data_int)) gui.threshold.SetStepIndex(data_int);

            gui.user_file_name.Left = gui.threshold.Left();
            gui.user_file_name.Top = gui.groupbox_range.Top + gui.open_file_button.Top + 2;

            // Gate Linked
            gui.groupbox_gate_linked = new GroupBox
			{
				Name = String.Format("groupbox_gate_linked{0}_", id_gate),
				Text = "Gate Linked",
				AutoSize = false,
				//ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(gui.groupbox_range.Left, gui.groupbox_range.Bottom + 5),
			};
			gui.groupbox_gate_linked.Visible = id_gate > 0 ? true : false;
			main_control.Controls.Add(gui.groupbox_gate_linked);

			// Independent
			gui.radiobutton_independent = new RadioButton
			{
				Name = String.Format("radiobutton_independent{0}_", id_gate),
				Text = "Independet",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			gui.radiobutton_independent.Click += new EventHandler(Set_FirstLinkedGate);
			gui.groupbox_gate_linked.Controls.Add(gui.radiobutton_independent);

			// First Gate Linked
			gui.radiobutton_linked = new RadioButton
			{
				Name = String.Format("radiobutton_linked{0}_", id_gate),
				Text = "First Gate Linked",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_independent.Left, gui.radiobutton_independent.Bottom + 5)
			};
			gui.radiobutton_linked.Click += new EventHandler(Set_FirstLinkedGate);
			gui.groupbox_gate_linked.Controls.Add(gui.radiobutton_linked);
			//gui.radiobutton_linked.Visible = false;

			gui.groupbox_gate_linked.Height = gui.radiobutton_linked.Bottom + 5;
			gui.groupbox_gate_linked.Width = gui.radiobutton_independent.Right > gui.radiobutton_linked.Right ? gui.radiobutton_independent.Right : gui.radiobutton_linked.Right;
			gui.groupbox_gate_linked.Width += 5;

			// Gate Detection Type
			gui.groupbox_detection_type = new GroupBox
			{
				Name = String.Format("groupbox_detection_type{0}_", id_gate),
				Text = "Detection Type",
				AutoSize = false,
				//ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(gui.groupbox_gate_linked.Right + 5, gui.groupbox_gate_linked.Top)
			};
			main_control.Controls.Add(gui.groupbox_detection_type);

			// Minimum
			gui.radiobutton_minimum = new RadioButton
			{
				Name = String.Format("radiobutton_minimum{0}_", id_gate),
				Text = "Minimum",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			gui.radiobutton_minimum.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_minimum);

			// Maximum
			gui.radiobutton_maximum = new RadioButton
			{
				Name = String.Format("radiobutton_maximum{0}_", id_gate),
				Text = "Maximum",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_minimum.Left, gui.radiobutton_minimum.Bottom + 5)
			};
			gui.radiobutton_maximum.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_maximum);

			// Positive Edge
			gui.radiobutton_positive_edge = new RadioButton
			{
				Name = String.Format("radiobutton_positive_edge{0}_", id_gate),
				Text = "Positive Edge",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_minimum.Right > gui.radiobutton_maximum.Right ? gui.radiobutton_minimum.Right : gui.radiobutton_maximum.Right, gui.radiobutton_minimum.Top)
			};
			gui.radiobutton_positive_edge.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_positive_edge);

			// Negative Edge
			gui.radiobutton_negative_edge = new RadioButton
			{
				Name = String.Format("radiobutton_negative_edge{0}_", id_gate),
				Text = "Negative Edge",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_positive_edge.Left, gui.radiobutton_maximum.Top)
			};
			gui.radiobutton_negative_edge.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_negative_edge);

			// Multiple Maximum Peak
			gui.radiobutton_multiple_peak = new RadioButton
			{
				Name = String.Format("radiobutton_multiple_peak{0}_", id_gate),
				Text = "Multiple Peaks",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_negative_edge.Right > gui.radiobutton_positive_edge.Right ? gui.radiobutton_negative_edge.Right : gui.radiobutton_positive_edge.Right, gui.radiobutton_minimum.Top)
			};
			gui.radiobutton_multiple_peak.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_multiple_peak);

			// Maximum Peak
			gui.radiobutton_maximum_peak = new RadioButton
			{
				Name = String.Format("radiobutton_maximum_peak{0}_", id_gate),
				Text = "Maximum Peak",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_negative_edge.Right > gui.radiobutton_positive_edge.Right ? gui.radiobutton_negative_edge.Right : gui.radiobutton_positive_edge.Right, gui.radiobutton_maximum.Top)
			};
			gui.radiobutton_maximum_peak.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_maximum_peak);

			gui.groupbox_detection_type.Height = gui.groupbox_gate_linked.Height;
			gui.groupbox_detection_type.Width = gui.threshold.Right - gui.groupbox_detection_type.Left;
			//gui.groupbox_detection_type.Width = gui.radiobutton_positive_edge.Right > gui.radiobutton_negative_edge.Right ? gui.radiobutton_positive_edge.Right : gui.radiobutton_negative_edge.Right;
			//gui.groupbox_detection_type.Width += 5;

			//gui.button_color_.Width = gui.threshold.Right - gui.button_color_.Left;
			gui.panel_color.Width = gui.threshold.Right - gui.panel_color.Left;

			// Panel Main Resize
			result.Width = gui.threshold.Right > gui.groupbox_detection_type.Right ? gui.threshold.Right : gui.groupbox_detection_type.Right;
			result.Width += 10;
			result.Height = gui.groupbox_detection_type.Bottom + 10;

			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitTime()
		{
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			unit_ = "μs";
			foreach (T_GUISWGate item in gui_gate)
			{
				item.start.SetUnit(unit_);
				item.width.SetUnit(unit_);
			}
			UpdateValue();
			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitDistance()
		{
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			unit_ = "mm";
			foreach (T_GUISWGate item in gui_gate)
			{
				item.start.SetUnit(unit_);
				item.width.SetUnit(unit_);
			}
			UpdateValue();
			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue(Int32 id_gate = -1)
		{
			bool gui_control_enabled = GUIControlEnabled;
			Int32 data_int;

			GUIControlEnabled = false;
			if (id_gate < 0)
			{
				for (id_gate = 0; id_gate < gui_gate.Length; id_gate++)
				{
					gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetSWGateEnable(id_gate) == 1 ? true : false;

					if (gui_gate[id_gate].start.Unit =="mm")
						gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateStartDistance(id_gate)));
					else gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateStartTime(id_gate)));
					if (gui_gate[id_gate].width.Unit == "mm") 
						gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateWidthDistance(id_gate)));
					else gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateWidthTime(id_gate)));

                    gui_gate[id_gate].threshold.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinSignalAmplitude_FSH()), Convert.ToDecimal(UTSCOPE.RangeMaxSignalAmplitude_FSH()));
					gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateThresholdValue(id_gate)));

					if (UTSCOPE.GetLogarithmicRepresentation() || UTSCOPE.ALOG_GetEnabled()) gui_gate[id_gate].threshold.SetUnit("dB");
					else gui_gate[id_gate].threshold.SetUnit("%");

					data_int = UTSCOPE.GetSWGateType(id_gate);
					if (data_int == 0) gui_gate[id_gate].radiobutton_minimum.Checked = true;
					else if (data_int == 2) gui_gate[id_gate].radiobutton_positive_edge.Checked = true;
					else if (data_int == 3) gui_gate[id_gate].radiobutton_negative_edge.Checked = true;
					else if (data_int == 4) gui_gate[id_gate].radiobutton_maximum_peak.Checked = true;
					else if (data_int == 6) gui_gate[id_gate].radiobutton_multiple_peak.Checked = true;
					else gui_gate[id_gate].radiobutton_maximum.Checked = true;

					gui_gate[id_gate].radiobutton_linked.Checked = UTSCOPE.GetSWGateFirstLinked(id_gate);
					gui_gate[id_gate].radiobutton_independent.Checked = !gui_gate[id_gate].radiobutton_linked.Checked;

					gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
					if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
					else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

					gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked && gui_gate[id_gate].checkbox_range_enabled.Checked);
					gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked && gui_gate[id_gate].checkbox_range_enabled.Checked);
					gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
					gui_gate[id_gate].groupbox_detection_type.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
					gui_gate[id_gate].groupbox_gate_linked.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
                    gui_gate[id_gate].button_range.Enabled = gui_gate[id_gate].checkbox_enabled.Checked && !gui_gate[id_gate].checkbox_range_enabled.Checked;

                    tabcontrol_.Invalidate();
				}
			}
			else if (id_gate >= 0 && id_gate < gui_gate.Length)
			{
				gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetSWGateEnable(id_gate) == 1 ? true : false;

				if (gui_gate[id_gate].start.Unit == "mm")
					gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateStartDistance(id_gate)));
				else gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateStartTime(id_gate)));
				if (gui_gate[id_gate].width.Unit == "mm")
					gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateWidthDistance(id_gate)));
				else gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateWidthTime(id_gate)));

                gui_gate[id_gate].threshold.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinSignalAmplitude_FSH()), Convert.ToDecimal(UTSCOPE.RangeMaxSignalAmplitude_FSH()));
				gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetSWGateThresholdValue(id_gate)));

				if (UTSCOPE.GetLogarithmicRepresentation() || UTSCOPE.ALOG_GetEnabled()) gui_gate[id_gate].threshold.SetUnit("dB");
				else gui_gate[id_gate].threshold.SetUnit("%");

				data_int = UTSCOPE.GetSWGateType(id_gate);
				if (data_int == 0) gui_gate[id_gate].radiobutton_minimum.Checked = true;
				else if (data_int == 2) gui_gate[id_gate].radiobutton_positive_edge.Checked = true;
				else if (data_int == 3) gui_gate[id_gate].radiobutton_negative_edge.Checked = true;
				else if (data_int == 4) gui_gate[id_gate].radiobutton_maximum_peak.Checked = true;
				else if (data_int == 6) gui_gate[id_gate].radiobutton_multiple_peak.Checked = true;
				else gui_gate[id_gate].radiobutton_maximum.Checked = true;

				//data_int = UTSCOPE.GetSWGateFirstLinked(id_gate);
				//if (data_int == 1) gui_gate[id_gate].radiobutton_linked.Checked = true;
				//else gui_gate[id_gate].radiobutton_independent.Checked = true;

				gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
				if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
				else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

				gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked && gui_gate[id_gate].checkbox_range_enabled.Checked);
				gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked && gui_gate[id_gate].checkbox_range_enabled.Checked);
				gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].groupbox_detection_type.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
				gui_gate[id_gate].groupbox_gate_linked.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
                gui_gate[id_gate].button_range.Enabled = gui_gate[id_gate].checkbox_enabled.Checked && !gui_gate[id_gate].checkbox_range_enabled.Checked;

                tabcontrol_.Invalidate();
			}
			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml_)
		{
			Int32 i;//, argb;

			if (xml_ != null)
			{
				for (i=0; i<gui_gate.Length; i++)
				{
					if (gui_gate[i].start != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_SW_GATE_START, gui_gate[i].start.StepIndex);
					if (gui_gate[i].width != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, gui_gate[i].width.StepIndex);
					if (gui_gate[i].threshold != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, gui_gate[i].threshold.StepIndex);
					//argb = gui_gate[i].color.ToArgb();
					//xml_.Set_APPOptions(String.Format("{0} {1}", Constants.app_SW_GATE, i), argb.ToString("X"));
				}
			}
		}

        #endregion Public Methods

        #region Private Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void LoadGateRangeList()
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                try
                {
                    if (!File.Exists(filePath_)) filePath_ = "GateList.json";
                    _jsonGate = new JSONService<T_JSONGateList>(filePath_);
                }
                catch (InvalidOperationException ex)
                {
                    MessageBox.Show($"Error abriendo el archivo '{gui_gate[id_gate].user_file_name.Text}': {ex.Message}", "Loading Gate Config",
                        MessageBoxButtons.OK, MessageBoxIcon.Error);
                    gui_gate[id_gate].user_file_name.Text = "GateList.json";
                    return;
                }

                if (!UTSCOPE.Acquiring())
                {
                    if (FormMain != null) FormMain.StopPaint();
                    foreach (T_JSONGateRangeList gate in _jsonGate.Settings.Gate)
                    {
                        UTSCOPE.SWGateRangeListClear(gate.IdGate);
                        foreach (T_JSONGateRange range in gate.GateRange)
                        {
                            UTSCOPE.SWGateRangeListDistanceAdd((float)range.Start, (float)range.End, (float)range.TriggerStart, (float)range.TriggerEnd, (float)range.AuxiliaryStart, (float)range.AuxiliaryEnd, gate.IdGate);
                        }
                        UTSCOPE.SWGateCreateRangeImage(gate.IdGate);
                    }
                    if (FormMain != null)
                    {
                        FormMain.UpdatePaint_Gate();
                        UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                    }
                }
                else
                {
                    foreach (T_JSONGateRangeList gate in _jsonGate.Settings.Gate)
                    {
                        UTSCOPE.SWGateRangeListClear(gate.IdGate);
                        foreach (T_JSONGateRange range in gate.GateRange)
                        {
                            UTSCOPE.SWGateRangeListDistanceAdd((float)range.Start, (float)range.End, (float)range.TriggerStart, (float)range.TriggerEnd, (float)range.AuxiliaryStart, (float)range.AuxiliaryEnd, gate.IdGate);
                        }
                        UTSCOPE.SWGateCreateRangeImage(gate.IdGate);
                    }
                    if (FormMain != null) FormMain.UpdatePaint_Gate();
                }
                gui_gate[id_gate].user_file_name.Text = Path.GetFileName(filePath_);
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void open_file_button_Click(object sender, EventArgs e)
        {
            String current_dir = Directory.GetCurrentDirectory();
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                open_file_dialog_.Filter = "Emission Focal Law Files |*.json";
                open_file_dialog_.Title = "Load Emission Focal Law File";
                if (open_file_dialog_.ShowDialog() == DialogResult.OK && open_file_dialog_.FileName != "")
                {
                    filePath_ = open_file_dialog_.FileName;
                    LoadGateRangeList();
                }
                Directory.SetCurrentDirectory(current_dir);
                if (form_config_ != null) form_config_.UpdateValue();
            }
        }

        #endregion Private Methods

        #region Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void tabControl_DrawItem(object sender, DrawItemEventArgs e)
        {
            Color text_color, tab_color;

            if (e.Index >= tabcontrol_.TabPages.Count || e.Index >= gui_gate.Length) return;
            //e.DrawBackground();

            text_color = gui_gate[e.Index].panel_color.BackColor;
            if (text_color != Color.White) tab_color = Color.White;
            else tab_color = Color.Black;

            using (Brush text_brush = new SolidBrush(text_color))
            using (Brush tab_brush = new SolidBrush(tab_color))
            using (StringFormat string_flags = new StringFormat())
            {

                e.Graphics.FillRectangle(tab_brush, e.Bounds);

                string_flags.Alignment = StringAlignment.Center;
                string_flags.LineAlignment = StringAlignment.Center;
                e.Graphics.DrawString(tabcontrol_.TabPages[e.Index].Text, e.Font, text_brush, tabcontrol_.GetTabRect(e.Index), new StringFormat(string_flags));
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_FirstLinkedGate(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        UTSCOPE.SetSWGateFirstLinked(id_gate, gui_gate[id_gate].radiobutton_linked.Checked);
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        UTSCOPE.SetSWGateFirstLinked(id_gate, gui_gate[id_gate].radiobutton_linked.Checked);
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }


                //	Int32 id_gate = tabcontrol_.SelectedIndex;

                //if (id_gate >= 0 && id_gate < gui_gate.Length)
                //{
                //	if (GUIControlEnabled)
                //	{
                //		GUIControlEnabled = false;
                //		//if (FormMain != null) FormMain.Stop();
                //		UTSCOPE.SetSWGateFirstLinked(id_gate, gui_gate[id_gate].radiobutton_linked.Checked);
                //		UpdateValue(id_gate);
                //		GUIControlEnabled = true;
                //	}
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateType(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        if (gui_gate[id_gate].radiobutton_minimum.Checked) UTSCOPE.SetSWGateType(id_gate, 0);
                        else if (gui_gate[id_gate].radiobutton_positive_edge.Checked) UTSCOPE.SetSWGateType(id_gate, 2);
                        else if (gui_gate[id_gate].radiobutton_negative_edge.Checked) UTSCOPE.SetSWGateType(id_gate, 3);
                        else if (gui_gate[id_gate].radiobutton_maximum_peak.Checked) UTSCOPE.SetSWGateType(id_gate, 4);
                        else if (gui_gate[id_gate].radiobutton_multiple_peak.Checked) UTSCOPE.SetSWGateType(id_gate, 6);
                        else UTSCOPE.SetSWGateType(id_gate, 1);
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        if (gui_gate[id_gate].radiobutton_minimum.Checked) UTSCOPE.SetSWGateType(id_gate, 0);
                        else if (gui_gate[id_gate].radiobutton_positive_edge.Checked) UTSCOPE.SetSWGateType(id_gate, 2);
                        else if (gui_gate[id_gate].radiobutton_negative_edge.Checked) UTSCOPE.SetSWGateType(id_gate, 3);
                        else if (gui_gate[id_gate].radiobutton_maximum_peak.Checked) UTSCOPE.SetSWGateType(id_gate, 4);
                        else if (gui_gate[id_gate].radiobutton_multiple_peak.Checked) UTSCOPE.SetSWGateType(id_gate, 6);
                        else UTSCOPE.SetSWGateType(id_gate, 1);
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateEnabled(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        UTSCOPE.SetSWGateEnable(id_gate, gui_gate[id_gate].checkbox_enabled.Checked ? 1 : 0);
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        UTSCOPE.SetSWGateEnable(id_gate, gui_gate[id_gate].checkbox_enabled.Checked ? 1 : 0);
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateRangeEnabled(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        UTSCOPE.SetSWGateRangeListEnabled(!gui_gate[id_gate].checkbox_range_enabled.Checked, id_gate);
                        if (!gui_gate[id_gate].checkbox_range_enabled.Checked) LoadGateRangeList();
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        UTSCOPE.SetSWGateRangeListEnabled(!gui_gate[id_gate].checkbox_range_enabled.Checked, id_gate);
                        if (!gui_gate[id_gate].checkbox_range_enabled.Checked) LoadGateRangeList();
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_LoadGateRangeList(object sender, EventArgs e)
        {

            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
                LoadGateRangeList();
                GUIControlEnabled = true;
            }
            //Int32 id_gate = tabcontrol_.SelectedIndex;

            //if (id_gate >= 0 && id_gate < gui_gate.Length)
            //{
            //    try
            //    {
            //        if (!File.Exists(filePath_)) filePath_ = "GateList.json";
            //        _jsonGate = new JSONService<T_JSONGateList>(filePath_);
            //    }
            //    catch (InvalidOperationException ex)
            //    {
            //        MessageBox.Show($"Error abriendo el archivo '{gui_gate[id_gate].user_file_name.Text}': {ex.Message}", "Loading Gate Config",
            //            MessageBoxButtons.OK, MessageBoxIcon.Error);
            //        gui_gate[id_gate].user_file_name.Text = "GateList.json";
            //        return;
            //    }

            //    if (GUIControlEnabled)
            //    {
            //        GUIControlEnabled = false;
            //        if (!UTSCOPE.Acquiring())
            //        {
            //            if (FormMain != null) FormMain.StopPaint();
            //            foreach (T_JSONGateRangeList gate in _jsonGate.Settings.Gate)
            //            {
            //                UTSCOPE.SWGateRangeListClear(gate.IdGate);
            //                foreach (T_JSONGateRange range in gate.GateRange)
            //                {
            //                    UTSCOPE.SWGateRangeListDistanceAdd((float)range.Start, (float)range.End, (float)range.TriggerStart, (float)range.TriggerEnd, (float)range.AuxiliaryStart, (float)range.AuxiliaryEnd, gate.IdGate);
            //                }
            //                UTSCOPE.SWGateCreateRangeImage(gate.IdGate);
            //            }
            //            if (FormMain != null)
            //            {
            //                FormMain.UpdatePaint_Gate();
            //                UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
            //            }
            //        }
            //        else
            //        {
            //            foreach (T_JSONGateRangeList gate in _jsonGate.Settings.Gate)
            //            {
            //                UTSCOPE.SWGateRangeListClear(gate.IdGate);
            //                foreach (T_JSONGateRange range in gate.GateRange)
            //                {
            //                    UTSCOPE.SWGateRangeListDistanceAdd((float)range.Start, (float)range.End, (float)range.TriggerStart, (float)range.TriggerEnd, (float)range.AuxiliaryStart, (float)range.AuxiliaryEnd, gate.IdGate);
            //                }
            //                UTSCOPE.SWGateCreateRangeImage(gate.IdGate);
            //            }
            //            if (FormMain != null) FormMain.UpdatePaint_Gate();
            //        }
            //        gui_gate[id_gate].user_file_name.Text = Path.GetFileName(filePath_);
            //        GUIControlEnabled = true;
            //    }
            //}
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateThreshold(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        UTSCOPE.SetSWGateThresholdValue(id_gate, Convert.ToSingle(gui_gate[id_gate].threshold.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        UTSCOPE.SetSWGateThresholdValue(id_gate, Convert.ToSingle(gui_gate[id_gate].threshold.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateStart(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        if (gui_gate[id_gate].start.Unit == "mm") UTSCOPE.SetSWGateStartDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
                        else UTSCOPE.SetSWGateStartTime(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        if (gui_gate[id_gate].start.Unit == "mm") UTSCOPE.SetSWGateStartDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
                        else UTSCOPE.SetSWGateStartTime(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Set_GateWidth(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;

            if (id_gate >= 0 && id_gate < gui_gate.Length)
            {
                if (GUIControlEnabled)
                {
                    GUIControlEnabled = false;
                    if (!UTSCOPE.Acquiring())
                    {
                        if (FormMain != null) FormMain.StopPaint();
                        if (gui_gate[id_gate].width.Unit == "mm") UTSCOPE.SetSWGateWidthDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
                        else UTSCOPE.SetSWGateWidthTime(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null)
                        {
                            FormMain.UpdatePaint_Gate();
                            UTSCOPE.UpdateScanData_SWGate(FormMain.UpdateDataPaint);
                            //FormMain.StartPaint(true);
                        }
                    }
                    else
                    {
                        if (gui_gate[id_gate].width.Unit == "mm") UTSCOPE.SetSWGateWidthDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
                        else UTSCOPE.SetSWGateWidthTime(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
                        UpdateValue(id_gate);
                        if (FormMain != null) FormMain.UpdatePaint_Gate();
                    }
                    GUIControlEnabled = true;
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Color_Change(object sender, EventArgs e)
        {
            Int32 id_gate = tabcontrol_.SelectedIndex;
            //UTGraph.TOOLS.XMLViewConfiguration xml = null;

            if (id_gate >= gui_gate.Length) return;

            color_dialog_ = new ColorDialog();
            // Keeps the user from selecting a custom color.
            color_dialog_.AllowFullOpen = false;
            // Allows the user to get help. (The default is false.)
            color_dialog_.ShowHelp = true;
            // Sets the initial color select to the current text color.
            //color_dialog_.Color = textBox1.ForeColor;

            // Update the text box color if the user clicks OK 
            if (color_dialog_.ShowDialog() == DialogResult.OK)
            {
                gui_gate[id_gate].color = gui_gate[id_gate].panel_color.BackColor = color_dialog_.Color;
                //tabcontrol_.TabPages[id_gate].ForeColor = color_dialog_.Color;
                if (FormMain != null)
                {
                    //xml = new UTGraph.TOOLS.XMLViewConfiguration(FormMain.XMLFile_IMG);
                    //form_config_.UpdateXML(ref xml);
                    //xml.CreateFile(FormMain.XMLFile_IMG);
                    FormMain.UpdatePaint_SWGateColor(color_dialog_.Color, id_gate);
                }
                tabcontrol_.Invalidate();
            }
        }

        #endregion Event Handlers
    }
}
