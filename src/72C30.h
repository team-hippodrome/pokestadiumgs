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
    u16 unk_02;
} unk_func_800720A8_1;

typedef struct unk_func_800720A8_2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[18];
    /* 0x16 */ unk_func_800720A8_1 unk_16;
} unk_func_800720A8_2;

typedef struct unk_func_800720A8 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ unk_func_800720A8_2 unk_08[4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s16 unk_6C;
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 pad_6F[1];
} unk_func_800720A8;

typedef struct unk_D_801291E0 {
    /* 0x0000 */ u8 pad_0000[0x14];
    /* 0x0014 */ s16 unk_0014;
    /* 0x0016 */ u8 pad_0016[US_JP(0x6B8, 0x670) - 0x16];
    /* 0x06B8 */ struct {
        u32 unk_00;
        u8 pad_04[US_JP(0x6BC, 0x674)];
    } unk_06B8[3];
    /* 0x1AF8 */ u8 pad_1AF8[US_JP(0x2180 - 0x1AF8, 0x2018 - 0x19D8)];
    /* 0x2180 */ u8 unk_2180;
    /* 0x2181 */ u8 unk_2181;
    /* 0x2182 */ u8 unk_2182;
    /* 0x2183 */ u8 unk_2183;
    /* 0x2184 */ s32 unk_2184;
    /* 0x2188 */ unk_func_800720A8 unk_2188;
    /* 0x21F8 */ s32 unk_21F8[4];
} unk_D_801291E0;

typedef struct unk_D_8012B3E8 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ u8 pad_03[11];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 pad_10[4];
    /* 0x14 */ u8 unk_14;
} unk_D_8012B3E8;


/* Function prototypes */
void Minigame_ProcessPlayerEvents(u8 *arg0, u8 arg1, s32 arg2);
void Minigame_UpdateControllerState(u8 *arg0, u8 arg1);
void Minigame_ResetRecord(unk_func_800720A8 *arg0);
void Minigame_SetPlayerMask(s8 arg0);
void Minigame_ResetPlayerSubstate(s32 *arg0);
void Minigame_InitSessionState(u8 *arg0);
void Minigame_SetModeDefaults(u8 *arg0);
void Minigame_MapControllerButtons(u8 *arg0, u8 *arg1);
void Minigame_UpdatePlayerCounters(void);
void Minigame_SetupQuizConfig(u8 *arg0);
void func_80072738_padding(void);
void Minigame_ProcessInput(u8 *arg0);
void Minigame_ResetControllerPoll(u8 *arg0);
void Minigame_ResetRoundPlayers(u8 *arg0);
void Game_State10_MiniGames(s32 arg0);


void Minigame_SetupTiebreakerQuizConfig(u8 *arg0, u8 *arg1, s32 arg2);

#endif // _72C30_H_
