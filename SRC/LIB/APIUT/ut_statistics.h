#ifndef ut_statisticsH
#define ut_statisticsH
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "cstatistics.h"


//class CStatistics
//{
//private:
//   unsigned long n_data_;
//   float data_rate_;
//   float time_elapsed_;
//   clock_t time_start_;
//
//public:
//   CStatistics ();
//   ~CStatistics() {};
//
//   void Reset (void);
//   void Add (unsigned long data);
//   unsigned long GetNumber (void) {return n_data_;};
//   float GetRate (void) {return data_rate_;};
//   void End(unsigned long n_data);
//};

//void STAT_Reset (void);

unsigned long STAT_ImageWR_Number (void);
float STAT_ImageWR_Rate (void);

//unsigned long STAT_ImageRD_Number (void);
//float STAT_ImageRD_Rate (void);

//unsigned long STAT_UTRD_Number (void);
//float STAT_UTRD_Rate (void);

//unsigned long STAT_AcqData_Number (void);
//float STAT_AcqData_Rate (void);

void CreateStatistics(void);
void DeleteStatistics(void);
void ST_StatisticsReset(void);

//extern CStatistics n_img_wr;   // Imagenes escritas en el buffer de imagenes (ReadSwap()).
//extern CStatistics n_img_rd;   // Imagenes leidas en el buffer de imagenes (DecoDataBuffer()).
//extern CStatistics n_ut_rd;    // Peticiones de datos al sistema UT.
//extern CStatistics n_acq_data; // Datos adquiridos (Bytes)

extern CStatistics* gb_st_server_send_data;
extern CStatistics* gb_st_server_recv_data;
extern CStatistics* gb_st_client_send_data;
extern CStatistics* gb_st_client_recv_data;
extern CStatistics* gb_st_ethernet_data;
extern CStatistics* gb_st_image_acq;
extern CStatistics* gb_st_image_rd;

#endif
