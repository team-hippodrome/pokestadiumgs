#ifndef _72C30_H_
#define _72C30_H_

#include "global.h"


typedef union unk_func_800720A8_1 {
    u8 unk_00;
    struct {
        u8 unk_00 : 1;
        u8 unk_01 : 1;
        u8 unk_02 : 1;
        u8 unk_03 : 5;
    } unk_01;
} unk_func_800720A8_1;

typedef struct unk_func_800720A8_2 {
    s32 unk_00;
    u8 unk_04[18];
    unk_func_800720A8_1 unk_16;
    u8 unk_17;
} unk_func_800720A8_2;

typedef struct unk_func_800720A8 {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    unk_func_800720A8_2 unk_08[4];
    s32 unk_68;
    u8 unk_6C[2];
    u8 unk_6E;
} unk_func_800720A8;

typedef struct unk_D_8012B3E8 {
    s16 unk_00;
    s8 unk_02;
    u8 pad_03[11];
    u8 unk_0E;
} unk_D_8012B3E8;


/* Function prototypes */
void Minigame_ProcessPlayerEvents(u8 *arg0, u8 arg1, s32 arg2);
void Minigame_UpdateControllerState(u8 *arg0, u8 arg1);
void func_800720A8(unk_func_800720A8 *arg0);
void Minigame_SetPlayerMask(s8 arg0);
void Minigame_ResetPlayerSubstate(s32 *arg0);
void func_80072184(u8 *arg0);
void Minigame_SetModeDefaults(u8 *arg0);
void Minigame_MapControllerButtons(u8 *arg0, u8 *arg1);
void Minigame_UpdatePlayerCounters(void);
void func_80072650(u8 *arg0);
void func_80072738_padding(void);
void Minigame_ProcessInput(u8 *arg0);
void Minigame_ResetControllerPoll(u8 *arg0);
void Minigame_ResetRoundPlayers(u8 *arg0);
void func_800727D4(s32 arg0);


void func_80072264(u8 *arg0, u8 *arg1, s32 arg2);

#endif // _72C30_H_
