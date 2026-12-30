using UTView.TOOLS;
using UTSCOPE_Wrapper;
//using WinControl;
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Windows.Forms;
using WinControl;

namespace UTView.GUI
{
    public class FormUTConfig_1_Gate : FormBase
    {
		#region Data Types

		public struct T_GUIHWGate
		{
			public Color color;
			public CheckBox checkbox_enabled;
			public Panel panel_color;

			public GUIControl start;
			public GUIControl width;
			public GUIControl threshold;
		}

		#endregion Data Types

		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;
		private ColorDialog color_dialog_ = null;

		private T_GUIHWGate[] gui_gate;

		private FormUTConfig_1 form_config_ = null;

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
		public FormUTConfig_1_Gate(Control.ControlCollection main_control, Rectangle display_rectangle, FormUTConfig_1 form_config, FormMain form_main) :
			base(main_control, display_rectangle, form_main)
		{
		Int32 i, width=0, height=0;
		List<float> array_float = new List<float>();		
		Size size;

			GUIControlEnabled = false;
			form_config_ = form_config;
			if (FormMain != null) xml_ = new XMLAPPConfig(FormMain.XMLFile_APP);

			PanelMain.Padding = new Padding(0, 5, 0, 0);

			gui_gate = new T_GUIHWGate[1];

			size = Create(PanelMain, ref gui_gate[0], 0);
			if (size.Width > width) width = size.Width;
			if (size.Height > height) height = size.Height;

			// Panel Main Resize

			PanelMain.Width = width + PanelMain.Padding.Left + PanelMain.Padding.Right;
			PanelMain.Height = height + PanelMain.Padding.Top + PanelMain.Padding.Bottom;

			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Size Create (Panel main_control, ref T_GUIHWGate gui, Int32 id_gate)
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

			gui.panel_color.Width = gui.threshold.Right - gui.panel_color.Left;

			// Panel Main Resize
			result.Width = gui.threshold.Right;
			result.Width += 10;
			result.Height = gui.threshold.Bottom + 10;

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
		public void UpdateValue(Int32 id_gate = 0)
		{
			bool gui_control_enabled = GUIControlEnabled;
			Int32 data_int; 

			if (id_gate >= 0 && id_gate < gui_gate.Length)
			{
				GUIControlEnabled = false;

				gui_gate[id_gate].checkbox_enabled.Checked = UTSCOPE.GetHWGateEnable(id_gate) == 1 ? true : false;

				if (gui_gate[id_gate].start.Unit == "mm") 
					gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartDistance(id_gate)));
				else gui_gate[id_gate].start.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateStartTime(id_gate)));
				if (gui_gate[id_gate].width.Unit == "mm")
					gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthDistance(id_gate)));
				else gui_gate[id_gate].width.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateWidthTime(id_gate)));
				gui_gate[id_gate].threshold.SetValue(Convert.ToDecimal(UTSCOPE.GetHWGateThresholdValue(id_gate)));

				gui_gate[id_gate].panel_color.Enabled = gui_gate[id_gate].checkbox_enabled.Checked;
				if (gui_gate[id_gate].panel_color.Enabled) gui_gate[id_gate].panel_color.BackColor = gui_gate[id_gate].color;
				else gui_gate[id_gate].panel_color.BackColor = Color.SlateGray;

				gui_gate[id_gate].start.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].width.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);
				gui_gate[id_gate].threshold.Enabled(gui_gate[id_gate].checkbox_enabled.Checked);

				if (gui_control_enabled) GUIControlEnabled = true;
			}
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
		private void Set_GateEnabled(object sender, EventArgs e)
		{
			Int32 id_gate = 0;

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
			Int32 id_gate = 0;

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
			Int32 id_gate = 0;

			if (id_gate >= 0 && id_gate < gui_gate.Length)
			{
				if (GUIControlEnabled)
				{
					GUIControlEnabled = false;
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].start.Unit == "mm") UTSCOPE.SetHWGateStartDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].start.Value));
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
			Int32 id_gate = 0;

			if (id_gate >= 0 && id_gate < gui_gate.Length)
			{
				if (GUIControlEnabled)
				{
					GUIControlEnabled = false;
					//if (FormMain != null) FormMain.Stop();
					if (gui_gate[id_gate].width.Unit == "mm") UTSCOPE.SetHWGateWidthDistance(id_gate, Convert.ToSingle(gui_gate[id_gate].width.Value));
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
		Int32 id_gate = 0;

			if (id_gate >= gui_gate.Length) return;

			color_dialog_ = new ColorDialog();
			// Keeps the user from selecting a custom color.
			color_dialog_.AllowFullOpen = false;
			// Allows the user to get help. (The default is false.)
			color_dialog_.ShowHelp = true;
			// Sets the initial color select to the current text color.

			// Update the text box color if the user clicks OK 
			if (color_dialog_.ShowDialog() == DialogResult.OK)
			{
				gui_gate[id_gate].color = gui_gate[id_gate].panel_color.BackColor = color_dialog_.Color;
				if (FormMain != null)
				{
					FormMain.UpdatePaint_HWGateColor(color_dialog_.Color, id_gate);
				}
			}
		}

		#endregion Event Handlers

		#endregion Private Methods
	}
}
