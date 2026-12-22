#include "global.h"
#include "controller.h"
#include "fragment16.h"
#include "44E70.h"
#include "517E0.h"
#include "6670.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "4CC20.h"
#include "3280.h"
#include "4420.h"
#include "47580.h"
#include "4AC10.h"
#include "6DDA0.h"
#include "78D0.h"
#include "26850.h"
#include "36220.h"
#include "3A00.h"
#include "4F800.h"
#include "4EE50.h"
extern void _bzero(void *, s32);

// Text ids for Fragment16_DrawSelectionList.
s16 D_82001C10[20] = { 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, US_JP(68, 67), US_JP(69, 68), US_JP(70, 69), US_JP(71, 70), US_JP(72, 71), US_JP(0, 72) };
s32 D_82001C38[][2] = {
    { 0, 5 },
    { 0, 4 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
    { 0, 5 },
#ifdef VERSION_JP
    { 0, 5 },
#endif
};
void *D_82001CD0 = NULL;
s32 D_82001CD4 = 0;


// The initializer clears this 0x144-byte state: a 22-byte header,
// a 15-by-20 signed-byte grid, and natural trailing alignment.
//@src/2CA0.c
static F16State1D58 sState1D58;

void Fragment16_InitGridState(void) {
    F16State1D58 *state = &sState1D58;

    _bzero(&sState1D58, sizeof(sState1D58));
    state->controls[0] = 0;
    state->controls[1] = 0;
    state->controls[2] = D_82001ED6;
    state->controls[3] = Save_GetRivalRoundsBeaten();
    state->resources[0] = ResourceManager_LoadImage(0);
    state->resources[1] = ResourceManager_LoadImage(1);
    state->resources[2] = ResourceManager_LoadImage(28);
}

s32 func_82000098(void) {
    s32 ret = 0;
    F16State1D58 *state = &sState1D58;
    if (*(s16 *)((u8 *)&D_82001D58 + 4) < *(s16 *)((u8 *)&D_82001D58 + 6)) {
        state->controls[0] = 1;
        state->controls[1] = 0;
        D_82001D6C = -1;
        ret = 1;
        Audio_PlayCue(350);
    }
    return ret;
}

/* mkdraft:Fragment16_UpdateGridFill begin */
// Legacy view of controls[2], retaining its existing object symbol.

// Fill the transition grid; once every cell reaches five, commit the
// target selection to the saved settings and the current state.
void Fragment16_UpdateGridFill(void) {
    s32 found;
    s32 index;
    s32 level;
    s8 *base;
    s8 *p;
    s16 *sel;
    s16 *flag;
    F16State1D58 *state = &sState1D58;

    flag = &D_82001D58;
    if (*flag == 1) {
        found = 1;
        sel = &D_82001D6C;
        if (*sel < 300) {
            *sel = *sel + 1;
        }
        level = 14;
        base = (s8 *)D_82001E70;
        for (; level >= 0; level--) {
            index = 0;
            p = base + 0x16;
            for (; index < 20; index++, p++) {
                if (*sel >= 33 - index - level) {
                    if (*p < 5) {
                        (*p)++;
                    }
                }
                if (*p != 5) {
                    found = 0;
                }
            }
            base -= 0x14;
        }
        if (found != 0) {
            s16 *controls = state->controls;
            s16 selection;
            controls[0] = 0;
            controls[1] = 0;
            selection = controls[3];
            D_82001ED6 = selection;
            D_82001D5C = selection;
            Save_SetOptions((Quad800548C4 *)D_82001ED0);
        }
    }
}
/* mkdraft:Fragment16_UpdateGridFill end */

/* mkdraft:func_820001F0 begin */


void func_820001F0(s16 *arg0) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 index;
    s32 alpha;
    s32 step;

    Gfx_ResetScreenScissor();
    width = 640;
    height = 480;
    step = 32;
    for (y = 0; y < height; y += step) {
        for (x = 0; x < width; x += step) {
            s32 texture;

            index = (y / step) * 20 + (x / step);
            texture = ((s32 *)((u8 *)arg0 + 8))[arg0[3]] + index * 0x200;
            if (((s8 *)arg0)[index + 0x16] == 5) {
                gDPLoadTextureBlock(D_800D0510++, (u8 *)(texture), G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                                    G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gSPTextureRectangle(D_800D0510++, x << 2, y << 2, (x + step) << 2, (y + step) << 2, G_TX_RENDERTILE,
                                    0, 0, 0x200, 0x200);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    for (y = 0; y < height; y += step) {
        for (x = 0; x < width; x += step) {
            s32 texture;

            index = (y / step) * 20 + (x / step);
            texture = ((s32 *)((u8 *)arg0 + 8))[arg0[3]] + index * 0x200;
            alpha = ((s8 *)arg0)[index + 0x16] * 255 / 5;
            if (alpha > 0 && alpha < 255) {
                gDPPipeSync(D_800D0510++);
                gDPSetEnvColor(D_800D0510++, 255, 255, 255, alpha);
                gDPLoadTextureBlock(D_800D0510++, (u8 *)(texture), G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                                    G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gSPTextureRectangle(D_800D0510++, x << 2, y << 2, (x + step) << 2, (y + step) << 2, G_TX_RENDERTILE,
                                    0, 0, 0x200, 0x200);
            }
        }
    }
}
/* mkdraft:func_820001F0 end */

void func_820006B8(void) {
    s16 *base = &D_82001D58;
    s32 *table = (s32 *)((u8 *)base + 8);
    Gfx_DrawScreenBackground(table[*(s16 *)((u8 *)base + 4)]);
    if (*base == 1) {
        func_820001F0(base);
    }
}

static Fragment16FadeState sFadeState;


s32 func_8200070C(void) {
    Fragment16FadeState *fade = &sFadeState;

    _bzero(&D_82001EA0, 0xC);
    fade->mode = 0;
    fade->counter = 0;
    fade->alpha = 0;
    fade->unk_08 = 0x140;
#ifdef VERSION_JP
    fade->unk_0A = 0x178;
    if (func_800060E8() & 1) {
#else
    if (Game_GetLanguageMode() == 0) {
        D_82001EAA = 0x178;
    } else {
        D_82001EAA = 0x141;
    }
    if (func_800061EC()) {
#endif
        fade->flags |= 1;
    }
}


// Steps the overlay fade: mode 1 waits, then covers the screen and starts the
// mode-2 blink; mode 3 pulses until the overlay is opaque past the limit, then
// mode 4 ramps it back to clear and finishes in mode 5.
void func_82000794(void) {
    // Phase lengths in frames (D_82001CD8..D_82001CEC). IDO reloads them
    // after calls only as statics of this function.
    static s32 sBlinkFadeIn = 16;
    static s32 sBlinkHold = 20;
    static s32 sBlinkFadeOut = 16;
    static s32 sPulseFadeIn = 2;
    static s32 sPulseHold = 1;
    static s32 sPulseFadeOut = 2;
    s32 pad[2];
    s32 period;
    s32 limit;
    s32 phase;
    Fragment16FadeState *fade = &sFadeState;

    period = sPulseFadeIn + sPulseHold + sPulseFadeOut;
    switch (fade->mode) {
        case 1:
            fade->counter++;
            if (fade->counter < Display_GetRefreshRate() * 2 / 5) {
                fade->mode = 2;
                fade->alpha = 255;
                fade->flags |= 2;
                fade->counter = sBlinkHold;
            }
            break;
        case 2:
            fade->counter = (fade->counter + 1) % 64;
            if (fade->counter < sBlinkFadeIn) {
                fade->alpha = fade->counter * 255 / sBlinkFadeIn;
            } else if (fade->counter < sBlinkFadeIn + sBlinkHold) {
                fade->alpha = 255;
            } else if (fade->counter < sBlinkFadeIn + sBlinkHold + sBlinkFadeOut) {
                phase = fade->counter - sBlinkFadeIn - sBlinkHold;
                fade->alpha = 255 - phase * 255 / sBlinkFadeOut;
            } else {
                fade->alpha = 0;
            }
            break;
        case 3:
            fade->counter++;
            if (D_82001D50 != 0) {
                limit = Display_GetRefreshRate() * 3 / 5;
            } else {
                limit = 10;
            }
            if (fade->counter >= limit && fade->alpha == 255) {
                fade->mode = 4;
                fade->alpha = 255;
                fade->counter = 0;
            } else {
                phase = fade->counter % period;
                if (phase < sPulseFadeIn) {
                    fade->alpha = phase * 255 / sPulseFadeIn;
                } else if (phase < sPulseFadeIn + sPulseHold) {
                    fade->alpha = 255;
                } else if (phase < sPulseFadeIn + sPulseHold + sPulseFadeOut) {
                    fade->alpha = 255 - (phase - sPulseFadeIn - sPulseHold) * 255 / sPulseFadeOut;
                } else {
                    fade->alpha = 0;
                }
            }
            break;
        case 4:
            limit = Display_GetRefreshRate() * 2 / 5;
            fade->counter++;
            fade->alpha = 255 - fade->counter * 255 / limit;
            if (fade->counter < limit) {
                fade->mode = 5;
                fade->alpha = 0;
                fade->counter = 0;
            }
            break;
    }
}

// Gradient colours read by Fragment16_DrawSelectionList and Fragment16_DrawSelectionPopup.
Color_RGB8 D_82001CF0 = { 0x00, 0x00, 0x1E };
Color_RGB8 D_82001CF4 = { 0x00, 0x00, 0x96 };
Color_RGB8 D_82001CF8 = { 0x00, 0x00, 0x1E };
Color_RGB8 D_82001CFC = { 0x00, 0x00, 0x96 };

extern Fragment16Fade D_82001EA4;
void Fragment16_DrawFadingOverlay(void) {
    s32 texture;
    if (D_82001EA0 != 0 && D_82001EA4.alpha > 0) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, D_82001EA6);
        texture = ResourceManager_GetTexture(0x13D, 0);
        Texture_Draw(D_82001EA8, D_82001EAA, texture, 1, 0);
    }
}

// func_82000794 dispatches on the fade mode and steps counter each frame;
// Fragment16_DrawFadingOverlay draws the overlay quad with alpha as the env-color
// alpha. func_8200070C clears the state during fragment setup.

// Starts fade sequence mode 1: the screen is held clear, then instantly covered (the
// mode-1 exit in func_82000794 sets alpha = 255, flags bit 1, and mode 2).
void func_82000CB0(void) {
    Fragment16FadeState *fade = &sFadeState;
    if (fade->flags & 1) {
        fade->mode = 1;
        fade->counter = 0;
        fade->alpha = 0;
    }
}

// Requires the Fragment16FadeState typedef and sFadeState declaration above.

// Starts fade sequence mode 3: the overlay alpha pulses, and once it reaches 255 after
// the sequence length, func_82000794 enters mode 4, which ramps the overlay back to clear.
void func_82000CE0(void) {
    Fragment16FadeState *fade = &sFadeState;
    if (fade->flags & 1) {
        fade->mode = 3;
        fade->counter = 0;
        fade->alpha = 0;
    }
}

// The title logo ('titl'): modulate by the primitive color, opaque render mode.
s32 func_82000D10(s32 arg0, u8 *arg1) {
    if (arg0 == 0) {
        arg1[0x28] = 0x21;
    }
    return 0;
}


s32 func_82000D24(s32 arg0, void *arg1) {
    if (arg0 == 0) {
        (*(s16 *)((u8 *)(&D_82001EB8) + (0))) = (s16) (*(s16 *)((u8 *)(arg1) + (8)));
        (*(s16 *)((u8 *)(&D_82001EB8) + (2))) = (s16) (*(s16 *)((u8 *)(arg1) + (0xA)));
        D_82001EBC = (*(s16 *)((u8 *)(arg1) + (0xC)));
        D_82001EBE = (*(s16 *)((u8 *)(arg1) + (0xE)));
    }
    return 0;
}


s32 func_82000D64(s32 arg0, void *arg1) {
    if (arg0 == 0) {
        D_82001EC0 = (*(s16 *)((u8 *)(arg1) + (0xA)));
    }
    return 0;
}

#ifndef VERSION_JP
s32 func_82000D80(s32 arg0, void *arg1) {
    switch (arg0) {                                 /* irregular */
    case 1:
        break;
    case 0:
        if (func_800033A8() != 0) {
            (*(u16 *)((u8 *)(arg1) + (2))) = (u16) ((*(u16 *)((u8 *)(arg1) + (2))) | 2);
        } else {
            (*(u16 *)((u8 *)(arg1) + (2))) = (u16) ((*(u16 *)((u8 *)(arg1) + (2))) & 0xFFFD);
        }
        break;
    }
    return 0;
}
#endif

void func_82000DE0(void) {
}

extern s32 D_82001EB4;
extern void *BinArchive_Open(s32, s32, s32, s32);
extern s32 UiScript_Load(s32, s16 *);
extern s32 UiScript_LoadResources(s32, s32);
extern s32 UiNode_SetCallback(s32, s32 (*)(s32, u8 *), s32);

// Fragment 16 (title screen) setup. Resets the menu state words, sets the
// version-stamp delay D_82001D50 to half the current VI count plus 10, and
// zeroes the layout dims at D_82001EB8/D_82001EBC..D_82001EC0. Opens UI
// window config 0xA1; when that succeeds, func_82000DE8 stores its handle,
// finalizes a main-pool allocation for D_82001CD0, and registers the
// title/kuro/moji/EXPA archive callbacks func_82000D10/D24/D64/D80 through
// UiNode_SetCallback. Finishes by resetting the fade state (func_8200070C) and
// caching resource 0x10's word at offset 0xC in D_82001EB4.
void func_82000DE8(void) {
    s32 sp20;
    s32 temp_v0;
    s32 sp1C;
    s32 temp_v0_2;

    Fragment16_InitGridState();
    D_82001CD4 = 0;
    func_82000DE0();
    D_82001EC4 = 0;
    D_82001EC8 = 0;
    D_82001EAC = 0;
    D_82001EB0 = 0;
    D_82001D50 = (Display_GetRefreshRate() / 2) + 0xA;
    (*(s16 *)((u8 *)(&D_82001EB8) + (2))) = 0;
    D_82001EBE = 0;
    (*(s16 *)((u8 *)(&D_82001EB8) + (0))) = (s16) (*(s16 *)((u8 *)(&D_82001EB8) + (2)));
    D_82001EBC = D_82001EBE;
    D_82001EC0 = 0x170;
    D_82001CD0 = NULL;
    temp_v0 = UiScript_Load(0xA1, &D_82001EBE);
    if (temp_v0 != 0) {
        sp20 = temp_v0;
        UiScript_LoadResources(temp_v0, 0);
        temp_v0_2 = MainPool_AllocState(main_pool_get_available(), 0);
        sp1C = temp_v0_2;
        D_82001CD0 = UiScript_Build(temp_v0_2, sp20);
        MainPool_FinalizeAllocation(sp1C);
        UiNode_SetCallback(UiTree_FindNode(D_82001CD0, 0x7469746C), func_82000D10, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82001CD0, 0x6B75726F), (s32 (*)(s32, u8 *)) func_82000D24, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82001CD0, 0x6D6F6A69), (s32 (*)(s32, u8 *)) func_82000D64, 0);
#ifndef VERSION_JP
        UiNode_SetCallback(UiTree_FindNode(D_82001CD0, 0x45585041), (s32 (*)(s32, u8 *)) func_82000D80, 0);
#endif
    }
    func_8200070C();
    D_82001EB4 = (*(s32 *)((u8 *)(BinArchive_Open(RomTable_GetArchiveAddress(0x10), 0, 1, 1)) + (0xC)));
}

extern s32 D_82001EB0, D_82001EB4;
extern Color_RGB8 D_82001CF0, D_82001CF4, D_82001CF8, D_82001CFC;
extern char D_82001D10[], D_82001D24[], D_82001D2C[];
extern void _bcopy(const void *, void *, s32);
void Fragment16_DrawVersionStamp(void) {
    s8 month[4];
    s8 day[4];
    s8 hour[4];
    s8 minute[4];

    _bcopy((u8 *)(u32)D_82001CD4, month, 2);
    if (month[0] == '0') {
        month[0] = month[1];
        month[1] = 0;
    }
    month[2] = 0;
    _bcopy((u8 *)(u32)D_82001CD4 + 2, day, 2);
    if (day[0] == '0') {
        day[0] = day[1];
        day[1] = 0;
    }
    day[2] = 0;
    _bcopy((u8 *)(u32)D_82001CD4 + 4, hour, 2);
    hour[2] = 0;
    _bcopy((u8 *)(u32)D_82001CD4 + 6, minute, 2);
    minute[2] = 0;
    Font_SetActive(0x10, 0);
    Font_SetEnvColor(255, 255, 255, 255);
    Font_PrintfAligned(600, 50, 2, D_82001D10, month, day, hour, minute);
}

void Fragment16_DrawSelectionList(void) {
    s32 i;
    Color_RGB8 top = D_82001CF0;
    Color_RGB8 bottom = D_82001CF4;
    s16 *entry;
    s32 y;

    Ui_DrawGradientPanel(100, 30, 300, 420, (s32)&top, (s32)&bottom);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    for (i = 0, entry = D_82001C10, y = 50; i < US_JP(19, 20); i++, entry++, y += 20) {
        if (i == D_82001EAC) {
            Font_SetEnvColor(255, 255, 0, 255);
        } else {
            Font_SetEnvColor(255, 255, 255, 255);
        }
        Font_Printf(120, y, Text_GetString(0x42, *entry));
    }
    Font_EndDraw();
}

void Fragment16_DrawSelectionPopup(void) {
    char *name;
    char buffer[0x80];
    s32 width;

    name = Text_GetString(0x16, D_82001EB0 + 1);
    {
        Color_RGB8 top = D_82001CF8;
        Color_RGB8 bottom = D_82001CFC;
        if (name != NULL) {
            sprintf(buffer, D_82001D24, D_82001EB0, name);
        } else {
            sprintf(buffer, D_82001D2C, D_82001EB0);
        }
        width = Font_MeasureTextExtent(8, 0, buffer);
        Ui_DrawGradientPanel(140, 140, width + 40, 60, (s32)&top, (s32)&bottom);
        Font_ResetDrawState();
        Font_SetActive(8, 0);
        Font_SetEnvColor(255, 255, 255, 255);
        if (name != NULL) {
            Font_Printf(160, 160, buffer);
        } else {
            Font_Printf(160, 160, buffer);
        }
        Font_EndDraw();
    }
}

void func_82001304(void) {
    Font_ResetDrawState();
    if (D_82001CD4 != 0) {
        Fragment16_DrawVersionStamp();
    }
    Font_EndDraw();
}

extern void func_80007444(void *, s32, s32, s32, s32, s32);
extern void func_80006F70(void *, s32, s32, s32, s32);
// Scrolling ticker text: drawn twice side by side, moving left 2 px per frame
// and wrapping once a full copy has scrolled off.
void func_82001344(void) {
    static s32 sTickerX = 0xA0;
    char *text;
    s32 w;
    s32 x;
    s32 flag;

#ifdef VERSION_JP
    if (func_800060E8() & 1) {
#else
    if (func_800061EC() != 0) {
#endif
        return;
    }
    text = Text_GetString(0x16, 0);
    w = Font_MeasureTextExtent(0x10, 0, text);
    x = sTickerX;
    flag = 0;
    if (D_82001EBC > 0 && D_82001EBE > 0) {
        func_80007444(&D_800D0510, *(s16 *)&D_82001EB8, *(s16 *)(&D_82001EB8 + 2), D_82001EBC, D_82001EBE, 1);
        flag = 1;
        func_80006F70(&D_800D0510, *(s16 *)&D_82001EB8, *(s16 *)(&D_82001EB8 + 2), D_82001EBC, D_82001EBE);
    }
    Font_ResetDrawState();
    Font_SetActive(0x10, 0);
    Font_Printf(x, D_82001EC0, text);
    x += w + 0x78;
    Font_Printf(x, D_82001EC0, text);
    Font_EndDraw();
    sTickerX -= 2;
    if (sTickerX <= -w) {
        sTickerX += w + 0x78;
    }
    if (flag != 0) {
        func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0);
    }
}

extern void BgStage_DrawFrame(void);
extern void BgStage_AdvanceFrame(void);
void func_820014C4(void) {
    BgStage_DrawFrame();
    if (func_8006D268(0x202) != 0 && ((D_80087200->buttonsPressed) & 4) != 0) {
        (*(s16 *)((u8 *)&D_82001D58 + 4)) =
            (s16)((*(s16 *)((u8 *)&D_82001D58 + 4) + 1) % 3);
    }
    func_820006B8();
    UiTree_Draw(D_82001CD0);
    Fragment16_DrawFadingOverlay();
    func_82001344();
    if (D_82001EC4 != 0) {
        Fragment16_DrawSelectionList();
    }
    if (D_82001EC8 != 0) {
        Fragment16_DrawSelectionPopup();
    }
    func_82001304();
    BgStage_AdvanceFrame();
}

s32 Fragment16_HandleSelectionInput(void) {
    s32 result = 0;
    s32 previousSelection = D_82001EB0;
    if ((D_80087200->buttonsRepeat) & 0x200) {
        D_82001EB0--;
        if (D_82001EB0 < 0) {
            D_82001EB0 = D_82001EB4 - 1;
        }
    }
    if ((D_80087200->buttonsRepeat) & 0x100) {
        D_82001EB0++;
        if (D_82001EB0 >= D_82001EB4) {
            D_82001EB0 = 0;
        }
    }
    if (previousSelection != D_82001EB0) {
        Audio_PlayCue(1);
    }
    if ((D_80087200->buttonsPressed) & 0x8000) {
        result = 1;
        Audio_PlayCue(2);
    }
    if ((D_80087200->buttonsPressed) & 0x4000) {
        result = -1;
        Audio_PlayCue(3);
    }
    return result;
}

s32 func_82001688(void) {
    s32 result = 0;
    if (Audio_GetPlayingNoteCount() == 0) {
        result = 1;
    } else if (func_8006D268(0x201) != 0 && ((D_80087200->buttonsPressed) & 2) != 0) {
        result = 1;
    }
    return result;
}

s32 Fragment16_HandleListInput(void) {
    s32 result = 0;
    s32 previousSelection;

    if ((D_82001EA2 & 2) || D_82001EC4 != 0) {
        if (D_82001EC4 != 0) {
            previousSelection = D_82001EAC;
            if ((D_80087200->buttonsRepeat) & 0x800) {
                if (--D_82001EAC < 0) {
                    D_82001EAC = US_JP(18, 19);
                }
            }
            if ((D_80087200->buttonsRepeat) & 0x400) {
                if (++D_82001EAC >= US_JP(19, 20)) {
                    D_82001EAC = 0;
                }
            }
            if (previousSelection != D_82001EAC) {
                Audio_PlayCue(1);
            }
        }
        if ((D_80087200->buttonsPressed) & 0x9000) {
            result = 1;
            Audio_PlayCue(0x32);
        }
    }
    if (result == 0) {
        if (func_82001688() != 0) {
            result = -1;
            D_82001EAC = -1;
        }
    }
    return result;
}

s32 func_8200180C(void) {
    s32 result = 0;
    if (D_82001D58 == 0) result = 1;
    return result;
}

/* mkdraft:func_8200182C begin */
// Dispatches the fragment16 sequence: mode 0/1 run the intro handlers
// (func_82000098/func_8200180C, entering mode 2 on completion), mode 2 runs
// the list/selection input handlers (case 4's body sits before case 3's in the
// source because IDO lays case bodies out in source order and retail has
// func_82001590's body at 0x8200193C, before func_82001590-of-D_82001EA0's
// check at 0x82001988), and modes 3/5 finish the sequence through the fade.
// Case numbers are the jump-table targets of jtbl_82001D30.
// func_820016EC / func_82001590 are the linker aliases of
// Fragment16_HandleListInput / Fragment16_HandleSelectionInput
// (linker_scripts/us/aliases.ld); the alias spelling is used because the
// retail relocation symbols carry those names.
extern s32 func_820016EC();
extern s32 func_82001590();

s32 func_8200182C(s32 arg0) {
    s32 var_s0;
    u8 *temp_v0_3;
    s32 temp_v0;

    var_s0 = arg0;
    switch (arg0) {
        case 0:
            if (!StageContext_GetFadeMode()) {
                if (func_82000098()) {
                    var_s0 = 1;
                } else {
                    var_s0 = 2;
                    func_82000CB0();
                }
            }
            break;
        case 1:
            if (func_8200180C()) {
                var_s0 = 2;
                func_82000CB0();
            }
            break;
        case 2:
            switch (func_820016EC()) {
                case 1:
                    temp_v0_3 = (u8 *)(&D_82001C38) + (D_82001EAC << 3);
                    var_s0 = (*(s32 *)((u8 *)(temp_v0_3) + (4)));
                    switch (var_s0) {
                        case 5:
                            var_s0 = 3;
                            func_82000CE0();
                            break;
                        case 4:
                            D_82001EC8 = 1;
                            break;
                    }
                    break;
                case -1:
                    var_s0 = 5;
                    StageContext_SetClearColor(1);
                    StageFade_StartFromTransparent(5);
                    Audio_FadeOutAllForStage(15);
                    break;
            }
            break;
        case 4:
            temp_v0 = func_82001590();
            if (temp_v0 == 1) {
                var_s0 = 5;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(5);
                Audio_FadeOutAllForStage(15);
            } else if (temp_v0 == -1) {
                var_s0 = 2;
                D_82001EC8 = 0;
            }
            break;
        case 3:
            if (D_82001EA0 == 5) {
                var_s0 = 5;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(5);
                Audio_FadeOutAllForStage(15);
            }
            break;
        case 5:
            if (StageContext_GetFadeMode() == 1) {
                var_s0 = 6;
            }
            break;
    }
    return var_s0;
}
/* mkdraft:func_8200182C end */

s32 func_8200182C(s32);
void func_820019EC(void) {
    s32 temp_v0;
    s32 var_s1;

    var_s1 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0xA);
    do {
        Game_ReadInputs();
        Fragment16_UpdateGridFill();
        func_82000794();
        func_820014C4();
        if (D_82001D50 != 0) {
            D_82001D50 -= 1;
        }
        temp_v0 = func_8200182C(var_s1);
        var_s1 = temp_v0;
    } while (temp_v0 != 6);
}

/* mkdraft:func_82001A78 begin */
s32 func_82001A78(void) {
    s32 result;

    if (D_82001EC4 != 0) {
        result = (D_82001EAC & 0xFF) << 8;
        result |= 2;
        result |= (D_82001EB0 & 0xFF) << 16;
    } else if (D_82001EAC == -1) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
/* mkdraft:func_82001A78 end */

extern u8 D_1000000[];
extern u8 D_446E30[], D_447D00[];
extern s32 Save_EnsureBankLoaded(s32);
extern void Save_GetOptions(void *);
extern void *StageContext_Allocate(s8, s8, s8, s8, s8, s32);
extern void func_8004C4B0(s32);
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void func_80047610(void);
extern void Save_CommitTypedRecord(s32, s32);
s32 fragment16_main(s32 arg0, s32 arg1) {
    s32 context;

    main_pool_push_state(0x5449544C);
    Save_EnsureBankLoaded(3);
    Save_GetOptions(D_82001ED0);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    context = (s32)StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x107);
    func_8004C4B0(0x16);
    func_8004C4B0(0x41);
    func_8004C4B0(0x42);
    ResourceManager_LoadTextureFile(0x13D);
    Font_Init(0x18, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_82000DE8();
    StageContext_Activate(context);
    func_820019EC();
    StageContext_Deactivate();
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    Save_CommitTypedRecord(0x14, 0);
    Save_FlushDirtyBanks();
    main_pool_pop_state(0x5449544C);
    return func_82001A78();
}
