#ifndef _25B20_H_
#define _25B20_H_

#include "global.h"

typedef struct unk_D_80090AA0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 pad_05[3];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 pad_0D[3];
    /* 0x10 */ u8 unk_10;
} unk_D_80090AA0;


/* Function prototypes */
void func_80024F20(u32 arg0, s32 arg1, s32 arg2);
void func_80025294(u32 arg0, s32 arg1, s32 arg2);
void func_800258F4(s32 arg0);


void func_800251F8(s32 arg0);
void Audio_StopCommandPreset(s32 arg0);
void Audio_SetPreset(s32 preset);

#endif // _25B20_H_
