namespace UTView.GUI
{
	partial class Form_VirtualChannels
	{
		/// <summary>
		/// Required designer variable.
		/// </summary>
		private System.ComponentModel.IContainer components = null;

		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null))
			{
				components.Dispose();
			}
			base.Dispose(disposing);
		}

		#region Windows Form Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		private void InitializeComponent()
		{
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_VirtualChannels));
			this.panel_VCH = new System.Windows.Forms.Panel();
			this.button_Add = new System.Windows.Forms.Button();
			this.button_Delete = new System.Windows.Forms.Button();
			this.groupBox_AddVirtualChannel = new System.Windows.Forms.GroupBox();
			this.groupBox_Mode = new System.Windows.Forms.GroupBox();
			this.radioButton_TR = new System.Windows.Forms.RadioButton();
			this.radioButton_PE = new System.Windows.Forms.RadioButton();
			this.label_RXConnector = new System.Windows.Forms.Label();
			this.comboBox_RXConnector = new System.Windows.Forms.ComboBox();
			this.textBox_VCH = new System.Windows.Forms.TextBox();
			this.label_TXConnector = new System.Windows.Forms.Label();
			this.label_Name = new System.Windows.Forms.Label();
			this.comboBox_TXConnector = new System.Windows.Forms.ComboBox();
			this.groupBox_AddVirtualChannel.SuspendLayout();
			this.groupBox_Mode.SuspendLayout();
			this.SuspendLayout();
			// 
			// panel_VCH
			// 
			this.panel_VCH.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.panel_VCH.Location = new System.Drawing.Point(12, 272);
			this.panel_VCH.Name = "panel_VCH";
			this.panel_VCH.Size = new System.Drawing.Size(496, 184);
			this.panel_VCH.TabIndex = 0;
			// 
			// button_Add
			// 
			this.button_Add.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_Add.Location = new System.Drawing.Point(10, 160);
			this.button_Add.Name = "button_Add";
			this.button_Add.Size = new System.Drawing.Size(473, 37);
			this.button_Add.TabIndex = 1;
			this.button_Add.Text = "Add";
			this.button_Add.UseVisualStyleBackColor = true;
			this.button_Add.Click += new System.EventHandler(this.button_Add_Click);
			// 
			// button_Delete
			// 
			this.button_Delete.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_Delete.Location = new System.Drawing.Point(22, 229);
			this.button_Delete.Name = "button_Delete";
			this.button_Delete.Size = new System.Drawing.Size(473, 37);
			this.button_Delete.TabIndex = 1;
			this.button_Delete.Text = "Delete";
			this.button_Delete.UseVisualStyleBackColor = true;
			this.button_Delete.Click += new System.EventHandler(this.button_Delete_Click);
			// 
			// groupBox_AddVirtualChannel
			// 
			this.groupBox_AddVirtualChannel.Controls.Add(this.groupBox_Mode);
			this.groupBox_AddVirtualChannel.Controls.Add(this.label_RXConnector);
			this.groupBox_AddVirtualChannel.Controls.Add(this.comboBox_RXConnector);
			this.groupBox_AddVirtualChannel.Controls.Add(this.textBox_VCH);
			this.groupBox_AddVirtualChannel.Controls.Add(this.button_Add);
			this.groupBox_AddVirtualChannel.Controls.Add(this.label_TXConnector);
			this.groupBox_AddVirtualChannel.Controls.Add(this.label_Name);
			this.groupBox_AddVirtualChannel.Controls.Add(this.comboBox_TXConnector);
			this.groupBox_AddVirtualChannel.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_AddVirtualChannel.Location = new System.Drawing.Point(12, 12);
			this.groupBox_AddVirtualChannel.Name = "groupBox_AddVirtualChannel";
			this.groupBox_AddVirtualChannel.Size = new System.Drawing.Size(496, 211);
			this.groupBox_AddVirtualChannel.TabIndex = 2;
			this.groupBox_AddVirtualChannel.TabStop = false;
			this.groupBox_AddVirtualChannel.Text = "Add Virtual Channel";
			// 
			// groupBox_Mode
			// 
			this.groupBox_Mode.Controls.Add(this.radioButton_TR);
			this.groupBox_Mode.Controls.Add(this.radioButton_PE);
			this.groupBox_Mode.Location = new System.Drawing.Point(10, 94);
			this.groupBox_Mode.Name = "groupBox_Mode";
			this.groupBox_Mode.Size = new System.Drawing.Size(473, 60);
			this.groupBox_Mode.TabIndex = 5;
			this.groupBox_Mode.TabStop = false;
			this.groupBox_Mode.Text = "Virtual Channel Mode";
			// 
			// radioButton_TR
			// 
			this.radioButton_TR.AutoSize = true;
			this.radioButton_TR.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_TR.Location = new System.Drawing.Point(267, 31);
			this.radioButton_TR.Name = "radioButton_TR";
			this.radioButton_TR.Size = new System.Drawing.Size(113, 21);
			this.radioButton_TR.TabIndex = 0;
			this.radioButton_TR.Text = "Transmission";
			this.radioButton_TR.UseVisualStyleBackColor = true;
			// 
			// radioButton_PE
			// 
			this.radioButton_PE.AutoSize = true;
			this.radioButton_PE.Checked = true;
			this.radioButton_PE.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.radioButton_PE.Location = new System.Drawing.Point(26, 31);
			this.radioButton_PE.Name = "radioButton_PE";
			this.radioButton_PE.Size = new System.Drawing.Size(185, 21);
			this.radioButton_PE.TabIndex = 0;
			this.radioButton_PE.TabStop = true;
			this.radioButton_PE.Text = "Pulse-Echo / Pitch-Catch";
			this.radioButton_PE.UseVisualStyleBackColor = true;
			// 
			// label_RXConnector
			// 
			this.label_RXConnector.AutoSize = true;
			this.label_RXConnector.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_RXConnector.Location = new System.Drawing.Point(257, 57);
			this.label_RXConnector.Name = "label_RXConnector";
			this.label_RXConnector.Size = new System.Drawing.Size(133, 17);
			this.label_RXConnector.TabIndex = 4;
			this.label_RXConnector.Text = "Receiver Connector";
			// 
			// comboBox_RXConnector
			// 
			this.comboBox_RXConnector.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.comboBox_RXConnector.FormattingEnabled = true;
			this.comboBox_RXConnector.Location = new System.Drawing.Point(396, 54);
			this.comboBox_RXConnector.Name = "comboBox_RXConnector";
			this.comboBox_RXConnector.Size = new System.Drawing.Size(87, 24);
			this.comboBox_RXConnector.TabIndex = 3;
			// 
			// textBox_VCH
			// 
			this.textBox_VCH.Location = new System.Drawing.Point(58, 26);
			this.textBox_VCH.Name = "textBox_VCH";
			this.textBox_VCH.Size = new System.Drawing.Size(425, 22);
			this.textBox_VCH.TabIndex = 2;
			// 
			// label_TXConnector
			// 
			this.label_TXConnector.AutoSize = true;
			this.label_TXConnector.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_TXConnector.Location = new System.Drawing.Point(7, 57);
			this.label_TXConnector.Name = "label_TXConnector";
			this.label_TXConnector.Size = new System.Drawing.Size(121, 17);
			this.label_TXConnector.TabIndex = 1;
			this.label_TXConnector.Text = "Emitter Connector";
			// 
			// label_Name
			// 
			this.label_Name.AutoSize = true;
			this.label_Name.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_Name.Location = new System.Drawing.Point(7, 29);
			this.label_Name.Name = "label_Name";
			this.label_Name.Size = new System.Drawing.Size(45, 17);
			this.label_Name.TabIndex = 1;
			this.label_Name.Text = "Name";
			// 
			// comboBox_TXConnector
			// 
			this.comboBox_TXConnector.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.comboBox_TXConnector.FormattingEnabled = true;
			this.comboBox_TXConnector.Location = new System.Drawing.Point(134, 54);
			this.comboBox_TXConnector.Name = "comboBox_TXConnector";
			this.comboBox_TXConnector.Size = new System.Drawing.Size(87, 24);
			this.comboBox_TXConnector.TabIndex = 0;
			// 
			// Form_VirtualChannels
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(536, 634);
			this.Controls.Add(this.groupBox_AddVirtualChannel);
			this.Controls.Add(this.button_Delete);
			this.Controls.Add(this.panel_VCH);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "Form_VirtualChannels";
			this.Text = "Virtual Channels";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_FormClosing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_FormClosed);
			this.Shown += new System.EventHandler(this.Form_Shown);
			this.groupBox_AddVirtualChannel.ResumeLayout(false);
			this.groupBox_AddVirtualChannel.PerformLayout();
			this.groupBox_Mode.ResumeLayout(false);
			this.groupBox_Mode.PerformLayout();
			this.ResumeLayout(false);

		}

		#endregion

		private System.Windows.Forms.Panel panel_VCH;
		private System.Windows.Forms.Button button_Add;
		private System.Windows.Forms.Button button_Delete;
		private System.Windows.Forms.GroupBox groupBox_AddVirtualChannel;
		private System.Windows.Forms.Label label_TXConnector;
		private System.Windows.Forms.ComboBox comboBox_TXConnector;
		private System.Windows.Forms.TextBox textBox_VCH;
		private System.Windows.Forms.Label label_Name;
		private System.Windows.Forms.Label label_RXConnector;
		private System.Windows.Forms.ComboBox comboBox_RXConnector;
		private System.Windows.Forms.GroupBox groupBox_Mode;
		private System.Windows.Forms.RadioButton radioButton_TR;
		private System.Windows.Forms.RadioButton radioButton_PE;
	}
}