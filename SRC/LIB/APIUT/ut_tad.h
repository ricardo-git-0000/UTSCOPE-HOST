//---------------------------------------------------------------------------

#ifndef ut_tadH
#define ut_tadH

typedef struct TScanGate
{
	short int *peak_ad_value;
   short int *position_sample;
   unsigned short *start_sample;
   unsigned short *alarm;
} TScanGate;

typedef struct TAcqGate
{
	short int peak_ad_value;
   short int position_sample;
   unsigned short start_sample;
   unsigned short alarm;
} TAcqGate;

#endif
