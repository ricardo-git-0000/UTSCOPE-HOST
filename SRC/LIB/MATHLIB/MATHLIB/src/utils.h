#ifndef utilsH
#define utilsH

float tic(int mode = 0);

float toc(void); 

int Round32 (float data);

unsigned long Round32u (float data);

short int Round16 (float data);

unsigned short Round16u (float data);

unsigned short Round16u_d (double data);

unsigned char Round8u (double data);

unsigned char Round8u (float data);

char Round8 (double data);

int RoundUp32 (float f);

unsigned short RoundUp16u (float f);

int RoundDown (float f);

#endif
