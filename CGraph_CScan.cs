using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Linq;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static System.Net.Mime.MediaTypeNames;
using static UTGraph.TOOLS.XMLFile;

namespace UTGraph
{
    public class CGraph_CScan : CGraph_Image
	{
		#region Data Types

		public struct T_SelectedGate
		{
			public Int32 id;
			public bool hw;
			public String name;
		}

		public struct T_ConfigGate
		{
			public Color color;
			public bool enabled;
		}

		public struct T_HWGate
		{
			public String name;
			public Color color;
			public bool enabled;
			//RadioButton radio_button;
		}

		public struct T_SWGate
		{
			public String name;
			public Color color;
			public bool enabled;
			//RadioButton radio_button;
		}

		#endregion Data Types

		#region Fields

		private Panel panel_cscan_ = null;
		private Func<Int32> gate_selected_event_ = null;

        private Panel panel_cscan_position_palette_type_ = null;
		private RadioButton radiobutton_position_palette_range_ = null;
		private RadioButton radiobutton_position_palette_gate_ = null;

		private Panel panel_cscan_gate_select_ = null;
		private MenuStrip menu_cscan_gate_select_ = null;
		private List<RadioButton> hw_gate_radio_button_ = new List<RadioButton>();
		private List<RadioButton> sw_gate_radio_button_ = new List<RadioButton>();
		private T_HWGate[] hw_gate_ = null;
		private T_SWGate[] sw_gate_ = null;
		private T_SelectedGate cscan_gate;

		private Int32 cscan_type_ = Constants.CSCAN_AMPLITUDE;

		#endregion Fields

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CGraph_CScan(Panel panel_image, Int32 id_vch, Func<Int32> gate_selected_event, bool orthogonal_data_format_orientation = false, Int32 cscan_type = Constants.CSCAN_AMPLITUDE) :
			base(panel_image, id_vch, orthogonal_data_format_orientation, false, false)
		{
			E.Open();
			ResizeEnabled(false);			
			cscan_type_ = cscan_type;
			gate_selected_event_ = gate_selected_event;

            panel_cscan_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_cscan_",
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};
			panel_image.Controls.Add(panel_cscan_);

			base.Create_Title();

			if (cscan_type_ == Constants.CSCAN_POSITION)
			{
				// C-Scan Position Palette Type
				panel_cscan_position_palette_type_ = new Panel
				{
					Dock = DockStyle.Right,
					Name = "panel_cscan_position_palette_type_",
					//BackColor = Color.Gray,
					//Height = title_font_.Height + 4,
					TabIndex = 0,
					BorderStyle = BorderStyle.None,
					TabStop = false
				};
				panel_cscan_.Controls.Add(panel_cscan_position_palette_type_);
				//PanelTittle.Controls.Add(panel_cscan_position_palette_type_);

				radiobutton_position_palette_range_ = new RadioButton
				{
					Name = "radiobutton_position_palette_range_",
					Text = "Palette Range",
					AutoSize = true,
					ForeColor = Color.Black,
					Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
					Location = new Point(2, 2),
					Visible = false,
				};
				//radiobutton_amplitude_.CheckedChanged += new EventHandler(OnChange);
				panel_cscan_position_palette_type_.Controls.Add(radiobutton_position_palette_range_);

				radiobutton_position_palette_gate_ = new RadioButton
				{
					Name = "radiobutton_position_palette_gate_",
					Text = "Palette Gate",
					Top = 0,
					AutoSize = true,
					ForeColor = Color.Black,
					Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
					Location = new Point(radiobutton_position_palette_range_.Right, radiobutton_position_palette_range_.Top),
					Visible = false,
				};
				//radiobutton_amplitude_.CheckedChanged += new EventHandler(OnChange);
				panel_cscan_position_palette_type_.Controls.Add(radiobutton_position_palette_gate_);
				panel_cscan_position_palette_type_.Width = radiobutton_position_palette_gate_.Right + 3;
			}

			// C-Scan Gate Select
			panel_cscan_gate_select_ = new Panel
			{
				Dock = DockStyle.Right,
				Name = "panel_cscan_gate_select_",
				//BackColor = Color.Beige,
				//Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};
			panel_cscan_.Controls.Add(panel_cscan_gate_select_);

			menu_cscan_gate_select_ = new MenuStrip
			{
				Dock = DockStyle.Fill,
				Name = "menu_cscan_gate_select_",
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				TabIndex = 0,
				TabStop = false
			};
			panel_cscan_gate_select_.Controls.Add(menu_cscan_gate_select_);
			//panel_image.Controls.Add(menu_cscan_gate_select_);

			// C-Scan Type
			//panel_cscan_type_ = new Panel
			//{
			//	Dock = DockStyle.Left,
			//	Name = "panel_cscan_type_",
			//	//BackColor = Color.AliceBlue,
			//	//Height = title_font_.Height + 4,
			//	TabIndex = 0,
			//	BorderStyle = BorderStyle.FixedSingle,
			//	TabStop = false
			//};
			//panel_cscan_.Controls.Add(panel_cscan_type_);

			//radiobutton_amplitude_ = new RadioButton
			//{
			//	Name = "radiobutton_amplitude_",
			//	Text = "Amplitude",
			//	AutoSize = true,
			//	ForeColor = Color.CadetBlue,
			//	Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
			//	Location = new Point(3, 3),
			//};
			//panel_cscan_type_.Controls.Add(radiobutton_amplitude_);

			//radiobutton_position_ = new RadioButton
			//{
			//	Name = "radiobutton_position_",
			//	Text = "Position",
			//	AutoSize = true,
			//	ForeColor = Color.CadetBlue,
			//	Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
			//	Location = new Point(radiobutton_amplitude_.Right + 3, radiobutton_amplitude_.Top),
			//};
			//panel_cscan_type_.Controls.Add(radiobutton_position_);

			//panel_cscan_type_.Width = radiobutton_position_.Right + 3;
			base.SelectorCursor.SetType(Constants.CURSOR_2D);

			Resize_PanelCScan();
			ResizeEnabled(true);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_HWGates(T_ConfigGate[] gates)
		{
			Int32 i, n_sw_gates = 0, n_hw_gates = 0;

			n_hw_gates = gates == null ? 0 : gates.Length;
			n_sw_gates = sw_gate_ == null ? 0 : sw_gate_.Length;

			if (hw_gate_ == null && n_hw_gates > 0) Create_Gates(n_sw_gates, n_hw_gates);
			else if (hw_gate_.Length != n_hw_gates) Create_Gates(n_sw_gates, n_hw_gates);

			if (n_hw_gates > 0 && (hw_gate_ == null || hw_gate_.Length != n_hw_gates)) return E.Log(E.INCONSISTENCY);
			for (i = 0; i < n_hw_gates; i++)
			{
				hw_gate_[i].enabled = gates[i].enabled;
				hw_gate_[i].color = gates[i].color;
			}
			Update_Gates();
			if (cscan_gate.id < 0) Select_CScanGateDefault();
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_SWGates(T_ConfigGate[] gates)
		{
			Int32 i, n_sw_gates = 0, n_hw_gates = 0;

			n_sw_gates = gates == null ? 0 : gates.Length;
			n_hw_gates = hw_gate_ == null ? 0 : hw_gate_.Length;

			if (sw_gate_ == null && n_sw_gates > 0) Create_Gates(n_sw_gates, n_hw_gates);
			else if (sw_gate_.Length != n_sw_gates) Create_Gates(n_sw_gates, n_hw_gates);

			if (n_sw_gates > 0 && (sw_gate_ == null || sw_gate_.Length != n_sw_gates)) return E.Log(E.INCONSISTENCY);
			for (i = 0; i < n_sw_gates; i++)
			{
				sw_gate_[i].enabled = gates[i].enabled;
				sw_gate_[i].color = gates[i].color;
			}
			Update_Gates();
			if (cscan_gate.id < 0) Select_CScanGateDefault();          
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Create_Gates(Int32 n_sw_gates, Int32 n_hw_gates)
		{
			Int32 i;
			ToolStripMenuItem sub_menu_item_1 = null, sub_menu_item_2 = null, menu_item = null;

			cscan_gate.id = -1;

			menu_cscan_gate_select_.Items.Clear();
			menu_item = new ToolStripMenuItem("C-Scan (NO GATE SELECTED)");
			menu_item.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);

			if (n_sw_gates > 0)
			{
				sw_gate_ = new T_SWGate[n_sw_gates];
				sub_menu_item_1 = new ToolStripMenuItem("SW Gates");
				sub_menu_item_1.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
				for (i = 0; i < n_sw_gates; i++)
				{
					sw_gate_[i].name = String.Format("SW Gate {0}", i);
					sub_menu_item_2 = new ToolStripMenuItem(sw_gate_[i].name, null, Select_CScanGate);
					sub_menu_item_2.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					sub_menu_item_2.Enabled = false;
					sub_menu_item_2.ForeColor = SystemColors.InactiveCaptionText;
					sub_menu_item_2.Checked = false;
					sub_menu_item_1.DropDownItems.Add(sub_menu_item_2);
				}
				menu_item.DropDownItems.Add(sub_menu_item_1);
			}
			else sw_gate_ = null;

			if (n_hw_gates > 0)
			{
				hw_gate_ = new T_HWGate[n_hw_gates];
				sub_menu_item_1 = new ToolStripMenuItem("HW Gates");
				sub_menu_item_1.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
				for (i = 0; i < n_hw_gates; i++)
				{
					hw_gate_[i].name = String.Format("HW Gate {0}", i);
					sub_menu_item_2 = new ToolStripMenuItem(hw_gate_[i].name, null, Select_CScanGate);
					sub_menu_item_2.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					sub_menu_item_2.Enabled = false;
					sub_menu_item_2.ForeColor = SystemColors.InactiveCaptionText;
					sub_menu_item_2.Checked = false;
					sub_menu_item_1.DropDownItems.Add(sub_menu_item_2);
				}
				menu_item.DropDownItems.Add(sub_menu_item_1);
			}
			else hw_gate_ = null;

			menu_cscan_gate_select_.Items.Add(menu_item);

			Resize_PanelCScan();

			Select_CScanGateDefault();           
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Update_Gates()
		{
			Int32 i, item_idx = 0;
			ToolStripMenuItem menu_item, item, down_item;

			if (menu_cscan_gate_select_.Items.Count == 0) return;

			menu_item = (ToolStripMenuItem)menu_cscan_gate_select_.Items[0];

			if (sw_gate_ != null && item_idx < menu_item.DropDownItems.Count)
			{
				item = (ToolStripMenuItem)menu_item.DropDownItems[item_idx];
				for (i = 0; i < item.DropDownItems.Count && i < sw_gate_.Length; i++)
				{
					down_item = (ToolStripMenuItem)item.DropDownItems[i];
					down_item.Enabled = sw_gate_[i].enabled;
					down_item.ForeColor = sw_gate_[i].enabled ? sw_gate_[i].color : SystemColors.InactiveCaptionText;
					//if (!cscan_gate.hw && cscan_gate.id == i) cscan_gate.id = -1;
				}
				item_idx++;
			}

			if (hw_gate_ != null && item_idx < menu_item.DropDownItems.Count)
			{
				item = (ToolStripMenuItem)menu_item.DropDownItems[item_idx];
				for (i = 0; i < item.DropDownItems.Count && i < hw_gate_.Length; i++)
				{
					down_item = (ToolStripMenuItem)item.DropDownItems[i];
					down_item.Enabled = hw_gate_[i].enabled;
					down_item.ForeColor = hw_gate_[i].enabled ? hw_gate_[i].color : SystemColors.InactiveCaptionText;
					//if (cscan_gate.hw && cscan_gate.id == i) cscan_gate.id = -1;
				}
				item_idx++;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Update_Gates2()
		{
			Int32 i;
			bool selected_gate = false;
			ToolStripMenuItem sub_menu_item_1 = null, sub_menu_item_2 = null, menu_item = null;

			menu_cscan_gate_select_.Items.Clear();
			menu_item = new ToolStripMenuItem("C-Scan (NO GATE SELECTED)");
			menu_item.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);

			sub_menu_item_1 = new ToolStripMenuItem("HW Gates");
			sub_menu_item_1.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);

			if (hw_gate_ != null)
			{
				//menu_item = new ToolStripMenuItem("HW Gate");
				//menu_item.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
				for (i = 0; i < hw_gate_.Length; i++)
				{
					hw_gate_[i].name = String.Format("HW Gate {0}", i);
					sub_menu_item_2 = new ToolStripMenuItem(hw_gate_[i].name, null, Select_CScanGate);
					sub_menu_item_2.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					sub_menu_item_2.Enabled = hw_gate_[i].enabled;
					sub_menu_item_2.ForeColor = hw_gate_[i].enabled ? hw_gate_[i].color : SystemColors.InactiveCaptionText;
					sub_menu_item_2.Checked = cscan_gate.hw && hw_gate_[i].enabled && cscan_gate.id == i;
					sub_menu_item_1.DropDownItems.Add(sub_menu_item_2);
					selected_gate = selected_gate ? selected_gate : sub_menu_item_2.Checked;
				}
			}
			menu_item.DropDownItems.Add(sub_menu_item_1);

			sub_menu_item_1 = new ToolStripMenuItem("SW Gates");
			sub_menu_item_1.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);

			if (sw_gate_ != null)
			{
				//menu_item = new ToolStripMenuItem("SW Gate");
				//menu_item.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Bold);
				for (i = 0; i < sw_gate_.Length; i++)
				{
					sw_gate_[i].name = String.Format("SW Gate {0}", i);
					sub_menu_item_2 = new ToolStripMenuItem(sw_gate_[i].name, null, Select_CScanGate);
					sub_menu_item_2.Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular);
					sub_menu_item_2.Enabled = sw_gate_[i].enabled;
					sub_menu_item_2.ForeColor = sw_gate_[i].enabled ? sw_gate_[i].color : SystemColors.InactiveCaptionText;
					sub_menu_item_2.Checked = !cscan_gate.hw && sw_gate_[i].enabled && cscan_gate.id == i;
					sub_menu_item_1.DropDownItems.Add(sub_menu_item_2);
					selected_gate = selected_gate ? selected_gate : sub_menu_item_2.Checked;
				}
			}
			menu_item.DropDownItems.Add(sub_menu_item_1);

			menu_cscan_gate_select_.Items.Add(menu_item);

			Resize_PanelCScan();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetSignalAmplitude(float range_min, float range_max)
		{
			base.SetPaletteSignalAmplitude(range_min, range_max);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(String xml_file, String section, String subsection=null)
		{
			bool data_bool;
			Int32 kernel_x = 0, kernel_y = 0;
			String name;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			XMLViewConfiguration xml;

			if (subsection == null || subsection == "") subsection = Constants.sCSCAN_CONFIG;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				name = Constants.img_INTERPOLATED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetInterpolate() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tSTRING));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, PaletteFileName));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_COLORS;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteNColors().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_HIGH_COLOR_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, HighColorEnabled ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_LOW_COLOR_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, LowColorEnabled ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_COLOR_HIGH;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tColor));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, HighColor.ToArgb().ToString("X")));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_COLOR_LOW;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tColor));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, LowColor.ToArgb().ToString("X")));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_HIGH;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteHighThreshold().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_PALETTE_LOW;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetPaletteLowThreshold().ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				data_bool = GetImageFilterMeanKernel(ref kernel_x, ref kernel_y);

				name = Constants.img_MEAN_FILTER_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, data_bool ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEAN_FILTER_KERNEL_X;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_x.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEAN_FILTER_KERNEL_Y;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_y.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				data_bool = GetImageFilterMedianKernel(ref kernel_x, ref kernel_y);
				name = Constants.img_MEDIAN_FILTER_ENABLED;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, data_bool ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEDIAN_FILTER_KERNEL_X;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_x.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_MEDIAN_FILTER_KERNEL_Y;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, kernel_y.ToString()));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_ASPECT_RATIO;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetAspectRatio() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_HORIZONTAL_MIRROR;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetHorizontalMirror() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_VERTICAL_MIRROR;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetVerticalMirror() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

				name = Constants.img_ORTHOGONAL;
				attribute.Clear();
				attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
				attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
				attribute.Add(new T_XMLAttribute(Constants.aVALUE, GetOrthogonalDataOrientation() ? "1" : "0"));
				xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);

                name = Constants.img_CSCAN_GATE_VIEW;
                attribute.Clear();
                attribute.Add(new T_XMLAttribute(Constants.aNAME, name));
                attribute.Add(new T_XMLAttribute(Constants.aTYPE, Constants.tINT32));
                attribute.Add(new T_XMLAttribute(Constants.aVALUE, cscan_gate.name));
                xml.SetElement(section, subsection, name, Constants.ePARAMETER, attribute);
                
				xml.CreateFile(xml_file);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void LoadXML(String xml_file, String section, String subsection = null)
		{
			String str;
			Int32 data_int_1 = 0, data_int_2 = 0, data_int_3 = 0;
			Int32 a, r, g, b;
			List<T_XMLAttribute> attribute = new List<T_XMLAttribute>();
			XMLViewConfiguration xml;

			if (subsection == null || subsection == "") subsection = Constants.sCSCAN_CONFIG;

			if ((xml = new XMLViewConfiguration(xml_file)) != null)//, IsSectionFunction, IsElementFunction)) != null)
			{
				if ((str = xml.Get(Constants.sIMAGE_CONFIG, Constants.img_MEASURE_RAW_ENABLED, Constants.aVALUE)) != null)
					RawDataMeasureEnabled(str == "1" ? true : false);
				else RawDataMeasureEnabled(false);

				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_ENABLED, Constants.aVALUE)) != null)
					SetInterpolate(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE, Constants.aVALUE)) != null)
					LoadPalette(str);

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_HIGH_COLOR_ENABLED, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteHighColorEnabled(data_int_1 == 1 ? true : false);
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_LOW_COLOR_ENABLED, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteLowColorEnabled(data_int_1 == 1 ? true : false);
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_COLOR_HIGH, Constants.aVALUE)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b)) SetPaletteHighColor(Color.FromArgb(a, r, g, b));
					else SetPaletteHighColor(Color.FromName(str));
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_COLOR_LOW, Constants.aVALUE)) != null)
				{
					if (xml.ColorToARGB(str, out a, out r, out g, out b)) SetPaletteLowColor(Color.FromArgb(a, r, g, b));
					else SetPaletteLowColor(Color.FromName(str));
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_COLORS, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteColors(data_int_1);
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_HIGH, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteHighThreshold(data_int_1);
				}

				if ((str = xml.Get(section, subsection, Constants.img_PALETTE_LOW, Constants.aVALUE)) != null)
				{
					if (Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_1))
						SetPaletteLowThreshold(data_int_1);
				}

				data_int_1 = GetImageFilterMean(ref data_int_2, ref data_int_3) ? 1 : 0;
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_ENABLED, Constants.aVALUE)) != null)
					data_int_1 = (str == "0") ? 0 : 1;
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_KERNEL_X, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_2);
				if ((str = xml.Get(section, subsection, Constants.img_MEAN_FILTER_KERNEL_Y, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_3);
				SetImageFilterMean(data_int_1 == 1, data_int_2, data_int_3);

				data_int_1 = GetImageFilterMean(ref data_int_2, ref data_int_3) ? 1 : 0;
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_ENABLED, Constants.aVALUE)) != null)
					data_int_1 = (str == "0") ? 0 : 1;
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_KERNEL_X, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_2);
				if ((str = xml.Get(section, subsection, Constants.img_MEDIAN_FILTER_KERNEL_Y, Constants.aVALUE)) != null)
					Int32.TryParse(str, NumberStyles.Any, CultureInfo.InvariantCulture, out data_int_3);
				SetImageFilterMean(data_int_1 == 1, data_int_2, data_int_3);

				if ((str = xml.Get(section, subsection, Constants.img_ASPECT_RATIO, Constants.aVALUE)) != null)
					SetAspectRatio(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_HORIZONTAL_MIRROR, Constants.aVALUE)) != null)
					SetHorizontalMirror(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_VERTICAL_MIRROR, Constants.aVALUE)) != null)
					SetVerticalMirror(str != "0");

				if ((str = xml.Get(section, subsection, Constants.img_ORTHOGONAL, Constants.aVALUE)) != null)
					SetOrthogonalDataOrientation(str != "0");

                if ((str = xml.Get(section, subsection, Constants.img_CSCAN_GATE_VIEW, Constants.aVALUE)) != null)
                    Select_CScanGate(str);
            }
        }
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public T_SelectedGate Get_CScanGate()
		{
			return cscan_gate;
		}

		#endregion Public Methods

		#region Private Methods
      
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void Resize_PanelCScan()
		{
			Int32 data_int, height = 20;//, top = 10000;

			foreach (RadioButton rb in hw_gate_radio_button_) height = height > rb.Bottom ? height : rb.Bottom;
			foreach (RadioButton rb in sw_gate_radio_button_) height = height > rb.Bottom ? height : rb.Bottom;

			if (panel_cscan_position_palette_type_ != null)
			{
				data_int = radiobutton_position_palette_gate_.Bottom > radiobutton_position_palette_range_.Bottom ? radiobutton_position_palette_gate_.Bottom : radiobutton_position_palette_range_.Bottom;
				data_int += 3;
				height = height > data_int ? height : data_int;
			}

			panel_cscan_.Height = height;
			panel_cscan_gate_select_.Width = menu_cscan_gate_select_.Width;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Select_CScanGateDefault()
		{
			Int32 i;
			bool flag_end = false;

			if (sw_gate_ != null)
			{
				for (i = 0; !flag_end && i < sw_gate_.Length; i++)
				{
					if (sw_gate_[i].enabled)
					{
						flag_end = true;
						cscan_gate.id = i;
						cscan_gate.hw = false;
						cscan_gate.name = sw_gate_[i].name;
						if (menu_cscan_gate_select_.Items.Count > 0)
						{
							menu_cscan_gate_select_.Items[0].Text = String.Format("C-Scan Gate ({0})", cscan_gate.name);
							menu_cscan_gate_select_.Items[0].ForeColor = sw_gate_[i].color;
						}
					}
				}
			}
			if (hw_gate_ != null)
			{
				for (i = 0; !flag_end && i < hw_gate_.Length; i++)
				{
					if (hw_gate_[i].enabled)
					{
						flag_end = true;
						cscan_gate.id = i;
						cscan_gate.hw = true;
						cscan_gate.name = hw_gate_[i].name;
						if (menu_cscan_gate_select_.Items.Count > 0)
						{
							menu_cscan_gate_select_.Items[0].Text = String.Format("C-Scan Gate ({0})", cscan_gate.name);
							menu_cscan_gate_select_.Items[0].ForeColor = hw_gate_[i].color;
						}
					}
				}
			}
			if (menu_cscan_gate_select_.Items.Count > 0)
			{
				foreach (ToolStripMenuItem item in ((ToolStripMenuItem)menu_cscan_gate_select_.Items[0]).DropDownItems)
				{
					foreach (ToolStripMenuItem down_item in ((ToolStripMenuItem)item).DropDownItems)
					{
						down_item.Checked = cscan_gate.id >= 0 && cscan_gate.name == down_item.Text ? true : false;
					}
				}
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Select_CScanGate(string gate)
        {
            Int32 i;
            bool flag_end = false;

			if (gate.Contains("SW"))
			{
                if (sw_gate_ != null)
                {
                    for (i = 0; !flag_end && i < sw_gate_.Length; i++)
                    {
                        if (sw_gate_[i].enabled && sw_gate_[i].name == gate)
                        {
                            flag_end = true;
                            cscan_gate.id = i;
                            cscan_gate.hw = false;
                            cscan_gate.name = sw_gate_[i].name;
                            if (menu_cscan_gate_select_.Items.Count > 0)
                            {
                                menu_cscan_gate_select_.Items[0].Text = String.Format("C-Scan Gate ({0})", cscan_gate.name);
                                menu_cscan_gate_select_.Items[0].ForeColor = sw_gate_[i].color;
                            }
                        }
                    }

                }
            }
            else if (gate.Contains("HW"))
            {
                if (hw_gate_ != null)
                {
                    for (i = 0; !flag_end && i < hw_gate_.Length; i++)
                    {
                        if (hw_gate_[i].enabled && hw_gate_[i].name == gate)
                        {
                            flag_end = true;
                            cscan_gate.id = i;
                            cscan_gate.hw = true;
                            cscan_gate.name = hw_gate_[i].name;
                            if (menu_cscan_gate_select_.Items.Count > 0)
                            {
                                menu_cscan_gate_select_.Items[0].Text = String.Format("C-Scan Gate ({0})", cscan_gate.name);
                                menu_cscan_gate_select_.Items[0].ForeColor = hw_gate_[i].color;
                            }
                        }
                    }
                }
            }

            if (flag_end)
			{
                if (menu_cscan_gate_select_.Items.Count > 0)
                {
                    foreach (ToolStripMenuItem item in ((ToolStripMenuItem)menu_cscan_gate_select_.Items[0]).DropDownItems)
                    {
                        foreach (ToolStripMenuItem down_item in ((ToolStripMenuItem)item).DropDownItems)
                        {
                            down_item.Checked = cscan_gate.id >= 0 && cscan_gate.name == down_item.Text ? true : false;
                        }
                    }
                }
            }
        }

        #endregion Private Methods

        #region Event Handlers

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Select_CScanGate(object sender, EventArgs e)
		{
		Int32 i;
		bool flag_end;
		ToolStripMenuItem menu_item = (ToolStripMenuItem)sender;

			if (menu_cscan_gate_select_.Items.Count > 0)
			{
				menu_cscan_gate_select_.Items[0].Text = String.Format("C-Scan Gate ({0})", menu_item.Text);
				menu_cscan_gate_select_.Items[0].ForeColor = menu_item.ForeColor;

			}
			for (i=0, flag_end=false; !flag_end && i<sw_gate_.Length; i++)
			{
				if (sw_gate_[i].name == menu_item.Text)
				{
					flag_end = true;
					cscan_gate.id = i;
					cscan_gate.hw = false;
                    cscan_gate.name = sw_gate_[i].name;
                }
			}
			for (i = 0; !flag_end && i < hw_gate_.Length; i++)
			{
				if (hw_gate_[i].name == menu_item.Text)
				{
					flag_end = true;
					cscan_gate.id = i;
					cscan_gate.hw = true;
                    cscan_gate.name = hw_gate_[i].name;
                }
            }
			if (menu_cscan_gate_select_.Items.Count > 0)
			{
				foreach (ToolStripMenuItem item in ((ToolStripMenuItem)menu_cscan_gate_select_.Items[0]).DropDownItems)
				{
					foreach (ToolStripMenuItem down_item in ((ToolStripMenuItem)item).DropDownItems)
					{
						down_item.Checked = false;
					}
				}
			}
			menu_item.Checked = true;
			if (gate_selected_event_ != null) gate_selected_event_();
        }

		#endregion Event Handlers      

	}
}