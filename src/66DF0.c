#include "global.h"
#include "66DF0.h"
#include "3280.h"
#include "65820.h"
#include "6AA80.h"
#include "26CC0.h"
#include "35D60.h"
extern void _bzero(void *, s32);


extern SceneConfig661F0 D_8009DED0;
extern void Audio_RequestIfChanged(s32);
extern void *Fragment_Load(s32, void *, void *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, u32, u32);
extern void *func_8006C58C(void);
extern void *func_8006C644(void);
extern u8 fragment27_ROM_START[];
/* Game state 6: Earl's Pokemon Academy, with its shared library (fragment 43)
 * and the academy fragment. */
void Game_State06_Academy(void) {
    u32 state;
    u32 mode;
    SceneContext661F0 *context;
    s32 fragment_a;
    s32 fragment_b;
    s32 fragment_c;
    s32 value;
    u8 work[36];
    SceneConfig661F0 config;
    config = D_8009DED0;
    state = 1;
    mode = 0;
    _bzero(work, sizeof(work));
    main_pool_push_state(0x706D7063);
    context = BattleScene_ResetParticipantModelFlags(0);
    func_8006A1FC((s32)work);
    BattleSetup_SetModeCode(1024);
    BattleSetup_SetBattleCount(1);
    do {
        main_pool_push_state(0x706D6C70);
        switch (state) {
        case 1:
            fragment_a = (((u32)D_8AC00000 & 0x0FF00000) >> 20) - 16;
            fragment_b = (((u32)D_8AF00000 & 0x0FF00000) >> 20) - 16;
            Audio_SetModeBlocking(4, 0, 0);
            Audio_RequestIfChanged(7);
            Fragment_Load(fragment_a, fragment43_ROM_START, fragment43_ROM_END);
            value = Fragment_LoadAndCall(fragment_b, fragment44_ROM_START, fragment44_ROM_END, mode, (u32)context->unk_30);
            switch (value) {
            case 1:
                state = 2;
                mode = 1;
                BattleSetup_SetRules(12);
                BattleSetup_SetRoom(context->unk_30->unk_00 + 25);
                fragment_b = BattleSetup_GetModeCode() & 0xFFFF;
                fragment_a = BattleSetup_GetRoom();
                BattleSetup_SetTrainerSet((u16)fragment_b, fragment_a, BattleSetup_IsRound2());
                BattleSetup_SetBattleIndex(context->unk_30->unk_01);
                func_8006ABD8(&config);
                func_8006AC28(0);
                BattleSetup_SetStage(27);
                break;
            case 2:
                state = 6;
                mode = 2;
                break;
            default:
                state = 0;
                mode = 0;
                break;
            }
            break;
        case 2:
            Audio_SetModeBlocking(9, 0, 0);
            if (func_8006C58C() != NULL) {
                Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 16,
                                     fragment20_ROM_START, fragment20_ROM_END, 1, (u32)context->unk_2C);
                state = 3;
                BattleSetup_ApplyPrepTeams();
            }
            break;
        case 3: {
            void *selected = BattleSetup_BuildOrderSelectArgs();
            if (selected != NULL) {
                fragment_a = (((u32)D_84200000 & 0x0FF00000) >> 20) - 16;
                fragment_b = (((u32)D_81600000 & 0x0FF00000) >> 20) - 16;
                fragment_c = (((u32)D_81400000 & 0x0FF00000) >> 20) - 16;
                Fragment_Load(fragment_a, fragment80_ROM_START, fragment80_ROM_END);
                Fragment_Load(fragment_b, fragment11_ROM_START, fragment11_ROM_END);
                if (Fragment_LoadAndCall(fragment_c, fragment12_ROM_START, fragment12_ROM_END, 0, (u32)selected) != 1) {
                    state = 1;
                    context->unk_30->unk_02 = 1;
                } else {
                    state = 4;
                    context->unk_30->unk_02 = 0;
                }
            }
            break;
        }
        case 4:
            fragment_a = (((u32)D_81100000 & 0x0FF00000) >> 20) - 16;
            fragment_b = (((u32)D_84100000 & 0x0FF00000) >> 20) - 16;
            Audio_SelectStageAudioConfig((u16)BattleSetup_GetStage());
            state = 5;
            Audio_SetModeBlocking(8, 18, 0);
            Audio_RequestIfChanged(90);
            Fragment_Load(fragment_a, fragment27_ROM_START, fragment27_ROM_END);
            value = BattleSetup_GetStage();
            Fragment_LoadAndCall(fragment_b, fragment79_ROM_START, fragment79_ROM_END, value, (u32)BattleSetup_BuildBattleArgs());
            break;
        case 5:
            Audio_SetModeBlocking(10, 0, 0);
            if (func_8006C644() != NULL) {
                Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 16,
                                     fragment20_ROM_START, fragment20_ROM_END, 2, (u32)context->unk_2C);
                state = 1;
            }
            break;
        case 6:
            fragment_a = (((u32)D_87F00000 & 0x0FF00000) >> 20) - 16;
            fragment_b = (((u32)D_8AC00000 & 0x0FF00000) >> 20) - 16;
            fragment_c = (((u32)D_8AB00000 & 0x0FF00000) >> 20) - 16;
            Fragment_Load(fragment_a, fragment64_ROM_START, fragment64_ROM_END);
            state = 1;
            Fragment_Load(fragment_b, fragment43_ROM_START, fragment43_ROM_END);
            Fragment_LoadAndCall(fragment_c, fragment45_ROM_START, fragment45_ROM_END, 0, (u32)work);
            break;
        }
        main_pool_pop_state(0x706D6C70);
    } while (state != 0);
    main_pool_pop_state(0x706D7063);
    Game_SetState(3);
}
