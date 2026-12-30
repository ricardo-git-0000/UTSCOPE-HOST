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

        public struct T_TxCommand
        {
            public String frame;
            public String[] cmd;
            public String[] args;
            public Byte[] file;
            public Dictionary<string, object> argsNamed;
        }
        public class T_RxCommand
        {
            public String frame { get; set; }
            public List<String> cmd { get; set; } = new List<string>();
            public List<String> args { get; set; } = new List<string>();
            public Byte[] file { get; set; }
            public Dictionary<string, object> argsNamed { get; set; } = new Dictionary<string, object>();
        }

        public enum T_CodeArguments
        {
            None,
            TriggerLength,
            TriggerResolution,
            AuxiliaryLength,
            AuxiliaryResolution,
        }

        // _____________________________________________________________________________
        // ------ D E F I N I C I O N   D E   C O N S T A N T E S
        // =============================================================================
        // <CMD1:CMD2:CMD3(ARG1,ARG2,ARG3)>
        public const char STX_CMD = '<';
        public const char SEP_CMD = ':';
        public const char ETX_CMD = '>';
        public const char STX_ARG = '(';
        public const char SEP_ARG = ',';
        public const char ETX_ARG = ')';
        public const char STX_ARG_NAMED = '[';
        public const char SEP_ARG_NAMED = ';';
        public const char ETX_ARG_NAMED = ']';
        public const char STX_ARG_ARRAY = '{';
        public const char SEP_ARG_ARRAY = ' ';
        public const char ETX_ARG_ARRAY = '}';
        public const char ETX_FRAME = '\r';
        public const String EOF_FILE = "EOF\r";

        // WRITE COMMAND
        public const String CMD_WR_LOAD = "load";
		public const String CMD_WR_PLAY = "play";
		public const String CMD_WR_STOP = "stop";
		public const String CMD_WR_PAUSE = "pause";
        public const String CMD_WR_CONTINUE = "continue";
        public const String CMD_WR_CONFIG = "config";
        public const String CMD_WR_SCAN_CONFIG = "scan_config";
        public const String CMD_EXT_FILE = "file";
        public const String CMD_WR_ACQUISITION_FILE = "acquisition_file";
        public const String CMD_WR_CLOSE = "close";
        public const String CMD_WR_READY = "ready";
        public const String CMD_WR_STATUS = "status";
        public const String CMD_WR_ENCODER = "encoder";
        //public const String CMD_WR_CONFIG_FILE = "config_file\n";

        // WRITE ARGUMENTS
        public const String CMD_ARG_TRIGGER_LENGTH = "TriggerLength";
        public const String CMD_ARG_TRIGGER_RESOLUTION = "TriggerResolution";
        public const String CMD_ARG_AUXILIARY_LENGTH = "AuxiliaryLength";
        public const String CMD_ARG_AUXILIARY_RESOLUTION = "AuxiliaryResolution";
        public const String CMD_ARG_AUXILIARY_START_LINE = "AuxiliaryStartLine";
        public const String CMD_ARG_TRIGGER_SOURCE = "TriggerSource";
        public const String CMD_ARG_SCAN_TRIGGER_DIRECTION = "ScanTriggerDirection";
        public const String CMD_ARG_SCAN_TRIGGER_AXIS_START = "ScanTriggerAxisStart";
        public const String CMD_ARG_SCAN_AUXILIARY_AXIS_START = "ScanAuxiliaryAxisStart";
        public const String CMD_ARG_FILE = "File";
        public const String CMD_ARG_STARTED = "started";
        public const String CMD_ARG_STARTING = "starting";
        public const String CMD_ARG_PAUSED = "paused";
        public const String CMD_ARG_STOPPED = "stopped";
        public const String CMD_ARG_READY = "ready";
        public const String CMD_ARG_ENCODER_STEP_TABLE = "EncoderStepTable";
        public const String CMD_ARG_ENCODER_STEP_TABLE_START_LINES = "EncoderStepTableStartLines";
        public const String CMD_ARG_ENCODER_STEP_TABLE_ENABLED = "EncoderStepTableEnabled";
        public const String CMD_ARG_ENCODER_STEP_TABLE_ENCODER_SELECTED = "EncoderStepTableEncoderSelected";
        public const String CMD_ARG_ENCODER_STEP_TABLE_INDEX_SELECTED = "EncoderStepTableIndexSelected";
        public const String CMD_ARG_ENCODER_STEP_TABLE_INDEX_OFFSET = "EncoderStepTableIndexOffset";
        public const String CMD_ARG_ENCODER_STEP_TABLE_INDEX_START = "EncoderStepTableIndexStart";
        public const String CMD_ARG_ENCODER_STEP_TABLE_INDEX_END = "EncoderStepTableIndexEnd";
        public const String CMD_ARG_ENCODER_STEP_TABLE_INDEX_INTERVAL = "EncoderStepTableIndexInterval";
        public const String CMD_ARG_ENCODER_STEP_TABLE_RESET_ENCODER_ENABLED = "EncoderStepTableResetEncoderEnabled";
        public const String CMD_ARG_ENCODER_STEP_TABLE_FILTER_ENCODER_VALUE = "EncoderStepTableFilterEncoderValue";
        public const String CMD_ARG_ENCODER_STEP_TABLE_LOG_ENABLED = "EncoderStepTableLogEnabled";
        public const String CMD_ARG_TRIGGER_ENCODER = "TriggerEncoder";
        public const String CMD_ARG_AUXILIARY_ENABLED = "AuxiliaryEnabled";
        public const String CMD_ARG_AUXILIARY_ENCODER = "AuxiliaryEncoder";
        public const String CMD_ARG_GATE = "Gate";
        public const String CMD_ARG_SW_GATE_RANGE_LIST_ENABLED = "SWGateRangeListEnabled";
        public const String CMD_ARG_SW_GATE_RANGE_LIST_FILE = "SWGateRangeListFile";
        public const String CMD_ARG_SW_GATE_START = "SWGateRangeStart";
        public const String CMD_ARG_SW_GATE_END = "SWGateRangeEnd";
        public const String CMD_ARG_SW_GATE_THRESHOLD = "SWGateRangeThreshold";

        // READ COMMAND
        public const String CMD_RD_RUNNING = "running";
        public const String CMD_RD_END = "end";
        public const String CMD_RD_SAVE_ACQUISITION = "save_acq";
        public const String CMD_RD_ACQUISITION = "acquisition";
        public const String CMD_END_ACQUISITION = "End Acquisition";
        public const String CMD_END_SAVE_ACQUISITION = "end_save_acquisition";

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

        //public const Int32 CMD_NONE = 0;
        //public const Int32 CMD_PLAY = 1;
        //public const Int32 CMD_STOP = 2;
        //public const Int32 CMD_PAUSE = 3;
        //public const Int32 CMD_CONTINUE = 4;
        //public const Int32 CMD_CONFIG = 5;
        //public const Int32 CMD_CONFIG_FILE = 6;
        //public const Int32 CMD_SAVE_ACQUISITION_FILE = 7;

    }
}
