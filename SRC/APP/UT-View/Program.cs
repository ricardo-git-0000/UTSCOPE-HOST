using System;
using System.Collections.Generic;
using System.IO.Pipes;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using System.Windows.Forms;
using PLC;
using System.Security.Cryptography;
using System.Windows.Documents;

namespace UTView
{
    static class Program
    {
		/// <summary>
		/// Punto de entrada principal para la aplicación.
		/// </summary>
		[STAThread]
        static void Main()
        {
            //Byte[] buffer = { 0, 1, 2, 3, 4, 5, 6, 7, 88, 99, 0xAA, 0xAA, 0xBB, 0xCC, 0xCC };
            //Byte[] eof = { 0xAA, 0xBB };

            //Span<Byte> spanArray = buffer;
            //Span<Byte> spanSecuencia = eof;
            //int index = spanArray.Slice(5).IndexOf(spanSecuencia);

            if (false)
            {

                NamedPipeClientStream pipeClient;
                BinaryWriter wr;
                pipeClient = new NamedPipeClientStream(".", Protocol.PIPE_NAME, PipeDirection.InOut);//, PipeOptions.Asynchronous);
                pipeClient.Connect();

                //StreamReader rd = new StreamReader(pipeClient);
                wr = new BinaryWriter(pipeClient);
                //wr.AutoFlush = true;
                // Validate the server's signature string.
                //if (rd.ReadLine() != null)
                //{
                //	// The client security token is sent with the first write.
                //	// Send the name of the file whose contents are returned
                //	// by the server.
                //	int kk = 0;
                //}	

                Protocol.TPLC_WRRegister_Int32 command_data;
                Byte[] command_data_buffer;
                Int32 command_data_size;
                IntPtr ptr;

                command_data.address = 1;
                command_data.value = 5;

                command_data_size = Marshal.SizeOf(command_data);
                command_data_buffer = new Byte[command_data_size];

                ptr = Marshal.AllocHGlobal(command_data_size);
                Marshal.StructureToPtr(command_data, ptr, true);
                Marshal.Copy(ptr, command_data_buffer, 0, command_data_size);
                Marshal.FreeHGlobal(ptr);

                wr.Write(Protocol.CMD_HEADER);
                wr.Write((UInt16)command_data_size);
                wr.Write(Protocol.CMD_REG_INT_WR);
                wr.Write(command_data_buffer);
                wr.Write(Protocol.CMD_FOOTER);
                wr.Flush();
                pipeClient.Close();
            }

            TOOLS.Log.Open();
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
			try { Application.Run(new FormMain()); }
            catch (Exception ex) { TOOLS.Log.Msg(ex); }
            TOOLS.Log.Close();
        }
    }
}
