using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Xml;

namespace UTViewConnect
{
	public static class Types
    {
        // _____________________________________________________________________________
        // ------ T I P O S   D E   D A T O S
        // =============================================================================

        public struct T_Command
        {
            public String str;
            public Int32 code;
            public Byte[] data;
        }

        // _____________________________________________________________________________
        // ------ D E F I N I C I O N   D E   C O N S T A N T E S
        // =============================================================================

        //#define UR_SIZE_BUFFER  1048576 //1024 * 1024;

        // WRITE COMMAND
        public const String CMD_WR_LOAD = "load";
		public const String CMD_WR_PLAY = "play\n";
		public const String CMD_WR_STOP = "stop\n";
		public const String CMD_WR_PAUSE = "pause\n";
        public const String CMD_WR_CONTINUE = "continue\n";

        // READ COMMAND
        public const String CMD_RD_RUNNING = "running\n";

		// CMD_RD_GET_LOADED_PROGRAM
		public const String CMD_ANS_GET_LOADED_PROGRAM = "Loaded config:";
		public const String CMD_ANS_GET_NO_PROGRAM_LOADED = "No config loaded";

		// CMD_WR_LOAD ANSWER
		public const String CMD_ANS_LOAD_OK = "Loading config:";
		public const String CMD_ANS_LOAD_NOT_FILE = "File Not found:";
		public const String CMD_ANS_LOAD_FAIL = "Error while loading:";

		// CMD_WR_PROGRAM_STATE ANSWER
		public const String CMD_ANS_PROGRAM_STATE_PLAYING = "PLAYING";
		public const String CMD_ANS_PROGRAM_STATE_STOPPED = "STOPPED";
		public const String CMD_ANS_PROGRAM_STATE_PAUSED = "PAUSED";

		public const String ANS_START = "Connected: UT-View Server";

        public const Int32 CMD_NONE = 0;
        public const Int32 CMD_PLAY = 1;
        public const Int32 CMD_STOP = 2;
        public const Int32 CMD_PAUSE = 3;
        public const Int32 CMD_CONTINUE = 4;

    }
}
