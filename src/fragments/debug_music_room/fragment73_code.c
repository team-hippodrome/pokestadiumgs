#include "global.h"
#include "fragment73.h"
#include "3280.h"
#include "4420.h"
#include "44E70.h"
#include "47580.h"
#include "4CC20.h"
#include "65820.h"
#include "78D0.h"
#include "audio_cue_dispatch.h"


extern s32 PokeIcon_AllocLoadContext(s32);
extern void PokeIcon_InitResourceArchives(void);
extern void _bzero(void *, s32);
extern s16 func_8002263C(void);
extern u8 *ModelPreview_Create(s32, s32, s32);
extern void ModelPreview_SetClearColor(u8 *, s32);
extern void ModelPreview_SetSpecies(u8 *, s32);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s32, s32);
extern f32 D_8F500990[];
void func_8F500020(void) {
    // Preview state at 0x8F5009A0 (cleared from +8). IDO shares one lui across
    // neighbouring field stores only for a function-scope static; datamig_bss.ld
    // pins this object's .bss at 0x8F5009A0.
    static struct {
        s32 unk_00;
        s32 unk_04;
        s16 unk_08;
        s16 unk_0A;
        s16 unk_0C;
        s16 unk_0E;
        s16 unk_10;
        void *unk_14;
        u8 *unk_18;
        s32 unk_1C;
    } D_8F5009A0;
    u8 *p;
    s32 sp20 = PokeIcon_AllocLoadContext(1);

    PokeIcon_InitResourceArchives();
    _bzero(&D_8F5009A0.unk_08, 0x18);
    D_8F5009A0.unk_08 = 0;
    D_8F5009A0.unk_0A = 0;
    D_8F5009A0.unk_0C = 1;
    D_8F5009A0.unk_0E = func_8002263C();
    D_8F5009A0.unk_10 = 0;
    D_8F5009A0.unk_18 = ModelPreview_Create((s32)(D_8F5009A0.unk_14 = (void *)sp20), 0x80, 0x80);
    ModelPreview_SetClearColor(D_8F5009A0.unk_18, 0);
    D_8F5009A0.unk_1C = 0;
    *(u16 *)D_8F5009A0.unk_18 &= 0xFFFD;
    *(u16 *)D_8F5009A0.unk_18 &= 0xFFFB;
    ModelPreview_SetSpecies(D_8F5009A0.unk_18, 0xAC);
    *(f32 *)(D_8F5009A0.unk_18 + 0x10) *= D_8F500990[0];
    if (*(u8 **)(*(u8 **)(D_8F5009A0.unk_18 + 0x18) + 0xC)) {} // FAKE: moves the camera pointer from v0 to v1.
    p = *(u8 **)(*(u8 **)(D_8F5009A0.unk_18 + 0x18) + 0xC);
    Camera_ComputeEyeFromAngles(p + 0xB4, p + 0xA8, 1250.0f, 0x71C, 0);
}

extern void Font_SetEnvColor(s32, s32, s32, s32);
extern s32 func_8004C594(s32, s32);
s16 D_8F500980[2] = { 0x28, 0x29 };
void func_8F500130(void) {
    s16* selected;
    s32 y;
    s16* item;
    char buffer[64];
    s32 i;
    s32 footerEntry;

    Font_ResetDrawState();
    selected = &D_8F5009A8;
    Font_SetActive(16, 0);
    Font_EnableTwoCycleTexturing();
    Font_SetEnvColor(0, 0, 255, 255);
    Font_SetPrimColor(255, 255, 255, 255);
    Font_PrintfAligned(320, 120, 1, Text_GetString(0x42, 9));
    Font_DisableTwoCycleTexturing();
    Font_SetActive(8, 0);
    func_8004C594(3, D_8F5009AC);
    for (i = 0, item = D_8F500980, y = 190; i < 2; i++, item++) {
        if (i == *selected) {
            Font_SetEnvColor(255, 255, 0, 255);
        } else {
            Font_SetEnvColor(255, 255, 255, 255);
        }
        Font_Printf(160, y, Text_FormatString(buffer, 64, 0x42, *item));
        y += 24;
    }
    Font_SetActive(8, 0);
    Font_SetEnvColor(255, 255, 255, 255);
    selected = &D_8F5009AA;
    func_8004C594(3, *selected);
    Font_SetLineHeight(22);
    footerEntry = *selected != 0 ? 0x2A : 0x2B;
    Font_PrintfAligned(320, 280, 3, Text_FormatString(buffer, 64, 0x42, footerEntry));
    Font_EndDraw();
}

void func_8F5002F4(void) {
    static s32 sX = 0xC0;
    static s32 sY = 0x118;
    u8 *p;
    s32 i;
    s32 off;

    p = (u8 *)D_8F5009BC;
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetRenderMode(D_800D0510++, 0x0F0A7008, 0);
    for (i = 0; i < 8; i++) {
        Gfx_DrawTextureRgba16(sX, sY + i * 0x10, 0x80, 0x10, p + i * 0x1000, 0x80, 0);
        Gfx_DrawTextureRgba16(sX + 0x80, sY + i * 0x10, 0x80, 0x10, p + i * 0x1000, 0x80, 0);
    }
}

s32 D_8F50098C = 0;
f32 D_8F500990[4] = { 0.6f, 0.0f, 0.0f, 0.0f };

extern s32 ModelAnim_IsFinished(void*);
extern void ModelAnim_SetResourceAnimation(void*, void*, s32);
extern s32 ModelPreview_Render(void*);
extern void BgStage_DrawFrame(void);
extern void Ui_DrawAnimatedTextureMarker(s16, s16);
extern void BgStage_AdvanceFrame(void);
void func_8F500414(void) {
    s16* animation;
    u8* node = *(u8**)(D_8F5009B8 + 0x1C);

    animation = &D_8F5009B0;
    if (ModelAnim_IsFinished(node)) {
        if (*animation == 0) {
            if (D_8F5009AA != 0) {
                *animation = 7;
            }
        } else {
            if (D_8F5009AA == 0) {
                *animation = 0;
            }
        }
        ModelAnim_SetResourceAnimation(D_8F5009B4, node, -1);
        ModelAnim_SetResourceAnimation(D_8F5009B4, node, *animation);
    }
    D_8F5009BC = ModelPreview_Render(D_8F5009B8);
    BgStage_DrawFrame();
    Gfx_DrawScreenBackground(D_8F5009A0);
    func_8F5002F4();
    func_8F500130();
    gSPDisplayList(D_800D0510++, D_80094E38);
    Ui_DrawAnimatedTextureMarker(120, D_8F5009A8 * 24 + 194);
    BgStage_AdvanceFrame();
}

#include "35D60.h"
#include "controller.h"


extern void Audio_FadeOutMusic(s32);
extern void Audio_PlayMusicImmediate(s32);


s32 func_8F500544(void) {
    s16* sel = &D_8F5009A8;
    s32 result = 0;
    s32 prev = sel[0];
    s32 prevSel = sel[2];
    s16* cur = &D_8F5009A8;
    s16* pick = &D_8F5009AC;
    // FAKE: D_8F5009AE is the column count, the s16 stored directly after the picked
    // column, so pick + 1 is its address. Naming the symbol instead puts its address
    // constant in the case-0 block; deriving it from pick keeps `lui`/`lh` inside each
    // clamp arm (score 270 without this line).
    s16* lim = pick + 1;
    s16* alt = &D_8F5009AA;

    if ((D_80087200->buttonsRepeat) & 0x800) {
        *cur = *cur - 1;
        if (*cur < 0) {
            *cur = 0;
        }
    }
    if ((D_80087200->buttonsRepeat) & 0x400) {
        *cur = *cur + 1;
        if (*cur >= 2) {
            *cur = 1;
        }
    }
    if (prev != *cur) {
        Audio_PlayCue(1);
    }
    switch (*cur) {
    case 0:
        if ((D_80087200->buttonsRepeat) & 0x200) {
            *pick = *pick - 1;
            if (*pick <= 0) {
                *pick = *lim;
            }
        }
        if ((D_80087200->buttonsRepeat) & 0x100) {
            *pick = *pick + 1;
            if (*pick >= *lim) {
                *pick = 1;
            }
        }
        if (prevSel != *pick) {
            Audio_PlayCue(1);
        }
        if ((D_80087200->buttonsPressed) & 0x8000) {
            // FAKE: a named s32 copy of the picked column. Passing D_8F5009AC straight
            // to the call hoists its `lui` above the buttonsPressed load; through a
            // local, the column address is materialized in this block and loaded in
            // the `jal` delay slot, as retail does (score 230 without these two lines;
            // an s16 local scores 35).
            s32 v = *pick;
            Audio_PlayMusicImmediate(v);
            *alt = *pick;
        } else if (((D_80087200->buttonsPressed) & 0x4000) && *alt != 0) {
            *alt = 0;
            Audio_FadeOutMusic(0x28);
        }
        break;
    case 1:
        if ((D_80087200->buttonsPressed) & 0x8000) {
            result = 1;
            Audio_PlayCue(2);
        }
        break;
    }
    return result;
}

extern s32 StageContext_GetFadeMode(void);
extern void StageFade_StartFromTransparent(s32);
s32 func_8F500774(s32 incoming) {
    s32 state = incoming;
    switch (incoming) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            state = 1;
        }
        break;
    case 1:
        if (func_8F500544() != 0) {
            state = 2;
            StageFade_StartFromTransparent(5);
            Audio_FadeOutAllForStage(10);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            state = 3;
        }
        break;
    }
    return state;
}

extern void StageFade_StartFromOpaque(s32);
extern void StageLoader_RunFrames(s32);
void func_8F500810(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        func_8F500414();
        temp_v0 = func_8F500774(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 3);
}

extern s32 StageContext_Allocate(s32, s32, s32, s32, s32, s32);
extern s32 func_8004C4B0(s32);
extern s32 ResourceManager_LoadImage(s32);
extern u8 D_1000000[], D_446E30[], D_447D00[];
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void func_80047610(void);
extern void func_8004C398(void);
s32 fragment73_main(s32 arg0, s32 arg1) {
    s32 configuration;
    main_pool_push_state(0x42474D50);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    configuration = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(7);
    ResourceManager_LoadTextureFile(0x79);
    func_8004C4B0(0x42);
    D_8F5009A0 = ResourceManager_LoadImage(0x16);
    Font_Init(0x18, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8F500020();
    StageContext_Activate(configuration);
    func_8F500810();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x42474D50);
    return 0;
}
