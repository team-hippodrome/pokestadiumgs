#ifndef _674D0_H_
#define _674D0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct SceneConfig674D0 {
    s32 words[4];
} SceneConfig674D0;

typedef struct SceneContext674D0 {
    u8 unk_00[0x2C];
    void *unk_2C;
} SceneContext674D0;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_800668D0(s32 a);
s32 func_80066924(s32 arg0);
s32 func_8006694C(u16 arg0, UNUSED s32 arg1);
s32 func_800669C4(s32 arg0, u32 *arg1);
void func_80066D24(void);
#endif

#endif // _674D0_H_
