using UTView.TOOLS;
using UTSCOPE_Wrapper;
using System;
using System.Drawing;
using System.Windows.Forms;

namespace UTView.GUI
{
    public partial class FormUTConfig_1 : Form
    {
		#region Fields

		private Font font_tgc_enabled_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_unit_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_ch_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);

		private Color color_unit_ = Color.CadetBlue;
		private Color color_ch_ = Color.Blue;
		private Panel panel_unit_ = null;
		private RadioButton radiobutton_mm_ = null;
		private RadioButton radiobutton_us_ = null;
		private Panel panel_ch_ = null;
		private ComboBox combobox_ch_ = null;
		//private Panel panel_button_ch_ = null;
		private Button button_vch_name_ = null;
		private Button button_prev_ = null;
		private Button button_next_ = null;

		private Panel panel_1_ = null;
		private Panel panel_2_ = null;
		private Utils utils_ = new Utils();

		private FormMain form_main_ = null;
		private FormUTConfig_1_Pulser form_ut_config_pulser_ = null;
        private FormUTConfig_1_Acquisition form_ut_config_acquisition_ = null;
		private FormUTConfig_1_Gate form_ut_config_gate_ = null;
		private FormUTConfig_1_Range form_ut_config_range_ = null;
		private Int32 form_size_min_ = 400;//320;
		private Int32 offset_header_form_ = 20;
		private Int32 offset_footer_form_ = 25;//45;
		private Int32 offset_width_ = 21;
		private Panel panel_Top;
		private GroupBox groupBox_UTConfig;
		private StatusStrip statusStrip_MemorySize;
		private ToolStripStatusLabel toolStripStatusLabel_NAcquisitions;
		private StatusStrip statusStrip_DataNumber;
		private ToolStripStatusLabel toolStripStatusLabel1;
		private ToolStripStatusLabel toolStripStatusLabel2;
		private ToolStripStatusLabel toolStripStatusLabel3;
		private ToolStripStatusLabel toolStripStatusLabel4;
		private Panel panel_TabControl;
		private TabControl tabControl;
		private TabPage tabPage_Pulser;
		private TabPage tabPage_Acquisition;
		private TabPage tabPage_Gate;
		private bool gui_control_enabled_ = true;

		#endregion Fields

		#region Properties

		public FormUTConfig_1_Gate FormUTConfig_SWGate { get => form_ut_config_gate_; }
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }
		public FormMain FormMain { get => form_main_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig_1(FormMain form_main)
        {
		XMLConfiguration xml;
		Int32 data_int, tab_width;
		Int32 n_label;

			GUIControlEnabled = false;
			InitializeComponent();
			form_main_ = form_main;

			if (FormMain != null) xml = new XMLConfiguration(FormMain.XMLFile_APP);

			n_label = statusStrip_DataNumber.Items.Count;
			form_size_min_ = statusStrip_DataNumber.Items[n_label - 1].Bounds.X + statusStrip_DataNumber.Items[n_label - 1].Bounds.Width;

			tab_width = 0;
			foreach (TabPage item in tabControl.TabPages)
				tab_width += Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Width) + tabControl.Padding.X * 2;

			Width = form_size_min_ = form_size_min_ < tab_width ? tab_width : form_size_min_;

			CreatePanel_2();
			CreatePanel_1();
			ResizeControls();

			form_ut_config_range_ = new FormUTConfig_1_Range(groupBox_UTConfig.Controls, groupBox_UTConfig.DisplayRectangle, this, FormMain);
			form_ut_config_pulser_ = new FormUTConfig_1_Pulser(tabPage_Pulser.Controls, tabPage_Pulser.DisplayRectangle, this, FormMain);
			form_ut_config_acquisition_ = new FormUTConfig_1_Acquisition(tabPage_Acquisition.Controls, tabPage_Acquisition.DisplayRectangle, this, FormMain);
			form_ut_config_gate_ = new FormUTConfig_1_Gate(tabPage_Gate.Controls, tabPage_Gate.DisplayRectangle, this, FormMain);

			xml = new XMLConfiguration(FormMain.XMLFile_APP);

			// TAB Index
			if (xml.GetControl_FormConfig(Constants.gui_TAB_ACTIVE, out data_int))
				tabControl.SelectedIndex = data_int;

			panel_Top.Height = form_ut_config_range_.Height();

			tabControl_SelectedIndexChanged();
			UpdateVirtualChannels();
			if (form_ut_config_range_ != null) form_ut_config_range_.ResizeForm();

			GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateStatus()
		{
		Int32 n_samples, n_acq, n_ascan;
		float mem_size;
		String mem_unit;

			n_ascan = UTSCOPE.GetScanLinesTrigger();
			n_samples = UTSCOPE.GetAScanDataNumber();

			statusStrip_DataNumber.Items[2].Text = n_ascan + " A-Scan signals";
			statusStrip_DataNumber.Items[3].Text = n_samples + " Samples";
			mem_size = n_ascan * n_samples * 2;
			if (mem_size > 1000000000)
			{
				statusStrip_MemorySize.Items[0].ForeColor = Color.Red;
				statusStrip_MemorySize.Items[0].Font = new Font(statusStrip_MemorySize.Items[0].Font.Name, 10, FontStyle.Bold);
			}
			else
			{
				statusStrip_MemorySize.Items[0].ForeColor = SystemColors.ControlText;
				statusStrip_MemorySize.Items[0].Font = new Font(statusStrip_MemorySize.Items[0].Font.Name, 9, FontStyle.Regular);
			}
			if (mem_size > 1000000)
			{
				mem_size /= 1000000;
				mem_unit = "MB";
			}
			else if (mem_size > 1000)
			{
				mem_size /= 1000;
				mem_unit = "KB";
			}
			else mem_unit = "Bytes";
			statusStrip_MemorySize.Items[0].Text = String.Format("Memory Size: {0:0.0} {1}", mem_size, mem_unit);
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannels()
		{
			int id_tx, id_rx, i, width, data_int, vert_scroll, item_index = combobox_ch_.SelectedIndex;
			int n_vch = UTSCOPE.GetVirtualChannelsNumber();
			String str, name;

			combobox_ch_.Items.Clear();
			for (i = 0; i < n_vch; i++)
			{
				id_tx = UTSCOPE.GetTXVirtualChannel(i);
				id_rx = UTSCOPE.GetRXVirtualChannel(i);
				if (id_rx >= 0 && id_tx >= 0) name = String.Format("VCH {0} [T{1} - R{2}]:", i, id_tx, id_rx);
				else
				{
					if (id_rx >= 0) name = String.Format("VCH {0} [T(Null) - R{1}]:", i, id_rx);
					else if (id_tx >= 0) name = String.Format("VCH {0} [T{1} - R(Null)]:", i, id_tx);
					else name = String.Format("VCH {0} [T(Null) - R(Null)]:", i);
				}
				if ((str = UTSCOPE.GetVirtualChannelName(i)) != "") name += ": " + str;
				combobox_ch_.Items.Add(name);
			}
			vert_scroll = combobox_ch_.Items.Count > combobox_ch_.MaxDropDownItems ? SystemInformation.VerticalScrollBarWidth : 0;
			width = 0;
			foreach (string item in combobox_ch_.Items)
			{
				data_int = (int)TextRenderer.MeasureText(combobox_ch_.GetItemText(item), combobox_ch_.Font).Width + vert_scroll;
				width = data_int < width ? width : data_int;
			}
			combobox_ch_.Width = width + SystemInformation.VerticalScrollBarWidth;
			combobox_ch_.Width = combobox_ch_.Width > button_vch_name_.Left - panel_unit_.Right ? combobox_ch_.Width : button_vch_name_.Left - panel_unit_.Right;

			if (item_index < 0) combobox_ch_.SelectedIndex = 0;
			else if (item_index < combobox_ch_.Items.Count) combobox_ch_.SelectedIndex = item_index;
			else if (combobox_ch_.Items.Count > 0) combobox_ch_.SelectedIndex = 0;

			SelectedIndexChanged();

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLConfiguration xml)
		{
			if (form_ut_config_range_ != null) form_ut_config_range_.UpdateXML(ref xml);
			if (form_ut_config_pulser_ != null) form_ut_config_pulser_.UpdateXML(ref xml);
			if (form_ut_config_acquisition_ != null) form_ut_config_acquisition_.UpdateXML(ref xml);
			if (form_ut_config_gate_ != null) form_ut_config_gate_.UpdateXML(ref xml);
			if (xml != null)
			{
				xml.Set_FormConfig(Constants.gui_TAB_ACTIVE, tabControl.SelectedIndex);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void FormResize()
		{
			Int32 width = 0, height = 0, page_control_header_height;
			bool gui_control_enabled = GUIControlEnabled;

			if (!GUIControlEnabled) return;

			GUIControlEnabled = false;

			page_control_header_height = Convert.ToInt32((float)tabControl.ItemSize.Width * (float)tabControl.TabCount / (float)Width + (float)0.5) * tabControl.ItemSize.Height;

			if (tabControl.SelectedTab.Name == tabPage_Acquisition.Name)
			{
				width = form_ut_config_acquisition_.Width();
				height = form_ut_config_acquisition_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_Gate.Name)
			{
				width = form_ut_config_gate_.Width();
				height = form_ut_config_gate_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_Pulser.Name)
			{
				width = form_ut_config_pulser_.Width();
				height = form_ut_config_pulser_.Height();
			}
			else return;

			MinimumSize = new Size(0, 0);
			MaximumSize = new Size(0, 0);

			width += offset_width_;
			height += (page_control_header_height + panel_TabControl.Location.Y + statusStrip_DataNumber.Height + statusStrip_MemorySize.Height + offset_footer_form_ + offset_header_form_);

			if (height > 0) Height = height;

			Width = form_size_min_ > width ? form_size_min_ : width;

			if (statusStrip_DataNumber.Items[3].Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
			{
				while (statusStrip_DataNumber.Items[3].Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
				{
					form_size_min_++;
					Width = form_size_min_ > form_ut_config_range_.Width() + offset_width_ ? form_size_min_ : form_ut_config_range_.Width() + offset_width_;
				}
			}

			MinimumSize = new Size(Width, Height);
			MaximumSize = new Size(Width, Height);

			form_ut_config_range_.ResizeControlMain(groupBox_UTConfig.DisplayRectangle);
			if (form_ut_config_acquisition_ != null && tabControl.SelectedTab.Name == tabPage_Acquisition.Name) form_ut_config_acquisition_.ResizeForm();
			else if (form_ut_config_pulser_ != null && tabControl.SelectedTab.Name == tabPage_Pulser.Name) form_ut_config_pulser_.ResizeForm();
			else if (form_ut_config_gate_ != null && tabControl.SelectedTab.Name == tabPage_Gate.Name) form_ut_config_gate_.ResizeForm();

			if (gui_control_enabled) GUIControlEnabled = true;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		private Rectangle CreatePanel_1()
		{
			panel_1_ = new Panel { Name = "panel_1_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, Dock = DockStyle.Top, };// BorderStyle = BorderStyle.FixedSingle};
			this.Controls.Add(panel_1_);

			// Unit
			panel_unit_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_unit_",
				//BackColor = Color.Red,
				BorderStyle = BorderStyle.Fixed3D,
				//Height = group_box_.Height - panel_value_up_ - panel_value_down_,
				Size = new Size(100, 22),
				Location = new Point(2, 2),
				TabIndex = 0,
				TabStop = false
			};
			panel_1_.Controls.Add(panel_unit_);

			radiobutton_mm_ = new RadioButton
			{
				Name = "radiobutton_mm_",
				Text = "mm",
				AutoSize = true,
				ForeColor = color_unit_,
				Font = font_unit_,
				Location = new Point(3, 0)
			};
			radiobutton_mm_.Click += new EventHandler(Unit_Changed);
			panel_unit_.Controls.Add(radiobutton_mm_);

			radiobutton_us_ = new RadioButton
			{
				Name = "radiobutton_us_",
				Text = "us",
				AutoSize = true,
				ForeColor = color_unit_,
				Font = font_unit_,
				Location = new Point(radiobutton_mm_.Right + 3, radiobutton_mm_.Top)
			};
			radiobutton_us_.Click += new EventHandler(Unit_Changed);
			panel_unit_.Controls.Add(radiobutton_us_);
			//panel_unit_.Width = radiobutton_us_.Right + 5;

			// Select Previuos Channel
			button_vch_name_ = new Button
			{
				Name = "button_vch_name_",
				Text = "Name",
				Dock = DockStyle.Right,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				//Width = button_prev_.Width,
			};
			button_vch_name_.Click += new EventHandler(button_vch_name_Click);
			panel_1_.Controls.Add(button_vch_name_);
			//button_prev_.Width = panel_unit_.Right;
			//button_next_.Width = button_prev_.Width;

			// Panel Top 1
			panel_ch_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_ch_",
				//BackColor = Color.Aqua,
				BorderStyle = BorderStyle.None,
				//Height = 25,
				//Location = new Point(panel_value_left_, panel_value_up_),
				TabIndex = 0,
				//Margin = new Padding(30, 0, 30, 0),
				TabStop = false
			};
			panel_1_.Controls.Add(panel_ch_);

			// Select Channel List
			combobox_ch_ = new ComboBox
			{
				//Dock = DockStyle.Right,
				Name = "combobox_ch_",
				//Location = new Point(tgc_attn_.Right + 3, tgc_attn_.Top),
				Location = new Point(0, 0),//panel_unit_.Right + 3, panel_unit_.Top + 1),
										   //Text = "Hola",
				Font = font_ch_,
				ForeColor = color_ch_,
				FlatStyle = FlatStyle.Standard,
				DropDownStyle = ComboBoxStyle.DropDownList,
				Dock = DockStyle.Fill,
				TabIndex = 0,
				Text = "CHANNEL 0",
				TabStop = false
			};
			combobox_ch_.Items.Add("Virtual Channel 0");
			combobox_ch_.SelectedIndexChanged += new EventHandler(combobox_ch_SelectedIndexChanged);
			panel_ch_.Controls.Add(combobox_ch_);

			return ResizePanel_1();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_1()
		{
			panel_ch_.Height = combobox_ch_.Height;
			panel_ch_.Top = 2;
			panel_unit_.Height = radiobutton_mm_.Height > radiobutton_us_.Height ? radiobutton_mm_.Height : radiobutton_us_.Height;
			panel_unit_.Height += 4;
			panel_1_.Height = panel_unit_.Bottom > panel_ch_.Bottom ? panel_unit_.Bottom : panel_ch_.Bottom;
			button_vch_name_.Height = panel_1_.Height;
			panel_1_.Height += 1;
			panel_ch_.Left = panel_unit_.Right + 1;
			panel_ch_.Width = button_vch_name_.Left - 7 - panel_ch_.Left;

			return new Rectangle(panel_1_.Location, panel_1_.Size);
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
			panel_2_ = new Panel { Name = "panel_2_" + TOOLS.Constants.gui_ALIGN_HORIZONTAL, Dock = DockStyle.Top, };// BorderStyle = BorderStyle.FixedSingle};
			this.Controls.Add(panel_2_);

			// Select Previuos Channel
			button_prev_ = new Button
			{
				Name = "button_prev_",
				Text = "<< Prev",
				Dock = DockStyle.Left,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Width = 60,
			};
			button_prev_.Click += new EventHandler(button_prev_Click);
			panel_2_.Controls.Add(button_prev_);

			// Select Previuos Channel
			button_next_ = new Button
			{
				Name = "button_next_",
				Text = "Next >>",
				Dock = DockStyle.Right,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
				Width = button_prev_.Width,
			};
			button_next_.Click += new EventHandler(button_next_Click);
			panel_2_.Controls.Add(button_next_);

			return ResizePanel_2();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Rectangle ResizePanel_2()
		{
			panel_2_.Height = 35;
			return new Rectangle(panel_2_.Location, panel_2_.Size);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AlignPanel_2(Int32 panel_width)
		{
			if (panel_2_ != null) panel_2_.Width = panel_width;
			if (panel_2_ != null) utils_.AlignHorizontalCenterControls(panel_2_);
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

			if (panel_1_ != null) control_max_width = panel_1_.Width;
			if (panel_2_ != null)
			{
				if (panel_1_ != null) panel_2_.Top = panel_1_.Bottom;
				control_max_width = control_max_width > panel_2_.Width ? control_max_width : panel_2_.Width;
			}

			AlignPanel_1(control_max_width);
			AlignPanel_2(control_max_width);

			control_max_width = button_prev_.Width;
			control_max_width = control_max_width > button_next_.Width ? control_max_width : button_next_.Width;
			control_max_width = control_max_width > button_vch_name_.Width ? control_max_width : button_vch_name_.Width;
			if (control_max_width > panel_unit_.Width)
			{
				panel_unit_.Width = control_max_width;
				control_max_width += 4;
			}
			else control_max_width = panel_unit_.Width + 4;
			button_prev_.Width = control_max_width;
			button_next_.Width = control_max_width;
			button_vch_name_.Width = control_max_width;

			panel_ch_.Left = button_prev_.Width + 1;
			panel_ch_.Width = button_vch_name_.Left - 7 - panel_ch_.Left;
		}
		// -----------------------------------------------------------------------------
		/**
		 
*/
		// -----------------------------------------------------------------------------
		private void FormConfig_Shown(object sender, EventArgs e)
		{
			tabControl_SelectedIndexChanged(sender, e);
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
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void tabControl_SelectedIndexChanged(object sender=null, EventArgs e=null)
		{
			FormResize();

		//Int32 width = 0, height = 0, page_control_header_height;

		//	page_control_header_height = Convert.ToInt32((float)tabControl.ItemSize.Width * (float)tabControl.TabCount / (float)Width + (float)0.5) * tabControl.ItemSize.Height;

		//	if (tabControl.SelectedTab.Name == tabPage_Acquisition.Name)
		//	{
		//		width = form_ut_config_acquisition_.Width();
		//		height = form_ut_config_acquisition_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_UTProbe.Name)
		//	{
		//		width = form_ut_config_probe_.Width();
		//		height = form_ut_config_probe_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_DSP.Name)
		//	{
		//		width = form_ut_config_dsp_.Width();
		//		height = form_ut_config_dsp_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_HWGate.Name)
		//	{
		//		width = form_ut_config_hw_gate_.Width();
		//		height = form_ut_config_hw_gate_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_SWGate.Name)
		//	{
		//		width = form_ut_config_sw_gate_.Width();
		//		height = form_ut_config_sw_gate_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_Pulser.Name)
		//	{
		//		width = form_ut_config_pulser_.Width();
		//		height = form_ut_config_pulser_.Height();
		//	}
		//	else if (tabControl.SelectedTab.Name == tabPage_TGC.Name)
		//	{
		//		width = form_ut_config_tgc_.Width();
		//		height = form_ut_config_tgc_.Height();
		//	}
		//	width += offset_width_;
		//	height += (page_control_header_height + panel_TabControl.Location.Y + statusStrip_DataNumber.Height + statusStrip_MemorySize.Height + offset_footer_form_ + offset_header_form_);

		//	//if (width > form_size_min_) Width = width;
		//	//else Width = form_size_min_;
		//	if (height > 0) Height = height;

		//	Width = form_size_min_ > width ? form_size_min_ : width;

		//	if (statusStrip_DataNumber.Items[3].Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
		//	{
		//		while (statusStrip_DataNumber.Items[3].Bounds.X + statusStrip_DataNumber.Items[3].Bounds.Width > Width)
		//		{
		//			form_size_min_++;
		//			Width = form_size_min_ > form_ut_config_range_.Width() + offset_width_ ? form_size_min_ : form_ut_config_range_.Width() + offset_width_;
		//		}
		//	}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			bool gui_control_enabled = GUIControlEnabled;

			if (form_ut_config_range_ != null) form_ut_config_range_.UpdateValue();
			if (form_ut_config_pulser_ != null) form_ut_config_pulser_.UpdateValue();
			if (form_ut_config_acquisition_ != null) form_ut_config_acquisition_.UpdateValue();
			if (form_ut_config_gate_ != null) form_ut_config_gate_.UpdateValue();

			GUIControlEnabled = false;

			UpdateStatus();

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void SelectedIndexChanged()
		{
			int id_tx, id_rx, id_vch = combobox_ch_.SelectedIndex;

			if (id_vch < 0) id_vch = 0;
			id_tx = UTSCOPE.GetTXVirtualChannel(id_vch);
			id_rx = UTSCOPE.GetRXVirtualChannel(id_vch);

			UTSCOPE.SetSelectedVirtualChannel(id_vch);
			UpdateValue();
			UpdateStatus();
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Unit_Changed(object sender, EventArgs e)
		{
			if (GUIControlEnabled)
			{
				GUIControlEnabled = false;
				if (FormMain != null) FormMain.Stop();
				//UTSCOPE.SetFullMatrixCapture();
				//if (UTSCOPE.SetFullMatrixCapture() == 0)
				//	MessageBox.Show("Full Matrix Capture Loaded Succesfully", "Loading Full Matrix Capture...", MessageBoxButtons.OK, MessageBoxIcon.Information);
				UpdateValue();
				if (FormMain != null) FormMain.UpdatePaint();
				GUIControlEnabled = true;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void combobox_ch_SelectedIndexChanged(object sender, EventArgs e)
		{
			SelectedIndexChanged();

			//ComboBox combobox = (ComboBox)sender;
			//int id_tx, id_rx, id_vch = combobox.SelectedIndex;

			////if (recursive_call_) return;
			////recursive_call_ = true;
			//if (id_vch < 0) id_vch = 0;
			//id_tx = UTSCOPE.GetTXVirtualChannel(id_vch);
			//id_rx = UTSCOPE.GetRXVirtualChannel(id_vch);
			//if (id_rx >=0 && id_tx >= 0) label_ch_.Text = String.Format("T{0} - R{1}", id_tx, id_rx);
			//else if (id_rx >= 0) label_ch_.Text = String.Format("R{0}", id_rx);
			//else if (id_tx >= 0) label_ch_.Text = String.Format("T{0}", id_tx);
			//else String.Format("T(Null) - R(Null)");

 		//	UTSCOPE.SetSelectedVirtualChannel(id_vch);
			//UpdateValue();
			//UpdateStatus();
			////recursive_call_ = false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_prev_Click(object sender, EventArgs e)
		{
			if (combobox_ch_.SelectedIndex == combobox_ch_.Items.Count - 1) combobox_ch_.SelectedIndex = 0;
			else combobox_ch_.SelectedIndex++;
			SelectedIndexChanged();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_next_Click(object sender, EventArgs e)
		{
			if (combobox_ch_.SelectedIndex == 0) combobox_ch_.SelectedIndex = combobox_ch_.Items.Count - 1;
			else combobox_ch_.SelectedIndex--;
			SelectedIndexChanged();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_vch_name_Click(object sender, EventArgs e)
		{
			combobox_ch_.DropDownStyle = ComboBoxStyle.Simple;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_copy_ch_Click(object sender, EventArgs e)
		{
			int ch = combobox_ch_.SelectedIndex;
			bool acquiring = UTSCOPE.Acquiring();

			if (acquiring && form_main_ != null) form_main_.Stop();
			if (ch < 0) ch = 0;
			UTSCOPE.CopyChannel(ch);
			UpdateVirtualChannels();

			//Form_TOFD->UpdateVirtualChannel();
			//for (int g = 0; g < SYS->InfoHWGatesNumber(); g++)
			//	Form_TOFD->ImageHWGateConfig(g);
			//Form_TOFD->ImageSWGateConfig(ch);
			//Form_TOFD->ImageGateConfig();

			//Form_SelectChannels->InitSelectChannels();
			if (acquiring && form_main_ != null) form_main_.Start();
		}

		#endregion Event Handlers

		private void panel1_Paint(object sender, PaintEventArgs e)
		{

		}

		private void panel1_Paint_1(object sender, PaintEventArgs e)
		{

		}

		private void InitializeComponent()
		{
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormUTConfig_1));
			this.panel_Top = new System.Windows.Forms.Panel();
			this.groupBox_UTConfig = new System.Windows.Forms.GroupBox();
			this.statusStrip_MemorySize = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel_NAcquisitions = new System.Windows.Forms.ToolStripStatusLabel();
			this.statusStrip_DataNumber = new System.Windows.Forms.StatusStrip();
			this.toolStripStatusLabel1 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel2 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel3 = new System.Windows.Forms.ToolStripStatusLabel();
			this.toolStripStatusLabel4 = new System.Windows.Forms.ToolStripStatusLabel();
			this.panel_TabControl = new System.Windows.Forms.Panel();
			this.tabControl = new System.Windows.Forms.TabControl();
			this.tabPage_Acquisition = new System.Windows.Forms.TabPage();
			this.tabPage_Pulser = new System.Windows.Forms.TabPage();
			this.tabPage_Gate = new System.Windows.Forms.TabPage();
			this.panel_Top.SuspendLayout();
			this.statusStrip_MemorySize.SuspendLayout();
			this.statusStrip_DataNumber.SuspendLayout();
			this.panel_TabControl.SuspendLayout();
			this.tabControl.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel_Top
			// 
			this.panel_Top.Controls.Add(this.groupBox_UTConfig);
			this.panel_Top.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel_Top.Location = new System.Drawing.Point(0, 0);
			this.panel_Top.Name = "panel_Top";
			this.panel_Top.Size = new System.Drawing.Size(636, 180);
			this.panel_Top.TabIndex = 2;
			// 
			// groupBox_UTConfig
			// 
			this.groupBox_UTConfig.Dock = System.Windows.Forms.DockStyle.Top;
			this.groupBox_UTConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_UTConfig.Location = new System.Drawing.Point(0, 0);
			this.groupBox_UTConfig.Name = "groupBox_UTConfig";
			this.groupBox_UTConfig.Padding = new System.Windows.Forms.Padding(0);
			this.groupBox_UTConfig.Size = new System.Drawing.Size(636, 174);
			this.groupBox_UTConfig.TabIndex = 3;
			this.groupBox_UTConfig.TabStop = false;
			this.groupBox_UTConfig.Text = "Ultrasound Config";
			// 
			// statusStrip_MemorySize
			// 
			this.statusStrip_MemorySize.Font = new System.Drawing.Font("Arial Narrow", 9F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.statusStrip_MemorySize.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_MemorySize.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_NAcquisitions});
			this.statusStrip_MemorySize.Location = new System.Drawing.Point(0, 406);
			this.statusStrip_MemorySize.Name = "statusStrip_MemorySize";
			this.statusStrip_MemorySize.Size = new System.Drawing.Size(636, 30);
			this.statusStrip_MemorySize.TabIndex = 6;
			this.statusStrip_MemorySize.Text = "statusStrip1";
			// 
			// toolStripStatusLabel_NAcquisitions
			// 
			this.toolStripStatusLabel_NAcquisitions.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel_NAcquisitions.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel_NAcquisitions.Name = "toolStripStatusLabel_NAcquisitions";
			this.toolStripStatusLabel_NAcquisitions.Size = new System.Drawing.Size(93, 24);
			this.toolStripStatusLabel_NAcquisitions.Text = "n_acquisitions";
			// 
			// statusStrip_DataNumber
			// 
			this.statusStrip_DataNumber.Font = new System.Drawing.Font("Arial Narrow", 9F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.statusStrip_DataNumber.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.statusStrip_DataNumber.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel1,
            this.toolStripStatusLabel2,
            this.toolStripStatusLabel3,
            this.toolStripStatusLabel4});
			this.statusStrip_DataNumber.Location = new System.Drawing.Point(0, 376);
			this.statusStrip_DataNumber.Name = "statusStrip_DataNumber";
			this.statusStrip_DataNumber.Size = new System.Drawing.Size(636, 30);
			this.statusStrip_DataNumber.TabIndex = 7;
			this.statusStrip_DataNumber.Text = "statusStrip1";
			// 
			// toolStripStatusLabel1
			// 
			this.toolStripStatusLabel1.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel1.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel1.Name = "toolStripStatusLabel1";
			this.toolStripStatusLabel1.Size = new System.Drawing.Size(93, 24);
			this.toolStripStatusLabel1.Text = "n_acquisitions";
			// 
			// toolStripStatusLabel2
			// 
			this.toolStripStatusLabel2.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel2.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel2.Name = "toolStripStatusLabel2";
			this.toolStripStatusLabel2.Size = new System.Drawing.Size(73, 24);
			this.toolStripStatusLabel2.Text = "n_focallaw";
			// 
			// toolStripStatusLabel3
			// 
			this.toolStripStatusLabel3.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel3.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel3.Name = "toolStripStatusLabel3";
			this.toolStripStatusLabel3.Size = new System.Drawing.Size(61, 24);
			this.toolStripStatusLabel3.Text = "n_ascan";
			// 
			// toolStripStatusLabel4
			// 
			this.toolStripStatusLabel4.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
			this.toolStripStatusLabel4.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
			this.toolStripStatusLabel4.Margin = new System.Windows.Forms.Padding(3, 3, 3, 2);
			this.toolStripStatusLabel4.Name = "toolStripStatusLabel4";
			this.toolStripStatusLabel4.Padding = new System.Windows.Forms.Padding(3, 0, 3, 0);
			this.toolStripStatusLabel4.Size = new System.Drawing.Size(80, 25);
			this.toolStripStatusLabel4.Text = "n_samples";
			// 
			// panel_TabControl
			// 
			this.panel_TabControl.Controls.Add(this.tabControl);
			this.panel_TabControl.Dock = System.Windows.Forms.DockStyle.Fill;
			this.panel_TabControl.Location = new System.Drawing.Point(0, 180);
			this.panel_TabControl.Name = "panel_TabControl";
			this.panel_TabControl.Size = new System.Drawing.Size(636, 196);
			this.panel_TabControl.TabIndex = 8;
			// 
			// tabControl
			// 
			this.tabControl.Controls.Add(this.tabPage_Acquisition);
			this.tabControl.Controls.Add(this.tabPage_Pulser);
			this.tabControl.Controls.Add(this.tabPage_Gate);
			this.tabControl.Dock = System.Windows.Forms.DockStyle.Fill;
			this.tabControl.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.tabControl.Location = new System.Drawing.Point(0, 0);
			this.tabControl.Multiline = true;
			this.tabControl.Name = "tabControl";
			this.tabControl.SelectedIndex = 0;
			this.tabControl.Size = new System.Drawing.Size(636, 196);
			this.tabControl.SizeMode = System.Windows.Forms.TabSizeMode.FillToRight;
			this.tabControl.TabIndex = 1;
			this.tabControl.SelectedIndexChanged += new System.EventHandler(this.tabControl_SelectedIndexChanged_1);
			// 
			// tabPage_Acquisition
			// 
			this.tabPage_Acquisition.Location = new System.Drawing.Point(4, 25);
			this.tabPage_Acquisition.Name = "tabPage_Acquisition";
			this.tabPage_Acquisition.Size = new System.Drawing.Size(628, 167);
			this.tabPage_Acquisition.TabIndex = 4;
			this.tabPage_Acquisition.Text = "Acquisition";
			this.tabPage_Acquisition.UseVisualStyleBackColor = true;
			// 
			// tabPage_Pulser
			// 
			this.tabPage_Pulser.Location = new System.Drawing.Point(4, 25);
			this.tabPage_Pulser.Name = "tabPage_Pulser";
			this.tabPage_Pulser.Size = new System.Drawing.Size(628, 167);
			this.tabPage_Pulser.TabIndex = 1;
			this.tabPage_Pulser.Text = "Pulser";
			this.tabPage_Pulser.UseVisualStyleBackColor = true;
			// 
			// tabPage_Gate
			// 
			this.tabPage_Gate.BackColor = System.Drawing.SystemColors.Menu;
			this.tabPage_Gate.Location = new System.Drawing.Point(4, 25);
			this.tabPage_Gate.Name = "tabPage_Gate";
			this.tabPage_Gate.Size = new System.Drawing.Size(628, 167);
			this.tabPage_Gate.TabIndex = 7;
			this.tabPage_Gate.Text = "Gate";
			// 
			// FormUTConfig_1
			// 
			this.ClientSize = new System.Drawing.Size(636, 436);
			this.Controls.Add(this.panel_TabControl);
			this.Controls.Add(this.statusStrip_DataNumber);
			this.Controls.Add(this.statusStrip_MemorySize);
			this.Controls.Add(this.panel_Top);
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "FormUTConfig_1";
			this.Text = "Acquisition Parameters Config";
			this.panel_Top.ResumeLayout(false);
			this.statusStrip_MemorySize.ResumeLayout(false);
			this.statusStrip_MemorySize.PerformLayout();
			this.statusStrip_DataNumber.ResumeLayout(false);
			this.statusStrip_DataNumber.PerformLayout();
			this.panel_TabControl.ResumeLayout(false);
			this.tabControl.ResumeLayout(false);
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		private void tabControl_SelectedIndexChanged_1(object sender, EventArgs e)
		{
			FormResize();
		}
	}
}
