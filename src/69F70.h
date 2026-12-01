#ifndef _69F70_H_
#define _69F70_H_

#include "global.h"
#include "68F90.h"


typedef struct SceneConfig69900 { s32 words[4]; } SceneConfig69900;

typedef struct SceneContext69900 {
    u8 unk_00[0x2C];
    unk_func_800684F0_2C *unk_2C;
} SceneContext69900;


/* Function prototypes */
void func_80069370(void);
s32 func_800697B8(void);
void func_80069868(void);
void func_80069900(void);


s32 func_80069750(s32 arg0);

#endif // _69F70_H_
