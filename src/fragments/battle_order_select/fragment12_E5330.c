#include "global.h"
#include "fragment12.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "8470.h"
#include "3280.h"
#include "3A00.h"
#include "78D0.h"
#include "26850.h"
#include "4420.h"
#include "44E70.h"


void func_81400020(s32 arg0) {
    func_81600A34((void *)arg0, D_81407BB0, 0, 0, 0, 0x280, 0x1E0);
    func_81600A34((void *)arg0, D_81407BB0 + 1, 1, 0, 0x1A1, 0x230, 0x3F);
}

extern void func_81600F0C(void *, s32, s32, s32, s32);
extern void Fragment12_DrawScrollingFooter(s32, s32);
void func_81400098(s32 arg0) {
    if (func_81600DA8((void *)arg0, D_81407BB0) != 0) {
        func_81600F0C(D_81407BB0, 0, 0, 0x280, 0x1E0);
    } else {
        func_81600F0C(D_81407BB0, 0, 0x1A1, 0x230, 0x3F);
    }
    Fragment12_DrawScrollingFooter(
        ((u32)*(s32 *)(*(u8 **)((u8 *)(u32)D_814077AC + US_JP(0x844, 0x7E4)) + 0x40)) >> 31,
        *(s32 *)((u8 *)(u32)D_814077AC + US_JP(0x888, 0x828))
    );
}

extern void func_81406AAC(s32 *, s32);
extern void func_81406EA8(s32 *);
void func_81400124(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    sp1C = temp_v0;
    D_814077A0 = func_81600E28(temp_v0, 1, 0x12);
    MainPool_FinalizeAllocation(sp1C);
    func_81406AAC(&D_81407BB8, D_814077AC);
    func_81406EA8(&D_81407BB8);
}

extern void func_81400098(s32);
extern void func_81407118(u8 *, s32);
void func_81400194(void) {
    s32 temp_v0;

    BgStage_DrawFrame();
    temp_v0 = GfxImage_GetCurrent();
    D_814077B4 = D_814077B8;
    if (temp_v0 != 0) {
        D_814077B8 = (*(s32 *)((u8 *)(temp_v0) + (8)));
    } else {
        D_814077B8 = D_814077B4;
    }
    func_81400098(D_814077A0);
    func_81407118(&D_81407BB8, D_814077A0);
    BgStage_AdvanceFrame();
}

extern s32 func_81407258(u8 *);
s32 func_81400218(s32 arg0) {
    s32 result = arg0;
    s32 temp_v0;
    s32 temp_v1;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            result = 1;
        }
        break;
    case 1:
        temp_v0 = func_81407258(&D_81407BB8);
        if (temp_v0 != 0) {
            result = 2;
            StageFade_StartFromTransparent(5);
            temp_v1 = temp_v0;
            if (temp_v1 < 0) {
                Audio_FadeOutAll(5);
            }
            if (temp_v1 > 0) {
                D_814077A8 = 1;
            } else {
                D_814077A8 = 0;
            }
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            result = 3;
        }
        break;
    }
    return result;
}

extern void func_81400020(s32);
extern void func_81400194();
s32 func_81400218(s32);
extern void func_81406F44(u8 *, s32);
extern void func_81600B30(s32);
void func_814002E8(void) {
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(3);
    Audio_PlayMusic(0x1C);
    do {
        Game_ReadInputs();
        func_816018CC(1);
        func_81600954((void *)D_814077A0);
        func_81400020(D_814077A0);
        func_81406F44(&D_81407BB8, D_814077A0);
        func_81600B30(D_814077A0);
        func_81400194();
        temp_v0 = func_81400218(var_s1);
        var_s1 = temp_v0;
    } while (temp_v0 != 3);
}

extern s32 BattleSetup_GetCastleRegion(s32);
extern s32 ResourceManager_LoadImage(s32);
s32 func_81400398(void *arg0) {
    typedef struct { u8 pad_0034[0x34]; s16 kind; u8 pad_0036[4]; u16 value; } Header;
    typedef struct { u8 pad_0000[US_JP(0x844, 0x7E4)]; Header *header; u8 pad_0848[0x54]; s16 value_89C; s16 value_89E; } State;
    u16 var_a1;
    s32 temp_v1;
    s32 temp_v0_2;
    Header *temp_v0;
    temp_v0 = ((State *)arg0)->header;
    temp_v1 = temp_v0->kind;
    var_a1 = temp_v0->value;
    switch (temp_v1) {
    case 6: {
        temp_v0_2 = BattleSetup_GetCastleRegion(((State *)arg0)->value_89E);
        switch (temp_v0_2) {
        case 0: var_a1 = 0x1A; break;
        case 1: var_a1 = 0x1B; break;
        case 2: var_a1 = 0xD; break;
        }
        break;
    }
    case 0xE:
        var_a1 = 0x17;
        break;
    }
    temp_v1 = ((State *)arg0)->value_89C & 0xFF00;
    switch (temp_v1) {
    case 0x400: var_a1 = 0xE; break;
    case 0x500: var_a1 = 0x2E; break;
    }
    return ResourceManager_LoadImage(var_a1);
}

extern void ResourceManager_Init(s32);
extern void Font_Init(s32, s32);
extern void ResourceManager_LoadTextureFile(s32);
extern void func_8004C398(void);
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 fragment12_main(s32 arg0, s32 arg1) {
    s32 sp24;

    D_814077AC = (u8 *)(u32)arg1;
    D_814077A4 = *(s32 *)(D_814077AC + US_JP(0x840, 0x7E0));
    main_pool_push_state(0x4F474E5A);
    Gfx_InitDisplayListBuffers(0x50000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x4F);
    D_81407BB0 = (u8 *)(u32)func_81400398(D_814077AC);
    Font_Init(0x1C, 0);
    ResourceManager_LoadTextureFile(0x79);
    func_8160317C();
    func_814005B0();
    Asset_LoadToSegment(((u32)&D_1000000 & 0x0F000000) >> 24, &D_446E30, D_447D00, 0);
    func_81400124();
    StageContext_Activate(sp24);
    func_814002E8();
    StageLoader_RunFrames(3);
    if (D_814077A8 == 1) {
        func_81407310(&D_81407BB8);
    }
    StageContext_Deactivate();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4F474E5A);
    return D_814077A8;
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

M2C_UNK Font_ClearItemGroups(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK Font_SetItemGroups(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK Font_SetItemGroupAsset(M2C_UNK, u8 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8004C4B0(M2C_UNK);                     /* extern */
u8 *ResourceManager_GetTexture(M2C_UNK, M2C_UNK);                /* extern */
extern M2C_UNK D_81420B20;

void func_814005B0(void) {
    ResourceManager_LoadTextureFile(0x31);
    func_8004C4B0(0x11);
    func_8004C4B0(8);
    func_8004C4B0(0xC);
    func_8004C4B0(0xD);
    func_8004C4B0(6);
    ResourceManager_LoadTextureFile(0x32);
    ResourceManager_LoadTextureFile(0x3D);
    ResourceManager_LoadTextureFile(0x3F);
    ResourceManager_LoadTextureFile(0x3E);
    ResourceManager_LoadTextureFile(0x40);
    ResourceManager_LoadTextureFile(0x33);
    D_814077C0 = ResourceManager_GetTexture(0x3F, 0);
    D_814077C4 = ResourceManager_GetTexture(0x40, 0);
    D_814077C8 = ResourceManager_GetTexture(0x3E, 0);
    D_814077CC = ResourceManager_GetTexture(0x3E, 1);
    *D_814077D0 = ResourceManager_GetTexture(0x3D, 0);
    D_814077D4 = ResourceManager_GetTexture(0x3D, 1);
    D_814077D8 = ResourceManager_GetTexture(0x3D, 2);
    D_814077DC = ResourceManager_GetTexture(0x3D, 3);
    D_814077E8 = ResourceManager_GetTexture(0x3F, 4);
    D_814077EC = ResourceManager_GetTexture(0x3F, 7);
    D_814077F0 = ResourceManager_GetTexture(0x3F, 9);
    D_814077F4 = ResourceManager_GetTexture(0x3F, 0xA);
    D_814077F8 = ResourceManager_GetTexture(0x3F, 1);
    D_814077FC = ResourceManager_GetTexture(0x3F, 2);
    D_81407800 = ResourceManager_GetTexture(0x3F, 3);
    D_81407804 = ResourceManager_GetTexture(0x3F, 5);
    D_81407808 = ResourceManager_GetTexture(0x3F, 6);
    D_8140780C = ResourceManager_GetTexture(0x3F, 8);
    D_81407810 = ResourceManager_GetTexture(0x3F, 0xB);
    D_81407814 = ResourceManager_GetTexture(0x33, 1);
    D_81407818 = ResourceManager_GetTexture(0x33, 4);
    D_8140781C = ResourceManager_GetTexture(0x33, 6);
    D_81407820 = ResourceManager_GetTexture(0x33, 0);
    D_81407824 = ResourceManager_GetTexture(0x33, 3);
    D_81407828 = ResourceManager_GetTexture(0x33, 5);
    D_814077E0 = ResourceManager_GetTexture(0x32, 0);
    D_814077E4 = ResourceManager_GetTexture(0x32, 1);
    Font_ClearItemGroups(&D_81420B20, 1);
    Font_SetItemGroups(&D_81420B20, 1);
    Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x31, 0), 0, 0);
}
void Fragment11_DrawThickPanelFrame(s32, s32, s32, s32);
void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);
void Font_ResetDrawState(void);
void Font_EndDraw(void);
void Font_SetActive(s32, s32);
void Font_Printf(s32, s32, const char *, ...);
void Font_PrintfAligned(s32, s32, s32, const char *, ...);
void *Text_GetString(s32, s32);

// Draw two choice rows and their heading with the large font.
// The caller supplies panel bounds and a transition fraction; the cursor updates its phase.
//@src/fragments/12/fragment12_E7C00.c
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawChoicePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent, s32 selected_row, f32 *cursor_phase) {
    const char *label_text;
    s32 inner_x;
    s32 inner_y;
    s32 inner_width;
    s32 inner_height;

    Fragment11_DrawThickPanelFrame(x, y, width, height);
    if (translucent != 0) {
        func_81607DB0(inner_x = x + 8, inner_y = y + 8, inner_width = width - 19, inner_height = height - 19,
                         transition, D_8140782C, D_81407830);
    } else {
        func_81607B1C(inner_x = x + 8, inner_y = y + 8, inner_width = width - 19, inner_height = height - 19,
                         transition, D_81407834, D_81407837);
    }
    if (!(transition > 0.1f)) {
        Gfx_SetScissorRect(&D_800D0510, (s16) inner_x, (s16) inner_y, (s16) inner_width, (s16) inner_height);
        Font_ResetDrawState();
        Font_SetActive(16, 1);
        label_text = Text_GetString(17, 5);
        // The clipping bounds are no longer needed; reuse X for the label column.
        inner_x = x + 81;
        Font_Printf(inner_x, y + 48, label_text);
        Font_Printf(inner_x, y + 78, Text_GetString(17, 6));
        Font_PrintfAligned(x + 129, y + 16, 3, Text_GetString(17, 4));
        Font_EndDraw();
        // Reuse Y for the selected row offset before advancing the cursor phase.
        inner_y = selected_row * 30;
        func_81608918(x + 31, y + inner_y + 48, cursor_phase);
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
}

// Draw two choice rows and their heading with the compact font.
// The caller supplies panel bounds and a transition fraction; the cursor updates its phase.
//@src/fragments/12/fragment12_E7C00.c
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawCompactChoicePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent, s32 selected_row, f32 *cursor_phase) {
    const char *label_text;
    s32 inner_x;
    s32 inner_y;
    s32 inner_width;
    s32 inner_height;

    Fragment11_DrawThickPanelFrame(x, y, width, height);
    if (translucent != 0) {
        func_81607DB0(inner_x = x + 8, inner_y = y + 8, inner_width = width - 19, inner_height = height - 19,
                         transition, D_8140783C, D_81407840);
    } else {
        func_81607B1C(inner_x = x + 8, inner_y = y + 8, inner_width = width - 19, inner_height = height - 19,
                         transition, D_81407844, D_81407847);
    }
    if (!(transition > 0.1f)) {
        Gfx_SetScissorRect(&D_800D0510, (s16) inner_x, (s16) inner_y, (s16) inner_width, (s16) inner_height);
        Font_ResetDrawState();
        Font_SetActive(8, 1);
        label_text = Text_GetString(17, 5);
        // The clipping bounds are no longer needed; reuse X for the label column.
        inner_x = x + 81;
        Font_Printf(inner_x, y + 40, label_text);
        Font_Printf(inner_x, y + 66, Text_GetString(17, 6));
        Font_PrintfAligned(x + 14, y + 14, 0, Text_GetString(17, 4));
        Font_EndDraw();
        // Reuse Y for the selected row offset before advancing the cursor phase.
        inner_y = selected_row * 26;
        func_81608918(x + 31, y + inner_y + 40, cursor_phase);
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
}

void Font_SetLineHeight(s32);
s32 Text_CountLines(u8 *);
s32 func_8004C594(s32, s32);
void *Text_FormatString(void *, s32, s32, s32);
extern u8 D_81407870[];
extern u8 D_81407874[];
// Draw table 17 message 8; messages shorter than two lines start 15 pixels lower.
//@src/fragments/12/fragment12_E7C00.c
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawMessagePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent) {
#ifndef VERSION_JP
    u8 *message;
    s32 line_offset;

    message = Text_GetString(17, 8);
    if (Text_CountLines(message) >= 2) {
        line_offset = 0;
    } else {
        line_offset = 15;
    }
#endif
    Fragment11_DrawThickPanelFrame(x, y, width, height);
    if (translucent != 0) {
        func_81607DB0(x + 8, y + 8, width - 19, height - 19,
                         transition, D_8140784C, D_81407850);
    } else {
        func_81607B1C(x + 8, y + 8, width - 19, height - 19,
                         transition, D_81407854, D_81407857);
    }
    if (!(transition > 0.1f)) {
        Gfx_SetScissorRect(&D_800D0510, (s16)(x + 8), (s16)(y + 8), (s16)(width - 19), (s16)(height - 19));
        Font_ResetDrawState();
        Font_SetActive(16, 1);
        Font_SetLineHeight(30);
#ifdef VERSION_JP
        Font_PrintfAligned(x + 85, y + 16, 3, (const char *)Text_GetString(17, 8));
#else
        Font_PrintfAligned(x + 85, y + line_offset + 16, 3, (const char *)message);
#endif
        Font_EndDraw();
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
}

// Format value slot 3 into table 17 message 7, then draw it inside the panel.
//@src/fragments/12/fragment12_E7C00.c
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawValueMessagePanel(s32 x, s32 y, s32 width, s32 height, s32 value, f32 transition, s32 translucent) {
    char formatted_text[128];

    Fragment11_DrawThickPanelFrame(x, y, width, height);
    if (translucent != 0) {
        func_81607DB0(x + 8, y + 8, width - 19, height - 19,
                         transition, D_8140785C, D_81407860);
    } else {
        func_81607B1C(x + 8, y + 8, width - 19, height - 19,
                         transition, D_81407864, D_81407867);
    }
    if (!(transition > 0.1f)) {
        func_8004C594(3, value);
        Text_FormatString(formatted_text, 128, 17, 7);
        Gfx_SetScissorRect(&D_800D0510, (s16)(x + 8), (s16)(y + 8), (s16)(width - 19), (s16)(height - 19));
        Font_ResetDrawState();
        Font_SetActive(16, 1);
        Font_SetLineHeight(30);
        Font_PrintfAligned(x + 129, y + 16, 3, formatted_text);
        Font_EndDraw();
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
}

// Format value slot 3 into table 17 message 7, then draw it inside the panel.
//@src/fragments/12/fragment12_E7C00.c
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawCompactValueMessagePanel(s32 x, s32 y, s32 width, s32 height, s32 value, f32 transition, s32 translucent) {
    char formatted_text[128];

    Fragment11_DrawThickPanelFrame(x, y, width, height);
    if (translucent != 0) {
        func_81607DB0(x + 8, y + 8, width - 19, height - 19,
                         transition, D_8140786C, D_81407870);
    } else {
        func_81607B1C(x + 8, y + 8, width - 19, height - 19,
                         transition, D_81407874, D_81407877);
    }
    if (!(transition > 0.1f)) {
        func_8004C594(3, value);
        Text_FormatString(formatted_text, 128, 17, 7);
        Gfx_SetScissorRect(&D_800D0510, (s16)(x + 8), (s16)(y + 8), (s16)(width - 19), (s16)(height - 19));
        Font_ResetDrawState();
        Font_SetActive(8, 1);
        Font_SetLineHeight(26);
        Font_PrintfAligned((width / 2) + x, y + 14, 3, formatted_text);
        Font_EndDraw();
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
}

extern s32 Texture_LoadBlock(u8 *);
void func_81401178(s32 arg0) {
    s32 var_v0;
    if (arg0 >= 0) {
        var_v0 = arg0;
    } else {
        var_v0 = 0;
    }
    Texture_LoadBlock(D_814077D0[var_v0]);
}

/* mkdraft:func_814011B4 begin */
void func_814011B4(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 d;
    f32 w;
    f32 s;
    s32 pad[2]; // FAKE: reserves the target's 0x40-byte frame; diff score 50 without it.
    volatile f32 sp28; // FAKE: forces arg1 to stay in memory across the bounds tests; diff score 395 without the volatility.

    d = ((f32) * (u16 *)(D_814077D0[0] + 2) * arg2 * 0.5f) + 1.0f;
    if (!((f32) arg0 < -d)) {
        sp28 = (f32) arg1;
        if (!(sp28 < -d) && !((640.0f + d) < (f32) arg0) && !((480.0f + d) < sp28)) {
            {
                Gfx *_g = D_800D0510++;
                _g->words.w0 = 0xFB000000;
                _g->words.w1 = ((u32) (255.0f * arg3) & 0xFF) | ~0xFF;
            }
            s = 1.0f / arg2;
            w = 2.0f * d;
            func_81602240((f32) arg0 - d, sp28 - d, w, w, 0, 0, s, s);
        }
    }
}
/* mkdraft:func_814011B4 end */

void func_81401394(void) {
    Texture_LoadBlock(D_814077C0);
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetCombine(D_800D0510++, 0xFFB3FF, 0xFF65FEFF);
}

// Eight-byte header at the start of a texture returned by ResourceManager_GetTexture; same
// layout as TextureRenderHeader in src/4CC20.c.
//@src/4CC20.c

void func_81401404(s32 arg0, s32 arg1, f32 arg2) {
    TextureRenderHeader *texture;
    f32 width;
    f32 height;

    texture = (TextureRenderHeader *)D_814077C0;
    width = texture->width * arg2;
    height = texture->height * arg2;
    func_81602240(arg0 - width * 0.5f, arg1 - height * 0.5f, width, height, 0, 0, 1.0f / arg2, 1.0f / arg2);
}

/* mkdraft:func_814014C8 begin */
extern Gfx *Gfx_AllocDisplayList(s32);


void func_814014C8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *arg6, u8 *arg7) {
    Vtx *vtx;

    vtx = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
    func_816083A4();
    if (arg5 != 0) {
        Gfx_SetVertexAttributes(&vtx[0], (s16)arg1, (s16)arg2, -1, 0, ((u16 *)arg0)[1] << 5, arg6[0], arg6[1], arg6[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[1], (s16)(arg1 + arg3), (s16)arg2, -1, ((u16 *)arg0)[0] << 5, ((u16 *)arg0)[1] << 5, arg6[0], arg6[1], arg6[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[2], (s16)arg1, (s16)(arg2 + arg4), -1, 0, 0, arg7[0], arg7[1], arg7[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[3], (s16)(arg1 + arg3), (s16)(arg2 + arg4), -1, ((u16 *)arg0)[0] << 5, 0, arg7[0], arg7[1], arg7[2], 0xFF);
    } else {
        Gfx_SetVertexAttributes(&vtx[0], (s16)arg1, (s16)arg2, -1, 0, 0, arg6[0], arg6[1], arg6[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[1], (s16)(arg1 + arg3), (s16)arg2, -1, ((u16 *)arg0)[0] << 5, 0, arg6[0], arg6[1], arg6[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[2], (s16)arg1, (s16)(arg2 + arg4), -1, 0, ((u16 *)arg0)[1] << 5, arg7[0], arg7[1], arg7[2], 0xFF);
        Gfx_SetVertexAttributes(&vtx[3], (s16)(arg1 + arg3), (s16)(arg2 + arg4), -1, ((u16 *)arg0)[0] << 5, ((u16 *)arg0)[1] << 5, arg7[0], arg7[1], arg7[2], 0xFF);
    }
    gDPPipeSync(D_800D0510++);
    gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, 0, 1);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gSPClearGeometryMode(D_800D0510++, G_ZBUFFER | G_LIGHTING);
    gDPSetCombine(D_800D0510++, 0xFC40C281, 0xFF87FFFF);
    gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
    gSPVertex(D_800D0510++, (u32)vtx & 0x1FFFFFFF, 4, 0);
    gSP2Triangles(D_800D0510++, 0, 2, 3, 0, 0, 3, 1, 0);
}
/* mkdraft:func_814014C8 end */

// Existing color payloads immediately before the upper animation state.
u8 D_81407870[4] = { 100, 100, 100, 100 };
u8 D_81407874[6] = { 0, 0, 0, 100, 100, 100 };
f32 __sinf(f32);
s32 func_814028A0(s32);

// Draw the upper panel from the screen top, its type image, and sine-faded ornaments.
//@src/fragments/12/fragment12_E7C00.c
void Fragment12_DrawUpperAnimatedPanel(s32 x, s32 y, u8 type_index, u8 *edge_color, u8 *fill_color, s32 ornament_count) {
    static s32 ornament_phase = 0;
    static s32 cycle_counter = 0;
    f32 fill_height;
    s32 cycle_position;
    s32 i;
    s32 center_x;
    s32 ornament_y;
    s32 phase_index;

    fill_height = (f32)(y - ((TextureRenderHeader *)D_814077C8)->height);
    ornament_phase += func_816092FC();
    cycle_counter += func_816092FC();
    if (ornament_phase >= 75) {
        ornament_phase -= 75;
    }
    cycle_position = cycle_counter;
    if (cycle_position >= 30) {
        cycle_counter = cycle_position - 30;
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetRenderMode(D_800D0510++, G_RM_OPA_SURF | AA_EN | CVG_X_ALPHA | ALPHA_CVG_SEL, G_RM_OPA_SURF2);
    Texture_LoadBlock(D_814077C8);
    gDPSetColor(D_800D0510++, G_SETENVCOLOR,
        _SHIFTL(edge_color[1], 16, 8) | _SHIFTL(edge_color[2], 8, 8) |
        _SHIFTL(edge_color[0], 24, 8) | 255);
    func_81602240((f32)x, (f32)(y - ((TextureRenderHeader *)D_814077C8)->height), (f32)((TextureRenderHeader *)D_814077C4)->width,
                 (f32)((TextureRenderHeader *)D_814077C8)->height, 0, 0, 1.0f, 1.0f);
    gSPDisplayList(D_800D0510++, D_80094F50);
    Texture_LoadBlock(D_814077C4);
    func_814014C8(D_814077C4, x, 0, ((TextureRenderHeader *)D_814077C4)->width,
                 (s32)fill_height, 1, fill_color, edge_color);
    func_8140225C(x, y - ((TextureRenderHeader *)D_814077C8)->height - 156, 0, type_index);
    gSPDisplayList(D_800D0510++, D_80094E38);
    func_81401394();
    i = 0;
    if (ornament_count > 0) {
        do {
            center_x = ((TextureRenderHeader *)D_814077C4)->width / 2 + x;
            ornament_y = y - func_814028A0(i);
            phase_index = (i * 65 + ornament_phase) % 75;
            gDPSetPrimColor(D_800D0510++, 0, 0, 255, 255, 255,
                (u32)((__sinf((f32)phase_index * TWO_PI_F / 75.0f) * 0.5f + 0.5f) * 205.0f + 50.0f));
            func_81401404(center_x, ornament_y, 1.0f);
            i++;
        } while (i != ornament_count);
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
}


// Draw the lower panel to the screen bottom, its type image, and sine-faded ornaments.
//@src/fragments/12/fragment12_E7C00.c
void Fragment12_DrawLowerAnimatedPanel(s32 x, s32 y, u8 type_index, u8 *edge_color, u8 *fill_color, s32 ornament_count) {
    static s32 ornament_phase = 0;
    static s32 cycle_counter = 0;
    f32 fill_height;
    s32 cycle_position;
    s32 i;
    s32 center_x;
    s32 ornament_y;
    s32 phase_index;

    fill_height = (f32)(-y - ((TextureRenderHeader *)D_814077C8)->height + 480);
    ornament_phase += func_816092FC();
    cycle_counter += func_816092FC();
    if (ornament_phase >= 75) {
        ornament_phase -= 75;
    }
    cycle_position = cycle_counter;
    if (cycle_position >= 30) {
        cycle_counter = cycle_position - 30;
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetRenderMode(D_800D0510++, G_RM_OPA_SURF | AA_EN | CVG_X_ALPHA | ALPHA_CVG_SEL, G_RM_OPA_SURF2);
    Texture_LoadBlock(D_814077CC);
    gDPSetColor(D_800D0510++, G_SETENVCOLOR,
        _SHIFTL(edge_color[1], 16, 8) | _SHIFTL(edge_color[2], 8, 8) |
        _SHIFTL(edge_color[0], 24, 8) | 255);
    func_81602240((f32)x, (f32)y, (f32)((TextureRenderHeader *)D_814077C4)->width,
                 (f32)((TextureRenderHeader *)D_814077C8)->height, 0, 0, 1.0f, 1.0f);
    gSPDisplayList(D_800D0510++, D_80094F50);
    Texture_LoadBlock(D_814077C4);
    func_814014C8(D_814077C4, x, ((TextureRenderHeader *)D_814077C8)->height + y, ((TextureRenderHeader *)D_814077C4)->width,
                 (s32)fill_height, 0, edge_color, fill_color);
    func_8140225C(x, y + 143, 1, type_index);
    gSPDisplayList(D_800D0510++, D_80094E38);
    func_81401394();
    i = 0;
    if (ornament_count > 0) {
        do {
            center_x = ((TextureRenderHeader *)D_814077C4)->width / 2 + x;
            ornament_y = func_814028A0(i) + y;
            phase_index = (i * 65 + ornament_phase) % 75;
            gDPSetPrimColor(D_800D0510++, 0, 0, 255, 255, 255,
                (u32)((__sinf((f32)phase_index * TWO_PI_F / 75.0f) * 0.5f + 0.5f) * 255.0f));
            func_81401404(center_x, ornament_y, 1.0f);
            i++;
        } while (i != ornament_count);
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
}

void func_8140225C(s32 x, s32 y, s32 mode, u8 type) {
    u8 *image;

    image = D_81407810;
    switch (type) {
        case 1: image = D_814077E8; break;
        case 2: image = D_814077EC; break;
        case 4: image = D_814077F0; break;
        case 8: image = D_814077F4; break;
        case 3: image = D_814077F8; break;
        case 5: image = D_814077FC; break;
        case 9: image = D_81407800; break;
        case 6: image = D_81407804; break;
        case 10: image = D_81407808; break;
        case 12: image = D_8140780C; break;
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    Texture_LoadBlock(image);
    gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255);
    if (mode != 0) {
        func_81602240(x, y,
            *(u16 *)(image + 0),
            *(u16 *)(image + 2),
            *(u16 *)(image + 0),
            *(u16 *)(image + 2),
            -1.0f, -1.0f);
    } else {
        func_81602240(x, y,
            *(u16 *)(image + 0),
            *(u16 *)(image + 2),
            0, 0,
            1.0f, 1.0f);
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
}


// Draws texture `index` of the consecutive pointers D_81407814..D_81407828, which
// func_814005B0 fills from ResourceManager_GetTexture(0x33, n), at (x, y) using the width and
// height in the texture header's first two u16 fields. Texture_LoadBlock loads it:
//@src/4CC20.c
void func_814024B4(s32 x, s32 y, s32 index) {
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetRenderMode(D_800D0510++, 0x0F0A7008, 0);
    Texture_LoadBlock((&D_81407814)[index]);
    func_81602240(x, y, *(u16 *)(&D_81407814)[index], *(u16 *)((&D_81407814)[index] + 2), 0, 0, 1.0f, 1.0f);
    gSPDisplayList(D_800D0510++, D_80094F50);
}

s32 Font_MeasureTextExtent(s32, s32, const char *, ...);
s32 Texture_Draw(s32, s32, s32, s32, s32);
// Original footer format payloads, including the unused measurement debug string.
const char D_814078D0[4] = "";
#ifdef VERSION_JP
const char D_814078D4[8] = "%s%s";
#else
const char D_814078D4[20] = "%s%s\0\0\0\0<LENGTH>%d\n";
const char D_814078E8[8] = "%s%s";
#endif
const char D_814078F0[12] = "%s%s%s%s";
// Scroll table 17 entries 0/1 and optional suffix 9 through the 286-pixel footer clip.
//@src/fragments/11/fragment11_D9DE0.c
void Fragment12_DrawScrollingFooter(s32 single_copy, s32 include_suffix) {
    static s32 scroll_position = 0;
    static u8 frame_color[4] = { 0, 0, 0, 120 };
    s32 cycle_width;
    const char *main_text;
    const char *suffix;
    main_text = Text_GetString(17, single_copy ? 1 : 0);
    if (include_suffix) {
        suffix = Text_GetString(17, 9);
    } else {
        suffix = D_814078D0;
    }
    scroll_position += 2;
    cycle_width = Font_MeasureTextExtent(8, 1, D_814078D4, main_text, suffix);
#ifndef VERSION_JP
    if (single_copy) {
        cycle_width += 286;
    }
#endif
    if (cycle_width < scroll_position) {
        scroll_position -= cycle_width;
    }

    gSPDisplayList(D_800D0510++, D_80094E38);
    func_81605950();
    func_816059CC(38, 417, 219, 36, frame_color);
    func_816059CC(253, 417, 302, 36, frame_color);
    gSPDisplayList(D_800D0510++, D_80094E38);
    Texture_Draw(54, 423, (s32)D_814077E0, 0, 0);
    Texture_Draw(146, 423, (s32)D_814077E4, 0, 0);
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    Font_Printf(80, 425, Text_GetString(17, 2));
    Font_Printf(172, 425, Text_GetString(17, 3));
    Gfx_SetScissorRect(&D_800D0510, 261, 425, 286, 20);
#ifdef VERSION_JP
    Font_EnableGlyphClipping();
    do {
#else
    if (single_copy) {
        Font_Printf(547 - scroll_position, 425, D_814078E8, main_text, suffix);
    } else {
#endif
        Font_Printf(261 - scroll_position, 425, D_814078F0, main_text, suffix, main_text, suffix);
#ifdef VERSION_JP
    } while (0); // FAKE
#else
    }
#endif
    Font_EndDraw();
    Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
}

// Existing initialized word after the footer state; its consumer is unknown.
s32 D_81407894 = 1000;

s32 func_814028A0(s32 arg0) {
    return (s32) (((((f32) arg0 + 0.5f) * 22.0f) + 17.0f) - 6.0f);
}
