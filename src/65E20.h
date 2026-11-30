#ifndef _65E20_H_
#define _65E20_H_

#include "global.h"

#ifdef VERSION_US

typedef void (*SceneFragmentEntry)(void);

typedef struct unk_D_8009DEA4 {
    s8 values[6];
} unk_D_8009DEA4;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80065220(u32 arg0, s32 arg1);
s32 func_800657B0(void);
void func_80065814(u32 arg0);
void func_80065974(u32 arg0);
void func_80065A18(void);
void Game_State17_Boot(void);
#endif

#endif // _65E20_H_
