using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace UTGraph.TOOLS
{
	public static class E
	{
		#region Data Types

		public struct Type
		{
			public Int32 code;
			public String msg;
			public Type(Int32 code, String msg)
			{
				this.code = code;
				this.msg = msg;
			}
		}

		#endregion Data Types

		#region Error Codes

		public const Int32 START_CODE = -1000;

		public const Int32 NONE = 0;

		public static Type ID_SIGNAL = new Type(START_CODE - 1, "Signal identification error, the signal does not exist.");
		public static Type PARAMETER = new Type(START_CODE - 2, "Parameter error, value of the parameter value is out of range.");
		public static Type INCONSISTENCY = new Type(START_CODE - 3, "Data inconsistency error.");

		#endregion Error Codes

		#region Fields

		public static String gb_log_file = "";
		public static String gb_log_file_path = "";

		#endregion Fields

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Open()
		{
			if (gb_log_file == "")
			{
				gb_log_file_path = Directory.GetCurrentDirectory() + "\\";
				if (gb_log_file_path == "") gb_log_file = "\\" + Constants.LOG_FILE_NAME;
				else gb_log_file = gb_log_file_path + Constants.LOG_FILE_NAME;
				using (StreamWriter file = File.CreateText(gb_log_file))
				{
					file.WriteLine("OPEN ERROR LOG FILE - " + DateTime.Now.ToString(new CultureInfo("es-ES")));
					file.WriteLine("WINGRAPH Library Version: v" + Version.MAJOR + "." + Version.MINOR + "." + Version.RELEASE + "." + Version.BUILD + " " + Version.DATE);
					file.WriteLine("-----------------------------------------------------------------");
					file.Flush();
					file.Close();
				}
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
		public static void Log(Exception exception = null, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			Log(null, 0, exception, function, path, line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static Int32 Log(Int32 code, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			return Log(null, code, null, function, path, line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static Int32 Log(string message, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			return Log(message, 0, null, function, path, line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static Int32 Log(Type error, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			return Log(error.msg, error.code, null, function, path, line);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static Int32 Log(string message, Int32 code, Exception exception = null, [CallerMemberName] string function = "", [CallerFilePath] string path = "", [CallerLineNumber] int line = 0)
		{
			//using (FileStream file = new FileStream(Constants.LOG_FILE_NAME, FileMode.Append))
			using (TextWriterTraceListener trace = new TextWriterTraceListener(Constants.LOG_FILE_NAME))
			{
				//Trace.Listeners.Add(new TextWriterTraceListener(file));
				trace.WriteLine("");
				trace.WriteLine("--> FILE: " + Path.GetFileName(path));
				if (exception != null) trace.WriteLine("    EXCEPTION: " + exception.Message);
				if (message != null)
				{
					if (code < 0) trace.WriteLine("    ERROR CODE: (" + code.ToString() + ") " + message);
					else trace.WriteLine("    MESSAGE: " + message);
				}
				else if (code < 0) trace.WriteLine("    ERROR CODE: (" + code.ToString() + ")");
				trace.WriteLine("    LINE: " + line);
				trace.WriteLine("    FUNCTION: " + function + "()");
				trace.Flush();
				trace.Close();
			}
			return code;
		}
	}
}
