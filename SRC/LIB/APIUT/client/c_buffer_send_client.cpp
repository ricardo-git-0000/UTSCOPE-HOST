// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_send_client.h"
#include "log.h"
#include "utils.h"
#include "buffer_error_code.h"
#include "c_acq_data.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferSendClient class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferSendClient::CBufferSendClient()
{
   plock_ = new CCriticalSection("CBufferSendClient (lock)");
	wr_img = NULL;
	rd_img = NULL;
	Clear_AcquisitionBuffer();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferSendClient::~CBufferSendClient (void)
{
	Clear_AcquisitionBuffer();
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
void CBufferSendClient::DelBufferImg (TBufferSendClient *img)
{
TBufferSendClient *free_img, *index_img = img;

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
int CBufferSendClient::AddAcquisition (CAcqData *acq, int id_vch)
{
int i;
TBufferSendClient*node = NULL;

   if (acq == NULL) return EBUF_NONE;

   if (  (node = new TBufferSendClient) != NULL &&
         (node->acquisition = new TBufferSendClient_Acquisition) != NULL)
   {
      node->sig = NULL;
      node->type = CLIENT_SEND_ACQ_STRUCT;
      node->acquisition->id_vch = id_vch;

      node->acquisition->send_bscan = true;
      node->acquisition->send_acq_counter = false;
      node->acquisition->send_hw_gate = false;
      node->acquisition->send_hw_gate_peak = false;
      node->acquisition->send_hw_gate_peak_pos = false;
      node->acquisition->send_hw_gate_start = false;
      node->acquisition->send_hw_gate_alarm = false;
      node->acquisition->send_time_stamp = false;
      node->acquisition->send_encoder = false;
      node->acquisition->send_encoder_info = false;
      node->acquisition->send_encoder_offset = false;
      node->acquisition->send_trigger_error = true;
      node->acquisition->send_bscan = false;

      if (node->acquisition->send_bscan)
      {
         node->acquisition->data.assign(acq->data.begin(), acq->data.end());
         node->acquisition->n_samples = acq->n_samples;
      }
      if (node->acquisition->send_acq_counter)
         node->acquisition->acq_counter = acq->acq_counter;
      if (node->acquisition->send_hw_gate)
      {
         node->acquisition->hw_gate_peak.assign(acq->hw_gate_peak.begin(), acq->hw_gate_peak.end());
         node->acquisition->hw_gate_peak_pos.assign(acq->hw_gate_peak_pos.begin(), acq->hw_gate_peak_pos.end());
         node->acquisition->hw_gate_start.assign(acq->hw_gate_start.begin(), acq->hw_gate_start.end());
         node->acquisition->hw_gate_alarm.resize(3);
         for (i = 0; i < node->acquisition->hw_gate_alarm.size(); i++)
         {
            switch (i)
            {
            case 0: node->acquisition->hw_gate_alarm[i] = ((uint16)acq->hw_gate_alarm & 0x0001) == 0x0001 ? 1 : 0; break;
            case 1: node->acquisition->hw_gate_alarm[i] = ((uint16)acq->hw_gate_alarm & 0x0002) == 0x0002 ? 1 : 0; break;
            case 2: node->acquisition->hw_gate_alarm[i] = ((uint16)acq->hw_gate_alarm & 0x0004) == 0x0004 ? 1 : 0; break;
            }
         }
      }
      if (node->acquisition->send_time_stamp)
         node->acquisition->time_stamp = acq->time_stamp;
      if (node->acquisition->send_encoder)
      {
         node->acquisition->encoder_value.assign(acq->encoder_value.begin(), acq->encoder_value.end());
         node->acquisition->encoder_index.assign(acq->encoder_index.begin(), acq->encoder_index.end());
      }         
      if (node->acquisition->send_trigger_error)
         node->acquisition->trigger_error = acq->trigger_error;
      
      if (node->acquisition->send_dma_memory)
         node->acquisition->dma_memory = acq->free_memory;

      if (node->acquisition->send_user_tag)
          node->acquisition->user_tag = acq->user_tag;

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
int CBufferSendClient::AddFile(char *file)
{
   TBufferSendClient* node = NULL;

   if (file == "") return EBUF_NONE;

   if ((node = new TBufferSendClient) != NULL)
   {
      node->sig = NULL;
      node->type = CLIENT_SEND_FILE;
      strcpy(node->file, file);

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
int CBufferSendClient::AddFrame(vector<short int> &frame, int n_data)
{
   TBufferSendClient* node = NULL;

   if (n_data != 0 && n_data >= frame.size())
   {
      if ((node = new TBufferSendClient) != NULL)
      {
         node->sig = NULL;
         node->type = CLIENT_SEND_FRAME;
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
TBufferSendClient *CBufferSendClient::GetBufferData(void)
{
TBufferSendClient *result = NULL;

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
int CBufferSendClient::Clear_AcquisitionBuffer (void)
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
void CBufferSendClient::Release (void)
{
   if (plock_ != NULL) plock_->Release();
}

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================




