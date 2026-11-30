#ifndef _68F90_H_
#define _68F90_H_

#include "global.h"

#ifdef VERSION_US

typedef struct SceneConfig68F90 { s32 words[4]; } SceneConfig68F90;

typedef struct SceneContext68F90 {
    u8 unk_00[0x1C];
    void *unk_1C;
    u8 unk_20[0x0C];
    void *unk_2C;
    u8 unk_30[4];
    void *unk_34;
} SceneContext68F90;

typedef struct SceneSub68F90 {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 unk_0C[0x8C];
    s16 unk_88;
    s16 unk_8A;
} SceneSub68F90;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80068464(u8 *arg0);
void func_800684F0(void);
#endif

#endif // _68F90_H_
