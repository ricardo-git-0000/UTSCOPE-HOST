namespace UTView.GUI
{
    partial class FormScanConfig_OrionUT_1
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(FormScanConfig_OrionUT_1));
            this.button_OK = new System.Windows.Forms.Button();
            this.button_FileConfig = new System.Windows.Forms.Button();
            this.label_FileConfig = new System.Windows.Forms.Label();
            this.SuspendLayout();
            // 
            // button_OK
            // 
            this.button_OK.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Bold, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_OK.Location = new System.Drawing.Point(184, 57);
            this.button_OK.Name = "button_OK";
            this.button_OK.Size = new System.Drawing.Size(963, 108);
            this.button_OK.TabIndex = 0;
            this.button_OK.Text = "OK";
            this.button_OK.UseVisualStyleBackColor = true;
            this.button_OK.Click += new System.EventHandler(this.button1_Click);
            // 
            // button_FileConfig
            // 
            this.button_FileConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.button_FileConfig.Location = new System.Drawing.Point(12, 9);
            this.button_FileConfig.Name = "button_FileConfig";
            this.button_FileConfig.Size = new System.Drawing.Size(166, 40);
            this.button_FileConfig.TabIndex = 1;
            this.button_FileConfig.Text = "File Config";
            this.button_FileConfig.UseVisualStyleBackColor = true;
            // 
            // label_FileConfig
            // 
            this.label_FileConfig.BackColor = System.Drawing.SystemColors.GradientActiveCaption;
            this.label_FileConfig.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle;
            this.label_FileConfig.Font = new System.Drawing.Font("Microsoft Sans Serif", 10F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.label_FileConfig.Location = new System.Drawing.Point(184, 9);
            this.label_FileConfig.Name = "label_FileConfig";
            this.label_FileConfig.Size = new System.Drawing.Size(963, 40);
            this.label_FileConfig.TabIndex = 3;
            this.label_FileConfig.Text = "Last Configuration";
            this.label_FileConfig.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // FormScanConfig_OrionUT_1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(9F, 20F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1160, 180);
            this.Controls.Add(this.label_FileConfig);
            this.Controls.Add(this.button_FileConfig);
            this.Controls.Add(this.button_OK);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.SizableToolWindow;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.Name = "FormScanConfig_OrionUT_1";
            this.Text = "Scan Config";
            this.TopMost = true;
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.Form_Closing);
            this.FormClosed += new System.Windows.Forms.FormClosedEventHandler(this.Form_Closed);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button button_OK;
        private System.Windows.Forms.Button button_FileConfig;
        private System.Windows.Forms.Label label_FileConfig;
    }
}