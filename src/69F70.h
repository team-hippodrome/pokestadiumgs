#ifndef _69F70_H_
#define _69F70_H_

#include "global.h"

#ifdef VERSION_US

typedef struct SceneConfig69900 { s32 words[4]; } SceneConfig69900;

typedef struct SceneContext69900 {
    u8 unk_00[0x2C];
    void *unk_2C;
} SceneContext69900;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80069370(void);
s32 func_800697B8(void);
void func_80069868(void);
void func_80069900(void);
#endif

#endif // _69F70_H_
