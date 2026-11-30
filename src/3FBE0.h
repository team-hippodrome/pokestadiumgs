#ifndef _3FBE0_H_
#define _3FBE0_H_

#include "global.h"

typedef struct unk_func_8003F5AC_arg1 {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 unk_01[5];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x2C];
    /* 0x34 */ s8 unk_34[0xC];
    /* 0x40 */ s8 unk_40[0x10];
} unk_func_8003F5AC_arg1;

typedef union { struct { s16 value; s16 pad; }; u32 raw; } SizeResult;

/* Function prototypes */
ColorAdjustment * func_8003F5AC(ColorAdjustment *arg0, unk_func_8003F5AC_arg1 *arg1);

#endif // _3FBE0_H_
