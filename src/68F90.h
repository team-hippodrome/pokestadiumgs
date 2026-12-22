#ifndef _68F90_H_
#define _68F90_H_

#include "global.h"


typedef struct SceneConfig68F90 { s32 words[4]; } SceneConfig68F90;

typedef struct unk_func_80068464_20 {
    /* 0x000 */ u8 pad_000[US_JP(0x423, 0x413)];
    /* 0x423 */ u8 unk_423;
    /* 0x424 */ u8 pad_424[0x64];
    /* 0x488 */ s16 unk_488;
    /* 0x48A */ s16 unk_48A;
} unk_func_80068464_20;

typedef struct unk_func_800684F0_1C {
    /* 0x000 */ u8 pad_000[US_JP(0x9C0, 0x960)];
    /* 0x9C0 */ s8 unk_9C0;
    /* 0x9C1 */ s8 unk_9C1;
} unk_func_800684F0_1C;

typedef struct unk_func_800684F0_2C {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
} unk_func_800684F0_2C;

typedef struct SceneContext68F90 {
    u8 unk_00[0x1C];
    unk_func_800684F0_1C *unk_1C;
    unk_func_80068464_20 *unk_20;
    u8 unk_24[0x08];
    unk_func_800684F0_2C *unk_2C;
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


/* Function prototypes */
s32 func_80068464(u8 *arg0);
void Game_State13_EventBattle(void);


void func_80068390(s32 arg0);

#endif // _68F90_H_
