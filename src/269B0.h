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
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u32 unk_0C;
} unk_D_800D1930;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 pad_08[8];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
} unk_D_800D1910;

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
} unk_D_800D1940;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} unk_D_800D1980;



s32 Audio_RenderNextBuffer(s32 arg0, s32 samples, s32 initialize, s32 arg3);
void Audio_InitializeBufferMemory(void *buffer);
void Audio_PlayGbCry(u32 arg0);

#endif // _269B0_H_
