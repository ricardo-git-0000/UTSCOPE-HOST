using UTView.TOOLS;
using UTSCOPE_Wrapper;
using WinControl;
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;
using System.Text;
using System.IO;
using System.Globalization;

namespace UTView.GUI
{
	public class FormUTConfig_Acquisition : FormBase
    {
		#region Data Types

		public struct T_MaterialVelocity
		{
			public StringBuilder material;
			public Int32 velocity_lw;
			public Int32 velocity_sw;
		}

		#endregion Data Types

		#region Fields

		private Font font_checkbox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private Font font_radiobutton_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
        private Font font_combobox_ = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);
        private Color color_checkbox_ = Color.CadetBlue;

		private GUIControl prf_ = null;

		private GroupBox groupbox_material_velocity_ = null;
		private ComboBox combobox_material_ = null;
		private Panel panel_velocity_ = null;
		private RadioButton radiobutton_sw_ = null;
		private RadioButton radiobutton_lw_ = null;
		private GUIControl material_velocity_ = null;

		private GroupBox groupbox_trigger_level_ = null;
		private CheckBox checkbox_trigger_level_enabled_ = null;
		private GUIControl trigger_level_ = null;

		private GroupBox groupbox_acq_mode_ = null;
		private Panel panel_acq_ = null;
        private Panel panel_acq_mode_ = null;
        private Panel panel_acq_log_ = null;
        private Panel panel_acq_mode_top_ = null;
		private Panel panel_acq_mode_bot_ = null;
		private RadioButton radiobutton_rf_ = null;
		private RadioButton radiobutton_video_ = null;
		private RadioButton radiobutton_sw_hilbert_ = null;
		private RadioButton radiobutton_fw_ = null;
		private RadioButton radiobutton_hwp_ = null;
		private RadioButton radiobutton_hwn_ = null;
        private CheckBox checkbox_log_enabled_ = null;
        private GUIControl gui_dynamic_range_ = null;

		private GroupBox groupbox_amplifier_type_ = null;
		private Panel panel_amplifier_type_ = null;
		private RadioButton radiobutton_amplifier_lin_ = null;
		private RadioButton radiobutton_amplifier_log_ = null;
		private ComboBox combobox_log_config_ = null;

		private Panel panel_1_ = null;
		private Panel panel_2_ = null;
		private Panel panel_2_izq_ = null;
		private Panel panel_3_ = null;
		private Panel panel_4_ = null;

		private FormUTConfig form_config_  = null;

		List<T_MaterialVelocity> material_velocity_list_ = new List<T_MaterialVelocity>();
		string material_velocity_file_ = @"Material_Velocity.txt";
		private Utils utils_ = new Utils();

		private String unit_ = "mm";

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_Acquisition(Control.ControlCollection control_main, Rectangle display_rectangle, FormUTConfig form_config, FormMain form_main) : 
			base (control_main, display_rectangle, form_main)
        {
			GUIControlEnabled = false;

			form_config_ = form_config;

			CreatePanel_1();
			CreatePanel_2();
			CreatePanel_3();
			CreatePanel_4();
			ResizeControls();

			LoadMaterialVelocity();

			UpdateValue();
			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
        {
		bool gui_control_enabled = GUIControlEnabled;
		Int32 i, result, amplifier_type;
		String str;

			GUIControlEnabled = false;
            prf_.SetValue(Convert.ToDecimal(UTSCOPE.GetPRF()));

			//material_entrance_.SetValue(Convert.ToDecimal(UTSCOPE.GetOffsetTime()));

			material_velocity_.SetValue(Convert.ToDecimal(UTSCOPE.GetMaterialVelocity()));
			switch (UTSCOPE.GetMaterialVelocityType())
			{
				case 1: radiobutton_sw_.Checked = true; break;
				default: radiobutton_lw_.Checked = true; break;
			}

			trigger_level_.Enabled(checkbox_trigger_level_enabled_.Checked);

			checkbox_log_enabled_.Checked = UTSCOPE.GetLogarithmicRepresentation();
            gui_dynamic_range_.SetValue(Convert.ToDecimal(UTSCOPE.GetLogarithmicDynamicRange()));
			gui_dynamic_range_.Enabled(checkbox_log_enabled_.Checked);

            amplifier_type = UTSCOPE.ALOG_GetAmplifierType();
			if (amplifier_type == 0) // Solo Lineal
			{
				radiobutton_amplifier_lin_.Enabled = false;
				radiobutton_amplifier_lin_.Checked = true;
				radiobutton_amplifier_log_.Checked = false;
				radiobutton_amplifier_log_.Enabled = false;

				// Acquisition Mode
				radiobutton_video_.Enabled = true;
				radiobutton_fw_.Enabled = true;
				radiobutton_hwn_.Enabled = true;
				radiobutton_hwp_.Enabled = true;
				radiobutton_rf_.Enabled = true;
				radiobutton_sw_hilbert_.Enabled = true;

				radiobutton_video_.Checked = false;
				radiobutton_fw_.Checked = false;
				radiobutton_hwn_.Checked = false;
				radiobutton_hwp_.Checked = false;
				radiobutton_rf_.Checked = false;
				//if (UTSCOPE.GetLogarithmicRepresentation())
				//{
				//	//radiobutton_sw_hilbert_.Checked = true;
				//	gui_dynamic_range_.Enabled(true);
				//}
				//else gui_dynamic_range_.Enabled(false);
                switch (UTSCOPE.GetAcqMode())
				{
					case 1: radiobutton_video_.Checked = true; break;
					case 2: radiobutton_fw_.Checked = true; break;
					case 3: radiobutton_hwp_.Checked = true; break;
					case 4: radiobutton_hwn_.Checked = true; break;
                    case 5: radiobutton_sw_hilbert_.Checked = true; break;
                    default: radiobutton_rf_.Checked = true; break;
				}
				combobox_log_config_.Enabled = false;
			}
			else if (amplifier_type == 2) // Dual (Lineal - Logarithmic)
			{
				radiobutton_amplifier_lin_.Enabled = true;
				radiobutton_amplifier_log_.Enabled = true;

				if (UTSCOPE.ALOG_GetEnabled())
				{
					radiobutton_amplifier_lin_.Checked = false;
					radiobutton_amplifier_log_.Checked = true;

					// Acquisition Mode
					radiobutton_video_.Enabled = false;
					radiobutton_fw_.Enabled = false;
					radiobutton_hwn_.Enabled = false;
					radiobutton_hwp_.Enabled = false;
					radiobutton_rf_.Enabled = false;
					radiobutton_sw_hilbert_.Enabled = true;

					radiobutton_video_.Checked = false;
					radiobutton_fw_.Checked = false;
					radiobutton_hwn_.Checked = false;
					radiobutton_hwp_.Checked = false;
					radiobutton_rf_.Checked = false;
					radiobutton_sw_hilbert_.Checked = true;
					//gui_dynamic_range_.Enabled(true);
					combobox_log_config_.Enabled = true;
				}
				else
				{
					radiobutton_amplifier_lin_.Checked = true;
					radiobutton_amplifier_log_.Checked = false;

					// Acquisition Mode
					radiobutton_video_.Enabled = true;
					radiobutton_fw_.Enabled = true;
					radiobutton_hwn_.Enabled = true;
					radiobutton_hwp_.Enabled = true;
					radiobutton_rf_.Enabled = true;
					radiobutton_sw_hilbert_.Enabled = true;

					radiobutton_video_.Checked = false;
					radiobutton_fw_.Checked = false;
					radiobutton_hwn_.Checked = false;
					radiobutton_hwp_.Checked = false;
					radiobutton_rf_.Checked = false;
                    radiobutton_sw_hilbert_.Checked = false;
     //               if (UTSCOPE.GetLogarithmicRepresentation())
					//{
					//	//radiobutton_sw_hilbert_.Checked = true;
					//	gui_dynamic_range_.Enabled(true);
					//}
					//else gui_dynamic_range_.Enabled(false);
                    switch (UTSCOPE.GetAcqMode())
					{
						case 1: radiobutton_video_.Checked = true; break;
						case 2: radiobutton_fw_.Checked = true; break;
						case 3: radiobutton_hwp_.Checked = true; break;
						case 4: radiobutton_hwn_.Checked = true; break;
                        case 5: radiobutton_sw_hilbert_.Checked = true; break;
                        default: radiobutton_rf_.Checked = true; break;
					}
					combobox_log_config_.Enabled = false;
				}
			}
			else if (amplifier_type == 1) // Solo Logarítmico
			{
				radiobutton_amplifier_log_.Enabled = false;
				radiobutton_amplifier_log_.Checked = true;
				radiobutton_amplifier_lin_.Checked = false;
				radiobutton_amplifier_lin_.Enabled = false;
				combobox_log_config_.Enabled = true;

				//radiobutton_sw_hilbert_.Checked = true;
				radiobutton_sw_hilbert_.Enabled = false;
				radiobutton_video_.Enabled = false;
				radiobutton_rf_.Enabled = false;
				radiobutton_fw_.Enabled = false;
				radiobutton_hwp_.Enabled = false;
				radiobutton_hwn_.Enabled = false;
				radiobutton_sw_hilbert_.Checked = false;
				//gui_dynamic_range_.Enabled(true);
			}
			else
			{
#if (_LOGARITHMIC)
				radiobutton_amplifier_log_.Enabled = false;
				radiobutton_amplifier_log_.Checked = true;
				radiobutton_amplifier_lin_.Checked = false;
				radiobutton_amplifier_lin_.Enabled = false;
				combobox_log_config_.Enabled = true;

				//radiobutton_sw_hilbert_.Checked = true;
				radiobutton_sw_hilbert_.Enabled = false;
				radiobutton_video_.Enabled = false;
				radiobutton_rf_.Enabled = false;
				radiobutton_fw_.Enabled = false;
				radiobutton_hwp_.Enabled = false;
				radiobutton_hwn_.Enabled = false;
				//gui_dynamic_range_.Enabled(true);
#else
				radiobutton_amplifier_log_.Enabled = true;
				radiobutton_amplifier_lin_.Enabled = true;
				if (UTSCOPE.ALOG_GetEnabled())
				{
					radiobutton_amplifier_log_.Checked = true;
					radiobutton_amplifier_lin_.Checked = false;
					combobox_log_config_.Enabled = true;

					//radiobutton_sw_hilbert_.Checked = true;
					radiobutton_sw_hilbert_.Enabled = false;
					radiobutton_video_.Enabled = false;
					radiobutton_rf_.Enabled = false;
					radiobutton_fw_.Enabled = false;
					radiobutton_hwp_.Enabled = false;
					radiobutton_hwn_.Enabled = false;
					//gui_dynamic_range_.Enabled(true);
				}
				else
				{
					radiobutton_amplifier_log_.Checked = false;
					radiobutton_amplifier_lin_.Checked = true;
					combobox_log_config_.Enabled = false;

					// Acquisition Mode
					radiobutton_video_.Enabled = true;
					radiobutton_fw_.Enabled = true;
					radiobutton_hwn_.Enabled = true;
					radiobutton_hwp_.Enabled = true;
					radiobutton_rf_.Enabled = true;
					radiobutton_sw_hilbert_.Enabled = true;

					radiobutton_video_.Checked = false;
					radiobutton_fw_.Checked = false;
					radiobutton_hwn_.Checked = false;
					radiobutton_hwp_.Checked = false;
					radiobutton_rf_.Checked = false;
                    radiobutton_sw_hilbert_.Checked = false;
                    if (UTSCOPE.GetLogarithmicRepresentation()) radiobutton_sw_hilbert_.Checked = true;
					else
					{
						switch (UTSCOPE.GetAcqMode())
						{
							case 1: radiobutton_video_.Checked = true; break;
							case 2: radiobutton_fw_.Checked = true; break;
							case 3: radiobutton_hwp_.Checked = true; break;
							case 4: radiobutton_hwn_.Checked = true; break;
                            case 5: radiobutton_sw_hilbert_.Checked = true; break;
                            default: radiobutton_rf_.Checked = true; break;
						}
					}
					radiobutton_sw_hilbert_.Enabled = true;
					radiobutton_video_.Enabled = true;
					radiobutton_rf_.Enabled = true;
					radiobutton_fw_.Enabled = true;
					radiobutton_hwp_.Enabled = true;
					radiobutton_hwn_.Enabled = true;
					//gui_dynamic_range_.Enabled(radiobutton_sw_hilbert_.Checked);
				}
#endif
			}
			combobox_log_config_.Items.Clear();
			if ((result = UTSCOPE.ALOG_GetSmoothingNumber()) > 0)
			{
				for (i = 0; i < result; i++)
				{
					if ((str = UTSCOPE.ALOG_GetSmoothingName(i)) != null)
						combobox_log_config_.Items.Add(str);
				}
				if ((result = UTSCOPE.ALOG_GetSmoothing()) >= 0 && result < combobox_log_config_.Items.Count)
					combobox_log_config_.SelectedIndex = result;
				else combobox_log_config_.SelectedIndex = 0;
			}
			else
			{
				radiobutton_amplifier_log_.Enabled = false;
				combobox_log_config_.Enabled = false;
			}

			if (form_config_ != null) form_config_.UpdateStatus();

			if (gui_control_enabled) GUIControlEnabled = true;
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			if (xml != null)
			{
				xml.SetControl_Index(Constants.gui_PRF, prf_.StepIndex);
				xml.SetControl_Index(Constants.gui_MATERIAL_VELOCITY, material_velocity_.StepIndex);
				xml.SetControl_Index(Constants.gui_TRIGGER_LEVEL, trigger_level_.StepIndex);
				xml.SetControl_Index(Constants.gui_DYNAMIC_RANGE, gui_dynamic_range_.StepIndex);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void GUIControls_Size(Int32 size_value, Int32 size_step, Int32 height_scroll)
		{
			prf_.SetSize(size_value, size_step, height_scroll);
			ResizeControls();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_1()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_1_ = new Panel { Name = "panel_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };// BorderStyle = BorderStyle.FixedSingle};
			PanelMain.Controls.Add(panel_1_);

			// Material Velocity
			groupbox_material_velocity_ = new GroupBox
			{
				Name = "groupbox_material_velocity_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				//Location = new Point(left, top),
				Text = "Material Velocity",
				AutoSize = false,
				ForeColor = Color.CornflowerBlue
			};
			if (panel_1_ != null) panel_1_.Controls.Add(groupbox_material_velocity_);
			else PanelMain.Controls.Add(groupbox_acq_mode_);

			combobox_material_ = new ComboBox
			{
				//Dock = DockStyle.Right,
				Name = "combobox_material_",
				//Location = new Point(tgc_attn_.Right + 3, tgc_attn_.Top),
				Location = new Point(groupbox_material_velocity_.DisplayRectangle.Left + 3, groupbox_material_velocity_.DisplayRectangle.Top),
				//Text = "Hola",
				//Font = title_font_,
				AutoSize = false,
				//Margin = new Padding(0, 0, 0, 0),
				//Padding = new Padding(0, 0, 0, 0),
				//TextAlign = ContentAlignment.MiddleCenter,
				//BackColor = Color.Transparent,
				//BorderStyle = BorderStyle.Fixed3D,
				Size = new Size(230, 20),
				TabIndex = 0,
				Text = "",
				TabStop = false
			};
			combobox_material_.SelectedIndexChanged += new EventHandler(MaterialVelocity_ValueChanged);
			combobox_material_.MouseMove += new MouseEventHandler(MouseMove_FocusDisabled);
			combobox_material_.MouseLeave += new EventHandler(MouseLeave_FocusEnabled);
			groupbox_material_velocity_.Controls.Add(combobox_material_);

			material_velocity_ = new GUIControl(groupbox_material_velocity_.Controls, "Material Velocity", "m/s", combobox_material_.Left, combobox_material_.Bottom + 3, 0, 7000);
			material_velocity_.OnChangeEvent(MaterialVelocity_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_MATERIAL_VELOCITY, out data_int))
				material_velocity_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_MATERIAL_VELOCITY, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
				array_float.Add(100);
			}
			material_velocity_.Steps(array_float);
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_MATERIAL_VELOCITY, out data_int)) material_velocity_.SetStepIndex(data_int);

			panel_velocity_ = new Panel
			{
				BorderStyle = BorderStyle.None,
				Location = new Point(material_velocity_.Right + 10, material_velocity_.Top()),
			};
			groupbox_material_velocity_.Controls.Add(panel_velocity_);

			radiobutton_lw_ = new RadioButton
			{
				Name = "radiobutton_lw_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "Longitudinal",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(0, 0)
			};
			radiobutton_lw_.Click += new EventHandler(MaterialVelocity_ValueChanged);
			panel_velocity_.Controls.Add(radiobutton_lw_);

			radiobutton_sw_ = new RadioButton
			{
				Name = "radiobutton_sw_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				Text = "Transverse",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = font_checkbox_,
				Location = new Point(radiobutton_lw_.Left, radiobutton_lw_.Bottom + 5)
			};
			radiobutton_sw_.Click += new EventHandler(MaterialVelocity_ValueChanged);
			panel_velocity_.Controls.Add(radiobutton_sw_);

			return ResizePanel_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1()
		{
			Int32 data_int;

			panel_velocity_.Height = radiobutton_sw_.Bottom;
			panel_velocity_.Height = panel_velocity_.Height > material_velocity_.Height ? panel_velocity_.Height : material_velocity_.Height;
			panel_velocity_.Width = radiobutton_sw_.Right > radiobutton_lw_.Right ? radiobutton_sw_.Right : radiobutton_lw_.Right;
			panel_velocity_.Width += 5;

			data_int = combobox_material_.Width;
			data_int = data_int > panel_velocity_.Right ? data_int : panel_velocity_.Right;
			groupbox_material_velocity_.Width = data_int + 10;
			combobox_material_.Width = groupbox_material_velocity_.Width - 2 * combobox_material_.Left;
			data_int = panel_velocity_.Bottom;
			data_int = data_int > material_velocity_.Bottom ? data_int : material_velocity_.Bottom;
			groupbox_material_velocity_.Height = data_int + 3;

			utils_.AlignHorizontalCenterControls(groupbox_material_velocity_);
			utils_.AlignVerticalCenterControls(panel_velocity_);

			if (panel_1_ != null) panel_1_.Size = groupbox_material_velocity_.Size;

			return new Rectangle(groupbox_material_velocity_.Location, groupbox_material_velocity_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_1(Int32 panel_width)
		{
			if (panel_1_ != null) panel_1_.Width = panel_width;
			if (panel_1_ != null) utils_.AlignHorizontalCenterControls(panel_1_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_2()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_2_ = new Panel { Name = "panel_2_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			PanelMain.Controls.Add(panel_2_);

			// PRF
			panel_2_izq_ = new Panel { Name = "panel_2_izq_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			panel_2_.Controls.Add(panel_2_izq_);

			if (panel_2_izq_ != null) prf_ = new GUIControl(panel_2_izq_.Controls, "PRF", "Hz", 0, 0, 1, 50000, 1);
			else prf_ = new GUIControl(PanelMain.Controls, "PRF", "Hz", 0, 0, 1, 50000, 1);
			prf_.OnChangeEvent(PRF_ValueChanged);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_PRF, out data_int))
				prf_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_PRF, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			prf_.Steps(array_float);
			prf_.AlignVertical();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_PRF, out data_int)) prf_.SetStepIndex(data_int);

			// Trigger Level
			groupbox_trigger_level_ = new GroupBox
			{
				Name = "groupbox_trigger_level_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Location = new Point(groupbox_material_velocity_.Right + 3, prf_.Top()),
				Text = "Trigger Level",
				AutoSize = false,
				ForeColor = Color.CornflowerBlue
			};
			if (panel_2_ != null) panel_2_.Controls.Add(groupbox_trigger_level_);
			else PanelMain.Controls.Add(groupbox_trigger_level_);

			checkbox_trigger_level_enabled_ = new CheckBox
			{
				Name = "checkbox_trigger_level_enabled_",
				Text = "Enabled",
				AutoSize = true,
				//ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(5, 20)
			};
			checkbox_trigger_level_enabled_.CheckedChanged += new EventHandler(Set_TriggerLevelEnabled);
			groupbox_trigger_level_.Controls.Add(checkbox_trigger_level_enabled_);

			trigger_level_ = new GUIControl(groupbox_trigger_level_.Controls, "Level", "%", checkbox_trigger_level_enabled_.Left, checkbox_trigger_level_enabled_.Bottom + 3, 1, 50000, 1);
			trigger_level_.OnChangeEvent(Set_TriggerLevel);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_TRIGGER_LEVEL, out data_int))
				trigger_level_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_TRIGGER_LEVEL, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add((float)0.5);
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
			}
			trigger_level_.Steps(array_float);
			//trigger_level_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_TRIGGER_LEVEL, out data_int)) trigger_level_.SetStepIndex(data_int);

			groupbox_trigger_level_.Width = trigger_level_.Right + 5;
			groupbox_trigger_level_.Height = trigger_level_.Bottom + 5;

			return ResizePanel_2();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_2()
		{
			Int32 data_int = prf_.Height > groupbox_trigger_level_.Height ? prf_.Height : groupbox_trigger_level_.Height;

			groupbox_trigger_level_.Left = prf_.Right + 3;

			if (panel_2_ != null)
			{
				panel_2_.Width = groupbox_trigger_level_.Right;
				if (panel_2_izq_ != null)
				{
					panel_2_izq_.Height = data_int;
					panel_2_izq_.Width = prf_.Width;
				}
				panel_2_.Height = data_int;
			}
			return new Rectangle(prf_.Left(), prf_.Top(), groupbox_trigger_level_.Right, data_int);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_2(Int32 panel_width)
		{
			if (panel_2_ != null)
			{
				panel_2_.Width = panel_width;
				utils_.AlignVerticalCenterControls(panel_2_izq_);
				utils_.AlignHorizontalCenterControls(panel_2_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_3()
		{
			Int32 data_int;
			List<float> array_float = new List<float>();

			panel_3_ = new Panel { Name = "panel_3_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			PanelMain.Controls.Add(panel_3_);

			// Acq. Mode
			groupbox_acq_mode_ = new GroupBox
			{
				Name = "groupbox_acq_mode_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				//Location = new Point(left, top),
				Text = "Acquisition Mode",
				AutoSize = false,
				ForeColor = Color.CornflowerBlue
			};
			if (panel_3_ != null) panel_3_.Controls.Add(groupbox_acq_mode_);
			else PanelMain.Controls.Add(groupbox_acq_mode_);

			panel_acq_ = new Panel
			{
				Name = "panel_acq_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				BorderStyle = BorderStyle.None,
				Location = new Point(groupbox_acq_mode_.DisplayRectangle.Left, groupbox_acq_mode_.DisplayRectangle.Top),
			};
			groupbox_acq_mode_.Controls.Add(panel_acq_);

            panel_acq_log_ = new Panel
            {
                Name = "panel_acq_log_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
                BorderStyle = BorderStyle.None,
                Location = new Point(groupbox_acq_mode_.DisplayRectangle.Left, groupbox_acq_mode_.DisplayRectangle.Top),
            };
            groupbox_acq_mode_.Controls.Add(panel_acq_log_);
            
			panel_acq_mode_top_ = new Panel
			{
				Name = "panel_acq_mode_top_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				BorderStyle = BorderStyle.None,
				Location = new Point (0,0),
			};
			panel_acq_.Controls.Add(panel_acq_mode_top_);

			radiobutton_rf_ = new RadioButton
			{
				Name = "radiobutton_rf_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "RF",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(panel_acq_mode_top_.DisplayRectangle.Left, panel_acq_mode_top_.DisplayRectangle.Top),
			};
			radiobutton_rf_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_top_.Controls.Add(radiobutton_rf_);

			radiobutton_video_ = new RadioButton
			{
				Name = "radiobutton_video_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "VIDEO",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_rf_.Right, radiobutton_rf_.Top)
			};
			radiobutton_video_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_top_.Controls.Add(radiobutton_video_);

			radiobutton_sw_hilbert_ = new RadioButton
			{
				Name = "radiobutton_sw_hilbert_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "SW Hilbert",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_video_.Right, radiobutton_video_.Top)
			};
			radiobutton_sw_hilbert_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_top_.Controls.Add(radiobutton_sw_hilbert_);

			panel_acq_mode_bot_ = new Panel
			{
				Name = "panel_acq_mode_bot_" + TOOLS.Constants.gui_ALIGN_VERTICAL,
				BorderStyle = BorderStyle.None,
				Location = new Point(panel_acq_mode_top_.Left, panel_acq_mode_top_.Bottom),
			};
			panel_acq_.Controls.Add(panel_acq_mode_bot_);

			radiobutton_fw_ = new RadioButton
			{
				Name = "radiobutton_fw_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "FW",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(panel_acq_mode_bot_.DisplayRectangle.Left, panel_acq_mode_bot_.DisplayRectangle.Top),
			};
			radiobutton_fw_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_bot_.Controls.Add(radiobutton_fw_);

			radiobutton_hwp_ = new RadioButton
			{
				Name = "radiobutton_hwp_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "+HW",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_fw_.Right, radiobutton_fw_.Top)
			};
			radiobutton_hwp_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_bot_.Controls.Add(radiobutton_hwp_);

			radiobutton_hwn_ = new RadioButton
			{
				Name = "radiobutton_hwn_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "-HW",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_hwp_.Right, radiobutton_hwp_.Top)
			};
			radiobutton_hwn_.Click += new EventHandler(AcqMode_ValueChanged);
			panel_acq_mode_bot_.Controls.Add(radiobutton_hwn_);

            checkbox_log_enabled_ = new CheckBox
            {
                Name = "checkbox_log_enabled_",
                Text = "Logarithmic Representation\nEnabled",
                AutoSize = true,
				
                //ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(0, 0)
            };
            checkbox_log_enabled_.CheckedChanged += new EventHandler(Set_LogarithmicRepresentationEnabled);
            panel_acq_log_.Controls.Add(checkbox_log_enabled_);

            //gui_dynamic_range_ = new GUIControl(groupbox_acq_mode_.Controls, "Dynamic Range", "dB", panel_acq_.Right + 3, panel_acq_.Top, -100, 0);
            gui_dynamic_range_ = new GUIControl(panel_acq_log_.Controls, "Dynamic Range", "dB", checkbox_log_enabled_.Left, checkbox_log_enabled_.Bottom + 3, -100, 0);
            gui_dynamic_range_.OnChangeEvent(DynamicRange_ValueChanged);
			gui_dynamic_range_.TitleFont = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);//, GraphicsUnit.Pixel);

			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlPrecision(Constants.gui_DYNAMIC_RANGE, out data_int))
				gui_dynamic_range_.SetPrecision(data_int);
			array_float.Clear();
			if (FormMain.XMLAPP != null) FormMain.XMLAPP.Get_ControlSteps(Constants.gui_DYNAMIC_RANGE, array_float);
			if (array_float.Count == 0)
			{
				array_float.Clear();
				array_float.Add(1);
				array_float.Add(5);
				array_float.Add(10);
				array_float.Add(50);
				array_float.Add(100);
			}
			gui_dynamic_range_.Steps(array_float);
			gui_dynamic_range_.AlignHorizontal();
			if (FormMain.XMLAPP != null && FormMain.XMLAPP.Get_ControlIndex(Constants.gui_DYNAMIC_RANGE, out data_int)) gui_dynamic_range_.SetStepIndex(data_int);

			return ResizePanel_3();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_3()
		{
			panel_acq_mode_top_.Width = radiobutton_sw_hilbert_.Right;
			panel_acq_mode_top_.Height = radiobutton_rf_.Height;
			panel_acq_mode_top_.Height = panel_acq_mode_top_.Height < radiobutton_video_.Height ? panel_acq_mode_top_.Height : radiobutton_video_.Height;
			panel_acq_mode_top_.Height = panel_acq_mode_top_.Height < radiobutton_sw_hilbert_.Height ? panel_acq_mode_top_.Height : radiobutton_sw_hilbert_.Height;

			panel_acq_mode_bot_.Width = radiobutton_hwn_.Right;
			panel_acq_mode_bot_.Height = radiobutton_fw_.Height;
			panel_acq_mode_bot_.Height = panel_acq_mode_bot_.Height < radiobutton_hwp_.Height ? panel_acq_mode_bot_.Height : radiobutton_hwp_.Height;
			panel_acq_mode_bot_.Height = panel_acq_mode_bot_.Height < radiobutton_hwn_.Height ? panel_acq_mode_bot_.Height : radiobutton_hwn_.Height;

			panel_acq_mode_top_.Width = panel_acq_mode_top_.Width > panel_acq_mode_bot_.Width ? panel_acq_mode_top_.Width : panel_acq_mode_bot_.Width;
			panel_acq_mode_bot_.Width = panel_acq_mode_top_.Width;
			panel_acq_.Width = panel_acq_mode_top_.Width;
			panel_acq_.Height = gui_dynamic_range_.Height;

            panel_acq_log_.Width = gui_dynamic_range_.Width > checkbox_log_enabled_.Width ? gui_dynamic_range_.Width : checkbox_log_enabled_.Width;
			panel_acq_log_.Height = panel_acq_.Height = gui_dynamic_range_.Bottom + 3;
			panel_acq_log_.Left = panel_acq_.Right;
            //gui_dynamic_range_.Left(panel_acq_.Right + 3);

            //groupbox_acq_mode_.Width = gui_dynamic_range_.Right + 3;
            //groupbox_acq_mode_.Height = gui_dynamic_range_.Bottom + 5;            
            groupbox_acq_mode_.Width = panel_acq_log_.Right + 3;
            groupbox_acq_mode_.Height = panel_acq_log_.Bottom + 5;

   //         panel_acq_.BorderStyle = BorderStyle.FixedSingle;
			//panel_acq_mode_bot_.BorderStyle = BorderStyle.FixedSingle;	
			//panel_acq_mode_top_.BorderStyle = BorderStyle.FixedSingle;
			//panel_acq_log_.BorderStyle = BorderStyle.FixedSingle;

            utils_.AlignHorizontalCenterControls(panel_acq_mode_top_);
			utils_.AlignHorizontalCenterControls(panel_acq_mode_bot_);
			utils_.AlignVerticalCenterControls(panel_acq_);
            utils_.AlignVerticalCenterControls(panel_acq_log_);
            utils_.AlignHorizontalCenterControls(groupbox_acq_mode_);

			if (panel_3_ != null) panel_3_.Size = groupbox_acq_mode_.Size;

			return new Rectangle(groupbox_acq_mode_.Location, groupbox_acq_mode_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_3(Int32 panel_width)
		{
			if (panel_3_ != null) panel_3_.Width = panel_width;
			if (panel_3_ != null) utils_.AlignHorizontalCenterControls(panel_3_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_4()
		{
			Int32 result, i;
			String str;

			panel_4_ = new Panel { Name = "panel_4_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, };//BorderStyle = BorderStyle.FixedSingle };
			PanelMain.Controls.Add(panel_4_);

			// Amplifier Type
			groupbox_amplifier_type_ = new GroupBox
			{
				Name = "groupbox_amplifier_type_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				//Location = new Point(left, top),
				Text = "Amplifier Type",
				AutoSize = false,
				ForeColor = Color.CornflowerBlue
			};
			panel_4_.Controls.Add(groupbox_amplifier_type_);

			panel_amplifier_type_ = new Panel
			{
				Name = "panel_amplifier_type_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				BorderStyle = BorderStyle.None,
				Location = new Point(groupbox_amplifier_type_.DisplayRectangle.Left, groupbox_amplifier_type_.DisplayRectangle.Top),
			};
			groupbox_amplifier_type_.Controls.Add(panel_amplifier_type_);

			radiobutton_amplifier_lin_ = new RadioButton
			{
				Name = "radiobutton_amplifier_lin_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "LIN",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(panel_amplifier_type_.DisplayRectangle.Left, panel_amplifier_type_.DisplayRectangle.Top),
			};
			radiobutton_amplifier_lin_.Click += new EventHandler(AmpiflierType_ValueChanged);
			panel_amplifier_type_.Controls.Add(radiobutton_amplifier_lin_);

			radiobutton_amplifier_log_ = new RadioButton
			{
				Name = "radiobutton_amplifier_log_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL,
				Text = "LOG",
				AutoSize = true,
				ForeColor = color_checkbox_,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(radiobutton_rf_.Right, radiobutton_rf_.Top)
			};
			radiobutton_amplifier_log_.Click += new EventHandler(AmpiflierType_ValueChanged);
			panel_amplifier_type_.Controls.Add(radiobutton_amplifier_log_);

			// Control para la selecctión de la paleta
			combobox_log_config_ = new ComboBox
			{
				Dock = DockStyle.None,
				Name = "combobox_log_config_",
				AutoSize = false,
				Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
				Size = new Size(200, 18),
				TabIndex = 0,
				Text = "",
				TabStop = false
			};
			combobox_log_config_.SelectedIndexChanged += new EventHandler(LogarithmicConfig_ValueChanged);
			groupbox_amplifier_type_.Controls.Add(combobox_log_config_);

			combobox_log_config_.Items.Clear();
			if ((result = UTSCOPE.ALOG_GetSmoothingNumber()) > 0)
			{
				for (i = 0; i < result; i++)
				{
					if ((str = UTSCOPE.ALOG_GetSmoothingName(i)) != null)
						combobox_log_config_.Items.Add(str);
				}
				if ((result = UTSCOPE.ALOG_GetSmoothing()) >= 0 && result < combobox_log_config_.Items.Count)
					combobox_log_config_.SelectedIndex = result;
				else combobox_log_config_.SelectedIndex = 0;
			}
			else
			{
				radiobutton_amplifier_log_.Enabled = false;
				combobox_log_config_.Enabled = false;
			}

			return ResizePanel_4();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_4()
		{
			radiobutton_amplifier_lin_.Left = panel_amplifier_type_.DisplayRectangle.Left;
			radiobutton_amplifier_lin_.Top = panel_amplifier_type_.DisplayRectangle.Top;
			radiobutton_amplifier_log_.Left = radiobutton_amplifier_lin_.Right + 3;
			radiobutton_amplifier_log_.Top = radiobutton_amplifier_lin_.Top;

			panel_amplifier_type_.Width = radiobutton_amplifier_log_.Right;
			panel_amplifier_type_.Height = radiobutton_amplifier_lin_.Height;
			panel_amplifier_type_.Top = groupbox_amplifier_type_.DisplayRectangle.Top;

			combobox_log_config_.Left = panel_amplifier_type_.Right + 3;
			combobox_log_config_.Top = groupbox_amplifier_type_.DisplayRectangle.Top;

			groupbox_amplifier_type_.Width = combobox_log_config_.Right + 3;
			groupbox_amplifier_type_.Height = combobox_log_config_.Bottom > panel_amplifier_type_.Bottom ? combobox_log_config_.Bottom : panel_amplifier_type_.Bottom;
			groupbox_amplifier_type_.Height += 3;

			//utils_.AlignHorizontalCenterControls(panel_acq_mode_top_);
			//utils_.AlignHorizontalCenterControls(panel_acq_mode_bot_);
			//utils_.AlignVerticalCenterControls(panel_acq_);
			//utils_.AlignHorizontalCenterControls(groupbox_acq_mode_);

			if (panel_4_ != null) panel_4_.Size = groupbox_amplifier_type_.Size;

			return new Rectangle(groupbox_amplifier_type_.Location, groupbox_amplifier_type_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ResizeControls()
		{
			Int32 control_max_width = 0;

			ResizePanel_1();
			ResizePanel_2();
			ResizePanel_3();
			ResizePanel_4();

			if (panel_1_ != null) control_max_width = panel_1_.Width;
			if (panel_2_ != null)
			{
				if (panel_1_ != null) panel_2_.Top = panel_1_.Bottom;
				control_max_width = control_max_width > panel_2_.Width ? control_max_width : panel_2_.Width;
			}
			if (panel_3_ != null)
			{
				if (panel_2_ != null) panel_3_.Top = panel_2_.Bottom;
				control_max_width = control_max_width > panel_3_.Width ? control_max_width : panel_3_.Width;
			}
			if (panel_4_ != null)
			{
				if (panel_3_ != null) panel_4_.Top = panel_3_.Bottom;
				control_max_width = control_max_width > panel_4_.Width ? control_max_width : panel_4_.Width;
			}

			AlignPanel_1(control_max_width);
			AlignPanel_2(control_max_width);
			AlignPanel_3(control_max_width);

			// Panel Main Resize
			PanelMain.Width = control_max_width + 5;
			PanelMain.Height = panel_4_.Bottom + 10;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitTime()
		{
			unit_ = "μs";
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnitDistance()
		{
			unit_ = "mm";
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		Int32 LoadMaterialVelocity()
		{
			Int32 result;

			if ((result = LoadMaterialVelocityFile()) < 0) return -1;
			combobox_material_.Items.Clear();
			foreach (T_MaterialVelocity m in material_velocity_list_)
			{
				combobox_material_.Items.Add(m.material);
			}
			if (combobox_material_.SelectedIndex > 0 && combobox_material_.SelectedIndex < combobox_material_.Items.Count)
				combobox_material_.Text = combobox_material_.Items[combobox_material_.SelectedIndex].ToString();
			else if (combobox_material_.Items.Count > 0)
			{
				combobox_material_.SelectedIndex = 0;
				combobox_material_.Text = combobox_material_.Items[combobox_material_.SelectedIndex].ToString();
			}
			else combobox_material_.Text = "";
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		Int32 LoadMaterialVelocityFile()
		{
			T_MaterialVelocity material_velocity = new T_MaterialVelocity();
			StringBuilder meterial = new StringBuilder();
			StringBuilder velocity_sw = new StringBuilder();
			StringBuilder velocity_lw = new StringBuilder();
			Int32 status;
			string[] read_text;

			if (!File.Exists(material_velocity_file_)) CreateMaterialVelocityFile();

			// Open the file to read from.
			read_text = File.ReadAllLines(material_velocity_file_);
			material_velocity_list_.Clear();
			foreach (string line in read_text)
			{
				status = 0;
				foreach (char chr in line)
				{
					switch (status)
					{
						case 0: // Espacios antes de 'Material'
							if (chr != ' ' && chr != '\t' && chr != '\r' && chr != '\n')
							{
								material_velocity.material = new StringBuilder();
								material_velocity.material.Append(chr);
								status++;
							}
							break;
						case 1: // 'Material'
							if (chr == '\r' || chr == '\n') status = 0;
							else if (chr == ':') status++;
							else material_velocity.material.Append(chr);
							break;
						case 2: // Espacios antes de 'Velocity LW'
							if (chr == '\r' || chr == '\n') status = 0;
							else if (chr != ' ' && chr != 0x09) // distinto de espacio y tabulador
							{
								velocity_lw.Clear();
								velocity_lw.Append(chr);
								status++;
							}
							break;
						case 3: // 'Velocity LW'
							if (chr == '\r' || chr == '\n' || chr == ' ' || chr == '\t') status++;
							else velocity_lw.Append(chr);
							break;
						case 4: // Espacios antes de 'Velocity SW'
							if (chr == '\r' || chr == '\n') status = 0;
							else if (chr != ' ' && chr != 0x09) // distinto de espacio y tabulador
							{
								velocity_sw.Clear();
								velocity_sw.Append(chr);
								status++;
							}
							break;
						case 5: // 'Velocity SW'
							if (chr == '\r' || chr == '\n' || chr == ' ' || chr == '\t') status++;
							else velocity_sw.Append(chr);
							break;
						case 6: // End Of Line
							break;
					}
				}
				if (status > 0)
				{
					if (!Int32.TryParse(velocity_lw.ToString(), NumberStyles.Integer, null, out material_velocity.velocity_lw))
						material_velocity.velocity_lw = -1;
					if (!Int32.TryParse(velocity_sw.ToString(), NumberStyles.Integer, null, out material_velocity.velocity_sw))
						material_velocity.velocity_sw = -1;
					if (material_velocity.velocity_sw != -1 || material_velocity.velocity_lw != -1)
						material_velocity_list_.Add(material_velocity);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		Int32 CreateMaterialVelocityFile()
		{
			List<string> write_text = new List<string>();

			write_text.Add("None:                               6000    3000");
			write_text.Add("Aluminium:                          6320    3130");
			write_text.Add("Bismuth:                            2180    1100");
			write_text.Add("Brass (58):                         4400    2200");
			write_text.Add("Cadmium:                            2780    1500");
			write_text.Add("Cast iron:                          4650    2700");
			write_text.Add("Constantan:                         5240    2640");
			write_text.Add("Copper:                             4700    2260");
			write_text.Add("German silver:                      4760    2160");
			write_text.Add("Gold:                               3240    1200");
			write_text.Add("Stellite:                           7050    4350");
			write_text.Add("Iron (steel):                       5900    3230");
			write_text.Add("Lead:                               2160    700");
			write_text.Add("Magnesium:                          5770    3050");
			write_text.Add("Manganin:                           4660    2350");
			write_text.Add("Mercury:                            1450    -");
			write_text.Add("Nickel:                             5630    2960");
			write_text.Add("Platinum:                           3960    1670");
			write_text.Add("Silver:                             3600    1590");
			write_text.Add("Tin:                                3320    1670");
			write_text.Add("Tungsten:                           5460    2620");
			write_text.Add("Zinc:                               4170    2410");
			write_text.Add("Aluminium oxide:                    10000   6000");
			write_text.Add("Epoxy resin:                        2650    1100");
			write_text.Add("Glass, flint:                       4260    2560");
			write_text.Add("Glass, crown:                       5660    3420");
			write_text.Add("Ice:                                3980    1990");
			write_text.Add("Paraffin wax:                       2200    -");
			write_text.Add("Acrylic resin (Perspex):            2730    1430");
			write_text.Add("Polyamide (nylon, perlon):          2400    1150");
			write_text.Add("Polystyrene:                        2350    1150");
			write_text.Add("Porcelain:                          5900    3600");
			write_text.Add("Quartz glass (silica):              5570    3520");
			write_text.Add("Rubber, soft:                       1480    -");
			write_text.Add("Rubber, vulcanized:                 2300    -");
			write_text.Add("Polytetrafluoroethylene (Teflon):   1350    550");
			write_text.Add("Glycerine:                          1920    -");
			write_text.Add("Methylene iodide:                   980     -");
			write_text.Add("Diesel oil:                         1250    -");
			write_text.Add("Motor car oil (SAE 20 a. 30):       1740    -");
			write_text.Add("Water (20º C):                      1483    -");

			// Create the file.
			File.WriteAllLines(material_velocity_file_, write_text.ToArray(), Encoding.UTF8);
			return 0;
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void MaterialVelocity_ValueChanged(object sender, EventArgs e)
        {
			bool stoped = false;

            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				if (FormMain != null)
				{
					stoped = FormMain.Stoped;
					FormMain.StopPaint();
				}
				UTSCOPE.SetMaterialVelocity(Convert.ToSingle(material_velocity_.Value));
				UpdateValue();
				//if (FormMain != null)
				//{
				//	FormMain.UpdatePaint();
				//	FormMain.StartPaint(stoped);
				//}
				if (FormMain != null)
				{
					//FormMain.UpdatePaintSignal();
					FormMain.StartPaint(stoped, !stoped);
				}
				GUIControlEnabled = true;
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void DynamicRange_ValueChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetLogarithmicDynamicRange(Convert.ToSingle(gui_dynamic_range_.Value));
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PRF_ValueChanged(object sender, EventArgs e)
        {
            if (GUIControlEnabled)
            {
                GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetPRF(Convert.ToSingle(prf_.Value));
				if (form_config_ != null) form_config_.UpdateStatus();
				//prf_.SetValue(Convert.ToDecimal(UTSCOPE.GetPRF()));
				GUIControlEnabled = true;
            }
        }
		// -----------------------------------------------------------------------------
		/**
			1 -> VIDEO, modo de adquisición de la señal en envolvente.
			0 -> RF, modo de adquisición de la señal en radiofrecuencia.
			2 -> Full Rectified.
			3 -> Half Positive Rectified.   
			4 -> Half Negative Rectified.
        */
		// -----------------------------------------------------------------------------
		private void AcqMode_ValueChanged(object sender, EventArgs e)
		{
			RadioButton rb = (RadioButton)sender;
			float max_acq_time = 0, max_acq_distance = 0;
			//bool stoped = FormMain.Stoped;

            if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
    //            if (rb.Name.Contains("radiobutton_sw_hilbert_"))
				//{
				//	if (!UTSCOPE.Acquiring())
				//	{
				//		UTSCOPE.SetLogarithmicRepresentation(true);
				//		if (form_config_ != null)
				//		{
				//			form_config_.UpdateValue();
				//			form_config_.UpdateScanData();
				//		}
				//	}
				//	else
				//	{
    //                    //if (FormMain != null) FormMain.StopPaint();
    //                    UTSCOPE.SetLogarithmicRepresentation(true);
				//		if (form_config_ != null) form_config_.UpdateValue();
				//		if (FormMain != null) FormMain.UpdatePaint();
    //                    //if (FormMain != null) FormMain.StartPaint(stoped, !stoped);
    //                }
    //            }
				//else
				{
					if (!UTSCOPE.Acquiring())
					{
						//if (FormMain != null) FormMain.StopPaint();
						//UTSCOPE.SetLogarithmicRepresentation(false);
						if (rb.Name.Contains("radiobutton_video_"))
						{
							if (!UTSCOPE.CheckAcqModeVIDEO(out max_acq_time, out max_acq_distance))
							{
								MessageBox.Show(String.Format("The acquisition range is too long.\rMaximum acquisition range is {0} mm ({1} us)", max_acq_distance, max_acq_time), "Confirm", MessageBoxButtons.OK);
								UpdateValue();
								GUIControlEnabled = true;
								return;
							}
							UTSCOPE.SetAcqMode(1);
						}
						else if (rb.Name.Contains("radiobutton_fw_")) UTSCOPE.SetAcqMode(2);
						else if (rb.Name.Contains("radiobutton_hwp_")) UTSCOPE.SetAcqMode(3);
						else if (rb.Name.Contains("radiobutton_hwn_")) UTSCOPE.SetAcqMode(4);
                        else if (rb.Name.Contains("radiobutton_sw_hilbert_")) UTSCOPE.SetAcqMode(5);
                        else UTSCOPE.SetAcqMode(0);
						if (form_config_ != null)
						{
							form_config_.UpdateValue();
							form_config_.UpdateScanData();
						}
						if (FormMain != null) FormMain.UpdatePaint();
					}
					else
					{
                        //if (FormMain != null) FormMain.StopPaint();
                        //UTSCOPE.SetLogarithmicRepresentation(false);
						if (rb.Name.Contains("radiobutton_video_"))
						{
							if (!UTSCOPE.CheckAcqModeVIDEO(out max_acq_time, out max_acq_distance))
							{
								MessageBox.Show(String.Format("The acquisition range is too long.\rMaximum acquisition range is {0} mm ({1} us)", max_acq_distance, max_acq_time), "Confirm", MessageBoxButtons.OK);
								UpdateValue();
								GUIControlEnabled = true;
								return;
							}
							UTSCOPE.SetAcqMode(1);
						}
						else if (rb.Name.Contains("radiobutton_fw_")) UTSCOPE.SetAcqMode(2);
						else if (rb.Name.Contains("radiobutton_hwp_")) UTSCOPE.SetAcqMode(3);
						else if (rb.Name.Contains("radiobutton_hwn_")) UTSCOPE.SetAcqMode(4);
                        else if (rb.Name.Contains("radiobutton_sw_hilbert_")) UTSCOPE.SetAcqMode(5);
                        else UTSCOPE.SetAcqMode(0);
						if (form_config_ != null) form_config_.UpdateValue();
						if (FormMain != null) FormMain.UpdatePaint();
                        //if (FormMain != null) FormMain.StartPaint(stoped, !stoped);
                    }
                }
                GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
        */
		// -----------------------------------------------------------------------------
		private void LogarithmicConfig_ValueChanged(object sender, EventArgs e)
		{
			if (GUIControlEnabled && combobox_log_config_.SelectedIndex >= 0)
			{
				GUIControlEnabled = false;
				UTSCOPE.ALOG_SetSmoothing(combobox_log_config_.SelectedIndex);
				//if (Form_LogarithmicCalibration != NULL) Form_LogarithmicCalibration->UpdateInfo();
				UpdateValue();
				if (form_config_ != null) form_config_.UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
	    }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void AmpiflierType_ValueChanged(object sender, EventArgs e)
		{
			RadioButton rb = (RadioButton)sender;

			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (rb.Name.Contains("radiobutton_amplifier_lin_")) UTSCOPE.ALOG_SetEnabled(false);
				else if (rb.Name.Contains("radiobutton_amplifier_log_")) UTSCOPE.ALOG_SetEnabled(true);
				//if (Form_LogarithmicCalibration != NULL) Form_LogarithmicCalibration->UpdateInfo();
				UpdateValue();
				if (form_config_ != null) form_config_.UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void Set_LogarithmicRepresentationEnabled(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
                UTSCOPE.SetLogarithmicRepresentation(checkbox_log_enabled_.Checked);
                if (form_config_ != null) form_config_.UpdateValue();
                if (FormMain != null) FormMain.UpdatePaint();
                if (!UTSCOPE.Acquiring())
                {
                    if (form_config_ != null) form_config_.UpdateScanData();
                }
                
				UpdateValue();
                GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void Set_TriggerLevelEnabled(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetTriggerLevelEnable(checkbox_trigger_level_enabled_.Checked ? 1 : 0);
				UpdateValue();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_TriggerLevel(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				//if (FormMain != null) FormMain.Stop();
				UTSCOPE.SetTriggerLevel(Convert.ToSingle(trigger_level_.Value));
				UpdateValue();
				GUIControlEnabled = true;
			}
		}

		#endregion Event Handlers
	}
}
