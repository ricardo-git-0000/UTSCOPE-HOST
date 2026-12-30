// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <time.h>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "ut_statistics.h"
#include "apiut.h"
#include "apiut_dev.h"
#include "ut_reg.h"

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

CStatistics* gb_st_server_send_data = NULL;
CStatistics* gb_st_server_recv_data = NULL;
CStatistics* gb_st_client_send_data = NULL;
CStatistics* gb_st_client_recv_data = NULL;

CStatistics* gb_st_ethernet_data = NULL;
CStatistics* gb_st_image_acq = NULL;
CStatistics* gb_st_image_rd = NULL;

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CreateStatistics(void)
{
   DeleteStatistics();
   gb_st_server_send_data = new CStatistics("B/s", MICROSECONDS);
   gb_st_server_recv_data = new CStatistics("B/s", MICROSECONDS);
   gb_st_client_send_data = new CStatistics("B/s", MICROSECONDS);
   gb_st_client_recv_data = new CStatistics("B/s", MICROSECONDS);
   gb_st_ethernet_data = new CStatistics("B/s", MICROSECONDS);
   gb_st_image_acq = new CStatistics("images/s", MICROSECONDS);
   gb_st_image_rd = new CStatistics("images/s", MICROSECONDS);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void DeleteStatistics(void)
{
   if (gb_st_server_send_data != NULL) delete gb_st_server_send_data;
   gb_st_server_send_data = NULL;

   if (gb_st_server_recv_data != NULL) delete gb_st_server_recv_data;
   gb_st_server_recv_data = NULL;

   if (gb_st_client_send_data != NULL) delete gb_st_client_send_data;
   gb_st_client_send_data = NULL;

   if (gb_st_client_recv_data != NULL) delete gb_st_client_recv_data;
   gb_st_client_recv_data = NULL;

   if (gb_st_ethernet_data != NULL) delete gb_st_ethernet_data;
   gb_st_ethernet_data = NULL;

   if (gb_st_image_acq != NULL) delete gb_st_image_acq;
   gb_st_image_acq = NULL;

   if (gb_st_image_rd != NULL) delete gb_st_image_rd;
   gb_st_image_rd = NULL;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_StatisticsReset(void)
{
   if (gb_st_server_send_data != NULL) gb_st_server_send_data->Reset();
   if (gb_st_server_recv_data != NULL) gb_st_server_recv_data->Reset();
   if (gb_st_client_send_data != NULL) gb_st_client_send_data->Reset();
   if (gb_st_client_recv_data != NULL) gb_st_client_recv_data->Reset();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ServerSendData(char* data)
{
   if (gb_st_server_send_data != NULL) strcpy(data, gb_st_server_send_data->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ServerReceiveData(char* data)
{
   if (gb_st_server_recv_data != NULL) strcpy(data, gb_st_server_recv_data->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ClientSendData(char* data)
{
   if (gb_st_client_send_data != NULL) strcpy(data, gb_st_client_send_data->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ClientReceiveData(char* data)
{
   if (gb_st_client_recv_data != NULL) strcpy(data, gb_st_client_recv_data->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_EthernetData(char* data)
{
   if (gb_st_ethernet_data != NULL) strcpy(data, gb_st_ethernet_data->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_TimesRate_EthernetData(char* data)
{
   if (gb_st_ethernet_data != NULL) strcpy(data, gb_st_ethernet_data->GetTimesRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ImageAcq(char* data)
{
   if (gb_st_image_acq != NULL) strcpy(data, gb_st_image_acq->GetDataRateString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_TimeOn_ImageAcq(char* data)
{
   if (gb_st_image_rd != NULL) strcpy(data, gb_st_image_acq->GetElapsedTimeOnString().c_str());
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void UT_DataRate_ImageRead(char* data)
{
   if (gb_st_image_rd != NULL) strcpy(data, gb_st_image_rd->GetDataRateString().c_str());
}
