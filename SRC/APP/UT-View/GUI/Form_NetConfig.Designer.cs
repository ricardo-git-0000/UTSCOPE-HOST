
namespace UTView.GUI
{
	partial class Form_NetConfig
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
			System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_NetConfig));
			this.ipAddressControl = new IPAddressControlLib.IPAddressControl();
			this.label1 = new System.Windows.Forms.Label();
			this.label2 = new System.Windows.Forms.Label();
			this.textBox_TCPPort = new System.Windows.Forms.TextBox();
			this.label3 = new System.Windows.Forms.Label();
			this.textBox_UDPPort = new System.Windows.Forms.TextBox();
			this.button2 = new System.Windows.Forms.Button();
			this.groupBox_ReadNetConfig = new System.Windows.Forms.GroupBox();
			this.backgroundWorker1 = new System.ComponentModel.BackgroundWorker();
			this.button_ReadNetConfig = new System.Windows.Forms.Button();
			this.label_IP = new System.Windows.Forms.Label();
			this.label_TCPPort = new System.Windows.Forms.Label();
			this.label_UDPPort = new System.Windows.Forms.Label();
			this.groupBox_ReadNetConfig.SuspendLayout();
			this.SuspendLayout();
			// 
			// ipAddressControl
			// 
			this.ipAddressControl.AllowInternalTab = false;
			this.ipAddressControl.AutoHeight = true;
			this.ipAddressControl.BackColor = System.Drawing.SystemColors.Window;
			this.ipAddressControl.BorderStyle = System.Windows.Forms.BorderStyle.Fixed3D;
			this.ipAddressControl.Cursor = System.Windows.Forms.Cursors.IBeam;
			this.ipAddressControl.Location = new System.Drawing.Point(105, 13);
			this.ipAddressControl.Margin = new System.Windows.Forms.Padding(4, 4, 4, 4);
			this.ipAddressControl.MinimumSize = new System.Drawing.Size(111, 22);
			this.ipAddressControl.Name = "ipAddressControl";
			this.ipAddressControl.ReadOnly = false;
			this.ipAddressControl.Size = new System.Drawing.Size(147, 22);
			this.ipAddressControl.TabIndex = 0;
			this.ipAddressControl.Text = "...";
			// 
			// label1
			// 
			this.label1.AutoSize = true;
			this.label1.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label1.Location = new System.Drawing.Point(12, 16);
			this.label1.Name = "label1";
			this.label1.Size = new System.Drawing.Size(86, 17);
			this.label1.TabIndex = 1;
			this.label1.Text = "IP Address";
			this.label1.Click += new System.EventHandler(this.label1_Click);
			// 
			// label2
			// 
			this.label2.AutoSize = true;
			this.label2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label2.Location = new System.Drawing.Point(12, 53);
			this.label2.Name = "label2";
			this.label2.Size = new System.Drawing.Size(73, 17);
			this.label2.TabIndex = 1;
			this.label2.Text = "TCP Port";
			this.label2.Click += new System.EventHandler(this.label1_Click);
			// 
			// textBox_TCPPort
			// 
			this.textBox_TCPPort.Location = new System.Drawing.Point(105, 50);
			this.textBox_TCPPort.Name = "textBox_TCPPort";
			this.textBox_TCPPort.Size = new System.Drawing.Size(55, 22);
			this.textBox_TCPPort.TabIndex = 2;
			this.textBox_TCPPort.Text = "88888";
			this.textBox_TCPPort.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// label3
			// 
			this.label3.AutoSize = true;
			this.label3.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label3.Location = new System.Drawing.Point(166, 53);
			this.label3.Name = "label3";
			this.label3.Size = new System.Drawing.Size(75, 17);
			this.label3.TabIndex = 1;
			this.label3.Text = "UDP Port";
			this.label3.Click += new System.EventHandler(this.label1_Click);
			// 
			// textBox_UDPPort
			// 
			this.textBox_UDPPort.Location = new System.Drawing.Point(247, 50);
			this.textBox_UDPPort.Name = "textBox_UDPPort";
			this.textBox_UDPPort.Size = new System.Drawing.Size(55, 22);
			this.textBox_UDPPort.TabIndex = 2;
			this.textBox_UDPPort.Text = "88888";
			this.textBox_UDPPort.TextAlign = System.Windows.Forms.HorizontalAlignment.Center;
			// 
			// button2
			// 
			this.button2.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button2.Location = new System.Drawing.Point(15, 95);
			this.button2.Name = "button2";
			this.button2.Size = new System.Drawing.Size(287, 30);
			this.button2.TabIndex = 3;
			this.button2.Text = "Save Net Config";
			this.button2.UseVisualStyleBackColor = true;
			this.button2.Click += new System.EventHandler(this.button2_Click);
			// 
			// groupBox_ReadNetConfig
			// 
			this.groupBox_ReadNetConfig.Controls.Add(this.label_UDPPort);
			this.groupBox_ReadNetConfig.Controls.Add(this.label_TCPPort);
			this.groupBox_ReadNetConfig.Controls.Add(this.label_IP);
			this.groupBox_ReadNetConfig.Controls.Add(this.button_ReadNetConfig);
			this.groupBox_ReadNetConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.groupBox_ReadNetConfig.ForeColor = System.Drawing.Color.Blue;
			this.groupBox_ReadNetConfig.Location = new System.Drawing.Point(12, 131);
			this.groupBox_ReadNetConfig.Name = "groupBox_ReadNetConfig";
			this.groupBox_ReadNetConfig.Size = new System.Drawing.Size(290, 140);
			this.groupBox_ReadNetConfig.TabIndex = 5;
			this.groupBox_ReadNetConfig.TabStop = false;
			this.groupBox_ReadNetConfig.Text = "Actual Net Config Parameteres";
			// 
			// button_ReadNetConfig
			// 
			this.button_ReadNetConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.button_ReadNetConfig.ForeColor = System.Drawing.SystemColors.ActiveCaptionText;
			this.button_ReadNetConfig.Location = new System.Drawing.Point(18, 101);
			this.button_ReadNetConfig.Name = "button_ReadNetConfig";
			this.button_ReadNetConfig.Size = new System.Drawing.Size(254, 30);
			this.button_ReadNetConfig.TabIndex = 5;
			this.button_ReadNetConfig.Text = "Read Net Config";
			this.button_ReadNetConfig.UseVisualStyleBackColor = true;
			this.button_ReadNetConfig.Click += new System.EventHandler(this.button1_Click_1);
			// 
			// label_IP
			// 
			this.label_IP.AutoSize = true;
			this.label_IP.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_IP.ForeColor = System.Drawing.Color.RoyalBlue;
			this.label_IP.Location = new System.Drawing.Point(15, 27);
			this.label_IP.Name = "label_IP";
			this.label_IP.Size = new System.Drawing.Size(168, 17);
			this.label_IP.TabIndex = 6;
			this.label_IP.Text = "IP Address: 192.168.2.10";
			// 
			// label_TCPPort
			// 
			this.label_TCPPort.AutoSize = true;
			this.label_TCPPort.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_TCPPort.ForeColor = System.Drawing.Color.RoyalBlue;
			this.label_TCPPort.Location = new System.Drawing.Point(15, 50);
			this.label_TCPPort.Name = "label_TCPPort";
			this.label_TCPPort.Size = new System.Drawing.Size(105, 17);
			this.label_TCPPort.TabIndex = 6;
			this.label_TCPPort.Text = "TCP Port: 5001";
			// 
			// label_UDPPort
			// 
			this.label_UDPPort.AutoSize = true;
			this.label_UDPPort.Font = new System.Drawing.Font("Microsoft Sans Serif", 7.8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
			this.label_UDPPort.ForeColor = System.Drawing.Color.RoyalBlue;
			this.label_UDPPort.Location = new System.Drawing.Point(15, 73);
			this.label_UDPPort.Name = "label_UDPPort";
			this.label_UDPPort.Size = new System.Drawing.Size(107, 17);
			this.label_UDPPort.TabIndex = 6;
			this.label_UDPPort.Text = "UDP Port: 6008";
			// 
			// Form_NetConfig
			// 
			this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
			this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
			this.ClientSize = new System.Drawing.Size(319, 283);
			this.Controls.Add(this.groupBox_ReadNetConfig);
			this.Controls.Add(this.button2);
			this.Controls.Add(this.textBox_UDPPort);
			this.Controls.Add(this.label3);
			this.Controls.Add(this.textBox_TCPPort);
			this.Controls.Add(this.label2);
			this.Controls.Add(this.label1);
			this.Controls.Add(this.ipAddressControl);
			this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
			this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
			this.Name = "Form_NetConfig";
			this.StartPosition = System.Windows.Forms.FormStartPosition.CenterScreen;
			this.Text = "Net Config";
			this.TopMost = true;
			this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_Closing);
			this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_Closed);
			this.groupBox_ReadNetConfig.ResumeLayout(false);
			this.groupBox_ReadNetConfig.PerformLayout();
			this.ResumeLayout(false);
			this.PerformLayout();

		}

		#endregion

		private IPAddressControlLib.IPAddressControl ipAddressControl;
		private System.Windows.Forms.Label label1;
		private System.Windows.Forms.Label label2;
		private System.Windows.Forms.TextBox textBox_TCPPort;
		private System.Windows.Forms.Label label3;
		private System.Windows.Forms.TextBox textBox_UDPPort;
		private System.Windows.Forms.Button button2;
		private System.Windows.Forms.GroupBox groupBox_ReadNetConfig;
		private System.Windows.Forms.Label label_UDPPort;
		private System.Windows.Forms.Label label_TCPPort;
		private System.Windows.Forms.Label label_IP;
		private System.Windows.Forms.Button button_ReadNetConfig;
		private System.ComponentModel.BackgroundWorker backgroundWorker1;
	}
}