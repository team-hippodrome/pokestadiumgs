#include "global.h"
#include "fragment13.h"
#include "3280.h"
#include "4CC20.h"
#include "56F90.h"
#include "585D0.h"
#include "78D0.h"
#include "7A50.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "fragments/minigame_shared_math/fragment3.h"
#include "39C70.h"
#include "3FBE0.h"
#include "6670.h"
#include "8470.h"
#include "72540.h"
#include "3A00.h"
#include "40600.h"
#include "audio_cue_dispatch.h"
#include "35D60.h"
#include "47580.h"
#include "4420.h"
#include "geo.h"


s32 func_82400530(s32 arg0, s32 arg1) {
    if (arg0 == 2) {
        Gfx_SetScissorRect(&D_800D0510, 0xD, 0x27, 0x126, 0xA1);
    }
    return 1;
}

void func_82400578(u8 *arg0, s32 arg1) {}


//!bug: declared to return s32 but has no return statement; the caller gets
// whatever $v0 holds.
s32 func_82400584(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    f32 value;

    if (arg0 == 2) {
        if (D_824090A0[0x53] != 0) {
            value = 1.0f;
        } else {
            value = 0.0f;
        }
        arg1->unk_030.x = value;
        arg1->unk_030.y = value;
        arg1->unk_030.z = value;
        arg1->materialAlpha = D_824090A0[0x53];
    }
}

/* mkdraft:func_824005D8 begin */
// 12-byte entries: func_824005D8 scales the index by 12 and reads unk_0.

extern unk_D_82407458 *D_82407458;


s32 func_824005D8(s32 arg0, void *arg1) {
    s32 value;
    s32 pad; // FAKE: unused; without it the frame is 0x20 and the diff score is 8.
    u8 *state;
    s32 result;

    state = *(u8 **)((u8 *)arg1 + 0x14);
    result = 0;
    value = ((s16 *)((u8 *)state + *(s32 *)((u8 *)state + 0x1A0) * 2))[*(s16 *)((u8 *)state + 0x16A) + 0x2A];
    if (arg0 != 2) {
        return 0;
    }
    switch (D_82407458[value].unk_0) {
        case 9:
            result = *(s32 *)((u8 *)state + 0x1F4) + 1;
            break;
        case 42:
            result = *(s32 *)((u8 *)state + 0x1F4) + 5;
            break;
        case 11:
            result = *(s32 *)((u8 *)state + 0x1F4) + 9;
            break;
    }
    ModelRenderer_ClearDisplayObject(arg1);
    Model_InitDisplayObject(arg1, 0, -1, func_80071ADC(D_82409FC0, D_82408EE0[result]));
}
/* mkdraft:func_824005D8 end */

void func_824006C8(s32 arg0, s32 arg1) {
    if (arg0 == 2) {
        u8 value = D_824090F3;
        D_82408A60[3] = value;
        D_82408A60[8] = value;
        D_82408A6C[3] = value;
        D_82408A6C[7] = value;
    }
}

extern s32 func_82400020(void *);
extern void func_82400108(void *);
extern void Fragment13_InitGroupState(u8 *, s32, s32, s32);
extern void Fragment13_SyncSceneSelections(u8 *, void *, void *);
void func_82400704(s32 arg0) {
    s32 temp_v0;
    s32 sp20;
    s32 s0;
    GbSave_LoadAllBuffers(arg0);
    s0 = (s32)&D_82409FC0;
    ModelLibrary_InitLoadTable(0, s0);
    func_80071A40(s0, &D_82408BE0);
    func_82400020(&D_82409308);
    D_82407550 = func_80071AA0(s0, 0x36);
    D_82407554 = func_80071AA0(s0, 0x1A);
    D_82407558 = func_80071AA0(s0, 0xD);
    D_8240755C = func_80071AA0(s0, 0x68);
    D_82407564 = func_80071AA0(s0, 0x33);
    D_82407568 = func_80071AA0(s0, 3);
    D_82407560 = func_80071AA0(s0, 0);
    temp_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    sp20 = temp_v0;
    D_82409FBC = process_geo_layout(sp20, &D_82407570);
    D_8240AA68 = func_81600E28(sp20, 0, 0x10);
    MainPool_FinalizeAllocation(sp20);
    ModelRenderer_InitDisplayRoots();
    func_82400108(&D_82409308);
    Fragment13_InitGroupState(D_824090A0, arg0, D_82409FBC, D_82409FB8);
    Fragment13_SyncSceneSelections(D_824090A0, &D_82409308, s0);
}

extern void Fragment13_DrawGroupScene(void *, void *);
void func_82400880(void) {
    BgStage_DrawFrame();
    GeoRender_AdvanceFrameCounter();
    Fragment13_DrawGroupScene(D_824090A0, D_8240AA68);
    BgStage_AdvanceFrame();
}

/* mkdraft:func_824008C4 begin */


s32 func_824008C4(s32 arg0) {
    s32 sp1C;

    sp1C = arg0;
    switch (arg0) {                                 /* irregular */
    case 0:
        D_82409288 = D_82409284 + 1;
        if (StageContext_GetFadeMode() == 0) {
            sp1C = 1;
        }
        break;
    case 1:
        if (func_82406CCC(D_824090A0) != 0) {
            if (*(s32 *)(D_824090A0 + 0x210) != 0) {
                // FAKE: the * 0 is an arithmetic nop; its only effect is to keep the
                // D_824090A0 address live across the call, which schedules the second
                // lui a0 after the branch. Diff score 60 without it.
                if (func_82404DD8(D_824090A0) != *(s32 *)(D_824090A0 + 0x210) * 0) {
                    Audio_PlayCue(0x11);
                    D_824092B0 = 0;
                }
            } else {
                sp1C = 2;
                StageFade_StartFromTransparent(0xC);
                Audio_FadeOutAllForStage(0x18);
            }
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            sp1C = 3;
        }
        break;
    }
    return sp1C;
}
/* mkdraft:func_824008C4 end */

void func_824009AC(void) {
    s32 state = 0;

    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(30);
    do {
        // FAKE: comma expression around -1 swaps the bne operand order; diff score 10 without it.
        if (*(s32 *)(D_824090A0 + 0x254) == (0, -1)) {
            Game_ReadInputs();
        }
        func_816018CC(0);
        func_81600954(D_8240AA68);
        Fragment13_UpdateGroupScene(D_824090A0, D_8240AA68);
        func_81600B30(D_8240AA68);
        func_82400438(&D_82409308);
        Fragment13_SyncSceneSelections(D_824090A0, &D_82409308, D_82409FC0);
        func_82400880();
        state = func_824008C4(state);
    } while (state != 3);
}

/* mkdraft:func_82400A9C begin */
extern s32 func_800082E0(s32, s32, s32, s32, s32, s32);
extern void func_8004C398(void);
extern void func_80047610(void);
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];

s32 func_82400A9C(s32 arg0, s32 arg1) {
    s32 sp24;

    main_pool_push_state(0x6D524F4D);
    Gfx_InitDisplayListBuffers(0x31000, 0);
    sp24 = func_800082E0(0, 0, 3, 1, 2, 1);
    ResourceManager_Init(0x23);
    _bzero(D_824090A0, 0x268);
    fragment3_main(D_824092EC);
    Font_Init(0xF, 0);
    func_82401000();
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, D_446E30, D_447D00, 0);
    GbPak_EnablePullShutdown((u8)arg0);
    func_82400704(arg0);
    StageContext_Activate(sp24);
    func_824009AC();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x6D524F4D);
    Cont_ResetInputModes();
    GbPak_DisablePullShutdown((u8)arg0);
    return 0;
}
/* mkdraft:func_82400A9C end */
