#ifndef _65E20_H_
#define _65E20_H_

#include "global.h"


typedef void (*SceneFragmentEntry)(void);

typedef struct unk_D_8009DEA4 {
    s8 values[6];
} unk_D_8009DEA4;

typedef struct unk_func_80065220 {
    /* 0x000 */ u8 pad_000[US_JP(0x9C3, 0x963)];
    /* 0x9C3 */ u8 unk_9C3;
    /* 0x9C4 */ u8 pad_9C4[0x10];
    /* 0x9D4 */ s32 unk_9D4;
    /* 0x9D8 */ void *unk_9D8;
} unk_func_80065220;


/* Function prototypes */
void Title_RunSceneCommand(u32 arg0, s32 arg1);
s32 Game_RunTitleScreen(void);
void Title_RunDemoBattle(u32 arg0);
void Title_RunAttractDemo(u32 arg0);
void Game_State01_TitleLoop(void);
void Game_State17_Boot(void);

#endif // _65E20_H_
