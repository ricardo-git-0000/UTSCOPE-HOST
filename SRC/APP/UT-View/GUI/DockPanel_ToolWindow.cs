using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using WeifenLuo.WinFormsUI.Docking;

namespace UTView.GUI
{
    public class DockPanel_ToolWindow : DockContent
    {
        #region Fields

        private System.ComponentModel.IContainer components = null;
        private System.Windows.Forms.ContextMenuStrip contextMenuStrip1;

        #endregion

        public DockPanel_ToolWindow()
        {
            AutoScaleMode = AutoScaleMode.Dpi;

            this.components = new System.ComponentModel.Container();
            this.contextMenuStrip1 = new System.Windows.Forms.ContextMenuStrip(this.components);
            this.contextMenuStrip1.SuspendLayout();
            this.SuspendLayout();
            // 
            // ToolWindow
            // 
            this.ClientSize = new System.Drawing.Size(292, 266);
            this.DockAreas = ((DockAreas)(((((DockAreas.Float | DockAreas.DockLeft)
                        | DockAreas.DockRight)
                        | DockAreas.DockTop)
                        | DockAreas.DockBottom)));
            this.Name = "ToolWindow";
            this.TabText = "ToolWindow";
            this.Text = "ToolWindow";
            this.FormBorderStyle = FormBorderStyle.FixedToolWindow;
            this.contextMenuStrip1.ResumeLayout(false);
            this.ResumeLayout(false);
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
    }
}
