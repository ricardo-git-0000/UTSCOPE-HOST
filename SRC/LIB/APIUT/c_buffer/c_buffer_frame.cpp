// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#if defined(_MSC_VER)
   #include <vector>
#else
   #include <vector.h>
   #include <vcl.h>
#endif

using namespace std;
//using namespace System;
//using namespace System::IO;
//using namespace System::Security;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_buffer_frame.h"
#include "buffer_error_code.h"
#include "log.h"
#if !defined(_MSC_VER)
   #include "usc.h"
#endif
#include "ctimer.h"
#include "utils.h"
#include "eth_global.h"
#include "hwdsc.h"

//#include <stdlib.h>
//extern "C" void __asan_poison_memory_region(void*, size_t);

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CBufferFrame class Methods
// _____________________________________________________________________________
// =============================================================================
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
CBufferFrame::CBufferFrame(T_VCH_ConfigData* vch)
{
	plock_ = new CCriticalSection("CBufferFrame (Acquired Frame)");
	wr_ = NULL;
	rd_ = NULL;
	counter_ = 0;
	node_size_ = 0;
	vch_ = vch;
	dsp_ = new CBufferDSP(vch_);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferFrame::~CBufferFrame()
{
	if (dsp_ != NULL) delete dsp_;
	dsp_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferFrame::Clear(void)
{
	T_Frame* free_acq, * index_acq = rd_;

	if (plock_ != NULL && !plock_->Acquire(CS_TRY))
	{
		ELOG(charEBUF_Acquire, EBUF_Acquire); 
		return;
	}
	while (index_acq != NULL)
	{
		free_acq = index_acq;
		index_acq = index_acq->sig;
		if (free_acq->frame != NULL) delete free_acq->frame;
		counter_--;
	}
	wr_ = NULL;
	rd_ = NULL;
	counter_ = 0;
	node_size_ = 0;
	if (plock_ != NULL) plock_->Release();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::Add(CAcqData* acq_data)
{
	int i;
	T_Frame* node = NULL;
	unsigned short linked_alarm = 0;
	short int linked_start = 0;

	if (acq_data == NULL) return EBUF_NONE;
	if ((node = (T_Frame*)Malloc(sizeof(T_Frame))) == NULL)
	{
		ELOG(charEBUF_NoMemory, EBUF_NoMemory);
		return NULL;
	}

	dsp_->GetAScan(acq_data->data);
	for (i = 0; i < acq_data->sw_gate_peak.size(); i++)
	{
		dsp_->GetSWGate(acq_data->data,
			&acq_data->sw_gate_peak[i],
			i < acq_data->sw_gate_peak_pos.size() ? &acq_data->sw_gate_peak_pos[i] : NULL,
			i < acq_data->sw_gate_start.size() ? &acq_data->sw_gate_start[i] : NULL,
			i < acq_data->sw_gate_end.size() ? &acq_data->sw_gate_end[i] : NULL,
			i < acq_data->sw_gate_alarm.size() ? &acq_data->sw_gate_alarm[i] : NULL,
			i,
			linked_alarm == 0 ? 0 : linked_start);
		if (i == 0) linked_start = acq_data->sw_gate_alarm[i] == 0 ? 0 : acq_data->sw_gate_peak_pos[i];
	}

	if ((node->frame = new CAcqData(acq_data)) == NULL)
	{
		ELOG(charEBUF_NoMemory, EBUF_NoMemory);
		return NULL;
	}
	node->sig = NULL;

	if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
	if (wr_ == NULL)
	{
		wr_ = node;
		rd_ = node;
	}
	else
	{
		wr_->sig = node;
		wr_ = node;
	}
	counter_++;
	if (counter_ == 1)
	{
		node_size_ = sizeof(T_Frame);
		node_size_ += sizeof(node->frame);
		node_size_ += node->frame->Size();
	}
	if (plock_ != NULL) plock_->Release();
	return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
T_Frame* CBufferFrame::Get(int timeout_ms)
{
	T_Frame* result = NULL;
	CTimeout* timeout = NULL;

	if (timeout_ms > 0)
	{
		timeout = new CTimeout(timeout_ms, MILISECONDS);
		timeout->Start();
		while (rd_ == NULL && !timeout->Timeout());
		delete timeout;
	}

	if (rd_ != NULL)
	{
		if (plock_ != NULL && !plock_->Acquire(CS_WR)) return result;
		result = rd_;
		rd_ = rd_->sig;
		if (rd_ == NULL) wr_ = NULL;
		if (counter_ > 1) counter_--;
		else counter_ = 0;
		if (plock_ != NULL) plock_->Release();
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetAll(vector<T_Frame*>& data, int n_max_acq, int timeout_ms)
{
	vector<T_Frame*> result;
	CTimeout* timeout = NULL;
	T_Frame* rd;
	unsigned long i, counter = 0;

	data.clear();
	if (timeout_ms > 0)
	{
		timeout = new CTimeout(timeout_ms, MILISECONDS);
		timeout->Start();
		while (rd_ == NULL && !timeout->Timeout());
		delete timeout;
	}

	rd = rd_;
	counter = counter_;
	if (rd != NULL && counter > 0)
	{
		if (counter > (unsigned long)n_max_acq) counter = n_max_acq;
		for (i = 0; rd != NULL && i < counter; i++)
		{
			data.push_back(rd);
			rd = rd->sig;
		}

		if (plock_ != NULL && !plock_->Acquire(CS_WR)) return ELOG(charEBUF_Acquire, EBUF_Acquire);
		rd_ = rd;
		if (rd_ == NULL) wr_ = NULL;
		if (counter_ > counter) counter_-=counter;
		else counter_ = 0;
		if (plock_ != NULL) plock_->Release();
	}
	return counter;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferFrame::Print(FILE* f)
{
	unsigned long size_mem = 0;

	if (dsp_ != NULL) size_mem += dsp_->Print(f);
	return size_mem;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::UpdateConfig(void)
{
	if (dsp_ != NULL) dsp_->UpdateConfig();
	return EBUF_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_1(short int* data, unsigned long size_data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int timeout_ms)
{
	int result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;

	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if ((node = Get(timeout_ms)) != NULL)
	{
		if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
		n_cpy_data = (unsigned long)node->frame->data.size() > size_data ? size_data : (unsigned long)node->frame->data.size();
		if (n_cpy_data > 0)
		{
			if (data != NULL)
			{
				memcpy(data, &node->frame->data[0], n_cpy_data * sizeof(short int));
				result = (int)n_cpy_data;
			}
			if (counter != NULL) *counter = node->frame->acq_counter;
			if (time_stamp != NULL) *time_stamp = node->frame->time_stamp;
			if (status != NULL)
			{
				if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
				*status = node->frame->trigger_error;
			}
		}
		delete node->frame;
		free(node);
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_2(short int* data,
	unsigned long size_data,
	unsigned long* counter,
	unsigned long* time_stamp,
	short int* hw_gate_peak,
	short int* hw_gate_peak_pos,
	short int* hw_gate_alarm,
	short int* sw_gate_peak,
	short int* sw_gate_peak_pos,
	short int* sw_gate_alarm,
	unsigned short* status,
	int timeout_ms)
{
	int i, result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;

	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if ((node = Get(timeout_ms)) != NULL)
	{
		if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
		n_cpy_data = (unsigned long)node->frame->data.size() > size_data ? size_data : (unsigned long)node->frame->data.size();
		if (n_cpy_data > 0)
		{
			if (data != NULL)
			{
				memcpy(data, &node->frame->data[0], n_cpy_data * sizeof(short int));
				result = (int)n_cpy_data;
			}
			if (counter != NULL) *counter = node->frame->acq_counter;
			if (status != NULL)
			{
				if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
				*status = node->frame->trigger_error;
			}
			if (time_stamp != NULL) *time_stamp = node->frame->time_stamp;
			for (i = 0; i < node->frame->hw_gate_peak.size(); i++) hw_gate_peak[i] = node->frame->hw_gate_peak[i];
			for (i = 0; i < node->frame->hw_gate_peak_pos.size(); i++) hw_gate_peak_pos[i] = node->frame->hw_gate_peak_pos[i];
			hw_gate_alarm[0] = (node->frame->hw_gate_alarm & 0x1) == 0x1 ? 1 : 0;
			hw_gate_alarm[1] = (node->frame->hw_gate_alarm & 0x2) == 0x2 ? 1 : 0;
			hw_gate_alarm[2] = (node->frame->hw_gate_alarm & 0x4) == 0x4 ? 1 : 0;
			for (i = 0; i < node->frame->sw_gate_peak.size(); i++) sw_gate_peak[i] = node->frame->sw_gate_peak[i];
			for (i = 0; i < node->frame->sw_gate_peak_pos.size(); i++) sw_gate_peak_pos[i] = node->frame->sw_gate_peak_pos[i];
			for (i = 0; i < node->frame->sw_gate_alarm.size(); i++) sw_gate_alarm[i] = node->frame->sw_gate_alarm[i];
		}
		delete node->frame;
		free(node);
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_3(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned short* status, int n_max_acq, int timeout_ms)
{
	int i_acq, i_buf_data, result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;
	vector<T_Frame*> acquisitions;
		
	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if (GetAll(acquisitions, n_max_acq, timeout_ms) > 0)
	{
		for (i_acq = result = i_buf_data = 0; i_acq < acquisitions.size(); i_acq++)
		{
			if ((node = acquisitions[i_acq]) != NULL)
			{
				if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
				n_cpy_data = (unsigned long)node->frame->data.size();
				if (n_cpy_data > 0)
				{
					if (data != NULL)
					{
						//char* x = new char[16];
						//x[10] = 0;
						//__asan_poison_memory_region(x, 16);
						//int res = x[2 * 10];              // Boom!
						//delete[] x;

						//try
						//{
							sprintf(gb_exception_msg, "GetBuffer_3() writting 'data' parameter - i_acq: %d - offset: %d - size: %u x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
							//CopyMemory(data + i_buf_data, &node->frame->data[0], n_cpy_data * sizeof(short int));
							memcpy(data + i_buf_data, &node->frame->data[0], n_cpy_data * sizeof(short int));
							//result = memcpy_s(data + i_buf_data, n_cpy_data * sizeof(short int), &node->frame->data[0], n_cpy_data * sizeof(short int));
							//printf("memcpy_s: %d", result);
							//std::copy(&node->frame->data[0], &node->frame->data[0] + n_cpy_data, data + i_buf_data);
							//for (i = 0; i < n_cpy_data; i++) data[i_buf_data + i] = node->frame->data[i];
						//}
						//catch (...)
						//{
						//	sprintf(str_error, "GetBuffer_3() writting 'data' parameter - i_acq: %d - offset: %d - size: %u x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
						gb_exception_msg[0] = 0;
						i_buf_data += n_cpy_data;
					}
				}
				if (counter != NULL)
				{
					//try
					//{
						sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'counter' parameter - i_acq: %d", i_acq);
						memcpy(counter + i_acq, &node->frame->acq_counter, sizeof(unsigned long));
						//*(counter + i_acq) = node->frame->acq_counter;
						gb_exception_msg[0] = 0;
					//}
					//catch (...)
					//{
					//	sprintf(str_error, "Exception - GetBuffer_3() writting 'counter' parameter - i_acq: %d", i_acq);
					//	ELOG(str_error, EBUF_Exception);
					//	NEELOG();
					//	throw;
					//}
				}
				if (status != NULL)
				{
					if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
					sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'status' parameter - i_acq: %d", i_acq);
					memcpy(status + i_acq, &node->frame->trigger_error, sizeof(unsigned short));
					//*(status + i_acq) = node->frame->trigger_error;
					gb_exception_msg[0] = 0;
				}
				if (time_stamp != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'time_stamp' parameter - i_acq: %d", i_acq);
					memcpy(time_stamp + i_acq, &node->frame->time_stamp, sizeof(unsigned long));
					//*(time_stamp + i_acq) = node->frame->time_stamp;
					gb_exception_msg[0] = 0;
				}
				result++;
				delete node->frame;
				free(node);
			}
		}
		acquisitions.clear();
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_4(short int* data,
	unsigned long* counter,
	unsigned long* time_stamp,
	short int* hw_gate_peak,
	short int* hw_gate_peak_pos,
	short int* hw_gate_alarm,
	short int* sw_gate_peak,
	short int* sw_gate_peak_pos,
	short int* sw_gate_alarm,
	unsigned short* status,
	int n_max_acq,
	int timeout_ms)
{
	int i, i_acq, i_buf_data, n_data, result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;
	vector<T_Frame*> acquisitions;
	//char str_error[255];
	short int data_short;

	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if (GetAll(acquisitions, n_max_acq, timeout_ms) > 0)
	{
		for (i_acq = result = i_buf_data = 0; i_acq < acquisitions.size(); i_acq++)
		{
			if ((node = acquisitions[i_acq]) != NULL)
			{
				if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
				n_cpy_data = (unsigned long)node->frame->data.size();
				if (n_cpy_data > 0)
				{
					if (data != NULL)
					{
						//try
						//{
							sprintf(gb_exception_msg, "GetBuffer_4() writting 'data' parameter - i_acq: %d - offset: %d - size: %u x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
							memcpy(data + i_buf_data, &node->frame->data[0], n_cpy_data * sizeof(short int));
							gb_exception_msg[0] = 0;
						//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'data' parameter - i_acq: %d - offset: %d - size: %d x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
						i_buf_data += n_cpy_data;
					}
				}
				if (counter != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'counter' parameter - i_acq: %d", i_acq);
					memcpy(counter + i_acq, &node->frame->acq_counter, sizeof(unsigned long));
					//*(counter + i_acq) = node->frame->acq_counter;
					gb_exception_msg[0] = 0;
				}
				if (status != NULL) 
				{
					if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
					sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'status' parameter - i_acq: %d", i_acq);
					memcpy(status + i_acq, &node->frame->trigger_error, sizeof(unsigned short));
					//*(status + i_acq) = node->frame->trigger_error;
					gb_exception_msg[0] = 0;
				}
				if (time_stamp != NULL) 
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_3() writting 'time_stamp' parameter - i_acq: %d", i_acq);
					memcpy(time_stamp + i_acq, &node->frame->time_stamp, sizeof(unsigned long));
					//*(time_stamp + i_acq) = node->frame->time_stamp;
					gb_exception_msg[0] = 0;
				}
				if (hw_gate_peak != NULL)
				{
					n_data = (int)node->frame->hw_gate_peak.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_4() writting 'hw_gate_peak' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&hw_gate_peak[i_acq * n_data + i], &node->frame->hw_gate_peak[i], sizeof(short int));
						//hw_gate_peak[i_acq * n_data + i] = node->frame->hw_gate_peak[i];
						gb_exception_msg[0] = 0;

						//try
						//{
							//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'hw_gate_peak' parameter - gate: %d - i_acq: %d - n_gates: %d", i, i_acq, n_data);
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
					}
				}
				if (hw_gate_peak_pos != NULL)
				{
					n_data = (int)node->frame->hw_gate_peak_pos.size();
					for (i = 0; i < n_data; i++)
					{
						//try
						//{
						sprintf(gb_exception_msg, "GetBuffer_4() writting 'hw_gate_peak_pos' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&hw_gate_peak_pos[i_acq * n_data + i], &node->frame->hw_gate_peak_pos[i], sizeof(short int));
						//hw_gate_peak_pos[i_acq * n_data + i] = node->frame->hw_gate_peak_pos[i];
						gb_exception_msg[0] = 0;
							//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'hw_gate_peak_pos' parameter - gate: %d - i_acq: %d - n_gates: %d", i, i_acq, n_data);
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
					}
				}
				if (hw_gate_alarm != NULL)
				{
					//try
					//{
					sprintf(gb_exception_msg, "GetBuffer_4() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 0", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x1) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data], &data_short, sizeof(short int));
					//hw_gate_alarm[i_acq * n_data + 0] = (node->frame->hw_gate_alarm & 0x1) == 0x1 ? 1 : 0;
					gb_exception_msg[0] = 0;
						//}
					//catch (...)
					//{
					//	sprintf(str_error, "Exception - GetBuffer_4() writting 'hw_gate_alarm' parameter - gate: 0 - i_acq: %d - n_gates: 3", i_acq);
					//	ELOG(str_error, EBUF_Exception);
					//	NEELOG();
					//	throw;
					//}
					//try
					//{
					sprintf(gb_exception_msg, "GetBuffer_4() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 1", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x2) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data + 1], &data_short, sizeof(short int));
					//hw_gate_alarm[i_acq * n_data + 1] = (node->frame->hw_gate_alarm & 0x2) == 0x2 ? 1 : 0;
					gb_exception_msg[0] = 0;
						//}
					//catch (...)
					//{
					//	sprintf(str_error, "Exception - GetBuffer_4() writting 'hw_gate_alarm' parameter - gate: 1 - i_acq: %d - n_gates: 3", i_acq);
					//	ELOG(str_error, EBUF_Exception);
					//	NEELOG();
					//	throw;
					//}
					//try
					//{
					sprintf(gb_exception_msg, "GetBuffer_4() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 2", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x4) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data + 2], &data_short, sizeof(short int));
					//hw_gate_alarm[i_acq * n_data + 2] = (node->frame->hw_gate_alarm & 0x4) == 0x4 ? 1 : 0;
					gb_exception_msg[0] = 0;
						//}
					//catch (...)
					//{
					//	sprintf(str_error, "Exception - GetBuffer_4() writting 'hw_gate_alarm' parameter - gate: 2 - i_acq: %d - n_gates: 3", i_acq);
					//	ELOG(str_error, EBUF_Exception);
					//	NEELOG();
					//	throw;
					//}
				}
				if (sw_gate_peak != NULL)
				{
					n_data = (int)node->frame->sw_gate_peak.size();
					for (i = 0; i < n_data; i++)
					{
						//try
						//{
						sprintf(gb_exception_msg, "GetBuffer_4() writting 'sw_gate_peak' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_peak[i_acq * n_data + i], &node->frame->sw_gate_peak[i], sizeof(short int));
						//sw_gate_peak[i_acq * n_data + i] = node->frame->sw_gate_peak[i];
						gb_exception_msg[0] = 0;
							//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'sw_gate_peak' parameter - gate: %d - i_acq: %d - n_gates: %d", i, i_acq, n_data);
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
					}
				}
				if (sw_gate_peak_pos != NULL)
				{
					n_data = (int)node->frame->sw_gate_peak_pos.size();
					for (i = 0; i < n_data; i++)
					{
						//try
						//{
						sprintf(gb_exception_msg, "GetBuffer_4() writting 'sw_gate_peak_pos' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_peak_pos[i_acq * n_data + i], &node->frame->sw_gate_peak_pos[i], sizeof(short int));
						//sw_gate_peak_pos[i_acq * n_data + i] = node->frame->sw_gate_peak_pos[i];
						gb_exception_msg[0] = 0;
							//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'sw_gate_peak_pos' parameter - gate: %d - i_acq: %d - n_gates: %d", i, i_acq, n_data);
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
					}
				}
				if (sw_gate_alarm != NULL)
				{
					n_data =(int)node->frame->sw_gate_alarm.size();
					for (i = 0; i < n_data; i++)
					{
						//try
						//{
						sprintf(gb_exception_msg, "GetBuffer_4() writting 'sw_gate_alarm' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_alarm[i_acq * n_data + i], &node->frame->sw_gate_alarm[i], sizeof(short int));
						//sw_gate_alarm[i_acq * n_data + i] = node->frame->sw_gate_alarm[i];
						gb_exception_msg[0] = 0;
							//}
						//catch (...)
						//{
						//	sprintf(str_error, "Exception - GetBuffer_4() writting 'sw_gate_alarm' parameter - gate: %d - i_acq: %d - n_gates: %d", i, i_acq, n_data);
						//	ELOG(str_error, EBUF_Exception);
						//	NEELOG();
						//	throw;
						//}
					}
				}
				result++;
				delete node->frame;
				free(node);
			}
		}
		acquisitions.clear();
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_5(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, unsigned short* status, int n_max_acq, int timeout_ms)
{
	int i_acq, i_buf_data, result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;
	vector<T_Frame*> acquisitions;

	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if (GetAll(acquisitions, n_max_acq, timeout_ms) > 0)
	{
		for (i_acq = result = i_buf_data = 0; i_acq < acquisitions.size(); i_acq++)
		{
			if ((node = acquisitions[i_acq]) != NULL)
			{
				if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
				n_cpy_data = (unsigned long)node->frame->data.size();
				if (n_cpy_data > 0)
				{
					if (data != NULL)
					{
						sprintf(gb_exception_msg, "GetBuffer_5() writting 'data' parameter - i_acq: %d - offset: %d - size: %u x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
						memcpy(data + i_buf_data, &node->frame->data[0], n_cpy_data * sizeof(short int));
						gb_exception_msg[0] = 0;
						i_buf_data += n_cpy_data;
					}
				}
				if (counter != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_5() writting 'counter' parameter - i_acq: %d", i_acq);
					memcpy(counter + i_acq, &node->frame->acq_counter, sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (status != NULL)
				{
					if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
					sprintf(gb_exception_msg, "Exception - GetBuffer_5() writting 'status' parameter - i_acq: %d", i_acq);
					memcpy(status + i_acq, &node->frame->trigger_error, sizeof(unsigned short));
					gb_exception_msg[0] = 0;
				}
				if (time_stamp != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_5() writting 'time_stamp' parameter - i_acq: %d", i_acq);
					memcpy(time_stamp + i_acq, &node->frame->time_stamp, sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (encoder_index_1 != NULL && node->frame->encoder_index.size() > 0)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_5() writting 'encoder_index_1' parameter - i_acq: %d", i_acq);
					memcpy(encoder_index_1 + i_acq, &node->frame->encoder_index[0], sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (encoder_index_2 != NULL && node->frame->encoder_index.size() > 1)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_5() writting 'encoder_index_2' parameter - i_acq: %d", i_acq);
					memcpy(encoder_index_2 + i_acq, &node->frame->encoder_index[1], sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				result++;
				delete node->frame;
				free(node);
			}
		}
		acquisitions.clear();
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferFrame::GetBuffer_6(short int* data, unsigned long* counter, unsigned long* time_stamp, unsigned long* encoder_index_1, unsigned long* encoder_index_2, short int* hw_gate_peak, short int* hw_gate_peak_pos, short int* hw_gate_alarm, short int* sw_gate_peak, short int* sw_gate_peak_pos, short int* sw_gate_alarm, unsigned short* status, int n_max_acq, int timeout_ms)
{
	int i, i_acq, i_buf_data, n_data, result = EBUF_NONE;
	unsigned long n_cpy_data;
	T_Frame* node = NULL;
	vector<T_Frame*> acquisitions;
	short int data_short;

	if (counter != NULL) *counter = 0;
	if (status != NULL) *status = 0;
	if (time_stamp != NULL) *time_stamp = 0;
	if (GetAll(acquisitions, n_max_acq, timeout_ms) > 0)
	{
		for (i_acq = result = i_buf_data = 0; i_acq < acquisitions.size(); i_acq++)
		{
			if ((node = acquisitions[i_acq]) != NULL)
			{
				if (node->frame == NULL) return ELOG(charEBUF_PtrAccess_NULL, EBUF_PtrAccess_NULL);
				n_cpy_data = (unsigned long)node->frame->data.size();
				if (n_cpy_data > 0)
				{
					if (data != NULL)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'data' parameter - i_acq: %d - offset: %d - size: %u x %d Bytes", i_acq, i_buf_data, n_cpy_data, (int)sizeof(short int));
						memcpy(data + i_buf_data, &node->frame->data[0], n_cpy_data * sizeof(short int));
						gb_exception_msg[0] = 0;
						i_buf_data += n_cpy_data;
					}
				}
				if (counter != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_6() writting 'counter' parameter - i_acq: %d", i_acq);
					memcpy(counter + i_acq, &node->frame->acq_counter, sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (status != NULL)
				{
					if (gb_no_hw == 0 && DSC_GetHWVersionRegister() < 0x0110) node->frame->trigger_error = node->frame->trigger_error & (0x4);
					sprintf(gb_exception_msg, "Exception - GetBuffer_6() writting 'status' parameter - i_acq: %d", i_acq);
					memcpy(status + i_acq, &node->frame->trigger_error, sizeof(unsigned short));
					gb_exception_msg[0] = 0;
				}
				if (time_stamp != NULL)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_6() writting 'time_stamp' parameter - i_acq: %d", i_acq);
					memcpy(time_stamp + i_acq, &node->frame->time_stamp, sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (encoder_index_1 != NULL && node->frame->encoder_index.size() > 0)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_6() writting 'encoder_index_1' parameter - i_acq: %d", i_acq);
					memcpy(encoder_index_1 + i_acq, &node->frame->encoder_index[0], sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (encoder_index_2 != NULL && node->frame->encoder_index.size() > 1)
				{
					sprintf(gb_exception_msg, "Exception - GetBuffer_6() writting 'encoder_index_2' parameter - i_acq: %d", i_acq);
					memcpy(encoder_index_2 + i_acq, &node->frame->encoder_index[1], sizeof(unsigned long));
					gb_exception_msg[0] = 0;
				}
				if (hw_gate_peak != NULL)
				{
					n_data = (int)node->frame->hw_gate_peak.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'hw_gate_peak' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&hw_gate_peak[i_acq * n_data + i], &node->frame->hw_gate_peak[i], sizeof(short int));
						gb_exception_msg[0] = 0;
					}
				}
				if (hw_gate_peak_pos != NULL)
				{
					n_data = (int)node->frame->hw_gate_peak_pos.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'hw_gate_peak_pos' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&hw_gate_peak_pos[i_acq * n_data + i], &node->frame->hw_gate_peak_pos[i], sizeof(short int));
						gb_exception_msg[0] = 0;
					}
				}
				if (hw_gate_alarm != NULL)
				{
					sprintf(gb_exception_msg, "GetBuffer_6() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 0", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x1) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data], &data_short, sizeof(short int));
					gb_exception_msg[0] = 0;
					sprintf(gb_exception_msg, "GetBuffer_6() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 1", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x2) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data + 1], &data_short, sizeof(short int));
					gb_exception_msg[0] = 0;
					sprintf(gb_exception_msg, "GetBuffer_6() writting 'hw_gate_alarm' parameter - i_acq: %d - gate: 2", i_acq);
					data_short = (node->frame->hw_gate_alarm & 0x4) == 0x1 ? 1 : 0;
					memcpy(&hw_gate_alarm[i_acq * n_data + 2], &data_short, sizeof(short int));
					gb_exception_msg[0] = 0;
				}
				if (sw_gate_peak != NULL)
				{
					n_data = (int)node->frame->sw_gate_peak.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'sw_gate_peak' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_peak[i_acq * n_data + i], &node->frame->sw_gate_peak[i], sizeof(short int));
						gb_exception_msg[0] = 0;
					}
				}
				if (sw_gate_peak_pos != NULL)
				{
					n_data = (int)node->frame->sw_gate_peak_pos.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'sw_gate_peak_pos' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_peak_pos[i_acq * n_data + i], &node->frame->sw_gate_peak_pos[i], sizeof(short int));
						gb_exception_msg[0] = 0;
					}
				}
				if (sw_gate_alarm != NULL)
				{
					n_data = (int)node->frame->sw_gate_alarm.size();
					for (i = 0; i < n_data; i++)
					{
						sprintf(gb_exception_msg, "GetBuffer_6() writting 'sw_gate_alarm' parameter - i_acq: %d - gate: %d", i_acq, i);
						memcpy(&sw_gate_alarm[i_acq * n_data + i], &node->frame->sw_gate_alarm[i], sizeof(short int));
						gb_exception_msg[0] = 0;
					}
				}
				result++;
				delete node->frame;
				free(node);
			}
		}
		acquisitions.clear();
	}
	return result;
}
