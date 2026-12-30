using SITAUWrapper;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace ScanView.GUI
{
    public partial class Form_AcqParameters : Form
    {
        #region Fields

        private CheckBox pulser_enabled_ = null;
        private Font pulser_enabled_font_ = new Font("Microsoft Sans Serif", 10, FontStyle.Bold);//, GraphicsUnit.Pixel);
        private CGUI_Control pulse_amplitude_= null;
        private CGUI_Control pulse_width_ = null;
        private CGUI_Control pulses_number_ = null;

        #endregion

        #region Properties

        #endregion

        #region Members Public

        public Form_AcqParameters()
        {
            InitializeComponent();
        }

        private void Form_AcquisitionParameters_Load(object sender, EventArgs e)
        {
            pulser_enabled_ = new CheckBox
            {
                Name = "pulser_enabled_",
                Text = "Enabled",
                ForeColor = Color.CornflowerBlue,
                Font = pulser_enabled_font_,
                Location = new Point(2, 0)
            };
            panel_Pulser.Controls.Add(pulser_enabled_);

            pulse_amplitude_ = new CGUI_Control (  panel_Pulser, 
                                                    "Amplitude", 
                                                    "V",
                                                    2, 
                                                    pulser_enabled_.Location.Y + pulser_enabled_.Height + 3);
            pulse_amplitude_.OnChange = this.PulseAmplitude_ValueChanged;

            pulse_width_ = new CGUI_Control (  panel_Pulser,
                                                "Width",
                                                "ns",
                                                pulse_amplitude_.X + pulse_amplitude_.Width + 3,
                                                pulse_amplitude_.Y);

            pulses_number_ = new CGUI_Control ( panel_Pulser,
                                                "Pulses Number",
                                                "",
                                                pulse_width_.X + pulse_width_.Width + 3,
                                                pulse_width_.Y);
        }

        #endregion

        #region Members Private

        private void PulseAmplitude_ValueChanged(object sender, EventArgs e)
        {
            SITAU.SetAcqDistance(1, 10);
        }

        #endregion
    }
}
