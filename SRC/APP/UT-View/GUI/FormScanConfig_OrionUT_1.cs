using System.Collections.Generic;
using System.Drawing;
using System;
using System.Windows.Forms;
using WinControl;
using static UTView.GUI.FormUTConfig_SWGate;
using System.Windows.Forms.DataVisualization.Charting;
using UTView.TOOLS;

namespace UTView.GUI
{
    public partial class FormScanConfig_OrionUT_1 : Form
    {
        #region Data Types

        #endregion Data Types

        #region Fields

        private FormMain form_main_ = null;
        private GUIControl length_ = null;

        #endregion Fields

        #region Properties

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public FormScanConfig_OrionUT_1(FormMain form_main)
        {
            form_main_ = form_main;
            InitializeComponent();
            Create();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Create()
        {
            Int32 data_int;
            List<float> array_float = new List<float>();
            XMLAPPConfig xml = form_main_ != null ? new XMLAPPConfig(form_main_.XMLFile_APP) : null;

            // Pipe Length
            length_ = new GUIControl(this.Controls, "Pipe Length", "mm", button_FileConfig.Left, button_OK.Top - 1, 1, 50000, 0);
            if (xml != null && xml.Get_ControlPrecision(Constants.gui_SCAN_TRIGGER_LENGTH, out data_int)) length_.SetPrecision(data_int);
            array_float.Clear();
            if (xml != null) xml.Get_ControlSteps(Constants.gui_SCAN_TRIGGER_LENGTH, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add((float)0.5);
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                array_float.Add(50);
            }
            length_.Steps(array_float);
            if (xml != null && xml.Get_ControlIndex(Constants.gui_SCAN_TRIGGER_LENGTH, out data_int)) length_.SetStepIndex(data_int);

            button_FileConfig.Width = length_.Width;
            label_FileConfig.Left = button_FileConfig.Right + 3;

            button_OK.Left = label_FileConfig.Left;
            button_OK.Height = length_.Height;
            button_OK.Width = label_FileConfig.Width;

            //Point pnt = new Point(0, 0);
            //Point corner = this.PointToScreen(pnt); // upper left in MainFrame coordinates
            //Point origin = this.PointToScreen(pnt); // MDIClient upperleft in MainFrame coordinates
            //int titleBarHeight = corner.Y - origin.Y - this.Location.Y;
            this.Height = button_OK.Bottom + (this.RectangleToScreen(this.ClientRectangle).Top - this.Top) + 5;
            this.Width = button_OK.Right + length_.Left() + (this.RectangleToScreen(this.ClientRectangle).Left - this.Left) + 5;
        }

        #endregion Public Methods

        #region Private Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void ButtonOK_Click(object sender, EventArgs e)
        {

        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void ButtonFileConfig_Click(object sender, EventArgs e)
        {

        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Form_Closed(object sender, FormClosedEventArgs e)
        {
            this.Dispose();

        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void Form_Closing(object sender, FormClosingEventArgs e)
        {
            this.Hide(); // hide the form instead of closing
            e.Cancel = true; // this cancels the close event.
        }

        #endregion Private Methods

        private void button1_Click(object sender, EventArgs e)
        {

        }
    }
}
