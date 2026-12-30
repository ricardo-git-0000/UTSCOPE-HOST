using System;

namespace PLC
{
	static public class Protocol
    {
		#region Data Types

		public struct TPLC_Command
		{
			public Byte cmd;
			public UInt16 size;
			public Byte[] data; // Numero de muestra en la linea de la izquierda
		}

		public struct TPLC_WRRegister_Int32
		{
			public Int32 address;
			public Int32 value; // Numero de muestra en la linea de la izquierda
		}

		#endregion Data Types

		#region Constants

		public const String PIPE_NAME = "Panasonic_PLC_FP0H";
		public const Int32 BUFFER_RD_SIZE = 1024 * 1024;
		public const Int32 BUFFER_MSG_SIZE = 1024 * 1024;

		public const Byte CMD_HEADER = 0x55;
		public const Byte CMD_FOOTER = 0xAA;

		// Commands
		public const Byte CMD_NONE = 0;
		public const Byte CMD_CLOSE = 1;
		public const Byte CMD_REG_INT_WR = 2;

		#endregion Constants
	}
}
