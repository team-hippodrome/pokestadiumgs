#ifndef _62E0_H_
#define _62E0_H_

#include "global.h"


typedef struct {
    u8 pad0[4];
    u16 width;
    u16 *buf;
} struct_80001FE4;


/* Function prototypes */
void SoftReset_ClearLines320(u16* buf);
void SoftReset_ClearLines640(u16* buf);
void func_800057DC(void);
void func_800058B4(UNUSED void *arg0);
void SoftReset_CreateThread(void);

#endif // _62E0_H_
