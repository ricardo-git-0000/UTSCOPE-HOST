using System.Collections.Generic;
using System.Drawing;
using System;
using System.Windows.Forms;
using WinControl;
using static UTView.GUI.FormUTConfig_SWGate;

namespace UTView.GUI
{
    public partial class FormScanConfig_OrionUT_1 : Form
    {
        #region Data Types

        #endregion Data Types

        #region Fields

        private Button button_ok_ = null;
        private Button button_file_config_ = null;
        private MessageBox file_config_ = null;
        private GUIControl length_ = null;

        #endregion Fields

        #region Properties

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public FormScanConfig_OrionUT_1()
        {
            InitializeComponent();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Create()
        {
            // Enabled
            button_ok_ = new Button
            {
                Name = "button_ok",
                Text = "OK",
            };
            button_ok_.Click += new EventHandler(Set_GateEnabled);
            main_control.Controls.Add(gui.checkbox_enabled);

            // Color Panel
            gui.panel_color = new Panel
            {
                Name = String.Format("panel_color{0}_", id_gate),
                Text = "",
                BorderStyle = BorderStyle.Fixed3D,
                Location = new Point(gui.checkbox_enabled.Right + 5, gui.checkbox_enabled.Top),
                Height = gui.checkbox_enabled.Height,
                //Dock = DockStyle.None,
                //Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
            };
            gui.panel_color.Click += this.Color_Change;
            main_control.Controls.Add(gui.panel_color);

            if (xml != null && xml.GetColor(UTGraph.Constants.sASCAN_HORIZONTAL_CONFIG, String.Format("{0} {1}", UTGraph.Constants.app_SW_GATE, id_gate), out color))
                gui.color = gui.panel_color.BackColor = color;

            // Start
            gui.start = new GUIControl(main_control.Controls, "Start", "mm", gui.checkbox_enabled.Left, gui.checkbox_enabled.Bottom + 5, 0, 2000, 2);
            gui.start.OnChangeEvent(Set_GateStart);

            if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, out data_int))
                gui.start.SetPrecision(data_int);
            array_float.Clear();
            if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                array_float.Add(50);
            }
            gui.start.Steps(array_float);
            if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_START, out data_int)) gui.start.SetStepIndex(data_int);

            // Width
            gui.width = new GUIControl(main_control.Controls, "Width", "mm", gui.start.Right + 5, gui.start.Top(), 0, 2000, 2);
            gui.width.OnChangeEvent(Set_GateWidth);

            if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, out data_int))
                gui.width.SetPrecision(data_int);
            array_float.Clear();
            if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                array_float.Add(50);
            }
            gui.width.Steps(array_float);
            if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_WIDTH, out data_int)) gui.width.SetStepIndex(data_int);

            // Threshold
            gui.threshold = new GUIControl(main_control.Controls, "Threshold", "%", gui.width.Right + 5, gui.width.Top(), 0, 100, 1);
            gui.threshold.OnChangeEvent(Set_GateThreshold);

            if (xml_ != null && xml_.Get_ControlPrecision("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, out data_int))
                gui.threshold.SetPrecision(data_int);
            array_float.Clear();
            if (xml_ != null) xml_.Get_ControlSteps("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, array_float);
            if (array_float.Count == 0)
            {
                array_float.Clear();
                array_float.Add(1);
                array_float.Add(5);
                array_float.Add(10);
                array_float.Add(50);
            }
            gui.threshold.Steps(array_float);
            if (xml_ != null && xml_.Get_ControlIndex("(" + id_gate.ToString() + ") " + Constants.gui_SW_GATE_THRESHOLD, out data_int)) gui.threshold.SetStepIndex(data_int);

            // Gate Linked
            gui.groupbox_gate_linked = new GroupBox
            {
                Name = String.Format("groupbox_gate_linked{0}_", id_gate),
                Text = "Gate Linked",
                AutoSize = false,
                //ForeColor = color_checkbox_,
                Font = font_checkbox_,
                Location = new Point(gui.start.Left(), gui.start.Bottom + 5),
            };
            gui.groupbox_gate_linked.Visible = id_gate > 0 ? true : false;
            main_control.Controls.Add(gui.groupbox_gate_linked);

            // Independent
            gui.radiobutton_independent = new RadioButton
            {
                Name = String.Format("radiobutton_independent{0}_", id_gate),
                Text = "Independet",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(5, 20)
            };
            gui.radiobutton_independent.Click += new EventHandler(Set_FirstLinkedGate);
            gui.groupbox_gate_linked.Controls.Add(gui.radiobutton_independent);

            // First Gate Linked
            gui.radiobutton_linked = new RadioButton
            {
                Name = String.Format("radiobutton_linked{0}_", id_gate),
                Text = "First Gate Linked",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_independent.Left, gui.radiobutton_independent.Bottom + 5)
            };
            gui.radiobutton_linked.Click += new EventHandler(Set_FirstLinkedGate);
            gui.groupbox_gate_linked.Controls.Add(gui.radiobutton_linked);
            //gui.radiobutton_linked.Visible = false;

            gui.groupbox_gate_linked.Height = gui.radiobutton_linked.Bottom + 5;
            gui.groupbox_gate_linked.Width = gui.radiobutton_independent.Right > gui.radiobutton_linked.Right ? gui.radiobutton_independent.Right : gui.radiobutton_linked.Right;
            gui.groupbox_gate_linked.Width += 5;

            // Gate Detection Type
            gui.groupbox_detection_type = new GroupBox
            {
                Name = String.Format("groupbox_detection_type{0}_", id_gate),
                Text = "Detection Type",
                AutoSize = false,
                //ForeColor = color_checkbox_,
                Font = font_checkbox_,
                Location = new Point(gui.groupbox_gate_linked.Right + 5, gui.groupbox_gate_linked.Top)
            };
            main_control.Controls.Add(gui.groupbox_detection_type);

            // Minimum
            gui.radiobutton_minimum = new RadioButton
            {
                Name = String.Format("radiobutton_minimum{0}_", id_gate),
                Text = "Minimum",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(5, 20)
            };
            gui.radiobutton_minimum.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_minimum);

            // Maximum
            gui.radiobutton_maximum = new RadioButton
            {
                Name = String.Format("radiobutton_maximum{0}_", id_gate),
                Text = "Maximum",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_minimum.Left, gui.radiobutton_minimum.Bottom + 5)
            };
            gui.radiobutton_maximum.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_maximum);

            // Positive Edge
            gui.radiobutton_positive_edge = new RadioButton
            {
                Name = String.Format("radiobutton_positive_edge{0}_", id_gate),
                Text = "Positive Edge",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_minimum.Right > gui.radiobutton_maximum.Right ? gui.radiobutton_minimum.Right : gui.radiobutton_maximum.Right, gui.radiobutton_minimum.Top)
            };
            gui.radiobutton_positive_edge.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_positive_edge);

            // Negative Edge
            gui.radiobutton_negative_edge = new RadioButton
            {
                Name = String.Format("radiobutton_negative_edge{0}_", id_gate),
                Text = "Negative Edge",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_positive_edge.Left, gui.radiobutton_maximum.Top)
            };
            gui.radiobutton_negative_edge.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_negative_edge);

            // Multiple Maximum Peak
            gui.radiobutton_multiple_peak = new RadioButton
            {
                Name = String.Format("radiobutton_multiple_peak{0}_", id_gate),
                Text = "Multiple Peaks",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_negative_edge.Right > gui.radiobutton_positive_edge.Right ? gui.radiobutton_negative_edge.Right : gui.radiobutton_positive_edge.Right, gui.radiobutton_minimum.Top)
            };
            gui.radiobutton_multiple_peak.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_multiple_peak);

            // Maximum Peak
            gui.radiobutton_maximum_peak = new RadioButton
            {
                Name = String.Format("radiobutton_maximum_peak{0}_", id_gate),
                Text = "Maximum Peak",
                AutoSize = true,
                ForeColor = color_checkbox_,
                Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
                Location = new Point(gui.radiobutton_negative_edge.Right > gui.radiobutton_positive_edge.Right ? gui.radiobutton_negative_edge.Right : gui.radiobutton_positive_edge.Right, gui.radiobutton_maximum.Top)
            };
            gui.radiobutton_maximum_peak.Click += new EventHandler(Set_GateType);
            gui.groupbox_detection_type.Controls.Add(gui.radiobutton_maximum_peak);

            gui.groupbox_detection_type.Height = gui.groupbox_gate_linked.Height;
            gui.groupbox_detection_type.Width = gui.threshold.Right - gui.groupbox_detection_type.Left;
            //gui.groupbox_detection_type.Width = gui.radiobutton_positive_edge.Right > gui.radiobutton_negative_edge.Right ? gui.radiobutton_positive_edge.Right : gui.radiobutton_negative_edge.Right;
            //gui.groupbox_detection_type.Width += 5;

            //gui.button_color_.Width = gui.threshold.Right - gui.button_color_.Left;
            gui.panel_color.Width = gui.threshold.Right - gui.panel_color.Left;

            // Panel Main Resize
            result.Width = gui.threshold.Right > gui.groupbox_detection_type.Right ? gui.threshold.Right : gui.groupbox_detection_type.Right;
            result.Width += 10;
            result.Height = gui.groupbox_detection_type.Bottom + 10;

            return result;
        }

        #endregion Public Methods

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

    }
}
