#ifndef _66DF0_H_
#define _66DF0_H_

#include "global.h"


typedef struct SceneNode661F0 {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    u8 unk_03;
    void *unk_04;
    void *unk_08;
} SceneNode661F0;

typedef struct SceneConfig661F0 { s32 words[4]; } SceneConfig661F0;

typedef struct SceneContext661F0 {
    u8 unk_00[0x2C];
    void *unk_2C;
    SceneNode661F0 *unk_30;
} SceneContext661F0;


/* Function prototypes */
void Game_State06_Academy(void);

#endif // _66DF0_H_
