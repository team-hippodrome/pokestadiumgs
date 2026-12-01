#ifndef _269B0_H_
#define _269B0_H_

#include "global.h"


typedef struct {
    u32 top : 1;
    u32 mode : 3;
    u32 clr : 2;
    u32 en0 : 1;
    u32 en1 : 1;
    u32 low : 24;
} unk_D_800D1930;



s32 Audio_RenderNextBuffer(s32 arg0, s32 samples, s32 initialize, s32 arg3);
void Audio_InitializeBufferMemory(void *buffer);
void func_80026068(u32 arg0);

#endif // _269B0_H_
