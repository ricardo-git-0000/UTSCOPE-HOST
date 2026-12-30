using UTView.TOOLS;
using UTSCOPE_Wrapper;
//using WinControl;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;
using WinControl;
using System.IO;

namespace UTView.GUI
{
	public class FormUTConfig_TGC : FormBase
	{
		#region Data Types

		public struct TTGC_Point
		{
			public RadioButton select;
			public TextBox distance;
			public TextBox gain;
		}

		#endregion Data Types

		#region Fields

		private FormUTConfig form_config_ = null;

		private ColorDialog color_dialog_ = null;

		private Panel panel_top_ = null;
		private Panel panel_top_ptos_ = null;

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Color color_checkbox_ = Color.CadetBlue;

		private CheckBox checkbox_Enabled_ = null;
		private Panel panel_color_ = null;
		private GroupBox groupbox_TGCMode_ = null;
		private RadioButton radiobutton_TGCSW_ = null;
		private RadioButton radiobutton_TGCHW_ = null;

		private Button button_Reset_ = null;
		private Button button_Print_ = null;

		private GroupBox groupbox_EchoStart_ = null;
		private CheckBox checkbox_EchoStartEnabled_ = null;
		private GUIControl echo_start_distance_ = null;

		private TabControl tabcontrol_TGCType_ = null;

		private Button button_PtoAdd_ = null;
		private Button button_PtoDelete_ = null;
		private GroupBox groupbox_PtoExtended_ = null;
		private CheckBox checkbox_PtoExtendedStart_ = null;
		private CheckBox checkbox_PtoExtendedEnd_ = null;
		private GUIControl pto_distance_ = null;
		private GUIControl pto_gain_ = null;
		private Int32 selected_point_ = -1;
		private Panel panel_Ptos_ = null;
		private List<TTGC_Point> tgc_points_ = new List<TTGC_Point>();
		float[] tgc_distance_value_ = null;
		float[] tgc_gain_value_ = null;

		private CheckBox checkbox_SlpExtendedStart_ = null;
		private GroupBox groupbox_SlpExtendedEnd_ = null;
		private RadioButton radiobutton_SlpExtendedEndPoint_ = null;
		private RadioButton radiobutton_SlpExtendedEndSlopeGain_ = null;
		private RadioButton radiobutton_SlpExtendedEndSlopeCurve_ = null;
		private GUIControl slp_start_distance_ = null;
		private GUIControl slp_width_distance_ = null;
		private GUIControl slp_start_gain_ = null;
		private GUIControl slp_end_gain_ = null;
		private GUIControl slp_tgc_ = null;

		private Point slp_size_ = new Point(0, 0);
		private Point pto_size_ = new Point(0, 0);

		#endregion

		#region Properties

		#endregion Properties

		#region Methods Public

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_TGC(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) :
			base(control_main, display_rectangle, form_main)
		{
			Int32 data_int, width;
			List<float> array_float = new List<float>();
			UTGraph.TOOLS.XMLViewConfiguration xml = null;
			Color color;

			form_config_ = form_config;

			// TGC Type Select
			tabcontrol_TGCType_ = new TabControl
			{
				Name = "tabcontrol_TGCType_",
				Dock = DockStyle.Fill,
				//Location = new Point(5, 25),
				Text = "",
				AutoSize = true,
				ForeColor = Color.Black
			};
			tabcontrol_TGCType_.SelectedIndexChanged += new EventHandler(TGCTypeChanged);
			tabcontrol_TGCType_.TabPages.Add("TGC Points");
			tabcontrol_TGCType_.TabPages.Add("TGC Slope");
			foreach (TabPage item in tabcontrol_TGCType_.TabPages)
			{
				item.BorderStyle = BorderStyle.Fixed3D;
			}
			PanelMain.Controls.Add(tabcontrol_TGCType_);

			pto_size_ = CreateForm_TGCPoints(tabcontrol_TGCType_.TabPages[0]);
			slp_size_ = CreateForm_TGCSlope(tabcontrol_TGCType_.TabPages[1]);

			width = pto_size_.X > slp_size_.X ? pto_size_.X : slp_size_.X;

			panel_top_ = new Panel
			{
				Name = "panel_top_",
				Location = new Point(0, 0),
				Dock = DockStyle.Top,
			};
			PanelMain.Controls.Add(panel_top_);

			// TGC Enabled
			checkbox_Enabled_ = new CheckBox
			{
				Name = "checkbox_Enabled_",
				Text = "TGC Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(3, 5)
			};
			checkbox_Enabled_.CheckedChanged += new EventHandler(TGCEnabledChanged);
			panel_top_.Controls.Add(checkbox_Enabled_);

			// Color Panel
			panel_color_ = new Panel
			{
				Name = "panel_color",
				Text = "",
				BorderStyle = BorderStyle.Fixed3D,
				Location = new Point(checkbox_Enabled_.Right + 5, checkbox_Enabled_.Top),
				Height = checkbox_Enabled_.Height,
			};
			panel_color_.Click += this.Color_Change;
			panel_top_.Controls.Add(panel_color_);
			panel_color_.Width = PanelMain.Width - checkbox_Enabled_.Right;

			if (FormMain != null)
			{
				xml = new UTGraph.TOOLS.XMLViewConfiguration(FormMain.XMLFile_IMG);
				if (xml != null && xml.GetColor(UTGraph.Constants.sASCAN_CONFIG, UTGraph.Constants.app_TGCCurve, out color))
					panel_color_.BackColor = color;
			}

			// TGC Mode (SW - HW)
			groupbox_TGCMode_ = new GroupBox
			{
				Name = "groupbox_TGCMode_",
				Location = new Point(checkbox_Enabled_.Left, checkbox_Enabled_.Bottom + 3),
				Text = "TGC Mode",
				AutoSize = false,
				//Dock = DockStyle.Top,
			};
			panel_top_.Controls.Add(groupbox_TGCMode_);

			// TGC SW
			radiobutton_TGCSW_ = new RadioButton
			{
				Name = "radiobutton_TGCSW_",
				Text = "TGC SW",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(5, 20)
			};
			radiobutton_TGCSW_.Click += new EventHandler(TGCModeChanged);
			groupbox_TGCMode_.Controls.Add(radiobutton_TGCSW_);

			// TGC HW
			radiobutton_TGCHW_ = new RadioButton
			{
				Name = "radiobutton_TGCHW_",
				Text = "TGC HW",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(radiobutton_TGCSW_.Right + 10, radiobutton_TGCSW_.Top)
			};
			radiobutton_TGCHW_.Click += new EventHandler(TGCModeChanged);
			groupbox_TGCMode_.Controls.Add(radiobutton_TGCHW_);

			groupbox_TGCMode_.Width = width - 3 - 3;
			radiobutton_TGCHW_.Left = groupbox_TGCMode_.Width - 3 - radiobutton_TGCHW_.Width;
			groupbox_TGCMode_.Height = radiobutton_TGCHW_.Bottom + 3;

			panel_color_.Width = groupbox_TGCMode_.Width - checkbox_Enabled_.Right;

			// Reset
			button_Reset_ = new Button
			{
				Name = "button_Reset_",
				Font = new Font("Arial", 8, FontStyle.Bold),
				TabIndex = 0,
				Text = "Reset",
				Width = 120,
				Location = new Point(groupbox_TGCMode_.Left, groupbox_TGCMode_.Bottom + 3),
				TabStop = false
			};
			button_Reset_.Click += new EventHandler(TGCReset);
			panel_top_.Controls.Add(button_Reset_);

			// Print
			button_Print_ = new Button
			{
				Name = "button_Print_",
				Font = new Font("Arial", 8, FontStyle.Bold),
				TabIndex = 0,
				Text = "Print",
				Width = button_Reset_.Width,
				Location = new Point(button_Reset_.Right + 3, button_Reset_.Top),
				TabStop = false
			};
			button_Print_.Click += new EventHandler(TGCPrint);
			panel_top_.Controls.Add(button_Print_);
			button_Reset_.Width = button_Print_.Width = (groupbox_TGCMode_.Width - button_Reset_.Left) / 2;
			//button_Reset_.Left = 3;
			button_Print_.Left = button_Reset_.Right + 3;

			// Echo Start
			groupbox_EchoStart_ = new GroupBox
			{
				Name = "groupbox_EchoStart_",
				Text = "TGC Start",
				Location = new Point(button_Reset_.Left, button_Reset_.Bottom + 3),
				AutoSize = false,
				Width = groupbox_TGCMode_.Width,
				ForeColor = Color.CornflowerBlue
			};
			panel_top_.Controls.Add(groupbox_EchoStart_);

			// Echo Start Enabled
			checkbox_EchoStartEnabled_ = new CheckBox
			{
				Name = "checkbox_EchoStartEnabled_",
				Text = "Enabled",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(5, 20)
			};
			checkbox_EchoStartEnabled_.CheckedChanged += new EventHandler(EchoStartChanged);
			groupbox_EchoStart_.Controls.Add(checkbox_EchoStartEnabled_);

			// Echo Start Distance
			echo_start_distance_ = new GUIControl(groupbox_EchoStart_.Controls, "Initial Distance", "mm", 5, checkbox_EchoStartEnabled_.Bottom + 3, 0, 5000, 1, true, true, true, false, 150);
			echo_start_distance_.TitleFont = new Font("Arial", 8, FontStyle.Regular);
			echo_start_distance_.Left(groupbox_EchoStart_.Width / 2 - echo_start_distance_.Width / 2);
			echo_start_distance_.OnChangeEvent(this.EchoStartChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_ECHO_START_DISTANCE, out data_int))
				echo_start_distance_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_ECHO_START_DISTANCE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			echo_start_distance_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_ECHO_START_DISTANCE, out data_int)) echo_start_distance_.SetStepIndex(data_int);

			groupbox_EchoStart_.Height = echo_start_distance_.Bottom + 3;

			panel_top_.Height = groupbox_EchoStart_.Bottom + 3;

			// Panel Main Resize
			PanelMain.Width = width;// tabcontrol_TGCType_.Right + 5;
			PanelMain.Height = 500;// tabcontrol_TGCType_.Bottom + 5;

			UpdateValue();
			UpdateTGCPoints();
			if (FormMain != null) FormMain.UpdatePaint_TGC();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateRange()
		{
			float min_distance, max_distance;

			if (tgc_distance_value_.Length > 1 && selected_point_ > 0) min_distance = tgc_distance_value_[selected_point_ - 1] + (float)0.1;
			else min_distance = UTSCOPE.GetAcqDelayDistance();
			if (selected_point_ < tgc_distance_value_.Length - 2) max_distance = tgc_distance_value_[selected_point_ + 1] - (float)0.1;
			else max_distance = UTSCOPE.GetAcqDistance();
			pto_distance_.SetRange(Convert.ToDecimal(min_distance), Convert.ToDecimal(max_distance));
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			bool gui_control_enabled = GUIControlEnabled;
			float distance = 0, gain = 0;
			bool enabled = UTSCOPE.GetTGCEnable();

			GUIControlEnabled = false;
			
			checkbox_Enabled_.Checked = enabled;
			if (enabled) panel_color_.BackColor = Color.SlateGray;
			else panel_color_.BackColor = Color.SlateGray;

			radiobutton_TGCSW_.Checked = UTSCOPE.GetTGCType() == 1;
			radiobutton_TGCHW_.Checked = !radiobutton_TGCSW_.Checked;

			checkbox_EchoStartEnabled_.Checked = UTSCOPE.GetTGCLinkedEchoStartEnable();
			echo_start_distance_.SetValue(Convert.ToDecimal(UTSCOPE.GetTGCLinkedEchoStartDistance()));

			if (UTSCOPE.GetTGCConfigType() == 0)
			{
				UTSCOPE.GetTGCPtoCfgPointsDistance(ref tgc_distance_value_, ref tgc_gain_value_);
				tabcontrol_TGCType_.SelectedIndex = 0;
				checkbox_PtoExtendedStart_.Checked = UTSCOPE.GetTGCPointsStartExtended();
				checkbox_PtoExtendedEnd_.Checked = UTSCOPE.GetTGCPointsEndExtended();
				button_PtoAdd_.Enabled = enabled;
				button_PtoDelete_.Enabled = enabled;
				checkbox_PtoExtendedStart_.Enabled = enabled;
				checkbox_PtoExtendedEnd_.Enabled = enabled;
				pto_distance_.Enabled(enabled);
				pto_gain_.Enabled(enabled);
				foreach (TTGC_Point item in tgc_points_)
				{
					item.select.Enabled = enabled;
					item.distance.Enabled = enabled;
					item.gain.Enabled = enabled;
				}
			}
			else
			{
				tabcontrol_TGCType_.SelectedIndex = 1;
				checkbox_SlpExtendedStart_.Checked = UTSCOPE.GetTGCSlopeExtendedStartGain();
				switch (UTSCOPE.GetTGCSlopeExtendedEndGain())
				{
					case 0: radiobutton_SlpExtendedEndSlopeGain_.Checked = true; break;
					case 1: radiobutton_SlpExtendedEndPoint_.Checked = true; break;
					default: radiobutton_SlpExtendedEndSlopeCurve_.Checked = true; break;
				}
				UTSCOPE.GetTGCSlopeStartPointDistance(ref distance, ref gain);
				slp_start_distance_.SetValue(Convert.ToDecimal(distance));
				slp_start_gain_.SetValue(Convert.ToDecimal(gain));
				slp_width_distance_.SetValue(Convert.ToDecimal(UTSCOPE.GetTGCWidthDistance()));
				slp_tgc_.SetValue(Convert.ToDecimal(UTSCOPE.GetTGCSlope()));
				slp_end_gain_.SetValue(Convert.ToDecimal(UTSCOPE.GetTGCSlopeEndGain()));
				checkbox_SlpExtendedStart_.Enabled = enabled;
				radiobutton_SlpExtendedEndPoint_.Enabled = enabled;
				radiobutton_SlpExtendedEndSlopeGain_.Enabled = enabled;
				radiobutton_SlpExtendedEndSlopeCurve_.Enabled = enabled;
				slp_start_distance_.Enabled(enabled);
				slp_start_gain_.Enabled(enabled);
				slp_width_distance_.Enabled(enabled);
				slp_end_gain_.Enabled(enabled && radiobutton_SlpExtendedEndPoint_.Checked);
				slp_tgc_.Enabled(enabled);
			}

			radiobutton_TGCSW_.Enabled = enabled;
			radiobutton_TGCHW_.Enabled = enabled;
			button_Reset_.Enabled = enabled;
			button_Print_.Enabled = enabled;
			checkbox_EchoStartEnabled_.Enabled = enabled;
			echo_start_distance_.Enabled(enabled && checkbox_EchoStartEnabled_.Checked);
			echo_start_distance_.Enabled(enabled && checkbox_EchoStartEnabled_.Checked);
			slp_width_distance_.Enabled(enabled && !radiobutton_SlpExtendedEndSlopeCurve_.Checked);
			tabcontrol_TGCType_.Enabled = enabled;
			checkbox_Enabled_.Enabled = !UTSCOPE.ALOG_GetEnabled();

			if (form_config_ != null) form_config_.FormResize();

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateTGCPoints()
		{
			Int32 n_points = 0, top = 0;
			bool enabled = UTSCOPE.GetTGCEnable();
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;

			tgc_points_.Clear();
			n_points = UTSCOPE.GetTGCPtoCfgPointsDistance(ref tgc_distance_value_, ref tgc_gain_value_);
			for (int i = 0; i < n_points; i++)
			{
				tgc_points_.Add(new TTGC_Point
				{
					select = new RadioButton
					{
						Width = 15
					},
					distance = new TextBox
					{
						Text = String.Format("{0:0.#}", tgc_distance_value_[i]) + " mm",
						TextAlign = HorizontalAlignment.Center,
						BackColor = SystemColors.InactiveCaption,
						BorderStyle = BorderStyle.Fixed3D,
						Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
						Width = 100
					},
					gain = new TextBox
					{
						Text = String.Format("{0:0.#}", tgc_gain_value_[i]) + " dB",
						TextAlign = HorizontalAlignment.Center,
						BackColor = SystemColors.InactiveCaption,
						BorderStyle = BorderStyle.Fixed3D,
						Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
						Width = 100
					}
				});
			}
			if (tgc_points_.Count > 1)
			{
				tgc_points_[0].select.Visible = !UTSCOPE.GetTGCPointsStartExtended();
				tgc_points_[tgc_points_.Count - 1].select.Visible = !UTSCOPE.GetTGCPointsEndExtended();
			}

			while (panel_Ptos_.Controls.Count > 0) panel_Ptos_.Controls.RemoveAt(0);

			top = 3;
			foreach (TTGC_Point item in tgc_points_)
			{
				item.select.Left = 3;
				item.distance.Left = item.select.Right + 3;
				item.gain.Left = item.distance.Right + 3;
				item.select.Top = top;
				item.distance.Top = item.gain.Top = top + 2;
				item.select.Enabled = enabled;
				item.distance.Enabled = enabled;
				item.gain.Enabled = enabled;
				panel_Ptos_.Controls.Add(item.select);
				panel_Ptos_.Controls.Add(item.distance);
				panel_Ptos_.Controls.Add(item.gain);
				item.select.Click += new EventHandler(PtoTGCSelectedChanged);
				top += item.distance.Height + 3;
			}
			pto_size_.Y = tabcontrol_TGCType_.Top + panel_Ptos_.Top + top + 40;

			if (tabcontrol_TGCType_.TabCount > 1 && tabcontrol_TGCType_.SelectedTab == tabcontrol_TGCType_.TabPages[0])
			{
				PanelMain.Height = pto_size_.Y;
			}
			else
			{
				PanelMain.Height = slp_size_.Y + tabcontrol_TGCType_.Top + 30;
			}
			if (form_config_ != null) form_config_.FormResize();

			SetSelectedTGCPoint();

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateExtendedPoints()
		{
			Int32 n_points;

			if ((n_points = UTSCOPE.GetTGCPtoCfgPointsDistance(ref tgc_distance_value_, ref tgc_gain_value_)) > 1)
			{
				if (UTSCOPE.GetTGCPointsStartExtended())
				{
					tgc_points_[0].distance.Text = String.Format("{0:0.#}", tgc_distance_value_[0]) + " mm";
					tgc_points_[0].gain.Text = String.Format("{0:0.#}", tgc_gain_value_[0]) + " dB";
				}
				if (UTSCOPE.GetTGCPointsEndExtended())
				{
					tgc_points_[tgc_points_.Count - 1].distance.Text = String.Format("{0:0.#}", tgc_distance_value_[n_points - 1]) + " mm";
					tgc_points_[tgc_points_.Count - 1].gain.Text = String.Format("{0:0.#}", tgc_gain_value_[n_points - 1]) + " dB";
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateTGCPoint()
		{
			Int32 n_points;

			if ((n_points = UTSCOPE.GetTGCPtoCfgPointsDistance(ref tgc_distance_value_, ref tgc_gain_value_)) > 1)
			{
				if (selected_point_ < tgc_points_.Count && selected_point_ < n_points)
				{
					tgc_points_[selected_point_].distance.Text = String.Format("{0:0.#}", tgc_distance_value_[selected_point_]) + " mm";
					tgc_points_[selected_point_].gain.Text = String.Format("{0:0.#}", tgc_gain_value_[selected_point_]) + " dB";
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			//Int32 argb;
			//Color color;

			if (xml != null)
			{
				if (echo_start_distance_ != null) xml.SetControl_Index(Constants.gui_TGC_ECHO_START_DISTANCE, echo_start_distance_.StepIndex);
				if (pto_distance_ != null) xml.SetControl_Index(Constants.gui_TGC_PTO_DISTANCE, pto_distance_.StepIndex);
				if (pto_gain_ != null) xml.SetControl_Index(Constants.gui_TGC_PTO_GAIN, pto_gain_.StepIndex);
				if (slp_start_distance_ != null) xml.SetControl_Index(Constants.gui_TGC_SLP_START_DISTANCE, slp_start_distance_.StepIndex);
				if (slp_width_distance_ != null) xml.SetControl_Index(Constants.gui_TGC_SLP_WIDTH_DISTANCE, slp_width_distance_.StepIndex);
				if (slp_start_gain_ != null) xml.SetControl_Index(Constants.gui_TGC_SLP_START_GAIN, slp_start_gain_.StepIndex);
				if (slp_end_gain_ != null) xml.SetControl_Index(Constants.gui_TGC_SLP_END_GAIN, slp_end_gain_.StepIndex);
				if (slp_tgc_ != null) xml.SetControl_Index(Constants.gui_TGC_SLOPE, slp_tgc_.StepIndex);
				//color = panel_color_.BackColor;
				//argb = color.ToArgb();
				//xml.Set_APPOptions(UTGraph.Constants.app_TGCCurve, argb.ToString("X"));
			}
		}

		#endregion Methods Public

		#region Methods Private

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Point CreateForm_TGCSlope(TabPage tab)
		{
			Int32 data_int;
			List<float> array_float = new List<float>();
			Point result = new Point(0, 0);

			// (Slope) Extended Start
			checkbox_SlpExtendedStart_ = new CheckBox
			{
				Name = "checkbox_SlpExtendedStart_",
				Font = new Font("Arial", 8, FontStyle.Regular),
				TabIndex = 0,
				Text = "Slope Extended Start Gain",
				//Width = 120,
				Location = new Point(5, 5),
				AutoSize = true,
				TabStop = false
			};
			checkbox_SlpExtendedStart_.Click += new EventHandler(SlpExtendedStartChanged);
			tab.Controls.Add(checkbox_SlpExtendedStart_);

			// (Slope) Extended End
			groupbox_SlpExtendedEnd_ = new GroupBox
			{
				Name = "groupbox_SlpExtendedEnd_",
				Location = new Point(checkbox_SlpExtendedStart_.Left, checkbox_SlpExtendedStart_.Bottom + 5),
				Text = "Extended End Gain",
				AutoSize = false,
				//Dock = DockStyle.Top,
			};
			tab.Controls.Add(groupbox_SlpExtendedEnd_);

			// (Slope) Extended End Point Gain
			radiobutton_SlpExtendedEndPoint_ = new RadioButton
			{
				Name = "radiobutton_SlpExtendedEndPoint_",
				Font = new Font("Arial", 8, FontStyle.Regular),
				TabIndex = 0,
				Text = "End Point Gain",
				//Width = 120,
				Location = new Point(5, 15),
				TabStop = false,
				AutoSize = true,
			};
			radiobutton_SlpExtendedEndPoint_.Click += new EventHandler(SlpExtendedEndChanged);
			groupbox_SlpExtendedEnd_.Controls.Add(radiobutton_SlpExtendedEndPoint_);

			// (Slope) Extended End Slope Gain value
			radiobutton_SlpExtendedEndSlopeGain_ = new RadioButton
			{
				Name = "radiobutton_SlpExtendedEndSlopeGain_",
				Font = new Font("Arial", 8, FontStyle.Regular),
				TabIndex = 0,
				Text = "Slope Gain value",
				//Width = 120,
				Location = new Point(radiobutton_SlpExtendedEndPoint_.Left, radiobutton_SlpExtendedEndPoint_.Bottom),
				TabStop = false,
				AutoSize = true,
			};
			radiobutton_SlpExtendedEndSlopeGain_.Click += new EventHandler(SlpExtendedEndChanged);
			groupbox_SlpExtendedEnd_.Controls.Add(radiobutton_SlpExtendedEndSlopeGain_);

			// (Slope) Extended End Slope Curve
			radiobutton_SlpExtendedEndSlopeCurve_ = new RadioButton
			{
				Name = "radiobutton_SlpExtendedEndSlopeCurve_",
				Font = new Font("Arial", 8, FontStyle.Regular),
				TabIndex = 0,
				Text = "Slope Curve",
				//Width = 120,
				Location = new Point(radiobutton_SlpExtendedEndSlopeGain_.Left, radiobutton_SlpExtendedEndSlopeGain_.Bottom),
				TabStop = false,
				AutoSize = true,
			};
			radiobutton_SlpExtendedEndSlopeCurve_.Click += new EventHandler(SlpExtendedEndChanged);
			groupbox_SlpExtendedEnd_.Controls.Add(radiobutton_SlpExtendedEndSlopeCurve_);

			groupbox_SlpExtendedEnd_.Height = radiobutton_SlpExtendedEndSlopeCurve_.Bottom + 3;

			// (Slope) Start Point Distance
			slp_start_distance_ = new GUIControl(tab.Controls, "Start Point Distance", "mm", 5, groupbox_SlpExtendedEnd_.Bottom + 3, 0, 5000, 1);
			slp_start_distance_.TitleFont = new Font("Arial Narrow", 8, FontStyle.Regular);
			slp_start_distance_.TitleColor = Color.Blue;

			slp_start_distance_.OnChangeEvent(this.TGCSlopeChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_SLP_START_DISTANCE, out data_int))
				slp_start_distance_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_SLP_START_DISTANCE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			slp_start_distance_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_SLP_START_DISTANCE, out data_int)) slp_start_distance_.SetStepIndex(data_int);

			// (Slope) Start Point Gain
			slp_start_gain_ = new GUIControl(tab.Controls, "Start Point Gain", "dB", slp_start_distance_.Right + 5, slp_start_distance_.Top(), 0, 5000, 1);
			slp_start_gain_.TitleFont = new Font("Arial", 8, FontStyle.Regular);
			slp_start_gain_.TitleColor = slp_start_distance_.TitleColor;
			slp_start_gain_.OnChangeEvent(this.TGCSlopeChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_SLP_START_GAIN, out data_int))
				slp_start_gain_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_SLP_START_GAIN, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			slp_start_gain_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_SLP_START_GAIN, out data_int)) slp_start_gain_.SetStepIndex(data_int);

			// (Slope) TGC Width Distance
			slp_width_distance_ = new GUIControl(tab.Controls, "TGC Width Distance", "mm", slp_start_distance_.Left(), slp_start_distance_.Bottom + 3, 0, 5000, 1);
			slp_width_distance_.TitleFont = new Font("Arial", 8, FontStyle.Regular);
			slp_width_distance_.TitleColor = slp_start_distance_.TitleColor;
			slp_width_distance_.OnChangeEvent(this.TGCSlopeChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_SLP_WIDTH_DISTANCE, out data_int))
				slp_width_distance_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_SLP_WIDTH_DISTANCE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			slp_width_distance_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_SLP_WIDTH_DISTANCE, out data_int)) slp_width_distance_.SetStepIndex(data_int);

			// (Slope) TGC End Point Gain
			slp_end_gain_ = new GUIControl(tab.Controls, "End Point Gain", "dB", slp_start_gain_.Left(), slp_width_distance_.Top(), 0, 5000, 1);
			slp_end_gain_.TitleFont = new Font("Arial", 8, FontStyle.Regular);
			slp_end_gain_.TitleColor = slp_start_distance_.TitleColor;
			slp_end_gain_.OnChangeEvent(this.TGCSlopeChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_SLP_END_GAIN, out data_int))
				slp_end_gain_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_SLP_END_GAIN, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			slp_end_gain_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_SLP_END_GAIN, out data_int)) slp_end_gain_.SetStepIndex(data_int);

			// (Slope) TGC Slope
			slp_tgc_ = new GUIControl(tab.Controls, "TGC Slope", "dB/mm", slp_width_distance_.Left() + slp_width_distance_.Width / 2, slp_width_distance_.Bottom + 3, 0, 5000, 1);
			slp_tgc_.TitleFont = new Font("Arial", 8, FontStyle.Regular);
			slp_tgc_.TitleColor = slp_start_distance_.TitleColor;
			slp_tgc_.OnChangeEvent(this.TGCSlopeChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_SLOPE, out data_int))
				slp_tgc_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_SLOPE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			slp_tgc_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_SLOPE, out data_int)) slp_tgc_.SetStepIndex(data_int);

			groupbox_SlpExtendedEnd_.Width = slp_start_gain_.Right - slp_start_distance_.Left();
			groupbox_SlpExtendedEnd_.ForeColor = slp_start_gain_.TitleColor;
			radiobutton_SlpExtendedEndPoint_.ForeColor = SystemColors.ControlText;
			radiobutton_SlpExtendedEndSlopeCurve_.ForeColor = radiobutton_SlpExtendedEndPoint_.ForeColor;
			radiobutton_SlpExtendedEndSlopeGain_.ForeColor = radiobutton_SlpExtendedEndPoint_.ForeColor;

			result.X = groupbox_SlpExtendedEnd_.Right + 17;
			result.Y = slp_tgc_.Bottom + 3;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Point CreateForm_TGCPoints(TabPage tab)
		{
			Int32 data_int;
			List<float> array_float = new List<float>();
			Point result = new Point(0, 0);

			panel_Ptos_ = new Panel
			{
				Name = "panel_Ptos_",
				//Location = new Point(0, pto_distance_.Bottom + 3),
				Dock = DockStyle.Fill,
				BorderStyle = BorderStyle.Fixed3D,
				AutoScroll = true,
			};
			tab.Controls.Add(panel_Ptos_);

			panel_top_ptos_ = new Panel
			{
				Name = "panel_top_ptos_",
				Location = new Point(0, 0),
				Dock = DockStyle.Top,
			};
			tab.Controls.Add(panel_top_ptos_);

			// (Points) Add TGC Point
			button_PtoAdd_ = new Button
			{
				Name = "button_PtoAdd_",
				Font = new Font("Arial", 8, FontStyle.Bold),
				TabIndex = 0,
				Text = "Add Point",
				Width = 120,
				Location = new Point(5, 5),
				TabStop = false
			};
			button_PtoAdd_.Click += new EventHandler(AddPoint);
			panel_top_ptos_.Controls.Add(button_PtoAdd_);

			// (Points) Delete TGC Point
			button_PtoDelete_ = new Button
			{
				Name = "button_PtoDelete_",
				Font = new Font("Arial", 8, FontStyle.Bold),
				TabIndex = 0,
				Text = "Delete Point",
				Width = 120,
				Location = new Point(button_PtoAdd_.Right + 5, button_PtoAdd_.Top),
				TabStop = false
			};
			button_PtoDelete_.Click += new EventHandler(DeletePoint);
			panel_top_ptos_.Controls.Add(button_PtoDelete_);

			// (Points) Extended TGC
			groupbox_PtoExtended_ = new GroupBox
			{
				Name = "groupbox_PtoExtended_",
				Location = new Point(button_PtoAdd_.Left, button_PtoAdd_.Bottom + 3),
				Text = "Extended TGC",
				AutoSize = false,
				//Dock = DockStyle.Top,
			};
			panel_top_ptos_.Controls.Add(groupbox_PtoExtended_);

			// (Points) Echo Start Enabled
			checkbox_PtoExtendedStart_ = new CheckBox
			{
				Name = "checkbox_PtoExtendedStart_",
				Text = "Start TGC",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(5, 20)
			};
			checkbox_PtoExtendedStart_.CheckedChanged += new EventHandler(PtoExtendedStartChanged);
			groupbox_PtoExtended_.Controls.Add(checkbox_PtoExtendedStart_);

			// (Points) Echo End Enabled
			checkbox_PtoExtendedEnd_ = new CheckBox
			{
				Name = "checkbox_PtoExtendedEnd_",
				Text = "End TGC",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(checkbox_PtoExtendedStart_.Right + 3, checkbox_PtoExtendedStart_.Top)
			};
			checkbox_PtoExtendedEnd_.CheckedChanged += new EventHandler(PtoExtendedEndChanged);
			groupbox_PtoExtended_.Controls.Add(checkbox_PtoExtendedEnd_);

			groupbox_PtoExtended_.Width = checkbox_PtoExtendedEnd_.Right + 5;
			groupbox_PtoExtended_.Height = checkbox_PtoExtendedStart_.Bottom + 5;

			// (Points) Point Distance
			pto_distance_ = new GUIControl(panel_top_ptos_.Controls, "Distance", "mm", 5, groupbox_PtoExtended_.Bottom + 3, 0, 5000, 1);
			pto_distance_.OnChangeEvent(this.PtoTGCChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_PTO_DISTANCE, out data_int))
				pto_distance_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_PTO_DISTANCE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			pto_distance_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_PTO_DISTANCE, out data_int)) pto_distance_.SetStepIndex(data_int);

			// Point Gain
			pto_gain_ = new GUIControl(panel_top_ptos_.Controls, "Gain", "dB", pto_distance_.Right + 5, groupbox_PtoExtended_.Bottom + 3, 0, 5000, 1);
			pto_gain_.OnChangeEvent(this.PtoTGCChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TGC_PTO_GAIN, out data_int))
				pto_gain_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TGC_PTO_GAIN, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			pto_gain_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TGC_PTO_GAIN, out data_int)) pto_gain_.SetStepIndex(data_int);

			groupbox_PtoExtended_.Width = pto_gain_.Right - pto_distance_.Left();
			checkbox_PtoExtendedEnd_.Left = groupbox_PtoExtended_.Width - checkbox_PtoExtendedStart_.Left - checkbox_PtoExtendedEnd_.Width;

			button_PtoAdd_.Width = button_PtoDelete_.Width = pto_distance_.Width;
			button_PtoAdd_.Left = pto_distance_.Left();
			button_PtoDelete_.Left = pto_gain_.Left();

			panel_top_ptos_.Height = pto_distance_.Bottom + 3;

			result.X = groupbox_PtoExtended_.Right + 17;
			result.Y = pto_gain_.Bottom + 3 + 40;

			ResizeForm();

			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		void ClearSelectedTGCPoint()
		{
			Int32 i;

			for (i = 0; i < tgc_points_.Count; i++)
			{
				if (tgc_points_[i].select != null) tgc_points_[i].select.Checked = false;
			}
			selected_point_ = -1;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetSelectedTGCPoint()
		{
			if (tgc_points_.Count == 0) selected_point_ = -1;
			else
			{
				if (selected_point_ < 0) selected_point_ = UTSCOPE.GetTGCPointsStartExtended() ? 1 : 0;
				if (selected_point_ >= tgc_points_.Count) selected_point_ = tgc_points_.Count - 1;
				if (selected_point_ < tgc_points_.Count)
				{
					if (tgc_points_[selected_point_].select != null) tgc_points_[selected_point_].select.Checked = true;
				}
			}
			if (selected_point_ >= 0 && selected_point_ < tgc_distance_value_.Length && selected_point_ < tgc_gain_value_.Length)
			{
				pto_distance_.SetValue(Convert.ToDecimal(tgc_distance_value_[selected_point_]));
				pto_gain_.SetValue(Convert.ToDecimal(tgc_gain_value_[selected_point_]));
			}
			else
			{
				pto_distance_.SetValue(0);
				pto_gain_.SetValue(0);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void GetSelectedTGCPoint()
		{
			Int32 i;
			bool fin;

			for (i = 0, fin = false; !fin && i < tgc_points_.Count; i++)
			{
				if (tgc_points_[i].select != null) fin = tgc_points_[i].select.Checked;
			}
			if (fin) selected_point_ = i - 1;
			else selected_point_ = -1;
		}

		#endregion Methods Private

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void TGCEnabledChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCEnable(checkbox_Enabled_.Checked);
				UpdateValue();
				if (FormMain != null)
				{
					FormMain.UpdatePaint_TGC();
					if (!UTSCOPE.Acquiring()) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
				}
                GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCModeChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCType(radiobutton_TGCHW_.Checked ? 0 : 1);
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCAttenuation_ValueChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (FormMain != null) FormMain.Stop();
				//UTSCOPE.SetTGCAttenuationCoefficient(Convert.ToSingle(tgc_attn_.Value));
				//tgc_enabled_.Checked = (UTSCOPE.GetTGCAttenuationCoefficient() == 1);
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCReset(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.TGCReset();
				UpdateValue();
				UpdateTGCPoints();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCPrint(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				using (SaveFileDialog dialog = new SaveFileDialog())
				{
					dialog.Filter = "Text Files | *.txt";
					dialog.Title = "Save TGC File Dialog";
					if (dialog.ShowDialog() == DialogResult.OK && dialog.FileName != "")
					{
						if (UTSCOPE.TGCPrintFileConfig(Path.ChangeExtension(dialog.FileName, ".txt")) < 0)
							MessageBox.Show("Error saving TGC file", "Save TGC File", MessageBoxButtons.OK, MessageBoxIcon.Error);
					}
				}
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void EchoStartChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCLinkedEchoStartEnable(checkbox_EchoStartEnabled_.Checked);
				UTSCOPE.SetTGCLinkedEchoStartDistance(Convert.ToSingle(echo_start_distance_.Value));
				UpdateValue();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AddPoint(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.AddTGCPoint(0);
				UpdateValue();
				UpdateTGCPoints();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void DeletePoint(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.DeleteTGCPoint(0);
				UpdateValue();
				UpdateTGCPoints();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PtoTGCSelectedChanged(object sender, EventArgs e)
		{
			float min_distance, max_distance;

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;

				GetSelectedTGCPoint();

				if (tgc_distance_value_.Length > 1 && selected_point_ > 0) min_distance = tgc_distance_value_[selected_point_ - 1] + (float)0.1;
				else min_distance = UTSCOPE.GetAcqDelayDistance();

				if (selected_point_ < tgc_distance_value_.Length - 2) max_distance = tgc_distance_value_[selected_point_ + 1] - (float)0.1;
				else max_distance = UTSCOPE.GetAcqDistance();

				pto_distance_.SetRange(Convert.ToDecimal(min_distance), Convert.ToDecimal(max_distance));

				SetSelectedTGCPoint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PtoTGCChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				GetSelectedTGCPoint();
				UTSCOPE.SetTGCPointDistance(Convert.ToSingle(pto_distance_.Value), Convert.ToSingle(pto_gain_.Value), selected_point_);
				UpdateValue();
				UpdateTGCPoint();
				UpdateExtendedPoints();
				if (FormMain != null)
				{
					FormMain.UpdatePaint_TGC();
					if (!UTSCOPE.Acquiring()) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
				}
                GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PtoExtendedStartChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (checkbox_PtoExtendedStart_.Checked) selected_point_++;
				else selected_point_--;
				UTSCOPE.SetTGCExtended(checkbox_PtoExtendedStart_.Checked, checkbox_PtoExtendedEnd_.Checked);
				UpdateTGCPoints();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PtoExtendedEndChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCExtended(checkbox_PtoExtendedStart_.Checked, checkbox_PtoExtendedEnd_.Checked);
				UpdateTGCPoints();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void SlpExtendedStartChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCSlopeExtendedStartGain(checkbox_SlpExtendedStart_.Checked);
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void SlpExtendedEndChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (radiobutton_SlpExtendedEndPoint_.Checked) UTSCOPE.SetTGCSlopeExtendedEndGain(1);
				else if (radiobutton_SlpExtendedEndSlopeGain_.Checked) UTSCOPE.SetTGCSlopeExtendedEndGain(0);
				else UTSCOPE.SetTGCSlopeExtendedEndGain(2);
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCSlopeChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				UTSCOPE.SetTGCSlopeDistance(Convert.ToSingle(slp_start_distance_.Value),
											Convert.ToSingle(slp_start_gain_.Value),
											Convert.ToSingle(slp_end_gain_.Value),
											Convert.ToSingle(slp_width_distance_.Value),
											Convert.ToSingle(slp_tgc_.Value));
				if (FormMain != null) FormMain.UpdatePaint_TGC();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void TGCTypeChanged(object sender, EventArgs e)
		{
			int i, n_points;
			//float[] tgc_distance, tgc_gain;

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (tabcontrol_TGCType_.TabCount > 1 && tabcontrol_TGCType_.SelectedTab == tabcontrol_TGCType_.TabPages[1])
					UTSCOPE.SetTGCConfigType(1);
				else UTSCOPE.SetTGCConfigType(0);

				UpdateTGCPoints();
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint_TGC();

				GUIControlEnabled = true;
			}
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Color_Change(object sender, EventArgs e)
		{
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
				panel_color_.BackColor = color_dialog_.Color;
				if (FormMain != null)
				{
					//FormMain.UpdatePaint_HWGateStyle(color_dialog_.Color, 1, id_gate);
				}
			}
		}

		#endregion
	}
}
