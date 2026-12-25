#include "global.h"
#include "fragment17.h"
#include "4F800.h"
#include "517E0.h"
#include "4CC20.h"
extern void _bzero(void *, s32);

/* mkdraft:AreaSelect_OptionTextColorCb begin */

/* UI callback for top-row button labels 'fu_m' (Mystery Gift), 'op_m' (Options), and 'co_m' (Mobile Stadium). Highlights the selected label in yellow (#FFFF00) and hides 'co_m' unless sMobileStadiumVisible != 0. */
s32 AreaSelect_OptionTextColorCb(s32 mode, void *node) {
    s32 visible;
    typedef struct { u32 rgba; } Fragment17OptionColorWord;

    s32 index = *(s32 *)((u8 *)node + 0x20);
    s32 selection = AreaSelect_GetSelectedArea();

    switch (mode) {
    case 0:
        ((Fragment17OptionColorWord *)sOptionTextColorCache)[index] = *(Fragment17OptionColorWord *)((u8 *)node + 0x28);
        ((Fragment17OptionColorWord *)sOptionTextColor2Cache)[index] = *(Fragment17OptionColorWord *)((u8 *)node + 0x2C);
        break;
    case 1:
        visible = 1;
        switch (index) {
        case 5:
            if (sMobileStadiumVisible != 0) {
                *(u16 *)((u8 *)node + 2) |= 2;
            } else {
                *(u16 *)((u8 *)node + 2) &= ~2;
                visible = 0;
            }
            break;
        }
        if (visible != 0) {
            if (selection != index) {
                *(Fragment17OptionColorWord *)((u8 *)node + 0x28) = ((Fragment17OptionColorWord *)sOptionTextColorCache)[index];
                *(Fragment17OptionColorWord *)((u8 *)node + 0x2C) = ((Fragment17OptionColorWord *)sOptionTextColor2Cache)[index];
            } else {
                *(u8 *)((u8 *)node + 0x28) = 0xFF;
                *(u8 *)((u8 *)node + 0x29) = 0xFF;
                *(u8 *)((u8 *)node + 0x2A) = 0;
                *(Fragment17OptionColorWord *)((u8 *)node + 0x2C) = *(Fragment17OptionColorWord *)((u8 *)node + 0x28);
            }
        }
        break;
    }
    return 0;
}
/* mkdraft:AreaSelect_OptionTextColorCb end */


// Slide-in offset for an option node: case 0 records the node's base position
// and resets the offset; case 1 slides it down 0x30 per frame (when
// AreaSelect_IsSuspendPromptActive allows) up to 0x1E0 and applies it to the node.
/* Root callback for sMessageWindowUiTree. Slides the bottom message bar downward by 48 px/frame up to 480 px while the suspended-battle prompt is active. */
s32 AreaSelect_MessageWindowSlideCb(s32 arg0, s16 *arg1) {
    static s16 sMsgWinSlideX;
    static s16 sMsgWinSlideY;
    static struct { s16 x; s16 y; } sBase;
    s16 t;

    switch (arg0) {
    case 0:
        sMsgWinSlideX = 0;
        sBase.x = arg1[4];
        sBase.y = arg1[5];
        sMsgWinSlideY = 0;
        break;
    case 1:
        if (AreaSelect_IsSuspendPromptActive() != 0 && sMsgWinSlideY < 0x1E0) {
            sMsgWinSlideY += 0x30;
            if (sMsgWinSlideY >= 0x1E0) {
                sMsgWinSlideY = 0x1E0;
            }
        }
        arg1[4] = sMsgWinSlideX + sBase.x;
        arg1[5] = sMsgWinSlideY + sBase.y;
        break;
    }
    return 0;
}

/* UI callback for 'MWIN'. Copies the animated rect and fill size from sMessageWindowAnim into the panel node, hiding it once mode == 2 (fully expanded) so the submenu panel replaces it. */
s32 AreaSelect_MessageWindowPanelCb(s32 arg0, void *arg1) { if (arg0 != 0 && arg0 == 1) { *(s16 *)((u8 *)arg1 + 8) = sMessageWindowCurX; *(s16 *)((u8 *)arg1 + 10) = sMessageWindowCurY; *(s16 *)((u8 *)arg1 + 12) = sMessageWindowCurW; *(s16 *)((u8 *)arg1 + 14) = sMessageWindowCurH; *(s16 *)((u8 *)arg1 + 40) = sMessageWindowCurFillW; *(s16 *)((u8 *)arg1 + 42) = sMessageWindowCurFillH; if (sMessageWindowAnimAlias != 2) { *(u16 *)((u8 *)arg1 + 2) |= 2; } else { *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD; } } return 0; }

/* UI callback for 'MSG1'. Shown only when sMessageWindowAnim.mode == 1; updates the description text ID from sAreaConfigs[selectedArea].msgId. */
s32 AreaSelect_MessageTextCb(s32 arg0, void *arg1) {
    s32 temp_v0;

    temp_v0 = AreaSelect_GetSelectedArea();
    if ((arg0 != 0) && (arg0 == 1)) {
        if (sMessageWindowAnimAlias == 1) {
            *(u16 *)((u8 *)arg1 + 2) |= 2;
            *(s16 *)((u8 *)arg1 + 0x32) =
                *(s16 *)(sAreaConfigMsgIds + temp_v0 * 0x34);
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
    }
    return 0;
}

/* mkdraft:AreaSelect_OptionPanelColorCb begin */


/* UI callback for top-row button plates 'fusi' (Mystery Gift), 'optn' (Options), and 'comi' (Mobile Stadium). Highlights selected plate with sky-blue-to-indigo gradient (#009CD8 -> #342B87) and gates 'comi' on sMobileStadiumVisible. */
s32 AreaSelect_OptionPanelColorCb(s32 mode, void *state) {
    s32 value;
    s32 index;
    s32 show;

    index = *(s32 *)((u8 *)state + 0x20);
    value = AreaSelect_GetSelectedArea();
    switch (mode) {
    case 0:
        ((unk_func_82205E04_word *)sOptionPanelColorCache)[index] =
            *(unk_func_82205E04_word *)((u8 *)state + 0x3C);
        ((unk_func_82205E04_word *)sOptionPanelColor2Cache)[index] =
            *(unk_func_82205E04_word *)((u8 *)state + 0x40);
        break;
    case 1:
        show = 1;
        // FAKE: a one-case switch on index makes IDO color index into v1;
        // diff score 94 with `if (index == 5)` instead.
        switch (index) {
        case 5:
            if (sMobileStadiumVisible != 0) {
                *(u16 *)((u8 *)state + 2) |= 2;
            } else {
                *(u16 *)((u8 *)state + 2) &= ~2;
                show = 0;
            }
            break;
        }
        if (show != 0) {
            if (value != index) {
                *(unk_func_82205E04_word *)((u8 *)state + 0x3C) =
                    ((unk_func_82205E04_word *)sOptionPanelColorCache)[index];
                *(unk_func_82205E04_word *)((u8 *)state + 0x40) =
                    ((unk_func_82205E04_word *)sOptionPanelColor2Cache)[index];
            } else {
                *(u8 *)((u8 *)state + 0x3C) = 0;
                *(u8 *)((u8 *)state + 0x3D) = 0x9C;
                *(u8 *)((u8 *)state + 0x3E) = 0xD8;
                *(u8 *)((u8 *)state + 0x40) = 0x34;
                *(u8 *)((u8 *)state + 0x41) = 0x2B;
                *(u8 *)((u8 *)state + 0x42) = 0x87;
            }
        }
        break;
    }
    return 0;
}
/* mkdraft:AreaSelect_OptionPanelColorCb end */

/* mkdraft:AreaSelect_GateNodeCb begin */

extern void AreaSelect_DrawGatePortal(void *, s32, s16, s16);
extern void AreaSelect_DrawGateShutter(void *, s32, s16, s16, s32);


/* UI callback for 'GTE0'..'GTE2' (Battle Now!, White City, Event Battle). Steps each gate's shutter counter in [0, 10] (0=open when selected, 10=closed) and draws its swirling portal and sliding shutter. */
s32 AreaSelect_GateNodeCb(s32 arg0, u8 *arg1) {
    s32 idx;
    u8 *record;
    s32 pad1[3]; // FAKE: unused; growing the frame from 0x48 to 0x58 bytes also moves counter, flag and
                 //       coords from 0x2C/0x34/0x38 to 0x30/0x38/0x3C; diff score 71 without it.
    s16 *counter;
    s16 coords[2];
    s32 flag;

    idx = *(s32 *)(arg1 + 0x20);
    counter = (s16 *)((u8 *)&sGatePanelStates + idx * 24);
    switch (arg0) {
    case 0:
        *counter = 10;
        *(u8 *)(arg1 + 0x28) = 0x21;
        record = (u8 *)(idx * 52 + 0x30 + (s32)sAreaConfigs);
        *(u8 *)(arg1 + 0x2C) = record[0];
        *(u8 *)(arg1 + 0x2D) = record[1];
        *(u8 *)(arg1 + 0x2E) = record[2];
        *(u16 *)(arg1 + 2) &= 0xFFFD;
        break;
    case 1:
        if (sSceneFlags & 1) {
            if (AreaSelect_GetSelectedArea() != idx) {
                if (*counter < 10) {
                    *counter = *counter + 1;
                }
            } else {
                if (*counter > 0) {
                    *counter = *counter - 1;
                }
            }
        }
        UiTree_GetDrawOrigin(coords);
        coords[0] += *(s16 *)(arg1 + 8);
        coords[1] += *(s16 *)(arg1 + 0xA);
        if (AreaSelect_IsSuspendPromptInteractive() == 0 && *counter < 10) {
            AreaSelect_DrawGatePortal(arg1, idx, coords[0], coords[1]);
        }
        if (*counter <= 0) {
            break;
        }
        flag = *(s16 *)((u8 *)sSceneContext->unk_20) != 0;
        if (AreaSelect_IsSuspendPromptInteractive() != 0 && idx == 1) {
            break;
        }
        AreaSelect_DrawGateShutter(arg1, idx, coords[0], coords[1], flag);
        break;
    }
    return 0;
}
/* mkdraft:AreaSelect_GateNodeCb end */

/* UI callback for Battle Now! submenu pages 'slf0' (1P/2P, shown when sBattleNowMenuState == 1) and 'slf1' (COM difficulty, shown when == 2). */
s32 AreaSelect_SubmenuPageNodeCb(s32 arg0, void *arg1) { s32 value; s32 result; value = *(s32 *)((u8 *)arg1 + 0x20); result = 0; if (arg0 == 0) goto done; if (arg0 != 1) goto done; switch (sBattleNowMenuState) { case 1: if (value == 0) result = 1; break; case 2: if (value == 1) result = 1; break; default: break; } if (result != 0) *(u16 *)((u8 *)arg1 + 2) |= 2; else *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD; done: return 0; }

/* mkdraft:AreaSelect_PlayerModeTextNodeCb begin */
u32 func_800060E8(void);


/* UI callback for '1p1p' ('1P Battle') and '2p2p' ('2P Battle'). Colors selected text #FFFF00FF when its controller port is connected, or grays it out to #808080FF when unplugged. */
s32 AreaSelect_PlayerModeTextNodeCb(s32 arg0, void *arg1) {
    u32 flags;
    // Entry index: indexes both color caches and selects a bit of `flags`.
    s32 index;
    s32 changed;
    s32 bit;

    index = *(s32 *)((u8 *)arg1 + 0x20);
    changed = 0;
    flags = func_800060E8();
    switch (arg0) {
    case 0:
        ((unk_func_822061A8_color *)sPlayerModeColorCache)[index] = *(unk_func_822061A8_color *)((u8 *)arg1 + 0x28);
        ((unk_func_822061A8_color *)sPlayerModeColor2Cache)[index] = *(unk_func_822061A8_color *)((u8 *)arg1 + 0x2C);
        break;
    case 1:
        if (sBattleNowMenuState == 1) {
            bit = ((flags & 0xFF & (1 << index)) != 0);
            if (bit != 0) {
                // The selected entry (index at +2 of sSceneContext->[0x20]) is yellow.
                if (index == *(s16 *)((u8 *)sSceneContext->unk_20 + 2)) {
                    ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.r = 0xFF;
                    ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.g = 0xFF;
                    ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.b = 0;
                    ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.a = 0xFF;
                    *(unk_func_822061A8_color *)((u8 *)arg1 + 0x2C) = *(unk_func_822061A8_color *)((u8 *)arg1 + 0x28);
                } else {
                    *(unk_func_822061A8_color *)((u8 *)arg1 + 0x28) = ((unk_func_822061A8_color *)sPlayerModeColorCache)[index];
                    *(unk_func_822061A8_color *)((u8 *)arg1 + 0x2C) = ((unk_func_822061A8_color *)sPlayerModeColor2Cache)[index];
                }
            } else {
                // Entries without a mask bit are gray.
                ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.r = 0x80;
                ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.g = 0x80;
                ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.b = 0x80;
                ((unk_func_822061A8_color *)((u8 *)arg1 + 0x28))->rgba.a = 0xFF;
                *(unk_func_822061A8_color *)((u8 *)arg1 + 0x2C) = *(unk_func_822061A8_color *)((u8 *)arg1 + 0x28);
            }
            changed = 1;
        }
        // Bit 1 of the u16 at +2 is set by every sibling callback that keeps the node drawn.
        if (changed != 0) {
            *(u16 *)((u8 *)arg1 + 2) |= 2;
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
        break;
    }
    return 0;
}
/* mkdraft:AreaSelect_PlayerModeTextNodeCb end */

/* UI callback for 'yowa' (Easy), 'futu' (Normal), and 'tuyo' (Hard) labels. Highlights the active COM difficulty in #FFFF00FF. */
s32 AreaSelect_DifficultyTextNodeCb(s32 arg0, u8 *arg1) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = *(s32 *)(arg1 + 32);
    var_v1 = 0;
    switch (arg0) {
    case 0:
        ((unk_func_822061A8_color *)sDifficultyColorCache)[var_v0] = *(unk_func_822061A8_color *)(arg1 + 40);
        ((unk_func_822061A8_color *)sDifficultyColor2Cache)[var_v0] = *(unk_func_822061A8_color *)(arg1 + 44);
        break;
    case 1:
        if (sBattleNowMenuState == 2) {
            var_v1 = 1;
            if (var_v0 == *(s16 *)((u8 *)sSceneContext->unk_20 + 4)) {
                ((unk_func_822061A8_color *)(arg1 + 40))->rgba.r = 0xFF;
                ((unk_func_822061A8_color *)(arg1 + 40))->rgba.g = 0xFF;
                ((unk_func_822061A8_color *)(arg1 + 40))->rgba.b = 0;
                ((unk_func_822061A8_color *)(arg1 + 40))->rgba.a = 0xFF;
                *(unk_func_822061A8_color *)(arg1 + 44) = *(unk_func_822061A8_color *)(arg1 + 40);
            } else {
                *(unk_func_822061A8_color *)(arg1 + 40) = ((unk_func_822061A8_color *)sDifficultyColorCache)[var_v0];
                *(unk_func_822061A8_color *)(arg1 + 44) = ((unk_func_822061A8_color *)sDifficultyColor2Cache)[var_v0];
            }
        }
        if (var_v1 != 0) {
            *(u16 *)(arg1 + 2) |= 2;
        } else {
            *(u16 *)(arg1 + 2) &= 0xFFFD;
        }
        break;
    }
    return 0;
}

/* mkdraft:AreaSelect_PlayerModeIconNodeCb begin */
u32 func_800060E8(void);

/* UI callback for the tiny animated Marill icon(s) beside 1P/2P ('1p_m', '2p0m', '2p1m'). Shown only for the active selection; pauses animation when that port's controller is disconnected. */
s32 AreaSelect_PlayerModeIconNodeCb(s32 arg0, void *arg1) {
    u32 mask;
    s32 index = *(s32 *)((u8 *)arg1 + 0x20);
    s32 show = 0;

    mask = func_800060E8();
    if ((arg0 != 0) && (arg0 == 1)) {
        if ((sBattleNowMenuState == 1) &&
            (index == *(s16 *)((u8 *)((u8 *)sSceneContext->unk_20) + 2))) {
            show = 1;
            {
                s32 bit = ((mask & 0xFF & (1 << index)) != 0);
                if (bit != 0) {
                    *(u16 *)(*(u8 **)((u8 *)arg1 + 0x34) + 4) =
                        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x34) + 4) | 1;
                } else {
                    *(u16 *)(*(u8 **)((u8 *)arg1 + 0x34) + 4) =
                        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x34) + 4) & 0xFFFE;
                }
            }
        }
        if (show != 0) {
            *(u16 *)((u8 *)arg1 + 2) |= 2;
        } else {
            *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        }
    }
    return 0;
}
/* mkdraft:AreaSelect_PlayerModeIconNodeCb end */

extern s32 UiAnimationCursor_Step(u8 *);


/* UI callback for 'ma_0'..'ma_2' (tiny animated Marill icons for Easy/Normal/Hard). Draws the selected icon centered and scaled by sDifficultyIconScales (0.7x, 0.8x, 1.0x). */
s32 AreaSelect_DifficultyIconNodeCb(s32 arg0, void *arg1) {
    s32 show;
    s32 index;
    u16 *texture;
    f32 width;
    f32 bias; // FAKE: unused stack slot; declaration order maps slot n to 0x54 - 4*n, so it takes sp+0x44 and keeps scale at sp+0x40. Diff score 11 without it.
    f32 scale;
    s32 draw_width;
    s32 draw_height;
    s32 x;
    s32 y;
    f32 step;

    index = *(s32 *)((u8 *)arg1 + 0x20);
    show = 0;
    switch (arg0) {
    case 0:
        *(u16 *)((u8 *)arg1 + 2) &= 0xFFFD;
        break;
    case 1:
        if ((sBattleNowMenuState == 2) &&
            (index == *(s16 *)((u8 *)((u8 *)sSceneContext->unk_20) + 4))) {
            show = 1;
        }
        if (show != 0) {
            texture = (u16 *)ResourceManager_GetTexture(*(u16 *)((u8 *)arg1 + 0x24),
                                           UiAnimationCursor_Step(*(u8 **)((u8 *)arg1 + 0x34)));
            scale = sDifficultyIconScales[index];
            if ((texture != NULL) && (scale > 0.0f)) {
                width = (f32)(u32)texture[0] * scale;
                draw_width = (s32)(width + ((width > 0.0f) ? 0.5f : -0.5f));
                draw_height = (s32)((f32)(u32)texture[1] * scale + (((f32)(u32)texture[1] * scale > 0.0f) ? 0.5f : -0.5f));
                x = (s32)(texture[0] - draw_width) / 2;
                y = (s32)(texture[1] - draw_height) / 2;
                gSPDisplayList(D_800D0510++, D_80094E38);
                Texture_LoadBlock((u8 *)texture);
                step = 1024.0f / scale;
                GfxRect_DrawTextured((s16)(*(s16 *)((u8 *)arg1 + 8) + x),
                                     (s16)(*(s16 *)((u8 *)arg1 + 0xA) + y),
                                     (s16)draw_width, (s16)draw_height, 0, 0,
                                     (s32)(step + ((step > 0.0f) ? 0.5f : -0.5f)),
                                     (s32)(step + ((step > 0.0f) ? 0.5f : -0.5f)), 0);
            }
        }
        break;
    }
    return 0;
}


/* UI callback for the 'cart' Game Boy Color icon inside the Mobile Stadium button. Visible only when sMobileStadiumVisible (D_8220EB90) != 0. */
void AreaSelect_MobileIconNodeCb(s32 arg0, void *arg1) {
    if ((arg0 != 0) && (arg0 == 1)) {
        if (sMobileStadiumVisible != 0) {
            (*(u16 *)((u8 *)(arg1) + (2))) = (u16) ((*(u16 *)((u8 *)(arg1) + (2))) | 2);
            return;
        }
        (*(u16 *)((u8 *)(arg1) + (2))) = (u16) ((*(u16 *)((u8 *)(arg1) + (2))) & 0xFFFD);
    }
}

extern void AreaSelect_UpdateMobileFlash(s16 *);
/* UI callback for 'mo_l' Mobile Stadium unlock flash overlay. Dispatches mode 0 to ResetMobileFlashState and mode 1 to UpdateMobileFlash (forwarding node via $a1). */
void AreaSelect_MobileFlashNodeCb(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        AreaSelect_ResetMobileFlashState(&sMobileFlashStateAlias);
        return;
    case 1:
        AreaSelect_UpdateMobileFlash(&sMobileFlashStateAlias);
        return;
    }
}

// Clears the scene record, then stores arg0 and arg1/arg2. +0x10 stays zero when
// both arg1 and arg2 are set.
/* Clears the 0x18-byte scene header, stores initial area index, Mobile Stadium visibility/flash flags (both 0 in US), and loads the suspended-battle save header via Save_LoadSuspendRecord. */
void AreaSelect_InitSceneState(s32 arg0, s32 arg1, s32 arg2) {
    /* The 0x18-byte scene record at 0x8220EB80 that this function clears; the other
     * functions reach its fields through sSceneFlags, sPromptTextNode and sMobileStadiumVisible.
     * linker_scripts/us/datamig_bss.ld pins this object's .data there. */
    static AreaSelectSceneHeader sSceneHeader = { 0 };
    static s32 sSceneUnk0C = 0;
    static AreaSelectMobileUnlockFlags sMobileUnlockFlags = { 0 };

    _bzero(&sSceneHeader, 0x18);
    sSceneHeader.flags = 0;
    sSceneHeader.unk_00 = arg0;
    sSceneUnk0C = arg1;
    sMobileUnlockFlags.unk_00 = arg1;
    sMobileUnlockFlags.unk_04 = arg2;
    if ((arg1 != 0) && (arg2 != 0)) {
        sMobileUnlockFlags.unk_00 = 0;
    }
    Save_LoadSuspendRecord((u8 *)sSceneContext->unk_20 + 8, NULL);
}


