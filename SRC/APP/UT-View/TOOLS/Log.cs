using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace UTView.TOOLS
{
	public static class Log
	{
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Open()
		{
			using (StreamWriter file = File.CreateText(Constants.LOG_FILE_NAME))
			{
				file.WriteLine("OPEN ERROR LOG FILE - " + DateTime.Now.ToString(new CultureInfo("es-ES")));
				file.WriteLine("UT-View Application Version: v" + Version.MAJOR + "." + Version.MINOR + "." + Version.RELEASE + "." + Version.BUILD + " " + Version.DATE);
				file.WriteLine("-----------------------------------------------------------------");
				file.Flush();
				file.Close();
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Close()
		{
			if (!File.Exists(Constants.LOG_FILE_NAME)) Open();
			using (StreamWriter file = File.AppendText(Constants.LOG_FILE_NAME))
			{
				file.WriteLine("");
				file.WriteLine("-----------------------------------------------------------------");
				file.WriteLine("OPEN ERROR LOG FILE - " + DateTime.Now.ToString(new CultureInfo("es-ES")));
				file.Flush(); 
				file.Close();
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Msg(Exception exception = null, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			Msg(null, exception, function, path, line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Msg(string message, Exception exception = null, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			//using (FileStream file = new FileStream(Constants.LOG_FILE_NAME, FileMode.Append))
			using (TextWriterTraceListener trace = new TextWriterTraceListener(Constants.LOG_FILE_NAME))
			{
				//Trace.Listeners.Add(new TextWriterTraceListener(file));
				trace.WriteLine("");
				trace.WriteLine("--> FILE: " + Path.GetFileName(path));
				trace.WriteLine("    LINE: " + line);
				trace.WriteLine("    FUNCTION: " + function + "()");
				if (exception != null) trace.WriteLine("    EXCEPTION: " + exception.Message);
				if (message != null) trace.WriteLine("    MESSAGE: " + message);
				trace.Flush();
				trace.Close();
			}
		}
	}
}
