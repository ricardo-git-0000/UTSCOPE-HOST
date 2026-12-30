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
			this.inspectionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.startToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.toolStripMenuItem1 = new System.Windows.Forms.ToolStripMenuItem();
			this.configToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.virtualChannelsConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.MenuItem_AcquisitionParametersConfig = new System.Windows.Forms.ToolStripMenuItem();
			this.MenuItem_ScanConfig = new System.Windows.Forms.ToolStripMenuItem();
			this.MenuItem_EncoderCalibration = new System.Windows.Forms.ToolStripMenuItem();
			this.uTImageConfigToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.versionToolStripMenuItem = new System.Windows.Forms.ToolStripMenuItem();
			this.panel_T = new System.Windows.Forms.Panel();
			this.panel2 = new System.Windows.Forms.Panel();
			this.checkBox_NoPaint = new System.Windows.Forms.CheckBox();
			this.panel_TL = new System.Windows.Forms.Panel();
			this.toolStrip_Menu = new System.Windows.Forms.ToolStrip();
			this.toolStripButton__SaveAcquisitionInc = new System.Windows.Forms.ToolStripButton();
			this.toolStripButton_SaveAcquisition = new System.Windows.Forms.ToolStripButton();
			this.toolStripSeparator1 = new System.Windows.Forms.ToolStripSeparator();
			this.toolStripButton_StartStop = new System.Windows.Forms.ToolStripButton();
			this.toolStripSeparator2 = new System.Windows.Forms.ToolStripSeparator();
			this.toolStripButton_VCHConfig = new System.Windows.Forms.ToolStripButton();
			this.toolStripButton_UTConfig = new System.Windows.Forms.ToolStripButton();
			this.toolStripButton_ScanConfig = new System.Windows.Forms.ToolStripButton();
			this.toolStripButton_EncoderConfig = new System.Windows.Forms.ToolStripButton();
			this.saveFileDialog = new System.Windows.Forms.SaveFileDialog();
			this.openFileDialog = new System.Windows.Forms.OpenFileDialog();
			this.panel_Image = new System.Windows.Forms.Panel();
			this.splitContainer = new System.Windows.Forms.SplitContainer();
			this.tabControl = new System.Windows.Forms.TabControl();
			this.tabPage_BScanImage = new System.Windows.Forms.TabPage();
			this.panel_BScan = new System.Windows.Forms.Panel();
			this.tabPage_AScanSignal = new System.Windows.Forms.TabPage();
			this.panel_AScan_H = new System.Windows.Forms.Panel();
			this.panel_CScan = new System.Windows.Forms.Panel();
			this.timer_Acquire = new System.Windows.Forms.Timer(this.components);
			this.menuStrip.SuspendLayout();
			this.panel_T.SuspendLayout();
			this.panel2.SuspendLayout();
			this.panel_TL.SuspendLayout();
			this.toolStrip_Menu.SuspendLayout();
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
			this.menuStrip.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.menuStrip.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.fileToolStripMenuItem,
            this.inspectionToolStripMenuItem,
            this.toolStripMenuItem1,
            this.configToolStripMenuItem,
            this.versionToolStripMenuItem});
			this.menuStrip.Location = new System.Drawing.Point(0, 0);
			this.menuStrip.Name = "menuStrip";
			this.menuStrip.Padding = new System.Windows.Forms.Padding(5, 2, 0, 2);
			this.menuStrip.Size = new System.Drawing.Size(957, 28);
			this.menuStrip.TabIndex = 10;
			this.menuStrip.Text = "menuStrip1";
			// 
			// fileToolStripMenuItem
			// 
			this.fileToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.saveFileConfigToolStripMenuItem,
            this.loadFileConfigToolStripMenuItem,
            this.saveFileAcquisitionToolStripMenuItem,
            this.loadFileAcquisitionToolStripMenuItem});
			this.fileToolStripMenuItem.Name = "fileToolStripMenuItem";
			this.fileToolStripMenuItem.Size = new System.Drawing.Size(46, 24);
			this.fileToolStripMenuItem.Text = "File";
			this.fileToolStripMenuItem.Click += new System.EventHandler(this.fileToolStripMenuItem_Click);
			// 
			// saveFileConfigToolStripMenuItem
			// 
			this.saveFileConfigToolStripMenuItem.Name = "saveFileConfigToolStripMenuItem";
			this.saveFileConfigToolStripMenuItem.Size = new System.Drawing.Size(230, 26);
			this.saveFileConfigToolStripMenuItem.Text = "Save File Config";
			this.saveFileConfigToolStripMenuItem.Click += new System.EventHandler(this.saveFileConfigToolStripMenuItem_Click);
			// 
			// loadFileConfigToolStripMenuItem
			// 
			this.loadFileConfigToolStripMenuItem.Name = "loadFileConfigToolStripMenuItem";
			this.loadFileConfigToolStripMenuItem.Size = new System.Drawing.Size(230, 26);
			this.loadFileConfigToolStripMenuItem.Text = "Load File Config";
			this.loadFileConfigToolStripMenuItem.Click += new System.EventHandler(this.loadFileConfigToolStripMenuItem_Click);
			// 
			// saveFileAcquisitionToolStripMenuItem
			// 
			this.saveFileAcquisitionToolStripMenuItem.Name = "saveFileAcquisitionToolStripMenuItem";
			this.saveFileAcquisitionToolStripMenuItem.Size = new System.Drawing.Size(230, 26);
			this.saveFileAcquisitionToolStripMenuItem.Text = "Save File Acquisition";
			this.saveFileAcquisitionToolStripMenuItem.Click += new System.EventHandler(this.saveFileAcquisitionToolStripMenuItem_Click);
			// 
			// loadFileAcquisitionToolStripMenuItem
			// 
			this.loadFileAcquisitionToolStripMenuItem.Name = "loadFileAcquisitionToolStripMenuItem";
			this.loadFileAcquisitionToolStripMenuItem.Size = new System.Drawing.Size(230, 26);
			this.loadFileAcquisitionToolStripMenuItem.Text = "Load File Acquisition";
			this.loadFileAcquisitionToolStripMenuItem.Click += new System.EventHandler(this.loadFileAcquisitionToolStripMenuItem_Click);
			// 
			// inspectionToolStripMenuItem
			// 
			this.inspectionToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.startToolStripMenuItem});
			this.inspectionToolStripMenuItem.Name = "inspectionToolStripMenuItem";
			this.inspectionToolStripMenuItem.Size = new System.Drawing.Size(91, 24);
			this.inspectionToolStripMenuItem.Text = "Inspection";
			// 
			// startToolStripMenuItem
			// 
			this.startToolStripMenuItem.Name = "startToolStripMenuItem";
			this.startToolStripMenuItem.Size = new System.Drawing.Size(123, 26);
			this.startToolStripMenuItem.Text = "Start";
			this.startToolStripMenuItem.Click += new System.EventHandler(this.startToolStripMenuItem_Click);
			// 
			// toolStripMenuItem1
			// 
			this.toolStripMenuItem1.Name = "toolStripMenuItem1";
			this.toolStripMenuItem1.Size = new System.Drawing.Size(14, 24);
			// 
			// configToolStripMenuItem
			// 
			this.configToolStripMenuItem.DropDownItems.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.virtualChannelsConfigToolStripMenuItem,
            this.MenuItem_AcquisitionParametersConfig,
            this.MenuItem_ScanConfig,
            this.MenuItem_EncoderCalibration,
            this.uTImageConfigToolStripMenuItem});
			this.configToolStripMenuItem.Name = "configToolStripMenuItem";
			this.configToolStripMenuItem.Size = new System.Drawing.Size(67, 24);
			this.configToolStripMenuItem.Text = "Config";
			// 
			// virtualChannelsConfigToolStripMenuItem
			// 
			this.virtualChannelsConfigToolStripMenuItem.Image = global::UTView.Properties.Resources.Tools_vch_a_16;
			this.virtualChannelsConfigToolStripMenuItem.Name = "virtualChannelsConfigToolStripMenuItem";
			this.virtualChannelsConfigToolStripMenuItem.Size = new System.Drawing.Size(291, 26);
			this.virtualChannelsConfigToolStripMenuItem.Text = "Virtual Channels Config";
			this.virtualChannelsConfigToolStripMenuItem.Click += new System.EventHandler(this.virtualChannelsConfigToolStripMenuItem_Click);
			// 
			// MenuItem_AcquisitionParametersConfig
			// 
			this.MenuItem_AcquisitionParametersConfig.Image = global::UTView.Properties.Resources.Tools_ut_c_16;
			this.MenuItem_AcquisitionParametersConfig.Name = "MenuItem_AcquisitionParametersConfig";
			this.MenuItem_AcquisitionParametersConfig.Size = new System.Drawing.Size(291, 26);
			this.MenuItem_AcquisitionParametersConfig.Text = "&Acquisition Parameters Config";
			this.MenuItem_AcquisitionParametersConfig.Click += new System.EventHandler(this.MenuItem_AcquisitionParametersConfig_Click);
			// 
			// MenuItem_ScanConfig
			// 
			this.MenuItem_ScanConfig.Image = global::UTView.Properties.Resources.Tools_scan_16;
			this.MenuItem_ScanConfig.Name = "MenuItem_ScanConfig";
			this.MenuItem_ScanConfig.Size = new System.Drawing.Size(291, 26);
			this.MenuItem_ScanConfig.Text = "Scan Config";
			this.MenuItem_ScanConfig.Click += new System.EventHandler(this.MenuItem_ScanConfig_Click);
			// 
			// MenuItem_EncoderCalibration
			// 
			this.MenuItem_EncoderCalibration.Image = global::UTView.Properties.Resources.Tools_enc_a_16;
			this.MenuItem_EncoderCalibration.Name = "MenuItem_EncoderCalibration";
			this.MenuItem_EncoderCalibration.Size = new System.Drawing.Size(291, 26);
			this.MenuItem_EncoderCalibration.Text = "Encoder Calibration";
			// 
			// uTImageConfigToolStripMenuItem
			// 
			this.uTImageConfigToolStripMenuItem.Name = "uTImageConfigToolStripMenuItem";
			this.uTImageConfigToolStripMenuItem.Size = new System.Drawing.Size(291, 26);
			this.uTImageConfigToolStripMenuItem.Text = "UT Image Config";
			this.uTImageConfigToolStripMenuItem.Click += new System.EventHandler(this.uTImageConfigToolStripMenuItem_Click);
			// 
			// versionToolStripMenuItem
			// 
			this.versionToolStripMenuItem.Name = "versionToolStripMenuItem";
			this.versionToolStripMenuItem.Size = new System.Drawing.Size(71, 24);
			this.versionToolStripMenuItem.Text = "Version";
			this.versionToolStripMenuItem.Click += new System.EventHandler(this.versionToolStripMenuItem_Click);
			// 
			// panel_T
			// 
			this.panel_T.Controls.Add(this.panel2);
			this.panel_T.Controls.Add(this.panel_TL);
			this.panel_T.Dock = System.Windows.Forms.DockStyle.Top;
			this.panel_T.Location = new System.Drawing.Point(0, 28);
			this.panel_T.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel_T.Name = "panel_T";
			this.panel_T.Size = new System.Drawing.Size(957, 32);
			this.panel_T.TabIndex = 11;
			// 
			// panel2
			// 
			this.panel2.Controls.Add(this.checkBox_NoPaint);
			this.panel2.Dock = System.Windows.Forms.DockStyle.Left;
			this.panel2.Location = new System.Drawing.Point(260, 0);
			this.panel2.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel2.Name = "panel2";
			this.panel2.Size = new System.Drawing.Size(200, 32);
			this.panel2.TabIndex = 9;
			// 
			// checkBox_NoPaint
			// 
			this.checkBox_NoPaint.AutoSize = true;
			this.checkBox_NoPaint.Dock = System.Windows.Forms.DockStyle.Left;
			this.checkBox_NoPaint.Location = new System.Drawing.Point(0, 0);
			this.checkBox_NoPaint.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.checkBox_NoPaint.Name = "checkBox_NoPaint";
			this.checkBox_NoPaint.Padding = new System.Windows.Forms.Padding(5, 5, 0, 0);
			this.checkBox_NoPaint.Size = new System.Drawing.Size(89, 32);
			this.checkBox_NoPaint.TabIndex = 11;
			this.checkBox_NoPaint.Text = "No Paint";
			this.checkBox_NoPaint.UseVisualStyleBackColor = true;
			// 
			// panel_TL
			// 
			this.panel_TL.Controls.Add(this.toolStrip_Menu);
			this.panel_TL.Dock = System.Windows.Forms.DockStyle.Left;
			this.panel_TL.Location = new System.Drawing.Point(0, 0);
			this.panel_TL.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel_TL.Name = "panel_TL";
			this.panel_TL.Size = new System.Drawing.Size(260, 32);
			this.panel_TL.TabIndex = 8;
			// 
			// toolStrip_Menu
			// 
			this.toolStrip_Menu.ImageScalingSize = new System.Drawing.Size(20, 20);
			this.toolStrip_Menu.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripButton__SaveAcquisitionInc,
            this.toolStripButton_SaveAcquisition,
            this.toolStripSeparator1,
            this.toolStripButton_StartStop,
            this.toolStripSeparator2,
            this.toolStripButton_VCHConfig,
            this.toolStripButton_UTConfig,
            this.toolStripButton_ScanConfig,
            this.toolStripButton_EncoderConfig});
			this.toolStrip_Menu.Location = new System.Drawing.Point(0, 0);
			this.toolStrip_Menu.Name = "toolStrip_Menu";
			this.toolStrip_Menu.Size = new System.Drawing.Size(260, 27);
			this.toolStrip_Menu.TabIndex = 5;
			this.toolStrip_Menu.Text = "toolStrip1";
			// 
			// toolStripButton__SaveAcquisitionInc
			// 
			this.toolStripButton__SaveAcquisitionInc.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton__SaveAcquisitionInc.Image = ((System.Drawing.Image)(resources.GetObject("toolStripButton__SaveAcquisitionInc.Image")));
			this.toolStripButton__SaveAcquisitionInc.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton__SaveAcquisitionInc.Name = "toolStripButton__SaveAcquisitionInc";
			this.toolStripButton__SaveAcquisitionInc.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton__SaveAcquisitionInc.Text = "toolStripButton1";
			this.toolStripButton__SaveAcquisitionInc.Click += new System.EventHandler(this.toolStripButton__SaveAcquisitionInc_Click);
			// 
			// toolStripButton_SaveAcquisition
			// 
			this.toolStripButton_SaveAcquisition.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_SaveAcquisition.Image = global::UTView.Properties.Resources.floppy2_16;
			this.toolStripButton_SaveAcquisition.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_SaveAcquisition.Name = "toolStripButton_SaveAcquisition";
			this.toolStripButton_SaveAcquisition.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_SaveAcquisition.Text = "toolStripButton1";
			this.toolStripButton_SaveAcquisition.Click += new System.EventHandler(this.saveFileAcquisitionToolStripMenuItem_Click);
			// 
			// toolStripSeparator1
			// 
			this.toolStripSeparator1.Name = "toolStripSeparator1";
			this.toolStripSeparator1.Size = new System.Drawing.Size(6, 27);
			// 
			// toolStripButton_StartStop
			// 
			this.toolStripButton_StartStop.CheckOnClick = true;
			this.toolStripButton_StartStop.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_StartStop.Image = global::UTView.Properties.Resources.run_16;
			this.toolStripButton_StartStop.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_StartStop.Name = "toolStripButton_StartStop";
			this.toolStripButton_StartStop.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_StartStop.Text = "toolStripButton5";
			this.toolStripButton_StartStop.Click += new System.EventHandler(this.startToolStripMenuItem_Click);
			// 
			// toolStripSeparator2
			// 
			this.toolStripSeparator2.Name = "toolStripSeparator2";
			this.toolStripSeparator2.Size = new System.Drawing.Size(6, 27);
			// 
			// toolStripButton_VCHConfig
			// 
			this.toolStripButton_VCHConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_VCHConfig.Image = global::UTView.Properties.Resources.Tools_vch_a_16;
			this.toolStripButton_VCHConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_VCHConfig.Name = "toolStripButton_VCHConfig";
			this.toolStripButton_VCHConfig.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_VCHConfig.Text = "toolStripButton1";
			this.toolStripButton_VCHConfig.Click += new System.EventHandler(this.virtualChannelsConfigToolStripMenuItem_Click);
			// 
			// toolStripButton_UTConfig
			// 
			this.toolStripButton_UTConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_UTConfig.Image = global::UTView.Properties.Resources.Tools_ut_c_16;
			this.toolStripButton_UTConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_UTConfig.Name = "toolStripButton_UTConfig";
			this.toolStripButton_UTConfig.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_UTConfig.Text = "toolStripButton2";
			this.toolStripButton_UTConfig.Click += new System.EventHandler(this.MenuItem_AcquisitionParametersConfig_Click);
			// 
			// toolStripButton_ScanConfig
			// 
			this.toolStripButton_ScanConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_ScanConfig.Image = global::UTView.Properties.Resources.Tools_scan_16;
			this.toolStripButton_ScanConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_ScanConfig.Name = "toolStripButton_ScanConfig";
			this.toolStripButton_ScanConfig.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_ScanConfig.Text = "toolStripButton1";
			this.toolStripButton_ScanConfig.Click += new System.EventHandler(this.MenuItem_ScanConfig_Click);
			// 
			// toolStripButton_EncoderConfig
			// 
			this.toolStripButton_EncoderConfig.DisplayStyle = System.Windows.Forms.ToolStripItemDisplayStyle.Image;
			this.toolStripButton_EncoderConfig.Image = global::UTView.Properties.Resources.Tools_enc_a_16;
			this.toolStripButton_EncoderConfig.ImageTransparentColor = System.Drawing.Color.Magenta;
			this.toolStripButton_EncoderConfig.Name = "toolStripButton_EncoderConfig";
			this.toolStripButton_EncoderConfig.Size = new System.Drawing.Size(29, 24);
			this.toolStripButton_EncoderConfig.Text = "toolStripButton1";
			this.toolStripButton_EncoderConfig.Click += new System.EventHandler(this.MenuItem_EncoderCalibration_Click);
			// 
			// panel_Image
			// 
			this.panel_Image.Controls.Add(this.splitContainer);
			this.panel_Image.Dock = System.Windows.Forms.DockStyle.Fill;
			this.panel_Image.Location = new System.Drawing.Point(0, 60);
			this.panel_Image.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel_Image.Name = "panel_Image";
			this.panel_Image.Size = new System.Drawing.Size(957, 582);
			this.panel_Image.TabIndex = 14;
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
			this.splitContainer.Size = new System.Drawing.Size(957, 582);
			this.splitContainer.SplitterDistance = 227;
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
			this.tabControl.Size = new System.Drawing.Size(957, 227);
			this.tabControl.SizeMode = System.Windows.Forms.TabSizeMode.FillToRight;
			this.tabControl.TabIndex = 5;
			// 
			// tabPage_BScanImage
			// 
			this.tabPage_BScanImage.Controls.Add(this.panel_BScan);
			this.tabPage_BScanImage.Location = new System.Drawing.Point(4, 25);
			this.tabPage_BScanImage.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.tabPage_BScanImage.Name = "tabPage_BScanImage";
			this.tabPage_BScanImage.Size = new System.Drawing.Size(949, 198);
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
			this.panel_BScan.Size = new System.Drawing.Size(949, 198);
			this.panel_BScan.TabIndex = 8;
			// 
			// tabPage_AScanSignal
			// 
			this.tabPage_AScanSignal.Controls.Add(this.panel_AScan_H);
			this.tabPage_AScanSignal.Location = new System.Drawing.Point(4, 25);
			this.tabPage_AScanSignal.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.tabPage_AScanSignal.Name = "tabPage_AScanSignal";
			this.tabPage_AScanSignal.Size = new System.Drawing.Size(949, 198);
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
			this.panel_AScan_H.Size = new System.Drawing.Size(949, 198);
			this.panel_AScan_H.TabIndex = 7;
			// 
			// panel_CScan
			// 
			this.panel_CScan.Dock = System.Windows.Forms.DockStyle.Fill;
			this.panel_CScan.Location = new System.Drawing.Point(0, 0);
			this.panel_CScan.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.panel_CScan.Name = "panel_CScan";
			this.panel_CScan.Size = new System.Drawing.Size(957, 351);
			this.panel_CScan.TabIndex = 0;
			// 
			// timer_Acquire
			// 
			this.timer_Acquire.Interval = 1;
			this.timer_Acquire.Tick += new System.EventHandler(this.timer_Acquire_Tick);
			// 
			// FormMain
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.BackColor = System.Drawing.SystemColors.Control;
			this.ClientSize = new System.Drawing.Size(957, 642);
			this.Controls.Add(this.panel_Image);
			this.Controls.Add(this.panel_T);
			this.Controls.Add(this.menuStrip);
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Margin = new System.Windows.Forms.Padding(3, 2, 3, 2);
			this.Name = "FormMain";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "UT-View";
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_Main_FormClosed);
			this.Load += new System.EventHandler(this.FormMain_Load);
			this.menuStrip.ResumeLayout(false);
			this.menuStrip.PerformLayout();
			this.panel_T.ResumeLayout(false);
			this.panel2.ResumeLayout(false);
			this.panel2.PerformLayout();
			this.panel_TL.ResumeLayout(false);
			this.panel_TL.PerformLayout();
			this.toolStrip_Menu.ResumeLayout(false);
			this.toolStrip_Menu.PerformLayout();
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
		private System.Windows.Forms.ToolStripMenuItem toolStripMenuItem1;
		private System.Windows.Forms.ToolStripMenuItem configToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_AcquisitionParametersConfig;
		private System.Windows.Forms.Panel panel_T;
		private System.Windows.Forms.Panel panel_TL;
		private System.Windows.Forms.ToolStrip toolStrip_Menu;
		private System.Windows.Forms.ToolStripButton toolStripButton_SaveAcquisition;
		private System.Windows.Forms.ToolStripButton toolStripButton_UTConfig;
		private System.Windows.Forms.ToolStripSeparator toolStripSeparator1;
		private System.Windows.Forms.ToolStripButton toolStripButton_StartStop;
		private System.Windows.Forms.ToolStripSeparator toolStripSeparator2;
		private System.Windows.Forms.ToolStripMenuItem saveFileConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem saveFileAcquisitionToolStripMenuItem;
		private System.Windows.Forms.SaveFileDialog saveFileDialog;
		private System.Windows.Forms.ToolStripMenuItem loadFileConfigToolStripMenuItem;
		private System.Windows.Forms.OpenFileDialog openFileDialog;
		private System.Windows.Forms.Panel panel2;
		private System.Windows.Forms.CheckBox checkBox_NoPaint;
		private System.Windows.Forms.ToolStripMenuItem versionToolStripMenuItem;
		private System.Windows.Forms.ToolStripButton toolStripButton__SaveAcquisitionInc;
		private System.Windows.Forms.Panel panel_Image;
		private System.Windows.Forms.SplitContainer splitContainer;
		private System.Windows.Forms.TabControl tabControl;
		private System.Windows.Forms.TabPage tabPage_BScanImage;
		private System.Windows.Forms.Panel panel_BScan;
		private System.Windows.Forms.TabPage tabPage_AScanSignal;
		private System.Windows.Forms.Panel panel_CScan;
		private System.Windows.Forms.Panel panel_AScan_H;
		private System.Windows.Forms.Timer timer_Acquire;
		private System.Windows.Forms.ToolStripButton toolStripButton_ScanConfig;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_ScanConfig;
		private System.Windows.Forms.ToolStripButton toolStripButton_EncoderConfig;
		private System.Windows.Forms.ToolStripMenuItem MenuItem_EncoderCalibration;
		private System.Windows.Forms.ToolStripButton toolStripButton_VCHConfig;
		private System.Windows.Forms.ToolStripMenuItem virtualChannelsConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem uTImageConfigToolStripMenuItem;
		private System.Windows.Forms.ToolStripMenuItem loadFileAcquisitionToolStripMenuItem;
	}
}

