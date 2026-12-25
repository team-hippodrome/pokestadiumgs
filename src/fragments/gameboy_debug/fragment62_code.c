#include "global.h"
#include "fragment62.h"
#include "fragments/minigame_shared_math/fragment3.h"
#include "585D0.h"
#include "7A50.h"
#include "65820.h"


void func_86C00020(void) {
    fragment3_main(D_86C00350);
    func_81A005F0(D_86C00350);
    GbSave_LoadMainSaveAndBoxSpecies(0);
    GbSave_LoadMainSaveAndBoxSpecies(1);
    GbSave_LoadMainSaveAndBoxSpecies(2);
    GbSave_LoadMainSaveAndBoxSpecies(3);
}

extern void BgStage_DrawFrame(void);
extern void BgStage_AdvanceFrame(void);
void func_86C00070(void) {
    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x8421);
    func_81A0022C(&D_86C00350);
    BgStage_AdvanceFrame();
}

extern u8 StageContext_GetFadeMode(void);
extern s32 StageFade_StartFromTransparent(s32 arg0);

s32 func_86C000B4(s32 arg0) {
    s32 var_s0 = arg0;

    switch (arg0) {
        case 0:
            if (StageContext_GetFadeMode() == 0) {
                var_s0 = 1;
            }
            break;
        case 1:
            if (func_86C002C4() != 0) {
                var_s0 = 2;
                StageFade_StartFromTransparent(5);
            }
            break;
        case 2:
            if (StageContext_GetFadeMode() == 1) {
                var_s0 = 3;
            }
            break;
    }
    return var_s0;
}

extern void StageLoader_RunFrames(s32);
extern void StageFade_StartFromOpaque(s32);
void func_86C00148(void) {
    s32 state = 0;
    s32 value;

    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        // FAKE: the 64-bit round trip only steers register allocation (t6 instead of v0).
        value = (s64)*(s32 *)(D_86C00350 + 8);
        if (value == -1) {
            Game_ReadInputs();
        }
        state = func_86C000B4(state);
        func_86C00070();
    } while (state != 3);
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Asset_LoadToSegment(u32, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK Gfx_FreeDisplayListBuffers();               /* extern */
M2C_UNK Gfx_InitDisplayListBuffers(M2C_UNK, M2C_UNK); /* extern */
s32 StageContext_Allocate(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK StageContext_Activate(s32);                         /* extern */
M2C_UNK StageContext_Deactivate();                            /* extern */
s32 Font_Init(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_80047610();                            /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
M2C_UNK func_8004C4B0(M2C_UNK);                     /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */
extern M2C_UNK D_1000000;
extern M2C_UNK D_446E30;
extern M2C_UNK D_447D00;

s32 func_86C001CC(s32 arg0, M2C_UNK arg1) {
    s32 sp24;

    main_pool_push_state(0x47424552);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(0, 1, 2, 0, 2, 1);
    ResourceManager_Init(0x107);
    func_8004C4B0(0x35);
    D_86C0036C = Font_Init(0x3F, 0);
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    func_86C00020();
    StageContext_Activate(sp24);
    func_86C00148();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x47424552);
    return 0;
}
s32 func_86C002C4(void) {
    s32 sp18;
    s32 temp_v0;

    osSyncPrintf(&D_86C00320);
    temp_v0 = func_81A00074(D_86C00350, 0);
    sp18 = temp_v0;
    osSyncPrintf(&D_86C00330, temp_v0);
    osSyncPrintf(&D_86C00340);
    return temp_v0;
}
