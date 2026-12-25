#include "global.h"
#include "674D0.h"
#include "66990.h"
#include "6DDA0.h"
#include "78D0.h"
#include "8470.h"
#include "26CC0.h"
#include "35D60.h"
#include "3280.h"
#include "65820.h"

/*
 * Maps a value to a small index: 1 -> 0, 2 -> 1, 3 -> 3, 4 -> 2; any other value gives 0xFFFF.
 * Called by func_8006694C and Stadium_RunCupSelect (same file).
 */
s32 func_800668D0(s32 a) {
    s32 r = (u32)0xFFFF;

    switch (a) {
    case 1:
        r = 0;
        break;
    case 2:
        r = 1;
        break;
    case 4:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    }

    return r;
}

/*
 * Returns D_8009DEDC[arg0] for arg0 1-4; otherwise returns 0.
 * Called by Stadium_RunCupSelect (same file).
 */
s32 func_80066924(s32 arg0) { s32 result = 0; if (arg0 > 0 && arg0 < 5) { result = D_8009DEDC[arg0]; } return result; }


/*
 * Searches the four entries of D_8009DEF0 and returns the first entry whose func_800668D0 index equals arg0; returns 0 if none matches.
 * Called by Game_State08_Stadium (same file).
 * pj64 (Dec 20 hunt on a382167): hit in scene "dismiss suspend to wc", called from Game_State08_Stadium+0x10C. */
s32 func_8006694C(u16 arg0, UNUSED s32 arg1) {
    s32 i;
    s32 result = 0;

    for (i = 0; i < 4; i++) {
        // FAKE: the mask swaps the bnel operands; diff score 10 without it.
        if (arg0 == (func_800668D0(D_8009DEF0[i]) & 0xFFFFFFFF)) {
            result = D_8009DEF0[i];
            break;
        }
    }
    return result;
}


extern SceneConfig674D0 D_8009DEF8;
extern u8 D_81600000[];

extern u8 fragment11_ROM_START[];
extern u8 fragment12_ROM_START[];
extern u8 fragment15_ROM_START[];
extern u8 fragment27_ROM_START[];
extern u8 fragment67_ROM_START[];
extern u8 fragment68_ROM_START[];
extern u8 fragment82_ROM_START[];

extern s32 func_800082E0(s32, s32, s32, s32, s32, s32);
extern s32 func_8006A328(u16);
extern void BattleSetup_ResetTeamEntry(void);
extern void Audio_RequestIfChanged(s32);
extern void *BattleSetup_CreateCupSelectArgs(s32);
extern void Fragment_Load(s32, void *, void *);
extern u32 Fragment_LoadAndCall(s32, void *, void *, u32, void *);
extern void BattleSetup_SetModeCode(u16);
extern void BattleSetup_SetRoom(s32);
extern u16 BattleSetup_GetModeCode(void);
extern s32 BattleSetup_GetRoom(void);
extern u8 BattleSetup_IsRound2(void);
extern s32 BattleSetup_GetRulesForRoom(u16, s32, s32);
extern void BattleSetup_SetRules(s32);
extern void BattleSetup_SetTrainerSet(u16, s32, s32);
extern void BattleSetup_SetBattleIndex(s32);
extern void func_8006B7D8(s32);
extern void func_8006CAC0(void *);
extern void *BattleSetup_BuildTeamEntryArgs(void);
extern SceneContext674D0 *func_8006A160(s32, void *, void *);
extern void func_8006AC28(s32);
extern void func_8006ABD8(void *);
extern s32 BattleSetup_TestFlags(s32);
extern void BattleSetup_RestoreSuspendData(void *, void *);
extern s32 func_8006C58C(void);
extern void BattleSetup_SetBattleCount(s32);
extern s32 BattleSetup_GetBattleIndex(void);
extern s32 BattleSetup_GetStageForRoom(u16, s32, s32);
extern void BattleSetup_SetStage(s32);
extern void BattleSetup_ApplyPrepTeams(void);
extern void *BattleSetup_BuildOrderSelectArgs(void);
extern s32 BattleSetup_GetStage(void);
extern s32 BattleSetup_GetRules(void);
extern s32 func_8006A51C(s32);
extern void *BattleSetup_BuildBattleArgs(void);
extern u8 *func_8006C644(void);
extern s32 func_8006A2F8(u16);
extern s32 BattleSetup_IsFinalBattle(void);
extern void *BattleSetup_CreateDemoSceneArgs(void);
extern void BattleSetup_FreeDemoSceneArgs(void *);
extern void func_8006A2EC(void);

/* Runs the Cup select screen (fragment 19) with the argument from
 * BattleSetup_CreateCupSelectArgs and stores the selected cup in `arg1`. */
s32 Stadium_RunCupSelect(s32 arg0, u32 *arg1) {
    UNUSED s32 pad54[7];
    s32 sp50;
    s32 sp4C;
    UNUSED s32 pad48;
    void *temp_s3;
    u32 temp_v0;
    s32 temp_s1;
    s32 temp_s0;
    void *temp_s1_ptr;

    sp50 = 0;
    sp4C = 1;
    Gfx_InitDisplayListBuffers(0x18800, 0);
    StageContext_Activate(func_800082E0(1, 0, 2, 0, 2, 1));
    do {
        main_pool_push_state(0x63736C70);
        switch (arg0) {
        case 1:
            func_8006A328(4);
            BattleSetup_ResetTeamEntry();
            Audio_SetModeBlocking(7, 0, 0);
            Audio_RequestIfChanged(0x33);
            temp_s3 = BattleSetup_CreateCupSelectArgs(sp50);
            Fragment_Load((((u32)D_81700000 & 0x0FF00000) >> 20) - 0x10, fragment18_ROM_START, fragment18_ROM_END);
            Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment11_ROM_END);
            temp_v0 = Fragment_LoadAndCall((((u32)D_82300000 & 0x0FF00000) >> 20) - 0x10, fragment19_ROM_START, fragment20_ROM_START, *arg1, temp_s3);
            *arg1 = temp_v0 & 0xFFFF;
            if (temp_v0 != 0) {
                BattleSetup_SetModeCode(func_800668D0(temp_v0 & 0xF));
                BattleSetup_SetRoom(func_80066924(temp_v0 >> 16));
                temp_s1 = BattleSetup_GetModeCode() & 0xFFFF;
                temp_s0 = BattleSetup_GetRoom();
                BattleSetup_SetRules(BattleSetup_GetRulesForRoom(temp_s1, temp_s0, BattleSetup_IsRound2()));
                temp_s1 = BattleSetup_GetModeCode() & 0xFFFF;
                temp_s0 = BattleSetup_GetRoom();
                BattleSetup_SetTrainerSet(temp_s1, temp_s0, BattleSetup_IsRound2());
                if (BattleSetup_GetModeCode() != 2) {
                    arg0 = 3;
                } else {
                    arg0 = 4;
                }
                BattleSetup_SetBattleIndex(0);
                func_8006B7D8(0);
            } else {
                arg0 = 0;
            }
            func_8006CAC0(temp_s3);
            break;
        case 3:
            Audio_SetModeBlocking(7, 0, 0);
            temp_s1_ptr = BattleSetup_BuildTeamEntryArgs();
            if (temp_s1_ptr != NULL) {
                Fragment_Load((((u32)D_81700000 & 0x0FF00000) >> 20) - 0x10, fragment18_ROM_START, fragment18_ROM_END);
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment11_ROM_END);
                if (Fragment_LoadAndCall((((u32)D_81300000 & 0x0FF00000) >> 20) - 0x10, fragment14_ROM_START, fragment15_ROM_START, 0, temp_s1_ptr) != 1) {
                    arg0 = 1;
                    sp50 = 1;
                } else {
                    arg0 = 4;
                }
            }
            break;
        default:
            sp4C = 0;
            break;
        }
        main_pool_pop_state(0x63736C70);
    } while (sp4C != 0);
    StageContext_Deactivate();
    Gfx_FreeDisplayListBuffers();
    return arg0;
}

/* Game state 8: Stadium cups. Runs cup select, battle prep, battle order select,
 * the battles and the demo scenes in a loop. */
void Game_State08_Stadium(void) {
    s32 state;
    UNUSED s32 pad2A8;
    u8 *sp2A4;
    s32 temp_s0;
    u32 sp29C;
    SceneContext674D0 *context;
    UNUSED s32 pad294;
    s32 sp290;
    u8 sp270[0x20];
    u8 sp60[US_JP(0x210, 0x1F8)];
    SceneConfig674D0 config;

    sp29C = 2;
    sp290 = 0;
    config = D_8009DEF8;
    state = 1;
    main_pool_push_state(0x62747063);
    context = func_8006A160(1, sp270, sp60);
    func_8006AC28(0);
    func_8006ABD8(&config);
    if (BattleSetup_TestFlags(4) != 0) {
        BattleSetup_RestoreSuspendData(sp270, sp60);
        BattleSetup_SetRules(BattleSetup_GetRulesForRoom(BattleSetup_GetModeCode(), BattleSetup_GetRoom(), BattleSetup_IsRound2()));
        BattleSetup_SetTrainerSet(BattleSetup_GetModeCode(), BattleSetup_GetRoom(), BattleSetup_IsRound2());
        state = 4;
        sp29C = func_8006694C(BattleSetup_GetModeCode(), BattleSetup_GetRoom());
    }
    do {
        main_pool_push_state(0x62746C70);
        switch (state) {
        case 1:
        case 3:
            state = Stadium_RunCupSelect(state, &sp29C);
            break;
        case 4:
            Fragment_Load((((u32)D_84300000 & 0x0FF00000) >> 20) - 0x10, fragment81_ROM_START, fragment82_ROM_START);
            state = 5;
            Audio_SetModeBlocking(9, 0, 0);
            if (func_8006C58C() != 0) {
                Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10, fragment20_ROM_START, fragment21_ROM_START, 1, context->unk_2C);
                BattleSetup_SetBattleIndex(context->unk_2C->unk_88);
                BattleSetup_SetBattleCount(context->unk_2C->unk_8A);
                BattleSetup_SetStage(BattleSetup_GetStageForRoom(BattleSetup_GetModeCode(), BattleSetup_GetRoom(), BattleSetup_GetBattleIndex()));
                if ((BattleSetup_GetModeCode() & 0xFF) == 2U) {
                    BattleSetup_ApplyPrepTeams();
                }
            }
            break;
        case 5:
            temp_s0 = (s32)BattleSetup_BuildOrderSelectArgs();
            if ((void *)temp_s0 != NULL) {
                Fragment_Load((((u32)D_84200000 & 0x0FF00000) >> 20) - 0x10, fragment80_ROM_START, fragment81_ROM_START);
                state = 6;
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment11_ROM_END);
                Fragment_LoadAndCall((((u32)D_81400000 & 0x0FF00000) >> 20) - 0x10, fragment12_ROM_START, fragment13_ROM_START, 0, (void *)temp_s0);
            }
            break;
        case 6:
            Audio_SelectStageAudioConfig(BattleSetup_GetStage());
            state = 8;
            Audio_SetModeBlocking(8, func_8006A51C(BattleSetup_GetRules()), BattleSetup_GetBattleIndex() + 1);
            Audio_RequestIfChanged(0x5A);
            Fragment_Load((((u32)D_81100000 & 0x0FF00000) >> 20) - 0x10, fragment27_ROM_START, fragment28_ROM_START);
            Fragment_LoadAndCall((((u32)D_84100000 & 0x0FF00000) >> 20) - 0x10, fragment79_ROM_START, fragment80_ROM_START, BattleSetup_GetStage(), BattleSetup_BuildBattleArgs());
            break;
        case 8:
            Audio_SetModeBlocking(0xA, 0, 0);
            sp2A4 = func_8006C644();
            if (sp2A4 != NULL) {
                temp_s0 = Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10, fragment20_ROM_START, fragment21_ROM_START, 2, sp2A4);
                func_8006B7D8(((unk_func_800684F0_2C *)sp2A4)->unk_8C);
                if (func_8006D268(0x102) != 0) {
                    state = 4;
                } else {
                    func_8006A328(2);
                    switch (temp_s0) {
                    case 1:
                    case 6:
                        state = 4;
                        func_8006A2F8(2);
                        break;
                    case 2:
                        if (BattleSetup_IsFinalBattle() != 0) {
                            state = 9;
                        } else {
                            state = 4;
                            BattleSetup_SetBattleIndex(BattleSetup_GetBattleIndex() + 1);
                        }
                        break;
                    case 3:
                    case 4:
                        state = 3;
                        BattleSetup_SetBattleIndex(0);
                        func_8006B7D8(0);
                        if (BattleSetup_TestFlags(4) != 0) {
                            func_8006A328(4);
                            BattleSetup_ResetTeamEntry();
                        }
                        break;
                    case 7:
                        sp290 = 1;
                        state = 0;
                        break;
                    default:
                        state = 0;
                        break;
                    }
                }
            }
            break;
        case 9:
            Audio_ResetModeSelector();
            Audio_SetModeBlocking(0xA, 0, 0);
            temp_s0 = (s32)BattleSetup_CreateDemoSceneArgs();
            if ((void *)temp_s0 != NULL) {
                Fragment_LoadAndCall((((u32)D_82900000 & 0x0FF00000) >> 20) - 0x10, fragment67_ROM_START, fragment68_ROM_START, 1, (void *)temp_s0);
                state = 1;
                BattleSetup_FreeDemoSceneArgs((void *)temp_s0);
                BattleSetup_SetBattleIndex(0);
            }
            break;
        }
        main_pool_pop_state(0x62746C70);
    } while (state != 0);
    func_8006A2EC();
    main_pool_pop_state(0x62747063);
    if (sp290 != 0) {
        Game_SetState(1);
    } else {
        Game_SetState(3);
        StadiumSelect_SetLastDestination(1);
    }
}
