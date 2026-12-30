using System;
using System.Diagnostics;
using System.IO;
using System.IO.Pipes;
using System.Security.Principal;
using System.Text;
using System.Threading;

namespace UTView
{
	// Contains the method executed in the context of the impersonated user
	public class ReadFileToStream
	{
		private string fn;
		private StreamString ss;

		public ReadFileToStream(StreamString str, string filename)
		{
			fn = filename;
			ss = str;
		}

		public void Start()
		{
			string contents = File.ReadAllText(fn);
			ss.WriteString(contents);
		}
	}

	// Defines the data protocol for reading and writing strings on our stream.
	public class StreamString
	{
		private Stream ioStream;
		private UnicodeEncoding streamEncoding;

		public StreamString(Stream ioStream)
		{
			this.ioStream = ioStream;
			streamEncoding = new UnicodeEncoding();
		}

		public string ReadString()
		{
			int len;
			len = ioStream.ReadByte() * 256;
			len += ioStream.ReadByte();
			var inBuffer = new byte[len];
			ioStream.Read(inBuffer, 0, len);

			return streamEncoding.GetString(inBuffer);
		}

		public int WriteString(string outString)
		{
			byte[] outBuffer = streamEncoding.GetBytes(outString);
			int len = outBuffer.Length;
			if (len > UInt16.MaxValue)
			{
				len = (int)UInt16.MaxValue;
			}
			ioStream.WriteByte((byte)(len / 256));
			ioStream.WriteByte((byte)(len & 255));
			ioStream.Write(outBuffer, 0, len);
			ioStream.Flush();

			return outBuffer.Length + 2;
		}
	}

	public class PipeClient
    {
		#region Fields

		private static int numThreads = 4;

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		// Helper function to create pipe client processes
		private static void StartClients()
		{
			string currentProcessName = Environment.CommandLine;
			currentProcessName = Path.ChangeExtension(currentProcessName, ".exe");
			Process plist = new Process();

			Console.WriteLine("Spawning client processes...\n");

			if (currentProcessName.Contains(Environment.CurrentDirectory))
			{
				currentProcessName = currentProcessName.Replace(Environment.CurrentDirectory, String.Empty);
			}

			// Remove extra characters when launched from Visual Studio
			currentProcessName = currentProcessName.Replace("\\", String.Empty);
			currentProcessName = currentProcessName.Replace("\"", String.Empty);

			// Start 'this' program but spawn a named pipe client.
			plist = Process.Start(currentProcessName, "spawnclient");
			//while (i > 0)
			//{
			//	for (int j = 0; j < numClients; j++)
			//	{
			//		if (plist[j] != null)
			//		{
			//			if (plist[j].HasExited)
			//			{
			//				Console.WriteLine($"Client process[{plist[j].Id}] has exited.");
			//				plist[j] = null;
			//				i--;    // decrement the process watch count
			//			}
			//			else
			//			{
			//				Thread.Sleep(250);
			//			}
			//		}
			//	}
			//}
			//Console.WriteLine("\nClient processes finished, exiting.");
		}

		#endregion public Methods

		#region private Methods

		#endregion public Methods

	}
}
