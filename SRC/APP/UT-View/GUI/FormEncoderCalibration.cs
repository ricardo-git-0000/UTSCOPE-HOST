using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Windows.Forms;
using UTSCOPE_Wrapper;

namespace UTView.GUI
{
	public partial class FormEncoderCalibration : Form
	{
		#region Data Types

		public struct T_GUIEncoder
		{
			public GroupBox groupbox_encoder_calibration;
			public Label label_length;
			public TextBox textbox_length;
			public Label label_length_unit;
			public Button button_start;
			public Button button_end;
			public GroupBox groupbox_steps_mm;
			public TextBox textbox_steps_mm;
			public Button button_sign;

			public Button button_reset;

			public GroupBox groupbox_steps;
			public TextBox textbox_steps;

			public GroupBox groupbox_index;
			public TextBox textbox_index;

			public Button button_ok;
		}

		#endregion Data Types

		#region Fields

		private bool gui_control_enabled_ = true;

		private T_GUIEncoder[] gui_encoder_;
		private List<StatusStrip> status_bar_ = new List<StatusStrip>();

		#endregion Fields

		#region Properties

		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormEncoderCalibration()
		{
		Int32 i, n_encoders, width = 0, height = 0;
		Size size_tab;
		StatusStrip status_bar;
		ToolStripStatusLabel status_label;

			InitializeComponent();

			tabControl.TabPages.Clear();
			if ((n_encoders = UTSCOPE.RangeEncodersNumber()) < 0) n_encoders = 1;

			gui_encoder_ = new T_GUIEncoder[n_encoders];
			
			for (i = 0; i < n_encoders; i++)
			{
				tabControl.TabPages.Add(new TabPage(String.Format("Encoder {0}", i)));
				size_tab = TabPage_Create(tabControl.TabPages[tabControl.TabPages.Count - 1], ref gui_encoder_[i], i);
				if (size_tab.Width > width) width = size_tab.Width;
				if (size_tab.Height > height) height = size_tab.Height;

				status_bar = new StatusStrip
				{
					Dock = DockStyle.Bottom,
					AutoSize = true,
				};
				status_label = new ToolStripStatusLabel();
				status_label.Text = String.Format("Enc.{0}", i);
				status_label.AutoSize = true;
				status_label.TextAlign = ContentAlignment.MiddleLeft;
				status_label.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
				status_label.ForeColor = Color.Black;
				status_label.BorderSides = ToolStripStatusLabelBorderSides.None;
				status_label.BorderStyle = Border3DStyle.Flat;
				status_bar.Items.AddRange(new ToolStripItem[] {status_label});

				status_label = new ToolStripStatusLabel();
				//status_label.Text = "7895676723647632476327467,67 mm";
				status_label.AutoSize = false;
				status_label.TextAlign = ContentAlignment.MiddleCenter;
				status_label.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
				status_label.ForeColor = Color.Blue;
				status_label.BorderSides = ToolStripStatusLabelBorderSides.All;
				status_label.BorderStyle = Border3DStyle.Sunken;
				status_label.Spring = true;
				status_bar.Items.AddRange(new ToolStripItem[] { status_label });

				this.Controls.Add(status_bar);
				status_bar_.Add(status_bar);
			}

			// Panel Main Resize

			Rectangle screenRectangle = RectangleToScreen(this.ClientRectangle);
			int titleHeight = screenRectangle.Top - this.Top;

			//if (tabControl.Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
			//{
			//	while (statusStrip_DataNumber.Items[3].Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
			//	{
			//		form_size_min_++;
			//		Width = form_size_min_ > form_ut_.Width() + offset_width_ ? form_size_min_ : form_ut_.Width() + offset_width_;
			//	}
			//}

			Int32 n_max_tabs_row = Convert.ToInt32(Math.Ceiling((decimal)tabControl.TabCount / (decimal)tabControl.RowCount));
			width = tabControl.ItemSize.Width * n_max_tabs_row > width ? tabControl.ItemSize.Width * n_max_tabs_row : width;
			height += tabControl.ItemSize.Height * tabControl.RowCount;

			foreach (StatusStrip bar in status_bar_) height += bar.Height;

			Width = width + Padding.Left + Padding.Right + tabControl.Left + 15;
			Height = height + Padding.Top + Padding.Bottom + tabControl.Top + titleHeight + 5;

			width = 0;
			foreach (StatusStrip bar in status_bar_)
			{
				if (width < bar.Items[0].Width) width = bar.Items[0].Width;
			}
			foreach (StatusStrip bar in status_bar_)
			{
				bar.Items[0].AutoSize = false;
				bar.Items[0].Width = width;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue(Int32 id_encoder = -1)
		{
		bool gui_control_enabled = GUIControlEnabled;
		Int32 sign;

			if (id_encoder < 0) id_encoder = tabControl.SelectedIndex;
			if (id_encoder >= 0 && id_encoder < gui_encoder_.Length)
			{
				GUIControlEnabled = false;

				gui_encoder_[id_encoder].textbox_steps_mm.Text = Convert.ToDecimal(UTSCOPE.GetEncoderCalibration(id_encoder)).ToString();
				sign = UTSCOPE.GetEncoderSign(id_encoder);
				gui_encoder_[id_encoder].button_sign.Text = String.Format("Sign\r{0}",sign);
				if (sign == 1) gui_encoder_[id_encoder].button_sign.ImageIndex = 0;
				else gui_encoder_[id_encoder].button_sign.ImageIndex = 1;

				if (gui_control_enabled) GUIControlEnabled = true;
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Size TabPage_Create(TabPage main_control, ref T_GUIEncoder gui, Int32 id_encoder)
		{
			List<float> array_float = new List<float>();
			Size result = new Size(0, 0);
			Int32 max_width;

			// Encoder Calibration
			
			gui.groupbox_encoder_calibration = new GroupBox
			{
				Name = String.Format("groupbox_encoder_calibration_{0}", id_encoder),
				Text = "Encoder Calibration",
				AutoSize = false,
				ForeColor = Color.Brown,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(5, 10),
			};
			main_control.Controls.Add(gui.groupbox_encoder_calibration);

			gui.label_length = new Label
			{
				Name = String.Format("label_length_{0}", id_encoder),
				Text = "Length",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(5, 25)
			};
			gui.groupbox_encoder_calibration.Controls.Add(gui.label_length);

			gui.textbox_length = new TextBox
			{
				Name = String.Format("textbox_length_{0}", id_encoder),
				AutoSize = false,
				TextAlign = HorizontalAlignment.Center,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.label_length.Right + 3, gui.label_length.Top - 6),
				Width = 100,
			};
			gui.textbox_length.KeyPress += new KeyPressEventHandler(UInt32_KeyPress);
			gui.groupbox_encoder_calibration.Controls.Add(gui.textbox_length);

			gui.label_length_unit = new Label
			{
				Name = String.Format("label_length_unit_{0}", id_encoder),
				Text = "mm",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.textbox_length.Right + 3, gui.label_length.Top)
			};
			gui.groupbox_encoder_calibration.Controls.Add(gui.label_length_unit);

			// Start
			gui.button_start = new Button
			{
				Name = String.Format("button_start_{0}", id_encoder),
				Text = "Start",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.label_length.Left, gui.textbox_length.Bottom + 5),
				Width = (gui.label_length_unit.Right - gui.label_length.Left) / 2,
			};
			gui.button_start.Click += new EventHandler(Set_Start);
			gui.groupbox_encoder_calibration.Controls.Add(gui.button_start);

			// End
			gui.button_end = new Button
			{
				Name = String.Format("button_end_{0}", id_encoder),
				Text = "End",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.button_start.Right + 3, gui.button_start.Top),
				Width = gui.button_start.Width,
			};
			gui.button_end.Click += new EventHandler(Set_End);
			gui.groupbox_encoder_calibration.Controls.Add(gui.button_end);

			// Encoder Calibration: steps / mm
			gui.groupbox_steps_mm = new GroupBox
			{
				Name = String.Format("groupbox_steps_mm_{0}", id_encoder),
				Text = "Calibration steps/mm",
				AutoSize = false,
				ForeColor = Color.Brown,				
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.button_start.Left, gui.button_start.Bottom + 5),				
			};
			gui.groupbox_encoder_calibration.Controls.Add(gui.groupbox_steps_mm);

			gui.textbox_steps_mm = new TextBox
			{
				Name = String.Format("textbox_steps_mm_{0}", id_encoder),
				AutoSize = false,
				ForeColor = Color.Black,
				TextAlign = HorizontalAlignment.Center,				
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(5, 23),
				Width = 120,
			};
			gui.textbox_steps_mm.TextChanged += new EventHandler(Set_Calibration);
			gui.textbox_steps_mm.KeyPress += new KeyPressEventHandler(UInt32_KeyPress);
			gui.groupbox_steps_mm.Controls.Add(gui.textbox_steps_mm);

			gui.groupbox_steps_mm.Height = gui.textbox_steps_mm.Bottom + 15;
			gui.groupbox_steps_mm.Width = gui.textbox_steps_mm.Left * 2 + gui.textbox_steps_mm.Width;// gui.button_end.Right - gui.groupbox_steps_mm.Left;
			//gui.textbox_steps_mm.Width = 100;// gui.groupbox_steps_mm.Width - gui.textbox_steps_mm.Left * 2;

			gui.button_sign = new Button
			{
				Name = String.Format("button_sign{0}_", id_encoder),
				Text = "Sign\r-1",
				AutoSize = false,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
				Location = new Point(gui.groupbox_steps_mm.Right + 3, gui.groupbox_steps_mm.Top),
				ImageList = imageList,
				TextAlign = ContentAlignment.TopCenter,
				ImageAlign = ContentAlignment.BottomCenter,
				ImageIndex = 0,
				Height = gui.groupbox_steps_mm.Height,
			};
			gui.button_sign.Click += new EventHandler(Set_EncoderSign);
			gui.groupbox_encoder_calibration.Controls.Add(gui.button_sign);

			//gui.button_sign.Width = gui.groupbox_steps_mm.Width - gui.groupbox_steps_mm.Right;
			//gui.button_sign.Location = new Point(gui.textbox_steps_mm.Right + 3, 3);
			//gui.button_sign.Height = gui.textbox_steps_mm.Bottom;

			max_width = 0;
			max_width = max_width > gui.label_length.Right ? max_width : gui.label_length.Right;
			max_width = max_width > gui.textbox_length.Right ? max_width : gui.textbox_length.Right;
			max_width = max_width > gui.label_length_unit.Right ? max_width : gui.label_length_unit.Right;
			max_width = max_width > gui.button_start.Right ? max_width : gui.button_start.Right;
			max_width = max_width > gui.button_end.Right ? max_width : gui.button_end.Right;

			gui.groupbox_encoder_calibration.Height = gui.groupbox_steps_mm.Bottom + 5;
			gui.groupbox_encoder_calibration.Width = max_width + 5;

			gui.button_sign.Width = max_width - gui.button_sign.Left;

			// Encoder Steps
			gui.groupbox_steps = new GroupBox
			{
				Name = String.Format("groupbox_steps_{0}", id_encoder),
				Text = "Encoder Steps",
				AutoSize = false,
				ForeColor = Color.DarkCyan,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.groupbox_encoder_calibration.Left, gui.groupbox_encoder_calibration.Bottom + 5),
			};
			main_control.Controls.Add(gui.groupbox_steps);

			gui.textbox_steps = new TextBox
			{
				Name = String.Format("textbox_steps_{0}", id_encoder),
				AutoSize = false,
				ForeColor = Color.Blue,
				BackColor = SystemColors.GradientInactiveCaption,
				ReadOnly = true,
				TextAlign = HorizontalAlignment.Center,
				Font = new Font("Microsoft Sans Serif", 10, FontStyle.Bold),
				Location = new Point(5, 20),
				Text = "3544",
			};
			gui.groupbox_steps.Controls.Add(gui.textbox_steps);

			gui.groupbox_steps.Height = gui.textbox_steps.Bottom + 10;
			gui.groupbox_steps.Width = gui.groupbox_encoder_calibration.Width;
			gui.textbox_steps.Width = gui.groupbox_steps.Width - gui.textbox_steps.Left * 2;

			// Encoder Index
			gui.groupbox_index = new GroupBox
			{
				Name = String.Format("groupbox_index_{0}", id_encoder),
				Text = "Encoder Index",
				AutoSize = false,
				ForeColor = Color.DarkCyan,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.groupbox_steps.Left, gui.groupbox_steps.Bottom + 5),
			};
			main_control.Controls.Add(gui.groupbox_index);

			gui.textbox_index = new TextBox
			{
				Name = String.Format("textbox_index_{0}", id_encoder),
				AutoSize = false,
				ForeColor = Color.Blue,
				BackColor = SystemColors.GradientInactiveCaption,
				ReadOnly = true,
				TextAlign = HorizontalAlignment.Center,
				Font = new Font("Microsoft Sans Serif", 10, FontStyle.Bold),
				Location = new Point(5, 20),
				Text = "3123432154"
			};
			gui.groupbox_index.Controls.Add(gui.textbox_index);

			gui.groupbox_index.Height = gui.textbox_index.Bottom + 10;
			gui.groupbox_index.Width = gui.groupbox_steps.Width;
			gui.textbox_index.Width = gui.groupbox_index.Width - gui.textbox_index.Left * 2;

			// Reset
			gui.button_reset = new Button
			{
				Name = String.Format("button_reset_{0}", id_encoder),
				Text = "Reset",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.groupbox_index.Left, gui.groupbox_index.Bottom + 5),
				Width = gui.groupbox_index.Width,
			};
			gui.button_reset.Click += new EventHandler(Reset);
			main_control.Controls.Add(gui.button_reset);

			// OK
			gui.button_ok = new Button
			{
				Name = String.Format("button_ok_{0}", id_encoder),
				Text = "OK",
				AutoSize = true,
				ForeColor = Color.Black,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Location = new Point(gui.button_reset.Left, gui.button_reset.Bottom + 5),
				Width = gui.button_reset.Width,
			};
			gui.button_ok.Click += new EventHandler(Ok);
			main_control.Controls.Add(gui.button_ok);

			// Panel Main Resize
			result.Width = gui.button_ok.Right + 15;
			result.Height = gui.button_ok.Bottom + 15;

			UpdateValue(id_encoder);

			return result;
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void UInt32_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (	(e.KeyChar < '0' || e.KeyChar > '9') &&
					e.KeyChar != (char)0x8 && 
					e.KeyChar != (char)0x2E &&
					e.KeyChar != (char)0x0D &&
					e.KeyChar != (char)0x1B)
				e.KeyChar = (char)0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormEncoderCalibration_Shown(object sender, EventArgs e)
		{
			timer.Enabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormEncoderCalibration_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();			
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void FormEncoderCalibration_FormClosing(object sender, FormClosingEventArgs e)
		{
			timer.Enabled = false;
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.			
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Ok(object sender, EventArgs e)
		{
			Close();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_Calibration(object sender, EventArgs e)
		{
		Int32 data = 1, id_encoder = tabControl.SelectedIndex;

			if (id_encoder < 0) id_encoder = 0;
			if (id_encoder < gui_encoder_.Length)
			{
				if (Int32.TryParse(gui_encoder_[id_encoder].textbox_steps_mm.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out data))
					UTSCOPE.SetEncoderCalibration(data, id_encoder);
			}			
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_EncoderSign(object sender, EventArgs e)
		{
		Int32 id_encoder = tabControl.SelectedIndex;

			if (id_encoder < 0) id_encoder = 0;
			UTSCOPE.SetEncoderSign(id_encoder);
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Reset(object sender, EventArgs e)
		{
			Int32 id_encoder = tabControl.SelectedIndex;

			if (id_encoder < 0) id_encoder = 0;
			UTSCOPE.SetEncoderZero(id_encoder);
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_Start(object sender, EventArgs e)
		{
			Int32 length = 0, id_encoder = tabControl.SelectedIndex;

			if (id_encoder < 0) id_encoder = 0;
			if (id_encoder >= 0 && id_encoder < gui_encoder_.Length)

			if (gui_encoder_[id_encoder].textbox_length.Text == "")
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			if (!Int32.TryParse(gui_encoder_[id_encoder].textbox_length.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out length))
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			if (length <= 0)
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			gui_encoder_[id_encoder].button_end.Enabled = true;
			gui_encoder_[id_encoder].button_start.Enabled = false;
			UTSCOPE.SetEncoderZero(id_encoder);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Set_End(object sender, EventArgs e)
		{
			Int32 encoder_value = 0, length = 0;
			Int32 id_encoder = tabControl.SelectedIndex;

			if (id_encoder < 0) id_encoder = 0;
			if (id_encoder >= 0 && id_encoder < gui_encoder_.Length)
			if (gui_encoder_[id_encoder].textbox_length.Text == "")
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			if (!Int32.TryParse(gui_encoder_[id_encoder].textbox_length.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out length))
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			if (length <= 0)
			{
				MessageBox.Show("Fail 'Scanning Length' Parameter", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			if (UTSCOPE.RDEncoderValue(ref encoder_value, id_encoder) < 0)
			{
				MessageBox.Show("Fail reading encoder value", "Calibration Encoder Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			UTSCOPE.SetEncoderCalibration((int)Math.Round(Math.Abs((float)encoder_value / length)), id_encoder);
			gui_encoder_[id_encoder].textbox_steps_mm.Text = Convert.ToDecimal(UTSCOPE.GetEncoderCalibration(id_encoder)).ToString();
			gui_encoder_[id_encoder].button_end.Enabled = false;
			gui_encoder_[id_encoder].button_start.Enabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void timer_Tick(object sender, EventArgs e)
		{
		Int32 result, step_mm, encoder_steps_0 = 0, encoder_steps_1 = 0, id_encoder = tabControl.SelectedIndex;
		UInt32 encoder_index = 0;

			if (id_encoder < 0) id_encoder = 0;
			if (id_encoder < gui_encoder_.Length)
			{
				if (UTSCOPE.Acquiring() && UTSCOPE.GetTriggerSource() == 0)
				{
					//encoder_position = UTSCOPE.GetLastEncoderPosition(id_encoder, 0);
					encoder_steps_0 = UTSCOPE.GetLastEncoderSteps(0, 0);
					encoder_steps_1 = UTSCOPE.GetLastEncoderSteps(1, 0);
					encoder_index = UTSCOPE.GetLastEncoderIndex(id_encoder, 0);
				}
				else
				{
					UTSCOPE.RDEncoderValue(ref encoder_steps_0, id_encoder);
					UTSCOPE.RDEncoderValue(ref encoder_steps_1, id_encoder);
					UTSCOPE.RDEncoderIndex(ref encoder_index, id_encoder);
				}
				gui_encoder_[id_encoder].textbox_steps.Text = id_encoder == 0 ? String.Format("{0}", encoder_steps_0) : String.Format("{0}", encoder_steps_1);
				gui_encoder_[id_encoder].textbox_index.Text = String.Format("{0}", encoder_index);
			}
			if ((step_mm = UTSCOPE.GetEncoderCalibration(0)) > 0)
				status_bar_[0].Items[1].Text = String.Format("{0:0.##} mm", (float)encoder_steps_0 / (float)(step_mm - 5));
			if ((step_mm = UTSCOPE.GetEncoderCalibration(1)) > 0)
				status_bar_[1].Items[1].Text = String.Format("{0:0.##} mm", (float)encoder_steps_1 / (float)step_mm);
		}

        #endregion Event Handlers

        private void FormEncoderCalibration_VisibleChanged(object sender, EventArgs e)
        {
			timer.Enabled = Visible;
		}
    }
}
