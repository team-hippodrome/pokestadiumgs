#include "global.h"
#include "fragment14.h"
#include "8470.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "fragments/battle_setup_ui_support/fragment18.h"
#include "3280.h"
#include "3A00.h"
#include "4CC20.h"
#include "78D0.h"
#include "36220.h"
#include "71E10.h"
#include "72720.h"
#include "65820.h"
#include "4420.h"
#include "47580.h"

// The empty record func_8130251C copies into the selection slots.
const u8 D_813122A0[16] = { 0 };

// The fragment's work area; the pointers at 0xA170/0xA174 are the ones other functions read as
// D_81331970/D_81331974.
extern unk_D_81327800 D_81327800;


// Registers the background (widget D_81331970), its lower half (+2) and the title strip (+1).
void func_81302390(void *arg0) {
    func_81600A34(arg0, D_81331970, 0, 0, 0, 0x280, 0x1E0);
    func_81600A34(arg0, (u8 *)D_81331970 + 2, 0, 0, 0xF0, 0x280, 0xF0);
    func_81600A34(arg0, (u8 *)D_81331970 + 1, 1, 0, 0, 0x280, 0x46);
}

extern void func_81600F0C(void *, s32, s32, s32, s32);
void func_81302438(void *arg0) {
    if (func_81600DA8(arg0, D_81327800.unk_A170)) {
        func_81600F0C(D_81327800.unk_A170, 0, 0, 640, 480);
        func_81700908();
        return;
    }
    if (func_81600DA8(arg0, D_81327800.unk_A170 + 2)) {
        func_81600F0C(D_81327800.unk_A170, 0, 240, 640, 240);
    }
    if (func_81600DA8(arg0, D_81327800.unk_A170 + 1)) {
        func_81600F0C(D_81327800.unk_A170, 0, 0, 640, 70);
        func_81700908();
    }
}


extern void func_8000612C(void);
extern s32 BinArchive_Open(s32, s32, s32, s32);
extern void func_81300830(void *, s32, u8 *, u8 *);
extern void Audio_RequestIfChanged(s32);
s32 func_8130251C() {
    s32 pad[2]; // FAKE
    void *blk;
    s32 i;

    func_8000612C();
    for (i = 0; i < 4; i++) {
        ((F14SelectionByte *)(D_81327800.unk_A17C + US_JP(0x904, 0x8A4) + i * 0xC))[0] = *(F14SelectionByte *)D_813122A0;
    }
    D_81327800.unk_A180 = BinArchive_Open(RomTable_GetArchiveAddress(0xB), 0, 1, 0);
    D_81327800.unk_A178 = func_80071B20(D_81327800.unk_A180, func_80071914(*(s32 *)(D_81327800.unk_A17C + US_JP(0x940, 0x8E0))));
    blk = MainPool_AllocState(main_pool_get_available(), 0);
    D_81327800.unk_A174 = func_81600E28(blk, 1, 0x1C);
    MainPool_FinalizeAllocation(blk);
    func_81300830(D_81317800, D_81327800.unk_A178, D_81327800.unk_A17C, D_81327800.unk_A170);
    Audio_RequestIfChanged(0x1B);
}


extern void Fragment14_DrawSelectionState(void *, void *);
void func_81302634(void) {
    BgStage_DrawFrame();
    func_81302438(D_81331974);
    Fragment14_DrawSelectionState(D_81317800, D_81331974);
    BgStage_AdvanceFrame();
}

extern s32 BattleSetup_GetCastleRegion(s32);
void func_8130267C(u8 *arg0) {
    if (*(s16 *)(*(u8 **)(arg0 + US_JP(0x940, 0x8E0)) + 0x34) == 6) {
        s32 result = BattleSetup_GetCastleRegion(*(u16 *)(arg0 + US_JP(0x952, 0x8F2)));
        if (result == 0 || result == 1 || result == 2)
            StageContext_SetClearColor(1);
    }
}

extern void Audio_FadeOutMusic(s32);
extern s32 Fragment14_GetSelectionExitStatus(void *);
extern s32 D_81311D60;


s32 func_813026D0(s32 arg0) {
    s32 next_state;
    s32 tmp;
    s32 var;

    next_state = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            return 1;
        }
        break;
    case 1:
        switch (Fragment14_GetSelectionExitStatus(D_81317800)) {
        case -1:
            Audio_FadeOutMusic(10);
            D_81331984 = 1;
            func_81700D44(0);
            func_81700D44(1);
            // FAKE: dead load and empty compare. var is overwritten in
            // case 3 before any read. uopt eliminates the compare but keeps its
            // literal 5 as a function-wide constant, which is what makes the two
            // D_81311D54 stores in this function emit addiu a0,zero,5 instead of
            // a ring temp. Score without these two lines: 130.
            var = D_8133197C;
            if (var == 5) {}
            D_81311D54 = 5;
            if (D_81311D50 != 0) {
                StageFade_StartFromTransparent(5);
                return 3;
            }
            return 3;
        case 1:
            tmp = D_8133197C;
            func_8130267C((u8 *)tmp);
            StageFade_StartFromTransparent(5);
            Audio_FadeOutMusic(10);
            func_81700D44(0);
            func_81700D44(1);
            D_81331984 = 0;
            D_81311D54 = 5;
            return 3;
        }
        break;
    case 3:
        // (&D_81311D60)[-3] is the same word as D_81311D54 (0x81311D54). Naming
        // the load through the neighbour symbol stops uopt from folding it with
        // the stores' D_81311D54 address into one register held across the whole
        // function, which would grow the function from 97 to 99 instructions.
        tmp = (&D_81311D60)[-3];
        var = tmp < 1;
        tmp -= 1;
        D_81311D54 = tmp;
        if (var) {
            var = (D_81311D50 != 0) ? 2 : 4;
            return var;
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            return 4;
        }
        break;
    }
    return next_state;
}

extern void func_8130209C(u8 *, void *);
extern void func_81600B30(void *);
extern s32 func_813026D0(s32);
void func_81302854(void) {
    s32 state = 0;

    if (StageContext_GetFadeMode() != 0) {
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(1);
    }
    do {
        Game_ReadInputs();
        func_816018CC(1);
        func_81600954(D_81327800.unk_A174);
        func_81302390(D_81327800.unk_A174);
        func_8170024C();
        func_8130209C(D_81317800, D_81327800.unk_A174);
        func_81600B30(D_81327800.unk_A174);
        func_81302634();
        state = func_813026D0(state);
    } while (state != 4);
}

void Fragment14_PreloadSelectionResource(u8 *arg0) {
    u16 message;
    u8 *metadata = *(u8 **)(arg0 + US_JP(0x940, 0x8E0));
    message = *(u16 *)(metadata + 0x3A);
    switch (*(s16 *)(metadata + 0x34)) {
    case 6:
        switch (BattleSetup_GetCastleRegion(*(u16 *)(arg0 + US_JP(0x952, 0x8F2)))) {
        case 0:
            message = 0x1A;
            break;
        case 1:
            message = 0x1B;
            break;
        case 2:
            message = 0xD;
            break;
        }
        break;
    case 0xE:
        message = 0x17;
        break;
    }
    switch (*(u16 *)(arg0 + US_JP(0x950, 0x8F0)) & 0xFF00) {
    case 0x400:
        message = 0xE;
        break;
    case 0x500:
        message = 0x2E;
        break;
    }
    ResourceManager_LoadImage(message);
}

/* mkdraft:func_813029F0 begin */
s32 _bzero(s32 *, s32);
s32 func_800082E0(s32, s32, s32, s32, s32, s32);
s32 StageLoader_EmitSegments();
s32 func_8004C398();
s32 func_81302920(s32);
extern s32 D_1000000;
extern s32 D_446E30;
extern s32 D_447D00;

s32 func_813029F0(s32 arg0, s32 arg1) {
    s32 sp24;
    s32 temp_v0;

    _bzero(&D_81317800, US_JP(0x1A188, 0x1A098));
    D_8133197C = arg1;
    main_pool_push_state(0x50504B50);
    temp_v0 = StageContext_GetCurrent();
    D_81311D50 = temp_v0 == 0;
    sp24 = temp_v0;
    if (D_81311D50 != 0) {
        Gfx_InitDisplayListBuffers(0x1D800, 0);
        sp24 = func_800082E0(1, 0, 2, 0, 2, 1);
    }
    ResourceManager_Init(0xF);
    D_81331970 = func_81302920(D_8133197C);
    Font_Init(0x1C, 0);
    func_816031F4();
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    func_8130251C();
    if (D_81311D50 != 0) {
        StageContext_Activate(sp24);
    } else {
        StageLoader_EmitSegments();
    }
    func_81302854();
    if (D_81311D50 != 0) {
        StageContext_Deactivate();
    } else {
        StageLoader_WaitForRetrace();
    }
    func_8004C398();
    if (D_81311D50 != 0) {
        Gfx_FreeDisplayListBuffers();
    }
    main_pool_pop_state(0x50504354);
    main_pool_pop_state(0x50504B50);
    return D_81331984 == 0 ? 1 : 0;
}
/* mkdraft:func_813029F0 end */
