#include "global.h"
#include "65E20.h"
#include "3280.h"
#include "65820.h"
#include "71E10.h"
#include "72C30.h"
#include "26CC0.h"
#include "35D60.h"
extern void _bzero(void *, s32);


/* mkdraft:Title_RunSceneCommand begin */
extern u8 D_82E00000[];
extern u8 D_83400000[];
extern u8 fragment27_ROM_START[];
extern u8 fragment67_ROM_START;
extern u8 fragment68_ROM_START;
extern SceneFragmentEntry Fragment_Load(s32, u8 *, u8 *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, u32, u32);
extern void Audio_RequestIfChanged(s32);
extern u32 BattleSetup_CreateDemoSceneArgs(void);


/* Runs the scene that a title screen command selects (case `arg0`, argument
 * `arg1`), each in its own 'dbug' pool state.
 * Only reached when the title screen returns debug-menu mode (low byte == 2). */
void Title_RunSceneCommand(u32 arg0, s32 arg1) {
    /* FAKE: single-use pointer copy. It claims a 4-byte home in this frame; without it the
       frame shifts and the diff scores 60. */
    u8 *D_81100000_ptr = D_81100000;
    s32 sp38;       /* scene arguments; +0x9D4 and +0x9D8 are written in case 1 */
    s32 sp34;       /* main_pool_alloc(0x490) block; +0x3B8 is stored into sp38+0x9D8 */
    s16 sp30[2];    /* case 11 clears halfword 0, then fragment 58 receives the address */
    s32 sp2C;       /* case 13 clears all 4 bytes, then fragment 66 receives the address */
    s16 sp24[3];    /* case 18 (JP: 19) sets 1, 1, 0, then fragment 1 receives the address */
    s32 temp_v0;

    main_pool_push_state(0x64627567);
    switch (arg0) {
    case 0:
        Game_SetState(0xC);
        break;
    case 1:
        Audio_SelectStageAudioConfig((u16) arg1);
        Audio_SetModeBlocking(8, 0, 1);
        Audio_RequestIfChanged(3);
        sp38 = main_pool_alloc(US_JP(0x9DC, 0x97C), 0);
        _bzero((void *) sp38, US_JP(0x9DC, 0x97C));
        sp34 = main_pool_alloc(US_JP(0x490, 0x480), 0);
        _bzero((void *) sp34, US_JP(0x490, 0x480));
        ((unk_func_80065220 *)sp38)->unk_9D8 = (void *)(sp34 + US_JP(0x3B8, 0x3A8));
        ((unk_func_80065220 *)sp38)->unk_9D4 = BattleRules_GetPreset(0xC);
        Fragment_Load(((u32) ((s32) D_81100000_ptr & 0x0FF00000) >> 20) - 0x10,
            fragment27_ROM_START, fragment28_ROM_START);
        Fragment_LoadAndCall(((u32) ((s32) D_84100000 & 0x0FF00000) >> 20) - 0x10,
            fragment79_ROM_START, fragment80_ROM_START, (u32) arg1, (u32) sp38);
        Audio_SetModeBlocking(1, 0, 0);
        break;
    case 2:
        Game_SetState(5);
        break;
    case 3:
        Game_SetState(6);
        break;
    case 4:
        Game_SetState(8);
        break;
    case 5:
        Game_SetState(9);
        break;
    case 6:
        Game_SetState(0x13);
        break;
    case 7:
        Fragment_Load(((u32) ((s32) D_8AC00000 & 0x0FF00000) >> 20) - 0x10,
            fragment43_ROM_START, fragment44_ROM_START);
        Fragment_LoadAndCall(((u32) ((s32) D_8AE00000 & 0x0FF00000) >> 20) - 0x10,
            fragment46_ROM_START, fragment47_ROM_START, 0U, 0U);
        break;
    case 8:
        Game_SetState(0xA);
        break;
    case 9:
        Game_SetState(4);
        break;
    case 10:
        Audio_SetModeBlocking(2, 0, 0);
        Fragment_LoadAndCall(((u32) ((s32) &D_82900000 & 0x0FF00000) >> 20) - 0x10,
            &fragment67_ROM_START, &fragment68_ROM_START, 4U, 0U);
        break;
    case 11:
        Audio_SetModeBlocking(0xC, 0, 0);
        Fragment_Load(((u32) ((s32) D_87F00000 & 0x0FF00000) >> 20) - 0x10,
            fragment64_ROM_START, fragment65_ROM_START);
        sp30[0] = 0;
        Fragment_LoadAndCall(((u32) ((s32) &D_83400000 & 0x0FF00000) >> 20) - 0x10,
            fragment58_ROM_START, fragment59_ROM_START, 0U, (u32) sp30);
        break;
    case 12:
        Audio_SetModeBlocking(0xA, 0, 0);
        temp_v0 = BattleSetup_CreateDemoSceneArgs();
        if (temp_v0 != 0) {
            Fragment_LoadAndCall(((u32) ((s32) &D_82900000 & 0x0FF00000) >> 20) - 0x10,
                &fragment67_ROM_START, &fragment68_ROM_START, 1U, temp_v0);
        }
        break;
    case 13:
        _bzero(&sp2C, 4);
        Audio_SetModeBlocking(0xD, 0, 0);
        Fragment_LoadAndCall(((u32) ((s32) &D_82E00000 & 0x0FF00000) >> 20) - 0x10,
            fragment66_ROM_START, &fragment67_ROM_START, 0U, (u32) &sp2C);
        break;
#ifdef VERSION_JP
    case 14:
        Fragment_Load(((u32) ((s32) D_81600000 & 0x0FF00000) >> 20) - 0x10,
            fragment11_ROM_START, fragment12_ROM_START);
        Fragment_Load(((u32) ((s32) D_81800000 & 0x0FF00000) >> 20) - 0x10,
            fragment4_ROM_START, fragment5_ROM_START);
        Fragment_LoadAndCall(((u32) ((s32) D_82F00000 & 0x0FF00000) >> 20) - 0x10,
            fragment8_ROM_START, fragment9_ROM_START, 0U, 0U);
        break;
#endif
    case US_JP(14, 15):
        Game_SetState(0x12);
        break;
    case US_JP(15, 16):
        Audio_SetModeBlocking(0xD, 0, 0);
        Fragment_LoadAndCall(((u32) ((s32) &D_82900000 & 0x0FF00000) >> 20) - 0x10,
            &fragment67_ROM_START, &fragment68_ROM_START, 2U, 0U);
        break;
    case US_JP(16, 17):
        Audio_SetModeBlocking(7, 0, 0);
        Fragment_LoadAndCall(((u32) ((s32) &D_82900000 & 0x0FF00000) >> 20) - 0x10,
            &fragment67_ROM_START, &fragment68_ROM_START, 3U, 0U);
        break;
    case US_JP(17, 18):
        Audio_SetModeBlocking(0xC, 0, 0);
        Fragment_Load(((u32) ((s32) D_81A00000 & 0x0FF00000) >> 20) - 0x10,
            fragment3_ROM_START, fragment4_ROM_START);
        Fragment_Load(((u32) ((s32) D_87F00000 & 0x0FF00000) >> 20) - 0x10,
            fragment64_ROM_START, fragment65_ROM_START);
        Fragment_LoadAndCall(((u32) ((s32) D_83300000 & 0x0FF00000) >> 20) - 0x10,
            fragment57_ROM_START, fragment58_ROM_START, 0U, 0U);
        break;
    case US_JP(18, 19):
        sp24[0] = 1;
        sp24[1] = 1;
        sp24[2] = 0;
        Audio_ResetModeSelector();
        Audio_SetModeBlocking(0xA, 0, 0);
        Fragment_Load(((u32) ((s32) D_87F00000 & 0x0FF00000) >> 20) - 0x10,
            fragment64_ROM_START, fragment65_ROM_START);
        Fragment_LoadAndCall(((u32) ((s32) D_83500000 & 0x0FF00000) >> 20) - 0x10,
            fragment1_ROM_START, fragment2_ROM_START, 0U, (u32) sp24);
        break;
    }
    main_pool_pop_state(0x64627567);
}
/* mkdraft:Title_RunSceneCommand end */

extern void func_800354B4(s32, s32, s32);
extern s32 Fragment_LoadAndCall(s32, void *, void *, u32, u32);
extern u8 fragment17_ROM_START;
/* Sets audio mode 1, then loads and runs the title screen (fragment 16, src/fragments/title_screen) and returns its
 * command word: low byte 1 runs the attract demos, 2 runs scene (byte 1, byte 2), anything else starts the main menu
 * (Game_State01_TitleLoop). */
s32 Game_RunTitleScreen(void) {
    func_800354B4(1, 0, 0);
    Audio_RequestIfChanged(0x24);
    return Fragment_LoadAndCall(((u32)((s32)&D_82000000 & 0x0FF00000) >> 20) - 0x10,
        &fragment16_ROM_START, &fragment17_ROM_START, 0, 0);
}

extern unk_D_8009DEA4 D_8009DEA4;

/* Attract mode battle: builds a battle record with one of six demo team choices
 * (picked by `arg0`) and runs the battle engine with it.
 * pj64 (Dec 20 hunt on a382167): hit during the Title Screen attract demo battle, called from Title_RunAttractDemo+0x28. */
void Title_RunDemoBattle(u32 arg0) {
    u8 *record;
    u8 *buffer;
    s32 selection;
    unk_D_8009DEA4 choices = D_8009DEA4;

    buffer = (u8 *)(u32)main_pool_alloc(US_JP(0x490, 0x480), 0);
    _bzero(buffer, US_JP(0x490, 0x480));
    record = (u8 *)(u32)main_pool_alloc(US_JP(0x9DC, 0x97C), 0);
    _bzero(record, US_JP(0x9DC, 0x97C));
    ((unk_func_80065220 *)record)->unk_9C3 = 1;
    ((unk_func_80065220 *)record)->unk_9D8 = buffer + US_JP(0x3B8, 0x3A8);
    ((unk_func_80065220 *)record)->unk_9D4 = BattleRules_GetPreset(12);
    selection = choices.values[arg0 % 6U];
    Audio_SelectStageAudioConfig(selection);
    Audio_SetModeBlocking(8, 19, 0);
    Audio_RequestIfChanged(90);
    Fragment_Load(((u32)((s32)D_81100000 & 0x0FF00000) >> 20) - 16,
        fragment27_ROM_START, fragment28_ROM_START);
    Fragment_Load(((u32)((s32)D_84400000 & 0x0FF00000) >> 20) - 16,
        fragment86_ROM_START, fragment87_ROM_START);
    Fragment_LoadAndCall(((u32)((s32)D_84100000 & 0x0FF00000) >> 20) - 16,
        fragment79_ROM_START, fragment80_ROM_START, selection, (u32)record);
}

/* Runs attract demo `arg0`: even numbers run a demo battle, odd numbers a
 * mini-game demo; every third mini-game demo is followed by the boot sequence.
 * pj64 (Dec 20 hunt on a382167): hit letting the Title Screen sit idle until the attract demo battle launched. */
void Title_RunAttractDemo(u32 arg0) {
    s32 temp_v0;
    temp_v0 = arg0 & 1;
    switch (temp_v0) {
    case 0:
        Title_RunDemoBattle(arg0 >> 1);
        Audio_ResetRequestId();
        return;
    case 1:
        func_800354B4(6, 0, 0);
        Game_State10_MiniGames(1);
        Audio_ResetRequestId();
        if (((arg0 >> 1) % 3U) == 2) {
            func_800354B4(0, 0, 0);
            Game_State17_Boot();
        }
        return;
    }
}


/* Game state 1: runs the title screen and acts on its command word (low byte
 * 1: attract demo, 2: scene command, else main menu) until the state changes. */
void Game_State01_TitleLoop(void) {
    u16 iteration = 0;
    u32 command;
    u32 high_byte;
    u32 middle_byte;
    u32 low_byte;

    while (Game_GetState() == 1) {
        command = Game_RunTitleScreen();
        low_byte = command & 0xFF;
        middle_byte = (command >> 8) & 0xFF;
        high_byte = (command >> 16) & 0xFF;
        D_8009DEA0 = high_byte;
        main_pool_push_state('loop');
        switch (low_byte) {
        case 2:
            Title_RunSceneCommand(middle_byte, high_byte);
            Audio_ResetRequestId();
            break;
        case 1:
            Title_RunAttractDemo(iteration);
            iteration++;
            break;
        default:
            Game_SetState(2);
            break;
        }
        main_pool_pop_state('loop');
    }
}
