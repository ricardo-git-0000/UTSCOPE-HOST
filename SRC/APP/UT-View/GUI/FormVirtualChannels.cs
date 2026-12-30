using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.Linq;
using System.Windows.Forms;
using UTSCOPE_Wrapper;
using UTView.TOOLS;

namespace UTView.GUI
{
	public partial class Form_VirtualChannels : Form
	{
		#region Data Types
		public struct T_VirtualChannel
		{
			public Int32 idx_vch;
			public Panel panel;
			public Label label_tx_connector;
			public ComboBox tx_connector;
			public Label label_rx_connector;
			public ComboBox rx_connector;
			public CheckBox select;
			public TextBox name;
			//public String name;
			public RadioButton radiobutton_pe;
			public RadioButton radiobutton_tr;
		};
		public struct T_Connector
		{
			public Int32 id_connector;
			public String name;
		};

		#endregion Data Types

		#region Fields

		private Int32 min_width_panel_vch_ = 100;
		private List<T_VirtualChannel> vch_ = new List<T_VirtualChannel>();
		private List<T_Connector> emitter_connector_list_ = new List<T_Connector>();
		private List<T_Connector> receiver_connector_list_ = new List<T_Connector>();
		private FormMain form_main_ = null;
		private bool gui_control_enabled_ = true;

		#endregion Fields

		#region Properties
		public bool GUIControlEnabled { get => gui_control_enabled_; set => gui_control_enabled_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Form_VirtualChannels(FormMain form_main)
		{
			form_main_ = form_main; 
			InitializeComponent();
			UpdateConnector();

			min_width_panel_vch_ = groupBox_AddVirtualChannel.Width;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannels()
		{
			int i, data_int, idx_vch, panel_width = 0;
			T_VirtualChannel item = new T_VirtualChannel();
			int n_vch = UTSCOPE.GetVirtualChannelsNumber();
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;

			vch_.Clear();
			while (panel_VCH.Controls.Count > 0) panel_VCH.Controls.RemoveAt(0);
			for (idx_vch = 0; idx_vch < n_vch; idx_vch++)
			{
				//id = UTSCOPE.GetRXVirtualChannel(idx_vch);
				item.idx_vch = idx_vch;

				item.panel = new Panel
				{
					Name = String.Format("vch.panel {0}", idx_vch),
					//BackColor = Color.Aqua,
					BorderStyle = BorderStyle.FixedSingle,
					TabIndex = 0,
					TabStop = false
				};
				panel_VCH.Controls.Add(item.panel);

				item.select = new CheckBox
				{
					Name = String.Format("vch.vch {0}", idx_vch),
					//Text = "Enabled",
					AutoSize = false,
					ForeColor = Color.Black,
					//Font = font_checkbox_,
					Location = new Point(0, 0)
				};
				item.panel.Controls.Add(item.select);

				item.select.Text = String.Format("VCH {0}", idx_vch);

				item.name = new TextBox
				{
					Name = String.Format("vch.name {0}", idx_vch),
					AutoSize = false,
					ForeColor = Color.Blue,
					BackColor = SystemColors.Control,
					ReadOnly = true,
					Location = new Point(0, 0)
				};
				item.panel.Controls.Add(item.name);
				//if ((item.name.Text = UTSCOPE.GetVirtualChannelName(idx_vch)) != "") item.select.Text += ": " + item.name;
				item.name.Text = UTSCOPE.GetVirtualChannelName(idx_vch);
				item.name.KeyPress += new KeyPressEventHandler(EditName_KeyPress);
				item.name.DoubleClick += new EventHandler(EditName_DoubleClick);

				item.label_tx_connector = new Label
				{
					Name = String.Format("vch.label_tx_connector {0}", idx_vch),
					AutoSize = true,
					Text = "TX",
					Font = new Font(Font.FontFamily, Font.Size, FontStyle.Bold),
				};
				item.panel.Controls.Add(item.label_tx_connector);

				item.tx_connector = new ComboBox
				{
					Name = String.Format("vch.tx_connector {0}", idx_vch),
					AutoSize = false,
					DropDownStyle = ComboBoxStyle.DropDownList,
					AutoCompleteMode = AutoCompleteMode.None,
				};
				item.panel.Controls.Add(item.tx_connector);
				UpdateComboBoxEmitterConnector(item.tx_connector);
				if ((data_int = EmitterConnectorToCombo(UTSCOPE.GetTXVirtualChannel(idx_vch))) < item.tx_connector.Items.Count) item.tx_connector.SelectedIndex = data_int;
				item.tx_connector.SelectedIndexChanged += new EventHandler(VirtualChannel_Changed);

				item.label_rx_connector = new Label
				{
					Name = String.Format("vch.label_rx_connector {0}", idx_vch),
					AutoSize = true,
					Text = "RX",
					Font = new Font(Font.FontFamily, Font.Size, FontStyle.Bold),
				};
				item.panel.Controls.Add(item.label_rx_connector);

				item.rx_connector = new ComboBox
				{
					Name = String.Format("vch.rx_connector {0}", idx_vch),
					AutoSize = false,
					DropDownStyle = ComboBoxStyle.DropDownList,
					AutoCompleteMode = AutoCompleteMode.None,					
				};
				item.panel.Controls.Add(item.rx_connector);
				UpdateComboBoxReceiverConnector(item.rx_connector);
				if ((data_int = ReceiverConnectorToCombo(UTSCOPE.GetRXVirtualChannel(idx_vch))) < item.rx_connector.Items.Count) item.rx_connector.SelectedIndex = data_int;
				item.rx_connector.SelectedIndexChanged += new EventHandler(VirtualChannel_Changed);

				item.radiobutton_pe = new RadioButton {Name = String.Format("vch.radiobutton_pe {0}", idx_vch), Text = "Pulse-Echo / Pitch-Catch", AutoSize = true, };
				item.panel.Controls.Add(item.radiobutton_pe);
				item.radiobutton_pe.CheckedChanged += new EventHandler(VirtualChannel_Changed);

				item.radiobutton_tr = new RadioButton { Name = String.Format("vch.radiobutton_tr {0}", idx_vch), Text = "Transmission", AutoSize = true, };
				item.panel.Controls.Add(item.radiobutton_tr);
				//item.radiobutton_tr.CheckedChanged += new EventHandler(VirtualChannel_Changed);

				item.radiobutton_tr.Checked = UTSCOPE.GetVirtualChannelMode(idx_vch) == 1;
				item.radiobutton_pe.Checked = !item.radiobutton_tr.Checked;

				item.panel.Height = Convert.ToInt32(TextRenderer.MeasureText(item.select.Text, item.select.Font).Height);
				item.panel.Width = item.select.Right + 5;
				item.panel.Location = new Point(5, idx_vch * item.panel.Height + 5);

				panel_width = panel_width < item.panel.Width ? item.panel.Width : panel_width;

				vch_.Add(item);
			}

			if (form_main_ != null) form_main_.UpdateVirtualChannels();

			ResizeVirtualChannels();

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannel(Int32 id_vch)
		{
			int data_int;
			int n_vch = UTSCOPE.GetVirtualChannelsNumber();
			bool gui_control_enabled = GUIControlEnabled;

			GUIControlEnabled = false;

			if (n_vch != panel_VCH.Controls.Count || id_vch < 0 || id_vch >= vch_.Count)
			{
				UpdateVirtualChannels();
				return;
			}

			vch_[id_vch].name.Text = UTSCOPE.GetVirtualChannelName(id_vch);
			if ((data_int = EmitterConnectorToCombo(UTSCOPE.GetTXVirtualChannel(id_vch))) < vch_[id_vch].tx_connector.Items.Count) 
				vch_[id_vch].tx_connector.SelectedIndex = data_int;
			if ((data_int = ReceiverConnectorToCombo(UTSCOPE.GetRXVirtualChannel(id_vch))) < vch_[id_vch].rx_connector.Items.Count) 
				vch_[id_vch].rx_connector.SelectedIndex = data_int;
			vch_[id_vch].radiobutton_tr.Checked = UTSCOPE.GetVirtualChannelMode(id_vch) == 1;
			vch_[id_vch].radiobutton_pe.Checked = !vch_[id_vch].radiobutton_tr.Checked;

			if (form_main_ != null) form_main_.UpdateVirtualChannel(id_vch);

			if (gui_control_enabled) GUIControlEnabled = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ResizeVirtualChannels()
		{
			int idx_vch, data_int, vch_height = 0, w_vch = 0, w_name = 0, w_tx_label = 0, w_tx_connector = 0, w_rx_label = 0, w_rx_connector = 0, w_pe = 0, w_tr = 0, width = 0, height = 0;

			for (idx_vch = 0; idx_vch < vch_.Count; idx_vch++)
			{
				data_int = Convert.ToInt32(TextRenderer.MeasureText(vch_[idx_vch].select.Text.ToString(), vch_[idx_vch].select.Font).Width) + 20;
				if (w_vch < data_int) w_vch = data_int;
				if (vch_height < vch_[idx_vch].select.Height) vch_height = vch_[idx_vch].select.Height;

				data_int = Convert.ToInt32(TextRenderer.MeasureText(vch_[idx_vch].name.Text.ToString(), vch_[idx_vch].name.Font).Width) + 20;
				if (w_name < data_int) w_name = data_int;
				if (vch_height < vch_[idx_vch].select.Height) vch_height = vch_[idx_vch].name.Height; 
				
				data_int = Convert.ToInt32(TextRenderer.MeasureText(vch_[idx_vch].label_tx_connector.Text, vch_[idx_vch].label_tx_connector.Font).Width);
				if (w_tx_label < data_int) w_tx_label = data_int;
				if (vch_height < vch_[idx_vch].label_tx_connector.Height) vch_height = vch_[idx_vch].label_tx_connector.Height;

				foreach (var item in vch_[idx_vch].tx_connector.Items)
				{
					data_int = Convert.ToInt32(TextRenderer.MeasureText(item.ToString(), vch_[idx_vch].tx_connector.Font).Width) + 20;
					if (w_tx_connector < data_int) w_tx_connector = data_int;
					if (vch_height < vch_[idx_vch].tx_connector.Height) vch_height = vch_[idx_vch].tx_connector.Height;
				}

				data_int = Convert.ToInt32(TextRenderer.MeasureText(vch_[idx_vch].label_rx_connector.Text, vch_[idx_vch].label_rx_connector.Font).Width);
				if (w_rx_label < data_int) w_rx_label = data_int;
				if (vch_height < vch_[idx_vch].label_rx_connector.Height) vch_height = vch_[idx_vch].label_rx_connector.Height;

				foreach (var item in vch_[idx_vch].rx_connector.Items)
				{
					data_int = Convert.ToInt32(TextRenderer.MeasureText(item.ToString(), vch_[idx_vch].rx_connector.Font).Width) + 20;
					if (w_rx_connector < data_int) w_rx_connector = data_int;
					if (vch_height < vch_[idx_vch].rx_connector.Height) vch_height = vch_[idx_vch].rx_connector.Height;
				}

				if (w_pe < vch_[idx_vch].radiobutton_pe.Width) w_pe = vch_[idx_vch].radiobutton_pe.Width;
				if (vch_height < vch_[idx_vch].radiobutton_pe.Height) vch_height = vch_[idx_vch].radiobutton_pe.Height;

				if (w_tr < vch_[idx_vch].radiobutton_tr.Width) w_tr = vch_[idx_vch].radiobutton_tr.Width;
				if (vch_height < vch_[idx_vch].radiobutton_tr.Height) vch_height = vch_[idx_vch].radiobutton_tr.Height;

				//if (w_pe < vch_[idx_vch].radiobutton_pe.Width) w_pe = data_int;
				//if (vch_height < vch_[idx_vch].radiobutton_pe.Height) vch_height = data_int;

				//if (w_tr < vch_[idx_vch].radiobutton_tr.Width) w_tr = data_int;
				//if (vch_height < vch_[idx_vch].radiobutton_tr.Height) vch_height = data_int;
			}

			foreach (T_VirtualChannel item in vch_)
			{
				item.panel.Height = vch_height + 6;

				item.select.Width = w_vch;
				item.select.Left = 5;
				item.select.Top = (item.select.Parent.Height - item.select.Height) / 2;

				item.name.Width = w_name; 
				item.name.Left = item.select.Right + 5;
				item.name.Top = (item.name.Parent.Height - item.name.Height) / 2;

				item.label_tx_connector.Width = w_tx_label;
				item.label_tx_connector.Left = item.name.Right + 5;
				item.label_tx_connector.Top = (item.label_tx_connector.Parent.Height - item.label_tx_connector.Height) / 2;

				item.tx_connector.Width = w_tx_connector;
				item.tx_connector.Left = item.label_tx_connector.Right + 5;
				item.tx_connector.Top = (item.tx_connector.Parent.Height - item.tx_connector.Height) / 2;

				item.label_rx_connector.Width = w_rx_label;
				item.label_rx_connector.Left = item.tx_connector.Right + 5;
				item.label_rx_connector.Top = (item.label_rx_connector.Parent.Height - item.label_rx_connector.Height) / 2;

				item.rx_connector.Width = w_rx_connector;
				item.rx_connector.Left = item.label_rx_connector.Right + 5;
				item.rx_connector.Top = (item.rx_connector.Parent.Height - item.rx_connector.Height) / 2;

				item.radiobutton_pe.Width = w_pe;
				item.radiobutton_pe.Left = item.rx_connector.Right + 5;
				item.radiobutton_pe.Top = (item.radiobutton_pe.Parent.Height - item.radiobutton_pe.Height) / 2;

				item.radiobutton_tr.Width = w_tr;
				item.radiobutton_tr.Left = item.radiobutton_pe.Right + 5;
				item.radiobutton_tr.Top = (item.radiobutton_tr.Parent.Height - item.radiobutton_tr.Height) / 2;

				item.panel.BorderStyle = BorderStyle.FixedSingle;
				item.panel.Width = item.radiobutton_tr.Right + 5;
				item.panel.Location = new Point(0, item.idx_vch * item.panel.Height);
				if (width < item.panel.Width) width = item.panel.Width;
				if (height < item.panel.Width) height = item.panel.Height;
			}
			panel_VCH.Width = width + 2;
			panel_VCH.Height = vch_.Count * height + 2;

			if (panel_VCH.Width > min_width_panel_vch_)
			{
				groupBox_AddVirtualChannel.Width = panel_VCH.Width;
				textBox_VCH.Width = groupBox_AddVirtualChannel.Width - textBox_VCH.Left - label_Name.Left;
				label_TXConnector.Left = label_Name.Left;
				comboBox_TXConnector.Left = label_TXConnector.Right + 5;
				label_RXConnector.Left = textBox_VCH.Right - (comboBox_RXConnector.Width + label_RXConnector.Width + 5);
				comboBox_RXConnector.Left = label_RXConnector.Right + 5;
				groupBox_Mode.Width = groupBox_AddVirtualChannel.Width - 2 * groupBox_Mode.Left;
				radioButton_PE.Left = (groupBox_Mode.Width - (radioButton_TR.Width + radioButton_TR.Width)) /3;
				radioButton_TR.Left = radioButton_PE.Right + radioButton_PE.Left;
				button_Add.Width = groupBox_AddVirtualChannel.Width - 2 * button_Add.Left;
				button_Delete.Width = button_Add.Width;
			}
			Width = panel_VCH.Right + 25;
			Height = panel_VCH.Bottom + 45;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		private void UpdateComboBoxEmitterConnector(ComboBox combo)
		{
			int i;

			combo.Items.Clear();
			if (emitter_connector_list_.Count >= 0)
			{
				for (i = 0; i < emitter_connector_list_.Count; i++)
					combo.Items.Add(emitter_connector_list_[i].name);
			}
			if (combo.Items.Count > 0) combo.SelectedIndex = 0;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		private void UpdateComboBoxReceiverConnector(ComboBox combo)
		{
			int i;

			combo.Items.Clear();
			if (receiver_connector_list_.Count >= 0)
			{
				for (i = 0; i < receiver_connector_list_.Count; i++)
					combo.Items.Add(receiver_connector_list_[i].name);
			}
			if (combo.Items.Count > 0) combo.SelectedIndex = 0;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		private void UpdateConnector()
		{
			int i, n_connector, data_int, width = 0;
			String str, str_header;
			T_Connector item = new T_Connector();

			emitter_connector_list_.Clear();
			receiver_connector_list_.Clear();
			n_connector = UTSCOPE.InfoUTConnectorsNumber();
			for (i = 0; i < n_connector; i++)
			{
				item.id_connector = i;
				str_header = "Connector(" + i.ToString() + "): ";
				if ((str = UTSCOPE.InfoUTChannelName(i)) != "") item.name = str_header + str;
				else item.name = str_header + "NONE";
				if (UTSCOPE.InfoUTChannelIsEmitter(i)) emitter_connector_list_.Add(item);
				if (UTSCOPE.InfoUTChannelIsReceiver(i)) receiver_connector_list_.Add(item);
			}
			UpdateComboBoxEmitterConnector(comboBox_TXConnector);
			UpdateComboBoxReceiverConnector(comboBox_RXConnector);
			foreach (var ch in comboBox_TXConnector.Items)
			{
				data_int = Convert.ToInt32(TextRenderer.MeasureText(ch.ToString(), comboBox_TXConnector.Font).Width) + 20;
				if (width < data_int) width = data_int;
			}
			comboBox_TXConnector.Width = width;

			UpdateComboBoxReceiverConnector(comboBox_RXConnector);
			foreach (var ch in comboBox_RXConnector.Items)
			{
				data_int = Convert.ToInt32(TextRenderer.MeasureText(ch.ToString(), comboBox_RXConnector.Font).Width) + 20;
				if (width < data_int) width = data_int;
			}
			comboBox_RXConnector.Width = width;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Int32 EmitterConnectorToCombo(Int32 id_connector)
		{
			int i, result = -1;

			for (i=0; result < 0 && i< emitter_connector_list_.Count; i++)
			{
				if (emitter_connector_list_[i].id_connector == id_connector) result = i;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Int32 ReceiverConnectorToCombo(Int32 id_connector)
		{
			int i, result = -1;

			for (i = 0; result < 0 && i < receiver_connector_list_.Count; i++)
			{
				if (receiver_connector_list_[i].id_connector == id_connector) result = i;
			}
			return result;
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void EditName_KeyPress(object sender, KeyPressEventArgs e)
		{
			TextBox text = (TextBox)sender;

			if (e.KeyChar == Convert.ToChar(Keys.Enter))
			{
				text.ReadOnly = true;
				text.BackColor = SystemColors.Control;
				text.ForeColor = Color.Blue;
			}
			else if (e.KeyChar == Convert.ToChar(Keys.Escape))
			{
				text.ReadOnly = true;
				text.BackColor = SystemColors.Control;
				text.ForeColor = Color.Blue;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void EditName_DoubleClick(object sender, EventArgs e)
		{
			TextBox text = (TextBox)sender;

			text.ReadOnly = false;
			text.ForeColor = Color.Red;
			text.BackColor = SystemColors.Window;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void VirtualChannel_Changed(object sender, EventArgs e)
		{
			bool acquiring = false;
			string str_id_vch = "";
			Int32 id_vch = -1, tx = 0, rx = 0;

			try
			{
				if (GUIControlEnabled)
				{
					GUIControlEnabled = false;

					if (form_main_ != null)
					{
						acquiring = !form_main_.Stoped;
						form_main_.StopPaint();
					}

					if (sender.GetType().Name == "RadioButton")
						str_id_vch = new String(((RadioButton)sender).Name.Where(Char.IsDigit).ToArray());
					else if (sender.GetType().Name == "ComboBox")
						str_id_vch = new String(((ComboBox)sender).Name.Where(Char.IsDigit).ToArray());

					if (str_id_vch != "" && Int32.TryParse(str_id_vch, NumberStyles.Any, CultureInfo.InvariantCulture, out id_vch) && id_vch >= 0 && id_vch < vch_.Count)
					{
						if (vch_[id_vch].tx_connector.SelectedIndex >= 0 && vch_[id_vch].tx_connector.SelectedIndex < emitter_connector_list_.Count) 
							tx = emitter_connector_list_[vch_[id_vch].tx_connector.SelectedIndex].id_connector;
						if (vch_[id_vch].rx_connector.SelectedIndex >= 0 && vch_[id_vch].rx_connector.SelectedIndex < receiver_connector_list_.Count) 
							rx = receiver_connector_list_[vch_[id_vch].rx_connector.SelectedIndex].id_connector;
						UTSCOPE.SetTXRXVirtualChannel(tx, rx, vch_[id_vch].radiobutton_tr.Checked ? 1 : 0, id_vch);
						UpdateVirtualChannel(id_vch);
					}
					else
					{
						foreach (T_VirtualChannel item in vch_)
						{
							if (vch_[id_vch].tx_connector.SelectedIndex > 0 && vch_[id_vch].tx_connector.SelectedIndex < emitter_connector_list_.Count)
								tx = emitter_connector_list_[vch_[id_vch].tx_connector.SelectedIndex].id_connector;
							if (vch_[id_vch].rx_connector.SelectedIndex > 0 && vch_[id_vch].rx_connector.SelectedIndex < receiver_connector_list_.Count)
								rx = receiver_connector_list_[vch_[id_vch].rx_connector.SelectedIndex].id_connector;
							UTSCOPE.SetTXRXVirtualChannel(tx, rx, item.radiobutton_tr.Checked ? 1 : 0, item.idx_vch);
						}
						UpdateVirtualChannels();
					}
					if (form_main_ != null)
					{
						if (acquiring) form_main_.Start();
					}
					GUIControlEnabled = true;
				}
			}
			catch (Exception ex) { Log.Msg(ex); }
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_Add_Click(object sender, EventArgs e)
		{
			bool acquiring = false;
			Int32 i, n_vch;

			if (form_main_ != null)
			{
				acquiring = !form_main_.Stoped;
				form_main_.StopPaint();
			}
			UTSCOPE.AddVirtualChannel(textBox_VCH.Text, comboBox_TXConnector.SelectedIndex, comboBox_RXConnector.SelectedIndex, radioButton_PE.Checked);
			n_vch = UTSCOPE.GetVirtualChannelsNumber();
			for (i = 0; i < n_vch; i++)
			{
				switch (UTSCOPE.ALOG_GetAmplifierType(i))
				{
					case 0:  UTSCOPE.ALOG_SetEnabled(false, i); break; // LIN
					case 1: UTSCOPE.ALOG_SetEnabled(true, i); break; // LOG
#if (_LOGARITHMIC)
					case 2: UTSCOPE.ALOG_SetEnabled(true, i); break; // DUAL
#endif
				}				
			}
			UpdateVirtualChannels();

			if (form_main_ != null)
			{
                form_main_.UpdateXMLIMG();
                if (acquiring) form_main_.Start();
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void button_Delete_Click(object sender, EventArgs e)
		{
			bool acquiring = false;
			Int32 offset = 0;

			if (form_main_ != null)
			{
				acquiring = !form_main_.Stoped;
				form_main_.StopPaint();
			}
			foreach (T_VirtualChannel item in vch_)
			{
				if (item.select.Checked)
				{
					UTSCOPE.DeleteVirtualChannel(item.idx_vch - offset);
					offset++;
				}
			}
			UpdateVirtualChannels();
            if (form_main_ != null)
            {
                form_main_.UpdateXMLIMG();
                if (acquiring) form_main_.Start();
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Form_Shown(object sender, EventArgs e)
		{
			UpdateVirtualChannels();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosed(object sender, FormClosedEventArgs e)
		{
			this.Dispose();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void Form_FormClosing(object sender, FormClosingEventArgs e)
		{
			this.Hide(); // hide the form instead of closing
			e.Cancel = true; // this cancels the close event.
		}

		#endregion Event Handlers
	}
}
