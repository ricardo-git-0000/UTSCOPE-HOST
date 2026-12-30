using UTView.TOOLS;
using UTSCOPE_Wrapper;
using WinControl;
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Windows.Forms;

namespace UTView.GUI
{
    public class FormUTConfig_Probe : FormBase
    {
		#region Fields

		private GUIControl probe_frequency_ = null;
		private CheckBox checkbox_auto_width_pulse_ = null;
		private CheckBox checkbox_auto_sampling_frequency_ = null; 
		
		private FormUTConfig form_config_ = null;
		private Utils utils_ = new Utils();
		
		private Panel panel_1_ = null;
		private Panel panel_2_ = null;

		#endregion

		#region Properties

		#endregion

		#region Methods Public

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_Probe(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) :
			base (control_main, display_rectangle, form_main)
        {
			Int32 data_int;

			GUIControlEnabled = false;
			form_config_ = form_config;
			CreatePanel_1();
			CreatePanel_2();

			ResizeControls();
			UpdateValue();

			if (FormMain.XMLAPP != null)
			{
				if (FormMain.XMLAPP.Get_ControlConfig(Constants.gui_PROBE_AUTO_PULSE, out data_int))
					UTSCOPE.SetAutoPulseWidth(data_int);
				//if (FormMain.XMLAPP.Get_ControlConfig(Constants.gui_PROBE_AUTO_SAMPLING_FREQUENCY, out data_int))
				//	UTSCOPE.SetAutoSamplingFrequency(data_int);
			}
			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			if (xml != null)
			{
				xml.SetControl_Index(Constants.gui_PROBE_FREQUENCY, probe_frequency_.StepIndex);
				xml.Set_ControlConfig(Constants.gui_PROBE_AUTO_PULSE, checkbox_auto_width_pulse_.Checked ? 1 : 0);
				xml.Set_ControlConfig(Constants.gui_PROBE_AUTO_SAMPLING_FREQUENCY, checkbox_auto_sampling_frequency_.Checked ? 1 : 0);
			}
		}

		#endregion

		#region Methods Private

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public Rectangle CreatePanel_1()
		{
			panel_1_ = new Panel { Name = "panel_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };// BorderStyle = BorderStyle.FixedSingle, };
			PanelMain.Controls.Add(panel_1_);

			// Auto-Width Pulse
			checkbox_auto_width_pulse_ = new CheckBox
			{
				Name = "checkbox_auto_width_pulse_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "Auto Width Pulse",
				AutoSize = true,
				//ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(15, 20)
			};
			checkbox_auto_width_pulse_.CheckedChanged += new EventHandler(Set_AutoWidthPulse);
			panel_1_.Controls.Add(checkbox_auto_width_pulse_);

			// Auto-Sampling Frequency
			checkbox_auto_sampling_frequency_ = new CheckBox
			{
				Name = "checkbox_auto_sampling_frequency_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "Auto-Sampling Frequency",
				AutoSize = true,
				//ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(checkbox_auto_width_pulse_.Left, checkbox_auto_width_pulse_.Bottom + 5),
			};
			checkbox_auto_sampling_frequency_.CheckedChanged += new EventHandler(Set_AutoSamplingFrequency);
			panel_1_.Controls.Add(checkbox_auto_sampling_frequency_);

			return ResizePanel_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1()
		{
			checkbox_auto_sampling_frequency_.Top = 0;
			checkbox_auto_sampling_frequency_.Left = 0;
			checkbox_auto_width_pulse_.Top = checkbox_auto_sampling_frequency_.Bottom + 5;
			checkbox_auto_width_pulse_.Left = checkbox_auto_sampling_frequency_.Left;

			if (panel_1_ != null)
			{
				panel_1_.Width = checkbox_auto_sampling_frequency_.Width > checkbox_auto_width_pulse_.Width ? checkbox_auto_sampling_frequency_.Width : checkbox_auto_width_pulse_.Width;
				panel_1_.Height = checkbox_auto_width_pulse_.Bottom;
				return new Rectangle(panel_1_.Location, panel_1_.Size);
			}
			else return new Rectangle(checkbox_auto_sampling_frequency_.Left, checkbox_auto_sampling_frequency_.Top, checkbox_auto_width_pulse_.Right, checkbox_auto_width_pulse_.Bottom);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1(Int32 panel_height)
		{
			if (panel_1_ != null)
			{
				panel_1_.Height = panel_height;
				utils_.AlignVerticalCenterControls(panel_1_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_2()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_2_ = new Panel { Name = "panel_2_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };// BorderStyle = BorderStyle.FixedSingle, };
			PanelMain.Controls.Add(panel_2_);

			// Probe Frequency
			data_int = checkbox_auto_width_pulse_.Right > checkbox_auto_sampling_frequency_.Right ? checkbox_auto_width_pulse_.Right : checkbox_auto_sampling_frequency_.Right;
			if (UTSCOPE.InfoBandwidthSystem() == 1) 
				probe_frequency_ = new GUIControl(panel_2_.Controls, "Frequency", "KHz", data_int + 5, 5, UTSCOPE.RangeMinTransducerFrequency() * 1000, UTSCOPE.RangeMaxTransducerFrequency() * 1000);
			else probe_frequency_ = new GUIControl(panel_2_.Controls, "Frequency", "MHz", data_int + 5, 5, UTSCOPE.RangeMinTransducerFrequency(), UTSCOPE.RangeMaxTransducerFrequency());
			probe_frequency_.OnChangeEvent(this.PAProbe_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_PROBE_FREQUENCY, out data_int))
				probe_frequency_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_PROBE_FREQUENCY, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(10);
				array_float.Add(50);
			}
			probe_frequency_.Steps(array_float);
			probe_frequency_.AlignVertical();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_PROBE_FREQUENCY, out data_int)) probe_frequency_.SetStepIndex(data_int);

			return ResizePanel_2();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_2()
		{
			probe_frequency_.Top(0);
			probe_frequency_.Left(0);

			if (panel_2_ != null)
			{
				panel_2_.Width = probe_frequency_.Right;
				panel_2_.Height = probe_frequency_.Bottom;
				return new Rectangle(panel_2_.Location, panel_2_.Size);
			}
			else return new Rectangle(probe_frequency_.Left(), probe_frequency_.Top(), probe_frequency_.Right, probe_frequency_.Bottom);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_2(Int32 panel_height)
		{
			if (panel_2_ != null)
			{
				panel_2_.Height = panel_height;
				utils_.AlignVerticalCenterControls(panel_2_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
		{
			Int32 control_max_height = 0;

			ResizePanel_1();
			ResizePanel_2();

			if (panel_1_ != null && panel_2_ != null) panel_2_.Left = panel_1_.Right;

			if (panel_1_ != null)
			{
				control_max_height = panel_1_.Height;
			}
			if (panel_2_ != null)
			{
				control_max_height = control_max_height > panel_2_.Height ? control_max_height : panel_2_.Height;
			}

			AlignPanel_1(control_max_height);
			AlignPanel_2(control_max_height);

			PanelMain.Height = control_max_height + 10;
			PanelMain.Width = panel_2_.Right;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;
			if (probe_frequency_.Unit == "KHz") probe_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetProbeFrequency() * 1000));
			else probe_frequency_.SetValue(Convert.ToDecimal(UTSCOPE.GetProbeFrequency()));
			checkbox_auto_sampling_frequency_.Checked = UTSCOPE.GetAutoSamplingFrequency();
			checkbox_auto_width_pulse_.Checked = UTSCOPE.GetAutoPulseWidth() == 1 ? true : false;
			if (gui_control_enabled) GUIControlEnabled = true;
		}

		#endregion Methods private

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_AutoSamplingFrequency(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetAutoSamplingFrequency(checkbox_auto_sampling_frequency_.Checked ? 1 : 0);
				//UpdateValue();
				form_config_.UpdateValue();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_AutoWidthPulse(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetAutoPulseWidth(checkbox_auto_width_pulse_.Checked ? 1 : 0);
				//UpdateValue();
				form_config_.UpdateValue();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		private void PAProbe_ValueChanged(object sender, EventArgs e)
		{
			bool stoped = false, auto_sampling_frequency;
			float sampling_frequency;

			if (GUIControlEnabled)
			{
				if (!UTSCOPE.CheckTransducerFrequency(Convert.ToSingle(probe_frequency_.Value), out sampling_frequency))
				{
					if (MessageBox.Show(String.Format("The acquisition time is too long, it is not possible to change the sampling frequency to '{0} MHz'.\rDo you want deactivate 'Auto Sampling Frequency'?", sampling_frequency), "Confirm", MessageBoxButtons.YesNo) == DialogResult.No)
					{
						UpdateValue();
						return;
					}
					UTSCOPE.SetAutoSamplingFrequency(0);
				}
				auto_sampling_frequency = UTSCOPE.GetAutoSamplingFrequency();
				
				GUIControlEnabled = false;
				using (var back_ground_worker = (UTSCOPE.Acquiring() && auto_sampling_frequency) ? new CBackgroundWorker("Updating Scan Memory...") : null)
				{
					if (auto_sampling_frequency && FormMain != null)
					{
						stoped = FormMain.Stoped;
						FormMain.StopPaint();
					}
					if (probe_frequency_.Unit == "KHz") UTSCOPE.SetProbeFrequency(Convert.ToSingle(probe_frequency_.Value / 1000));
					else UTSCOPE.SetProbeFrequency(Convert.ToSingle(probe_frequency_.Value));
					//UpdateValue();
					form_config_.UpdateValue();
					if (auto_sampling_frequency && form_config_ != null) form_config_.UpdateRange();
					if (auto_sampling_frequency && FormMain != null)
					{
						FormMain.UpdatePaintSignal();
						FormMain.StartPaint(stoped, false);
					}
					if (back_ground_worker != null) back_ground_worker.Close();
				}
				GUIControlEnabled = true;
			}
		}

		#endregion Event Handlers
	}
}
