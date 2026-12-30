using UTView.TOOLS;
using UTSCOPE_Wrapper;
using System;
using System.Drawing;
using System.Windows.Forms;
using System.Threading;

namespace UTView.GUI
{
    public partial class FormUTConfig : Form
    {
		#region Fields

		private Font font_tgc_enabled_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_unit_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);
		private Font font_ch_ = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);//, GraphicsUnit.Pixel);

		private Color color_tgc_enabled_ = Color.Red;
		private Color color_unit_ = Color.CadetBlue;
		private Color color_ch_ = Color.Blue;
		private Panel panel_unit_ = null;
		private RadioButton radiobutton_mm_ = null;
		private RadioButton radiobutton_us_ = null;
		private Panel panel_ch_ = null;
		private ComboBox combobox_ch_ = null;
		private Panel panel_button_ch_ = null;
		private Button button_vch_name_ = null;
		private Button button_prev_ = null;
		private Button button_next_ = null;
		private Button button_copy_ch_ = null;

		private Panel panel_1_ = null;
		private Panel panel_2_ = null;
		private Utils utils_ = new Utils();

		private FormMain form_main_ = null;
		private FormUTConfig_Pulser form_ut_config_pulser_ = null;
        private FormUTConfig_Acquisition form_ut_config_acquisition_ = null;
		private FormUTConfig_DSP form_ut_config_dsp_ = null;
		private FormUTConfig_HWGate form_ut_config_hw_gate_ = null;
		private FormUTConfig_SWGate form_ut_config_sw_gate_ = null;
		private FormUTConfig_Range form_ut_config_range_ = null;
		private FormUTConfig_TGC form_ut_config_tgc_ = null;
		private FormUTConfig_Probe form_ut_config_probe_ = null;
		private Int32 form_size_min_ = 400;//320;
		private Int32 offset_header_form_ = 20;
		private Int32 offset_footer_form_ = 25;//45;
		private Int32 offset_width_ = 21;
		private Int32 select_vch_width_ = 0;

		private bool gui_control_enabled_ = true;

		#endregion Fields

		#region Properties

		public FormUTConfig_DSP FormUTConfig_DSP { get => form_ut_config_dsp_; }
		public FormUTConfig_HWGate FormUTConfig_HWGate { get => form_ut_config_hw_gate_; }
		public FormUTConfig_SWGate FormUTConfig_SWGate { get => form_ut_config_sw_gate_; }
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }
		public FormMain FormMain { get => form_main_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public FormUTConfig(FormMain form_main)
        {
		XMLAPPConfig xml;
		Int32 data_int, tab_width;
		Int32 n_label;

			GUIControlEnabled = false;
			InitializeComponent();
			form_main_ = form_main;

			if (FormMain != null) xml = new XMLAPPConfig(FormMain.XMLFile_APP);

			n_label = statusStrip_DataNumber.Items.Count;
			form_size_min_ = statusStrip_DataNumber.Items[n_label - 1].Bounds.X + statusStrip_DataNumber.Items[n_label - 1].Bounds.Width;

			tab_width = 0;
			foreach (TabPage item in tabControl.TabPages)
				tab_width += Convert.ToInt32(TextRenderer.MeasureText(item.Text, item.Font).Width) + tabControl.Padding.X * 2;

			CreatePanel_2();
			CreatePanel_1();
			form_size_min_ = form_size_min_ > panel_unit_.Width + button_vch_name_.Width + 250 ? form_size_min_ : panel_unit_.Width + button_vch_name_.Width + 250;

			form_ut_config_range_ = new FormUTConfig_Range(groupBox_UTConfig.Controls, groupBox_UTConfig.DisplayRectangle, this, FormMain);
			form_ut_config_pulser_ = new FormUTConfig_Pulser(tabPage_Pulser.Controls, tabPage_Pulser.DisplayRectangle, this, FormMain);
			form_ut_config_acquisition_ = new FormUTConfig_Acquisition(tabPage_Acquisition.Controls, tabPage_Acquisition.DisplayRectangle, this, FormMain);
			form_ut_config_dsp_ = new FormUTConfig_DSP(tabPage_DSP.Controls, tabPage_DSP.DisplayRectangle, this, FormMain);
			form_ut_config_hw_gate_ = new FormUTConfig_HWGate(tabPage_HWGate.Controls, tabPage_HWGate.DisplayRectangle, this, FormMain);
			form_ut_config_sw_gate_ = new FormUTConfig_SWGate(tabPage_SWGate.Controls, tabPage_SWGate.DisplayRectangle, this, FormMain);
			form_ut_config_tgc_ = new FormUTConfig_TGC(tabPage_TGC.Controls, tabPage_TGC.DisplayRectangle, this, FormMain);
			form_ut_config_probe_ = new FormUTConfig_Probe(tabPage_UTProbe.Controls, tabPage_UTProbe.DisplayRectangle, this, FormMain);

			xml = new XMLAPPConfig(FormMain.XMLFile_APP);

			// TAB Index
			if (xml.Get_ViewConfig(Constants.gui_TAB_ACTIVE, out data_int)) tabControl.SelectedIndex = data_int;

			panel_Top.Height = form_ut_config_range_.Height();

			tabControl_SelectedIndexChanged();
			UpdateVirtualChannels();
			if (form_ut_config_range_ != null) form_ut_config_range_.ResizeForm();

			form_size_min_ = form_size_min_ > form_ut_config_range_.Width() ? form_size_min_ : form_ut_config_range_.Width();
			Width = form_size_min_ = form_size_min_ < tab_width ? tab_width : form_size_min_;
			ResizeControls();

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

			statusStrip_DataNumber.Items[0].Text = n_ascan + " A-Scan signals";
			statusStrip_DataNumber.Items[1].Text = n_samples + " Samples";
			mem_size = n_ascan * n_samples * 2;
			if (mem_size > 1000000000)
			{
				statusStrip_DataNumber.Items[2].ForeColor = Color.Red;
				statusStrip_DataNumber.Items[2].Font = new Font(statusStrip_DataNumber.Items[2].Font.Name, 10, FontStyle.Bold);
			}
			else
			{
				statusStrip_DataNumber.Items[2].ForeColor = SystemColors.ControlText;
				statusStrip_DataNumber.Items[2].Font = new Font(statusStrip_DataNumber.Items[2].Font.Name, 9, FontStyle.Regular);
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
			statusStrip_DataNumber.Items[2].Text = String.Format("Memory Size: {0:0.0} {1}", mem_size, mem_unit);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateScanData()
		{
			if (FormMain != null) UTSCOPE.UpdateScanData(FormMain.UpdateDataPaint);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannels()
		{
			int id_tx, id_rx, i, data_int, vert_scroll, item_index = combobox_ch_.SelectedIndex;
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
				if ((str = UTSCOPE.GetVirtualChannelName(i)) != "") name += " " + str;
				combobox_ch_.Items.Add(name);
			}
			vert_scroll = combobox_ch_.Items.Count > combobox_ch_.MaxDropDownItems ? SystemInformation.VerticalScrollBarWidth : 0;
			select_vch_width_ = 0;
			Graphics g = combobox_ch_.CreateGraphics();
			foreach (string item in combobox_ch_.Items)
			{
				//data_int = (int)vch.combobox_rx.CreateGraphics().MeasureString(item, vch.combobox_rx.Font).Width + vert_scroll;
				//data_int = (int)TextRenderer.MeasureText(combobox_ch_.GetItemText(item), combobox_ch_.Font).Width + vert_scroll;
				data_int = (int)g.MeasureString(combobox_ch_.GetItemText(item), combobox_ch_.Font).Width + SystemInformation.VerticalScrollBarWidth * 4;
				select_vch_width_ = data_int < select_vch_width_ ? select_vch_width_ : data_int;
			}
			//select_vch_width_ += SystemInformation.VerticalScrollBarWidth + 300;
			panel_ch_.Width = select_vch_width_ + SystemInformation.VerticalScrollBarWidth;
			panel_ch_.Width = combobox_ch_.Width > button_vch_name_.Left - panel_unit_.Right ? combobox_ch_.Width : button_vch_name_.Left - panel_unit_.Right;

			if (item_index < 0) combobox_ch_.SelectedIndex = 0;
			else if (item_index < combobox_ch_.Items.Count) combobox_ch_.SelectedIndex = item_index;
			else if (combobox_ch_.Items.Count > 0) combobox_ch_.SelectedIndex = 0;

			SelectedIndexChanged();

			if (form_size_min_ < select_vch_width_ + button_vch_name_.Width + panel_unit_.Width + 6)
				form_size_min_ = select_vch_width_ + button_vch_name_.Width + panel_unit_.Width + 6;
			FormResize();
			UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLAPPConfig xml)
		{
			if (form_ut_config_range_ != null) form_ut_config_range_.UpdateXML(ref xml);
			if (form_ut_config_pulser_ != null) form_ut_config_pulser_.UpdateXML(ref xml);
			if (form_ut_config_acquisition_ != null) form_ut_config_acquisition_.UpdateXML(ref xml);
			if (form_ut_config_dsp_ != null) form_ut_config_dsp_.UpdateXML(ref xml);
			if (form_ut_config_hw_gate_ != null) form_ut_config_hw_gate_.UpdateXML(ref xml);
			if (form_ut_config_sw_gate_ != null) form_ut_config_sw_gate_.UpdateXML(ref xml);
			if (form_ut_config_tgc_ != null) form_ut_config_tgc_.UpdateXML(ref xml);
			if (form_ut_config_probe_ != null) form_ut_config_probe_.UpdateXML(ref xml);
			if (xml != null)
			{
				xml.Set_ViewConfig(Constants.gui_TAB_ACTIVE, tabControl.SelectedIndex);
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
			else if (tabControl.SelectedTab.Name == tabPage_UTProbe.Name)
			{
				width = form_ut_config_probe_.Width();
				height = form_ut_config_probe_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_DSP.Name)
			{
				width = form_ut_config_dsp_.Width();
				height = form_ut_config_dsp_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_HWGate.Name)
			{
				width = form_ut_config_hw_gate_.Width();
				height = form_ut_config_hw_gate_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_SWGate.Name)
			{
				width = form_ut_config_sw_gate_.Width();
				height = form_ut_config_sw_gate_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_Pulser.Name)
			{
				width = form_ut_config_pulser_.Width();
				height = form_ut_config_pulser_.Height();
			}
			else if (tabControl.SelectedTab.Name == tabPage_TGC.Name)
			{
				width = form_ut_config_tgc_.Width();
				height = form_ut_config_tgc_.Height();
			}
			else return;

			MinimumSize = new Size(0, 0);
			MaximumSize = new Size(0, 0);

			width += offset_width_;
			height += (page_control_header_height + panel_TabControl.Location.Y + statusStrip_DataNumber.Height + offset_footer_form_ + offset_header_form_);
			if (panel_Progress.Visible) height += panel_Progress.Height;

			if (height > 0) Height = height;

			Width = form_size_min_ > width ? form_size_min_ : width;

			if (statusStrip_DataNumber.Items[2].Bounds.X + statusStrip_DataNumber.Items[2].Bounds.Width > Width)
			{
				while (statusStrip_DataNumber.Items[2].Bounds.X + statusStrip_DataNumber.Items[2].Bounds.Width > Width)
				{
					form_size_min_++;
					Width = form_size_min_ > form_ut_config_range_.Width() + offset_width_ ? form_size_min_ : form_ut_config_range_.Width() + offset_width_;
				}
			}

			MinimumSize = new Size(Width, Height);
			MaximumSize = new Size(Width, Height);

			//form_ut_config_range_.ResizeControlMain(groupBox_UTConfig.DisplayRectangle);//.Left, groupBox_UTConfig.DisplayRectangle.Top, groupBox_UTConfig.DisplayRectangle.Right, groupBox_UTConfig.DisplayRectangle.Bottom);
			if (form_ut_config_range_ != null) form_ut_config_range_.ResizeForm();
			if (form_ut_config_acquisition_ != null && tabControl.SelectedTab.Name == tabPage_Acquisition.Name) form_ut_config_acquisition_.ResizeForm();
			else if (form_ut_config_probe_ != null && tabControl.SelectedTab.Name == tabPage_UTProbe.Name) form_ut_config_probe_.ResizeForm();
			else if (form_ut_config_pulser_ != null && tabControl.SelectedTab.Name == tabPage_Pulser.Name) form_ut_config_pulser_.ResizeForm();
			else if (form_ut_config_tgc_ != null && tabControl.SelectedTab.Name == tabPage_TGC.Name) form_ut_config_tgc_.ResizeForm();
			else if (form_ut_config_dsp_ != null && tabControl.SelectedTab.Name == tabPage_DSP.Name) form_ut_config_dsp_.ResizeForm();
			else if (form_ut_config_hw_gate_ != null && tabControl.SelectedTab.Name == tabPage_HWGate.Name) form_ut_config_hw_gate_.ResizeForm();
			else if (form_ut_config_sw_gate_ != null && tabControl.SelectedTab.Name == tabPage_SWGate.Name) form_ut_config_sw_gate_.ResizeForm();
			ResizeControls();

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
				Location = new Point(3, 0),
				Checked = true,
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

			// Select Previuos Channel
			button_vch_name_ = new Button
			{
				Name = "button_vch_name_",
				Text = "Name",
				Dock = DockStyle.Right,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold),
			};
			button_vch_name_.Click += new EventHandler(button_vch_name_Click);
			panel_1_.Controls.Add(button_vch_name_);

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
				Name = "combobox_ch_",
				Location = new Point(0, 0),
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
			panel_ch_.Width = button_vch_name_.Left - 1 - panel_ch_.Left;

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

			// Copy Channel
			button_copy_ch_ = new Button
			{
				Name = "button_copy_ch_",
				Text = "Copy Parameters\r\n(All Channels)",
				Dock = DockStyle.Fill,
				Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
			};
			button_copy_ch_.Click += new EventHandler(button_copy_ch_Click);
			panel_2_.Controls.Add(button_copy_ch_);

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
				if (panel_ch_ != null) panel_2_.Width = panel_2_.Width > panel_ch_.Width ? panel_2_.Width : panel_ch_.Width;
				control_max_width = control_max_width > panel_2_.Width ? control_max_width : panel_2_.Width;
			}

			AlignPanel_1(control_max_width);
			AlignPanel_2(control_max_width);

			control_max_width = panel_unit_.Width + 2;
			button_prev_.Width = control_max_width;
			button_next_.Width = control_max_width;
			button_vch_name_.Width = control_max_width;

			panel_ch_.Left = button_copy_ch_.Left + 1;
			panel_ch_.Width = button_vch_name_.Left - 1 - panel_ch_.Left;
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

		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateValue()
		{
			bool gui_control_enabled = GUIControlEnabled;

			if (!GUIControlEnabled) return;
			GUIControlEnabled = false;

			if (form_ut_config_range_ != null) form_ut_config_range_.UpdateValue();
			if (form_ut_config_pulser_ != null) form_ut_config_pulser_.UpdateValue();
			if (form_ut_config_acquisition_ != null) form_ut_config_acquisition_.UpdateValue();
			if (form_ut_config_dsp_ != null) form_ut_config_dsp_.UpdateValue();
			if (form_ut_config_hw_gate_ != null) form_ut_config_hw_gate_.UpdateValue();
			if (form_ut_config_sw_gate_ != null) form_ut_config_sw_gate_.UpdateValue();
			if (form_ut_config_tgc_ != null) form_ut_config_tgc_.UpdateValue();
			if (form_ut_config_probe_ != null) form_ut_config_probe_.UpdateValue();

			UpdateStatus();

			GUIControlEnabled = gui_control_enabled;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateRange()
		{
			bool gui_control_enabled = GUIControlEnabled;

			if (!GUIControlEnabled) return;
			GUIControlEnabled = false;

			if (form_ut_config_range_ != null) form_ut_config_range_.UpdateValue();

			UpdateStatus();

			GUIControlEnabled = gui_control_enabled;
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
				if (form_main_ != null) form_main_.SetUnit(((RadioButton)sender).Text);
				if (form_ut_config_range_ != null)
				{
					if (((RadioButton)sender).Text == "mm")
					{
						form_ut_config_range_.SetUnitDistance();
						form_ut_config_acquisition_.SetUnitDistance();
						form_ut_config_sw_gate_.SetUnitDistance();
						form_ut_config_hw_gate_.SetUnitDistance();
					}
					else
					{
						form_ut_config_range_.SetUnitTime();
						form_ut_config_acquisition_.SetUnitTime();
						form_ut_config_sw_gate_.SetUnitTime();
						form_ut_config_hw_gate_.SetUnitTime();
					}
				}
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
			if (combobox_ch_.SelectedIndex == 0) combobox_ch_.SelectedIndex = combobox_ch_.Items.Count - 1;
			else combobox_ch_.SelectedIndex--;
			SelectedIndexChanged();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_next_Click(object sender, EventArgs e)
		{
			if (combobox_ch_.SelectedIndex == combobox_ch_.Items.Count - 1) combobox_ch_.SelectedIndex = 0;
			else combobox_ch_.SelectedIndex++;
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
			UpdateValue();
			if (form_main_ != null)
			{
				FormMain.UpdatePaint();
				if (acquiring) form_main_.Start();
			}
		}

		#endregion Event Handlers

		bool en = true;
		private void tabControl_SelectedIndexChanged_1(object sender, EventArgs e)
		{
			FormResize();
		}
	}
}
