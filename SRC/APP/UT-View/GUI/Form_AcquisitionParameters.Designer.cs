namespace ScanView.GUI
{
    partial class Form_AcqParameters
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(Form_AcqParameters));
            this.panel_MaxtriggerSpeed = new System.Windows.Forms.Panel();
            this.label_MaxtriggerSpeed = new System.Windows.Forms.Label();
            this.panel_VCHName = new System.Windows.Forms.Panel();
            this.textBox_VCHName = new System.Windows.Forms.TextBox();
            this.button_VCHName = new System.Windows.Forms.Button();
            this.panel_ChangeVCH = new System.Windows.Forms.Panel();
            this.button_PrevVCH = new System.Windows.Forms.Button();
            this.button_NextVCH = new System.Windows.Forms.Button();
            this.panel_TabControl = new System.Windows.Forms.Panel();
            this.tabControl1 = new System.Windows.Forms.TabControl();
            this.tabPage_Pulser = new System.Windows.Forms.TabPage();
            this.panel_Pulser = new System.Windows.Forms.Panel();
            this.tabPage1 = new System.Windows.Forms.TabPage();
            this.panel_MaxtriggerSpeed.SuspendLayout();
            this.panel_VCHName.SuspendLayout();
            this.panel_ChangeVCH.SuspendLayout();
            this.panel_TabControl.SuspendLayout();
            this.tabControl1.SuspendLayout();
            this.tabPage_Pulser.SuspendLayout();
            this.SuspendLayout();
            // 
            // panel_MaxtriggerSpeed
            // 
            this.panel_MaxtriggerSpeed.Controls.Add(this.label_MaxtriggerSpeed);
            this.panel_MaxtriggerSpeed.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_MaxtriggerSpeed.Location = new System.Drawing.Point(0, 0);
            this.panel_MaxtriggerSpeed.Name = "panel_MaxtriggerSpeed";
            this.panel_MaxtriggerSpeed.Size = new System.Drawing.Size(869, 39);
            this.panel_MaxtriggerSpeed.TabIndex = 1;
            // 
            // label_MaxtriggerSpeed
            // 
            this.label_MaxtriggerSpeed.AutoSize = true;
            this.label_MaxtriggerSpeed.Location = new System.Drawing.Point(355, 9);
            this.label_MaxtriggerSpeed.Name = "label_MaxtriggerSpeed";
            this.label_MaxtriggerSpeed.Size = new System.Drawing.Size(46, 17);
            this.label_MaxtriggerSpeed.TabIndex = 0;
            this.label_MaxtriggerSpeed.Text = "label1";
            // 
            // panel_VCHName
            // 
            this.panel_VCHName.Controls.Add(this.textBox_VCHName);
            this.panel_VCHName.Controls.Add(this.button_VCHName);
            this.panel_VCHName.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_VCHName.Location = new System.Drawing.Point(0, 39);
            this.panel_VCHName.Name = "panel_VCHName";
            this.panel_VCHName.Size = new System.Drawing.Size(869, 39);
            this.panel_VCHName.TabIndex = 2;
            // 
            // textBox_VCHName
            // 
            this.textBox_VCHName.Location = new System.Drawing.Point(41, 8);
            this.textBox_VCHName.Name = "textBox_VCHName";
            this.textBox_VCHName.Size = new System.Drawing.Size(657, 22);
            this.textBox_VCHName.TabIndex = 2;
            // 
            // button_VCHName
            // 
            this.button_VCHName.Location = new System.Drawing.Point(704, 8);
            this.button_VCHName.Name = "button_VCHName";
            this.button_VCHName.Size = new System.Drawing.Size(75, 23);
            this.button_VCHName.TabIndex = 1;
            this.button_VCHName.Text = "button1";
            this.button_VCHName.UseVisualStyleBackColor = true;
            // 
            // panel_ChangeVCH
            // 
            this.panel_ChangeVCH.Controls.Add(this.button_PrevVCH);
            this.panel_ChangeVCH.Controls.Add(this.button_NextVCH);
            this.panel_ChangeVCH.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_ChangeVCH.Location = new System.Drawing.Point(0, 78);
            this.panel_ChangeVCH.Name = "panel_ChangeVCH";
            this.panel_ChangeVCH.Size = new System.Drawing.Size(869, 39);
            this.panel_ChangeVCH.TabIndex = 3;
            // 
            // button_PrevVCH
            // 
            this.button_PrevVCH.Location = new System.Drawing.Point(363, 8);
            this.button_PrevVCH.Name = "button_PrevVCH";
            this.button_PrevVCH.Size = new System.Drawing.Size(75, 23);
            this.button_PrevVCH.TabIndex = 2;
            this.button_PrevVCH.Text = "button2";
            this.button_PrevVCH.UseVisualStyleBackColor = true;
            // 
            // button_NextVCH
            // 
            this.button_NextVCH.Location = new System.Drawing.Point(704, 8);
            this.button_NextVCH.Name = "button_NextVCH";
            this.button_NextVCH.Size = new System.Drawing.Size(75, 23);
            this.button_NextVCH.TabIndex = 1;
            this.button_NextVCH.Text = "button1";
            this.button_NextVCH.UseVisualStyleBackColor = true;
            // 
            // panel_TabControl
            // 
            this.panel_TabControl.Controls.Add(this.tabControl1);
            this.panel_TabControl.Dock = System.Windows.Forms.DockStyle.Fill;
            this.panel_TabControl.Location = new System.Drawing.Point(0, 117);
            this.panel_TabControl.Name = "panel_TabControl";
            this.panel_TabControl.Size = new System.Drawing.Size(869, 333);
            this.panel_TabControl.TabIndex = 4;
            // 
            // tabControl1
            // 
            this.tabControl1.Controls.Add(this.tabPage_Pulser);
            this.tabControl1.Controls.Add(this.tabPage1);
            this.tabControl1.Dock = System.Windows.Forms.DockStyle.Fill;
            this.tabControl1.Location = new System.Drawing.Point(0, 0);
            this.tabControl1.Name = "tabControl1";
            this.tabControl1.SelectedIndex = 0;
            this.tabControl1.Size = new System.Drawing.Size(869, 333);
            this.tabControl1.TabIndex = 1;
            // 
            // tabPage_Pulser
            // 
            this.tabPage_Pulser.Controls.Add(this.panel_Pulser);
            this.tabPage_Pulser.Location = new System.Drawing.Point(4, 25);
            this.tabPage_Pulser.Name = "tabPage_Pulser";
            this.tabPage_Pulser.Padding = new System.Windows.Forms.Padding(3);
            this.tabPage_Pulser.Size = new System.Drawing.Size(861, 304);
            this.tabPage_Pulser.TabIndex = 1;
            this.tabPage_Pulser.Text = "Pulser";
            this.tabPage_Pulser.UseVisualStyleBackColor = true;
            // 
            // panel_Pulser
            // 
            this.panel_Pulser.Dock = System.Windows.Forms.DockStyle.Top;
            this.panel_Pulser.Location = new System.Drawing.Point(3, 3);
            this.panel_Pulser.Name = "panel_Pulser";
            this.panel_Pulser.Size = new System.Drawing.Size(855, 195);
            this.panel_Pulser.TabIndex = 0;
            // 
            // tabPage1
            // 
            this.tabPage1.Location = new System.Drawing.Point(4, 25);
            this.tabPage1.Name = "tabPage1";
            this.tabPage1.Padding = new System.Windows.Forms.Padding(3);
            this.tabPage1.Size = new System.Drawing.Size(861, 304);
            this.tabPage1.TabIndex = 2;
            this.tabPage1.Text = "tabPage1";
            this.tabPage1.UseVisualStyleBackColor = true;
            // 
            // Form_AcqParameters
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(869, 450);
            this.Controls.Add(this.panel_TabControl);
            this.Controls.Add(this.panel_ChangeVCH);
            this.Controls.Add(this.panel_VCHName);
            this.Controls.Add(this.panel_MaxtriggerSpeed);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Name = "Form_AcqParameters";
            this.Text = "Acquisition Parameters";
            this.Load += new System.EventHandler(this.Form_AcquisitionParameters_Load);
            this.panel_MaxtriggerSpeed.ResumeLayout(false);
            this.panel_MaxtriggerSpeed.PerformLayout();
            this.panel_VCHName.ResumeLayout(false);
            this.panel_VCHName.PerformLayout();
            this.panel_ChangeVCH.ResumeLayout(false);
            this.panel_TabControl.ResumeLayout(false);
            this.tabControl1.ResumeLayout(false);
            this.tabPage_Pulser.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion
        private System.Windows.Forms.Panel panel_MaxtriggerSpeed;
        private System.Windows.Forms.Label label_MaxtriggerSpeed;
        private System.Windows.Forms.Panel panel_VCHName;
        private System.Windows.Forms.TextBox textBox_VCHName;
        private System.Windows.Forms.Button button_VCHName;
        private System.Windows.Forms.Panel panel_ChangeVCH;
        private System.Windows.Forms.Button button_PrevVCH;
        private System.Windows.Forms.Button button_NextVCH;
        private System.Windows.Forms.Panel panel_TabControl;
        private System.Windows.Forms.TabControl tabControl1;
        private System.Windows.Forms.TabPage tabPage_Pulser;
        private System.Windows.Forms.TabPage tabPage1;
        private System.Windows.Forms.Panel panel_Pulser;
    }
}