// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_send_server.h"
#include "log.h"
#include "utils.h"
#include "buffer_error_code.h"
#include "c_acq_data.h"
#include "c_virtual_channel.h"
#include "apiut.h"
#include "ut_reg.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferSendServer class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferSendServer::CBufferSendServer(TBufferSendFlags flags)
{
   flags_ = flags;
   plock_ = new CCriticalSection("CBufferSendServer (lock)");
	wr_img = NULL;
	rd_img = NULL;
	Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferSendServer::~CBufferSendServer (void)
{
	Clear();
	if (plock_ != NULL)
	{
		delete plock_;
      plock_ = NULL;
	}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferSendServer::DelBufferImg (TBufferSendServer *img)
{
TBufferSendServer *free_img, *index_img = img;

   while (index_img != NULL)
   {
	   free_img = index_img;
      index_img = index_img->sig;
      if (free_img != NULL) delete free_img;
      msgbuf_num_--;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddConfig (CVirtualChannel *vch)
{
int i;
TBufferSendServer*node = NULL;
vector<char> parameter;
vector<float> x_entry_point;
vector<float> z_entry_point;
vector<float> angle_entry_point;

   if (vch == NULL) return EBUF_NONE;

   if (  (node = new TBufferSendServer) != NULL &&
         (node->config = new TBufferSendServer_Config) != NULL)
   {
      node->sig = NULL;
      node->type = SERVER_SEND_CONFIG;

      node->config->buffer_snd.clear();

      // _____________________________________________________________________________
      // ----- SITAU Config

      //WriteField(parameter, STHW_GetSITAUChannelsNumber());
      //if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      //WriteField(parameter, STHW_GetSITAUActiveChannelsNumber());
      //if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      //WriteField(parameter, STHW_GetSITAUMultiplexedChannelsNumber());
      //if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      // _____________________________________________________________________________
      // ----- Acquisition Config

      WriteField(parameter, UT_GetScanLinesTrigger());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetScanLinesAuxiliar());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetScanResolutionTrigger());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetScanLengthTrigger());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetScanResolutionAuxiliar());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetScanLengthAuxiliar());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      WriteField(parameter, UT_GetTriggerSource());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      // _____________________________________________________________________________
      // ----- Virtual Channels Data

      WriteField(parameter, (int)gb_virtual_channel.size());
      if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

      for (i = 0; i < gb_virtual_channel.size(); i++)
      {
         node->config->id_vch = vch->cfg_.id;
         WriteField(parameter, node->config->id_vch);
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, UT_GetAScanDataNumber(vch->cfg_.id));
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, UT_GetAcqDelayDistance(vch->cfg_.id));
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, UT_GetAcqDelayTime(vch->cfg_.id));
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, vch->acq_distance);
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, vch->acq_time);
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, UT_GetSamplingFrequency(vch->cfg_.id));
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, UT_GetReductionFactor(vch->cfg_.id));
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());

         WriteField(parameter, vch->cfg_.gain_db);
         if (parameter.size() > 0) node->config->buffer_snd.insert(node->config->buffer_snd.end(), parameter.begin(), parameter.end());
      }

      if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
      if (wr_img == NULL)
      {
         wr_img = node;
         rd_img = node;
      }
      else
      {
         wr_img->sig = node;
         wr_img = node;
      }
      msgbuf_num_++;
      if (plock_ != NULL) plock_->Release();
   }
	return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddAcquisition(CAcqData* acq, int id_vch)
{
   int i;
   TBufferSendServer* node = NULL;

   if (acq == NULL) return EBUF_NONE;

   if ((node = new TBufferSendServer) != NULL &&
      (node->acquisition = new TBufferSendServer_Acquisition) != NULL)
   {
      node->sig = NULL;
      node->type = SERVER_SEND_ACQ_STRUCT;
      node->acquisition->id_vch = id_vch;

      node->flags = flags_;

      if (node->flags.send_data)
      {
         node->acquisition->data.assign(acq->data.begin(), acq->data.end());
         node->acquisition->n_samples = acq->n_samples;
      }
      if (node->flags.send_acq_counter)
         node->acquisition->acq_counter = acq->acq_counter;
      if (node->flags.send_hw_gate)
      {
         node->acquisition->hw_gate.resize(3);
         for (i = 0; i < node->acquisition->hw_gate.size(); i++)
         {
             if (i < acq->hw_gate_peak.size())
             {
                 node->acquisition->hw_gate[i].peak = acq->hw_gate_peak[i];
                 node->acquisition->hw_gate[i].peak_value = UT_ADDataToValue(acq->hw_gate_peak[i], id_vch);
             }
            if (i < acq->hw_gate_peak_pos.size()) 
            {
                node->acquisition->hw_gate[i].peak_pos = acq->hw_gate_peak_pos[i];
                node->acquisition->hw_gate[i].peak_time = UT_SamplesToTime_HWGate(acq->hw_gate_peak_pos[i], id_vch);
                node->acquisition->hw_gate[i].peak_distance = UT_SamplesToDistance_HWGate(acq->hw_gate_peak_pos[i], id_vch);
            }
            if (i < acq->hw_gate_start.size()) node->acquisition->hw_gate[i].start = acq->hw_gate_start[i];
            switch (i)
            {
            case 0: node->acquisition->hw_gate[i].alarm = ((uint16)acq->hw_gate_alarm & 0x0001) == 0x0001 ? 1 : 0; break;
            case 1: node->acquisition->hw_gate[i].alarm = ((uint16)acq->hw_gate_alarm & 0x0002) == 0x0002 ? 1 : 0; break;
            case 2: node->acquisition->hw_gate[i].alarm = ((uint16)acq->hw_gate_alarm & 0x0004) == 0x0004 ? 1 : 0; break;
            }
         }
      }
      if (node->flags.send_sw_gate)
      {
         node->acquisition->sw_gate.resize(3);
         for (i = 0; i < node->acquisition->sw_gate.size(); i++)
         {
             if (i < acq->sw_gate_peak.size())
             {
                 node->acquisition->sw_gate[i].peak = acq->sw_gate_peak[i];
                 node->acquisition->sw_gate[i].peak_value = UT_ADDataToValue(acq->sw_gate_peak[i], id_vch);
             }
             if (i < acq->sw_gate_peak_pos.size())
             {
                 node->acquisition->sw_gate[i].peak_pos = acq->sw_gate_peak_pos[i];
                 node->acquisition->sw_gate[i].peak_time = UT_SamplesToTime_AScan(acq->sw_gate_peak_pos[i], id_vch);
                 node->acquisition->sw_gate[i].peak_distance = UT_SamplesToDistance_AScan(acq->sw_gate_peak_pos[i], id_vch);
             }
            if (i < acq->sw_gate_start.size()) node->acquisition->sw_gate[i].start = acq->sw_gate_start[i];
            if (i < acq->sw_gate_end.size()) node->acquisition->sw_gate[i].end = acq->sw_gate_end[i];
            if (i < acq->sw_gate_alarm.size()) node->acquisition->sw_gate[i].alarm = acq->sw_gate_alarm[i];
            
         }
      }
      if (node->flags.send_time_stamp)
         node->acquisition->time_stamp = acq->time_stamp;
      if (node->flags.send_encoder)
      {
         node->acquisition->encoder.resize(2);
         for (i = 0; i < node->acquisition->encoder.size(); i++)
         {
            if (i < acq->encoder_value.size()) node->acquisition->encoder[i].value = acq->encoder_value[i];
            if (i < acq->encoder_index.size()) node->acquisition->encoder[i].index = acq->encoder_index[i];
         }
      }         
      if (node->flags.send_trigger_error) node->acquisition->trigger_error = acq->trigger_error;
      if (node->flags.send_dma_memory) node->acquisition->dma_memory = acq->free_memory;
      if (node->flags.send_user_tag) node->acquisition->user_tag = acq->user_tag;

      if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
      if (wr_img == NULL)
      {
         wr_img = node;
         rd_img = node;
      }
      else
      {
         wr_img->sig = node;
         wr_img = node;
      }
      msgbuf_num_++;
      if (plock_ != NULL) plock_->Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddFile(char *file)
{
   TBufferSendServer* node = NULL;

   if (file == "") return EBUF_NONE;

   if ((node = new TBufferSendServer) != NULL)
   {
      node->sig = NULL;
      node->type = SERVER_SEND_FILE;
      strcpy(node->name, file);

      if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
      if (wr_img == NULL)
      {
         wr_img = node;
         rd_img = node;
      }
      else
      {
         wr_img->sig = node;
         wr_img = node;
      }
      msgbuf_num_++;
      if (plock_ != NULL) plock_->Release();
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddFrame(vector<short int> &frame, int n_data)
{
   TBufferSendServer* node = NULL;

   if (n_data != 0 && n_data <= frame.size())
   {
      if ((node = new TBufferSendServer) != NULL)
      {
         node->sig = NULL;
         node->type = SERVER_SEND_FRAME;
         node->frame.assign(frame.begin(), frame.begin() + n_data);         

         if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
         if (wr_img == NULL)
         {
            wr_img = node;
            rd_img = node;
         }
         else
         {
            wr_img->sig = node;
            wr_img = node;
         }
         msgbuf_num_++;
         if (plock_ != NULL) plock_->Release();
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddImage(vector<short int>& image, int n_ascan, int n_samples, int id_trigger)
{
   TBufferSendServer* node = NULL;

   if (n_ascan > 0 && n_samples > 0 && n_samples * n_ascan == image.size())
   {
      if ((node = new TBufferSendServer) != NULL)
      {
         node->sig = NULL;
         node->type = SERVER_SEND_IMAGE;
         node->image_n_ascan = n_ascan;
         node->image_n_samples = n_samples;
         node->image_id_trigger = id_trigger;
         node->image.assign(image.begin(), image.end());

         if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
         if (wr_img == NULL)
         {
            wr_img = node;
            rd_img = node;
         }
         else
         {
            wr_img->sig = node;
            wr_img = node;
         }
         msgbuf_num_++;
         if (plock_ != NULL) plock_->Release();
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddImage(CPtr *image, int n_ascan, int n_samples, int id_trigger, char *name)
{
   TBufferSendServer* node = NULL;
   int n_data = n_samples * n_ascan;

   if (image != NULL && n_ascan > 0 && n_samples > 0 && n_data <= image->n_data)
   {
      if ((node = new TBufferSendServer) != NULL)
      {
         node->sig = NULL;
         node->type = SERVER_SEND_IMAGE;
         if (name != NULL && name != "") strcpy(node->name, name);
         else node->name[0] = 0;    
         node->image_n_ascan = n_ascan;
         node->image_n_samples = n_samples;
         node->image_id_trigger = id_trigger;
         node->image.assign(&((short int *)image->data)[0], &((short int*)image->data)[n_data]);

         if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
         if (wr_img == NULL)
         {
            wr_img = node;
            rd_img = node;
         }
         else
         {
            wr_img->sig = node;
            wr_img = node;
         }
         msgbuf_num_++;
         if (plock_ != NULL) plock_->Release();
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::AddBuffer(short int* buffer, unsigned long n_data)
{
   TBufferSendServer* node = NULL;

   if (buffer != NULL && n_data > 0)
   {
      if ((node = new TBufferSendServer) != NULL)
      {
         node->sig = NULL;
         node->type = SERVER_SEND_FRAME;
         node->frame.assign(&buffer[0], buffer + n_data);

         if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
         if (wr_img == NULL)
         {
            wr_img = node;
            rd_img = node;
         }
         else
         {
            wr_img->sig = node;
            wr_img = node;
         }
         msgbuf_num_++;
         if (plock_ != NULL) plock_->Release();
      }
   }
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TBufferSendServer *CBufferSendServer::GetBufferData(void)
{
TBufferSendServer *result = NULL;

    if (plock_ != NULL && !plock_->Acquire(CS_WR)) return NULL;
	if (rd_img != NULL)
	{
		result = rd_img;
		rd_img = rd_img->sig;
		if (rd_img == NULL) wr_img = NULL;
        msgbuf_num_--;
	}
    if (plock_ != NULL) plock_->Release();
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::Clear(void)
{
   if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire,EBUF_Acquire);
	if (rd_img != NULL) DelBufferImg(rd_img);
   msgbuf_num_ = 0;
	wr_img = NULL;
	rd_img = NULL;
	if (plock_ != NULL) plock_->Release();
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferSendServer::Release (void)
{
   if (plock_ != NULL) plock_->Release();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::WriteField(vector<char> &buffer, vector<float>& data)
{
   char *ptr_buffer;
   unsigned long data_size = sizeof(float);
   unsigned long n_data = (unsigned long)data.size();
   unsigned long n_bytes;
   int i;

   buffer.clear();
   buffer.push_back(SERVER_SEND_iCAMPO);

   n_bytes = sizeof(data_size);
   for (ptr_buffer = (char*)&data_size, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   n_bytes = sizeof(n_data);
   for (ptr_buffer = (char*)&n_data, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   if (n_data > 0)
   {
      n_bytes = sizeof(float) * n_data;
      for (ptr_buffer = (char*)&data[0], i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);
   }

   buffer.push_back(SERVER_SEND_fCAMPO);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::WriteField(vector<char> &buffer, int data)
{
   char *ptr_buffer;
   unsigned long data_size = sizeof(data);
   unsigned long n_data = 1;
   unsigned long n_bytes;
   int i;

   buffer.clear();
   buffer.push_back(SERVER_SEND_iCAMPO);

   n_bytes = sizeof(data_size);
   for (ptr_buffer = (char*)&data_size, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   n_bytes = sizeof(n_data);
   for (ptr_buffer = (char*)&n_data, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   n_bytes = sizeof(data);
   for (ptr_buffer = (char*)&data, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   buffer.push_back(SERVER_SEND_fCAMPO);
   return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferSendServer::WriteField(vector<char>& buffer, float data)
{
   char *ptr_buffer;
   unsigned long data_size = sizeof(data);
   unsigned long n_data = 1;
   unsigned long n_bytes;
   int i;

   buffer.clear();
   buffer.push_back(SERVER_SEND_iCAMPO);

   n_bytes = sizeof(data_size);
   for (ptr_buffer = (char*)&data_size, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   n_bytes = sizeof(n_data);
   for (ptr_buffer = (char*)&n_data, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   n_bytes = sizeof(data) * n_data;
   for (ptr_buffer = (char*)&data, i = 0; i < n_bytes; i++) buffer.push_back(ptr_buffer[i]);

   buffer.push_back(SERVER_SEND_fCAMPO);
   return EBUF_NONE;
}

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================




