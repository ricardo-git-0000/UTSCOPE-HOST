using UTView.IMAGE;
using UTSCOPE_Wrapper;
using System;
using System.Windows.Forms;
using System.IO;
using System.Diagnostics;
using UTView.TOOLS;
using UTView.GUI;
using System.Collections.Generic;
using UTGraph.TOOLS;
using System.Drawing;
using System.Globalization;
using UTViewConnect;
using System.ComponentModel.Design;

namespace UTView
{
	public partial class FormMain : Form
	{
		#region Fields

		private static FormMain form_;
		FormComment form_comment_ = null;
		FormAcquisitionInfo form_acquisition_info_ = null;
		Form_VirtualChannels form_virtual_channels_ = null;
		FormConfigImageView form_image_view_ = null;
		FormUTConfig form_ut_config_ = null;
		FormUTConfig_1 form_ut_config_1_ = null;
		public FormScanConfig form_scan_config_ = null;
		FormScanConfig_OrionUT_1 form_scan_orion_ut_ = null;
        FormScanPlanningConfig form_scan_planning_config_ = null;
		FormEncoderCalibration form_encoder_calibration_ = null;
		FormVersion form_version_ = null;
		FormIncrementalSave form_incremental_save_ = null;
		Form_UTSCOPEServer form_ut_server_ = null;
		Form_UTSCOPEClient form_ut_client_ = null;
		Form_NetConfig form_net_config_ = null;
		Form_SWGateScanMeasure form_gate_scan_measures_ = null;
        Form_UTViewServer form_utview_server_ = null;
        Form_UTViewClient form_utview_client_ = null;
        //FormProgress form_progress_ = null;
        Panel panel_maximized_image_ = null;
		private String caption_ = null;

		private CPaintList paint_ = null;// new CPaintList();
		private String path_bin_ = @"BIN\";
		private String ip_ = @"192.168.2.10";
		private Int32 tcp_port_ = 5001;
		private Int32 udp_port_ = 6008;

		private String app_path_ = "";
		private String app_file_ = "";
		private String xml_ini_file_ = "";
		private String xml_app_config_file_ = "";
		private String xml_ut_config_file_ = "";
		private String xml_img_config_file_ = "";

		private XMLINIConfig xml_ini_ = null;
		private XMLAPPConfig xml_app_ = null;
		private XMLViewConfiguration xml_img_ = null;

		private bool focus_enabled_ = true;

		private WeifenLuo.WinFormsUI.Docking.DeserializeDockContent m_deserializeDockContent;
		private WeifenLuo.WinFormsUI.Docking.DockPanel dock_panel_ = null;

		private DockPanel_AcqParametersInformation form_acq_paramateres_information_;
		private bool stoped_ = true;

		private TabControlUtils tabControlUtils_ = null;

		private bool update_paint_signal_ = false;

		#endregion

		#region Properties
		public FormMain Instance { get => form_; }
		public String XMLFile_APP { get => xml_app_config_file_; }
		public XMLAPPConfig XMLAPP { get => xml_app_; }
		public String XMLFile_IMG { get => xml_img_config_file_; }
		public XMLViewConfiguration XMLIMG { get => xml_img_; }
		public String XMLFile_UT { get => xml_ut_config_file_; }
		public bool FocusEnabled { set => focus_enabled_ = value; }
		public bool Stoped { get => stoped_; }
		public Panel PanelAScan { get => paint_.PanelAScan; }
		public Panel PanelBScan { get => paint_.PanelBScan; }
		public Panel PanelCScan { get => paint_.PanelCScan; }
		public String StartAcquisitionFile { get; set; } = "";

		#endregion

		#region Private Methods

		#endregion Private Methods

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdateDataPaint(Int32 id_vch = -1)
		{
			if (paint_ != null)
			{
				paint_.UpdatePaint(id_vch);
			}
			if (form_ut_config_ != null) form_ut_config_.UpdateStatus();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdatePaint(Int32 id_vch = -1)
		{
			if (paint_ != null)
			{
				paint_.SetUpdateAppPaintFunctionEnabled(false, id_vch);
				paint_.Update(id_vch);
				paint_.Update_Gate();
				paint_.UpdatePaint(id_vch);
				//EnabledCScanView(UTSCOPE.GetScanAuxiliarEnabled());
				paint_.SetUpdateAppPaintFunctionEnabled(true, id_vch);
			}
			if (form_ut_config_ != null) form_ut_config_.UpdateStatus();
			return 0;
		}
        // -----------------------------------------------------------------------------
        /**
		 
		*/
        // -----------------------------------------------------------------------------
        private Int32 EndSavingFileAcquisitionFunction(String file_name)
        {
            form_utview_server_.SendCommand(Types.CMD_END_SAVE_ACQUISITION, file_name);
            return 0;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public new void Paint()
		{
			Int32 result = 0;

			if (UTSCOPE.GetEndScan() && UTSCOPE.Acquiring())
            {
				Stop();
				//if (StartAcquisitionFile != null)
				//{
    //                //MessageBox.Show("End of acquisition.", "Acquisition process", MessageBoxButtons.OK, MessageBoxIcon.Information);
    //                SaveFileAcquisition(StartAcquisitionFile, EndSavingFileAcquisitionFunction);
    //            }
    //            else
				//{
    //                if (!form_utview_server_.SendCommand(Types.CMD_END_ACQUISITION)) 
				//		MessageBox.Show("End of acquisition.", "Acquisition process", MessageBoxButtons.OK, MessageBoxIcon.Information);                    
    //            }
                return;
			}
			else if (paint_ != null)
			{
				if ((result = paint_.Acquire()) < 0) timer_Paint.Enabled = false;
				else if (paint_.Paint() < 0) timer_Paint.Enabled = false;
				if (result == 0 && !stoped_) Stop();
				UpdateStatusBar();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdateAcquisitionData(Int32 index_trg, Int32 index_aux, Int32 id_vch)
		{
			UpdateStatusBar(index_trg, index_aux, id_vch);
			if (form_acquisition_info_ != null) form_acquisition_info_.UpdateValue((UInt32)index_trg, (UInt32)index_aux, id_vch);
			return 0;
		}

		#endregion Public Methods

		void gmh_TheMouseMoved()
		{
			//if (focus_enabled_ && !ContainsFocus && CanFocus)
			//	Focus();
		}

		public FormMain()
		{
			// ---------- Pruebas socket ---------------------------------------------
			//sampleTcpUdpClient2 stc = new sampleTcpUdpClient2(clientType.TCP);
			//stc.sampleTcpClient2("127.0.0.1", "hola");

			//while (true)
			//	stc.Receive();

			//sampleTcpUdpClient2 suc = new sampleTcpUdpClient2(clientType.UDP);
			//suc.sampleUdpClient2(argv[1], argv[2]);
			//Console.WriteLine("The UDP server is disconnected.");
			// ---------- Pruebas socket ---------------------------------------------




			// dockPanel
			dock_panel_ = new WeifenLuo.WinFormsUI.Docking.DockPanel
			{
				//Dock = DockStyle.Fill,
				Dock = DockStyle.Right,
				//Location = new System.Drawing.Point(438, 55),
				Name = "dockPanel",
				//Size = new System.Drawing.Size(848, 395),
				Width = 20,
				Visible = false,
				TabIndex = 9
			};
			this.Controls.Add(dock_panel_);

			panel_maximized_image_ = new Panel
			{
				Name = "panel_maximized_image_",
				Dock = DockStyle.Fill,
				Visible = false,
			};
			this.Controls.Add(panel_maximized_image_);

			GlobalMouseHandler gmh = new GlobalMouseHandler();
			gmh.TheMouseMoved += new MouseMovedEvent(gmh_TheMouseMoved);
			Application.AddMessageFilter(gmh);
			InitializeComponent();

			m_deserializeDockContent = new WeifenLuo.WinFormsUI.Docking.DeserializeDockContent(GetContentFromPersistString);

			//form_acq_paramateres_information_ = new Form_AcqParametersInformation();
			form_acq_paramateres_information_ = new DockPanel_AcqParametersInformation();
			//form_acq_paramateres_information_ = new DummyPropertyWindow();

			form_ = this;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool TabAScanVisible()
		{
			return tabControl.TabPages.Contains(tabPage_AScanSignal);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool TabBScanVisible()
		{
			return tabControl.TabPages.Contains(tabPage_BScanImage);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetUnit(String data)
		{
			if (paint_ != null) paint_.SetUnit(data);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdatePaintSignal(bool update = false)
		{
			if (update || UTSCOPE.Acquiring())
			{
				if (paint_ != null)
				{
					paint_.UpdateSignal();
					paint_.Update_Gate();
					//EnabledCScanView(UTSCOPE.GetScanAuxiliarEnabled());
				}
				update_paint_signal_ = false;
			}
			else update_paint_signal_ = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool ScanAuxiliarEnabled()
		{
			return UTSCOPE.GetAuxiliarAxisEnabled();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		void UpdateStatusBar()
		{
			float encoder_0_position, encoder_1_position;
			Int32 encoder_0_steps, encoder_1_steps;
			UInt32 encoder_0_index, encoder_1_index, data_uint32;
			Int32 index_trg, index_aux;

			if (UTSCOPE.Acquiring())
			{
				encoder_0_position = UTSCOPE.GetLastEncoderPosition(0, 0);
				encoder_0_steps = UTSCOPE.GetLastEncoderSteps(0, 0);
				encoder_0_index = UTSCOPE.GetLastEncoderIndex(0, 0);
				encoder_1_position = UTSCOPE.GetLastEncoderPosition(1, 0);
				encoder_1_steps = UTSCOPE.GetLastEncoderSteps(1, 0);
				encoder_1_index = UTSCOPE.GetLastEncoderIndex(1, 0);
			}
			else
			{
				index_trg = paint_.GetAScanIndex();
				index_aux = paint_.GetBScanIndex();
				encoder_0_position = UTSCOPE.GetBufferScanEncoderDistance(0, index_trg, index_aux);
				encoder_0_steps = UTSCOPE.GetBufferScanEncoder(0, index_trg, index_aux);
				encoder_0_index = UTSCOPE.GetBufferScanEncoderIndex(0, index_trg, index_aux);
				encoder_1_position = UTSCOPE.GetBufferScanEncoderDistance(1, index_trg, index_aux);
				encoder_1_steps = UTSCOPE.GetBufferScanEncoder(1, index_trg, index_aux);
				encoder_1_index = UTSCOPE.GetBufferScanEncoderIndex(1, index_trg, index_aux);
			}

			switch (UTSCOPE.GetTriggerSource())
			{
				case 0: toolStripStatusLabel_Trigger.Text = "Trigger SOFTWARE"; break;
				case 1: toolStripStatusLabel_Trigger.Text = "Trigger EXTERNAL"; break;
				case 2: toolStripStatusLabel_Trigger.Text = "Trigger PRF"; break;
				case 3: toolStripStatusLabel_Trigger.Text = "Trigger ENCODER"; break;
			}

			toolStripStatusLabel_Encoder_A.Text = String.Format("Encoder A: {0:0.##} mm ({1} steps) - Index: {2}", encoder_0_position, encoder_0_steps, encoder_0_index);
			toolStripStatusLabel_Encoder_B.Text = String.Format("Encoder B: {0:0.##} mm ({1} steps) - Index: {2}", encoder_1_position, encoder_1_steps, encoder_1_index);

			if (toolStripStatusLabel_TriggerErrorsValue.Visible)
			{
				data_uint32 = UTSCOPE.GetTriggerErrorPRFCounter() + UTSCOPE.GetTriggerErrorNoArmedCounter() + UTSCOPE.GetTriggerErrorNoMemoryCounter();
				toolStripStatusLabel_TriggerErrorsValue.Text = String.Format("{0} Errors", data_uint32);
				if (data_uint32 > 0) toolStripStatusLabel_TriggerErrorsValue.ForeColor = Color.Red;
				else toolStripStatusLabel_TriggerErrorsValue.ForeColor = Color.Green;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		void UpdateStatusBar(Int32 index_trg, Int32 index_aux, Int32 id_vch)
		{
			float encoder_0_position, encoder_1_position;
			Int32 encoder_0_steps, encoder_1_steps;
			UInt32 encoder_0_index, encoder_1_index, data_uint32;

			if (id_vch == 0)
			{
				encoder_0_position = UTSCOPE.GetBufferScanEncoderDistance(0, index_trg, index_aux);
				encoder_0_steps = UTSCOPE.GetBufferScanEncoder(0, index_trg, index_aux);
				encoder_0_index = UTSCOPE.GetBufferScanEncoderIndex(0, index_trg, index_aux);
				encoder_1_position = UTSCOPE.GetBufferScanEncoderDistance(1, index_trg, index_aux);
				encoder_1_steps = UTSCOPE.GetBufferScanEncoder(1, index_trg, index_aux);
				encoder_1_index = UTSCOPE.GetBufferScanEncoderIndex(1, index_trg, index_aux);
				toolStripStatusLabel_Encoder_A.Text = String.Format("Encoder A: {0:0.##} mm ({1} steps) - Index: {2}", encoder_0_position, encoder_0_steps, encoder_0_index);
				toolStripStatusLabel_Encoder_B.Text = String.Format("Encoder B: {0:0.##} mm ({1} steps) - Index: {2}", encoder_1_position, encoder_1_steps, encoder_1_index);
			}

			switch (UTSCOPE.GetTriggerSource())
			{
				case 0: toolStripStatusLabel_Trigger.Text = "Trigger SOFTWARE"; break;
				case 1: toolStripStatusLabel_Trigger.Text = "Trigger EXTERNAL"; break;
				case 2: toolStripStatusLabel_Trigger.Text = "Trigger PRF"; break;
				case 3: toolStripStatusLabel_Trigger.Text = "Trigger ENCODER"; break;
			}

			if (toolStripStatusLabel_TriggerErrorsValue.Visible)
			{
				data_uint32 = UTSCOPE.GetTriggerErrorPRFCounter() + UTSCOPE.GetTriggerErrorNoArmedCounter() + UTSCOPE.GetTriggerErrorNoMemoryCounter();
				toolStripStatusLabel_TriggerErrorsValue.Text = String.Format("{0} Errors", data_uint32);
				if (data_uint32 > 0) toolStripStatusLabel_TriggerErrorsValue.ForeColor = Color.Red;
				else toolStripStatusLabel_TriggerErrorsValue.ForeColor = Color.Green;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdatePaint_SWGateColor(Color color, Int32 id_gate)
		{
			if (paint_ != null) paint_.SWGate_Color(color, id_gate);// Update_GateStyle();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdatePaint_HWGateColor(Color color, Int32 id_gate)
		{
			if (paint_ != null) paint_.HWGate_Color(color, id_gate);// Update_GateStyle();
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void LoadFileConfig(String file)
        {
            if (file != "" && UTSCOPE.LoadFileConfig(file) >= 0)
			{
                if (form_virtual_channels_ != null) form_virtual_channels_.UpdateVirtualChannels();
                else UpdateVirtualChannels();
                //UTSCOPE.PrintFileConfig(Path.ChangeExtension(openFileDialog.FileName, ".TXT"));
                if (form_image_view_ != null) form_image_view_.LoadXML();
                MessageBox.Show("Config File Loaded Successfully", "Load Config", MessageBoxButtons.OK, MessageBoxIcon.Information);
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void LoadFileAcquisition(String file)
        {
			if (file != "")
			{
				//var fi = new FileInfo(file.ToUpper());
				//if (fi.Extension == ".ACQ")
				//{
				//	StopPaint();
				//	UTSCOPE.LoadACQFileAcquisition(file);

    //                UTSCOPE.PrintFileConfig(Path.ChangeExtension(openFileDialog.FileName, ".TXT"));

    //                if (form_virtual_channels_ != null) form_virtual_channels_.UpdateVirtualChannels();
    //                else UpdateVirtualChannels();
    //                if (form_image_view_ != null) form_image_view_.LoadXML();

    //                Text = caption_ + "   " + openFileDialog.FileName;
    //                paint_.UpdatePaint();
    //                if (form_gate_scan_measures_ != null) form_gate_scan_measures_.IncIndexFile();
    //            }
    //            else
				//{
					Stop();
					UTSCOPE.LoadFileAcquisition(file, EndLoadingFileAcquisition);
				//}
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void SaveFileAcquisition(String file, Func<String, Int32> end_function = null)
		{
			Int32 max_names_exists = 50;
			String path, str = file;
			bool flag = false;

            if (file != "")
			{
				file = Path.ChangeExtension(file, ".bin");
                if (File.Exists(file))
                {
					if (end_function != null)
					{
                        path = Path.GetDirectoryName(file) + "\\";
						for (Int32 i = 1; !flag && i<max_names_exists; i++)
						{
                            str = Path.GetFileNameWithoutExtension(file) + String.Format("_{0}", i);
                            str = path + Path.ChangeExtension(str, ".bin");
							flag = !File.Exists(str);
                        }
						if (!flag)
						{
							if (MessageBox.Show("File " + file + " already exsist, do you want to replace it?",
								"Save Acquisition File", MessageBoxButtons.YesNo) == DialogResult.No)
								return;
						}
						else file = str;
						UTSCOPE.SaveFileAcquisition(Path.ChangeExtension(file, ".bin"), end_function);
                    }
                    else
					{
                        if (MessageBox.Show("File " + file + " already exsist, do you want to replace it?",
                            "Save Acquisition File", MessageBoxButtons.YesNo) == DialogResult.No)
                            return;
                    }
                }
                else UTSCOPE.SaveFileAcquisition(Path.ChangeExtension(file, ".bin"), end_function);
				StartAcquisitionFile = "";
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void EnabledVerticalAScan(bool data)
		{
			paint_.EnabledVerticalAScan(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool EnabledVerticalAScan()
		{
			return paint_.EnabledVerticalAScan();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EnabledCScanTabs(bool data)
		{
			paint_.EnabledCScanTabs(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool EnabledCScanTabs()
		{
			return paint_.EnabledCScanTabs();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EnabledAScanMultipleRows(bool data)
		{
			paint_.EnabledAScanMultipleRows(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool EnabledAScanMultipleRows()
		{
			return paint_.GetEnabledAScanMultipleRows;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledMaximizedImage(Int32 id_vch, Int32 image_type)
		{
			paint_.EnabledMaximizedImage(panel_maximized_image_, id_vch, image_type);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void DisabledMaximizedImage()
		{
			if (paint_ != null) paint_.DisabledMaximizedImage(panel_maximized_image_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void UpdateXML(ref XMLAPPConfig xml)
		//{
		//	if (xml != null)
		//	{
		//		xml.Set_FormConfig(Constants.gui_ASCAN_ROWS, EnabledAScanMultipleRows() ? 1 : 0);
		//		xml.Set_FormConfig(Constants.gui_BSCAN_VERTICAL_ASCAN, EnabledVerticalAScan() ? 1 : 0);
		//		xml.Set_FormConfig(Constants.gui_CSCAN_TABS, EnabledCScanTabs() ? 1 : 0);				
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannels()
		{
			Int32 i, n_vch = UTSCOPE.GetVirtualChannelsNumber();

			if (form_ut_config_ != null) form_ut_config_.UpdateVirtualChannels();
			if (form_ut_config_1_ != null) form_ut_config_1_.UpdateVirtualChannels();
			if (form_acquisition_info_ != null) form_acquisition_info_.Create_HW();

			paint_.Remove();
			for (i = n_vch - 1; i >= 0; i--)
			{
				paint_.Add(new CPaint(XMLFile_APP, XMLFile_IMG, i, paint_.View));
			}
			UpdateVirtualChannelsPosition();
			if (n_vch > 1) checkBox_AssociatedCursors.Enabled = true;
			else
			{
				checkBox_AssociatedCursors.Checked = false;
				checkBox_AssociatedCursors.Enabled = false;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannel(Int32 id_vch)
		{
			Int32 i, n_vch = UTSCOPE.GetVirtualChannelsNumber();
			bool flag_found = false;

			if (n_vch != paint_.VCH.Count || id_vch < 0)
			{
				UpdateVirtualChannels();
				return;
			}
			for (i = 0; !flag_found && i < paint_.VCH.Count; i++)
			{
				if (paint_.VCH[i].IdVCH == id_vch)
				{
					paint_.VCH[i].Update();
					flag_found = true;
				}
			}
			//if (form_ut_config_ != null) form_ut_config_.UpdateVirtualChannels();
			//if (form_ut_config_1_ != null) form_ut_config_1_.UpdateVirtualChannels();
			if (form_ut_config_ != null) form_ut_config_.UpdateVirtualChannels();
			if (form_ut_config_1_ != null) form_ut_config_1_.UpdateVirtualChannels();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void UpdateVirtualChannelsPosition()
		{
			int data_int = 0;
			XMLAPPConfig xml = new XMLAPPConfig(xml_app_config_file_);

			paint_.UpdateVirtualChannelsPosition();
			if (paint_.PanelAScan != null) panel_AScan_H.Controls.Add(paint_.PanelAScan);
			if (paint_.PanelBScan != null) panel_BScan.Controls.Add(paint_.PanelBScan);
			if (paint_.PanelCScan != null) panel_CScan.Controls.Add(paint_.PanelCScan);

			if (xml.Get_ViewConfig(Constants.gui_ASCAN_ROWS, out data_int))
				EnabledAScanMultipleRows(data_int == 1 ? true : false);

			if (xml.Get_ViewConfig(Constants.gui_BSCAN_VERTICAL_ASCAN, out data_int))
				EnabledVerticalAScan(data_int == 1 ? true : false);

			if (xml.Get_ViewConfig(Constants.gui_CSCAN_TABS, out data_int))
				EnabledCScanTabs(data_int == 1 ? true : false);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdatePaint_Gate()
		{
			if (paint_ != null) paint_.Update_Gate();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdatePaint_TGC()
		{
			if (paint_ != null) paint_.Update_TGC();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateXMLIMG()
		{
			if (xml_img_ != null)
			{
				xml_img_.ClearFile();
				if (paint_ != null) paint_.UpdateXML(ref xml_img_);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Pause()
		{
			UTSCOPE.Pause();
			button_Pause_Continue.Text = "Continue";
            form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_PAUSED);
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public Int32 Continue(int auxiliary_start_index = 0)
        {
			if (!UTSCOPE.Acquiring()) return 0;
            UTSCOPE.SetAuxiliaryStartIndex(auxiliary_start_index);
            UTSCOPE.Continue();
            button_Pause_Continue.Text = "Pause";
            form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_READY);
            return 0;
        }
        //public void Continue()
        //{
        //    UTSCOPE.Continue();
        //    button_Pause_Continue.Text = "Pause";
        //    form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_READY);
        //}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public Int32 StartAcquisition(int auxiliary_start_index, bool stop, bool progress, String acquisition_file)
        {
            Int32 n_samples, n_ascan;
            float mem_size;
            String mem_unit;

            StartAcquisitionFile = acquisition_file;

			if (UTSCOPE.Acquiring())
			{
				if (stop) StopAcquisition();
				else
				{
                    UTSCOPE.SetAuxiliaryStartIndex(auxiliary_start_index);
                    UTSCOPE.Continue();
                    button_Pause_Continue.Text = "Pause";
                    form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_READY);
                    return 0;
                }
            }

            numericUpDown_OffsetLine.Enabled = UTSCOPE.GetScanLinesAuxiliar() > 1;
            if (UTSCOPE.GetScanLinesAuxiliar() == 1 && UTSCOPE.GetTriggerSource() != 3) UTSCOPE.SetLeftShift(true);
            else UTSCOPE.SetLeftShift(false);
            n_ascan = UTSCOPE.GetScanLinesTrigger();
            n_samples = UTSCOPE.GetAScanDataNumber();
            mem_size = n_ascan * n_samples * 2;

            using (var back_ground_worker = progress ? new CBackgroundWorker("Starting...") : null)
            {
                if (mem_size > 1000000000)
                {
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

                    MessageBox.Show(String.Format("SITAU Memory Size Overflow: {0:0.0} {1}", mem_size, mem_unit), "Start Acquisition Error", MessageBoxButtons.OK, MessageBoxIcon.Error);

                    UTSCOPE.Stop();
                    startToolStripMenuItem.Text = "Start";
                    toolStripButton_StartStop.Image = Properties.Resources.run_16;
                    stoped_ = true;
                    if (paint_ != null) paint_.SelectCursos_Visible(true);
                    timer_Paint.Enabled = false;
                    if (form_acquisition_info_ != null) form_acquisition_info_.Stop();
                }
                else
                {
                    paint_.Reset();
                    UTSCOPE.StartMode(0, auxiliary_start_index);
                    startToolStripMenuItem.Text = "Stop";
                    button_Pause_Continue.Text = "Pause";
                    toolStripButton_StartStop.Image = Properties.Resources.stop_16;
                    stoped_ = false;
                    UpdatePaint();
                    if (paint_ != null) paint_.SelectCursos_Visible(false);
                    timer_Paint.Enabled = true;
                    if (form_acquisition_info_ != null) form_acquisition_info_.Start();
                    form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_READY);
                }
                if (back_ground_worker != null) back_ground_worker.Close();
            }
            toolStripButton_StartStop.Text = startToolStripMenuItem.Text;
            Text = caption_;
            if (form_gate_scan_measures_ != null) form_gate_scan_measures_.IncIndexFile();
            return 0;
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void StopAcquisition(bool progress = true)
        {
            bool acquiring = UTSCOPE.Acquiring();

            using (var back_ground_worker = progress ? new CBackgroundWorker("Stopping...") : null)
            {
                UTSCOPE.Stop();
                startToolStripMenuItem.Text = "Start";
                toolStripButton_StartStop.Image = Properties.Resources.run_16;
                stoped_ = true;
                if (back_ground_worker != null) back_ground_worker.Close();
            }
            if (acquiring && checkBox_AutoSave.Checked && form_incremental_save_ != null) form_incremental_save_.Save();
            if (paint_ != null) paint_.SelectCursos_Visible(true);
            timer_Paint.Enabled = false;
            paint_.UpdatePaint();

            if (StartAcquisitionFile != null)
            {
                SaveFileAcquisition(StartAcquisitionFile, EndSavingFileAcquisitionFunction);
            }
            else
            {
                if (!form_utview_server_.SendCommand(Types.CMD_END_ACQUISITION))
                    MessageBox.Show("End of acquisition.", "Acquisition process", MessageBoxButtons.OK, MessageBoxIcon.Information);
            }
            button_Pause_Continue.Text = "Pause";
            form_utview_server_.SendCommand(Types.CMD_WR_STATUS, Types.CMD_ARG_STOPPED);
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public Int32 Start(bool progress = true, String acquisition_file="")
		{
			Int32 n_samples, n_ascan;
			float mem_size;
			String mem_unit;

			StartAcquisitionFile = acquisition_file;

            numericUpDown_OffsetLine.Enabled = UTSCOPE.GetScanLinesAuxiliar() > 1;
            if (UTSCOPE.GetScanLinesAuxiliar() == 1 && UTSCOPE.GetTriggerSource() != 3) UTSCOPE.SetLeftShift(true);
			else UTSCOPE.SetLeftShift(false);
			n_ascan = UTSCOPE.GetScanLinesTrigger();
			n_samples = UTSCOPE.GetAScanDataNumber();
			mem_size = n_ascan * n_samples * 2;
			if (UTSCOPE.Acquiring()) Stop();
			else
			{
				using (var back_ground_worker = progress ? new CBackgroundWorker("Starting...") : null)
				{
					if (mem_size > 1000000000)
					{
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

						MessageBox.Show(String.Format("SITAU Memory Size Overflow: {0:0.0} {1}", mem_size, mem_unit), "Start Acquisition Error", MessageBoxButtons.OK, MessageBoxIcon.Error);

						UTSCOPE.Stop();
						startToolStripMenuItem.Text = "Start";
						toolStripButton_StartStop.Image = Properties.Resources.run_16;
						stoped_ = true;
						if (paint_ != null) paint_.SelectCursos_Visible(true);
						timer_Paint.Enabled = false;
						if (form_acquisition_info_ != null) form_acquisition_info_.Stop();
					}
					else
					{
						//UpdatePaint();
						paint_.Reset();
						//if (UTSCOPE.GetTriggerSource() == 1) UTSCOPE.ACQ_StartPRF();
						//else UTSCOPE.StartMode(0);
						UTSCOPE.StartMode(0);
						startToolStripMenuItem.Text = "Stop";
						toolStripButton_StartStop.Image = Properties.Resources.stop_16;
						stoped_ = false;
						UpdatePaint();
						if (paint_ != null) paint_.SelectCursos_Visible(false);
						timer_Paint.Enabled = true;
						if (form_acquisition_info_ != null) form_acquisition_info_.Start();
					}
					if (back_ground_worker != null) back_ground_worker.Close();
				}
			}
			toolStripButton_StartStop.Text = startToolStripMenuItem.Text;
			//timer_Paint.Enabled = true;
			//timer_Acquire.Enabled = true;
			Text = caption_;
			if (form_gate_scan_measures_ != null) form_gate_scan_measures_.IncIndexFile();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Stop(bool progress = true)
		{
			bool acquiring = UTSCOPE.Acquiring();

			using (var back_ground_worker = progress ? new CBackgroundWorker("Stopping...") : null)
			{
				UTSCOPE.Stop();
				startToolStripMenuItem.Text = "Start";
				toolStripButton_StartStop.Image = Properties.Resources.run_16;
				stoped_ = true;
				if (back_ground_worker != null) back_ground_worker.Close();
			}
			if (acquiring && checkBox_AutoSave.Checked && form_incremental_save_ != null) form_incremental_save_.Save();
			if (paint_ != null) paint_.SelectCursos_Visible(true);
			timer_Paint.Enabled = false;
			paint_.UpdatePaint();

			if (StartAcquisitionFile != null)
			{
				//MessageBox.Show("End of acquisition.", "Acquisition process", MessageBoxButtons.OK, MessageBoxIcon.Information);
				SaveFileAcquisition(StartAcquisitionFile, EndSavingFileAcquisitionFunction);
			}
			else
			{
				if (!form_utview_server_.SendCommand(Types.CMD_END_ACQUISITION))
					MessageBox.Show("End of acquisition.", "Acquisition process", MessageBoxButtons.OK, MessageBoxIcon.Information);
			}
		}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void StopPaint()
		{
			if (!Stoped) Stop();
			timer_Paint.Enabled = false;
			//paint_.UpdatePaint();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void StartPaint()
		{
			timer_Paint.Enabled = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void StartPaint(bool stoped, bool update = false)
		{
			if (update) UpdatePaint();
			if (!stoped) Start(false);
			//timer_Paint.Enabled = true;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateImageView()
		{
			if (form_image_view_ != null) form_image_view_.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledAScanView(bool data)
		{
			try
			{
				if (data) tabControlUtils_.ShowPage(tabPage_AScanSignal);
				else tabControlUtils_.HidePage(tabPage_AScanSignal);
				paint_.PanelAScan.Visible = data;
				splitContainer.Panel1Collapsed = tabControl.TabPages.Count == 0;
#if (_CScan)
				splitContainer.Panel2Collapsed = !paint_.PanelCScan.Visible;
#else
				splitContainer.Panel2Collapsed = true;
#endif
			}
			finally
			{
				UpdateImageView();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledBScanView(bool data)
		{
			try
			{
				if (data) tabControlUtils_.ShowPage(tabPage_BScanImage);
				else tabControlUtils_.HidePage(tabPage_BScanImage);
				paint_.PanelBScan.Visible = data;
				splitContainer.Panel1Collapsed = tabControl.TabPages.Count == 0;
#if (_CScan)
				splitContainer.Panel2Collapsed = !paint_.PanelCScan.Visible;
#else
				splitContainer.Panel2Collapsed = true;
#endif
			}
			finally
			{
				UpdateImageView();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledCScanView(bool data)
		{
			//if (!ScanAuxiliarEnabled()) data = false;
            try
            {
#if (_CScan)
                splitContainer.Panel2Collapsed = !data;
                splitContainer.Panel1Collapsed = tabControl.TabPages.Count == 0;
                paint_.PanelCScan.Visible = data;
                paint_.UpdateVirtualChannelsCScanPosition();
#else
			splitContainer.Panel2Collapsed = true;
			if (paint_ != null && paint_.PanelCScan != null)
				paint_.PanelCScan.Visible = false;
#endif
            }
            finally
            {
                UpdateImageView();
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private WeifenLuo.WinFormsUI.Docking.IDockContent GetContentFromPersistString(string persistString)
		{
			throw new NotImplementedException();
		}

		private void FormMain_Load(object sender, EventArgs e)
		{
			String str, app_file_name;
			Int32 data_int, i, n_vch;

			app_file_ = Process.GetCurrentProcess().MainModule.FileName;
			app_file_name = Path.GetFileNameWithoutExtension(app_file_);
			xml_ini_file_ = Path.ChangeExtension(app_path_ + app_file_name + "_INI", ".XML");
			if (!File.Exists(xml_ini_file_))
			{
				xml_ini_ = new XMLINIConfig();
				xml_ini_.CreateFile(xml_ini_file_);
			}
			else xml_ini_ = new XMLINIConfig(xml_ini_file_);

			if (xml_ini_.Get_APPConfig(Constants.app_LOG_FILES_PATH, out str) && str != null && str != "")
			{
				UTSCOPE.SetFileLogPath(str);
				if (str.Length > 2)
				{
					if (String.Compare(str, str.Length - 2, "\\", 0, 2) != 0) app_path_ = str + "\\";
				}
				else app_path_ = str + "\\";
			}
			else app_path_ = Path.GetDirectoryName(app_file_) + "\\";

			if (xml_ini_.Get_APPConfig(Constants.app_LOG_FILES_ENABLED, out data_int))
			{
				UTSCOPE.SetFileLogEnabled(data_int == 1);
			}

            if (xml_ini_.Get_APPConfig(Constants.app_ACQ_FILE_SCANNING_ENABLED, out data_int))
            {
                UTSCOPE.SetFileScanDataEnabled(data_int == 1);
            }
            
			xml_app_config_file_ = Path.ChangeExtension(app_path_ + app_file_name + "_APP", ".XML");
			xml_img_config_file_ = Path.ChangeExtension(app_path_ + app_file_name + "_IMG", ".XML");
			xml_ut_config_file_ = Path.ChangeExtension(app_path_ + app_file_name + "_UT", ".XML");

			if (!File.Exists(xml_app_config_file_))
			{
				xml_app_ = new XMLAPPConfig();
				xml_app_.CreateFile(xml_app_config_file_);
			}
			else xml_app_ = new XMLAPPConfig(xml_app_config_file_);

			paint_ = new CPaintList(xml_img_config_file_);
			paint_.SetStopStartAction(StopPaint, StartPaint);
			paint_.APP_UpdateAcquisitionData(UpdateAcquisitionData);

			if (xml_ini_.Get_APPConfig(Constants.app_HARDWARE_ENABLED, out data_int))
				UTSCOPE.SetNoHardware(data_int == 1 ? 0 : 1);

			if (xml_ini_.Get_APPConfig(Constants.app_IP_ADDRESS, out str) && str != null && str != "")
				ip_ = str;
			if (xml_ini_.Get_APPConfig(Constants.app_TCP_PORT, out data_int))
				tcp_port_ = data_int;
			if (xml_ini_.Get_APPConfig(Constants.app_UDP_PORT, out data_int))
				udp_port_ = data_int;

			if (!File.Exists(xml_img_config_file_))
			{
				xml_img_ = new XMLViewConfiguration();
				xml_img_.CreateFile(xml_img_config_file_);
				xml_img_.FileName = xml_img_config_file_;
			}
			else xml_img_ = new XMLViewConfiguration(xml_img_config_file_);

			// CONECTANDO CON EL SISTEMA
			if (UTSCOPE.OpenSys(ip_, tcp_port_, udp_port_) < 0)
			{
				UTSCOPE.SetNoHardware(1);
				if (UTSCOPE.OpenSys(ip_, tcp_port_, udp_port_) < 0)
					return;
			}
			data_int = UTSCOPE.InfoBandwidthSystem();
			if (data_int == 1) Text += " [Low Frequency]";
			else if (data_int == 2) Text += " [Std. Frequency]";

			UTSCOPE.LoadFileConfig(Path.ChangeExtension(xml_ut_config_file_, ".utc"));

#if !(_BScan)
			tabControl.TabPages.Remove(tabPage_BScanImage);
#endif
#if !(_CScan)
			UTSCOPE.SetScanAuxiliarEnabled(0);
			UTSCOPE.SetScanLengthAuxiliar(1);
			UTSCOPE.SetScanResolutionAuxiliar(1);
#endif
#if (!_BScan && !_CScan)
			UTSCOPE.SetScanLengthTrigger(1);
			UTSCOPE.SetScanResolutionTrigger(1);
#endif
			n_vch = UTSCOPE.GetVirtualChannelsNumber();
			for (i = 0; i < n_vch; i++)
			{
				switch (UTSCOPE.ALOG_GetAmplifierType(i))
				{
					case 0: UTSCOPE.ALOG_SetEnabled(false, i); break; // LIN
					case 1: UTSCOPE.ALOG_SetEnabled(true, i); break; // LOG
#if (_LOGARITHMIC)
					case 2: UTSCOPE.ALOG_SetEnabled(true, i); break; // DUAL
#endif
				}
			}

			//timer_Paint.Enabled = true;

			string configFile = Path.Combine(Path.GetDirectoryName(Application.ExecutablePath), "DockPanel.config");

			if (File.Exists(configFile))
				dock_panel_.LoadFromXml(configFile, m_deserializeDockContent);

			form_virtual_channels_ = new Form_VirtualChannels(this);
			form_image_view_ = new FormConfigImageView(this);

			if (xml_app_.Get_APPConfig(Constants.app_ADVANCED_MENU, out data_int))
			{
				if (data_int == 1) form_ut_config_ = new FormUTConfig(this);
				else form_ut_config_1_ = new FormUTConfig_1(this);
			}
			else form_ut_config_ = new FormUTConfig(this);

			form_scan_planning_config_ = new FormScanPlanningConfig();
			form_encoder_calibration_ = new FormEncoderCalibration();
			form_scan_config_ = new FormScanConfig(this, form_scan_planning_config_, form_encoder_calibration_);
            form_scan_orion_ut_ = new FormScanConfig_OrionUT_1(this);
            form_version_ = new FormVersion(this);
			form_incremental_save_ = new FormIncrementalSave(this);
			//form_progress_ = new FormProgress();
			form_comment_ = new FormComment();
			form_acquisition_info_ = new FormAcquisitionInfo(this);
			form_ut_server_ = new Form_UTSCOPEServer(this);
			form_ut_client_ = new Form_UTSCOPEClient();
			form_net_config_ = new Form_NetConfig();

			form_gate_scan_measures_ = new Form_SWGateScanMeasure();
			form_gate_scan_measures_.GetAScanIndex = paint_.GetAScanIndex;

			form_utview_server_ = new Form_UTViewServer(this);
			form_utview_client_ = new Form_UTViewClient();

            UpdateVirtualChannels();
			UpdatePaint();
			if ((data_int = UTSCOPE.GetOffsetLine()) > 0) numericUpDown_OffsetLine.Value = data_int;
			else numericUpDown_OffsetLine.Value = 0;

            tabControlUtils_ = new TabControlUtils(tabControl);

#if (_BScan || _CScan)
#if (_OrionUT_1)
			form_scan_orion_ut_.Show();
#else
            if (form_utview_server_ != null)
			{
                if (xml_ini_.Get_APPConfig(Constants.app_CONTROL_SERVER_ENABLED, out data_int))
                {
					if (data_int == 1)
					{
						form_utview_server_.button_Connect_Click();
					}
                    else form_scan_config_.Show();
                }
                else form_scan_config_.Show();
            }
            else form_scan_config_.Show();
            
	#endif
            MenuItem_ScanConfig.Visible = true;
			toolStripButton_ScanConfig.Visible = true;
			loadFileAcquisitionToolStripMenuItem.Visible = true;
			toolStripButton_SaveAcquisition.Visible = true;
#else
			UTSCOPE.SetSwPRF(1000);
			UTSCOPE.SetTriggerSource(0); 
			Start();
			//MenuItem_ScanConfig.Visible = false;
			//toolStripButton_ScanConfig.Visible = false;
			loadFileAcquisitionToolStripMenuItem.Visible = false;
			saveFileAcquisitionToolStripMenuItem.Visible = false;
			toolStripButton__SaveAcquisitionInc.Visible = false;
			toolStripButton_SaveAcquisition.Click -= saveFileAcquisitionToolStripMenuItem_Click;
			toolStripButton_SaveAcquisition.Click += new EventHandler(saveFileConfigToolStripMenuItem_Click);
			toolStripButton_OpenFile.Click -= loadFileAcquisitionToolStripMenuItem_Click;
			toolStripButton_OpenFile.Click += new EventHandler(loadFileConfigToolStripMenuItem_Click);
#endif
			this.BringToFront();
			this.Focus();
			this.KeyPreview = true;
			caption_ = Text;
			if (XMLAPP.Get_ViewConfig(Constants.view_TRIGGER_ERRORS, out data_int))
			{
				toolStripStatusLabel_TriggerErrors.Visible = data_int == 1;
				toolStripStatusLabel_TriggerErrorsValue.Visible = data_int == 1;
			}
			if (form_image_view_ != null) form_image_view_.LoadXML();
        }

		private void timer_Paint_Tick(object sender, EventArgs e)
		{
			Paint();
		}

		private void startToolStripMenuItem_Click(object sender, EventArgs e)
		{
			Start(true, StartAcquisitionFile);
		}

		private void Form_Main_FormClosed(object sender, FormClosedEventArgs e)
		{
			XMLAPPConfig xml = new XMLAPPConfig(xml_app_config_file_);

			if (form_ut_config_ != null) form_ut_config_.UpdateXML(ref xml);
			if (form_ut_config_1_ != null) form_ut_config_1_.UpdateXML(ref xml);
			if (form_scan_config_ != null) form_scan_config_.UpdateXML(ref xml);
			if (form_image_view_ != null) form_image_view_.UpdateXML(ref xml);
			//UpdateXML(ref xml);
			xml.CreateFile(xml_app_config_file_);
			UTSCOPE.SaveFileConfig(Path.ChangeExtension(xml_ut_config_file_, ".utc"));
			if (paint_ != null) paint_.UpdateXML(ref xml_img_);
			UTSCOPE.CloseSys();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void viewToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_acq_paramateres_information_.Show(dock_panel_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void optionsToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_acq_paramateres_information_.UpdateValues();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void saveFileConfigToolStripMenuItem_Click(object sender, EventArgs e)
		{
			saveFileDialog.Filter = "UT Config Files | *.utc";
			saveFileDialog.Title = "Save DifraScope Config File Dialog";
			//saveFileDialog.ShowDialog();
			if (saveFileDialog.ShowDialog() == DialogResult.OK && saveFileDialog.FileName != "")
			{
				if (UTSCOPE.SaveFileConfig(Path.ChangeExtension(saveFileDialog.FileName, ".utc")) < 0)
					MessageBox.Show("Error saving Config file", "Save Config File", MessageBoxButtons.OK, MessageBoxIcon.Error);
				UTSCOPE.PrintFileConfig(Path.ChangeExtension(saveFileDialog.FileName, ".txt"));
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateScanData()
		{
			if (UTSCOPE.Acquiring()) return;

			//Stop();
			//timer_Paint.Enabled = false;
			UTSCOPE.UpdateScanData(UpdatePaint);
			//timer_Paint.Enabled = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void saveFileAcquisitionToolStripMenuItem_Click(object sender, EventArgs e)
		{
			saveFileDialog.Filter = "Acquisition Files | *.acq";
			saveFileDialog.Title = "Save Acquisition File Dialog";
			//saveFileDialog.ShowDialog();
			if (saveFileDialog.ShowDialog() == DialogResult.OK && saveFileDialog.FileName != "")
			{
				if (UTSCOPE.SaveACQFileAcquisition(Path.ChangeExtension(saveFileDialog.FileName, ".acq")) < 0)
					MessageBox.Show("Error saving acquisition file", "Save Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
		}

		private void loadFileConfigToolStripMenuItem_Click(object sender, EventArgs e)
		{
			openFileDialog.Filter = "Config Files | *.utc";
			openFileDialog.Title = "Load UT Config File Dialog";
			//openFileDialog.ShowDialog();
			if (openFileDialog.ShowDialog() == DialogResult.OK && openFileDialog.FileName != "")
			{
				LoadFileConfig(openFileDialog.FileName);

     //           if (UTSCOPE.LoadFileConfig(openFileDialog.FileName) < 0)
					//MessageBox.Show("Error loading acquisition file", "Load Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Error);
#if !(_CScan)
				UTSCOPE.SetScanAuxiliarEnabled(0);
				UTSCOPE.SetScanLengthAuxiliar(1);
				UTSCOPE.SetScanResolutionAuxiliar(1);
#endif
				//if (form_virtual_channels_ != null) form_virtual_channels_.UpdateVirtualChannels();
				//else UpdateVirtualChannels();

				UTSCOPE.PrintFileConfig(Path.ChangeExtension(openFileDialog.FileName, ".TXT"));
                //if (form_image_view_ != null) form_image_view_.LoadXML();
            }
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void versionToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_version_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void toolStripButton_SaveAcquisitionInc_Click(object sender, EventArgs e)
		{
			form_incremental_save_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void MenuItem_AcquisitionParametersConfig_Click(object sender, EventArgs e)
		{
			Int32 data_int = 0;

			if (xml_app_.Get_APPConfig(Constants.app_ADVANCED_MENU, out data_int))
			{
				if (data_int == 1)
				{
					if (form_ut_config_ != null) form_ut_config_.Show();
				}
				else
				{
					if (form_ut_config_1_ != null) form_ut_config_1_.Show();
				}
			}
			else if (form_ut_config_ != null) form_ut_config_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void MenuItem_ScanConfig_Click(object sender, EventArgs e)
		{
			if (form_scan_config_ != null) form_scan_config_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void MenuItem_EncoderCalibration_Click(object sender, EventArgs e)
		{
			if (form_encoder_calibration_ != null) form_encoder_calibration_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void virtualChannelsConfigToolStripMenuItem_Click(object sender, EventArgs e)
		{
			if (form_virtual_channels_ != null) form_virtual_channels_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void uTImageConfigToolStripMenuItem_Click(object sender, EventArgs e)
		{
			if (form_image_view_ != null) form_image_view_.Show();
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		private void Form_KeyPress(object sender, KeyPressEventArgs e)
		{
			if (paint_ != null) paint_.KeyPress(e.KeyChar);
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		private Int32 EndLoadingFileAcquisition(String file=null)
		{
            UTSCOPE.PrintFileConfig(Path.ChangeExtension(openFileDialog.FileName, ".TXT"));

            if (form_virtual_channels_ != null) form_virtual_channels_.UpdateVirtualChannels();
            else UpdateVirtualChannels();
            if (form_image_view_ != null) form_image_view_.LoadXML();

            Text = caption_ + "   " + openFileDialog.FileName;
            paint_.UpdatePaint();
            if (form_gate_scan_measures_ != null) form_gate_scan_measures_.IncIndexFile();
			return 0;
		}

        private void loadFileAcquisitionToolStripMenuItem_Click(object sender, EventArgs e)
		{
			openFileDialog.Filter = "Acquisition Files |*.acq;*.bin";
			openFileDialog.Title = "Load Acquisition File Dialog";
			if (openFileDialog.ShowDialog() == DialogResult.OK && openFileDialog.FileName != "")
			{
				LoadFileAcquisition(openFileDialog.FileName);
				//var fi = new FileInfo(openFileDialog.FileName.ToUpper());
				//if (fi.Extension == ".ACQ")
				//{
				//	StopPaint();
				//	UTSCOPE.LoadACQFileAcquisition(openFileDialog.FileName);
				//}
				//else
				//{
				//	Stop();
				//	UTSCOPE.LoadFileAcquisition(openFileDialog.FileName, EndLoadingFileAcquisition);
				//}
			}
		}

		private void exportToNDTKitFileToolStripMenuItem_Click(object sender, EventArgs e)
		{
			Int32 i, id_gate = -1;
			bool hw_gate = false;
			String name_gate = "";

			saveFileDialog.Filter = "A-Scan NDTKit Files (*.nka)|*.nka| C-Scan NDTKit Files (*.nkc)|*.nkc";
			saveFileDialog.Title = "Export to NDTKit Files Dialog";
			//saveFileDialog.ShowDialog();
			if (saveFileDialog.ShowDialog() == DialogResult.OK && saveFileDialog.FileName != "")
			{
				for (i = 0; i < paint_.Count; i++)
				{
					if (paint_.GetSelecetedGate(i, ref id_gate, ref hw_gate, ref name_gate))
					{
						if (!hw_gate) id_gate += UTSCOPE.RangeHWGatesNumber();
						if (UTSCOPE.NDTKit_Save(saveFileDialog.FileName, i, id_gate) < 0)
							MessageBox.Show("Error saving acquisition file", "Save Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Error);
					}
					else
					{
						if (UTSCOPE.NDTKit_Save(saveFileDialog.FileName, i, -1) < 0)
							MessageBox.Show("Error saving acquisition file", "Save Acquisition File", MessageBoxButtons.OK, MessageBoxIcon.Error);
					}
				}
			}
		}

		private void saveAcquisitionFileBINToolStripMenuItem_Click(object sender, EventArgs e)
		{
			saveFileDialog.Filter = "Acquisition Files | *.bin";
			saveFileDialog.Title = "Save Acquisition File Dialog";
			if (saveFileDialog.ShowDialog() == DialogResult.OK && saveFileDialog.FileName != "")
			{
				//UTSCOPE.SaveFileAcquisition(Path.ChangeExtension(saveFileDialog.FileName, ".bin"));
                SaveFileAcquisition(Path.ChangeExtension(saveFileDialog.FileName, ".bin"));
            }
        }

		private void loadAcquisitionFileBINToolStripMenuItem_Click(object sender, EventArgs e)
		{
			openFileDialog.Filter = "Acquisition Files | *.bin";
			openFileDialog.Title = "Load Acquisition File Dialog";
			if (openFileDialog.ShowDialog() == DialogResult.OK && openFileDialog.FileName != "")
			{
				StopPaint();
				//timer_Paint.Enabled = false;
				UTSCOPE.LoadFileAcquisition(openFileDialog.FileName, EndLoadingFileAcquisition);

				if (form_virtual_channels_ != null) form_virtual_channels_.UpdateVirtualChannels();
				else UpdateVirtualChannels();

				EnabledCScanView(UTSCOPE.GetAuxiliarAxisEnabled());
				//timer_Paint.Enabled = true;
				Text = caption_ + "   " + openFileDialog.FileName;
				if (form_gate_scan_measures_ != null) form_gate_scan_measures_.IncIndexFile();
			}
		}

		private void uTServerToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_ut_server_.Show();
		}

		private void uTClientToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_ut_client_.Show();
		}

		private void netConfigToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_net_config_.Show();
		}

		private void sWGateMeasurementToolStripMenuItem_Click(object sender, EventArgs e)
		{
			form_gate_scan_measures_.Show();
		}

		private void tabControl_SelectedIndexChanged(object sender, EventArgs e)
		{
			if (paint_ != null)
			{
				if (tabControl.SelectedIndex == 1) paint_.UpdateVirtualChannelsAScanPosition();
				else paint_.UpdateVirtualChannelsBScanPosition();
			}
		}

		private void sendEthernetConfigPortToolStripMenuItem_Click(object sender, EventArgs e)
		{
			String str_file, str = "";
			//Int32 status = 0;
			Byte data_byte;
			List<Byte> buffer = new List<Byte>();
			bool valid = false;

			openFileDialog.Filter = "Ethernet Config Port Files | *.txt";
			openFileDialog.Title = "Send Ethernet Config Port File Dialog";
			if (openFileDialog.ShowDialog() == DialogResult.OK && openFileDialog.FileName != "")
			{
				str_file = System.IO.File.ReadAllText(openFileDialog.FileName);
				foreach (char c in str_file)
				{
					if (c >= '0' && c <= '9' || c >= 'A' && c <= 'F' || c >= 'a' && c <= 'f' || c == 'x' || c == 'X') str = str + c.ToString();
					else if (str.Length > 0) valid = true;
					if (valid)
					{
						if (str.StartsWith("0x"))
						{
							if (Byte.TryParse(str.Substring(2), NumberStyles.AllowHexSpecifier, null, out data_byte)) buffer.Add(data_byte);
						}
						else
						{
							if (Byte.TryParse(str, NumberStyles.AllowHexSpecifier, null, out data_byte)) buffer.Add(data_byte);
						}
						str = "";
						valid = false;
					}
				}
				if (str.Length > 0)
				{
					if (str.StartsWith("0x"))
					{
						if (Byte.TryParse(str.Substring(2), NumberStyles.AllowHexSpecifier, null, out data_byte)) buffer.Add(data_byte);
					}
					else
					{
						if (Byte.TryParse(str, NumberStyles.AllowHexSpecifier, null, out data_byte)) buffer.Add(data_byte);
					}
					str = "";
					valid = false;
				}
				if (buffer.Count > 0) UTSCOPE.SendEthernetConfigPort(buffer.ToArray());
			}

			//Byte[] data1 = { 0x12, 0x34, 0x00, 0x10, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x07, 0xD0, 0x43, 0x21 };
			//Byte[] data2 = { 0x12, 0x34, 0x00, 0x10, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x03, 0x08, 0x43, 0x21 };
			//Byte[] data3 = { 0x12, 0x34, 0x00, 0x10, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x04, 0x0A, 0x00, 0x00, 0x00, 0x01, 0x8F, 0x01, 0xE0, 0x00, 0x43, 0x21 };
			//Byte[] data4 = {0x69, 0x6B, 0x6E, 0x70, 0x73, 0x75, 0x78, 0x7A, 0x7D, 0x7F, 0x82, 0x84, 0x87, 0x89, 0x8C, 0x8E, 0x91, 0x93, 0x96, 0x99, 0x9C, 0x9E, 0xA1, 0xA3, 0xA6, 0xA8, 0xAB, 0xAD, 0xB0, 0xB2, 0xB5, 0xB7, 0xBA, 0xBD, 0xBF, 0xC2, 0xC4, 0xC7, 0xC9, 0xCC, 0xCF, 0xD1, 0xD4, 0xD6, 0xD9, 0xDB, 0xDE, 0xE0, 0xE3, 0xE5, 0xE8, 0xEB, 0xED, 0xD0, 0xD2, 0xF5, 0xF7, 0xFA, 0xFC, 0xFF};
			//Byte[] data5 = { 0x12, 0x34, 0x00, 0x10, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x03, 0x0A, 0x43, 0x21 };
			//Byte[] data6 = { 0x12, 0x34, 0x00, 0x10, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x07, 0xD0, 0x43, 0x21 };

			////UTSCOPE.SendEthernetConfigPort(data1);
			////UTSCOPE.SendEthernetConfigPort(data2);
			//UTSCOPE.SendEthernetConfigPort(data3);
			////UTSCOPE.SendEthernetConfigPort(data4);
			////UTSCOPE.SendEthernetConfigPort(data5);
		}

		private void statisticsToolStripMenuItem_Click(object sender, EventArgs e)
		{
			if (form_acquisition_info_ != null) form_acquisition_info_.Show();
		}

		private void checkBox_AssociatedCursors_CheckedChanged(object sender, EventArgs e)
		{
			paint_.AssociatedCursors(checkBox_AssociatedCursors.Checked);
		}

		private void button_Pause_Continue_Click(object sender, EventArgs e)
		{
			if (((Button)sender).Text == "Pause") Pause();
			//{
			//	UTSCOPE.Pause();
			//	((Button)sender).Text = "Continue";
			//}
			else Continue();
			//{
			//	UTSCOPE.Continue();
			//	((Button)sender).Text = "Pause";
			//}
		}

        private void button_Clear_Click(object sender, EventArgs e)
        {
			UTSCOPE.BufferClear();
        }

        private void numericUpDown1_ValueChanged(object sender, EventArgs e)
        {
			UTSCOPE.SetOffsetLine(Convert.ToInt32(numericUpDown_OffsetLine.Value));
            UTSCOPE.UpdateScanData(UpdateDataPaint, -2);
            numericUpDown_OffsetLine.Value = UTSCOPE.GetOffsetLine();
        }

        private void aPPServerToolStripMenuItem_Click(object sender, EventArgs e)
        {
            form_utview_server_.Show();
        }

        private void aPPClientToolStripMenuItem_Click(object sender, EventArgs e)
        {
            form_utview_client_.Show();
        }

        private void checkBox_AutoSave_CheckedChanged(object sender, EventArgs e)
        {

        }

        private void saveEthernetConfigPortToolStripMenuItem_Click(object sender, EventArgs e)
        {
            saveFileDialog.Filter = "Ethernet Config Port File | *.txt";
            saveFileDialog.Title = "Save Ethernet Config Port File Dialog";
            if (saveFileDialog.ShowDialog() == DialogResult.OK && saveFileDialog.FileName != "")
            {
                UTSCOPE.SaveFileConfig_EthernetLog(Path.ChangeExtension(saveFileDialog.FileName, ".txt"));
            }

        }
    }

    #region GlobalMouseHandler

    public delegate void MouseMovedEvent();

	public class GlobalMouseHandler : IMessageFilter
	{
		private const int WM_MOUSEMOVE = 0x0200;

		public event MouseMovedEvent TheMouseMoved;

#region IMessageFilter Members

		public bool PreFilterMessage(ref Message m)
		{
			if (m.Msg == WM_MOUSEMOVE)
			{
				if (TheMouseMoved != null)
				{
					TheMouseMoved();
				}
			}
			// Always allow message to continue to the next filter control
			return false;
		}

#endregion
	}

#endregion
}
