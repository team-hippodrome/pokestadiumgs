#ifndef _728D0_H_
#define _728D0_H_

#include "global.h"

typedef struct unk_func_80071E48_arg0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[4];
    /* 0x06 */ u8 pad_06[2];
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 pad_1E[8];
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ char unk_34[US_JP(0x24, 0x20)];
} unk_func_80071E48_arg0; /* size = 0x58 (US), 0x54 (JP) */

typedef struct unk_func_80071E48_arg1 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad_03[1];
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
} unk_func_80071E48_arg1;

/* Function prototypes */
s32 BitArray_Test(s32 arg0, s32 arg1);
void func_80071D98(u8 *arg0, s32 arg1);
void func_80071DD8(s32 arg0);
void Pokemon_FromPresetRecord(u8 *dst, u8 *src);

#endif // _728D0_H_
