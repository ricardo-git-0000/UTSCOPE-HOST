// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "log.h"
#include "utils.h"
#include "ut_error_code.h"
#include "hwdsc_config.h"
#include "c_buffer_hw.h"
#include "ut_config.h"
#include "hwdsc_reg.h"
#include "hwdsc.h"
#if !defined(_MSC_VER)
   #include "uscreg.h"
#endif
#include "ut_reg.h"
#include "CFG_HW.h"
#include "eth_global.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

//El vector en el que meto cada trama, y que luego pasará a formar parte del vector.
vector<short int> vresult_buf;
unsigned long gb_last_acq_counter;
unsigned long gb_last_trg_counter;

// _____________________________________________________________________________
// ------ CBufferHW class Methods
// _____________________________________________________________________________
// =============================================================================
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferHW::DelBufferImg (TImg *img)
{
TImg *free_img, *index_img = img;

   while (index_img != NULL)
   {
	   free_img = index_img;
      index_img = index_img->sig;
      if (free_img->data != NULL) free(free_img->data);
	   free(free_img);
	  imgbuf_num_--;
   }
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TImg *CBufferHW::CreateImg (int channel_size_alignment)
{
TImg *result = NULL;

	if ((result = (TImg*)Malloc(sizeof(TImg))) == NULL)
	{
		ELOG(charEUT_NO_MEM,EUT_NO_MEM);
		return NULL;
	}
	if ((result->data = (short int*)Malloc(sizeof(short int) * channel_size_alignment)) == NULL)
	{
		ELOG(charEUT_NO_MEM,EUT_NO_MEM);
		return NULL;
	}
	result->size = channel_size_alignment;
	result->sig = NULL;

	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::AddImg (TImg *img_new)
{
unsigned long imgbuf_size, imgbuf_num;

   if (img_new == NULL) return EUT_NONE;
   if (gb_buffer_hw->CheckAcquisitionData(img_new->data, img_new->size))
   {
	   if (plock_img_ != NULL && !plock_img_->Acquire(CS_WR))
		  return ELOG(charEUT_Acquire,EUT_Acquire);
		if (wr_img == NULL)
		{
			wr_img = img_new;
			rd_img = img_new;
		}
		else
		{
			wr_img->sig = img_new;
			wr_img = img_new;
		}
		imgbuf_num_++;
		imgbuf_size_ += img_new->size;
	   imgbuf_size = imgbuf_size_;
	   imgbuf_num = imgbuf_num_;
	   if (plock_img_ != NULL) plock_img_->Release();

		//if (log_acq_counter_ && flog_acq_counter_ != NULL)
	 //     fprintf(flog_acq_counter_,"%d ",(unsigned short)img_new->data[3]);
	   if (log_acq_number_ && flog_acq_number_ != NULL)
		  fprintf(flog_acq_number_,"%d ",imgbuf_num);
	   if (log_acq_size_ && flog_acq_size_ != NULL)
		  fprintf(flog_acq_size_,"%d ",imgbuf_size);
   }
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TImg *CBufferHW::GetImg (void)
{
TImg *result = NULL;

	if (rd_img != NULL)
	{
		result = rd_img;
		rd_img = rd_img->sig;
		if (rd_img == NULL) wr_img = NULL;
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferHW::Print(FILE *f)
{
unsigned long size;
int i;

   if (f == NULL) return 0;

   size = acqbuf_capacity_ + imgbuf_num_ * imgbuf_size_ * sizeof(short int);
   fprintf(f,"\n\n---> 'HW Acquisition Buffer'");
   if (acqbuf_capacity_ > 1048576)
      fprintf(f,"\n   Size:                        %.2f MBytes", (float)size/1048576.);
   else if (acqbuf_capacity_ > 1024)
      fprintf(f,"\n   Size:                        %.2f KBytes", (float)size/1024.);
   else
      fprintf(f,"\n   Size:                        %lu Bytes", size);

   fprintf(f,"\n   Acquisition Size:            %lu Bytes", image_size_);
   for (i=0; i<offset_alignment_.size(); i++)
      fprintf(f,"\n   Offset Alignment (Ch %d):     %lu", i, offset_alignment_[i]);
   fprintf(f,"\n   Acquisition Size Alignment:  %lu", image_size_alignment_);
   fprintf(f,"\n   Acquisitin Images:           %lu", imgbuf_num_);
   fprintf(f,"\n   Acquisitin Images size:      %lu samples", imgbuf_size_);
   return size;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferHW::CBufferHW (unsigned long size)
{
unsigned short version;

   if (gb_hw_type == HW_TYPE_ULTRASCOPE)
   {
#if defined(_MSC_VER)
      ELOG(charEUT_InvalidHardware, EUT_InvalidHardware);
      SIZE_HEADER = DSC_SIZE_HEADER_v010B;
      //SIZE_HEADER = USC_SIZE_HEADER;
#else
      SIZE_HEADER = USC_SIZE_HEADER;
#endif
   }
   else
   {
      SIZE_HEADER = DSC_SIZE_HEADER_v010B;
      if (gb_no_hw == 0)
      {
         version = DSC_GetHWVersionRegister();
         if (version < 0x010B || version == 0x0B0A)
            SIZE_HEADER = DSC_SIZE_HEADER;
      }
   }

	if ((buffer = (short *)Malloc(sizeof(short)*(size * 2))) == NULL)
	{
		ELOG(charEUT_NO_MEM,EUT_NO_MEM);
		exit(1);
	}

	plock = new CCriticalSection("CBuffer_HW (lock)");
   plock_img_ = new CCriticalSection("CBuffer_HW (img)");
	wr_img = NULL;
	rd_img = NULL;
	acqbuf_capacity_ = size;
	image_size_ = 0;
   image_size_alignment_ = 0;
//   offset_alignment = 0;
	Clear_AcquisitionBuffer();

   log_circular_buffer_ = false;
   log_acq_counter_ = false;
//   log_acq_encoder_ = false;
   log_acq_size_ = false;
   log_acq_number_ = false;
   flog_circular_buffer_ = NULL;
	flog_acq_counter_ = NULL;
	flog_acq_counter_0_ = NULL;
	flog_acq_counter_1_ = NULL;
	flog_acq_size_ = NULL;
   flog_acq_number_ = NULL;
   logname_circular_buffer_ = "LogHWCircularBuffer.txt";
   logname_acq_counter_ = "LogAcqBufferCounter.txt";
   logname_acq_counter_0_ = "LogAcqBufferCounter_0.txt";
   logname_acq_counter_1_ = "LogAcqBufferCounter_1.txt";
   logname_acq_size_ = "LogAcqBufferSize.txt";
   logname_acq_number_ = "LogAcqBufferNumber.txt";
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferHW::DBG_FileOpen(void)
{
	DBG_FileClose();
   if (log_circular_buffer_)
      flog_circular_buffer_ = fopen(logname_circular_buffer_.c_str(),"w");
   if (log_acq_counter_)
   {
      flog_acq_counter_ = fopen(logname_acq_counter_.c_str(),"w");
      flog_acq_counter_0_ = fopen(logname_acq_counter_0_.c_str(),"w");
      flog_acq_counter_1_ = fopen(logname_acq_counter_1_.c_str(),"w");
   }
   if (log_acq_size_)
      flog_acq_size_ = fopen(logname_acq_size_.c_str(),"w");
   if (log_acq_number_)
      flog_acq_number_ = fopen(logname_acq_number_.c_str(),"w");
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferHW::DBG_FileClose(void)
{
	if (flog_circular_buffer_ != NULL) fclose(flog_circular_buffer_);
	if (flog_acq_counter_ != NULL) fclose(flog_acq_counter_);
	if (flog_acq_counter_0_ != NULL) fclose(flog_acq_counter_0_);
	if (flog_acq_counter_1_ != NULL) fclose(flog_acq_counter_1_);
	if (flog_acq_size_ != NULL) fclose(flog_acq_size_);
	if (flog_acq_number_ != NULL) fclose(flog_acq_number_);
   flog_circular_buffer_ = NULL;
	flog_acq_counter_ = NULL;
	flog_acq_counter_0_ = NULL;
	flog_acq_counter_1_ = NULL;
	flog_acq_size_ = NULL;
	flog_acq_number_ = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CBufferHW::~CBufferHW (void)
{
	Clear_AcquisitionBuffer();
	if (buffer != NULL)
	{
		free(buffer);
		buffer = NULL;
	}
	if (plock != NULL)
	{
		delete plock;
		plock = NULL;
	}
	if (plock_img_ != NULL)
	{
		delete plock_img_;
		plock_img_ = NULL;
	}
   DBG_FileClose();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::Clear_HWBuffer (void)
{
//   if (plock != NULL && !plock->Acquire(CS_WR)) return ELOG(charEUT_Acquire,EUT_Acquire);
	wr_ = rd_ = acqbuf_size_ = 0;
//	plock->Release();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::Clear_AcquisitionBuffer (void)
{
   if (plock_img_ != NULL && !plock_img_->Acquire(CS_WR)) return ELOG(charEUT_Acquire,EUT_Acquire);
   Clear_HWBuffer();
	if (rd_img != NULL) DelBufferImg(rd_img);
	imgbuf_num_ = imgbuf_size_ = 0;
	wr_img = NULL;
	rd_img = NULL;
	if (plock_img_ != NULL) plock_img_->Release();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferHW::NumDatos (void)  {return imgbuf_size_;}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::Add (short *data, unsigned int ndat)
{
unsigned int blq1, blq2;
unsigned long acqbuf_size;
CTimeout *timeout = NULL;

	if (data != NULL && ndat > 0)
	{
//	  if (plock != NULL && !plock->Acquire(CS_TRY)) return ELOG(charEUT_Acquire,EUT_Acquire);
	  if (plock != NULL)
	  {
		 timeout = new CTimeout (3000, MILISECONDS);
		 timeout->Start();
		 while (!plock->Acquire(CS_TRY) && !timeout->Timeout());
		 delete timeout;
		  if (!plock->Acquire(CS_TRY))
			return ELOG(charEUT_Acquire,EUT_Acquire);
	  }
	  if (acqbuf_size_ + ndat > acqbuf_capacity_)
         ReadSwap_AllBuffer();
//		if (acqbuf_size_ + ndat > acqbuf_capacity_)
//		{
//         if (acqbuf_size + ndat > acqbuf_capacity_)
//         {
//            Clear_HWBuffer();
//         	if (plock != NULL) plock->Release();
//   			return ELOG(charEUT_BUFFER_OVERFLOW,EUT_BUFFER_OVERFLOW);
//         }
//		}
//		else
//		{
	  if (wr_ >= rd_)
      {
         if (wr_ + ndat >= acqbuf_capacity_)
         {
            blq1 = acqbuf_capacity_ - wr_;
            memcpy(&buffer[wr_], data, blq1*sizeof(short int));
            wr_ = 0;
			blq2 = ndat - blq1;
            if (rd_ < blq2)
            {
			   Clear_HWBuffer();
			   if (plock != NULL) plock->Release();
               return ELOG(charEUT_BUFFER_OVERFLOW,EUT_BUFFER_OVERFLOW);
            }
            else
            {
               memcpy(&buffer[wr_], data+blq1, sizeof(short int)*blq2);
               wr_+=blq2;
            }
         }
         else
         {
			memcpy(&buffer[wr_], data, sizeof(short int)*ndat);
            wr_+=ndat;
         }
      }
	  else
      {
         if (rd_ - wr_ < ndat)
         {
            Clear_HWBuffer();
			if (plock != NULL) plock->Release();
			return ELOG(charEUT_BUFFER_OVERFLOW,EUT_BUFFER_OVERFLOW);
         }
         else
         {
            memcpy(&buffer[wr_], data, ndat*2);
            wr_+=ndat;
         }
	  }
      acqbuf_size_ += ndat;
      acqbuf_size = acqbuf_size_;
//      if (acqbuf_size > acqbuf_capacity_)
//      {
//         Clear_HWBuffer();
//         if (plock != NULL) plock->Release();
//         return ELOG(charEUT_BUFFER_OVERFLOW,EUT_BUFFER_OVERFLOW);
//      }
//   	}
//		ReadSwap();
      if (plock != NULL) plock->Release();
	}

	if (log_circular_buffer_ && flog_circular_buffer_ != NULL)
      fprintf(flog_circular_buffer_,"%d ",acqbuf_size);

//   while (ReadSwap() == 1);
//   ReadSwap();
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::Read (vector<short int> &data)
{
TImg *ptr = NULL;
unsigned long imgbuf_size, imgbuf_num;

   data.clear();
   try
   {
   if (plock != NULL && !plock->Acquire(CS_RD))
	return EUT_NONE;//ELOG(charEUT_Acquire,EUT_Acquire);
   if (plock_img_ != NULL && !plock_img_->Acquire(CS_RD))
	return EUT_NONE;//ELOG(charEUT_Acquire,EUT_Acquire);
	if ((ptr = GetImg()) != NULL && ptr->size > 0)
	{
//      if (plock_img_ != NULL && !plock_img_->Acquire(CS_RD)) return ELOG(charEUT_Acquire,EUT_Acquire);
		data.assign(&ptr->data[0],&ptr->data[ptr->size]);
		imgbuf_size_ -= ptr->size;
		imgbuf_num_--;
   if (plock != NULL) plock->Release();
   if (plock_img_ != NULL) plock_img_->Release();

      imgbuf_size = imgbuf_size_;
	  imgbuf_num = imgbuf_num_;
//      if (plock_img_ != NULL) plock_img_->Release();
		free(ptr->data);
		free(ptr);
		if (log_acq_number_ && flog_acq_number_ != NULL)
		 fprintf(flog_acq_number_,"%d ",imgbuf_num);
		if (log_acq_size_ && flog_acq_size_ != NULL)
		 fprintf(flog_acq_size_,"%d ",imgbuf_size);

//		 FILE* dbg = fopen("debug_img_num_read.txt", "at");
//		 if (dbg != NULL)
//		 {
//			fprintf(dbg, "\r\nRead Imge(%d) -> %d", 1, imgbuf_num_);
//			fclose(dbg);
//		 }

	}
	}
	__finally
	{
   if (plock != NULL) plock->Release();
   if (plock_img_ != NULL) plock_img_->Release();

	}

	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::ReadSwap (void)
{
unsigned int blq1, blq2;
int trm_ch, result = 0;
TImg *img_new = NULL;

//	if (acqbuf_size_ >= image_size_alignment_)
try
{
	if (acqbuf_size_ > 0)
	{
	  if (plock != NULL && !plock->Acquire(CS_NonBlocking))
		return 0;
	  if (plock_img_ != NULL && !plock_img_->Acquire(CS_NonBlocking))
		return 0;
		if ((uint16)buffer[rd_] != (uint16)TRM_HEADER)
		{
		 Clear_HWBuffer();
			return ELOG(charEUT_BUFFER_NO_HEADER,EUT_BUFFER_NO_HEADER);
		}

	trm_ch = ((buffer[rd_+2] & 0x1F00) >> 8);
	  if (trm_ch < channel_size_alignment_.size() && acqbuf_size_ >= channel_size_alignment_[trm_ch])
	  {
		 if ((img_new = CreateImg(channel_size_alignment_[trm_ch])) == NULL) return ELOG(charEUT_NO_MEM,EUT_NO_MEM);

		 if (rd_ + channel_size_alignment_[trm_ch] >= acqbuf_capacity_)
		 {
			blq1 = acqbuf_capacity_ - rd_;
			memcpy(img_new->data, &buffer[rd_],sizeof(short int)*blq1);

			rd_ = 0;
			blq2 = channel_size_alignment_[trm_ch] - blq1;
			memcpy(img_new->data+blq1, &buffer[rd_], sizeof(short int)*blq2);
			rd_ += blq2;// + offset_alignment;
		 }
		 else
		 {
			memcpy(img_new->data,&buffer[rd_], sizeof(short int) * channel_size_alignment_[trm_ch]);
			rd_ += channel_size_alignment_[trm_ch];
		 }

		 acqbuf_size_ -= channel_size_alignment_[trm_ch];
		 if (plock != NULL) plock->Release();
		 if ((result = AddImg(img_new)) < 0)
		 {
			plock->Release();
			DelBufferImg(img_new);
			return RLOG(result);
		 }
		 result = 1;

		 if (log_circular_buffer_ && flog_circular_buffer_ != NULL)
			fprintf(flog_circular_buffer_,"%d ",acqbuf_size_);
	  }
	}
	}
	__finally
	{
			if (plock != NULL) plock->Release();
			if (plock_img_ != NULL) plock_img_->Release();

	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::ReadSwap_AllBuffer (void)
{
unsigned int blq1, blq2;
int trm_ch, result = EUT_NONE;
TImg *img_new = NULL;
unsigned long acqbuf_size;


//	unsigned long kk = 0;
//	while (acqbuf_size_ >= image_size_alignment_)
	  try
	  {
	  if (plock != NULL && !plock->Acquire(CS_NonBlocking))
		return 0;
	  if (plock_img_ != NULL && !plock_img_->Acquire(CS_WR))
		return 0;
	while (acqbuf_size_ > 0)
	{

		if ((uint16)buffer[rd_] != (uint16)TRM_HEADER)
		{
		 Clear_HWBuffer();
			return ELOG(charEUT_BUFFER_NO_HEADER,EUT_BUFFER_NO_HEADER);
		}

	trm_ch = ((buffer[rd_+2] & 0x1F00) >> 8);
	  if (trm_ch < channel_size_alignment_.size() && acqbuf_size_ >= channel_size_alignment_[trm_ch])
	  {
		 if ((img_new = CreateImg(channel_size_alignment_[trm_ch])) == NULL)
			return ELOG(charEUT_NO_MEM,EUT_NO_MEM);

		 if (rd_ + channel_size_alignment_[trm_ch] >= acqbuf_capacity_)
		 {
			blq1 = acqbuf_capacity_ - rd_;
			if (rd_ < wr_)
			{
			   Clear_HWBuffer();
			   return ELOG(charEUT_BUFFER_UNDERFLOW,EUT_BUFFER_UNDERFLOW);
			}
			memcpy(img_new->data, &buffer[rd_],sizeof(short int)*blq1);

			rd_ = 0;
			blq2 = channel_size_alignment_[trm_ch] - blq1;
			if (wr_ < rd_ + blq2)
			{
			   Clear_HWBuffer();
			   return ELOG(charEUT_BUFFER_UNDERFLOW,EUT_BUFFER_UNDERFLOW);
			}
			memcpy(img_new->data+blq1, &buffer[rd_], sizeof(short int)*blq2);
			rd_ += blq2;
		 }
		 else
		 {
			memcpy(img_new->data,&buffer[rd_], sizeof(short int) * channel_size_alignment_[trm_ch]);
			rd_ += channel_size_alignment_[trm_ch];
		 }
		 acqbuf_size_ -= channel_size_alignment_[trm_ch];
		 acqbuf_size = acqbuf_size_;
		 if ((result = AddImg(img_new)) < 0)
			return RLOG(result);
	  }
	  if (log_circular_buffer_ && flog_circular_buffer_ != NULL)
		 fprintf(flog_circular_buffer_,"%d ",acqbuf_size);
//	  kk++;
   }
//   if (kk > 0)
//   {
//		 FILE* dbg = fopen("debug_img_num.txt", "at");
//		 if (dbg != NULL)
//		 {
//			fprintf(dbg, "\r\nAdd Imge(%d) -> %d", kk, imgbuf_num_);
//			fclose(dbg);
//		 }
//   }
	  }
	  __finally
	  {
		if (plock != NULL) plock->Release();
		if (plock_img_ != NULL) plock_img_->Release();
	  }
	return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//short int CBufferHW::SamplesNumber (void)
//{
//short int result = 0;
//
//	if (rd_img != NULL)
//		if (rd_img->data != NULL)
//			result = rd_img->data[TRM_POS_NMU];
//	return result;
//}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//bool CBufferHW::ImageComplete (void)
//{
//short int result = 0;
//
//	if (rd_img != NULL)
//		if (rd_img->data != NULL)
//			result = rd_img->data[image_size_-1];
//
//	if (result == (short int) 0xC0C0) return true;
//	else return false;
//}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CBufferHW::ImageSize (unsigned long data)
{
unsigned long offset_alignment;

	if (image_size_ != data)
	{
		image_size_ = data;
      if (gb_hw_type == HW_TYPE_DIFRASCOPE)
         offset_alignment = (image_size_ % 8) ? (image_size_ / 8 + 1) * 8 - image_size_ : 0;
      else offset_alignment = 0;
      image_size_alignment_ = image_size_ + offset_alignment;
		Clear_AcquisitionBuffer();
	}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long CBufferHW::ImageSize (void)
{
	return image_size_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::DecoDataBuffer (int *ch)
{
unsigned short version;

   if (ch != NULL) *ch = -1;
   if (gb_no_hw) return DecoDataBuffer_v010B(ch);
   version = DSC_GetHWVersionRegister();
   if (version >= 0x0106 && version < 0x010B || version == 0xB0A)
	  return DecoDataBuffer_v0106(ch);
   if (version >= 0x010B && version < 0x0111)
	  return DecoDataBuffer_v010B(ch);
   if (version >= 0x0111)
       return DecoDataBuffer_v0111(ch);
   else
	  return DecoDataBuffer_v0105(ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::DecoDataBuffer_v0111 (int *ch)
{
int result;
uint16 j, ibuf=0, trm_f_redu, trm_ch, trm_n_samples, n_samples, size_data, gate_start;
int32 data_low, data_high, idx_max;
int acq_mode;
bool gate_alarm;
short int gate_threshold;
T_EncoderScan encoder_scan;

   if ((result = Read(vresult_buf)) < 0) return RLOG(result);

   size_data = (uint16)vresult_buf.size();
   if (size_data == 0) return 0;

   	// 1. HEADER
      if (ibuf >= size_data)
      	return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_HEADER)
      {
         ELOG(charEUT_TRAMA, EUT_TRAMA);
         return 0;
      }
      ibuf++;

   	// 2. Numero de muestras programadas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
   	trm_n_samples = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 3. CTRL
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

      // Canal
   	trm_ch = ((vresult_buf[ibuf] & 0x1F00) >> 8);
      if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

   	// Factor de reduccion
   	trm_f_redu = vresult_buf[ibuf] & 0xFF;
      if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu+1.) + (float)0.5) * 2;
      else n_samples = trm_n_samples;
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->control = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 4. Palabra de error de disparo
      if (ibuf >= size_data)
		 return ELOG(charEUT_TRAMA,EUT_TRAMA);
	  gb_virtual_channel[trm_ch]->acq_data->trigger_error = (uint16)vresult_buf[ibuf];
	  ibuf++;

      // 5. A-Scan
      if (ibuf + n_samples >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->data.size())
         gb_virtual_channel[trm_ch]->acq_data->data.resize(n_samples);

      if (gb_max_ad_value_enabled)
      {
         short int max = numeric_limits<short int>::min();
         for (int j=n_samples / 4; j<n_samples - n_samples / 4; j++)
         {
			if (max < vresult_buf[ibuf+j])
            {
               max = vresult_buf[ibuf+j];
               idx_max = j;
            }
         }
         gb_virtual_channel[trm_ch]->acq_data->max_ad_value = max;
         gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = idx_max;
      }
      else
      {
         gb_virtual_channel[trm_ch]->acq_data->max_ad_value = 0;
         gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = 0;
      }

      for (int j=0; j<n_samples; j++)
      {
         //if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
         if (gb_virtual_channel[trm_ch]->cfg_.alog_enabled)
            gb_virtual_channel[trm_ch]->acq_data->data[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf+j], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
         else gb_virtual_channel[trm_ch]->acq_data->data[j] = vresult_buf[ibuf+j];
      }
      ibuf += n_samples;

      // 6. Encoders
      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_value.size())
         gb_virtual_channel[trm_ch]->acq_data->encoder_value.resize((int)DSCHW_N_ENCODERS);

   //   if (gb_log_acq_encoder)
	  //{
   //      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_scan.size())
   //         gb_virtual_channel[trm_ch]->acq_data->encoder_scan.resize((int)DSCHW_N_ENCODERS);
   //   }

      if (gb_log_acq_encoder)
      {
		  encoder_scan.acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
		  encoder_scan.trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;
		  encoder_scan.trigger_error = gb_virtual_channel[trm_ch]->acq_data->trigger_error;
      }
      for (j=0; j<DSCHW_N_ENCODERS; j++)
      {        
         if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
      	data_low = (uint16)vresult_buf[ibuf];
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
		data_high = (uint16)vresult_buf[ibuf];
         ibuf++;

      	gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
         if (j < gb_encoder_sign.size())
            gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
         if (gb_log_acq_encoder)
         {
             encoder_scan.encoder_value[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_value[j];
			 encoder_scan.encoder_index[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_index[j];
         }
      }
      if (gb_log_acq_encoder)
      {
          gb_virtual_channel[trm_ch]->acq_data->encoder_scan.push_back(encoder_scan);
      }

      // 7. Puertas
      acq_mode = DSC_GetAcqMode(trm_ch);
      gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = 0;

	  if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.resize((int)DSCHW_N_GATES);

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.resize((int)DSCHW_N_GATES);

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.resize((int)DSCHW_N_GATES);

      if (gb_log_acq_hw_gate_peak)
      {
         if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan.size())
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan.resize((int)DSCHW_N_GATES);
      }

      for (j=0; j<DSCHW_N_GATES; j++)
      {
      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         if (  cfg_hw != NULL &&
               cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
         {
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
            if (gb_log_acq_hw_gate_peak)
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j]);
         }
         else
         {
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf];
            if (gb_log_acq_hw_gate_peak)
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j]);
		 }
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         if (trm_f_redu > 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = RoundUp32((float)vresult_buf[ibuf] / ((float)trm_f_redu + (float)1.)) * 2;
         else gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = (uint16)vresult_buf[ibuf];
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         if (trm_f_redu > 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = RoundUp32((float)vresult_buf[ibuf] / ((float)trm_f_redu + (float)1.)) * 2;
         else gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = (uint16)vresult_buf[ibuf];
         ibuf++;
      }

      // 8. Alarmas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

      for (j=0; j<DSCHW_N_GATES; j++)
      {         
//         if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->rx) == 1)
         {
            gate_alarm = false;
            gate_start = RoundUp32((float)DSC_GetStartGate(j, trm_ch) / ((float)trm_f_redu + (float)1.)) * 2;
            if (DSC_GetGateEnable(j, trm_ch) == 1 && gate_start < n_samples)
            {
               //if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] >= gate_start)
               {
                  gate_threshold = DSC_GetThresholdGate(j, trm_ch);
                  switch (DSC_GetGateType(j, trm_ch))
                  {
                  case 0: // Minimum
                     if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (unsigned short)gate_threshold);
                     else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (short int)gate_threshold);

                     if (!gate_alarm)
                        data_low = 1;

                     break;
                  case 1: // Maximum
                     if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (unsigned short)gate_threshold);
                     else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (short int)gate_threshold);
                     break;
                  case 2: // Positive Edge
                  case 3: // Negative Edge
                  default:
                     switch (j)
                     {
                     case 0: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0001) == 0x0001 ? true : false; break;
                     case 1: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0002) == 0x0002 ? true : false; break;
                     case 2: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0004) == 0x0004 ? true : false; break;
                     }
                     break;
                  }
               }
            }

            uint16 alarm = gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm;
            switch(j)
            {
            case 0:
			   gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0001 : 0;
               break;
            case 1:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0002 : 0;
               break;
            case 2:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0004 : 0;
               break;
            }

            if (alarm != 0 && gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm == 0)
               data_low = 1;
         }
      }
      if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm == 0)
         data_low = 1;
      if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm != (uint16)vresult_buf[ibuf])
         data_low = 1;
      gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 9. Time Stamp
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->time_stamp = (data_high << 16) | data_low;

      // 10. Temperatura
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->temperature = (uint16)vresult_buf[ibuf];
      ibuf++;

	  // 11. Contador de tramas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->acq_counter = (data_high << 16) | data_low;
      gb_last_acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
      if (log_acq_counter_)
      {
         if (flog_acq_counter_ != NULL)
            fprintf(flog_acq_counter_,"%lu ",gb_last_acq_counter);
         if (trm_ch == 0 && flog_acq_counter_0_ != NULL)
            fprintf(flog_acq_counter_0_,"%lu ",gb_last_acq_counter);
         else if (trm_ch == 1 && flog_acq_counter_1_ != NULL)
            fprintf(flog_acq_counter_1_,"%lu ",gb_last_acq_counter);
      }

      // 12. Numero total de datos del A-Scan
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (((uint16)vresult_buf[ibuf]-(uint16)DSC_SIZE_HEADER_v0111) != n_samples)
		 return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

      // 13. Contador de eventos de disparo
      if (ibuf >= size_data)
		 return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->trg_counter = (data_high << 16) | data_low;
      gb_last_trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;

      // 14. Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->free_memory = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 15. Encoders Index
      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_index.size())
         gb_virtual_channel[trm_ch]->acq_data->encoder_index.resize((int)DSCHW_N_ENCODERS);

      for (j=0; j<DSCHW_N_ENCODERS; j++)
      {
         if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         data_low = (uint16)vresult_buf[ibuf];
         ibuf++;

         if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         data_high = (uint16)vresult_buf[ibuf];
         ibuf++;

		 gb_virtual_channel[trm_ch]->acq_data->encoder_index[j] = (data_high << 16) | data_low;
      }

      // 16. User
      if (ibuf >= size_data)
          return ELOG(charEUT_TRAMA, EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->user_tag = (uint16)vresult_buf[ibuf];
      ibuf++;
      
      // FOOTER
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_FOOTER)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

   	// DATOS ADICIONALES DE OFFSET
      if (trm_ch < offset_alignment_.size())
         ibuf += offset_alignment_[trm_ch];
      else
         ibuf = ibuf&0x7 ? ((ibuf>>3) + 1)<<3 : ibuf;

      gb_virtual_channel[trm_ch]->acq_data->ResetFlag();
//   }
   if (ch != NULL) *ch = trm_ch;
	return ibuf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::DecoDataBuffer_v010B(int* ch)
{
    int result;
    uint16 j, ibuf = 0, trm_f_redu, trm_ch, trm_n_samples, n_samples, size_data, gate_start;
    int32 data_low, data_high, idx_max;
    int acq_mode;
    bool gate_alarm;
    short int gate_threshold;
    T_EncoderScan encoder_scan;

    if ((result = Read(vresult_buf)) < 0) return RLOG(result);

    size_data = (uint16)vresult_buf.size();
    if (size_data == 0) return 0;

    // 1. HEADER
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    if ((uint16)vresult_buf[ibuf] != (uint16)TRM_HEADER)
    {
        ELOG(charEUT_TRAMA, EUT_TRAMA);
        return 0;
    }
    ibuf++;

    // 2. Numero de muestras programadas
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    trm_n_samples = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 3. CTRL
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);

    // Canal
    trm_ch = ((vresult_buf[ibuf] & 0x1F00) >> 8);
    if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);

    // Factor de reduccion
    trm_f_redu = vresult_buf[ibuf] & 0xFF;
    if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu + 1.) + (float)0.5) * 2;
    else n_samples = trm_n_samples;
    if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    gb_virtual_channel[trm_ch]->acq_data->control = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 4. Palabra de error de disparo
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    gb_virtual_channel[trm_ch]->acq_data->trigger_error = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 5. A-Scan
    if (ibuf + n_samples >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    if (n_samples != gb_virtual_channel[trm_ch]->acq_data->data.size())
        gb_virtual_channel[trm_ch]->acq_data->data.resize(n_samples);

    if (gb_max_ad_value_enabled)
    {
        short int max = numeric_limits<short int>::min();
        for (int j = n_samples / 4; j < n_samples - n_samples / 4; j++)
        {
            if (max < vresult_buf[ibuf + j])
            {
                max = vresult_buf[ibuf + j];
                idx_max = j;
            }
        }
        gb_virtual_channel[trm_ch]->acq_data->max_ad_value = max;
        gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = idx_max;
    }
    else
    {
        gb_virtual_channel[trm_ch]->acq_data->max_ad_value = 0;
        gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = 0;
    }

    for (int j = 0; j < n_samples; j++)
    {
        //if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
        if (gb_virtual_channel[trm_ch]->cfg_.alog_enabled)
            gb_virtual_channel[trm_ch]->acq_data->data[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf + j], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
        else gb_virtual_channel[trm_ch]->acq_data->data[j] = vresult_buf[ibuf + j];
    }
    ibuf += n_samples;

    // 6. Encoders
    if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_value.size())
        gb_virtual_channel[trm_ch]->acq_data->encoder_value.resize((int)DSCHW_N_ENCODERS);

    //   if (gb_log_acq_encoder)
       //{
    //      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_scan.size())
    //         gb_virtual_channel[trm_ch]->acq_data->encoder_scan.resize((int)DSCHW_N_ENCODERS);
    //   }

    if (gb_log_acq_encoder)
    {
        encoder_scan.acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
        encoder_scan.trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;
        encoder_scan.trigger_error = gb_virtual_channel[trm_ch]->acq_data->trigger_error;
    }
    for (j = 0; j < DSCHW_N_ENCODERS; j++)
    {
        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        data_low = (uint16)vresult_buf[ibuf];
        ibuf++;

        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        data_high = (uint16)vresult_buf[ibuf];
        ibuf++;

        gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
        if (j < gb_encoder_sign.size())
            gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
        if (gb_log_acq_encoder)
        {
            encoder_scan.encoder_value[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_value[j];
            encoder_scan.encoder_index[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_index[j];
        }
    }
    if (gb_log_acq_encoder)
    {
        gb_virtual_channel[trm_ch]->acq_data->encoder_scan.push_back(encoder_scan);
    }

    // 7. Puertas
    acq_mode = DSC_GetAcqMode(trm_ch);
    gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = 0;

    if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.size())
        gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.resize((int)DSCHW_N_GATES);

    if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.size())
        gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.resize((int)DSCHW_N_GATES);

    if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.size())
        gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.resize((int)DSCHW_N_GATES);

    if (gb_log_acq_hw_gate_peak)
    {
        if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan.size())
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan.resize((int)DSCHW_N_GATES);
    }

    for (j = 0; j < DSCHW_N_GATES; j++)
    {
        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        if (cfg_hw != NULL &&
            cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
        {
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
            if (gb_log_acq_hw_gate_peak)
                gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j]);
        }
        else
        {
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf];
            if (gb_log_acq_hw_gate_peak)
                gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j]);
        }
        ibuf++;

        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        if (trm_f_redu > 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = RoundUp32((float)vresult_buf[ibuf] / ((float)trm_f_redu + (float)1.)) * 2;
        else gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = (uint16)vresult_buf[ibuf];
        ibuf++;

        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        if (trm_f_redu > 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = RoundUp32((float)vresult_buf[ibuf] / ((float)trm_f_redu + (float)1.)) * 2;
        else gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = (uint16)vresult_buf[ibuf];
        ibuf++;
    }

    // 8. Alarmas
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);

    for (j = 0; j < DSCHW_N_GATES; j++)
    {
        //         if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->rx) == 1)
        {
            gate_alarm = false;
            gate_start = RoundUp32((float)DSC_GetStartGate(j, trm_ch) / ((float)trm_f_redu + (float)1.)) * 2;
            if (DSC_GetGateEnable(j, trm_ch) == 1 && gate_start < n_samples)
            {
                //if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] >= gate_start)
                {
                    gate_threshold = DSC_GetThresholdGate(j, trm_ch);
                    switch (DSC_GetGateType(j, trm_ch))
                    {
                    case 0: // Minimum
                        if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (unsigned short)gate_threshold);
                        else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (short int)gate_threshold);

                        if (!gate_alarm)
                            data_low = 1;

                        break;
                    case 1: // Maximum
                        if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (unsigned short)gate_threshold);
                        else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (short int)gate_threshold);
                        break;
                    case 2: // Positive Edge
                    case 3: // Negative Edge
                    default:
                        switch (j)
                        {
                        case 0: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0001) == 0x0001 ? true : false; break;
                        case 1: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0002) == 0x0002 ? true : false; break;
                        case 2: gate_alarm = ((uint16)vresult_buf[ibuf] & 0x0004) == 0x0004 ? true : false; break;
                        }
                        break;
                    }
                }
            }

            uint16 alarm = gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm;
            switch (j)
            {
            case 0:
                gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0001 : 0;
                break;
            case 1:
                gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0002 : 0;
                break;
            case 2:
                gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= gate_alarm ? 0x0004 : 0;
                break;
            }

            if (alarm != 0 && gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm == 0)
                data_low = 1;
        }
    }
    if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm == 0)
        data_low = 1;
    if (gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm != (uint16)vresult_buf[ibuf])
        data_low = 1;
    gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 9. Time Stamp
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_low = (uint16)vresult_buf[ibuf];
    ibuf++;

    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_high = (uint16)vresult_buf[ibuf];
    ibuf++;

    gb_virtual_channel[trm_ch]->acq_data->time_stamp = (data_high << 16) | data_low;

    // 10. Temperatura
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    gb_virtual_channel[trm_ch]->acq_data->temperature = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 11. Contador de tramas
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_low = (uint16)vresult_buf[ibuf];
    ibuf++;

    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_high = (uint16)vresult_buf[ibuf];
    ibuf++;

    gb_virtual_channel[trm_ch]->acq_data->acq_counter = (data_high << 16) | data_low;
    gb_last_acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
    if (log_acq_counter_)
    {
        if (flog_acq_counter_ != NULL)
            fprintf(flog_acq_counter_, "%lu ", gb_last_acq_counter);
        if (trm_ch == 0 && flog_acq_counter_0_ != NULL)
            fprintf(flog_acq_counter_0_, "%lu ", gb_last_acq_counter);
        else if (trm_ch == 1 && flog_acq_counter_1_ != NULL)
            fprintf(flog_acq_counter_1_, "%lu ", gb_last_acq_counter);
    }

    // 12. Numero total de datos del A-Scan
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    if (((uint16)vresult_buf[ibuf] - (uint16)DSC_SIZE_HEADER_v010B) != n_samples)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    ibuf++;

    // 13. Contador de eventos de disparo
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_low = (uint16)vresult_buf[ibuf];
    ibuf++;

    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    data_high = (uint16)vresult_buf[ibuf];
    ibuf++;

    gb_virtual_channel[trm_ch]->acq_data->trg_counter = (data_high << 16) | data_low;
    gb_last_trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;

    // 14. Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    gb_virtual_channel[trm_ch]->acq_data->free_memory = (uint16)vresult_buf[ibuf];
    ibuf++;

    // 15. Encoders Index
    if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_index.size())
        gb_virtual_channel[trm_ch]->acq_data->encoder_index.resize((int)DSCHW_N_ENCODERS);

    for (j = 0; j < DSCHW_N_ENCODERS; j++)
    {
        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        data_low = (uint16)vresult_buf[ibuf];
        ibuf++;

        if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
        data_high = (uint16)vresult_buf[ibuf];
        ibuf++;

        gb_virtual_channel[trm_ch]->acq_data->encoder_index[j] = (data_high << 16) | data_low;
    }

    // 16. User
    //if (ibuf >= size_data)
    //    return ELOG(charEUT_TRAMA, EUT_TRAMA);
    //gb_virtual_channel[trm_ch]->acq_data->user_tag = (uint32)vresult_buf[ibuf];
    //ibuf++;

    // FOOTER
    if (ibuf >= size_data)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    if ((uint16)vresult_buf[ibuf] != (uint16)TRM_FOOTER)
        return ELOG(charEUT_TRAMA, EUT_TRAMA);
    ibuf++;

    // DATOS ADICIONALES DE OFFSET
    if (trm_ch < offset_alignment_.size())
        ibuf += offset_alignment_[trm_ch];
    else
        ibuf = ibuf & 0x7 ? ((ibuf >> 3) + 1) << 3 : ibuf;

    gb_virtual_channel[trm_ch]->acq_data->ResetFlag();
    //   }
    if (ch != NULL) *ch = trm_ch;
    return ibuf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::DecoDataBuffer_v0106 (int *ch)
{
int result;
uint16 j, ibuf=0, trm_f_redu, trm_ch, trm_n_samples, n_samples, size_data;
int32 data_low, data_high, idx_max;
//bool get_alarm_frame[DSCHW_N_GATES];// = true;
int acq_mode;
//short int gate_threshold;
//bool gate_alarm;
T_EncoderScan encoder_scan;

   if ((result = Read(vresult_buf)) < 0) return RLOG(result);

   size_data = (uint16)vresult_buf.size();
   if (size_data == 0) return 0;

//   for (ibuf=0; ibuf<size_data;)
//   {
   	// 1. HEADER
      if (ibuf >= size_data)
      	return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_HEADER)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

   	// 2. Numero de muestras programadas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
   	trm_n_samples = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 3. CTRL
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

      // Canal
   	trm_ch = ((vresult_buf[ibuf] & 0x1F00) >> 8);
      if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

   	// Factor de reduccion
   	trm_f_redu = vresult_buf[ibuf] & 0xFF;
      if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu+1.) + (float)0.5) * 2;
      else n_samples = trm_n_samples;
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->control = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 4. Palabra de error de disparo
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
//      ibuf++;
      gb_virtual_channel[trm_ch]->acq_data->trigger_error = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 5. A-Scan
      if (ibuf + n_samples >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->data.size())
         gb_virtual_channel[trm_ch]->acq_data->data.resize(n_samples);

      if (gb_max_ad_value_enabled)
      {
         short int max = numeric_limits<short int>::min();
         for (int j=n_samples / 4; j<n_samples - n_samples / 4; j++)
         {
            if (max < vresult_buf[ibuf+j])
            {
               max = vresult_buf[ibuf+j];
               idx_max = j;
			}
         }
         gb_virtual_channel[trm_ch]->acq_data->max_ad_value = max;
         gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = idx_max;
      }
      else
      {
         gb_virtual_channel[trm_ch]->acq_data->max_ad_value = 0;
         gb_virtual_channel[trm_ch]->acq_data->idx_max_ad_value = 0;
      }

      for (int j=0; j<n_samples; j++)
      {
         if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
            gb_virtual_channel[trm_ch]->acq_data->data[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf+j], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
         else gb_virtual_channel[trm_ch]->acq_data->data[j] = vresult_buf[ibuf+j];
      }
      ibuf += n_samples;

      // 6. Encoders
      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_value.size())
         gb_virtual_channel[trm_ch]->acq_data->encoder_value.resize((int)DSCHW_N_ENCODERS);

      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_index.size())
         gb_virtual_channel[trm_ch]->acq_data->encoder_index.resize((int)DSCHW_N_ENCODERS);

      //if (gb_log_acq_encoder)
      //{
      //   if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_scan.size())
      //      gb_virtual_channel[trm_ch]->acq_data->encoder_scan.resize((int)DSCHW_N_ENCODERS);
      //}

      if (gb_log_acq_encoder)
      {
          encoder_scan.acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
          encoder_scan.trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;
          encoder_scan.trigger_error = gb_virtual_channel[trm_ch]->acq_data->trigger_error;
      }
      for (j = 0; j < DSCHW_N_ENCODERS; j++)
      {
          if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
          data_low = (uint16)vresult_buf[ibuf];
          ibuf++;

          if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
          data_high = (uint16)vresult_buf[ibuf];
          ibuf++;

          gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
          if (j < gb_encoder_sign.size())
              gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
          if (gb_log_acq_encoder)
          {
              encoder_scan.encoder_value[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_value[j];
              encoder_scan.encoder_index[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_index[j];
          }
      }
      if (gb_log_acq_encoder)
      {
          gb_virtual_channel[trm_ch]->acq_data->encoder_scan.push_back(encoder_scan);
      }
      
      
      //for (j=0; j<DSCHW_N_ENCODERS; j++)
      //{
      //	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
      //	data_low = (uint16)vresult_buf[ibuf];
      //   ibuf++;

      //	if (ibuf >= size_data)
      //      return ELOG(charEUT_TRAMA,EUT_TRAMA);
      //	data_high = (uint16)vresult_buf[ibuf];
      //   ibuf++;

      //	gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
      //   if (j < gb_encoder_sign.size())
      //      gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
      //   if (gb_log_acq_encoder)
      //      gb_virtual_channel[trm_ch]->acq_data->encoder_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->encoder_value[j]);
      //}

      // 7. Puertas
      acq_mode = DSC_GetAcqMode(trm_ch);
      gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = 0;

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.resize((int)DSCHW_N_GATES);

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.resize((int)DSCHW_N_GATES);

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.resize((int)DSCHW_N_GATES);

      for (j=0; j<DSCHW_N_GATES; j++)
	  {
      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         if (  cfg_hw != NULL &&
               cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
         else
         {
            if (acq_mode > 1) gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf] * 2;
            else gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf];
         }
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = (uint16)vresult_buf[ibuf];
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = (uint16)vresult_buf[ibuf];
         ibuf++;

/*         gate_type = DSC_GetGateType(j, trm_ch);
         gate_enabled = DSC_GetGateEnable(j, trm_ch);
         gate_threshold = DSC_GetThresholdGate(j, trm_ch);
         gate_start = gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j];//DSC_GetStartSampleGate(j, trm_ch);
         gate_width = DSC_GetGateWidthSamples(j, trm_ch);

         if (acq_mode > 1) gate_threshold *= 2;

         if (  gate_enabled == 0 ||
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] < gate_start - 1 ||
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] > gate_start + gate_width + 1)
         {
			gate_alarm = false;
            get_alarm_frame[j] = false;
         }
         else
         {
            switch(gate_type)
            {
            case 0: // Minimum
               if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (unsigned short)gate_threshold);
               else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (short int)gate_threshold);
               get_alarm_frame[j] = false;
               break;
            case 1: // Maximum
               if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (unsigned short)gate_threshold);
               else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (short int)gate_threshold);
               get_alarm_frame[j] = false;
               break;
            case 2: // Positive Edge
            case 3: // Negative Edge
            default:
               gb_virtual_channel[trm_ch]->acq_data->alarm = (uint16)vresult_buf[ibuf];
               get_alarm_frame[j] = true;
               break;
            }
         }
         if (!get_alarm_frame[j])
         {
            switch(j)
            {
            case 0:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->alarm |= 0x0001;
               else gb_virtual_channel[trm_ch]->acq_data->alarm &= 0xFFFE;
			   break;
            case 1:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->alarm |= 0x0002;
               else gb_virtual_channel[trm_ch]->acq_data->alarm &= 0xFFFD;
               break;
            case 2:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->alarm |= 0x0004;
               else gb_virtual_channel[trm_ch]->acq_data->alarm &= 0xFFFB;
               break;
            default: get_alarm_frame[j] = true; break;
            }
         }
         */
      }

      // 8. Alarmas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      for (j=0; j<DSCHW_N_GATES; j++)
      {
//         if (get_alarm_frame[j])
         {
            switch(j)
            {
            case 0:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0001;
               break;
            case 1:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0002;
               break;
            case 2:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0004;
			   break;
            }
         }
      }
//      if (get_alarm_frame)
//         gb_virtual_channel[trm_ch]->acq_data->alarm = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 9. Time Stamp
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->time_stamp = (data_high << 16) | data_low;

      // 10. Temperatura
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->temperature = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 11. Contador de tramas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->acq_counter = (data_high << 16) | data_low;
      gb_last_acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
      if (log_acq_counter_)
      {
         if (flog_acq_counter_ != NULL)
            fprintf(flog_acq_counter_,"%lu ",gb_last_acq_counter);
         if (trm_ch == 0 && flog_acq_counter_0_ != NULL)
            fprintf(flog_acq_counter_0_,"%lu ",gb_last_acq_counter);
         else if (trm_ch == 1 && flog_acq_counter_1_ != NULL)
            fprintf(flog_acq_counter_1_,"%lu ",gb_last_acq_counter);
      }

      // 12. Numero total de datos del A-Scan
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (((uint16)vresult_buf[ibuf]-(uint16)SIZE_HEADER) != n_samples)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

      // 11. Contador de eventos de disparo
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
		 return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->trg_counter = (data_high << 16) | data_low;
      gb_last_trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;

      // Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->free_memory = (uint16)vresult_buf[ibuf];
      ibuf++;

   	// FOOTER
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_FOOTER)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

   	// DATOS ADICIONALES DE OFFSET
      if (trm_ch < offset_alignment_.size())
         ibuf += offset_alignment_[trm_ch];
      else
         ibuf = ibuf&0x7 ? ((ibuf>>3) + 1)<<3 : ibuf;

      gb_virtual_channel[trm_ch]->acq_data->ResetFlag();
//   }
   if (ch != NULL) *ch = trm_ch;
	return ibuf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::DecoDataBuffer_v0105 (int *ch)
{
int result;
uint16 j, ibuf=0, trm_f_redu, trm_ch, trm_n_samples, n_samples, size_data;
int32 data_low, data_high;
bool get_alarm_frame[DSCHW_N_GATES];// = true;
int acq_mode;
int gate_type, gate_enabled, gate_threshold, gate_start, gate_width;
bool gate_alarm;
T_EncoderScan encoder_scan;

   if ((result = Read(vresult_buf)) < 0) return RLOG(result);

   size_data = (uint16)vresult_buf.size();
   if (size_data == 0) return 0;

//   for (ibuf=0; ibuf<size_data;)
//   {
   	// 1. HEADER
      if (ibuf >= size_data)
      	return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_HEADER)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

   	// 2. Numero de muestras programadas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
   	trm_n_samples = (uint16)vresult_buf[ibuf];
      ibuf++;

	  // 3. CTRL
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

      // Canal
   	trm_ch = ((vresult_buf[ibuf] & 0x1F00) >> 8);
      if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);

   	// Factor de reduccion
   	trm_f_redu = vresult_buf[ibuf] & 0xFF;
      if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu+1.) + (float)0.5) * 2;
      else n_samples = trm_n_samples;
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->control = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 4. Contador de tramas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->acq_counter = (uint32)vresult_buf[ibuf];
      gb_last_acq_counter = (uint32)vresult_buf[ibuf];
      ibuf++;
      if (log_acq_counter_)
      {
         if (flog_acq_counter_ != NULL)
            fprintf(flog_acq_counter_,"%lu ",gb_last_acq_counter);
         if (trm_ch == 0 && flog_acq_counter_0_ != NULL)
            fprintf(flog_acq_counter_0_,"%lu ",gb_last_acq_counter);
         else if (trm_ch == 1 && flog_acq_counter_1_ != NULL)
            fprintf(flog_acq_counter_1_,"%lu ",gb_last_acq_counter);
	  }

      // 5. A-Scan
      if (ibuf + n_samples >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (n_samples != gb_virtual_channel[trm_ch]->acq_data->data.size())
         gb_virtual_channel[trm_ch]->acq_data->data.resize(n_samples);

      if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
      {
         for (int j=0; j<n_samples; j++)
            gb_virtual_channel[trm_ch]->acq_data->data[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf+j], gb_virtual_channel[trm_ch]->cfg_.rx);
      }
      else
      {
         for (int j=0; j<n_samples; j++)
            gb_virtual_channel[trm_ch]->acq_data->data[j] = vresult_buf[ibuf+j];
      }
//      for (int j=0; j<n_samples; j++)
//      {
//         if (cfg_hw != NULL && cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->rx) == 1)
//            gb_virtual_channel[trm_ch]->acq_data->data[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf+j], gb_virtual_channel[trm_ch]->rx);//trm_ch);
//         else gb_virtual_channel[trm_ch]->acq_data->data[j] = vresult_buf[ibuf+j];
//      }
      ibuf += n_samples;

      // 6. Encoders
      if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_value.size())
         gb_virtual_channel[trm_ch]->acq_data->encoder_value.resize((int)DSCHW_N_ENCODERS);

      
   //   if (gb_log_acq_encoder)
   //   {
		 //if ((int)DSCHW_N_ENCODERS != gb_virtual_channel[trm_ch]->acq_data->encoder_scan.size())
   //         gb_virtual_channel[trm_ch]->acq_data->encoder_scan.resize((int)DSCHW_N_ENCODERS);
   //   }

      //for (j=0; j<DSCHW_N_ENCODERS; j++)
      //{
      //	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
      //	data_low = (uint16)vresult_buf[ibuf];
      //   ibuf++;

      //	if (ibuf >= size_data)
      //      return ELOG(charEUT_TRAMA,EUT_TRAMA);
      //	data_high = (uint16)vresult_buf[ibuf];
      //   ibuf++;

      //	gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
      //   if (j < gb_encoder_sign.size())
      //      gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
      //   if (gb_log_acq_encoder)
      //      gb_virtual_channel[trm_ch]->acq_data->encoder_scan[j].push_back(gb_virtual_channel[trm_ch]->acq_data->encoder_value[j]);
      //}

      if (gb_log_acq_encoder)
      {
          encoder_scan.acq_counter = gb_virtual_channel[trm_ch]->acq_data->acq_counter;
          encoder_scan.trg_counter = gb_virtual_channel[trm_ch]->acq_data->trg_counter;
          encoder_scan.trigger_error = gb_virtual_channel[trm_ch]->acq_data->trigger_error;
      }
      for (j = 0; j < DSCHW_N_ENCODERS; j++)
      {
          if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
          data_low = (uint16)vresult_buf[ibuf];
          ibuf++;

          if (ibuf >= size_data) return ELOG(charEUT_TRAMA, EUT_TRAMA);
          data_high = (uint16)vresult_buf[ibuf];
          ibuf++;

          gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] = (data_high << 16) | data_low;
          if (j < gb_encoder_sign.size())
              gb_virtual_channel[trm_ch]->acq_data->encoder_value[j] *= gb_encoder_sign[j];
          if (gb_log_acq_encoder)
          {
              encoder_scan.encoder_value[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_value[j];
              encoder_scan.encoder_index[j] = gb_virtual_channel[trm_ch]->acq_data->encoder_index[j];
          }
      }
      if (gb_log_acq_encoder)
      {
          gb_virtual_channel[trm_ch]->acq_data->encoder_scan.push_back(encoder_scan);
      }

      // 7. Puertas
      acq_mode = DSC_GetAcqMode(trm_ch);
      gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = 0;

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak.resize((int)DSCHW_N_GATES);

      if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos.resize((int)DSCHW_N_GATES);

	  if ((int)DSCHW_N_GATES != gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.size())
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_start.resize((int)DSCHW_N_GATES);

      for (j=0; j<DSCHW_N_GATES; j++)
      {
      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         if (  cfg_hw != NULL &&
               cfg_hw->ALOG_GetEnabled(gb_virtual_channel[trm_ch]->cfg_.rx) == 1)
            gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = cfg_hw->ALOG_dB(vresult_buf[ibuf], gb_virtual_channel[trm_ch]->cfg_.rx);//trm_ch);
         else
         {
            if (acq_mode > 1) gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf] * 2;
            else gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] = vresult_buf[ibuf];
         }
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] = (uint16)vresult_buf[ibuf];
         ibuf++;

      	if (ibuf >= size_data) return ELOG(charEUT_TRAMA,EUT_TRAMA);
         gb_virtual_channel[trm_ch]->acq_data->hw_gate_start[j] = (uint16)vresult_buf[ibuf];
         ibuf++;

         gate_type = DSC_GetGateType(j, trm_ch);
         gate_enabled = DSC_GetGateEnable(j, trm_ch);
         gate_threshold = DSC_GetThresholdGate(j, trm_ch);
         gate_start = DSC_GetStartSampleGate(j, trm_ch);
         gate_width = DSC_GetGateWidthSamples(j, trm_ch);

         if (acq_mode > 1) gate_threshold *= 2;

         if (  gate_enabled == 0 ||
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] < gate_start - 1 ||
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak_pos[j] > gate_start + gate_width + 1)
         {
            gate_alarm = false;
            get_alarm_frame[j] = false;
         }
         else
         {
            switch(gate_type)
            {
            case 0: // Minimum
               if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (unsigned short)gate_threshold);
               else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] < (short int)gate_threshold);
               get_alarm_frame[j] = false;
               break;
            case 1: // Maximum
               if (acq_mode == 1) gate_alarm = ((unsigned short)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (unsigned short)gate_threshold);
               else gate_alarm = ((short int)gb_virtual_channel[trm_ch]->acq_data->hw_gate_peak[j] > (short int)gate_threshold);
               get_alarm_frame[j] = false;
               break;
            case 2: // Positive Edge
            case 3: // Negative Edge
            default:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm = (uint16)vresult_buf[ibuf];
               get_alarm_frame[j] = true;
               break;
            }
         }
         if (!get_alarm_frame[j])
         {
			switch(j)
            {
            case 0:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= 0x0001;
               else gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm &= 0xFFFE;
               break;
            case 1:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= 0x0002;
               else gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm &= 0xFFFD;
               break;
            case 2:
               if (gate_alarm) gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= 0x0004;
               else gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm &= 0xFFFB;
               break;
            default: get_alarm_frame[j] = true; break;
            }
         }       
      }

      // 8. Alarmas
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      for (j=0; j<DSCHW_N_GATES; j++)
      {
         if (get_alarm_frame[j])
         {
            switch(j)
            {
            case 0:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0001;
               break;
			case 1:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0002;
               break;
            case 2:
               gb_virtual_channel[trm_ch]->acq_data->hw_gate_alarm |= (uint16)vresult_buf[ibuf] & 0x0004;
               break;
            }
         }
      }
//      if (get_alarm_frame)
//         gb_virtual_channel[trm_ch]->acq_data->alarm = (uint16)vresult_buf[ibuf];
      ibuf++;

      // 9. Time Stamp
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      gb_virtual_channel[trm_ch]->acq_data->time_stamp = (data_high << 16) | data_low;

      // 10. Temperatura
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->temperature = (uint16)vresult_buf[ibuf];
      ibuf++;

	  // 11. Palabra de estado 0x00170016
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_low = (uint16)vresult_buf[ibuf];
      ibuf++;

      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      data_high = (uint16)vresult_buf[ibuf];
      ibuf++;

      //gb_virtual_channel[trm_ch]->acq_data->status = (data_high << 16) | data_low;
      gb_virtual_channel[trm_ch]->acq_data->trigger_error = data_low;

      // 12. Numero total de datos del A-Scan
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if (((uint16)vresult_buf[ibuf]-(uint16)SIZE_HEADER) != n_samples)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

      // Reservado 0x0019
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

      // Reservado 0x001A
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

      // Tamaño libre de la memoria: data * 2^16 Bytes (48 MB)
      if (ibuf >= size_data)
		 return ELOG(charEUT_TRAMA,EUT_TRAMA);
      gb_virtual_channel[trm_ch]->acq_data->free_memory = (uint16)vresult_buf[ibuf];
      ibuf++;

   	// FOOTER
      if (ibuf >= size_data)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      if ((uint16)vresult_buf[ibuf] != (uint16)TRM_FOOTER)
         return ELOG(charEUT_TRAMA,EUT_TRAMA);
      ibuf++;

   	// DATOS ADICIONALES DE OFFSET
      if (trm_ch < offset_alignment_.size())
         ibuf += offset_alignment_[trm_ch];
      else
		 ibuf = ibuf&0x7 ? ((ibuf>>3) + 1)<<3 : ibuf;

      gb_virtual_channel[trm_ch]->acq_data->ResetFlag();
//   }
   if (ch != NULL) *ch = trm_ch;
	return ibuf;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::OffsetAlignmentResize (int n_ch)
{
   offset_alignment_.resize(n_ch);
   channel_size_alignment_.resize(n_ch);
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CBufferHW::OffsetAlignment (int offset_alignment, int ch)
{
   if (ch >= offset_alignment_.size()) return ELOG(charEUT_RANGE,EUT_RANGE);
   offset_alignment_[ch] = offset_alignment;
   return EUT_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferHW::CheckAcquisitionData(short int *buffer, int buffer_size)
{
unsigned short version;

   if (gb_no_hw) return CheckAcquisitionData_v010B(buffer, buffer_size);
   version = DSC_GetHWVersionRegister();
   if (version >= 0x0106 && version < 0x010B || version == 0xB0A)
	  return true;//CheckAcquisitionData_v0106(ch);
   if (version >= 0x010B && version < 0x0111)
	  return CheckAcquisitionData_v010B(buffer, buffer_size);
    if (version >= 0x0111)
        return CheckAcquisitionData_v0111(buffer, buffer_size);
    else
        return true;//CheckAcquisitionData_v0105(ch);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferHW::CheckAcquisitionData_v010B(short int *buffer, int buffer_size)
{
//int trm_ch, i_footer;
//
//
//	trm_ch = ((buffer[2] & 0x1F00) >> 8);
//	if (trm_ch < offset_alignment_.size() && (i_footer = buffer_size - offset_alignment_[trm_ch] - 1) >= 0)
//	{
//		if ((uint16)buffer[i_footer] != (uint16)TRM_FOOTER)
//			return false;
//	}
//   return true;


uint16 trm_f_redu, trm_ch, trm_n_samples, n_samples;
int n_ascan = 0;
unsigned long ibuf=0;
char str_error[255];

   if (buffer == NULL || buffer_size <= 0)
	return false;

	while (ibuf < buffer_size)
	{

   if ((uint16)buffer[ibuf] != (uint16)TRM_HEADER)
	  {
	   sprintf(str_error, "\r\nError HEADER ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
	   ELOG(str_error, -1);
		return false;
	  }

	  ibuf++;

	trm_n_samples = (uint16)buffer[ibuf];
	  ibuf++;

	trm_ch = ((buffer[ibuf] & 0x1F00) >> 8);
	  if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
	  {
	   sprintf(str_error, "\r\nError CHANNEL ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
	   ELOG(str_error, -1);
		return false;
	  }

	trm_f_redu = buffer[ibuf] & 0xFF;
	  if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu+1.) + (float)0.5) * 2;
	  else n_samples = trm_n_samples;
	  if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
	  {
	   sprintf(str_error, "\r\nError N_SAMPLES ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
	   ELOG(str_error, -1);
		return false;
	  }
	  ibuf += (29 + n_samples);

	// FOOTER
	  if ((uint16)buffer[ibuf] != (uint16)TRM_FOOTER)
	  {
	   sprintf(str_error, "\r\nError TRM_FOOTER ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
	   ELOG(str_error, -1);
		return false;
	  }
	  ibuf++;

	// DATOS ADICIONALES DE OFFSET
	  if (trm_ch < offset_alignment_.size())
		 ibuf += offset_alignment_[trm_ch];
	  else
		 ibuf = ibuf&0x7 ? ((ibuf>>3) + 1)<<3 : ibuf;

		if (ibuf < buffer_size)
			 n_ascan++;
	  }

	return true;

}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CBufferHW::CheckAcquisitionData_v0111(short int* buffer, int buffer_size)
{
    uint16 trm_f_redu, trm_ch, trm_n_samples, n_samples;
    int n_ascan = 0;
    unsigned long ibuf = 0;
    char str_error[255];

    if (buffer == NULL || buffer_size <= 0)
        return false;

    while (ibuf < buffer_size)
    {

        if ((uint16)buffer[ibuf] != (uint16)TRM_HEADER)
        {
            sprintf(str_error, "\r\nError HEADER ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
            ELOG(str_error, -1);
            return false;
        }

        ibuf++;

        trm_n_samples = (uint16)buffer[ibuf];
        ibuf++;

        trm_ch = ((buffer[ibuf] & 0x1F00) >> 8);
        if (trm_ch >= gb_virtual_channel.size() || gb_virtual_channel[trm_ch] == NULL)
        {
            sprintf(str_error, "\r\nError CHANNEL ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
            ELOG(str_error, -1);
            return false;
        }

        trm_f_redu = buffer[ibuf] & 0xFF;
        if (trm_f_redu >= 2) n_samples = Round16u((float)trm_n_samples / (float)(trm_f_redu + 1.) + (float)0.5) * 2;
        else n_samples = trm_n_samples;
        if (n_samples != gb_virtual_channel[trm_ch]->acq_data->n_samples)
        {
            sprintf(str_error, "\r\nError N_SAMPLES ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
            ELOG(str_error, -1);
            return false;
        }
        ibuf += (30 + n_samples);

        // FOOTER
        if ((uint16)buffer[ibuf] != (uint16)TRM_FOOTER)
        {
            sprintf(str_error, "\r\nError TRM_FOOTER ibuf(%d) n_ascan(%d)", ibuf, n_ascan);
            ELOG(str_error, -1);
            return false;
        }
        ibuf++;

        // DATOS ADICIONALES DE OFFSET
        if (trm_ch < offset_alignment_.size())
            ibuf += offset_alignment_[trm_ch];
        else
            ibuf = ibuf & 0x7 ? ((ibuf >> 3) + 1) << 3 : ibuf;

        if (ibuf < buffer_size)
            n_ascan++;
    }

    return true;

}



