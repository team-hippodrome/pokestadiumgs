#ifndef _71E10_H_
#define _71E10_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {u8 pad[0x1D];u8 value;u8 rest[0x3A];} R;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80071210(u8 *arg0);
s32 func_80071230(u8 *arg0);
s32 func_80071250(u8 *arg0);
s32 func_8007126C(s32 arg0, s32 arg1, s32 arg2);
s32 func_800712DC(s32 arg0, void *arg1);
s32 func_8007131C(R *arg0);
s32 func_800714E8(void *rules, R *roster);
s32 func_80071890(void *arg0, s32 arg1);
s32 func_800718B8(s32 arg0);
s32 func_800718E4(u8 *arg0);
s16 func_80071914(void *arg0);
#endif

#endif // _71E10_H_
