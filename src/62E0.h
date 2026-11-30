#ifndef _62E0_H_
#define _62E0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u8 pad0[4];
    u16 width;
    u16 *buf;
} struct_80001FE4;

#endif


/* Function prototypes */
#ifdef VERSION_US
void SoftReset_ClearLines320(u16* buf);
void SoftReset_ClearLines640(u16* buf);
void func_800057DC(void);
void func_800058B4(UNUSED void *arg0);
void SoftReset_CreateThread(void);
#endif

#endif // _62E0_H_
