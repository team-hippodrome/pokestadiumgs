#include "global.h"
#include "69650.h"
#include "26CC0.h"
#include "35D60.h"
#include "3280.h"
#include "65820.h"
extern void _bzero(void *, s32);


/*
 * If arg0 is not NULL, zeroes 0x5C bytes at arg0, sets unk_00 to 0 and copies a Copy9Layout from arg1 into unk_04.
 * Called by FreeBattle_RunRules (same file).
 */
void func_80068A50(void *arg0, void *arg1) {
    if (arg0 != NULL) {
        _bzero(arg0, 0x5C);
        ((unk_func_80068A50 *)arg0)->unk_00 = 0;
        ((unk_func_80068A50 *)arg0)->unk_04 = *(Copy9Layout *)arg1;
    }
}

extern s32 BattleSetup_SetModeCode(u16);
extern s32 BattleSetup_SetRoom(s32);
/*
 * Selects a (id, level) pair from a switch on arg0 (case 0 gives id 0x200; cases 1-3 give id 0x202 with level 1-3).
 * Default id 0xFFFF and level 4. Called by func_80068B78 (same file) with the unk_44 field of its argument.
 */
void func_80068AB0(u32 arg0) {
    u16 id = 0xFFFF;
    s16 level = 4;

    switch (arg0) {
    case 0:
        id = 0x200;
        break;
    case 1:
        id = 0x202;
        level = 1;
        break;
    case 2:
        id = 0x202;
        level = 2;
        break;
    case 3:
        id = 0x202;
        level = 3;
        break;
    case 4:
        id = 0x202;
        break;
    case 5:
        id = 0x220;
        break;
    case 7:
        id = 0x201;
        level = 1;
        break;
    case 8:
        id = 0x201;
        level = 2;
        break;
    case 9:
        id = 0x201;
        level = 3;
        break;
    case 10:
        id = 0x201;
        break;
    case 12:
    case 13:
        id = 0x203;
        break;
    case 14:
        id = 0x210;
        break;
    }
    BattleSetup_SetModeCode(id);
    BattleSetup_SetRoom(level);
}


extern void BattleSetup_SetRules(s32);
extern void BattleSetup_SetCustomRules(void *);
extern void func_8006ABD8(void *);
extern void func_8006AC28(s32);
extern void BattleSetup_SetStage(u32);
extern s32 BattleSetup_GetModeCode(void);
extern s32 BattleSetup_GetRoom(void);
extern s32 BattleSetup_IsRound2(void);
extern void BattleSetup_SetTrainerSet(u16, s32, s32);

/*
 * Builds a scene configuration from the default block D_8009DF30 and the fields of arg0, calling func_80068AB0 with arg0->unk_44
 * and then BattleSetup_SetRules or BattleSetup_SetCustomRules.
 * Called by FreeBattle_RunRules (same file).
 */
void func_80068B78(Unk68B78 *arg0) {
    SceneConfig69650 sp38;
    s32 var_a1;
    u16 temp_s0;

    sp38 = *(SceneConfig69650 *)&D_8009DF30;
    func_80068AB0(arg0->unk_44);
    if (arg0->unk_44 != 0xE) {
        BattleSetup_SetRules(arg0->unk_44);
    } else {
        BattleSetup_SetCustomRules(arg0->unk_10);
    }
    var_a1 = 0;
    if (arg0->bf_08) {
        var_a1 = 1;
        sp38.unk_00 = arg0->unk_54;
        sp38.unk_04 = arg0->unk_55;
        sp38.unk_08 = arg0->unk_56;
        sp38.unk_0C = arg0->unk_57;
        if (sp38.unk_08 == -1) {
        }
    } else {
        sp38.unk_00 = arg0->unk_54;
        sp38.unk_04 = arg0->unk_56;
        sp38.unk_08 = -2;
        sp38.unk_0C = -2;
    }
    func_8006ABD8(&sp38);
    func_8006AC28(var_a1);
    BattleSetup_SetStage(arg0->bf_00);
    func_80064CB8(0);
    func_80064CD0(arg0->bf_05);
    temp_s0 = BattleSetup_GetModeCode();
    BattleSetup_SetTrainerSet(temp_s0, BattleSetup_GetRoom(), BattleSetup_IsRound2());
}

extern u8 D_81600000[];
extern u8 D_81800000[];
extern u8 fragment4_ROM_START[];
extern u8 fragment5_ROM_START[];
extern u8 fragment11_ROM_START[];
extern u8 fragment12_ROM_START[];
extern void Fragment_Load(s32, void *, void *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, u32, void *);
/* Runs the Free Battle rules screen (fragment 6) on a 0x5C-byte copy of the
 * battle setup and returns its result. */
s32 FreeBattle_RunRules(void *arg0) {
    s32 var_v1;
    s32 sp2C;
    void *temp_v0;
    temp_v0 = main_pool_alloc(0x5C, 0);
    func_80068A50(temp_v0, arg0);
    Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment12_ROM_START);
    Fragment_Load((((u32)D_81800000 & 0x0FF00000) >> 20) - 0x10, fragment4_ROM_START, fragment5_ROM_START);
    Fragment_Load((((u32)D_81700000 & 0x0FF00000) >> 20) - 0x10, fragment18_ROM_START, fragment19_ROM_START);
    Fragment_LoadAndCall((((u32)D_83100000 & 0x0FF00000) >> 20) - 0x10, fragment6_ROM_START, fragment7_ROM_START, 0, temp_v0);
    var_v1 = 1;
    *(Copy9Layout *)arg0 = ((unk_func_80068A50 *)temp_v0)->unk_04;
    if ((((unk_func_80068A50 *)temp_v0)->unk_58 & 1) != 0) {
        var_v1 = 0;
    } else {
        var_v1 = 1;
    }
    if (var_v1 != 0) {
        sp2C = var_v1;
        func_80068B78(temp_v0);
    }
    return var_v1;
}


extern u8 fragment15_ROM_START[];
extern u8 fragment27_ROM_START[];
extern u8 fragment82_ROM_START[];

extern SceneContext69650 *BattleScene_ResetParticipantModelFlags(s32);
extern void BattleSetup_ResetTeamEntry(void);
extern void *BattleSetup_BuildTeamEntryArgs(void);
extern s32 func_8006C58C(void);
extern void BattleSetup_SetBattleIndex(s32);
extern void BattleSetup_SetBattleCount(s32);
extern void BattleSetup_ApplyPrepTeams(void);
extern void *BattleSetup_BuildOrderSelectArgs(void);
extern s32 BattleSetup_GetStage(void);
extern s32 BattleSetup_GetRules(void);
extern s32 func_8006A51C(s32);
extern void Audio_RequestIfChanged(s32);
extern void *BattleSetup_BuildBattleArgs(void);
extern u8 *func_8006C644(void);
extern s32 func_8006A328(u16);
extern s32 func_8006A2F8(u16);
extern void func_8006A2EC(void);

/* Game state 16: Free Battle. Runs the rules screen, team entry, battle prep,
 * battle order select and the battle engine in a loop. */
void Game_State16_FreeBattle(void) {
    s32 state;
    void *sp90;
    void *sp8C;
    u8 *sp88;
    u32 var_fp;
    s32 i;
    SceneContext69650 *context;
    s32 temp_s0;
    s32 pad74;
    s32 pad70;
    Copy9Layout sp64;
    s32 pad60;
    s16 sp5C[2];

    state = 0xA;
    var_fp = 1;
    for (i = 0; i < 2; i++) {
        sp5C[i] = 0;
    }
    main_pool_push_state(0x62747063);
    context = BattleScene_ResetParticipantModelFlags(0);
    do {
        main_pool_push_state(0x62746C70);
        switch (state) {
        case 10:
            Audio_SetModeBlocking(7, 0, 0);
            if (var_fp != 0) {
                var_fp = 0;
                _bzero(&sp64, sizeof(Copy9Layout));
            }
            BattleSetup_ResetTeamEntry();
            if (FreeBattle_RunRules(&sp64) != 0) {
                if ((BattleSetup_GetModeCode() & 0xFF) != 2U) {
                    state = 3;
                } else {
                    state = 4;
                }
                for (i = 0; i < 2; i++) {
                    sp5C[i] = 0;
                }
            } else {
                state = 0;
            }
            break;
        case 3:
            Audio_SetModeBlocking(7, 0, 0);
            sp90 = BattleSetup_BuildTeamEntryArgs();
            if (sp90 != NULL) {
                Fragment_Load((((u32)D_81700000 & 0x0FF00000) >> 20) - 0x10, fragment18_ROM_START, fragment19_ROM_START);
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment11_ROM_END);
                if (Fragment_LoadAndCall((((u32)D_81300000 & 0x0FF00000) >> 20) - 0x10, fragment14_ROM_START, fragment15_ROM_START, 0, sp90) != 1) {
                    state = 0xA;
                } else {
                    state = 4;
                }
            }
            break;
        case 4:
            Audio_SetModeBlocking(9, 0, 0);
            state = 5;
            if (func_8006C58C() != 0) {
                Fragment_Load((((u32)D_84300000 & 0x0FF00000) >> 20) - 0x10, fragment81_ROM_START, fragment82_ROM_START);
                Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10, fragment20_ROM_START, fragment21_ROM_START, 1U, context->unk_2C);
                BattleSetup_SetBattleIndex(context->unk_2C->unk_88);
                BattleSetup_SetBattleCount(context->unk_2C->unk_8A);
                if ((BattleSetup_GetModeCode() & 0xFF) == 2U) {
                    BattleSetup_ApplyPrepTeams();
                }
            }
            break;
        case 5:
            sp8C = BattleSetup_BuildOrderSelectArgs();
            if (sp8C != NULL) {
                Fragment_Load((((u32)D_84200000 & 0x0FF00000) >> 20) - 0x10, fragment80_ROM_START, fragment81_ROM_START);
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment11_ROM_END);
                if (Fragment_LoadAndCall((((u32)D_81400000 & 0x0FF00000) >> 20) - 0x10, fragment12_ROM_START, fragment13_ROM_START, 0, sp8C) != 1) {
                    state = 3;
                } else {
                    state = 6;
                }
            }
            break;
        case 6:
            Audio_SelectStageAudioConfig(BattleSetup_GetStage());
            state = 8;
            Audio_SetModeBlocking(8, func_8006A51C(BattleSetup_GetRules()), 0xA);
            Audio_RequestIfChanged(0x5A);
            Fragment_Load((((u32)D_81100000 & 0x0FF00000) >> 20) - 0x10, fragment27_ROM_START, fragment28_ROM_START);
            temp_s0 = BattleSetup_GetStage();
            Fragment_LoadAndCall((((u32)D_84100000 & 0x0FF00000) >> 20) - 0x10, fragment79_ROM_START, fragment80_ROM_START, temp_s0, BattleSetup_BuildBattleArgs());
            break;
        case 8:
            Audio_SetModeBlocking(0xA, 0, 0);
            sp88 = func_8006C644();
            if (sp88 != NULL) {
                for (i = 0; i < 2; i++) {
                    ((s16 *)(sp88 + US_JP(0x900, 0x8A0)))[i] = sp5C[i];
                }
                temp_s0 = Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10, fragment20_ROM_START, fragment21_ROM_START, 2U, context->unk_2C);
                for (i = 0; i < 2; i++) {
                    sp5C[i] = ((s16 *)(sp88 + US_JP(0x900, 0x8A0)))[i];
                }
                func_8006A328(2);
                switch (temp_s0) {
                case 1:
                case 2:
                    state = 4;
                    func_8006A2F8(2);
                    break;
                case 5:
                    state = 0xA;
                    var_fp = 1;
                    break;
                default:
                    state = 0;
                    break;
                }
            }
            break;
        }
        main_pool_pop_state(0x62746C70);
    } while (state != 0);
    func_8006A2EC();
    main_pool_pop_state(0x62747063);
    Game_SetState(3);
}
