namespace UTView
{
    partial class FormMain
    {
        /// <summary>
        /// Variable del diseñador necesaria.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Limpiar los recursos que se estén usando.
        /// </summary>
        /// <param name="disposing">true si los recursos administrados se deben desechar; false en caso contrario.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Código generado por el Diseñador de Windows Forms

        /// <summary>
        /// Método necesario para admitir el Diseñador. No se puede modificar
        /// el contenido de este método con el editor de código.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormMain));
            this.timer_Paint = new System.Windows.Forms.Timer(this.components);
            this.menuStrip = new System.Windows.Forms.MenuStrip();
            this.fileToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.saveFileConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.loadFileConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.saveFileAcquisitionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.loadFileAcquisitionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.saveAcquisitionFileBINToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.loadAcquisitionFileBINToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.exportToNDTKitFileToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.sendEthernetConfigPortToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.saveEthernetConfigPortToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.inspectionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.startToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.configToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.virtualChannelsConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.MenuItem_AcquisitionParametersConfig = new System.Windows.Forms.ToolStripMenuItem();
            this.MenuItem_ScanConfig = new System.Windows.Forms.ToolStripMenuItem();
            this.MenuItem_EncoderCalibration = new System.Windows.Forms.ToolStripMenuItem();
            this.netConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.uTImageConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.uTServerToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.uTClientToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.aPPServerToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.aPPClientToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.versionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.viewToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.commentToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.statisticsToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.sWGateMeasurementToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
            this.panel_T = new System.Windows.Forms.Panel();
            this.panel_TR = new System.Windows.Forms.Panel();
            this.label_OffsetLine = new System.Windows.Forms.Label();
            this.numericUpDown_OffsetLine = new System.Windows.Forms.NumericUpDown();
            this.button_Clear = new System.Windows.Forms.Button();
            this.button_Pause_Continue = new System.Windows.Forms.Button();
            this.toolStrip_Menu = new System.Windows.Forms.ToolStrip();
            this.toolStripButton_StartStop = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
            this.toolStripButton_VCHConfig = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton_UTConfig = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton_ScanConfig = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton_EncoderConfig = new System.Windows.Forms.ToolStripButton();
            this.panel_TC = new System.Windows.Forms.Panel();
            this.checkBox_AssociatedCursors = new System.Windows.Forms.CheckBox();
            this.checkBox_AutoSave = new System.Windows.Forms.CheckBox();
            this.panel_TL = new System.Windows.Forms.Panel();
            this.toolStrip_File = new System.Windows.Forms.ToolStrip();
            this.toolStripButton_LoadAcquisition = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton_SaveAcquisitionInc = new System.Windows.Forms.ToolStripButton();
            this.toolStripButton_SaveAcquisition = new System.Windows.Forms.ToolStripButton();
            this.toolStripSeparator3 = new System.Windows.Forms.ToolStripSeparator();
            this.saveFileDialog = new System.Windows.Forms.SaveFileDialog();
            this.openFileDialog = new System.Windows.Forms.OpenFileDialog();
            this.statusStrip_Encoder = new System.Windows.Forms.StatusStrip();
            this.toolStripStatusLabel_Trigger = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_Encoder_A = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_Encoder_B = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_TriggerErrors = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabel_TriggerErrorsValue = new System.Windows.Forms.ToolStripStatusLabel();
            this.panel_Image = new System.Windows.Forms.Panel();
            this.splitContainer = new System.Windows.Forms.SplitContainer();
            this.tabControl = new System.Windows.Forms.TabControl();
            this.tabPage_BScanImage = new System.Windows.Forms.TabPage();
            this.panel_BScan = new System.Windows.Forms.Panel();
            this.tabPage_AScanSignal = new System.Windows.Forms.TabPage();
            this.panel_AScan_H = new System.Windows.Forms.Panel();
            this.panel_CScan = new System.Windows.Forms.Panel();
            this.backgroundWorker = new System.ComponentModel.BackgroundWorker();
            this.menuStrip.SuspendLayout();
            this.panel_T.SuspendLayout();
            this.panel_TR.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_OffsetLine)).BeginInit();
            this.toolStrip_Menu.SuspendLayout();
            this.panel_TC.SuspendLayout();
            this.panel_TL.SuspendLayout();
            this.toolStrip_File.SuspendLayout();
            this.statusStrip_Encoder.SuspendLayout();
            this.panel_Image.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer)).BeginInit();
            this.splitContainer.Panel1.SuspendLayout();
            this.splitContainer.Panel2.SuspendLayout();
            this.splitContainer.SuspendLayout();
            this.tabControl.SuspendLayout();
            this.tabPage_BScanImage.SuspendLayout();
            this.tabPage_AScanSignal.SuspendLayout();
            this.SuspendLayout();
            // 
            // timer_Paint
            // 
            this.timer_Paint.Interval = 1;
            this.timer_Paint.Tick += new System.EventHandler(this.timer_Paint_Tick);
            // 
            // menuStrip
            // 
            this.menuStrip.GripMargin = new System.Windows.Forms.Padding(2, 2, 0, 2);
            this.menuStrip.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.menuStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.fileToolStripMenuItem,
            this.inspectionToolStripMenuItem,
            this.configToolStripMenuItem,
            this.versionToolStripMenuItem,
            this.viewToolStripMenuItem});
            this.menuStrip.Location = new System.Drawing.Point(0, 0);
            this.menuStrip.Name = "menuStrip";
            this.menuStrip.Size = new System.Drawing.Size(1245, 33);
            this.menuStrip.TabIndex = 10;
            this.menuStrip.Text = "menuStrip1";
            // 
            // fileToolStripMenuItem
            // 
            this.fileToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.saveFileConfigToolStripMenuItem,
            this.loadFileConfigToolStripMenuItem,
            this.saveFileAcquisitionToolStripMenuItem,
            this.loadFileAcquisitionToolStripMenuItem,
            this.saveAcquisitionFileBINToolStripMenuItem,
            this.loadAcquisitionFileBINToolStripMenuItem,
            this.exportToNDTKitFileToolStripMenuItem,
            this.sendEthernetConfigPortToolStripMenuItem,
            this.saveEthernetConfigPortToolStripMenuItem});
            this.fileToolStripMenuItem.Name = "fileToolStripMenuItem";
            this.fileToolStripMenuItem.Size = new System.Drawing.Size(54, 29);
            this.fileToolStripMenuItem.Text = "File";
            // 
            // saveFileConfigToolStripMenuItem
            // 
            this.saveFileConfigToolStripMenuItem.Name = "saveFileConfigToolStripMenuItem";
            this.saveFileConfigToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.saveFileConfigToolStripMenuItem.Text = "Save Config File";
            this.saveFileConfigToolStripMenuItem.Click += new System.EventHandler(this.saveFileConfigToolStripMenuItem_Click);
            // 
            // loadFileConfigToolStripMenuItem
            // 
            this.loadFileConfigToolStripMenuItem.Name = "loadFileConfigToolStripMenuItem";
            this.loadFileConfigToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.loadFileConfigToolStripMenuItem.Text = "Load Config File";
            this.loadFileConfigToolStripMenuItem.Click += new System.EventHandler(this.loadFileConfigToolStripMenuItem_Click);
            // 
            // saveFileAcquisitionToolStripMenuItem
            // 
            this.saveFileAcquisitionToolStripMenuItem.Name = "saveFileAcquisitionToolStripMenuItem";
            this.saveFileAcquisitionToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.saveFileAcquisitionToolStripMenuItem.Text = "Save Acquisition File (.acq)";
            this.saveFileAcquisitionToolStripMenuItem.Visible = false;
            this.saveFileAcquisitionToolStripMenuItem.Click += new System.EventHandler(this.saveFileAcquisitionToolStripMenuItem_Click);
            // 
            // loadFileAcquisitionToolStripMenuItem
            // 
            this.loadFileAcquisitionToolStripMenuItem.Name = "loadFileAcquisitionToolStripMenuItem";
            this.loadFileAcquisitionToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.loadFileAcquisitionToolStripMenuItem.Text = "Load Acquisition File (.acq | .bin)";
            this.loadFileAcquisitionToolStripMenuItem.Click += new System.EventHandler(this.loadFileAcquisitionToolStripMenuItem_Click);
            // 
            // saveAcquisitionFileBINToolStripMenuItem
            // 
            this.saveAcquisitionFileBINToolStripMenuItem.Name = "saveAcquisitionFileBINToolStripMenuItem";
            this.saveAcquisitionFileBINToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.saveAcquisitionFileBINToolStripMenuItem.Text = "Save Acquisition File (.bin)";
            this.saveAcquisitionFileBINToolStripMenuItem.Click += new System.EventHandler(this.saveAcquisitionFileBINToolStripMenuItem_Click);
            // 
            // loadAcquisitionFileBINToolStripMenuItem
            // 
            this.loadAcquisitionFileBINToolStripMenuItem.Name = "loadAcquisitionFileBINToolStripMenuItem";
            this.loadAcquisitionFileBINToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.loadAcquisitionFileBINToolStripMenuItem.Text = "Load Acquisition File (.bin)";
            this.loadAcquisitionFileBINToolStripMenuItem.Visible = false;
            this.loadAcquisitionFileBINToolStripMenuItem.Click += new System.EventHandler(this.loadAcquisitionFileBINToolStripMenuItem_Click);
            // 
            // exportToNDTKitFileToolStripMenuItem
            // 
            this.exportToNDTKitFileToolStripMenuItem.Name = "exportToNDTKitFileToolStripMenuItem";
            this.exportToNDTKitFileToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.exportToNDTKitFileToolStripMenuItem.Text = "Export To NDTKit File (.nka / .nkc)";
            this.exportToNDTKitFileToolStripMenuItem.Click += new System.EventHandler(this.exportToNDTKitFileToolStripMenuItem_Click);
            // 
            // sendEthernetConfigPortToolStripMenuItem
            // 
            this.sendEthernetConfigPortToolStripMenuItem.Name = "sendEthernetConfigPortToolStripMenuItem";
            this.sendEthernetConfigPortToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.sendEthernetConfigPortToolStripMenuItem.Text = "Send Ethernet Config Port";
            this.sendEthernetConfigPortToolStripMenuItem.Click += new System.EventHandler(this.sendEthernetConfigPortToolStripMenuItem_Click);
            // 
            // saveEthernetConfigPortToolStripMenuItem
            // 
            this.saveEthernetConfigPortToolStripMenuItem.Name = "saveEthernetConfigPortToolStripMenuItem";
            this.saveEthernetConfigPortToolStripMenuItem.Size = new System.Drawing.Size(373, 34);
            this.saveEthernetConfigPortToolStripMenuItem.Text = "Save Ethernet Config Port";
            this.saveEthernetConfigPortToolStripMenuItem.Click += new System.EventHandler(this.saveEthernetConfigPortToolStripMenuItem_Click);
            // 
            // inspectionToolStripMenuItem
            // 
            this.inspectionToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.startToolStripMenuItem});
            this.inspectionToolStripMenuItem.Name = "inspectionToolStripMenuItem";
            this.inspectionToolStripMenuItem.Size = new System.Drawing.Size(116, 29);
            this.inspectionToolStripMenuItem.Text = "Acquisition";
            // 
            // startToolStripMenuItem
            // 
            this.startToolStripMenuItem.Name = "startToolStripMenuItem";
            this.startToolStripMenuItem.Size = new System.Drawing.Size(150, 34);
            this.startToolStripMenuItem.Text = "Start";
            this.startToolStripMenuItem.Click += new System.EventHandler(this.startToolStripMenuItem_Click);
            // 
            // configToolStripMenuItem
            // 
            this.configToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.virtualChannelsConfigToolStripMenuItem,
            this.MenuItem_AcquisitionParametersConfig,
            this.MenuItem_ScanConfig,
            this.MenuItem_EncoderCalibration,
            this.netConfigToolStripMenuItem,
            this.uTImageConfigToolStripMenuItem,
            this.uTServerToolStripMenuItem,
            this.uTClientToolStripMenuItem,
            this.aPPServerToolStripMenuItem,
            this.aPPClientToolStripMenuItem});
            this.configToolStripMenuItem.Name = "configToolStripMenuItem";
            this.configToolStripMenuItem.Size = new System.Drawing.Size(81, 29);
            this.configToolStripMenuItem.Text = "Config";
            // 
            // virtualChannelsConfigToolStripMenuItem
            // 
            this.virtualChannelsConfigToolStripMenuItem.Image = global::UTView.Properties.Resources.Tools_vch_a_16;
            this.virtualChannelsConfigToolStripMenuItem.Name = "virtualChannelsConfigToolStripMenuItem";
            this.virtualChannelsConfigToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.virtualChannelsConfigToolStripMenuItem.Text = "Virtual Channels Config";
            this.virtualChannelsConfigToolStripMenuItem.Click += new System.EventHandler(this.virtualChannelsConfigToolStripMenuItem_Click);
            // 
            // MenuItem_AcquisitionParametersConfig
            // 
            this.MenuItem_AcquisitionParametersConfig.Image = global::UTView.Properties.Resources.Tools_ut_c_16;
            this.MenuItem_AcquisitionParametersConfig.Name = "MenuItem_AcquisitionParametersConfig";
            this.MenuItem_AcquisitionParametersConfig.Size = new System.Drawing.Size(352, 34);
            this.MenuItem_AcquisitionParametersConfig.Text = "&Acquisition Parameters Config";
            this.MenuItem_AcquisitionParametersConfig.Click += new System.EventHandler(this.MenuItem_AcquisitionParametersConfig_Click);
            // 
            // MenuItem_ScanConfig
            // 
            this.MenuItem_ScanConfig.Image = global::UTView.Properties.Resources.Tools_scan_16;
            this.MenuItem_ScanConfig.Name = "MenuItem_ScanConfig";
            this.MenuItem_ScanConfig.Size = new System.Drawing.Size(352, 34);
            this.MenuItem_ScanConfig.Text = "Scan Config";
            this.MenuItem_ScanConfig.Click += new System.EventHandler(this.MenuItem_ScanConfig_Click);
            // 
            // MenuItem_EncoderCalibration
            // 
            this.MenuItem_EncoderCalibration.Image = global::UTView.Properties.Resources.Tools_enc_a_16;
            this.MenuItem_EncoderCalibration.Name = "MenuItem_EncoderCalibration";
            this.MenuItem_EncoderCalibration.Size = new System.Drawing.Size(352, 34);
            this.MenuItem_EncoderCalibration.Text = "Encoder Calibration";
            this.MenuItem_EncoderCalibration.Click += new System.EventHandler(this.MenuItem_EncoderCalibration_Click);
            // 
            // netConfigToolStripMenuItem
            // 
            this.netConfigToolStripMenuItem.Image = global::UTView.Properties.Resources.Tools_net_b_16;
            this.netConfigToolStripMenuItem.Name = "netConfigToolStripMenuItem";
            this.netConfigToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.netConfigToolStripMenuItem.Text = "Net Config";
            this.netConfigToolStripMenuItem.Click += new System.EventHandler(this.netConfigToolStripMenuItem_Click);
            // 
            // uTImageConfigToolStripMenuItem
            // 
            this.uTImageConfigToolStripMenuItem.Name = "uTImageConfigToolStripMenuItem";
            this.uTImageConfigToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.uTImageConfigToolStripMenuItem.Text = "UT Image Config";
            this.uTImageConfigToolStripMenuItem.Click += new System.EventHandler(this.uTImageConfigToolStripMenuItem_Click);
            // 
            // uTServerToolStripMenuItem
            // 
            this.uTServerToolStripMenuItem.Name = "uTServerToolStripMenuItem";
            this.uTServerToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.uTServerToolStripMenuItem.Text = "UT Server";
            this.uTServerToolStripMenuItem.Click += new System.EventHandler(this.uTServerToolStripMenuItem_Click);
            // 
            // uTClientToolStripMenuItem
            // 
            this.uTClientToolStripMenuItem.Name = "uTClientToolStripMenuItem";
            this.uTClientToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.uTClientToolStripMenuItem.Text = "UT Client";
            this.uTClientToolStripMenuItem.Click += new System.EventHandler(this.uTClientToolStripMenuItem_Click);
            // 
            // aPPServerToolStripMenuItem
            // 
            this.aPPServerToolStripMenuItem.Name = "aPPServerToolStripMenuItem";
            this.aPPServerToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.aPPServerToolStripMenuItem.Text = "UT-View Server";
            this.aPPServerToolStripMenuItem.Click += new System.EventHandler(this.aPPServerToolStripMenuItem_Click);
            // 
            // aPPClientToolStripMenuItem
            // 
            this.aPPClientToolStripMenuItem.Name = "aPPClientToolStripMenuItem";
            this.aPPClientToolStripMenuItem.Size = new System.Drawing.Size(352, 34);
            this.aPPClientToolStripMenuItem.Text = "UT-View Client";
            this.aPPClientToolStripMenuItem.Click += new System.EventHandler(this.aPPClientToolStripMenuItem_Click);
            // 
            // versionToolStripMenuItem
            // 
            this.versionToolStripMenuItem.Name = "versionToolStripMenuItem";
            this.versionToolStripMenuItem.Size = new System.Drawing.Size(86, 29);
            this.versionToolStripMenuItem.Text = "Version";
            this.versionToolStripMenuItem.Click += new System.EventHandler(this.versionToolStripMenuItem_Click);
            // 
            // viewToolStripMenuItem
            // 
            this.viewToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.commentToolStripMenuItem,
            this.statisticsToolStripMenuItem,
            this.sWGateMeasurementToolStripMenuItem});
            this.viewToolStripMenuItem.Name = "viewToolStripMenuItem";
            this.viewToolStripMenuItem.Size = new System.Drawing.Size(65, 29);
            this.viewToolStripMenuItem.Text = "View";
            // 
            // commentToolStripMenuItem
            // 
            this.commentToolStripMenuItem.Name = "commentToolStripMenuItem";
            this.commentToolStripMenuItem.Size = new System.Drawing.Size(295, 34);
            this.commentToolStripMenuItem.Text = "Comment";
            this.commentToolStripMenuItem.Visible = false;
            // 
            // statisticsToolStripMenuItem
            // 
            this.statisticsToolStripMenuItem.Name = "statisticsToolStripMenuItem";
            this.statisticsToolStripMenuItem.Size = new System.Drawing.Size(295, 34);
            this.statisticsToolStripMenuItem.Text = "Acquisition Info";
            this.statisticsToolStripMenuItem.Click += new System.EventHandler(this.statisticsToolStripMenuItem_Click);
            // 
            // sWGateMeasurementToolStripMenuItem
            // 
            this.sWGateMeasurementToolStripMenuItem.Name = "sWGateMeasurementToolStripMenuItem";
            this.sWGateMeasurementToolStripMenuItem.Size = new System.Drawing.Size(295, 34);
            this.sWGateMeasurementToolStripMenuItem.Text = "SW Gate Measurement";
            this.sWGateMeasurementToolStripMenuItem.Click += new System.EventHandler(this.sWGateMeasurementToolStripMenuItem_Click);
            // 
            // panel_T
            // 
            this.panel_T.Controls.Add(this.panel_TR);
            this.panel_T.Controls.Add(this.panel_TC);
            this.panel_T.Controls.Add(this.panel_TL);
            this.panel_T.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_T.Location = new System.Drawing.Point(0, 33);
            this.panel_T.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel_T.Name = "panel_T";
            this.panel_T.Size = new System.Drawing.Size(1245, 40);
            this.panel_T.TabIndex = 11;
            // 
            // panel_TR
            // 
            this.panel_TR.Controls.Add(this.label_OffsetLine);
            this.panel_TR.Controls.Add(this.numericUpDown_OffsetLine);
            this.panel_TR.Controls.Add(this.button_Clear);
            this.panel_TR.Controls.Add(this.button_Pause_Continue);
            this.panel_TR.Controls.Add(this.toolStrip_Menu);
            this.panel_TR.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_TR.Location = new System.Drawing.Point(469, 0);
            this.panel_TR.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel_TR.Name = "panel_TR";
            this.panel_TR.Size = new System.Drawing.Size(776, 40);
            this.panel_TR.TabIndex = 13;
            // 
            // label_OffsetLine
            // 
            this.label_OffsetLine.AutoSize = true;
            this.label_OffsetLine.Location = new System.Drawing.Point(422, 11);
            this.label_OffsetLine.Name = "label_OffsetLine";
            this.label_OffsetLine.Size = new System.Drawing.Size(139, 20);
            this.label_OffsetLine.TabIndex = 13;
            this.label_OffsetLine.Text = "CScan Offset Line";
            // 
            // numericUpDown_OffsetLine
            // 
            this.numericUpDown_OffsetLine.Location = new System.Drawing.Point(576, 9);
            this.numericUpDown_OffsetLine.Maximum = new decimal(new int[] {
            50,
            0,
            0,
            0});
            this.numericUpDown_OffsetLine.Minimum = new decimal(new int[] {
            50,
            0,
            0,
            -2147483648});
            this.numericUpDown_OffsetLine.Name = "numericUpDown_OffsetLine";
            this.numericUpDown_OffsetLine.Size = new System.Drawing.Size(58, 26);
            this.numericUpDown_OffsetLine.TabIndex = 12;
            this.numericUpDown_OffsetLine.ValueChanged += new System.EventHandler(this.numericUpDown1_ValueChanged);
            // 
            // button_Clear
            // 
            this.button_Clear.Location = new System.Drawing.Point(325, 2);
            this.button_Clear.Name = "button_Clear";
            this.button_Clear.Size = new System.Drawing.Size(75, 35);
            this.button_Clear.TabIndex = 11;
            this.button_Clear.Text = "Clear";
            this.button_Clear.UseVisualStyleBackColor = true;
            this.button_Clear.Click += new System.EventHandler(this.button_Clear_Click);
            // 
            // button_Pause_Continue
            // 
            this.button_Pause_Continue.Location = new System.Drawing.Point(221, 2);
            this.button_Pause_Continue.Name = "button_Pause_Continue";
            this.button_Pause_Continue.Size = new System.Drawing.Size(98, 35);
            this.button_Pause_Continue.TabIndex = 11;
            this.button_Pause_Continue.Text = "Pause";
            this.button_Pause_Continue.UseVisualStyleBackColor = true;
            this.button_Pause_Continue.Click += new System.EventHandler(this.button_Pause_Continue_Click);
            // 
            // toolStrip_Menu
            // 
            this.toolStrip_Menu.Dock = System.Windows.Forms.DockStyle.Fill;
            this.toolStrip_Menu.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.toolStrip_Menu.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripButton_StartStop,
            this.toolStripSeparator2,
            this.toolStripButton_VCHConfig,
            this.toolStripButton_UTConfig,
            this.toolStripButton_ScanConfig,
            this.toolStripButton_EncoderConfig});
            this.toolStrip_Menu.Location = new System.Drawing.Point(0, 0);
            this.toolStrip_Menu.Name = "toolStrip_Menu";
            this.toolStrip_Menu.Size = new System.Drawing.Size(776, 40);
            this.toolStrip_Menu.TabIndex = 10;
            this.toolStrip_Menu.Text = "toolStrip1";
            // 
            // toolStripButton_StartStop
            // 
            this.toolStripButton_StartStop.CheckOnClick = true;
            this.toolStripButton_StartStop.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_StartStop.Image = global::UTView.Properties.Resources.run_16;
            this.toolStripButton_StartStop.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_StartStop.Name = "toolStripButton_StartStop";
            this.toolStripButton_StartStop.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_StartStop.Text = "Start";
            this.toolStripButton_StartStop.Click += new System.EventHandler(this.startToolStripMenuItem_Click);
            // 
            // toolStripSeparator2
            // 
            this.toolStripSeparator2.Name = "toolStripSeparator2";
            this.toolStripSeparator2.Size = new System.Drawing.Size(6, 40);
            // 
            // toolStripButton_VCHConfig
            // 
            this.toolStripButton_VCHConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_VCHConfig.Image = global::UTView.Properties.Resources.Tools_vch_a_16;
            this.toolStripButton_VCHConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_VCHConfig.Name = "toolStripButton_VCHConfig";
            this.toolStripButton_VCHConfig.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_VCHConfig.Text = "Virtual Channel Config";
            this.toolStripButton_VCHConfig.Click += new System.EventHandler(this.virtualChannelsConfigToolStripMenuItem_Click);
            // 
            // toolStripButton_UTConfig
            // 
            this.toolStripButton_UTConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_UTConfig.Image = global::UTView.Properties.Resources.Tools_ut_c_16;
            this.toolStripButton_UTConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_UTConfig.Name = "toolStripButton_UTConfig";
            this.toolStripButton_UTConfig.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_UTConfig.Text = "Acquisition Parameters Config";
            this.toolStripButton_UTConfig.Click += new System.EventHandler(this.MenuItem_AcquisitionParametersConfig_Click);
            // 
            // toolStripButton_ScanConfig
            // 
            this.toolStripButton_ScanConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_ScanConfig.Image = global::UTView.Properties.Resources.Tools_scan_16;
            this.toolStripButton_ScanConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_ScanConfig.Name = "toolStripButton_ScanConfig";
            this.toolStripButton_ScanConfig.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_ScanConfig.Text = "Scan Config";
            this.toolStripButton_ScanConfig.Click += new System.EventHandler(this.MenuItem_ScanConfig_Click);
            // 
            // toolStripButton_EncoderConfig
            // 
            this.toolStripButton_EncoderConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_EncoderConfig.Image = global::UTView.Properties.Resources.Tools_enc_a_16;
            this.toolStripButton_EncoderConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_EncoderConfig.Name = "toolStripButton_EncoderConfig";
            this.toolStripButton_EncoderConfig.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_EncoderConfig.Text = "Encoder Calibration";
            this.toolStripButton_EncoderConfig.Click += new System.EventHandler(this.MenuItem_EncoderCalibration_Click);
            // 
            // panel_TC
            // 
            this.panel_TC.Controls.Add(this.checkBox_AssociatedCursors);
            this.panel_TC.Controls.Add(this.checkBox_AutoSave);
            this.panel_TC.Dock = System.Windows.Forms.DockStyle.Left;
            this.panel_TC.Location = new System.Drawing.Point(145, 0);
            this.panel_TC.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel_TC.Name = "panel_TC";
            this.panel_TC.Size = new System.Drawing.Size(324, 40);
            this.panel_TC.TabIndex = 12;
            // 
            // checkBox_AssociatedCursors
            // 
            this.checkBox_AssociatedCursors.AutoSize = true;
            this.checkBox_AssociatedCursors.Location = new System.Drawing.Point(123, 8);
            this.checkBox_AssociatedCursors.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_AssociatedCursors.Name = "checkBox_AssociatedCursors";
            this.checkBox_AssociatedCursors.Size = new System.Drawing.Size(173, 24);
            this.checkBox_AssociatedCursors.TabIndex = 14;
            this.checkBox_AssociatedCursors.Text = "Associated Cursors";
            this.checkBox_AssociatedCursors.UseVisualStyleBackColor = true;
            this.checkBox_AssociatedCursors.CheckedChanged += new System.EventHandler(this.checkBox_AssociatedCursors_CheckedChanged);
            // 
            // checkBox_AutoSave
            // 
            this.checkBox_AutoSave.AutoSize = true;
            this.checkBox_AutoSave.Location = new System.Drawing.Point(7, 8);
            this.checkBox_AutoSave.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.checkBox_AutoSave.Name = "checkBox_AutoSave";
            this.checkBox_AutoSave.Size = new System.Drawing.Size(110, 24);
            this.checkBox_AutoSave.TabIndex = 12;
            this.checkBox_AutoSave.Text = "Auto-Save";
            this.checkBox_AutoSave.UseVisualStyleBackColor = true;
            this.checkBox_AutoSave.CheckedChanged += new System.EventHandler(this.checkBox_AutoSave_CheckedChanged);
            // 
            // panel_TL
            // 
            this.panel_TL.Controls.Add(this.toolStrip_File);
            this.panel_TL.Dock = System.Windows.Forms.DockStyle.Left;
            this.panel_TL.Location = new System.Drawing.Point(0, 0);
            this.panel_TL.Margin = new System.Windows.Forms.Padding(3, 4, 3, 4);
            this.panel_TL.Name = "panel_TL";
            this.panel_TL.Size = new System.Drawing.Size(145, 40);
            this.panel_TL.TabIndex = 11;
            // 
            // toolStrip_File
            // 
            this.toolStrip_File.Dock = System.Windows.Forms.DockStyle.Fill;
            this.toolStrip_File.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.toolStrip_File.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripButton_LoadAcquisition,
            this.toolStripButton_SaveAcquisitionInc,
            this.toolStripButton_SaveAcquisition,
            this.toolStripSeparator3});
            this.toolStrip_File.Location = new System.Drawing.Point(0, 0);
            this.toolStrip_File.Name = "toolStrip_File";
            this.toolStrip_File.Size = new System.Drawing.Size(145, 40);
            this.toolStrip_File.TabIndex = 11;
            this.toolStrip_File.Text = "toolStrip1";
            // 
            // toolStripButton_LoadAcquisition
            // 
            this.toolStripButton_LoadAcquisition.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_LoadAcquisition.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton_LoadAcquisition.Image")));
            this.toolStripButton_LoadAcquisition.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_LoadAcquisition.Name = "toolStripButton_LoadAcquisition";
            this.toolStripButton_LoadAcquisition.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_LoadAcquisition.Text = "Open Acquisition File";
            this.toolStripButton_LoadAcquisition.Click += new System.EventHandler(this.loadFileAcquisitionToolStripMenuItem_Click);
            // 
            // toolStripButton_SaveAcquisitionInc
            // 
            this.toolStripButton_SaveAcquisitionInc.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_SaveAcquisitionInc.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton_SaveAcquisitionInc.Image")));
            this.toolStripButton_SaveAcquisitionInc.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_SaveAcquisitionInc.Name = "toolStripButton_SaveAcquisitionInc";
            this.toolStripButton_SaveAcquisitionInc.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_SaveAcquisitionInc.Text = "Save Incremental Acquisition File ";
            this.toolStripButton_SaveAcquisitionInc.Click += new System.EventHandler(this.toolStripButton_SaveAcquisitionInc_Click);
            // 
            // toolStripButton_SaveAcquisition
            // 
            this.toolStripButton_SaveAcquisition.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
            this.toolStripButton_SaveAcquisition.Image = global::UTView.Properties.Resources.floppy2_16;
            this.toolStripButton_SaveAcquisition.ImageTransparentColor = System.Drawing.Color.Magenta;
            this.toolStripButton_SaveAcquisition.Name = "toolStripButton_SaveAcquisition";
            this.toolStripButton_SaveAcquisition.Size = new System.Drawing.Size(34, 35);
            this.toolStripButton_SaveAcquisition.Text = "Save Acquisition File";
            this.toolStripButton_SaveAcquisition.Click += new System.EventHandler(this.saveAcquisitionFileBINToolStripMenuItem_Click);
            // 
            // toolStripSeparator3
            // 
            this.toolStripSeparator3.Name = "toolStripSeparator3";
            this.toolStripSeparator3.Size = new System.Drawing.Size(6, 40);
            // 
            // statusStrip_Encoder
            // 
            this.statusStrip_Encoder.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.statusStrip_Encoder.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabel_Trigger,
            this.toolStripStatusLabel_Encoder_A,
            this.toolStripStatusLabel_Encoder_B,
            this.toolStripStatusLabel_TriggerErrors,
            this.toolStripStatusLabel_TriggerErrorsValue});
            this.statusStrip_Encoder.Location = new System.Drawing.Point(0, 811);
            this.statusStrip_Encoder.Name = "statusStrip_Encoder";
            this.statusStrip_Encoder.Padding = new System.Windows.Forms.Padding(1, 0, 16, 0);
            this.statusStrip_Encoder.Size = new System.Drawing.Size(1245, 36);
            this.statusStrip_Encoder.TabIndex = 15;
            // 
            // toolStripStatusLabel_Trigger
            // 
            this.toolStripStatusLabel_Trigger.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_Trigger.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
            this.toolStripStatusLabel_Trigger.Font = new System.Drawing.Font("Segoe UI", 9F, System.Drawing.FontStyle.Bold);
            this.toolStripStatusLabel_Trigger.Name = "toolStripStatusLabel_Trigger";
            this.toolStripStatusLabel_Trigger.Size = new System.Drawing.Size(184, 29);
            this.toolStripStatusLabel_Trigger.Text = "Trigger: SOFTWARE";
            // 
            // toolStripStatusLabel_Encoder_A
            // 
            this.toolStripStatusLabel_Encoder_A.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_Encoder_A.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_Encoder_A.Name = "toolStripStatusLabel_Encoder_A";
            this.toolStripStatusLabel_Encoder_A.Size = new System.Drawing.Size(498, 29);
            this.toolStripStatusLabel_Encoder_A.Text = "Encoder A: 8888,88 mm (88888888 steps) - Index: 88888888";
            // 
            // toolStripStatusLabel_Encoder_B
            // 
            this.toolStripStatusLabel_Encoder_B.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_Encoder_B.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_Encoder_B.Name = "toolStripStatusLabel_Encoder_B";
            this.toolStripStatusLabel_Encoder_B.Size = new System.Drawing.Size(496, 29);
            this.toolStripStatusLabel_Encoder_B.Text = "Encoder B: 8888,88 mm (88888888 steps) - Index: 88888888";
            // 
            // toolStripStatusLabel_TriggerErrors
            // 
            this.toolStripStatusLabel_TriggerErrors.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_TriggerErrors.BorderStyle = System.Windows.Forms.Border3DStyle.Raised;
            this.toolStripStatusLabel_TriggerErrors.Font = new System.Drawing.Font("Segoe UI", 9F, System.Drawing.FontStyle.Bold);
            this.toolStripStatusLabel_TriggerErrors.Name = "toolStripStatusLabel_TriggerErrors";
            this.toolStripStatusLabel_TriggerErrors.Size = new System.Drawing.Size(132, 29);
            this.toolStripStatusLabel_TriggerErrors.Text = "Trigger Errors";
            // 
            // toolStripStatusLabel_TriggerErrorsValue
            // 
            this.toolStripStatusLabel_TriggerErrorsValue.BorderSides = ((System.Windows.Forms.ToolStripStatusLabelBorderSides)((((System.Windows.Forms.ToolStripStatusLabelBorderSides.Left | System.Windows.Forms.ToolStripStatusLabelBorderSides.Top) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Right) 
            | System.Windows.Forms.ToolStripStatusLabelBorderSides.Bottom)));
            this.toolStripStatusLabel_TriggerErrorsValue.BorderStyle = System.Windows.Forms.Border3DStyle.Sunken;
            this.toolStripStatusLabel_TriggerErrorsValue.ForeColor = System.Drawing.Color.Red;
            this.toolStripStatusLabel_TriggerErrorsValue.Name = "toolStripStatusLabel_TriggerErrorsValue";
            this.toolStripStatusLabel_TriggerErrorsValue.Size = new System.Drawing.Size(26, 29);
            this.toolStripStatusLabel_TriggerErrorsValue.Text = "0";
            // 
            // panel_Image
            // 
            this.panel_Image.Controls.Add(this.splitContainer);
            this.panel_Image.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_Image.Location = new System.Drawing.Point(0, 73);
            this.panel_Image.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel_Image.Name = "panel_Image";
            this.panel_Image.Size = new System.Drawing.Size(1245, 738);
            this.panel_Image.TabIndex = 16;
            // 
            // splitContainer
            // 
            this.splitContainer.BackColor = System.Drawing.SystemColors.ControlDarkDark;
            this.splitContainer.Dock = System.Windows.Forms.DockStyle.Fill;
            this.splitContainer.Location = new System.Drawing.Point(0, 0);
            this.splitContainer.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.splitContainer.Name = "splitContainer";
            this.splitContainer.Orientation = System.Windows.Forms.Orientation.Horizontal;
            // 
            // splitContainer.Panel1
            // 
            this.splitContainer.Panel1.BackColor = System.Drawing.SystemColors.Control;
            this.splitContainer.Panel1.Controls.Add(this.tabControl);
            // 
            // splitContainer.Panel2
            // 
            this.splitContainer.Panel2.BackColor = System.Drawing.SystemColors.Control;
            this.splitContainer.Panel2.Controls.Add(this.panel_CScan);
            this.splitContainer.Panel2Collapsed = true;
            this.splitContainer.Size = new System.Drawing.Size(1245, 738);
            this.splitContainer.SplitterDistance = 193;
            this.splitContainer.SplitterWidth = 5;
            this.splitContainer.TabIndex = 21;
            // 
            // tabControl
            // 
            this.tabControl.Controls.Add(this.tabPage_BScanImage);
            this.tabControl.Controls.Add(this.tabPage_AScanSignal);
            this.tabControl.Dock = System.Windows.Forms.DockStyle.Fill;
            this.tabControl.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.tabControl.Location = new System.Drawing.Point(0, 0);
            this.tabControl.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.tabControl.Multiline = true;
            this.tabControl.Name = "tabControl";
            this.tabControl.SelectedIndex = 0;
            this.tabControl.Size = new System.Drawing.Size(1245, 738);
            this.tabControl.SizeMode = System.Windows.Forms.TabSizeMode.FillToRight;
            this.tabControl.TabIndex = 5;
            this.tabControl.SelectedIndexChanged += new System.EventHandler(this.tabControl_SelectedIndexChanged);
            // 
            // tabPage_BScanImage
            // 
            this.tabPage_BScanImage.Controls.Add(this.panel_BScan);
            this.tabPage_BScanImage.Location = new System.Drawing.Point(4, 29);
            this.tabPage_BScanImage.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.tabPage_BScanImage.Name = "tabPage_BScanImage";
            this.tabPage_BScanImage.Size = new System.Drawing.Size(1237, 705);
            this.tabPage_BScanImage.TabIndex = 4;
            this.tabPage_BScanImage.Text = "B-Scan Image";
            this.tabPage_BScanImage.UseVisualStyleBackColor = true;
            // 
            // panel_BScan
            // 
            this.panel_BScan.BackColor = System.Drawing.SystemColors.Control;
            this.panel_BScan.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_BScan.Location = new System.Drawing.Point(0, 0);
            this.panel_BScan.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel_BScan.Name = "panel_BScan";
            this.panel_BScan.Size = new System.Drawing.Size(1237, 705);
            this.panel_BScan.TabIndex = 8;
            // 
            // tabPage_AScanSignal
            // 
            this.tabPage_AScanSignal.Controls.Add(this.panel_AScan_H);
            this.tabPage_AScanSignal.Location = new System.Drawing.Point(4, 29);
            this.tabPage_AScanSignal.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.tabPage_AScanSignal.Name = "tabPage_AScanSignal";
            this.tabPage_AScanSignal.Size = new System.Drawing.Size(1237, 705);
            this.tabPage_AScanSignal.TabIndex = 5;
            this.tabPage_AScanSignal.Text = "A-Scan Signal";
            this.tabPage_AScanSignal.UseVisualStyleBackColor = true;
            // 
            // panel_AScan_H
            // 
            this.panel_AScan_H.BackColor = System.Drawing.SystemColors.Control;
            this.panel_AScan_H.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_AScan_H.Location = new System.Drawing.Point(0, 0);
            this.panel_AScan_H.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel_AScan_H.Name = "panel_AScan_H";
            this.panel_AScan_H.Size = new System.Drawing.Size(1237, 705);
            this.panel_AScan_H.TabIndex = 7;
            // 
            // panel_CScan
            // 
            this.panel_CScan.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_CScan.Location = new System.Drawing.Point(0, 0);
            this.panel_CScan.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.panel_CScan.Name = "panel_CScan";
            this.panel_CScan.Size = new System.Drawing.Size(150, 46);
            this.panel_CScan.TabIndex = 0;
            // 
            // FormMain
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.BackColor = System.Drawing.SystemColors.Control;
            this.ClientSize = new System.Drawing.Size(1245, 847);
            this.Controls.Add(this.panel_Image);
            this.Controls.Add(this.statusStrip_Encoder);
            this.Controls.Add(this.panel_T);
            this.Controls.Add(this.menuStrip);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
            this.Name = "FormMain";
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
            this.Text = "UT-View";
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_Main_FormClosed);
            this.Load += new System.EventHandler(this.FormMain_Load);
            this.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.Form_KeyPress);
            this.menuStrip.ResumeLayout(false);
            this.menuStrip.PerformLayout();
            this.panel_T.ResumeLayout(false);
            this.panel_TR.ResumeLayout(false);
            this.panel_TR.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDown_OffsetLine)).EndInit();
            this.toolStrip_Menu.ResumeLayout(false);
            this.toolStrip_Menu.PerformLayout();
            this.panel_TC.ResumeLayout(false);
            this.panel_TC.PerformLayout();
            this.panel_TL.ResumeLayout(false);
            this.panel_TL.PerformLayout();
            this.toolStrip_File.ResumeLayout(false);
            this.toolStrip_File.PerformLayout();
            this.statusStrip_Encoder.ResumeLayout(false);
            this.statusStrip_Encoder.PerformLayout();
            this.panel_Image.ResumeLayout(false);
            this.splitContainer.Panel1.ResumeLayout(false);
            this.splitContainer.Panel2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.splitContainer)).EndInit();
            this.splitContainer.ResumeLayout(false);
            this.tabControl.ResumeLayout(false);
            this.tabPage_BScanImage.ResumeLayout(false);
            this.tabPage_AScanSignal.ResumeLayout(false);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion
        private System.Windows.Forms.Timer timer_Paint;
		private System.Windows.Forms.MenuStrip menuStrip;
		private System.Windows.Forms.ToolStripMenuItem fileToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem inspectionToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem startToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem configToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_AcquisitionParametersConfig;
		private System.Windows.Forms.Panel panel_T;
		private System.Windows.Forms.ToolStripMenuItem saveFileConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem saveFileAcquisitionToolStripMenuItem;
		private System.Windows.Forms.SaveFileDialog saveFileDialog;
		private System.Windows.Forms.ToolStripMenuItem loadFileConfigToolStripMenuItem;
		private System.Windows.Forms.OpenFileDialog openFileDialog;
		private System.Windows.Forms.ToolStripMenuItem versionToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_ScanConfig;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_EncoderCalibration;
		private System.Windows.Forms.ToolStripMenuItem virtualChannelsConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem uTImageConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem loadFileAcquisitionToolStripMenuItem;
		private System.Windows.Forms.StatusStrip statusStrip_Encoder;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Trigger;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Encoder_A;
		private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_Encoder_B;
		private System.Windows.Forms.Panel panel_Image;
		private System.Windows.Forms.SplitContainer splitContainer;
		private System.Windows.Forms.Panel panel_CScan;
		private System.Windows.Forms.ToolStripMenuItem exportToNDTKitFileToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem viewToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem commentToolStripMenuItem;
		private System.ComponentModel.BackgroundWorker backgroundWorker;
		private System.Windows.Forms.ToolStripMenuItem statisticsToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem saveAcquisitionFileBINToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem loadAcquisitionFileBINToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem uTServerToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem uTClientToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem netConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem sWGateMeasurementToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem sendEthernetConfigPortToolStripMenuItem;
        private System.Windows.Forms.Panel panel_TR;
        private System.Windows.Forms.ToolStrip toolStrip_Menu;
        private System.Windows.Forms.ToolStripButton toolStripButton_StartStop;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
        private System.Windows.Forms.ToolStripButton toolStripButton_VCHConfig;
        private System.Windows.Forms.ToolStripButton toolStripButton_UTConfig;
        private System.Windows.Forms.ToolStripButton toolStripButton_ScanConfig;
        private System.Windows.Forms.ToolStripButton toolStripButton_EncoderConfig;
        private System.Windows.Forms.Panel panel_TC;
        private System.Windows.Forms.Panel panel_TL;
        private System.Windows.Forms.ToolStrip toolStrip_File;
        private System.Windows.Forms.ToolStripButton toolStripButton_LoadAcquisition;
        private System.Windows.Forms.ToolStripButton toolStripButton_SaveAcquisitionInc;
        private System.Windows.Forms.ToolStripButton toolStripButton_SaveAcquisition;
        private System.Windows.Forms.ToolStripSeparator toolStripSeparator3;
        private System.Windows.Forms.CheckBox checkBox_AutoSave;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_TriggerErrors;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabel_TriggerErrorsValue;
        private System.Windows.Forms.CheckBox checkBox_AssociatedCursors;
        private System.Windows.Forms.Button button_Clear;
        private System.Windows.Forms.Button button_Pause_Continue;
        private System.Windows.Forms.TabControl tabControl;
        private System.Windows.Forms.TabPage tabPage_BScanImage;
        private System.Windows.Forms.Panel panel_BScan;
        private System.Windows.Forms.TabPage tabPage_AScanSignal;
        private System.Windows.Forms.Panel panel_AScan_H;
        private System.Windows.Forms.Label label_OffsetLine;
        private System.Windows.Forms.NumericUpDown numericUpDown_OffsetLine;
        private System.Windows.Forms.ToolStripMenuItem aPPServerToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem aPPClientToolStripMenuItem;
        private System.Windows.Forms.ToolStripMenuItem saveEthernetConfigPortToolStripMenuItem;
    }
}

