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
void Game_State14_BattleNow(void);
s32 Game_RunEnding(void);
void Game_RunPrizeAward(void);
void Game_State15_Run(void);


s32 Game_CheckBootCodeForState(s32 arg0);

#endif // _69F70_H_
