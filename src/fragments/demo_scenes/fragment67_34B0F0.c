#include "global.h"
#include "fragment67.h"
#include "47580.h"
#include "8470.h"
#include "78D0.h"
#include "3280.h"
#include "audio_cue_dispatch.h"
#include "36300.h"
#include "7A50.h"
#include "65820.h"
#include "4420.h"
#include "71E10.h"
#include "controller.h"


extern unk_D_8291BC50 D_8291BC50;


// File-scope bss, pinned at 0x8291BC68 by linker_scripts/us/datamig_bss.ld.
static unk_D_8291BC68 D_8291BC68;

extern void *Text_GetString(s32, s32);
void func_8290E5F0(void) {
    s32 i;

    D_8291BC50.unk_00 = 0x2A8;
    D_8291BC50.unk_02 = 0x36;
    D_8291BC50.unk_10 = 0;
    D_8291BC50.unk_0C = 0;
    D_8291BC50.unk_12 = 3;
    D_8291BC50.unk_0E = 0;
    D_8291BC50.unk_08 = 0;
    D_8291BC50.unk_0A = 0;
    D_8291BC50.unk_04 = 0;
    D_8291BC68.unk_00 = -0x1D6;
    D_8291BC68.unk_02 = 0x11F;
    D_8291BC68.index = 0;
    for (i = 0; i < 255; i++) {
        D_8291BC68.text[i] = 0;
    }
    for (i = 0; i < 255; i++) D_8291BC68.revealed[i] = 0;
    sprintf(D_8291BC68.text, Text_GetString(0x30, 0));
}


void func_8290E6D4(void) {
    D_8291BC50.unk_0E++;
    switch (D_8291BC50.unk_12) {
        case 3:
            D_8291BC50.unk_12 = 4;
            D_8291BC50.unk_0E = 0;
            break;
        case 4:
            D_8291BC50.unk_12 = 5;
            D_8291BC50.unk_0E = 0;
            break;
        case 5:
            D_8291BC50.unk_12 = 0;
            D_8291BC50.unk_0E = 0;
            break;
        case 0:
            D_8291BC50.unk_12 = 1;
            D_8291BC50.unk_0E = 0;
            break;
        case 1:
            D_8291BC50.unk_12 = 2;
            D_8291BC50.unk_0E = 0;
            break;
        case 2:
            D_8291BC50.unk_12 = 3;
            D_8291BC50.unk_0E = 0;
            break;
    }
}

void func_8290E76C(void) {
    D_8291BC50.unk_0C++;
    switch (D_8291BC50.unk_10) {
        case 0:
            if (D_8291BC50.unk_0C % 30 == 0) {
                D_8291BC50.unk_10 = 1;
                D_8291BC50.unk_0C = 0;
            }
            break;
        case 1:
            D_8291BC50.unk_10 = 2;
            D_8291BC50.unk_0C = 0;
            break;
        case 2:
            D_8291BC50.unk_10 = 3;
            D_8291BC50.unk_0C = 0;
            break;
        case 3:
            D_8291BC50.unk_10 = 4;
            D_8291BC50.unk_0C = 0;
            break;
        case 4:
            D_8291BC50.unk_10 = 5;
            D_8291BC50.unk_0C = 0;
            break;
        case 5:
            D_8291BC50.unk_10 = 0;
            D_8291BC50.unk_0C = 0;
            break;
    }
}


extern unk_D_8291BC68 D_8291BC68;

s32 func_8290E81C(void) {
    if (D_8291BC68.text[D_8291BC68.index] == 0) {
        return 1;
    }
    D_8291BC68.revealed[D_8291BC68.index] = D_8291BC68.text[D_8291BC68.index];
    if (D_8291BC68.text[D_8291BC68.index] == 10) {
        D_8291BC68.index++;
        return 0;
    }
    D_8291BC68.index++;
    if (D_8291BC68.text[D_8291BC68.index] == 0) {
        return 1;
    }
    Audio_PlayCue(295);
    D_8291BC68.revealed[D_8291BC68.index] = D_8291BC68.text[D_8291BC68.index];
    D_8291BC68.index++;
    return 0;
}



void func_8290E8D8(void) {
    switch (D_8291BC50.unk_08) {
        case 0:
            if (D_8291BC50.unk_04++ == 20) {
                D_8291BC50.unk_08 = 1;
                Audio_PlayCue(166);
                Audio_PlayCue(165);
            }
            break;
        case 1:
            D_8291BC50.unk_00 = Math_StepToS32(D_8291BC50.unk_00, 184, 80, 80);
            D_8291BC68.unk_00 = Math_StepToS32(D_8291BC68.unk_00, 82, 80, 80);
            if (D_8291BC50.unk_00 == 184 && D_8291BC68.unk_00 == 82) {
                D_8291BC50.unk_08 = 2;
            }
            D_8291BC50.unk_04 = 0;
            break;
        case 2:
            if (D_8291BC50.unk_04++ == 20) {
                D_8291BC50.unk_08 = 3;
            }
            func_8290E76C();
            break;
        case 3:
            D_8291BC50.unk_04 = 0;
            func_8290E6D4();
            func_8290E76C();
            D_8291BE6E = 2;
            D_8291BE6F = 0;
            if (func_8290E81C()) {
                D_8291BC50.unk_08 = 4;
                D_8291BC50.unk_12 = 3;
            }
            break;
        case 4:
            func_8290E76C();
            if (--D_8291BE6E == 0) {
                D_8291BE6E = 2;
                if (++D_8291BE6F >= 4) {
                    D_8291BE6F = 0;
                }
            }
            if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
                D_8291BC40 = 0;
                D_8291BC44 = 1;
                Audio_PlayCue(140);
            }
            break;
    }
}

void func_8290EAC0(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s32 right;
    s32 bottom;
    s32 x1;
    s32 pad[5];
    s32 div = 32;
    s32 xx;
    s32 cols;
    s32 rows;
    s32 tx;
    s32 ty;

    if (arg1 < 0) {
        arg3 += arg1;
        arg1 = 0;
    }
    if (arg2 < 0) {
        arg4 += arg2;
        arg2 = 0;
    }
    right = arg1 + arg3;
    if (right >= 0x281) {
        do {
            if (arg1 > 0x280) {
                arg1 = 0x280;
            }
            arg3 = 0x280 - arg1;
        } while (0);
        right = arg3 + arg1;
    }
    bottom = arg2 + arg4;
    if (bottom >= 0x1E1) {
        do {
            if (arg2 > 0x1E0) {
                arg2 = 0x1E0;
            }
            arg4 = 0x1E0 - arg2;
        } while (0);
        bottom = arg4 + arg2;
    }
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gDPSetRenderMode(D_800D0510++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetTexturePersp(D_800D0510++, G_TP_NONE);
    gDPSetScissor(D_800D0510++, G_SC_NON_INTERLACE, arg1, arg2, right, bottom);
    gDPSetCombineMode(D_800D0510++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPPipeSync(D_800D0510++);
    x1 = right;
    bottom = arg4 + arg2;
    for (; arg2 < bottom;) {
        ty = arg2 % div;
        rows = div - ty;
        if (arg2 + rows > bottom) {
            rows = bottom - arg2;
        }
        for (xx = arg1; xx < x1;) {
            tx = xx % div;
            cols = div - tx;
            if (xx + cols > right) {
                cols = right - xx;
            }
            gDPLoadTextureBlock(D_800D0510++, arg0 + (((arg2 / div) * 20) + (xx / div)) * 0x200, G_IM_FMT_RGBA,
                                G_IM_SIZ_16b, 16, 16, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(D_800D0510++, xx << 2, arg2 << 2, (xx + cols) << 2, (arg2 + rows) << 2, G_TX_RENDERTILE, tx << 4, ty << 4, 0x200, 0x200);
            xx = xx + cols;
        }
        arg2 = arg2 + rows;
    }
    gDPSetScissor(D_800D0510++, G_SC_NON_INTERLACE, 0, 0, 640, 480);
}

// Close to Pokemon Stadium's BattleHud_DrawGradientRect; GS takes the vertex alpha as arg6
// instead of 0xFF, sets G_SHADE | G_SHADING_SMOOTH, and draws with G_RM_XLU_SURF instead
// of G_RM_OPA_SURF.
extern void *Gfx_AllocDisplayList(s32);
extern void Gfx_SetViewportDimensions(void *, s16, s16);
extern void Gfx_SetVertexAttributes(Vtx *, s16, s16, s16, s16, s16, u8, u8, u8, u8);
extern Mtx D_80094890;
void func_8290EFA0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5, u8 arg6) {
    Vtx *temp_s2;
    GfxImage *temp_s1;
    Mtx *sp7C;
    Vp *sp78;

    temp_s1 = GfxImage_GetCurrent();
    temp_s2 = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    sp7C = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    sp78 = Gfx_AllocDisplayList(sizeof(Vp) * 1);
    Gfx_SetViewportDimensions(sp78, temp_s1->width, temp_s1->height);

    gSPViewport(D_800D0510++, (u32)sp78 & 0x1FFFFFFF);

    guOrtho(sp7C, 0.5f, temp_s1->width - 0.5f, temp_s1->height - 0.5f, 0.5f, -2.0f, 2.0f, 1.0f);
    Gfx_SetVertexAttributes(&temp_s2[0], arg0, arg1, -1, 0, 0, arg4[0], arg4[1], arg4[2], arg6);
    Gfx_SetVertexAttributes(&temp_s2[1], arg0 + arg2, arg1, -1, 0, 0, arg4[0], arg4[1], arg4[2], arg6);
    Gfx_SetVertexAttributes(&temp_s2[2], arg0, arg1 + arg3, -1, 0, 0, arg5[0], arg5[1], arg5[2], arg6);
    Gfx_SetVertexAttributes(&temp_s2[3], arg0 + arg2, arg1 + arg3, -1, 0, 0, arg5[0], arg5[1], arg5[2], arg6);

    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gSPSetGeometryMode(D_800D0510++, G_SHADE | G_SHADING_SMOOTH);
    gDPSetCombineMode(D_800D0510++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(D_800D0510++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gSPPerspNormalize(D_800D0510++, 0xFFFF);
    gSPMatrix(D_800D0510++, (u32)sp7C & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPMatrix(D_800D0510++, (u32)&D_80094890 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex(D_800D0510++, (u32)temp_s2 & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}

void func_8290F36C(void) {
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

M2C_UNK GfxRect_DrawTextured(s16, s16, s16, s16, s32, s32, s32, s32, s32); /* extern */
M2C_UNK Gfx_LoadTextureBlock(s32, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
s32 Texture_GetData(u8 *);                          /* extern */

void func_8290F374(arg0, arg1, arg2, arg3, arg4)
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
    u8 *arg4;
{
    if (arg4 != NULL) {
        Gfx_LoadTextureBlock(Texture_GetData(arg4), M2C_FIELD(arg4, u8 *, 4), M2C_FIELD(arg4, u8 *, 5), M2C_FIELD(arg4, u16 *, 0), (s32) M2C_FIELD(arg4, u16 *, 2), 1, 0, 2, 2, 0, 0, 0, 0);
    }
    GfxRect_DrawTextured(arg0, arg1, arg2, arg3, 0, 0, 0x400, 0x400, 0);
}

extern void Gfx_DrawScreenBackground(s32);
extern void *ResourceManager_GetTexture(s32, s32);
extern void Texture_Draw(s32, s32, void *, s32, s32);

void func_8290F42C(void) {
    s32 w;
    Gfx *gfx;

    if (D_8291BC44 != 0) {
        Gfx_DrawScreenBackground(D_8291BC48);
    } else {
        func_8290EAC0(D_8291BC48, 0x12C, 0x32, 0x154, 0x1AE);
        func_8290EAC0(D_8291BC48, 0, 0xF0, 0x118, 0xD0);
    }
    gfx = D_800D0510++;
    gSPDisplayList(gfx, (u32)D_80094E38);
    Texture_Draw(D_8291BC50.unk_00, D_8291BC50.unk_02, ResourceManager_GetTexture(0x1C6, 0), 0, 0);
    switch (D_8291BC50.unk_10) {
        case 1:
        case 4:
            Texture_Draw(D_8291BC50.unk_00 + 0x6C, D_8291BC50.unk_02 + 0x59, ResourceManager_GetTexture(0x1C6, 3), 0, 0);
            if (D_8291BC50.unk_00) {} // FAKE
            Texture_Draw(D_8291BC50.unk_00 + 0x8F, D_8291BC50.unk_02 + 0x5F, ResourceManager_GetTexture(0x1C6, 1), 0, 0);
            break;
        case 2:
        case 3:
            Texture_Draw(D_8291BC50.unk_00 + 0x6C, D_8291BC52 + 0x59, ResourceManager_GetTexture(0x1C6, 4), 0, 0);
            Texture_Draw(D_8291BC50.unk_00 + 0x8F, D_8291BC52 + 0x5F, ResourceManager_GetTexture(0x1C6, 2), 0, 0);
            break;
        case 0:
        case 5:
            break;
    }
    switch (D_8291BC50.unk_12) {
        case 1:
        case 4:
            Texture_Draw(D_8291BC50.unk_00 + 0x82, D_8291BC50.unk_02 + 0x7A, ResourceManager_GetTexture(0x1C6, 5), 0, 0);
            break;
        case 0:
        case 5:
            Texture_Draw(D_8291BC50.unk_00 + 0x82, D_8291BC50.unk_02 + 0x7A, ResourceManager_GetTexture(0x1C6, 6), 0, 0);
            break;
        case 2:
        case 3:
            break;
    }
    func_8290EFA0(D_8291BC68.unk_00 + 0xC, D_8291BC68.unk_02 + 0xC, 0x1C3, 0x70, D_829172B0, D_829172B4, 0xC8);
    gfx = D_800D0510;
    w = (s32)D_800D0510;
    D_800D0510 = (Gfx *)w + 1;
    gfx->words.w0 = 0xDE000000;
    gfx->words.w1 = (u32)D_80094E38;
    func_8290F374(D_8291BC68.unk_00, D_8291BC68.unk_02, 0x1C3, 0x70, ResourceManager_GetTexture(0x150, 1));
    func_8290F374(D_8291BC68.unk_00, D_8291BC68.unk_02 + 0x70, 0x1C3, 0x18, ResourceManager_GetTexture(0x150, 0));
    func_8290F374(D_8291BC68.unk_00 + 0x1C3, D_8291BC68.unk_02, 0x18, 0x70, ResourceManager_GetTexture(0x150, 3));
    Texture_Draw(D_8291BC68.unk_00 + 0x1C3, D_8291BC68.unk_02 + 0x70, ResourceManager_GetTexture(0x150, 2), 0, 0);
    w = Font_MeasureTextExtent(0x10, 0, Text_GetString(0x30, 0));
    Font_ResetDrawState();
    Font_SetActive(0x10, 0);
    func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
    Font_SetLineHeight(0x20);
    Font_Printf(0x138 - w / 2, 0x137, "%s", D_8291BD6F);
    Font_DrawQueuedItems();
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    w = Font_MeasureTextExtent(4, 0, Text_GetString(0x30, 1));
    Font_Printf(D_8291BC68.unk_00 - w + 0x1B8, D_8291BC68.unk_02 + 0x89, "%s", Text_GetString(0x30, 1));
    Font_DrawQueuedItems();
    gfx = D_800D0510++;
    gSPDisplayList(gfx, (u32)D_80094E38);
    Texture_Draw(D_8291BC68.unk_00 - w + 0x19A, D_8291BC68.unk_02 + 0x85, ResourceManager_GetTexture(0x32, 1), 0, 0);
    if (D_8291BC58 == 4) {
        if (D_8291BE6F == 0) {
            Texture_Draw(0x1EB, 0x176, ResourceManager_GetTexture(0x35, 0), 0, 0);
        }
        if (D_8291BE6F == 1) {
            Texture_Draw(0x1EB, 0x176, ResourceManager_GetTexture(0x35, 1), 0, 0);
        }
        if (D_8291BC58) {} // FAKE
        if (D_8291BE6F == 2) {
            Texture_Draw(0x1EB, 0x176, ResourceManager_GetTexture(0x35, 2), 0, 0);
        }
        if (D_8291BC58) {} // FAKE
        if (D_8291BE6F == 3) {
            Texture_Draw(0x1EB, 0x176, ResourceManager_GetTexture(0x35, 1), 0, 0);
        }
    }
}


void func_8290FA00(void) {
    BgStage_DrawFrame();
    func_8290F42C();
    BgStage_AdvanceFrame();
}

extern void Audio_PlayMusic(s32);
void func_8290FA30(void) {
    s32 var_s0;

    D_8291BC40 = 1;
    D_8291BC44 = 1;
    StageFade_StartFromOpaque(0xC);
    var_s0 = 0;
    do {
        func_8290FA00();
        var_s0 += 1;
    } while (var_s0 != 0xE);
    Audio_PlayMusic(0x3F);
    D_8291BC44 = 0;
}

void func_8290FA9C(void) {
    Game_ReadInputs();
    func_8290E8D8();
    func_8290FA00();
}

extern void Audio_FadeOutMusic(s32);
void func_8290FACC(void) {
    s32 var_s0;

    Audio_FadeOutMusic(0x10);
    StageFade_StartFromTransparent(0x10);
    var_s0 = 0;
    do {
        func_8290FA00();
        var_s0 += 1;
    } while (var_s0 != 0x10);
}

void func_8290FB1C(void) {
    func_8290E5F0();
}

/* mkdraft:func_8290FB3C begin */
extern s32 Fragment_LoadAndCall(s32, s32 *, s32 *, s32, s32);
extern s32 func_800082E0(s32, s32, s32, s32, s32, s32);
extern s32 func_80047610(void);
extern s32 ResourceManager_Init(s32);
extern s32 func_8004C398(void);
extern s32 func_8004C4B0(s32);
extern s32 ResourceManager_LoadTextureFile(s32);
extern s32 ResourceManager_LoadImage(s32);
extern s32 D_1000000;
extern s32 D_446E30;
extern s32 D_447D00;
extern s32 fragment83_ROM_START;
extern s32 fragment84_ROM_START;



s32 func_8290FB3C(s32 arg0, s32 arg1) {
    s16 var_s1;
    s32 temp_s2;
    s32 temp_s6;
    s32 var_s0;

    var_s0 = 1;
    var_s1 = 0;
    temp_s6 = BattleRules_GetPreset(0xB);
    main_pool_push_state(0x524149);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    temp_s2 = func_800082E0(1, 0, 2, 0, 2, 1);
    Font_Init(0x1C, 0);
    ResourceManager_Init(7);
    D_8291BC48 = ResourceManager_LoadImage(0x19);
    ResourceManager_LoadTextureFile(0x1C6);
    ResourceManager_LoadTextureFile(0x150);
    ResourceManager_LoadTextureFile(0x35);
    ResourceManager_LoadTextureFile(0x32);
    func_8004C4B0(0x30);
    func_8290FB1C();
    Asset_LoadToSegment((u32) ((s32) &D_1000000 & 0x0F000000) >> 0x18, &D_446E30, &D_447D00, 0);
    StageContext_Activate(temp_s2);
    func_8290FA30();
    do {
        main_pool_push_state(0x6C6F6F70);
        switch (var_s0) {                           /* irregular */
        case 1:
            func_8290FA9C();
            if (D_8291BC40 == 0) {
                var_s0 = 0;
            }
            if ((D_8291BC58 == 4) && (*(u16 *) ((u8 *)D_80087200 + 8) & 0x10)) {
                var_s0 = 2;
                Audio_PlayCue(0xD2);
            }
            if (var_s1 < 5) {
                var_s1 += 1;
                if (var_s1 == 2) {
                    D_8291BC44 = 0;
                }
            }
            break;
        case 2:
            Fragment_LoadAndCall(((u32) ((s32) &D_82C00000 & 0x0FF00000) >> 0x14) - 0x10, &fragment83_ROM_START, &fragment84_ROM_START, 0x600, temp_s6);
            var_s0 = 1;
            var_s1 = 0;
            D_8291BC44 = 1;
            break;
        }
        main_pool_pop_state(0x6C6F6F70);
    } while (var_s0 != 0);
    func_8290FACC();
    StageContext_Deactivate();
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    func_8004C398();
    main_pool_pop_state(0x524149);
    return 0;
}
/* mkdraft:func_8290FB3C end */
