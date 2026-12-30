using APIUT_Wrapper;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTSCOPE_Wrapper;

namespace UTView.GUI
{
	public partial class Form_NetConfig : Form
	{
		public Form_NetConfig()
		{
			InitializeComponent();

            ipAddressControl.Text = UTSCOPE.IPAddress;
            textBox_TCPPort.Text = UTSCOPE.TCP_Port.ToString();
            textBox_UDPPort.Text = UTSCOPE.UDP_Port.ToString();
        }

		private void label1_Click(object sender, EventArgs e)
		{

		}

		private void button1_Click(object sender, EventArgs e)
		{
            //AnsiString ip_address;
            //int result, tcp_port, udp_port;
            //DWORD CurAddress;
            //char sn[255];
            //TIniFile* ini;
            //AnsiString file;
            //BYTE ip_part1, ip_part2, ip_part3, ip_part4;
            //LRESULT SM = SendMessage(hWndIPAddress,
            //                           IPM_GETADDRESS,
            //                           0,
            //                               (LPARAM)(LPDWORD) & CurAddress);

            //ip_part1 = FIRST_IPADDRESS((LPARAM)CurAddress);
            //ip_part2 = SECOND_IPADDRESS((LPARAM)CurAddress);
            //ip_part3 = THIRD_IPADDRESS((LPARAM)CurAddress);
            //ip_part4 = FOURTH_IPADDRESS((LPARAM)CurAddress);

            //ip_address = IntToStr(ip_part1) + "." + IntToStr(ip_part2) + "." + IntToStr(ip_part3) + "." + IntToStr(ip_part4);
            //tcp_port = StrToInt(Edit_TCPPort->Text);
            //udp_port = StrToInt(Edit_UDPPort->Text);

            //Form_TOFD->Timer_Paint->Enabled = false;
            //Form_TOFD->Stop();

            //if (SYS->Connect(ip_address.c_str(), tcp_port, udp_port) < 0)
            //    Application->MessageBox(_Lit("DifraScope is not connected.\r\nPlease, check if the Ethernet cable is connected and the leds of the RJ45 connector are blinking."), _Lit("Error Ethernet Connection"), MB_ICONINFORMATION);

            //Form_TOFD->Start();

            //if (SYS->Connected() && !SYS->GetUTNoHardware())
            //{
            //    tcp_port = SYS->GetTCPPort();
            //    udp_port = SYS->GetUDPPort();

            //    if (SYS->InfoSystemSerialNumber(sn) == 0)
            //        file = ChangeFileExtension(Application->ExeName, ".INI");
            //    else file = AnsiString(sn) + ".INI";
            //    file = file.UpperCase();
            //    if (FileExists(file))
            //    {
            //        ini = new TIniFile(file);

            //        // IP Address
            //        ini->WriteString(SEC_INI_SYS_CONFIG, AnsiString(INI_IPAddress), ip_address);

            //        // TCP Port
            //        ini->WriteInteger(SEC_INI_SYS_CONFIG, AnsiString(INI_TCPPort), tcp_port);

            //        // UDP Port
            //        ini->WriteInteger(SEC_INI_SYS_CONFIG, AnsiString(INI_UDPPort), udp_port);

            //        delete ini;
            //    }

            //    Form_AcquisitionParameters->EnableControls(true);
            //    Close();
            //}
            //else
            //    Form_AcquisitionParameters->EnableControls(false);
            //Form_TOFD->FormCaption();

        }

		private void button2_Click(object sender, EventArgs e)
		{
            Int32 tcp_port, udp_port;

            if (!Int32.TryParse(textBox_TCPPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out tcp_port))
            {
                MessageBox.Show("'TCP Port' Parameter is not valid", "Parameter Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                return;
            }
            if (!Int32.TryParse(textBox_UDPPort.Text, NumberStyles.Any, CultureInfo.InvariantCulture, out udp_port))
            {
                MessageBox.Show("'UDP Port' Parameter is not valid", "Parameter Error", MessageBoxButtons.OK, MessageBoxIcon.Error);
                return;
            }

            if (UTSCOPE.SetNetConfig(ipAddressControl.Text, tcp_port, udp_port) >= 0)
                MessageBox.Show("IP Config Hardware Successfully", "Net Config", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }

        #region Event Handlers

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

		#endregion Event Handlers

		private void button1_Click_1(object sender, EventArgs e)
		{
        String ip = "0.0.0.0";
        Int32 result, tcp_port = 0, udp_port = 0;

            if ((result = UTSCOPE.GetNetConfig(ref ip, ref tcp_port, ref udp_port)) >= 0)
			{
                label_IP.Text = "IP Address: " + ip;
                label_TCPPort.Text = "TCP Port: " + tcp_port.ToString();
                label_UDPPort.Text = "TCP Port: " + udp_port.ToString();
            }
        }
	}
}
