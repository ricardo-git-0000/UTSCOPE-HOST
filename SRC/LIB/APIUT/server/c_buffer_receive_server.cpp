// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_receive_server.h"
#include "log.h"
#include "utils.h"
#include "buffer_error_code.h"
#include "c_acq_data.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferReceiveServer class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferReceiveServer::CBufferReceiveServer()
{
    plock_ = new CCriticalSection("CBufferReceiveServer (lock)");
	wr_img = NULL;
	rd_img = NULL;
	Clear();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferReceiveServer::~CBufferReceiveServer (void)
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
void CBufferReceiveServer::DelBufferImg (TBufferReceiveServer *img)
{
TBufferReceiveServer *free_img, *index_img = img;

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
int CBufferReceiveServer::AddCommand (char *command, int size)
{
int i;
TBufferReceiveServer *node = NULL;
TBufferReceiveServer_Data data;
bool flag = false;

   if (command == NULL) return EBUF_NONE;

   if (strcmp(command, CMD_STR_CONTINUE) == 0)
   {
       data.command = CMD_CONTINUE;
       flag = true;
   }
   else if (!flag && strcmp(command, CMD_STR_CONTINUE) == 0)
   {
       data.command = CMD_CONTINUE;
       flag = true;
   }

   if (  flag && (node = new TBufferReceiveServer) != NULL &&
         (node->data = new TBufferReceiveServer_Data) != NULL)
   {
      node->sig = NULL;
      node->data->command = data.command;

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
TBufferReceiveServer *CBufferReceiveServer::GetBufferData(void)
{
TBufferReceiveServer *result = NULL;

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
int CBufferReceiveServer::Clear (void)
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
void CBufferReceiveServer::Release (void)
{
   if (plock_ != NULL) plock_->Release();
}

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   F U N C I O N E S
// =============================================================================




