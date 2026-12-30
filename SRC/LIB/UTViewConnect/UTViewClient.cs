/* Project: Simple TCP/UDP Client v2
* Author : Patrick Lam
* Date : 09/19/2001
* Brief : The simple TCP/UDP Client v2 does exactly the same thing as v1. What
itintends
* to demonstrate is the amount of code you can save by using TcpClient and UdpClient
* instead of the traditional raw socket implementation. When you
* compare the following code with v1, you will see the difference.
* Usage : sampleTcpUdpClient2 <TCP or UDP> <destination hostname or IP> "Any message."
* Example: sampleTcpUdpClient2 TCP localhost "hello. how are you?"
* Bugs : When you send a message with UDP, you can't specify localhost as the
* destination. Doing so will produce an exception. Can't figure out why yet. The workaround
* to use the machine's hostname instead.
*/
namespace UTViewConnect
{
    using System;
    using System.Net.Sockets;
    using System.Threading;
    using System.Threading.Channels;
    using System.Threading.Tasks;
    using System.IO;
    using System.Net.NetworkInformation;
    using System.Linq;
    using System.Diagnostics;
    using System.Text;

    public class UTViewClient
	{
        #region Constants

        public const Int32 LOG_MSG = 0;
        public const Int32 LOG_WARNNING = 1;
        public const Int32 LOG_ERROR = 2;
        public const Int32 BUFFER_IMAGE_SIZE = 1024 * 1024 * 10;   

        #endregion Constants

        #region Data Types

        public enum T_TCPClient_Status
        {
            TCPClient_Stopped,
            TCPClient_Starting,
            TCPClient_Connect,
            TCPClient_Connecting,
            TCPClient_Connected,
            TCPClient_Stopping,
            TCPClient_StoppingThreadAcq,
        }

        public struct T_Log
        {
            public String message;
            public Int32 type;
            public bool time_stamp;
        }

        #endregion Data Types

        #region Fields

        #endregion Fields

        private static String ip_;
        private static Int32 port_ = 4567;
        private static String external_app_ = "";
        private static TcpClient tcp_client_ = null;
        private static NetworkStream network_stream_;
        private static StreamReader reader_;
        private static StreamWriter writer_;
        private static T_TCPClient_Status status_ = T_TCPClient_Status.TCPClient_Stopped;
        private static CancellationTokenSource token_src_;
        private static CancellationTokenSource token_src_connect_;
        private static CancellationTokenSource token_src_reading_;
        private static bool terminated_ = false;
        public static Task task_;
        private static Int32 timeout_ms_ = 10000;
        private static Int32 error_ = 0;
        private static Channel<T_Log> channel_log_ = null;
        private static Channel<Byte[]> channel_frame_ = null;
        private static Channel<String> channel_send_ = Channel.CreateUnbounded<String>();
        private static TcpState state_;
        private static Byte[] buffer_ = null;
        private static MemoryStream memory_stream_ = null;
        private static Stream stream_ = null;
        private static Task reading_task_ = null;
        private static UInt64 received_data_ = 0;
        private static UInt64 received_frames_ = 0;
        //private static Int32 position_frame_size_ = -1;
        private static Int32 frame_size_ = -1;
        private static Stopwatch stopwatch_ = new Stopwatch();
        private static float rate_data_ = 0;
        private static float rate_frame_ = 0;

        #region Properties

        public bool Running { get => status_ != T_TCPClient_Status.TCPClient_Stopped; }
        public bool Connected { get => status_ == T_TCPClient_Status.TCPClient_Connected; }
        public int BufferedData { get => channel_frame_ != null ? channel_frame_.Reader.Count : 0 ; }

        public Stream StreamData { get => stream_; }

        //public Int32 PositionFrameSize { get => position_frame_size_; set => position_frame_size_ = value; }
        public Int32 FrameSize { get => frame_size_; set => frame_size_ = value; }

        public UInt64 ReceivedData { get => received_data_; }
        public UInt64 ReceivedFrames { get => received_frames_; }
        public float RateData { get => rate_data_; }
        public float RateFrame { get => rate_frame_; }

        #endregion Properties

        public enum clientType { TCP, UDP }; //Type of connection the client is making.
		
        private const int ANYPORT = 0;
		private const int SAMPLETCPPORT = 4567;
		private const int SAMPLEUDPPORT = 4568;
		private bool readData = false;
		public clientType cliType;
		private bool DONE = false;
        

        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public UTViewClient(String ip, Int32 port, String external_app = "")
        {
            E.Open();
            tcp_client_ = new TcpClient();
            buffer_ = new Byte[BUFFER_IMAGE_SIZE];
            memory_stream_ = new MemoryStream();
            stream_ = Stream.Synchronized(memory_stream_);
            channel_log_ = Channel.CreateUnbounded<T_Log>();
            channel_frame_ = Channel.CreateUnbounded<Byte[]>();
            Connect(ip, port, external_app);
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
        public bool ReadFrame(out Byte[] data)
        {
            return channel_frame_.Reader.TryRead(out data);
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public void Close()
        {
            if (status_ != T_TCPClient_Status.TCPClient_Stopped)
            {
                status_ = T_TCPClient_Status.TCPClient_Stopping;
            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public void Connect(String ip, Int32 port, String external_app = "")
        {
            Close();
            try
            {
                terminated_ = false;
                ip_ = ip;
                port_ = port;
                external_app_ = external_app;
                status_ = T_TCPClient_Status.TCPClient_Connect;
                token_src_ = new CancellationTokenSource();
                task_ = Task.Run(() => TaskFunction(), token_src_.Token);
                //task_.Start();
            }
            catch (Exception e)
            {
                WRLog($"\rClient Exception: {e.ToString()}");
                token_src_connect_.Cancel();
                token_src_.Cancel();
            }
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private static async void ConnectToServer()
        {
            T_TCPClient_Status status = status_;

            try 
            {
                WRLog($"\rConnecting to server {ip_}:{port_}... ");
                token_src_connect_ = new CancellationTokenSource();
                using (CancellationTokenSource timeout_token = new CancellationTokenSource())
                using (Task timeout_task = Task.Delay(millisecondsDelay: timeout_ms_, timeout_token.Token))
                using (Task connect_task = Task.Run(() => { tcp_client_.ConnectAsync(ip_, port_); }, token_src_connect_.Token))
                using (Task task = await Task.WhenAny(connect_task, timeout_task))
                {
                    token_src_connect_.Cancel();
                    timeout_token.Cancel();
                    if (task == timeout_task)
                    {
                        WRLog("TIMEOUT", LOG_MSG, false);
                        status = T_TCPClient_Status.TCPClient_Stopping;
                    }
                    else
                    {
                        await Task.Delay(100);
                        if (tcp_client_.Connected)
                        {
                            WRLog("CONNECTED", LOG_MSG, false);
                            tcp_client_.NoDelay = true;
                            network_stream_ = tcp_client_.GetStream();
                            reader_ = new StreamReader(network_stream_);
                            writer_ = new StreamWriter(network_stream_);
                            writer_.AutoFlush = true;
                            token_src_reading_ = new CancellationTokenSource(); 
                            reading_task_ = Task.Run(() => { ReceiveAsync(token_src_reading_.Token); }, token_src_reading_.Token);
                            stopwatch_.Reset();
                            stopwatch_.Start();
                            rate_data_ = 0;
                            rate_frame_ = 0;
                            status = T_TCPClient_Status.TCPClient_Connected;
                        }
                        else
                        {
                            WRLog("ERROR", LOG_MSG, false);
                            status = T_TCPClient_Status.TCPClient_Stopping;
                        }
                    }
                    switch (connect_task.Status)
                    {
                        case TaskStatus.RanToCompletion:
                        case TaskStatus.Faulted:
                        case TaskStatus.Canceled:
                            break;
                        default:
                            WRLog("\rWaiting for end of connection... ");
                            connect_task.Wait();
                            WRLog("OK", LOG_MSG, false);
                            break;
                    }
                }
                status_ = status;
            }
            catch (SocketException socketException)
            {
                WRLog($"\rSocket Exception: {socketException.Message}", LOG_ERROR);
                status_ = T_TCPClient_Status.TCPClient_Stopping;
            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public async Task SendAsync(Byte[] data)
        {
            await network_stream_.WriteAsync(data, 0, data.Length).ConfigureAwait(false);
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private static async void ReceiveAsync(CancellationToken token)
        {
            int count, pos_buffer = 0;

            try
            {
                if (network_stream_.CanRead && stream_.CanWrite)
                {
                    do
                    {
                        if ((count = await network_stream_.ReadAsync(buffer_, pos_buffer, buffer_.Length, token)) > 0)
                        {
                            pos_buffer += count;
                            //if (position_frame_size_ < 0)
                            //{
                            //    if (frame_size_ < 0)
                            //    {
                            //        frame = new Byte[count];
                            //        Array.Copy(buffer_, frame, frame.Length);
                            //        await channel_frame_.Writer.WriteAsync(frame);
                            //        received_frames_++;
                            //        pos_buffer = 0;
                            //    }
                            //    else
                            //    {
                            //        if (pos_buffer >= frame_size_)
                            //        {
                            //            frame = new Byte[frame_size_];
                            //            Array.Copy(buffer_, frame, frame.Length);
                            //            await channel_frame_.Writer.WriteAsync(frame);
                            //            received_frames_++;
                            //            pos_buffer = 0;
                            //        }
                            //    }
                            //}
                            //else if (pos_buffer > position_frame_size_)
                            //{
                            //    if (BitConverter.ToInt16(buffer_, 0) == 0x1234 && (size = BitConverter.ToInt32(buffer_, position_frame_size_)) <= pos_buffer)
                            //    {
                            //        if (size > buffer_.Length)
                            //            WRLog($"\rError Frame size ({size}) > Buffer Size ({buffer_.Length})", LOG_ERROR);
                            //        else
                            //        {
                            //            frame = new Byte[size];
                            //            Array.Copy(buffer_, frame, frame.Length);
                            //            await channel_frame_.Writer.WriteAsync(frame);
                            //            received_frames_++;
                            //        }
                            //        pos_buffer = 0;
                            //    }                               
                            //}
                            received_data_ += (UInt64)count;
                            rate_data_ = (float)received_data_ / stopwatch_.ElapsedMilliseconds * 1000;
                            rate_frame_ = (float)received_frames_ / stopwatch_.ElapsedMilliseconds * 1000;
                        }
                    }
                    while (!token.IsCancellationRequested);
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
        private void TaskFunction()
        {
            byte[] buffer;
            String frame;
            //Types.T_RxCommand command = new Types.T_RxCommand { cmd = "", code = Types.CMD_NONE };

            try
            {
                while (!terminated_)
                {
                    switch (status_)
                    {
                        case T_TCPClient_Status.TCPClient_Connect:
                            received_data_ = 0;
                            received_frames_ = 0;
                            rate_data_ = 0;
                            rate_frame_ = 0;
                            ConnectToServer();
                            status_ = T_TCPClient_Status.TCPClient_Connecting;
                            break;

                        case T_TCPClient_Status.TCPClient_Connecting:
                            Thread.Sleep(200);  
                            break;

                        case T_TCPClient_Status.TCPClient_Connected:
                            if ((state_ = GetState()) != TcpState.Established)
                            {
                                WRLog($"\rConnection State '{state_}'", LOG_ERROR);
                                status_ = T_TCPClient_Status.TCPClient_Stopping;
                            }
                            else
                            {
                                channel_send_.Reader.TryRead(out frame);
                                if (frame != null && frame.Length > 0)
                                {
                                    buffer = Encoding.ASCII.GetBytes(frame);
                                    network_stream_.WriteAsync(buffer, 0, buffer.Length);
                                }
                            }
                            break;

                        case T_TCPClient_Status.TCPClient_Stopping:
                            WRLog("\rClient Closing... ", LOG_WARNNING);
                            terminated_ = true;
                            token_src_reading_.Cancel();
                            token_src_.Cancel();
                            if (network_stream_ != null)
                            {
                                network_stream_.FlushAsync();
                            }
                            if (tcp_client_ != null)
                            {
                                if (tcp_client_.Connected)
                                    tcp_client_.Client.Shutdown(SocketShutdown.Both);
                                tcp_client_.Close();
                                tcp_client_.Dispose();
                                if (network_stream_ != null)
                                {
                                    network_stream_.Close();
                                    network_stream_.Dispose();
                                }
                            }
                            if (stream_ != null) stream_.Close();
                            if (memory_stream_ != null) memory_stream_.Close();

                            WRLog("OK", LOG_WARNNING, false);
                            status_ = T_TCPClient_Status.TCPClient_Stopped;
                            break;

                        default:
                            break;
                    }
                }
                token_src_connect_.Cancel();
                token_src_reading_.Cancel();
                token_src_.Cancel();
            }
            catch (SocketException se)
            {
                WRLog($"\rClient Exception: {se.ToString()}", LOG_ERROR);
                token_src_connect_.Cancel();
                token_src_reading_.Cancel();
                token_src_.Cancel();
            }
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(String cmd, String arg)
        {
            Int32 result = E.NONE;
            //Types.T_RxCommand command = new Types.T_RxCommand { cmd = cmd, code = Types.CMD_NONE };

            if (status_ == T_TCPClient_Status.TCPClient_Connected)
            {
                channel_send_.Writer.WriteAsync(cmd);
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(String frame)
        {
            Int32 result = E.NONE;
            //Types.T_RxCommand command = new Types.T_RxCommand { cmd = cmd, code = Types.CMD_NONE };

            if (status_ == T_TCPClient_Status.TCPClient_Connected)
            {
                channel_send_.Writer.WriteAsync(frame);
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(String frame, byte[] arg=null)
        {
            Int32 result = E.NONE;
            //Types.T_RxCommand command = new Types.T_RxCommand { cmd = cmd, code = Types.CMD_NONE };

            if (status_ == T_TCPClient_Status.TCPClient_Connected)
            {
                channel_send_.Writer.WriteAsync(frame);
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Send(String frame, string[] arg = null)
        {
            Int32 result = E.NONE;
            //Types.T_RxCommand command = new Types.T_RxCommand { cmd = cmd, code = Types.CMD_NONE };

            if (status_ == T_TCPClient_Status.TCPClient_Connected)
            {
                channel_send_.Writer.WriteAsync(frame);
            }
            else result = E.Log(E.CONNECTION);
            return result;
        }
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------

        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        //public Int32 Send(String cmd, String data)
        //{
        //    Int32 result = E.NONE;
        //    Types.T_RxCommand command = new Types.T_RxCommand { cmd = cmd, code = Types.CMD_NONE };

        //    if (status_ == T_TCPClient_Status.TCPClient_Connected)
        //    {
        //        command.data = Encoding.ASCII.GetBytes(data);
        //        //if (command.data == null || command.data.Length != data.Length) command.data = new byte[data.Length];
        //        //Array.Copy(data, command.data, data.Length);
        //        channel_send_.Writer.WriteAsync(command);
        //    }
        //    else result = E.Log(E.CONNECTION);
        //    return result;
        //}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        private TcpState GetState()
        {
            var foo = IPGlobalProperties.GetIPGlobalProperties()
              .GetActiveTcpConnections()
              .SingleOrDefault(x => x.LocalEndPoint.Equals(tcp_client_.Client.LocalEndPoint));
            return foo != null ? foo.State : TcpState.Unknown;
        }
    }
}
