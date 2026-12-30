//---------------------------------------------------------------------------

#ifndef usb1H
#define usb1H
//---------------------------------------------------------------------------

#include "tad.h"

#define LICENSE_FILE "LICENSE.DAT"
//#define ID_USB  0
#define BASE 0

/* PORT A: Puerto A - I/O                                                     */
typedef union rgPAIO {
    unsigned char BYTE;       /* BYTE Access                                  */
    struct {                  /* BIT  Access                                  */
        unsigned char B0  :1; /* Bit[0]: PA0                                  */
        unsigned char DIR :3; /* Bit[1:3]: PA1..PA3                           */
        unsigned char B4  :1; /* Bit[4]: PA4                                  */
        unsigned char B5  :1; /* Bit[5]: PA5                                  */
        unsigned char B6  :1; /* Bit[6]: PA6                                  */
        unsigned char B7  :1; /* Bit[7]: PA7                                  */
    } BIT;
} rgPAIO;

/* PORT A: Puerto A - RW                                                      */
typedef union rgPARW {
    unsigned char BYTE;       /* BYTE Access                                  */
    struct {                  /* BIT  Access                                  */
        unsigned char B0  :1; /* Bit[0]: PA0                                  */
        unsigned char DIR :3; /* Bit[1:3]: PA1..PA3                           */
        unsigned char B4  :1; /* Bit[4]: PA4                                  */
        unsigned char B5  :1; /* Bit[5]: PA5                                  */
        unsigned char B6  :1; /* Bit[6]: PA6                                  */
        unsigned char B7  :1; /* Bit[7]: PA7                                  */
    } BIT;
} rgPARW;

/* PORT A: Puerto A - RD                                                      */
typedef union rgPARD {
    unsigned char BYTE;       /* BYTE Access                                  */
    struct {                  /* BIT  Access                                  */
        unsigned char B0  :1; /* Bit[0]: PA0                                  */
        unsigned char DIR :3; /* Bit[1:3]: PA1..PA3                           */
        unsigned char B4  :1; /* Bit[4]: PA4                                  */
        unsigned char B5  :1; /* Bit[5]: PA5                                  */
        unsigned char B6  :1; /* Bit[6]: PA6                                  */
        unsigned char B7  :1; /* Bit[7]: PA7                                  */
    } BIT;
} rgPARD;

extern rgPARW PARW;
extern rgPAIO PAIO;
extern int ID_USB;

#endif
