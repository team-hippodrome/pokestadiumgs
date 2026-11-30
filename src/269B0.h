#ifndef _269B0_H_
#define _269B0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u32 top : 1;
    u32 mode : 3;
    u32 clr : 2;
    u32 en0 : 1;
    u32 en1 : 1;
    u32 low : 24;
} unk_D_800D1930;

#endif

#endif // _269B0_H_
