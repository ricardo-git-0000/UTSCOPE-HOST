using UTView.TOOLS;
using UTSCOPE_Wrapper;
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Windows.Forms;
using WinControl;

namespace UTView.GUI
{
    public class FormUTConfig_HWGate : FormBase
    {
		#region Data Types

		public struct T_GUIHWGate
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

			public GUIControl start;
			public GUIControl width;
			public GUIControl threshold;
		}

		#endregion Data Types

		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;
		private TabControl tabcontrol_ = null;
		private ColorDialog color_dialog_ = null;

		private T_GUIHWGate[] gui_gate;

		private FormUTConfig form_config_ = null;

		XMLAPPConfig xml_ = null;

		private String unit_ = "mm";

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_HWGate(Control.ControlCollection main_control, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) :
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
			if ((n_gates = UTSCOPE.RangeHWGatesNumber()) < 0) n_gates = 1;

			gui_gate = new T_GUIHWGate[n_gates];

			PanelMain.Controls.Add(tabcontrol_);
			for (i = 0; i < n_gates; i++)
			{
				tabcontrol_.TabPages.Add(new TabPage(String.Format("HW Gate {0}", i)));
				size = TabPage_Create(tabcontrol_.TabPages[tabcontrol_.TabPages.Count-1], ref gui_gate[i], i);
				if (size.Width > width) width = size.Width;
				if (size.Height > height) height = size.Height;
			}

			// Panel Main Resize

			PanelMain.Width = width + PanelMain.Padding.Left + PanelMain.Padding.Right;
			PanelMain.Height = height + tabcontrol_.ItemSize.Height + PanelMain.Padding.Top + PanelMain.Padding.Bottom;

			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Size TabPage_Create (TabPage main_control, ref T_GUIHWGate gui, Int32 id_gate)
		{
		Int32 data_int, a = 0, r = 0, g = 0, b = 0;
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
			gui.panel_color.Click += new EventHandler(Color_Change);
			main_control.Controls.Add(gui.panel_color);

			if (xml != null && xml.GetColor(UTGraph.Constants.sASCAN_HORIZONTAL_CONFIG, String.Format("{0} {1}", UTGraph.Constants.app_HW_GATE, id_gate), out color))
				gui.color = gui.panel_color.BackColor = color;

            // Start
            gui.start = new GUIControl(main_control.Controls, "Start", "mm", gui.checkbox_enabled.Left, gui.checkbox_enabled.Bottom + 5, 0, 2000, 2);
			gui.start.OnChangeEvent(Set_GateStart);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_START, out data_int))
				gui.start.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_START, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.start.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_START, out data_int)) gui.start.SetStepIndex(data_int);

			// Width
			gui.width = new GUIControl(main_control.Controls, "Width", "mm", gui.start.Right + 5, gui.start.Top(), 0, 2000, 2);
			gui.width.OnChangeEvent(Set_GateWidth);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_WIDTH, out data_int))
				gui.width.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_WIDTH, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.width.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_WIDTH, out data_int)) gui.width.SetStepIndex(data_int);

			// Threshold
			gui.threshold = new GUIControl(main_control.Controls, "Threshold", "%", gui.width.Right + 5, gui.width.Top(), UTSCOPE.RangeMinSignalAmplitude_FSH(), UTSCOPE.RangeMaxSignalAmplitude_FSH(), 1);
			gui.threshold.OnChangeEvent(Set_GateThreshold);

			if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_THRESHOLD, out data_int))
				gui.threshold.SetPrecision(data_int);
			array_float.Clear();
			if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_THRESHOLD, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			gui.threshold.Steps(array_float);
			if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_HW_GATE_THRESHOLD, out data_int)) gui.threshold.SetStepIndex(data_int);

			// Gate Linked
			gui.groupbox_gate_linked = new GroupBox
			{
				Name = String.Format("groupbox_gate_linked{0}_", id_gate),
				Text = "Linked Gate",
				AutoSize = false,
				//ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(gui.start.Left(), gui.start.Bottom + 5),
			};
			gui.groupbox_gate_linked.Visible = id_gate > 0 ? true : false;
			main_control.Controls.Add(gui.groupbox_gate_linked);

			// Independent
			gui.radiobutton_independent = new RadioButton
			{
				Name = String.Format("radiobutton_independent{0}_", id_gate),
				Text = "Independent",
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
				Text = "Linked to the First Gate",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.radiobutton_independent.Left, gui.radiobutton_independent.Bottom + 5)
			};
			gui.radiobutton_linked.Click += new EventHandler(Set_FirstLinkedGate);
			gui.groupbox_gate_linked.Controls.Add(gui.radiobutton_linked);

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
				Location = new Point(gui.radiobutton_minimum.Right + 35, gui.radiobutton_minimum.Top)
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
				Location = new Point(gui.radiobutton_positive_edge.Left, gui.radiobutton_positive_edge.Bottom + 5)
			};
			gui.radiobutton_negative_edge.Click += new EventHandler(Set_GateType);
			gui.groupbox_detection_type.Controls.Add(gui.radiobutton_negative_edge);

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

			UpdateValue(id_gate);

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
			foreach (T_GUIHWGate item in gui_gate)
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
			foreach (T_GUIHWGate item in gui_gate)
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
					gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetHWGateEnable(id_gate) == 1 ? true : false;

					if (gui_gate[id_gate].start.Unit == "mm") 
						gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartDistance(id_gate)));
					else gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartTime(id_gate)));
					if (gui_gate[id_gate].width.Unit == "mm") 
						gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthDistance(id_gate)));
					else gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthTime(id_gate)));
					gui_gate[id_gate].threshold.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinSignalAmplitude_FSH()), Convert.ToDecimal(UTSCOPE.RangeMaxSignalAmplitude_FSH()));
					gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateThresholdValue(id_gate)));

					if (UTSCOPE.GetLogarithmicRepresentation() || UTSCOPE.ALOG_GetEnabled()) gui_gate[id_gate].threshold.SetUnit("dB");
					else gui_gate[id_gate].threshold.SetUnit("%");

					gui_gate[id_gate].checkbox_enabled.Enabled = true;
					if (UTSCOPE.ALOG_GetEnabled())
					{
						gui_gate[id_gate].radiobutton_minimum.Enabled = true;
						gui_gate[id_gate].radiobutton_maximum.Enabled = true;
						gui_gate[id_gate].radiobutton_positive_edge.Enabled = false;
						gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
					}
					else if (UTSCOPE.GetLogarithmicRepresentation())
					{
						gui_gate[id_gate].checkbox_enabled.Enabled = false;
					}
					else
					{
						switch (UTSCOPE.GetAcqMode())
						{
							case 2:
								gui_gate[id_gate].checkbox_enabled.Enabled = false;
								break;
							case 3:
								gui_gate[id_gate].radiobutton_maximum.Enabled = true;
								gui_gate[id_gate].radiobutton_positive_edge.Enabled = true;
								gui_gate[id_gate].radiobutton_minimum.Enabled = false;
								gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
								break;
							case 4:
								gui_gate[id_gate].radiobutton_maximum.Enabled = true;
								gui_gate[id_gate].radiobutton_minimum.Enabled = false;
								gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
								gui_gate[id_gate].radiobutton_positive_edge.Enabled = false;
								break;
							default:
								gui_gate[id_gate].radiobutton_maximum.Enabled = true;
								gui_gate[id_gate].radiobutton_minimum.Enabled = true;
								gui_gate[id_gate].radiobutton_negative_edge.Enabled = true;
								gui_gate[id_gate].radiobutton_positive_edge.Enabled = true;
								break;
						}
					}

					data_int = UTSCOPE.GetHWGateType(id_gate);
					if (data_int == 0) gui_gate[id_gate].radiobutton_minimum.Checked = true;
					else if (data_int == 2) gui_gate[id_gate].radiobutton_positive_edge.Checked = true;
					else if (data_int == 3) gui_gate[id_gate].radiobutton_negative_edge.Checked = true;
					else gui_gate[id_gate].radiobutton_maximum.Checked = true;

					data_int = UTSCOPE.GetHWGateFirstLinked(id_gate);
					if (data_int == 1) gui_gate[id_gate].radiobutton_linked.Checked = true;
					else gui_gate[id_gate].radiobutton_independent.Checked = true;

					gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
					if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
					else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

					gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
					gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
					gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
					gui_gate[id_gate].groupbox_detection_type.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
					gui_gate[id_gate].groupbox_gate_linked.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;

					tabcontrol_.Invalidate();
				}
			}
			else if (id_gate >= 0 && id_gate < gui_gate.Length)
			{
				gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetHWGateEnable(id_gate) == 1 ? true : false;

				if (gui_gate[id_gate].start.Unit == "mm")
					gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartDistance(id_gate)));
				else gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartTime(id_gate)));
				if (gui_gate[id_gate].width.Unit == "mm")
					gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthDistance(id_gate)));
				else gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthTime(id_gate)));
				gui_gate[id_gate].threshold.SetRange(Convert.ToDecimal(UTSCOPE.RangeMinSignalAmplitude_FSH()), Convert.ToDecimal(UTSCOPE.RangeMaxSignalAmplitude_FSH()));
				gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateThresholdValue(id_gate)));

				if (UTSCOPE.GetLogarithmicRepresentation() || UTSCOPE.ALOG_GetEnabled()) gui_gate[id_gate].threshold.SetUnit("dB");
				else gui_gate[id_gate].threshold.SetUnit("%");

				gui_gate[id_gate].checkbox_enabled.Enabled = true;
				if (UTSCOPE.ALOG_GetEnabled())
				{
					gui_gate[id_gate].radiobutton_positive_edge.Enabled = false;
					gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
				}
				else if (UTSCOPE.GetLogarithmicRepresentation())
				{
					gui_gate[id_gate].checkbox_enabled.Enabled = false;
				}
				else
				{
					switch (UTSCOPE.GetAcqMode())
					{
						case 2:
							gui_gate[id_gate].checkbox_enabled.Enabled = false;
							break;
						case 3:
							gui_gate[id_gate].radiobutton_minimum.Enabled = false;
							gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
							break;
						case 4:
							gui_gate[id_gate].radiobutton_minimum.Enabled = false;
							gui_gate[id_gate].radiobutton_negative_edge.Enabled = false;
							gui_gate[id_gate].radiobutton_positive_edge.Enabled = false;
							break;
					}
				}

				data_int = UTSCOPE.GetHWGateType(id_gate);
				if (data_int == 0) gui_gate[id_gate].radiobutton_minimum.Checked = true;
				else if (data_int == 2) gui_gate[id_gate].radiobutton_positive_edge.Checked = true;
				else if (data_int == 3) gui_gate[id_gate].radiobutton_negative_edge.Checked = true;
				else gui_gate[id_gate].radiobutton_maximum.Checked = true;

				data_int = UTSCOPE.GetHWGateFirstLinked(id_gate);
				if (data_int == 1) gui_gate[id_gate].radiobutton_linked.Checked = true;
				else gui_gate[id_gate].radiobutton_independent.Checked = true;

				gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
				if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
				else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

				gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].groupbox_detection_type.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
				gui_gate[id_gate].groupbox_gate_linked.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;

				tabcontrol_.Invalidate();
			}
			if (gui_control_enabled) GUIControlEnabled = true;




			//bool gui_control_enabled = GUIControlEnabled;
			//Int32 data_int; 

			//if (id_gate < 0) id_gate = tabcontrol_.SelectedIndex;
			//if (id_gate >= 0 && id_gate < gui_gate.Length)
			//{
			//	GUIControlEnabled = false;

			//	gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetHWGateEnable(id_gate) == 1 ? true : false;

			//	gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartDistance(id_gate)));
			//	gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthDistance(id_gate)));
			//	gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateThresholdValue(id_gate)));

			//	data_int = UTSCOPE.GetHWGateType(id_gate);
			//	if (data_int == 0) gui_gate[id_gate].radiobutton_minimum.Checked = true;
			//	else if (data_int == 2) gui_gate[id_gate].radiobutton_positive_edge.Checked = true;
			//	else if (data_int == 3) gui_gate[id_gate].radiobutton_negative_edge.Checked = true;
			//	else gui_gate[id_gate].radiobutton_maximum.Checked = true;

			//	data_int = UTSCOPE.GetHWGateFirstLinked(id_gate);
			//	if (data_int == 1) gui_gate[id_gate].radiobutton_linked.Checked = true;
			//	else gui_gate[id_gate].radiobutton_independent.Checked = true;

			//	gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
			//	if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
			//	else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

			//	gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
			//	gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
			//	gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
			//	gui_gate[id_gate].groupbox_detection_type.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
			//	gui_gate[id_gate].groupbox_gate_linked.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;

			//	tabcontrol_.Invalidate();

			//	if (gui_control_enabled) GUIControlEnabled = true;
			//}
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
					if (gui_gate[i].start != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_HW_GATE_START, gui_gate[i].start.StepIndex);
					if (gui_gate[i].width != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_HW_GATE_WIDTH, gui_gate[i].width.StepIndex);
					if (gui_gate[i].threshold != null) xml_.SetControl_Index("(" + i.ToString() + ") " + Constants.gui_HW_GATE_THRESHOLD, gui_gate[i].threshold.StepIndex);
					//argb = gui_gate[i].color.ToArgb();
					//xml_.Set_APPOptions(String.Format("{0} {1}", UTGraph.Constants.app_HW_GATE, i), argb.ToString("X"));
				}
			}
		}

		#endregion Public Methods

		#region Private Methods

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
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].radiobutton_linked.Checked) UTSCOPE.SetHWGateFirstLinked(id_gate, 1);
					else UTSCOPE.SetHWGateFirstLinked(id_gate, 0);
					UpdateValue(id_gate);
					GUIControlEnabled = true;
				}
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
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].radiobutton_minimum.Checked) UTSCOPE.SetHWGateType(id_gate, 0);
					else if (gui_gate[id_gate].radiobutton_positive_edge.Checked) UTSCOPE.SetHWGateType(id_gate, 2);
					else if (gui_gate[id_gate].radiobutton_negative_edge.Checked) UTSCOPE.SetHWGateType(id_gate, 3);
					else UTSCOPE.SetHWGateType(id_gate, 1);
					UpdateValue(id_gate);
					if (FormMain != null) FormMain.UpdatePaint_Gate();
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
					//if (FormMain != null) FormMain.Stop();
					UTSCOPE.SetHWGateEnable(id_gate, gui_gate[id_gate].checkbox_enabled.Checked ? 1 : 0);
					UpdateValue(id_gate);
					if (FormMain != null) FormMain.UpdatePaint_Gate();
					GUIControlEnabled = true;
				}
			}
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
					//if (FormMain != null) FormMain.Stop();
					UTSCOPE.SetHWGateThresholdValue(id_gate, Convert.ToSingle(gui_gate[id_gate].threshold.Value));
					UpdateValue(id_gate);
					if (FormMain != null) FormMain.UpdatePaint_Gate();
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
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].start.Unit == "mm") 
						UTSCOPE.SetHWGateStartDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
					else UTSCOPE.SetHWGateStartTime(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
					UpdateValue(id_gate);
					if (FormMain != null) FormMain.UpdatePaint_Gate();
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
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].start.Unit == "mm")
						UTSCOPE.SetHWGateWidthDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
					else UTSCOPE.SetHWGateWidthTime(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
					UpdateValue(id_gate);
					if (FormMain != null) FormMain.UpdatePaint_Gate();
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
		//XMLAPPConfig xml = null;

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
					//xml = new XMLAPPConfig(FormMain.XMLFile_APP);
					//form_config_.UpdateXML(ref xml);
					//xml.CreateFile(FormMain.XMLFile_APP);
					FormMain.UpdatePaint_HWGateColor(color_dialog_.Color, id_gate);
				}
				tabcontrol_.Invalidate();
				//tabcontrol_.Update();
			}
		}

		#endregion Event Handlers

		#endregion Private Methods
	}
}
