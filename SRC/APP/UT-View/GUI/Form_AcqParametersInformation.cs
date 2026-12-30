using System.Windows.Forms;

namespace ScanView.GUI
{
    public partial class Form_AcqParametersInformation : ToolWindow
    {
        public Form_AcqParametersInformation()
        {
            InitializeComponent();
            comboBox.SelectedIndex = 0;
            propertyGrid.SelectedObject = propertyGrid;
        }
    }
}
