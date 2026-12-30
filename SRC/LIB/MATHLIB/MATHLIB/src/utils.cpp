// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <limits>
#include <chrono>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "utils.h"
#include "log.h"

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float tic(int mode)
{
	float result = 0;

	static std::chrono::steady_clock::time_point t_start;

	if (mode == 0)
		t_start = std::chrono::high_resolution_clock::now();
	else
	{
		auto t_end = std::chrono::high_resolution_clock::now();
		result = (t_end - t_start).count() * 1E-6;
	}
	return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
float toc(void) 
{ 
	return tic(1); 
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int Round32 (float data)
{
int result, sgn = 1;

	if (data < 0) sgn = -1;
	data *= sgn;

	if (data - (int)data > 0.5 )
		result = (int)((data + 1) * sgn);
	else
		result = (int)(data * sgn);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long Round32u (float data)
{
	if (data < 0) return 0;
	if (data - (int)data > 0.5 )
		return (unsigned long)(data + 1);
	else
		return (unsigned long)data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
short int Round16 (float data)
{
int data_int, sgn = 1;
short int result;
int min_value = numeric_limits<short int>::min();
int max_value = numeric_limits<short int>::max();

	if (data < 0) sgn = -1;
	data *= sgn;

	if (data - (int)data > 0.5 )
		data_int = (int)((data + 1) * sgn);
	else
		data_int = (int)(data * sgn);
   if (data_int < min_value) data_int = min_value;
   if (data_int > max_value) data_int = max_value;
   result = (short int)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short Round16u (float data)
{
int data_int;
unsigned short result;
int max_value = numeric_limits<unsigned short>::max();

	if (data < 0) return 0;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1);
	else
		data_int = (int)data;
   if (data_int > max_value) data_int = max_value;
   result = (unsigned short)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short Round16u_d (double data)
{
int data_int;
unsigned short result;
int max_value = numeric_limits<unsigned short>::max();

	if (data < 0) return 0;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1);
	else
		data_int = (int)data;
   if (data_int > max_value) data_int = max_value;
   result = (unsigned short)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char Round8u (double data)
{
int data_int, sgn = 1;
unsigned char result;
unsigned char min_value = numeric_limits<unsigned char>::min();
unsigned char max_value = numeric_limits<unsigned char>::max();

	if (data < 0) sgn = -1;
	data *= sgn;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1) * sgn;
	else
		data_int = (int)data * sgn;
   if (data_int < min_value) data_int = min_value;
   if (data_int > max_value) data_int = max_value;
   result = (unsigned char)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned char Round8u (float data)
{
int data_int, sgn = 1;
unsigned char result;
unsigned char min_value = numeric_limits<unsigned char>::min();
unsigned char max_value = numeric_limits<unsigned char>::max();

	if (data < 0) sgn = -1;
	data *= sgn;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1) * sgn;
	else
		data_int = (int)data * sgn;
   if (data_int < min_value) data_int = min_value;
   if (data_int > max_value) data_int = max_value;
   result = (unsigned char)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
char Round8 (double data)
{
int data_int, sgn = 1;
char result;
char min_value = numeric_limits<char>::min();
char max_value = numeric_limits<char>::max();

	if (data < 0) sgn = -1;
	data *= sgn;
	if (data - (int)data > 0.5)
		data_int = (int)(data + 1) * sgn;
	else
		data_int = (int)data * sgn;
   if (data_int < min_value) data_int = min_value;
   if (data_int > max_value) data_int = max_value;
   result = (char)data_int;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int RoundUp32 (float f)
{
	if (f-(int)f > 0)
		return (int)(f+1);
	else
		return (int)f;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned short RoundUp16u (float f)
{
	if (f-(int)f > 0)
		return (unsigned short)(f+1);
	else
		return (unsigned short)f;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int RoundDown (float f)
{
	if (f < 0)
	{
		if (f-(int)f > 0)
			return (int)f;
		else
			return (int)(f-1);
	}
	else
		return (int)f;
}
