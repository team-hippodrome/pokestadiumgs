#include "global.h"
#include "fragment15.h"
#include "65820.h"
#include "7A50.h"


void func_83F00020(void) {
    D_83F003F0 = 0;
}

extern void BgStage_DrawFrame(void);
extern void BgStage_AdvanceFrame(void);
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 Texture_Draw(s32, s32, s32, s32, s32);
void func_83F0002C(void) {
    u16 *image = (u16 *)ResourceManager_GetTexture(0xED, 0);

    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 1);
    if (image != NULL) {
        s32 x = (640 - image[0]) / 2;
        s32 y = (480 - image[1]) / 2;

        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
        Texture_Draw(x, y, (s32)image, 0, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
    }
    BgStage_AdvanceFrame();
}

// The loader clears the relocation-table prefix for this runtime timestamp.
OSTime D_83F00400;

s32 func_83F0012C(void) {
    s32 var_v0;

    var_v0 = 0;
    if ((u32)OS_CYCLES_TO_USEC(osGetTime() - D_83F00400) >= 1000000) {
        var_v0 = 1;
    }
    return var_v0;
}

extern u8 StageContext_GetFadeMode(void);
extern void Audio_ApplyCommandPreset(s32);
extern void StageContext_SetClearColor(s32);
extern s32 StageFade_StartFromTransparent(s32);
s32 func_83F001A8(s32 arg0) {
    s32 state = arg0;

    switch (arg0) {
        case 0:
            if (StageContext_GetFadeMode() == 0) {
                state = 1;
                Audio_ApplyCommandPreset(10);
            }
            break;
        case 1:
            if ((u32)++D_83F003F0 >= 2) {
                state = 2;
                D_83F00400 = osGetTime();
                Game_InitSavesOnce();
            }
            break;
        case 2:
            if (func_83F0012C() != 0) {
                state = 3;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(16);
            }
            break;
        case 3:
            if (StageContext_GetFadeMode() == 1) {
                state = 4;
            }
            break;
    }
    return state;
}

s32 func_83F001A8(s32);
void func_83F00298(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(US_JP(0xA, 0x2));
    StageFade_StartFromOpaque(1);
    do {
        Game_ReadInputs();
        func_83F0002C();
        temp_v0 = func_83F001A8(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 4);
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
M2C_UNK Font_Init(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80047610();                            /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
M2C_UNK ResourceManager_LoadTextureFile(M2C_UNK);                     /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */
extern M2C_UNK D_1000000;
extern M2C_UNK D_446E30;
extern M2C_UNK D_447D00;

s32 func_83F002F4(s32 arg0, M2C_UNK arg1) {
    s32 sp24;

    main_pool_push_state(0x4C475657);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(3);
    ResourceManager_LoadTextureFile(0xED);
    Font_Init(0x18, 0);
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    func_83F00020();
    StageContext_Activate(sp24);
    func_83F00298();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4C475657);
    return 0;
}
