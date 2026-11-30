#ifndef _41B60_H_
#define _41B60_H_

#include "global.h"

#ifdef VERSION_US

typedef struct unk_func_8004186C {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} unk_func_8004186C;

typedef struct Result_8004B9E0 {
    s32 value;
} Result_8004B9E0;

#endif


/* Function prototypes */
#ifdef VERSION_US
u8 * func_800429D8(s32 arg0, s32 arg1);
#endif

#endif // _41B60_H_
