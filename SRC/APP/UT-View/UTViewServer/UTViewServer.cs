/* Project : Simple Multi-threaded TCP/UDP Server v2
* Author : Patrick Lam
* Date : 09/19/2001
* Brief : The simple multi-threaded TCP/UDP Server v2 does the same thing as v1. What
* it intends to demonstrate is the amount of code you can save by using
TcpListener
* instead of the traditional raw socket implementation (The UDP part is still
* the same. When you compare the following code with v1, you will see the
* difference.
* Usage : sampleTcpUdpServer2
*/
namespace UTView
{
    using System;
    using System.Collections.Generic;
    using System.Diagnostics;
    using System.Globalization;
    using System.Linq;
    using System.Net;
    using System.Net.NetworkInformation;
    using System.Net.Sockets;
    using System.Text;
    using System.Threading;
    using System.Threading.Channels;
    using System.Threading.Tasks;
    using UTViewConnect;
    using static UTViewConnect.UTViewClient;

    public class UTViewServer
	{
        #region Constants

        public const Int32 LOG_MSG = 0;
        public const Int32 LOG_WARNNING = 1;
        public const Int32 LOG_ERROR = 2;
        public const Int32 PORT_DEFAULT = 49444;
        public const Int32 BUFFER_SIZE = 1024 * 1024 * 10;

        #endregion Constants

        #region Data Types

        public enum T_Status_Rx
        {
            StRx_Command,
            StRx_File,
            StRx_Data,
        }
        
        public enum T_Status
        {
            St_Stopped,
            St_Starting,
            St_Listen,
            St_Listening,
            St_Connected,
            St_Stopping,
            St_ClientStopping,
        }

        public struct T_Log
        {
            public String message;
            public Int32 type;
            public bool time_stamp;
        }

        #endregion Data Types

        #region Callbacks

        private static Func<bool, Int32> Callback_Play = null;

        #endregion Callbacks

        #region Fields

        private static Int32 port_ = PORT_DEFAULT;
        private String external_app_ = "";
        private static TcpListener tcp_listener_ = null;
        private static TcpClient tcp_client_ = null;
        private static NetworkStream network_stream_ = null;
        private static T_Status status_ = T_Status.St_Listen;
        private static T_Status_Rx status_rx_ = T_Status_Rx.StRx_Command;
        private CancellationTokenSource token_src_ = null;
        private static CancellationTokenSource token_src_reading_;
        private static Task reading_task_ = null;
        private static Byte[] buffer_ = null;
        private bool terminated_ = false;
        public Task task_;
        private static Channel<T_Log> channel_log_ = Channel.CreateUnbounded<T_Log>();
        private static readonly string ServerResponseString = "<?xml version=\"1.0\" encoding=\"utf-8\"?><document><userkey>key</userkey> <machinemode>1</machinemode><serial>0000</serial><unitname>Device</unitname><version>1</version></document>\n";
        private static readonly byte[] ServerResponseBytes = Encoding.UTF8.GetBytes(ServerResponseString);
        private static TcpState state_;
        private static Channel<Types.T_TxCommand> _channelSend = Channel.CreateUnbounded<Types.T_TxCommand>();
        private static Channel<Types.T_RxCommand> _channelRecv = Channel.CreateUnbounded<Types.T_RxCommand>();
        private static UInt64 sent_data_ = 0;
        private static UInt64 sent_frames_ = 0;
        private static Stopwatch stopwatch_ = new Stopwatch();
        private static float rate_data_ = 0;
        private static float rate_frame_ = 0;

        #endregion Fields

        #region Properties

        public bool Running { get => status_ != T_Status.St_Stopped; }
        public bool Connected { get => status_ == T_Status.St_Connected || status_ == T_Status.St_Listening; }
        public UInt64 SentData { get => sent_data_; }
        public UInt64 SentFrames { get => sent_frames_; }
        public float RateData { get => rate_data_; }
        public float RateFrame { get => rate_frame_; }

        #endregion Properties

        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public UTViewServer(Int32 port, String external_app = "")
		{
            Connect(port, external_app);
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Connect(Int32 port, String external_app = "")
        {
            try
            {
                terminated_ = false;
                port_ = port;
                external_app_ = external_app;
                status_ = T_Status.St_Listen;
                token_src_ = new CancellationTokenSource();
                buffer_ = new Byte[BUFFER_SIZE];
                task_ = new Task(() => TaskFunction(), token_src_.Token);
                task_.Start();
            }
            catch (Exception e)
            {
                Console.WriteLine("An TCP Exception has occurred!" + e.ToString());
                token_src_.Cancel();
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private static async void StartListener()
        {
            try 
            {
                WRLog("\rListening Server Socket... ");
                if (tcp_listener_ == null || !tcp_listener_.Server.IsBound)
                {
                    tcp_listener_ = TcpListener.Create(port_);
                    tcp_listener_.Start();
                }
                tcp_client_ = await tcp_listener_.AcceptTcpClientAsync();
                WRLog("OK", LOG_MSG, false);
                WRLog("\rClient Connection Accepted");
                network_stream_ = tcp_client_.GetStream();
                token_src_reading_ = new CancellationTokenSource();
                reading_task_ = Task.Run(() => { ReceiveAsync(token_src_reading_.Token); }, token_src_reading_.Token);
                stopwatch_.Reset();
                stopwatch_.Start();
                status_ = T_Status.St_Connected;
            }
            catch (Exception ex)
            {                
                if (status_ != T_Status.St_Stopped) WRLog($"\rServer Exception: {ex.Message}", LOG_ERROR);
            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private byte[] CommandToFrame(ref Types.T_TxCommand command)
        {
            int i;
            string str;
            List<char> frame = new List<char>();

            frame.Add(Types.STX_CMD);

            for (i = 0; i < command.cmd.Length; i++)
            {
                frame.AddRange(command.cmd[i]);
                if (i < command.cmd.Length - 1) frame.Add(Types.SEP_CMD);
            }
            frame.Add(Types.ETX_CMD);

            if (command.args != null || command.argsNamed != null)
            {
                frame.Add(Types.STX_ARG);
                for (i = 0; command.args != null && i < command.args.Length; i++)
                {
                    if (command.args[i] != null) frame.AddRange(command.args[i]);
                    if (i < command.args.Length - 1) frame.Add(Types.SEP_ARG);
                }
                if (command.args != null && command.argsNamed != null) frame.Add(Types.SEP_ARG);
                if (command.argsNamed != null)
                {
                    i = 0;
                    foreach (var arg in command.argsNamed)
                    {
                        if (arg.Value is IFormattable f)
                        {
                            str = String.Format($"{Types.STX_ARG_NAMED}{arg.Key}{Types.SEP_ARG_NAMED}{f.ToString(null, CultureInfo.InvariantCulture)}{Types.ETX_ARG_NAMED}");
                        }
                        else str = String.Format($"{Types.STX_ARG_NAMED}{arg.Key}{Types.SEP_ARG_NAMED}{arg.Value}{Types.ETX_ARG_NAMED}");

                        frame.AddRange(str);
                        if (i < command.argsNamed.Count - 1) frame.Add(Types.SEP_ARG);
                        i++;
                    }
                }
                frame.Add(Types.ETX_ARG);
            }
            command.frame = string.Concat(frame);
            return Encoding.ASCII.GetBytes(command.frame);
        }
        //private byte[] CommandToFrame(Types.T_TxCommand command)
        //{
        //    int i;
        //    List<char> frame = new List<char>();

        //    frame.Add(Types.STX_CMD);

        //    for (i = 0; i < command.cmd.Count; i++)
        //    {
        //        frame.AddRange(command.cmd[i]);
        //        if (i < command.cmd.Count - 1) frame.Add(Types.SEP_CMD);
        //    }
        //    frame.Add(Types.ETX_CMD);

        //    if (command.args != null)
        //    {
        //        for (i = 0; i < command.args.Count; i++)
        //        {
        //            frame.AddRange(command.args[i]);
        //            if (i < command.args.Count - 1) frame.Add(Types.SEP_ARG);
        //        }
        //        frame.Add(Types.ETX_ARG);
        //    }
        //    //string str = string.Concat(frame);
        //    return Encoding.ASCII.GetBytes(string.Concat(frame));
        //}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void TaskFunction()
		{
            Byte[] buffer = null;
            Types.T_TxCommand command = new Types.T_TxCommand { };

            try
			{
                while (!terminated_)
                { 
                    switch (status_)
                    {
                        case T_Status.St_Listen:
                            sent_data_ = 0;
                            sent_frames_ = 0;
                            rate_data_ = 0;
                            rate_frame_ = 0;
                            StartListener();
                            status_ = T_Status.St_Listening;
                            break;

                        case T_Status.St_Listening:
                            break;

                        case T_Status.St_Connected:
                            if ((state_ = GetState()) != TcpState.Established)
                            {
                                WRLog($"\rConnection State '{state_}'", LOG_ERROR);
                                status_ = T_Status.St_ClientStopping;
                            }
                            else
                            {
                                _channelSend.Reader.TryRead(out command);
                                if (command.cmd != null && command.cmd.Length > 0)
                                {
                                    buffer = CommandToFrame(ref command);
                                    network_stream_.WriteAsync(buffer, 0, buffer.Length);
                                }
                                //_channelSend.Reader.TryRead(out buffer);
                                //if (buffer != null && buffer.Length > 0)
                                //{
                                //    network_stream_.WriteAsync(buffer, 0, buffer.Length);
                                //    sent_data_ += (UInt64)buffer.Length;
                                //    sent_frames_++;
                                //    rate_data_ = (float)sent_data_ / stopwatch_.ElapsedMilliseconds * 1000;
                                //    rate_frame_ = (float)sent_frames_ / stopwatch_.ElapsedMilliseconds * 1000;
                                //}
                            }
                            break;

                        case T_Status.St_Stopping:
                            WRLog("\rServer Closing... ", LOG_WARNNING);
                            terminated_ = true;
                            if (tcp_client_ != null && tcp_client_.Connected)
                            {
                                if (network_stream_ != null)
                                {
                                    network_stream_.FlushAsync();
                                }
                                tcp_client_.Client.Shutdown(SocketShutdown.Both);
                                tcp_client_.Close();
                                tcp_client_.Dispose();
                                network_stream_.Close();
                                network_stream_.Dispose();
                            }
                            if (tcp_listener_ != null)
                            {
                                tcp_listener_.Stop();
                                tcp_listener_.Server.Close();
                            }
                            WRLog("OK", LOG_WARNNING, false);
                            status_ = T_Status.St_Stopped;
                            break;

                        case T_Status.St_ClientStopping:
                            WRLog("\rClient Closing... ", LOG_WARNNING);
                            token_src_reading_.Cancel();
                            if (tcp_client_ != null && tcp_client_.Connected)
                            {
                                if (network_stream_ != null)
                                {
                                    network_stream_.FlushAsync();
                                }
                                tcp_client_.Client.Shutdown(SocketShutdown.Both);
                                tcp_client_.Close();
                                tcp_client_.Dispose();
                                network_stream_.Close();
                                network_stream_.Dispose();
                            }
                            WRLog("OK", LOG_WARNNING, false);
                            status_ = T_Status.St_Listen;
                            break;

                        default:
                            break;
                    }				
				}
			}
			catch (SocketException se)
			{
				Console.WriteLine("A Socket Exception has occurred!" + se.ToString());
			}
		}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private static void WRLog(String str, Int32 type_value = LOG_MSG, bool time_stamp_value = true)
        {
            channel_log_.Writer.WriteAsync(new T_Log { message = str, type = type_value, time_stamp = time_stamp_value });
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public bool RDLog(out T_Log log)
        {
            return channel_log_.Reader.TryRead(out log);
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public void Close()
        {
            if (status_ != T_Status.St_Stopped)
            {
                status_ = T_Status.St_Stopping;
            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        static async Task<byte[]> ReceiveFileAsync(CancellationToken token)
        {
            int i, j, index_eof = -1, count, pos_buffer = 0;
            List<byte> result = new List<byte>();
            bool eof = false;
            //Memory<byte> spanBuffer;
            byte[] arrayEOF = Encoding.UTF8.GetBytes(Types.EOF_FILE);

            while (!eof)
            {
                if ((count = await network_stream_.ReadAsync(buffer_, pos_buffer, buffer_.Length, token)) > 0)
                {
                    eof = true;
                    for (i = count-1, j = arrayEOF.Length-1; eof && j >= 0 && i >= 0; i--, j--)
                    {
                        if (buffer_[i] != arrayEOF[j])
                        {
                            eof = false;
                            index_eof = -1;
                        }
                        else index_eof = i;

                        //for (int j = 0; j < arrayEOF.Length; j++)
                        //{
                        //    if (buffer_[pos_buffer + i + j] != arrayEOF[j])
                        //    {
                        //        eof = false;
                        //        break;
                        //    }
                        //}
                    }
                    if (index_eof >= 0) 
                        result.AddRange(buffer_.Skip(pos_buffer).Take(index_eof));
                    else result.AddRange(buffer_.Skip(pos_buffer).Take(count));
                }
            }
            return result.ToArray();
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private static async void ReceiveAsync(CancellationToken token)
        {
            int count, i_stx, i_etx, pos_buffer = 0;
            bool flag_end = false;
            string str = "";
            string[] frames, argNamed, args;
            List<string> argList = new List<string>();
            var cts = new CancellationTokenSource();
            Types.T_RxCommand command = new Types.T_RxCommand { };

            try
            {
                if (network_stream_.CanRead)
                {
                    do
                    {
                        try
                        {
                            if ((count = await network_stream_.ReadAsync(buffer_, pos_buffer, buffer_.Length, token)) > 0)
                            {
                                switch (status_rx_)
                                {
                                    //case T_Status_Rx.StRx_Command:
                                    //    break;
                                    //case T_Status_Rx.StRx_File:

                                    //    break;
                                    default:
                                        command.cmd.Clear();
                                        command.args.Clear();
                                        command.argsNamed.Clear();
                                        i_etx = Array.FindLastIndex(buffer_, b => b != 0);
                                        str = Encoding.ASCII.GetString(buffer_, pos_buffer, i_etx < buffer_.Length ? i_etx + 1 : i_etx).ToString();
                                        //str = str.Replace(" ", "");
                                        str = str.Replace("\r", "");
                                        frames = str.Split(new char[] { Types.ETX_FRAME }, StringSplitOptions.RemoveEmptyEntries);
                                        foreach (string frame in frames)
                                        {
                                            i_stx = frame.IndexOf(Types.STX_CMD);
                                            i_etx = frame.IndexOf(Types.ETX_CMD);
                                            if (i_stx <= 0 && i_etx > 0 && i_etx > i_stx)
                                            {
                                                str = str.Substring(i_stx + 1, i_etx - i_stx - 1);
                                                command.cmd = new List<String>(str.Split(Types.SEP_CMD));
                                                if (command.cmd.Count > 0)
                                                {
                                                    if (command.cmd.Last() == Types.CMD_EXT_FILE)
                                                    {
                                                        cts.CancelAfter(3000); // cancela automáticamente después de 3 segundos
                                                        command.file = await ReceiveFileAsync(cts.Token);
                                                    }
                                                    else
                                                    {
                                                        str = frame.Substring(i_etx + 1);

                                                        i_stx = str.IndexOf(Types.STX_ARG);
                                                        i_etx = str.IndexOf(Types.ETX_ARG);
                                                        if (i_stx <= 0 && i_etx > 0 && i_etx > i_stx)
                                                        {
                                                            str = str.Substring(i_stx + 1, i_etx - i_stx - 1);

                                                            args = str.Split(new char[] { Types.SEP_ARG }, StringSplitOptions.RemoveEmptyEntries);
                                                            foreach (string arg in args)
                                                            {
                                                                i_stx = arg.IndexOf(Types.STX_ARG_NAMED);
                                                                i_etx = arg.IndexOf(Types.ETX_ARG_NAMED);
                                                                if (i_stx >= 0 && i_etx > 0 && i_stx < i_etx)
                                                                {
                                                                    str = arg.Substring(i_stx + 1, i_etx - i_stx - 1);
                                                                    argNamed = str.Split(Types.SEP_ARG_NAMED);
                                                                    command.argsNamed.Add(argNamed[0], argNamed.Length > 1 ? argNamed[1] : "");
                                                                }
                                                                else command.args.Add(arg);
                                                            }
                                                        }

                                                        if (command.cmd.Count > 0)
                                                        {
                                                            command.frame = frame;
                                                            await _channelRecv.Writer.WriteAsync(command);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        break;
                                }
                                Array.Clear(buffer_, 0, count);

                                //switch (status_rx_)
                                //{
                                //    case T_Status_Rx.StRx_Command:
                                //        i_etx = Array.FindLastIndex(buffer_, b => b != 0);
                                //        command.str = Encoding.ASCII.GetString(buffer_, 0, i_etx < buffer_.Length ? i_etx + 1 : i_etx).ToString();
                                //        Array.Clear(buffer_, 0, command.str.Length);
                                //        if (command.str == Types.CMD_WR_PLAY)
                                //        {
                                //            command.code = Types.CMD_PLAY;
                                //            status_rx_ = T_Status_Rx.StRx_Data;
                                //            //await _channelRecv.Writer.WriteAsync(command);
                                //        }
                                //        else if (command.str == Types.CMD_WR_STOP)
                                //        {
                                //            command.code = Types.CMD_STOP;
                                //            await _channelRecv.Writer.WriteAsync(command);
                                //        }
                                //        else if (command.str == Types.CMD_WR_PAUSE)
                                //        {
                                //            command.code = Types.CMD_PAUSE;
                                //            await _channelRecv.Writer.WriteAsync(command);
                                //        }
                                //        else if (command.str == Types.CMD_WR_CONTINUE)
                                //        {
                                //            command.code = Types.CMD_CONTINUE;
                                //            await _channelRecv.Writer.WriteAsync(command);
                                //        }
                                //        else if (command.str == Types.CMD_WR_CONFIG)
                                //        {
                                //            command.code = Types.CMD_CONFIG;
                                //            status_rx_ = T_Status_Rx.StRx_Data;
                                //        }
                                //        else if (command.str == Types.CMD_WR_CONFIG_FILE)
                                //        {
                                //            command.code = Types.CMD_CONFIG_FILE;
                                //            status_rx_ = T_Status_Rx.StRx_Data;
                                //        }
                                //        else if (command.str == Types.CMD_WR_ACQUISITION_FILE)
                                //        {
                                //            command.code = Types.CMD_SAVE_ACQUISITION_FILE;
                                //            status_rx_ = T_Status_Rx.StRx_Data;
                                //        }
                                //        pos_buffer = 0;//+= count;
                                //        break;
                                //    case T_Status_Rx.StRx_Data:
                                //        status_rx_ = T_Status_Rx.StRx_Command;
                                //        if (count > 0 && buffer_ != null && buffer_.Length > count)
                                //        {
                                //            if (command.data == null || command.data.Length != count) command.data = new byte[count];
                                //            Array.Copy(buffer_, command.data, count);
                                //            await _channelRecv.Writer.WriteAsync(command);
                                //        }
                                //        Array.Clear(buffer_, 0, count);
                                //        break;
                                //    default: status_rx_ = T_Status_Rx.StRx_Command; break;
                                //}
                            }
                        }
                        catch (Exception ex)
                        {
                            WRLog("\r" + ex.Message, LOG_ERROR);
                            flag_end = true;
                        }
                    }
                    while (!flag_end && !token.IsCancellationRequested);
                }
            }
            catch (ObjectDisposedException e)
            {

            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        //public Int32 Send(string cmd, string arg = null)
        //{
        //    Int32 result = E.NONE;
        //    string[] cmdArray = null;
        //    string[] argArray = null;

        //    if (cmd != null && cmd.Length > 0)
        //    {
        //        cmdArray = new string[1];
        //        cmdArray[0] = cmd;
        //        if (arg != null && arg.Length > 0)
        //        {
        //            argArray = new string[1];
        //            argArray[0] = arg;
        //        }
        //        return Send(cmdArray, argArray);
        //    }
        //    else result = E.Log(E.CONNECTION);
        //    return result;
        //}
        //public bool Send(String data)
        //{
        //    bool result = false;

        //    if (status_ == T_Status.St_Connected)
        //    {
        //        _channelSend.Writer.WriteAsync(Encoding.ASCII.GetBytes(data));
        //        result = true;
        //    }
        //    return result;
        //}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        //public Int32 Send(string[] cmd, string[] arg = null, byte[] file = null)
        //{
        //    Int32 result = E.NONE;
        //    Types.T_RxCommand command = new Types.T_RxCommand { };

        //    if (cmd != null && cmd.Length > 0 && cmd[0].Length > 0 && status_ == T_Status.St_Connected)
        //    {
        //        _channelSend.Writer.WriteAsync(new Types.T_TxCommand 
        //        { 
        //            cmd = cmd != null && cmd.Length > 0 ? new List<String>(cmd) : null, 
        //            args = arg != null && arg.Length > 0 ? new List<String>(arg) : null, 
        //            file = file,
        //        });
        //    }
        //    else result = E.Log(E.CONNECTION);
        //    return result;
        //}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(string cmd, string arg)
        {
            Int32 result = E.NONE;
            Types.T_RxCommand command = new Types.T_RxCommand { };
            string[] cmdList = { cmd };
            string[] argsList = { arg };

            if (cmd != null && status_ == T_Status.St_Connected)
            {
                _channelSend.Writer.WriteAsync(new Types.T_TxCommand { cmd = cmdList, args = arg != null ? argsList : null });
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(string[] cmd, string[] args)
        {
            Int32 result = E.NONE;
            Types.T_RxCommand command = new Types.T_RxCommand { };

            if (cmd != null && status_ == T_Status.St_Connected)
            {
                _channelSend.Writer.WriteAsync(new Types.T_TxCommand { cmd = cmd, args = args });
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(string[] cmd, string[] arg, Dictionary<string, object> args, byte[] file)
        {
            Int32 result = E.NONE;
            Types.T_RxCommand command = new Types.T_RxCommand { };

            if (cmd != null && cmd.Length > 0 && cmd[0].Length > 0 && status_ == T_Status.St_Connected)
            {
                _channelSend.Writer.WriteAsync(new Types.T_TxCommand { cmd = cmd, args = arg, argsNamed = args, file = file });
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        //public bool Send(string[] cmd, string[] arg)
        //{
        //    bool result = false;
        //    Types.T_RxCommand command = new Types.T_RxCommand { };            

        //    if (status_ == T_Status.St_Connected)
        //    {
        //        _channelSend.Writer.WriteAsync(Encoding.ASCII.GetBytes(data));
        //        result = true;
        //    }
        //    return result;
        //}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public bool Receive(out Types.T_RxCommand command)
        {
            return _channelRecv.Reader.TryRead(out command);
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private TcpState GetState()
        {
            TcpState result = TcpState.Unknown;

            Int32 r=0,l=0,t=0,v=0, y=0;
            var address = (tcp_client_.Client.LocalEndPoint as IPEndPoint)?.Address;

            if (address?.IsIPv4MappedToIPv6 ?? false) address = address.MapToIPv4();

            TcpConnectionInformation[] conn = IPGlobalProperties.GetIPGlobalProperties().GetActiveTcpConnections();
            foreach (TcpConnectionInformation item in conn)
            {
                if (item.LocalEndPoint.Address.Equals(address) && item.LocalEndPoint.Port.Equals((tcp_client_.Client.LocalEndPoint as IPEndPoint).Port))
                    l++;
                if (item.LocalEndPoint.Address.Equals(address) && item.RemoteEndPoint.Port.Equals((tcp_client_.Client.RemoteEndPoint as IPEndPoint).Port))
                    v++;
                if (item.RemoteEndPoint.Address.Equals(address) && item.RemoteEndPoint.Port.Equals((tcp_client_.Client.RemoteEndPoint as IPEndPoint).Port))
                    t++;
                if (item.RemoteEndPoint.Address.Equals(address) && item.RemoteEndPoint.Port.Equals((tcp_client_.Client.LocalEndPoint as IPEndPoint).Port))
                    r++;
                if (item.LocalEndPoint.Port.Equals((tcp_client_.Client.LocalEndPoint as IPEndPoint).Port))
                    y++;
            }

            TcpConnectionInformation[] cnn = IPGlobalProperties.GetIPGlobalProperties().GetActiveTcpConnections();

            IEnumerable<TcpConnectionInformation> sel = cnn.OfType<TcpConnectionInformation>().Where(x => x.LocalEndPoint.Port.Equals((tcp_client_.Client.LocalEndPoint as IPEndPoint).Port));
            foreach (TcpConnectionInformation tcp_client in sel)
            {
                result = tcp_client.State;
                if (tcp_client.State == TcpState.Established)
                {
                    break;
                }            
            }
            return result;
        }

        #region Callbacks

        //public void Callback_Receive()
        //{
        //    //_channelSend.Writer.WriteAsync(data);
        //}

        #endregion Callbacks

    }
}
