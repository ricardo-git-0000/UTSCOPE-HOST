using System;
using System.ComponentModel;
using System.Windows.Forms;

namespace UTView.GUI
{
	public class DockPanel_AcqParametersInformation : DockPanel_ToolWindow
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>

        #region Fields

        private System.Windows.Forms.PropertyGrid propertyGrid;
        private System.Windows.Forms.ComboBox comboBox;
        private System.Windows.Forms.MenuStrip menuStrip1;
        private System.Windows.Forms.ToolStripMenuItem fileToolStripMenuItem;

        private System.ComponentModel.IContainer components = null;

        private SITAUConfig sitau_cfg_;

        #endregion

        public DockPanel_AcqParametersInformation()
        {
            //InitializeComponent();

            // propertyGrid
            this.propertyGrid = new PropertyGrid
            {
                Dock = DockStyle.Fill,
                LineColor = System.Drawing.SystemColors.ScrollBar,
                Location = new System.Drawing.Point(0, 28),
                Name = "propertyGrid",
                Size = new System.Drawing.Size(285, 422),
                TabIndex = 1,
            };
            sitau_cfg_ = new SITAUConfig();
            // show statistics
            this.propertyGrid.SelectedObject = sitau_cfg_;
            this.propertyGrid.ExpandAllGridItems();


            // comboBox
            this.comboBox = new ComboBox
            {
                Dock = DockStyle.Top,
                DropDownStyle = ComboBoxStyle.DropDownList,
                Location = new System.Drawing.Point(0, 28),
                Name = "comboBox",
                Size = new System.Drawing.Size(285, 24),
                TabIndex = 2
            };
            this.comboBox.Items.AddRange(new object[] { "propertyGrid" });

            // fileToolStripMenuItem
            this.fileToolStripMenuItem = new ToolStripMenuItem
            {
                Name = "fileToolStripMenuItem",
                Size = new System.Drawing.Size(44, 24),
                Text = "File"
            };

            // menuStrip1
            this.menuStrip1 = new MenuStrip
            { 
                Location = new System.Drawing.Point(0, 0),
                Name = "menuStrip1",
                Size = new System.Drawing.Size(285, 28),
                TabIndex = 3,
                Text = "menuStrip1"
            };
            this.menuStrip1.Items.AddRange(new ToolStripItem[] {this.fileToolStripMenuItem});
            this.menuStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.menuStrip1.SuspendLayout();

            this.SuspendLayout();
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(285, 450);
            this.Controls.Add(this.comboBox);
            this.Controls.Add(this.propertyGrid);
            this.Controls.Add(this.menuStrip1);
            this.MainMenuStrip = this.menuStrip1;
            this.Name = "Form_ParametersInformation";
            this.Text = "Form1";
            this.FormBorderStyle = FormBorderStyle.FixedToolWindow;
            this.menuStrip1.ResumeLayout(false);
            this.menuStrip1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

            comboBox.SelectedIndex = 0;
            //propertyGrid.SelectedObject = propertyGrid;
        }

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

        public void UpdateValues()
        {
            this.propertyGrid.SelectedObject = sitau_cfg_;
        }

        #region Methos Internal

        internal class SITAUConfig
        {
            // General with black ------------------------------------
            // Total pixels count
            [Category("Pulser")]
            public String PulserWidth
            {
                get { return 2000.ToString() + " ns"; }
            }
            // Pixels without black
            [Category("0: General")]
            public int PixelsWithoutBlack
            {
                get { return 100; }
            }

            // Constructor
            public SITAUConfig()
            {
            }
        }

        #endregion
    }
}
