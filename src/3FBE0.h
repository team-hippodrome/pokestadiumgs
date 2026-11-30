#ifndef _3FBE0_H_
#define _3FBE0_H_

#include "global.h"

#ifdef VERSION_US

typedef union unk_func_8003F5AC {
    struct {
        /* 0x00 */ s16 unk_00;
        /* 0x02 */ s8 unk_02;
        /* 0x03 */ s8 unk_03;
    };
    u32 raw;
} unk_func_8003F5AC;

typedef struct unk_func_8003F5AC_arg1 {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 unk_01[5];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x2C];
    /* 0x34 */ s8 unk_34[0xC];
    /* 0x40 */ s8 unk_40[0x10];
} unk_func_8003F5AC_arg1;

typedef union { struct { s16 value; s16 pad; }; u32 raw; } SizeResult;

#endif


/* Function prototypes */
#ifdef VERSION_US
unk_func_8003F5AC * func_8003F5AC(unk_func_8003F5AC *arg0, unk_func_8003F5AC_arg1 *arg1);
#endif

#endif // _3FBE0_H_
