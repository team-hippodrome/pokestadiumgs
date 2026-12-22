#include "global.h"
#include "fragment47.h"
#include "3280.h"
#include "4420.h"
#include "47580.h"
#include "65820.h"
#include "78D0.h"
#include "3FBE0.h"
#include "4CC20.h"
#include "8470.h"


extern void func_87F0455C(void);
extern void func_87F024CC(void);
extern void func_86004FDC(void *, s32);
extern void func_8600520C(void *);
void func_8600CDD0(s32 arg0) {
    func_87F0455C();
    func_8600BA50();
    func_8600AAD4();
    func_87F024CC();
    func_86004FDC(D_8600E110, arg0);
    ModelRenderer_InitDisplayRoots();
    func_8600520C(D_8600E110);
}

extern void GfxImage_ClearDepthRectangle(void *, s32, s32, s32, s32);
extern void func_86006F20(void *);
void func_8600CE2C(s32 arg0) {
    BgStage_DrawFrame();
    GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, 0x140, 0xF0);
    func_86006F20(D_8600E110);
    BgStage_AdvanceFrame();
}

extern void func_86006D64(void *, s32);
extern void func_87F0C930(void *);
s32 func_8600CE80(s32 arg0) {
    s32 result = arg0;

    func_86006D64(D_8600E110, arg0);
    switch (arg0) {
        case 0:
            if (StageContext_GetFadeMode() == 0) {
                if (((Fragment47StageFlags *)(D_8600E110 + 0x75C0))->active) {
                    result = 1;
                    if ((*(u8 **)(D_8600E110 + 0x7580))[US_JP(0x2180, 0x2018)] == 4) {
                        if (!((Fragment47StageFlags *)(D_8600E110 + 0x75C0))->skip) {
                            func_87F0C930(D_86019060);
                        }
                    } else {
                        StageContext_SetClearColor(0xFFFF);
                        StageFade_StartFromTransparent(10);
                    }
                }
            } else if (((Fragment47StageFlags *)(D_8600E110 + 0x75C0))->active &&
                       ((Fragment47StageFlags *)(D_8600E110 + 0x75C0))->skip) {
                result = 1;
            }
            break;
        case 1:
            if (StageContext_GetFadeMode() == 1) {
                result = 2;
            }
            break;
    }
    return result;
}

s32 func_8600CE80(s32);

void func_8600CF80(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0xA);
    do {
        Game_ReadInputs();
        func_8600CE2C(var_s0);
        temp_v0 = func_8600CE80(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 2);
}

/* mkdraft:func_8600CFDC begin */
extern s32 func_800082E0(s32, s32, s32, s32, s32, s32);
extern void func_8004C398(void);
extern void func_80047610(void);
extern void Audio_HandleEngineCommand(s32);
extern void func_87F0F480(void *);
extern u8 D_1000000[], D_446E30[], D_447D00[];

// D_8600E110 + 0x75C0 as separate one-bit flags. Fragment47StageFlags groups
// bits 30-26 into unk_30; the tail below tests bits 29 and 28 individually.


s32 func_8600CFDC(s32 arg0, void *arg1) {
    s32 temp_v0;
    s32 sp20;

    if ((*(u8 *)((u8 *)arg1 + US_JP(0x2180, 0x2018))) == 4) {
        Audio_HandleEngineCommand(0xFFF);
    }
    main_pool_push_state(0x4D474B50);
    Gfx_InitDisplayListBuffers(0x30000, 0);
    sp20 = func_800082E0(0, 1, 3, 1, 2, 1);
    ResourceManager_Init(0x123);
    ResourceManager_LoadTextureFile(0x97);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8600CDD0((s32)arg1);
    Font_Init(D_8601569C | 0xC, 0);
    StageContext_Activate(sp20);
    func_8600CF80();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4D474B50);
    func_87F0F480(arg1);
    Audio_HandleEngineCommand(0xFFE);
    // FAKE (karodo): empty if, emits no instructions. Its branch node rotates uopt's
    // register pool; without it the stage read and the 0x75C0 load swap registers
    // (diff score 35, 7 lines).
    if (1) {
    }
    temp_v0 = (*(u8 **)(D_8600E110 + 0x7580))[US_JP(0x2180, 0x2018)];
    if (temp_v0 == 4) {
        return 3;
    }
    if (((Fragment47StageFlagBits *)(D_8600E110 + 0x75C0))->unk_29) {
        return 0;
    }
    if ((temp_v0 == 1) && !((Fragment47StageFlagBits *)(D_8600E110 + 0x75C0))->unk_28) {
        return 2;
    }
    return 1;
}
/* mkdraft:func_8600CFDC end */
