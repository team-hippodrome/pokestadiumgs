#include "global.h"
#include "fragment79.h"
#include "47580.h"
#include "4CC20.h"
#include "641E0.h"
#include "44E70.h"
#include "615D0.h"
#include "C180.h"

#ifdef VERSION_JP
#define BattleUi_DrawNicknameWithGender BattleUi_DrawNameLabel
#endif

// The 48 name slots at sMoveDescriptionCache (the table ends at sDemoMarqueeWrapWidth); BattleUi_GetCachedMoveDescription searches them by tag.

// Returns if a slot already has tag arg0; otherwise claims the first empty slot (tag 0) and copies
// the string Text_GetString(7, arg0 - 1) into its name.
void BattleUi_CacheMoveDescription(u8 arg0) {
    s32 i;

    for (i = 0; i < 48; i++) {
        if (arg0 == ((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].tag) {
            return;
        }
        if (((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].tag == 0) {
            ((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].tag = arg0;
#ifdef VERSION_JP
            HAL_Strcpy(((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].name, (char *)Text_GetString(7, arg0 - 1));
#else
            sprintf(((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].name, (char *)Text_GetString(7, arg0 - 1));
#endif
            return;
        }
    }
}

/* Looks up a cached move description by move ID in sMoveDescriptionCache, returning empty string D_8418B1C0 if absent. */
s32 BattleUi_GetCachedMoveDescription(u8 arg0) {
    s32 i;

    for (i = 0; i < 48; i++) {
        if (arg0 == ((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].tag) {
            return (s32)((unk_D_8419C0C0 *)&sMoveDescriptionCache)[i].name;
        }
    }
#ifdef VERSION_JP
    return (s32)"";
#else
    return (s32)&D_8418B1C0;
#endif
}

/* Preloads cached move description strings for every non-zero move across both battle teams' picked Pokemon. */
void BattleUi_PreloadTeamMoveDescriptions(void) {
    typedef struct {
        u8 prefix[0x1A];
        u8 values[4];
        u8 suffix[US_JP(0x3A, 0x36)];
    } Record;
    s32 j;
    s32 i;
    u8 **p;
    u8 value;

    // Keep `do {` on this line: as1 orders the two base-address addiu by source line.
    p = (u8 **) sBattleTeams; do {
        for (i = 0; i < (*p)[8]; i++) {
            for (j = 0; j < 4; j++) {
                value = ((Record *)*p)[i].values[j];
                if (value == 0) {
                    break;
                }
                BattleUi_CacheMoveDescription(value);
            }
        }
        p++;
    } while (p != (u8 **) sBattleActivePartyMons);
}

/* Emits gDPSetPrimColor onto the HUD display list D_800D0510 with the specified RGBA color. */
void BattleUi_SetPrimColor(u8 r, u8 g, u8 b, u8 a) {
    gDPSetPrimColor(D_800D0510++, 0, 0, r, g, b, a);
}

/* Emits gDPPipeSync and gDPSetFillColor packing RGBA5551 into both 16-bit halves of the RDP fill color. */
void BattleUi_SetFillColor(u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, (((((arg0 << 8) & 0xF800) | ((arg1 << 3) & 0x7C0) | ((arg2 >> 2) & 0x3E) | (arg3 & 1)) << 16) |
        (((arg0 << 8) & 0xF800) | ((arg1 << 3) & 0x7C0) | ((arg2 >> 2) & 0x3E) | (arg3 & 1))));
}

/* Emits gDPPipeSync and gDPSetEnvColor onto the HUD display list D_800D0510. */
void BattleUi_SetEnvColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    gDPPipeSync(D_800D0510++);
    gDPSetEnvColor(D_800D0510++, arg0, arg1, arg2, arg3);
}

/* Loads battle HUD texture archives (0x157 wipe; 0x139 demo logo in demo mode, else 0x1E-0x24 and 0x7A HUD sheets). */
void BattleUi_LoadHudTextures(u8 arg0) {
    ResourceManager_LoadTextureFile(0x157);
    if (arg0 != 0) {
        ResourceManager_LoadTextureFile(0x139);
    } else {
        ResourceManager_LoadTextureFile(0x24);
        ResourceManager_LoadTextureFile(0x1E);
        ResourceManager_LoadTextureFile(0x23);
        ResourceManager_LoadTextureFile(0x20);
        ResourceManager_LoadTextureFile(0x21);
        ResourceManager_LoadTextureFile(0x1F);
        ResourceManager_LoadTextureFile(0x22);
        ResourceManager_LoadTextureFile(0x7A);
    }
}

extern s32 func_8004C4B0(s32);
extern s32 func_8004C504(s32);
/* Loads battle HUD text banks, caches team move descriptions from bank 7, loads team dialogue banks, and bank 0x16 in demo mode. */
void BattleUi_LoadHudTextBanks(u8 arg0) {
    func_8004C4B0(7);
    BattleUi_PreloadTeamMoveDescriptions();
    func_8004C504(7);
    func_8004C4B0(0xE);
    func_8004C4B0(0x10);
    func_8004C4B0(6);
    func_8004C4B0(8);
    func_8004C4B0(0xC);
    func_8004C4B0(sBattleTeams[0]->unk_49B + 0x4C);
    func_8004C4B0(sBattleTeams[1]->unk_49B + 0x4C);
#ifndef VERSION_JP
    if (arg0 != 0) {
        func_8004C4B0(0x16);
    }
#endif
}

/* Rounds a non-negative float to the nearest integer (half up). */
s32 BattleUi_RoundFloatToInt(f32 arg0) {
    s32 temp_v0;
    s32 temp_v1;
    temp_v0 = (s32)arg0;
    if ((f64)(arg0 - (f32)temp_v0) >= 0.5) {
        temp_v1 = temp_v0 + 1;
    } else {
        temp_v1 = temp_v0;
    }
    return temp_v1;
}

#ifdef VERSION_JP
/* Converts a float texel scale ratio into 5.10 fixed-point dsdx/dtdy format for GfxRect_DrawTextured. */
s32 BattleUi_FloatToTexStep(f32 arg0) { s32 low = ((s32)arg0) & 0x1F; return ((low << 10) + (s32)((arg0 - (f32)low + 0.000488f) * 1024.0f)) & 0xFFFF; }
#else
/* Converts a float texel scale ratio into 5.10 fixed-point dsdx/dtdy format for GfxRect_DrawTextured. */
s32 BattleUi_FloatToTexStep(f32 arg0) { s32 low = ((s32)arg0) & 0x1F; return ((low << 10) + (s32)((arg0 - (f32)low + D_8418B1CC) * 1024.0f)) & 0xFFFF; }
#endif

/* Empty stub function. */
void func_8413E8DC(void) {
}

extern void Gfx_LoadTextureBlock(s32 image, s32 format, s32 size, u32 width, u32 height, s32 swapped, s32 palette,
                          s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

/* Draws a scaled textured rectangle in TMEM-sized horizontal strips using Gfx_LoadTextureBlock and GfxRect_DrawTextured. */
void BattleUi_DrawScaledTextureStrips(s32 arg0, s16 arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u8 *arg6, s32 arg7,
                   s32 arg8, s32 arg9) {
    s32 y;
    s32 tmem_size;
    s32 height;
    s32 texture_step;
    s32 remaining;
    s32 count;
    s32 i;
    s32 step_rows;
    s32 step;
    s32 w;
    u8 *start;
    s32 h;
    s32 width;
    f32 ratio;
    f32 row_ratio;
    s32 d0;

    // Bytes of texture memory per load; 4-bit textures (step 0) fit twice the texels.
    tmem_size = 0x1000;
    if (arg6 != NULL && arg2 != 0 && arg3 != 0) {
        width = arg2;
        w = BattleUi_FloatToTexStep((f32)arg4 / arg2);
        h = BattleUi_FloatToTexStep((f32)arg5 / arg3);
        y = arg1;
        //!bug: no default case; texture_step is left uninitialized when arg8 > 3.
        ratio = (f32)arg3 / arg5;
        switch (arg8) {
        case 0:
            texture_step = 0;
            break;
        case 1:
            texture_step = 1;
            break;
        case 2:
            texture_step = 2;
            break;
        case 3:
            texture_step = 4;
            break;
        }
        i = 0;
        if (texture_step != 0) {
            step = tmem_size / texture_step;
        } else {
            step = tmem_size * 2;
        }
        row_ratio = 0.0f;
        step_rows = (step / arg4) & ~1;
        for (; i < arg5; i += step_rows) {
            remaining = arg5 - i;
            count = remaining < step_rows ? remaining : step_rows;
            if (texture_step != 0) {
                start = &arg6[arg4 * i * texture_step];
            } else {
                start = &arg6[arg4 * i / 2];
            }
            height = count * ratio;
            row_ratio += count * ratio - height;
            if (row_ratio >= 1.0) {
                height++;
                row_ratio -= 1.0;
            }
            d0 = arg0;
            if (y + height > 0 && y < 0x140) {
                Gfx_LoadTextureBlock(start, arg7, arg8, arg4, count, arg9, 0, 2, 2, 0, 0, 0, 0);
                GfxRect_DrawTextured(d0, y, width, height, -16, -16, w, h, 0);
            }
            y = y + height;
        }
    }
}

extern s32 Texture_GetWidth(u16 *);
extern s32 Texture_GetHeight(u16 *);
void BattleUi_DrawScaledTextureStrips(s32 arg0, s16 arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u8 *arg6, s32 arg7, s32 arg8, s32 arg9);
/* Reads texture header dimensions, data pointer, format, and size, then draws it scaled via BattleUi_DrawScaledTextureStrips. */
void BattleUi_DrawScaledTexture(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4) {
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp24 = 1;
    u8 *sp34;

    sp44 = Texture_GetWidth((u16 *)arg4);
    sp40 = Texture_GetHeight((u16 *)arg4);
    sp34 = Texture_GetData((u8 *)arg4);
    sp3C = Texture_GetFormat((u8 *)arg4);
    BattleUi_DrawScaledTextureStrips(arg0, arg1, arg2, arg3, sp44, sp40, sp34, sp3C, Texture_GetSize((u8 *)arg4), sp24);
}

/* mkdraft:BattleUi_DrawTrainerPortrait begin */
extern u8 *ResourceManager_LoadTrainerImage(u8 *, s32, s32);

/* Loads the active dialogue trainer portrait face and expression into buffer sTrainerPortraitTexBuf on change and draws it scaled. */
void BattleUi_DrawTrainerPortrait(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    BattleSnapshotDialogue *res;
    u8 unk82;
    u8 unk83;

    res = BattleSnapshot_GetActiveDialogue();
    unk82 = res->faceId;
    unk83 = res->expression;
    if (unk82 != D_84186180 || unk83 != D_84186184) {
        if (ResourceManager_LoadTrainerImage(sTrainerPortraitTexBuf, unk82, unk83) == 0) {
            return;
        }
        D_84186180 = unk82;
        D_84186184 = unk83;
    }
    BattleUi_DrawScaledTexture(arg0, arg1, arg2, arg3, sTrainerPortraitTexBuf);
}
/* mkdraft:BattleUi_DrawTrainerPortrait end */

/* Loads the shared HUD window border texture (archive 0x21, entry 3) into TMEM. */
void BattleUi_LoadBorderTexture(void) {
    void *value = ResourceManager_GetTexture(0x21, 3);
    Texture_LoadBlock(value);
}

/* Draws the 7-piece textured frame border around a HUD window rectangle. */
void BattleUi_DrawTexturedBorder(s16 x, s16 y, u16 width, u16 height) {
    s16 left_height;
    s16 right_edge;
    s32 right;
    left_height = height - 2;
    GfxRect_DrawTextured((s16)(x - 2), (s16)(y - 2), 4, left_height, 0, 0, 0x400, 0x400, 0);
    GfxRect_DrawTextured((s16)(x - 1), (s16)(y + height - 4), 4, 4, 0x100, 0, 0x400, 0x400, 0);
    GfxRect_DrawTextured((s16)(x + 3), (s16)(y + height - 4), (s16)(width - 7), 4, 0x160, 0, 0, 0x400, 0);
    right = x + width;
    right_edge = right - 4;
    GfxRect_DrawTextured(right_edge, (s16)(y + height - 4), 4, 4, 0x180, 0, 0x400, 0x400, 0);
    GfxRect_DrawTextured(right_edge, (s16)(y + 2), 4, (s16)(height - 6), 0x180, 0, 0x400, 0, 0);
    GfxRect_DrawTextured((s16)(right - 5), (s16)(y - 2), 4, 4, 0x80, 0, 0x400, 0x400, 0);
    GfxRect_DrawTextured((s16)(x + 2), (s16)(y - 2), (s16)(width - 7), 4, 0x80, 0, 0, 0x400, 0);
}

/* Loads the shared HUD panel background gradient texture (archive 0x1F, entry 0) into TMEM. */
void BattleUi_LoadPanelBgTexture(void) {
    void *value = ResourceManager_GetTexture(0x1F, 0);
    Texture_LoadBlock(value);
}

extern void func_80044270(s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Draws a horizontally stretched interior background fill for a HUD panel when width and height are at least 7. */
void BattleUi_DrawPanelBackground(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s32 temp_v0;
    s32 temp_a2;
    s32 temp_a3;
    temp_a2 = arg2;
    temp_a3 = arg3;
    if ((temp_a2 >= 7) && (temp_a3 >= 7)) {
        temp_v0 = temp_a2 - 6;
        func_80044270((s16)(arg0 + 2), (s16)(arg1 + 2), (s16)temp_v0, (s16)(temp_a3 - 6), 0, 0, (0x10000 / temp_v0) & 0xFFFF, 0, 0);
    }
}

extern void func_80044270(s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Draws an interior rectangle fill used under the RDP noise combiner sBattleHudFaintedNoiseDL for fainted HP/portrait static overlays. */
void BattleUi_DrawStaticNoiseFill(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s32 temp_v0;
    s32 temp_a2;
    s32 temp_a3;
    temp_a2 = arg2;
    temp_a3 = arg3;
    if ((temp_a2 >= 7) && (temp_a3 >= 7)) {
        temp_v0 = temp_a2 - 6;
        func_80044270((s16)(arg0 + 2), (s16)(arg1 + 2), (s16)temp_v0, (s16)(temp_a3 - 6), 0, 0, (0x10000 / temp_v0) & 0xFFFF, 0, 0);
    }
}

/* Loads the 64x14 command pill button texture (archive 0x21, entry 0) into TMEM. */
void BattleUi_LoadCommandButtonTexture(void) {
    void *value = ResourceManager_GetTexture(0x21, 0);
    Texture_LoadBlock(value);
}

extern void func_80044270(s32,s32,s32,s32,s32,s32,s32,s32,s32);
/* Draws a 64x14 command pill button backdrop at (x, y) using the loaded texture. */
void BattleUi_DrawCommandButton(s16 arg0, s16 arg1) {
    func_80044270(arg0, arg1, 0x40, 0xE, 0, 0, 0x400, 0x400, 0);
}

/* Loads the 94x17 move pill button texture (archive 0x21, entry 1) into TMEM. */
void BattleUi_LoadMoveButtonTexture(void) {
    void *value = ResourceManager_GetTexture(0x21, 1);
    Texture_LoadBlock(value);
}

/* Draws a 94x17 move pill button backdrop at (x, y) using the loaded texture. */
void BattleUi_DrawMoveButton(s16 arg0, s16 arg1) {
    func_80044270(arg0, arg1, 0x5E, 0x11, 0, 0, 0x400, 0x400, 0);
}

/* Loads the 8x9 HUD numeric glyph sprite sheet (archive 0x20, entry 7) into TMEM. */
void BattleUi_LoadDigitSheetTexture(void) {
    void *value = ResourceManager_GetTexture(0x20, 7);
    Texture_LoadBlock(value);
}

/* Draws a single 8x9 glyph (0-9, slash=10, L=11, dash=12) from the loaded HUD digit sheet at (x, y). */
void BattleUi_DrawDigitGlyph(s16 arg0, s16 arg1, u8 arg2) {
    s32 temp_t7;
    temp_t7 = (arg2 & 0xFF) << 8;
    func_80044270((s32)arg0, (s32)arg1, 8, 9, temp_t7, 0, 0x400, 0x400, 0);
}

/* Draws a left-aligned unsigned decimal integer with optional minimum digit zero-padding at 6px stride. */
void BattleUi_DrawNumberLeftAligned(s16 arg0, s16 arg1, s16 arg2, u16 arg3) {
    s32 i;
    u8 buf[10];

    i = 0;
    do {
        buf[i++] = arg3 % 10;
        arg3 /= 10;
        arg2--;
    } while ((arg3 > 0) || (arg2 > 0));
    for (i -= 1; i >= 0; i--, arg0 += 6) {
        BattleUi_DrawDigitGlyph(arg0, arg1, buf[i]);
    }
}

/* Draws a right-aligned unsigned decimal integer stepping leftward by 6px per digit. */
void BattleUi_DrawNumberRightAligned(s16 arg0, s16 arg1, s16 arg2, u16 arg3) {
    do {
        arg0 -= 6;
        BattleUi_DrawDigitGlyph(arg0, arg1, arg3 % 10);
        arg3 /= 10;
        arg2--;
    } while ((arg3 > 0) || (arg2 > 0));
}

/* mkdraft:BattleUi_DrawArchiveTexture begin */

/* Fetches a texture by (archive, entry) via ResourceManager_GetTexture and draws it at (x, y) via Texture_Draw. */
void BattleUi_DrawArchiveTexture(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    s32 value = (s32)ResourceManager_GetTexture((s32)arg2, (s32)arg3);
    Texture_Draw((s32)arg0, (s32)arg1, value, 0, 0);
}
/* mkdraft:BattleUi_DrawArchiveTexture end */

/* Draws a Pokemon status condition badge from archive 0x23 mapped through lookup table sStatusBadgeTexIndices. */
void BattleUi_DrawStatusBadge(s16 arg0, s16 arg1, s32 arg2) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x23, sStatusBadgeTexIndices[arg2]);
}

extern s32 Type_IdToChartIndex(s32);
/* Sets prim color from type RGB table sBattleUiTypeRgbTable and draws the type badge texture from archive 0x24 via sTypeBadgeTexIndices. */
void BattleUi_DrawTypeBadge(s16 arg0, s16 arg1, s32 arg2) {
    s32 temp_v0;
    s32 saved_index;
    u8 *temp_v0_2;
    temp_v0 = Type_IdToChartIndex(arg2 & 0xFF);
    if (temp_v0 != 0x12) {
        saved_index = temp_v0;
        temp_v0_2 = sBattleUiTypeRgbTable + saved_index * 3;
        BattleUi_SetPrimColor(temp_v0_2[0], temp_v0_2[1], temp_v0_2[2], 0xFF);
        BattleUi_DrawArchiveTexture((s32)arg0, (s32)arg1, 0x24, sTypeBadgeTexIndices[saved_index]);
    }
}

/* Draws an N64 controller button icon (A/B/C/L/R/START) from archive 0x1E at (x, y). */
void BattleUi_DrawControllerButtonIcon(s16 arg0, s16 arg1, u16 arg3) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x1E, (u16)(s32)arg3);
}

/* Draws the R-button prompt icon (archive 0x20, entry 2) used in move and roster control hint boxes. */
void BattleUi_DrawHoldRHintIcon(s16 arg0, s16 arg1) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x20, 2);
}

/* Draws the move-info control hint icon (archive 0x20, entry 3) for widget 19. */
void BattleUi_DrawMoveHintIcon(s16 arg0, s16 arg1) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x20, 3);
}

/* Draws the roster-info control hint icon (archive 0x20, entry 4) for widget 20. */
void BattleUi_DrawRosterHintIcon(s16 arg0, s16 arg1) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x20, 4);
}

/* Draws the match timer header label texture (archive 0x20, entry 9) for widget 21. */
void BattleUi_DrawTimerLabelIcon(s16 arg0, s16 arg1) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x20, 9);
}

/* Draws the match timer colon separator texture (archive 0x20, entry 1) for widget 21. */
void BattleUi_DrawTimerColonIcon(s16 arg0, s16 arg1) {
    BattleUi_DrawArchiveTexture(arg0, arg1, 0x20, 1);
}

/* Loads the 6px-tall HP bar strip texture (archive 0x20, entry 5) into TMEM. */
void BattleUi_LoadHpBarTexture(void) {
    void *value = ResourceManager_GetTexture(0x20, 5);
    Texture_LoadBlock(value);
}

/* Draws the colored fill, gray unfilled track (#646464), and 1px right end cap of a 6px-tall HP bar. */
void BattleUi_DrawHpBarMeter(s16 arg0, s16 arg1, u16 arg2, u16 arg3) {
    func_80044270((s32)arg0, (s32)arg1, (s32)(s16)(arg3 + 1), 6, 0, 0, 0x400, 0x400, 0);
    BattleUi_SetPrimColor(sHpBarEmptyTrackRgb[0], sHpBarEmptyTrackRgb[1], sHpBarEmptyTrackRgb[2], 0xFF);
    if (arg2 != arg3) {
        func_80044270((s32)(s16)(arg0 + arg3 + 1), (s32)arg1, (s32)(s16)(arg2 - arg3), 6, 0x20, 0, 0, 0x400, 0);
    }
    func_80044270((s32)(s16)(arg0 + arg2 + 1), (s32)arg1, 1, 6, 0, 0, 0, 0x400, 0);
    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
}

/* Sets prim color to green, yellow, or red (sHpBarHighRgb/80/84) based on HpBar_GetColorClass(hp, maxHp). */
void BattleUi_SetHpBarPrimColor(u16 arg0, u16 arg1) {
    s32 temp_v0;

    temp_v0 = HpBar_GetColorClass(arg0, arg1);
    switch (temp_v0) {
    case 0:
        BattleUi_SetPrimColor(sHpBarHighRgb[0], sHpBarHighRgb[1], sHpBarHighRgb[2], 0xFF);
        return;
    case 1:
        BattleUi_SetPrimColor(D_84186F80[0], D_84186F80[1], D_84186F80[2], 0xFF);
        return;
    case 2:
        BattleUi_SetPrimColor(D_84186F84[0], D_84186F84[1], D_84186F84[2], 0xFF);
        return;
    }
}

/* Loads the 16x7 HP label texture (archive 0x20, entry 6) into TMEM. */
void BattleUi_LoadHpLabelTexture(void) {
    void *value = ResourceManager_GetTexture(0x20, 6);
    Texture_LoadBlock(value);
}

/* Draws the 16x7 HP label sprite at (x, y). */
void BattleUi_DrawHpLabel(s16 arg0, s16 arg1) {
    func_80044270(arg0, arg1, 0x10, 7, 0, 0, 0x400, 0x400, 0);
}

/* Loads the 24x14 hand cursor texture (archive 0x7A, entry 0) into TMEM. */
void BattleUi_LoadHandCursorTexture(void) {
    void *value = ResourceManager_GetTexture(0x7A, 0);
    Texture_LoadBlock(value);
}

/* Draws the 24x14 hand cursor sprite at (x, y) for the QUIT? confirmation dialog. */
void BattleUi_DrawHandCursor(s16 arg0, s16 arg1) {
    func_80044270(arg0, arg1, 0x18, 0xE, 0, 0, 0x400, 0x400, 0);
}

/* Draws the healthy/active Poke Ball status icon (archive 0x22, entry 0) at (x, y). */
void BattleUi_DrawHealthyPokeBallIcon(s16 arg0, s16 arg1) {
    void *value = ResourceManager_GetTexture(0x22, 0);
    Texture_Draw(arg0, arg1, (s32)value, 0, 0);
}

/* Draws the fainted Poke Ball status icon (archive 0x22, entry 1) at (x, y). */
void BattleUi_DrawFaintedPokeBallIcon(s16 arg0, s16 arg1) {
    void *value = ResourceManager_GetTexture(0x22, 1);
    Texture_Draw(arg0, arg1, (s32)value, 0, 0);
}

/* Draws the 32x32 RGBA16 rendered 3D Pokemon portrait thumbnail (sSide0ThumbnailImage/sSide1ThumbnailImage) for side 0 or 1. */
void BattleUi_DrawMonPortraitThumb(s16 arg0, s16 arg1, u8 arg2) {
    GfxImage *v0;

    v0 = arg2 ? sSide1ThumbnailImage : sSide0ThumbnailImage;
    Gfx_DrawTextureRgba16(arg0, arg1, 0x20, 0x20, v0->img_p, v0->width, 0);
}

/* Measures the NO and YES strings (bank 0x10, entries 5-6) to compute centered X offsets in sQuitOptionOffsetsX[0..1]. */
void BattleUi_ComputeQuitOptionLayout(void)
{
    s32 pad;
    s32 total;
    s32 first;
    s32 second;
    s32 x;

    total = sQuitCursorWidth;
    total += sQuitOptionGapX;
    first = Font_MeasureTextExtent(2, -2, Text_GetString(0x10, 5));
    total += first;
    second = Font_MeasureTextExtent(2, -2, Text_GetString(0x10, 6));
    total += second;
    x = sDialogPanelWidth / 2 - total / 2;
    sQuitOptionOffsetsX[0] = x;
    x = x + first + sQuitOptionGapX;
    x += sQuitCursorWidth;
    sQuitOptionOffsetsX[1] = x;
}

/* Maps a 0..2 column slot and co-op partner sub-index to a party slot index (or 0xFF if absent), splitting at partnerSplitIndex in 2v2 mode. */
u8 BattleUi_ResolvePartySlotIndex(u8 arg0, u8 arg1, u8 arg2) {
    BattleTeam *entry;
    s32 slot;
    u8 result;

    slot = arg2;
    entry = sBattleTeams[arg0];
    if (slot >= entry->pickedCount) {
        return 0xFF;
    }
    if (entry->trainerType == 2) {
        if (arg1 == 0) {
            if (slot >= entry->partnerSplitIndex) {
                return 0xFF;
            }
            result = arg2;
        } else {
            if (slot >= entry->pickedCount - entry->partnerSplitIndex) {
                return 0xFF;
            }
            result = entry->partnerSplitIndex + slot;
        }
    } else {
        result = arg2;
    }
    return result;
}

/* Fills the solid black regions outside the screen wipe aperture rectangle (x, y, dx, dy) across the 320x240 screen. */
void BattleUi_DrawWipeMaskBorder(void *arg0) {
    struct {
        s16 pad[5];
        s16 x;
        s16 y;
        s16 dx;
        s16 dy;
    } *s = arg0;
    gSPDisplayList(D_800D0510++, D_80094DE0);
    BattleUi_SetFillColor(0, 0, 0, 1);
    if (s->x > 0) {
        if (s->y > 0)
            gDPScisFillRectangle(D_800D0510++, 0, 0, s->x, s->y);
        if (s->y + s->dy < 0xF0)
            gDPScisFillRectangle(D_800D0510++, 0, s->y + s->dy, s->x, 0xF0);
        gDPScisFillRectangle(D_800D0510++, 0, s->y, s->x, s->y + s->dy);
    }
    if (s->x + s->dx < 0x140) {
        if (s->y > 0)
            gDPScisFillRectangle(D_800D0510++, s->x + s->dx, 0, 0x140, s->y);
        if (s->y + s->dy < 0xF0)
            gDPScisFillRectangle(D_800D0510++, s->x + s->dx, s->y + s->dy, 0x140, 0xF0);
        gDPScisFillRectangle(D_800D0510++, s->x + s->dx, s->y, 0x140, s->y + s->dy);
    }
    if (s->y > 0)
        gDPScisFillRectangle(D_800D0510++, s->x, 0, s->x + s->dx, s->y);
    if (s->y + s->dy < 0xF0)
        gDPScisFillRectangle(D_800D0510++, s->x, s->y + s->dy, s->x + s->dx, 0xF0);
}

/* Draws the mode-0 iris/aperture wipe texture (archive 0x157, entry 0) and surrounding black mask border. */
void BattleUi_DrawIrisWipe(unk_3ADCA0 *arg0) {
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_SetPrimColor(
        arg0->unk_22,
        arg0->unk_23,
        arg0->unk_24,
        arg0->unk_25);
    BattleUi_DrawScaledTexture(
        arg0->unk_0A,
        arg0->unk_0C,
        arg0->unk_0E,
        arg0->unk_10,
        ResourceManager_GetTexture(0x157, 0));
    BattleUi_DrawWipeMaskBorder(arg0);
}

// Draws texture (0x157, 1) as two 64-pixel-wide rectangles at the left and right
// edges of the box at arg0 + 0xA (x, y, width, height); the right one starts at
// s = 0x800.
void BattleUi_DrawHorizontalCurtainWipe(unk_3ADCA0 *arg0) {
    u8 *asset;
    s32 width;
    s32 height;
    s32 format;
    s32 size;
    u8 *texture;

    asset = ResourceManager_GetTexture(0x157, 1);
    width = Texture_GetWidth((u16 *)asset);
    height = Texture_GetHeight((u16 *)asset);
    texture = Texture_GetData(asset);
    format = Texture_GetFormat(asset);
    size = Texture_GetSize(asset);
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23,
                                        arg0->unk_24, arg0->unk_25);
    Gfx_LoadTextureBlock(texture, format, size, width, height, 1, 0, 1, 1, 6, 6, 0, 0);
    GfxRect_DrawTextured(arg0->unk_0A, arg0->unk_0C, 64,
                         (s16)arg0->unk_10, 0, 0, 0x400, 0, 0);
    GfxRect_DrawTextured((s16)(arg0->unk_0A + (s16)arg0->unk_0E - 64),
                         arg0->unk_0C, 64, (s16)arg0->unk_10, 0x800, 0, 0x400, 0, 0);
    BattleUi_DrawWipeMaskBorder(arg0);
}

/* mkdraft:BattleUi_DrawVerticalCurtainWipe begin */
// Screen-space box drawn by BattleUi_DrawWipeMaskBorder and its callers: x at 0x0A, y at 0x0C,
// width at 0x0E, height at 0x10.

// Emits two texture rectangles of texture (0x157, 1) for the box at arg0 + 0x0A.
// Both span xl = 0 to xh = width - 1: the first covers rows y to y + 0x3F with
// s = 0, the second rows y + height - 0x40 to y + height with s = 0x800. Box
// coordinates are 10.2 fixed point, hence the << 2 on each one.

/* Draws the mode-2 vertical curtain wipe using flipped 64px-tall strips of texture (0x157, 1) plus outer black fill. */
void BattleUi_DrawVerticalCurtainWipe(unk_3ADCA0 *arg0) {
    u8 *asset;
    s32 width;
    s32 height;
    s32 format;
    s32 size;
    u8 *texture;

    asset = ResourceManager_GetTexture(0x157, 1);
    width = Texture_GetWidth((u16 *)asset);
    height = Texture_GetHeight((u16 *)asset);
    texture = Texture_GetData(asset);
    format = Texture_GetFormat(asset);
    size = Texture_GetSize(asset);
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23,
                                        arg0->unk_24, arg0->unk_25);
    Gfx_LoadTextureBlock(texture, format, size, width, height, 1, 0, 1, 1, 6, 6, 0, 0);
    gSPTextureRectangleFlip(D_800D0510++, 0, ((unk_func_84140474 *)arg0)->y << 2,
                            (((unk_func_84140474 *)arg0)->width - 1) << 2,
                            (((unk_func_84140474 *)arg0)->y + 0x3F) << 2, 0, 0, 0, 0x400, 0);
    gSPTextureRectangleFlip(D_800D0510++, 0,
                            (((unk_func_84140474 *)arg0)->y + ((unk_func_84140474 *)arg0)->height - 0x40) << 2,
                            (((unk_func_84140474 *)arg0)->width - 1) << 2,
                            (((unk_func_84140474 *)arg0)->y + ((unk_func_84140474 *)arg0)->height) << 2, 0, 0x800, 0,
                            0x400, 0);
    BattleUi_DrawWipeMaskBorder(arg0);
}
/* mkdraft:BattleUi_DrawVerticalCurtainWipe end */

/* Dispatches widget 23 screen transition wipe rendering to iris (0), horizontal curtain (1), or vertical curtain (2). */
void BattleUi_DrawScreenWipeWidget(unk_3ADCA0 *arg0) {
    s32 temp_v0;

    if (!(arg0->unk_08 & 1) && (arg0->unk_00 == 0x17)) {
        temp_v0 = arg0->unk_04;
        switch (temp_v0) {                          /* irregular */
        case 0:
            BattleUi_DrawIrisWipe(arg0);
            return;
        case 1:
            BattleUi_DrawHorizontalCurtainWipe(arg0);
            return;
        case 2:
            BattleUi_DrawVerticalCurtainWipe(arg0);
            break;
        }
    }
}

/* Draws the END BATTLE banner (0x131, 0) scanline wipe-in and expanding white/cream shockwave pulses, then transitions to mode 2. */
void BattleUi_DrawEndBannerReveal(unk_3ADCA0 *arg0) {
    extern Gfx sEndBannerSilhouetteDL[];
    s32 stage;
    u8 *asset;
    s32 width;
    s32 height;
    u32 format;
    s32 size;
    u8 *texture;
    asset = ResourceManager_GetTexture(305,0);
    width = Texture_GetWidth((u16 *)asset);
    height = Texture_GetHeight((u16 *)asset);
    texture = Texture_GetData(asset);
    format = Texture_GetFormat(asset);
    size = Texture_GetSize(asset);
    gSPDisplayList(D_800D0510++,sBattleHudXluModulateDL);
    stage = arg0->unk_09;
    if (stage >= 8) {
        u8 step;
        u8 rows;
        step = 20 - arg0->unk_09;
        if (arg0->unk_09 < 21) {
            BattleUi_SetPrimColor(255,245,195,255);
            rows = step * 2;
            BattleUi_DrawScaledTextureStrips(arg0->unk_0A,arg0->unk_0C,width,rows,width,rows,texture,format,size,1);
            texture += width * rows;
            gSPDisplayList(D_800D0510++,sEndBannerSilhouetteDL);
            BattleUi_SetPrimColor(255,0,0,200);
            BattleUi_DrawScaledTextureStrips(arg0->unk_0A,(s16)(arg0->unk_0C+rows-1),width,1,width,3,texture,format,size,1);
            BattleUi_SetPrimColor(255,128,128,255);
            BattleUi_DrawScaledTextureStrips(arg0->unk_0A,(s16)(arg0->unk_0C+rows),width,1,width,1,texture,format,size,1);
        }
    } else {
        BattleUi_SetPrimColor(255,235,195,255);
        BattleUi_DrawScaledTexture(arg0->unk_0A,arg0->unk_0C,width,height,asset);
        if (arg0->unk_09 < 8 && arg0->unk_09 >= 3) {
            u8 pulse;
            u8 spread;
            u8 dy;
            pulse = 8 - arg0->unk_09;
            gSPDisplayList(D_800D0510++,sEndBannerSilhouetteDL);
            BattleUi_SetPrimColor(255,255,255,(u8)(arg0->unk_09 * 51 - 102));
            spread = (pulse * 2) * pulse;
            dy = pulse * 2;
            BattleUi_DrawScaledTexture((s16)(arg0->unk_0A-spread),(s16)(arg0->unk_0C+dy),(u16)(width+spread*2),(u16)(height-dy*2),asset);
            gSPDisplayList(D_800D0510++,sBattleHudXluModulateDL);
        }
        if (arg0->unk_09 < 6 && arg0->unk_09 > 0) {
            u8 pulse;
            u8 half;
            s16 spread;
            pulse = 6 - arg0->unk_09;
            BattleUi_SetPrimColor(255,235,195,(u8)(arg0->unk_09*36));
            spread = (u8)((pulse * 4) * pulse);
            format = spread;
            size = format;
            half = spread / 2;
            BattleUi_DrawScaledTexture((s16)(arg0->unk_0A-format),(s16)(arg0->unk_0C-half),(u16)(width+size*2),(u16)(height+half*2),asset);
        }
        if (arg0->unk_09 == 1) {
            arg0->unk_09 = 61;
            arg0->unk_04 = 2;
        }
    }
}

/* Draws the steady END BATTLE banner (0x131, 0) with a pulsing golden highlight overlay (0x131, 1). */
void BattleUi_DrawEndBannerLoop(unk_3ADCA0 *arg0) {
    u8 sp27;
    s32 temp_v0;

    temp_v0 = arg0->unk_09;
    if (temp_v0 >= 31) {
        sp27 = 0x177 - temp_v0 * 4;
    } else if (temp_v0 >= 16) {
        sp27 = 0xFF;
    } else {
        sp27 = temp_v0 * 4 + 0xC3;
        if (temp_v0 == 1) {
            arg0->unk_09 = 0x2E;
        }
    }
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_SetPrimColor(0xFF, 0xEB, 0xC3, 0xFF);
    BattleUi_DrawArchiveTexture(arg0->unk_0A, arg0->unk_0C, 0x131, 0);
    gSPDisplayList(D_800D0510++, sEndBannerGlowLerpDL);
    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, sp27);
    BattleUi_SetEnvColor(0xFF, 0xC8, 0, 0xFF);
    BattleUi_DrawArchiveTexture(arg0->unk_0A, arg0->unk_0C, 0x131, 1);
}

/* Dispatches widget 24 END BATTLE banner rendering between reveal animation (mode 1) and steady pulse (mode 2). */
void BattleUi_DrawEndBannerWidget(unk_3ADCA0 *arg0) {
    s32 temp_v0;

    if (!(arg0->unk_08 & 1) && (arg0->unk_00 == 0x18)) {
        temp_v0 = arg0->unk_04;
        switch (temp_v0) {                          /* irregular */
        case 1:
            BattleUi_DrawEndBannerReveal(arg0);
            return;
        case 2:
            BattleUi_DrawEndBannerLoop(arg0);
            break;
        }
    }
}

/* Draws the 32x32 3D Pokemon portrait thumbnail inside widget 2 when visible and not static-masked (flag 0x10). */
void BattleUi_DrawPortraitWidget(unk_3ADCA0 *arg0) {
    u8 temp_v0;
    u8 temp_a2;

    temp_v0 = arg0->unk_08;
    temp_a2 = arg0->unk_01;
    if (!(temp_v0 & 1) && !(temp_v0 & 0x10) && (arg0->unk_00 == 2)) {
        BattleUi_DrawMonPortraitThumb(
            (s16)(arg0->unk_0A + 2),
            (s16)(arg0->unk_0C + 2),
            temp_a2);
    }
}

/* mkdraft:BattleUi_DrawPokeBallRowWidget begin */

/* Draws widget 3's party Poke Ball indicator row (right-aligned for side 1), tinting statused Pokemon gray (#8C8C8C) and fainted ones with the fainted icon. */
void BattleUi_DrawPokeBallRowWidget(unk_3ADCA0 *arg0) {
    u8 idx;
    u8 count;
    s32 i;
    s32 offset;
    s16 dx;
    u8 *party;
    u8 **slot;
    u16 x;

    idx = arg0->unk_01;
    if (((arg0->unk_08 & 1) == 0) && (arg0->unk_00 == 3)) {
        if (idx != 0) {
            slot = &sBattleTeams[idx];
            party = *slot;
            count = party[8];
            dx = (6 - count) * sPokeBallIconSpacingX;
        } else {
            slot = &sBattleTeams[idx];
            party = *slot;
            count = party[8];
            dx = 0;
        }
        x = (u16)(arg0->unk_0A + dx);
        i = 0;
        offset = 0;
        if ((count = party[8]) > 0) {
            do {
                u8 *record = party + offset;
                record += 0x18;
                if (((BattleMon *)record)->hp == 0) {
                    BattleUi_DrawFaintedPokeBallIcon((s16)x, arg0->unk_0C);
                } else if (((BattleMon *)record)->statusCondition == 0) {
                    BattleUi_DrawHealthyPokeBallIcon((s16)x, arg0->unk_0C);
                } else {
                    BattleUi_SetPrimColor(D_84186F8C[0], D_84186F8C[1], D_84186F8C[2], 0xFF);
                    BattleUi_DrawHealthyPokeBallIcon((s16)x, arg0->unk_0C);
                    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                party = *slot;
                i++;
                offset += US_JP(0x58, 0x54);
                x = (u16)(x + sPokeBallIconSpacingX) & 0xFFFF;
                /* FAKE: the 16-bit mask leaves the zero-extended party-byte count unchanged.
                 * It is load-bearing for register colors: masked, the late count is its own
                 * web that IDO colors t0 while the preheader count stays in v0, matching the
                 * target; unmasked, both counts color v0. Pipeline score 10 (2 rows)
                 * without it. */
            } while (i < ((count = party[8]) & 0xFFFF));
        }
    }
}
/* mkdraft:BattleUi_DrawPokeBallRowWidget end */

/* Draws the translucent RDP noise static overlay (alpha 0xA8) over fainted HP box (widget 1) and portrait frame (widget 2). */
void BattleUi_DrawFaintedStaticWidget(unk_3ADCA0 *arg0) {
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = arg0->unk_08;
    if (!(temp_v0 & 1) && (temp_v0 & 0x10) && ((temp_v0_2 = arg0->unk_00, (temp_v0_2 == 1)) || (temp_v0_2 == 2))) {
        BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23, arg0->unk_24, 0xA8U);
        BattleUi_DrawStaticNoiseFill(arg0->unk_0A, arg0->unk_0C, arg0->unk_0E, arg0->unk_10);
    }
}

/* Draws the tinted background fill for all windowed HUD panel widgets (0, 1, 10-17, 19-22, 28) when visible and not static-masked. */
void BattleUi_DrawPanelBgWidget(unk_3ADCA0 *arg0) {
    u8 flags = arg0->unk_08;
    if (!(flags & 1) && !(flags & 0x10)) {
        switch (arg0->unk_00) {
        case 0:
        case 1:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 22:
        case US_JP(28, 27):
            BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23, arg0->unk_24, arg0->unk_25);
            BattleUi_DrawPanelBackground(arg0->unk_0A, arg0->unk_0C, arg0->unk_0E, arg0->unk_10);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 18:
        case 23:
        case 24:
        case 25:
        case 26:
#ifndef VERSION_JP
        case 27:
#endif
            break;
        }
    }
}

/* Draws the textured frame border for all bordered HUD widgets (0-2, 10-17, 19-22, 28) when visible. */
void BattleUi_DrawBorderWidget(unk_3ADCA0 *arg0) {
    unk_3ADCA0 *p = arg0;
    if (!(p->unk_08 & 1)) {
        switch (p->unk_00) {
        case 0:
        case 1:
        case 2:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 21:
        case 22:
        case US_JP(28, 27):
            BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
            BattleUi_DrawTexturedBorder(p->unk_0A, p->unk_0C, p->unk_0E, p->unk_10);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 18:
        case 23:
        case 24:
        case 25:
        case 26:
#ifndef VERSION_JP
        case 27:
#endif
        default:
            break;
        }
    }
}

/* Draws the 64x14 command pill backdrop for widgets 4-8 (FIGHT, POKEMON, RUN, CANCEL, CHECK) when visible. */
void BattleUi_DrawCommandButtonWidget(void *arg0) {
    unk_3ADCA0 *p = arg0;
    if ((p->unk_08 & 1) == 0) {
        switch (p->unk_00) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
            BattleUi_DrawCommandButton(p->unk_0A, p->unk_0C);
            break;
        }
    }
}

/* mkdraft:BattleUi_DrawSmallRosterButtons begin */

// Sets the shared primary color, then draws the layers at
// (arg0[0x12] + D_84186D00, arg0[0x14] + D_84186CF4). The first coordinate is
// stepped by 0x43 for each further layer that BattleUi_ResolvePartySlotIndex reports present.

/* Draws up to 3 yellow C-button icons (C-Left, C-Up, C-Right) across the columns of widget 11 (<=3 or co-op roster). */
void BattleUi_DrawSmallRosterButtons(unk_3ADCA0 *arg0) {
    u8 index;
    u16 offset = 0;

    index = arg0->unk_01;
    if (!(arg0->unk_08 & 2)) {
        if (BattleUi_ResolvePartySlotIndex(index, arg0->unk_02[0], 0) != 0xFF) {
            BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], 0xFF);
            BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00), (s16)(arg0->unk_14 + D_84186CF4), 3);
            if (BattleUi_ResolvePartySlotIndex(index, arg0->unk_02[0], 1) != 0xFF) {
                offset += 0x43;
                BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4), 5);
                if (BattleUi_ResolvePartySlotIndex(index, arg0->unk_02[0], 2) != 0xFF) {
                    offset += 0x43;
                    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4), 4);
                }
            }
        }
    }
}
/* mkdraft:BattleUi_DrawSmallRosterButtons end */

/* Draws up to 6 controller button icons (B, C-Left, C-Up, A, C-Down, C-Right) in the 2x3 grid of widget 12 (4-6 mon roster). */
void BattleUi_DrawFullRosterButtons(unk_3ADCA0 *arg0) {
    u8 index;
    u16 offset = 0;

    index = arg0->unk_01;
    if (arg0->unk_08 & 2) {
        return;
    }
    if (sBattleTeams[index]->pickedCount < 1) {
        return;
    }
    BattleUi_SetPrimColor(D_84186F6C[0], D_84186F6C[1], D_84186F6C[2], 0xFF);
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00), (s16)(arg0->unk_14 + D_84186CF4), 1);
    if (sBattleTeams[index]->pickedCount < 2) {
        return;
    }
    offset += 0x43;
    BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], 0xFF);
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4), 3);
    if (sBattleTeams[index]->pickedCount < 3) {
        return;
    }
    offset += 0x43;
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4), 5);
    if (sBattleTeams[index]->pickedCount < 4) {
        return;
    }
    offset = 0;
    BattleUi_SetPrimColor(sAButtonHighlightRgb[0], sAButtonHighlightRgb[1], sAButtonHighlightRgb[2], 0xFF);
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00), (s16)(arg0->unk_14 + D_84186CF4 + 0x2E), 0);
    if (sBattleTeams[index]->pickedCount < 5) {
        return;
    }
    offset += 0x43;
    BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], 0xFF);
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4 + 0x2E), 2);
    if (sBattleTeams[index]->pickedCount < 6) {
        return;
    }
    offset += 0x43;
    BattleUi_DrawControllerButtonIcon((s16)(arg0->unk_12 + D_84186D00 + offset), (s16)(arg0->unk_14 + D_84186CF4 + 0x2E), 4);
}

/* mkdraft:BattleUi_DrawMonDetailButtonIcon begin */

/* Draws the matching controller button icon in the corner of widget 13 (party Pokemon detail card). */
void BattleUi_DrawMonDetailButtonIcon(unk_3ADCA0 *arg0) {
    u32 sprite;
    u8 alpha;
    u8 min_count;
    u8 color;
    u8 slot;
    BattleTeam *state;

    alpha = 0xFF;
    min_count = 4;
    slot = arg0->unk_01;
    if (!(arg0->unk_08 & 2)) {
        state = sBattleTeams[slot];
        if ((state->trainerType == 1) && (state->pickedCount >= min_count)) {
            switch (arg0->unk_04) {
            case 0:
                BattleUi_SetPrimColor(D_84186F6C[0], D_84186F6C[1], D_84186F6C[2], alpha);
                color = 1;
                break;
            case 1:
                BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], alpha);
                color = 3;
                break;
            case 2:
                BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], alpha);
                color = 5;
                break;
            case 3:
                BattleUi_SetPrimColor(sAButtonHighlightRgb[0], sAButtonHighlightRgb[1], sAButtonHighlightRgb[2], alpha);
                color = 0;
                break;
            case 4:
                BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], alpha);
                color = 2;
                break;
            case 5:
                BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], alpha);
                color = 4;
                break;
            }
        } else {
            if (arg0->unk_02[0] == 0) {
                sprite = arg0->unk_04;
            } else {
                sprite = arg0->unk_04 - state->partnerSplitIndex;
            }
            BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], alpha);
            switch (sprite) {
            case 0:
                color = 3;
                break;
            case 1:
                color = 5;
                break;
            case 2:
                color = 4;
                break;
            }
        }
        BattleUi_DrawControllerButtonIcon((s16) (arg0->unk_0A + D_84186D4C), (s16) (arg0->unk_0C + D_84186D50), color);
    }
}
/* mkdraft:BattleUi_DrawMonDetailButtonIcon end */

extern s16 D_84186CC4;

/* Dispatches controller button icon drawing for widgets 4-13 (command pills, 4-move C-pad, move detail, rosters, and mon detail card). */
void BattleUi_DrawButtonIconsWidget(void *arg0) {
    unk_3ADCA0 *p = arg0;
    u32 flags = p->unk_08;
    if (flags & 1) {
        return;
    }
    switch (p->unk_00) {
    case 4:
        BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186C10), (s16)(p->unk_0C + D_84186C14), 0);
        return;
    case 5:
        BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186C10), (s16)(p->unk_0C + D_84186C14), 1);
        return;
    case 6:
        BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186C10), (s16)(p->unk_0C + D_84186C14), 8);
        return;
    case 7:
        BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186C18), (s16)(p->unk_0C + D_84186C1C), 6);
        return;
    case 8:
        BattleUi_SetPrimColor(p->unk_22, p->unk_23, p->unk_24, p->unk_25);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186C18), (s16)(p->unk_0C + D_84186C1C), 7);
        return;
    case 9:
        BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], 0xFF);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + *(s16 *)&D_84186C54), (s16)(p->unk_0C + *(s16 *)&D_84186C5C), 5);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + *(s16 *)&D_84186C56), (s16)(p->unk_0C + *(s16 *)&D_84186C5E), 4);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + *(s16 *)&D_84186C58), (s16)(p->unk_0C + *(s16 *)&D_84186C60), 2);
        BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + *(s16 *)&D_84186C5A), (s16)(p->unk_0C + *(s16 *)&D_84186C62), 3);
        return;
    case 10:
        if (!(flags & 2)) {
            BattleUi_SetPrimColor(sCButtonIconRgb[0], sCButtonIconRgb[1], sCButtonIconRgb[2], 0xFF);
            switch (p->unk_04) {
            case 0:
                BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186CC8), (s16)(p->unk_0C + D_84186CC4), 5);
                return;
            case 1:
                BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186CC8), (s16)(p->unk_0C + D_84186CC4), 4);
                return;
            case 2:
                BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186CC8), (s16)(p->unk_0C + D_84186CC4), 2);
                return;
            case 3:
                BattleUi_DrawControllerButtonIcon((s16)(p->unk_0A + D_84186CC8), (s16)(p->unk_0C + D_84186CC4), 3);
                return;
            }
        }
        return;
    case 11:
        BattleUi_DrawSmallRosterButtons(p);
        return;
    case 12:
        BattleUi_DrawFullRosterButtons(p);
        return;
    case 13:
        BattleUi_DrawMonDetailButtonIcon(p);
        return;
    }
}

extern s32 Move_GetType(u8);
extern s32 Type_IdToChartIndex(s32);
/* Draws widget 9's four 94x17 move pill backdrops tinted by each move's elemental type color from sBattleUiTypeRgbTable. */
void BattleUi_DrawMoveButtonsWidget(unk_3ADCA0 *arg0)
{
  s32 color;
  s32 i;
  u8 index;
  int move;
  u8 *rgb;
  color = 0;
  index = arg0->unk_01;
  if (!(arg0->unk_08 & 1))
  {
    if (arg0->unk_00 == 9)
    {
      for (i = 0; i < 4; i++)
      {
        move = sBattleActiveMons[index]->moves[i];
        if ((move != 0) && (color != 0x12))
        {
          color = Type_IdToChartIndex((u8) Move_GetType((u8) move));
        }
        else
        {
          color = 0x12;
        }
        rgb = &sBattleUiTypeRgbTable[color * 3];
        BattleUi_SetPrimColor(rgb[0], rgb[1], rgb[2], arg0->unk_25);
        BattleUi_DrawMoveButton((arg0->unk_0A) + (&arg0->unk_12)[i * 2], (arg0->unk_0C) + (&arg0->unk_14)[i * 2]);
      }
    }
  }
}

/* mkdraft:BattleUi_DrawMonDetailTypeBadges begin */
extern s16 D_84186D84;
extern s32 Move_GetType(u8);

// Layout of the BattleTeam/BattleMon typedefs declared later in
// this file for BattlePanel_DrawPartyLevelHpColumns; that block is not in scope
// here.

/* Draws the inspected party Pokemon's 1 or 2 species type badges and up to 4 move type badges in widget 13. */
void BattleUi_DrawMonDetailTypeBadges(unk_3ADCA0 *state)
{
    BattleMon *pokemon;
    u8 move;
    u8 type[2];
    s32 i;
    u16 row_offset;
    u8 side;

    row_offset = 0;
    side = state->unk_01;
    pokemon = &((BattleTeam *)sBattleTeams[side])->party[state->unk_04];
    if (state->unk_04 == sBattleTeams[side]->activePartyIndex)
    {
        type[0] = sBattleActiveMons[side]->type1;
        type[1] = sBattleActiveMons[side]->type2;
    }
    else
    {
        type[0] = Pokemon_GetType1(pokemon->species);
        type[1] = Pokemon_GetType2(pokemon->species);
    }
    BattleUi_DrawTypeBadge(state->unk_0A + sMonDetailTypeBadgeOffsetX[0], state->unk_0C + D_84186D7C, type[0]);
    if (type[0] != type[1])
    {
        BattleUi_DrawTypeBadge(state->unk_0A + sMonDetailTypeBadgeOffsetX[1], state->unk_0C + D_84186D7C, type[1]);
    }
    for (i = 0; i != 4; i++)
    {
        if (state->unk_04 == sBattleTeams[side]->activePartyIndex)
        {
            move = sBattleActiveMons[side]->moves[i];
        }
        else
        {
            move = pokemon->moves[i];
        }
        if (move == 0) break;
        BattleUi_DrawTypeBadge(state->unk_0A + D_84186D80, state->unk_0C + D_84186D84 + row_offset, Move_GetType(move));
        row_offset = row_offset + 23;
    }
}
/* mkdraft:BattleUi_DrawMonDetailTypeBadges end */

/* mkdraft:BattleUi_DrawTypeBadgesWidget begin */
extern s32 Move_GetType(u8);

/* Dispatches elemental type badge drawing for widget 9 (4-move overlay), widget 10 (move detail), and widget 13 (party mon detail). */
void BattleUi_DrawTypeBadgesWidget(unk_3ADCA0 *arg0)
{
    u8 index;
    s32 i;
    s32 move;

    index = arg0->unk_01;
    if ((arg0->unk_08 & 1) == 0 && (arg0->unk_08 & 2) == 0)
    {
        switch (arg0->unk_00)
        {
            case 9:
                for (i = 0; i < 4; i++)
                {
                    if (sBattleActiveMons[index]->moves[i] == 0)
                    {
                        break;
                    }
                    move = sBattleActiveMons[index]->moves[i];
                    BattleUi_DrawTypeBadge(arg0->unk_0A + D_84186C44[i],
                                  arg0->unk_0C + D_84186C4C[i],
                                  Move_GetType(move));
                }
                break;

            case 10:
                move = sBattleActiveMons[index]->moves[arg0->unk_04];
                BattleUi_DrawTypeBadge(arg0->unk_0A + D_84186C9C,
                              arg0->unk_0C + D_84186CA0,
                              Move_GetType(move));
                break;

            case 13:
                BattleUi_DrawMonDetailTypeBadges(arg0);
                break;
        }
    }
}
/* mkdraft:BattleUi_DrawTypeBadgesWidget end */

extern s16 D_84186D54;
/* Draws the HP label sprite inside widget 1 (active HP box) and widget 13 (party Pokemon detail card). */
void BattleUi_DrawHpLabelWidget(unk_3ADCA0 *arg0) {
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = arg0->unk_08;
    if (!(temp_v0 & 1) && !(temp_v0 & 2) && !(temp_v0 & 0x10)) {
        temp_v0_2 = arg0->unk_00;
        switch (temp_v0_2) {                        /* irregular */
        case 1:
            BattleUi_DrawHpLabel((s16) (arg0->unk_0A + D_84186BCC), (s16) (arg0->unk_0C + D_84186BD0));
            return;
        case 13:
            BattleUi_DrawHpLabel((s16) (arg0->unk_0A + D_84186D54), (s16) (arg0->unk_0C + D_84186D58));
            break;
        }
    }
}

/* Draws color-coded HP meter bars for widgets 1 (animated displayedHp), 11 (<=3/co-op roster), 12 (6-mon grid), and 13 (mon detail). */
void BattleUi_DrawHpBarWidget(unk_3ADCA0 *arg0) {
    u8 side;
    u16 xoff = 0;
    u16 s0;
    u16 a0;
    s32 yoff = 0;
    s32 i;
    BattleMon *m;

    if ((arg0->unk_08 & 1) || (arg0->unk_08 & 2) || (arg0->unk_08 & 0x10)) {
        return;
    }
    side = arg0->unk_01;
    switch (arg0->unk_00) {
    case 1:
        if (sSideDisplayStates[side].maxHp > 0) {
            a0 = (sSideDisplayStates[side].displayedHp > 1.0) ? (s32)(u16)sSideDisplayStates[side].displayedHp : (sSideDisplayStates[side].displayedHp > 0.0) ? 1 : 0;
            s0 = (u16)((sSideDisplayStates[side].displayedHp * sHpBarMaxWidth) / sSideDisplayStates[side].maxHp);
            if (s0 == 0 && sSideDisplayStates[side].displayedHp != 0.0) {
                s0++;
            }
            BattleUi_SetHpBarPrimColor(a0, sSideDisplayStates[side].maxHp);
            BattleUi_DrawHpBarMeter(arg0->unk_0A + D_84186BD4, arg0->unk_0C + D_84186BD0, sHpBarMaxWidth, s0);
        }
        break;
    case 0xB:
        yoff = sizeof(BattleMon);

        for (i = 0; i < 3; i++) {
            a0 = BattleUi_ResolvePartySlotIndex(side, arg0->unk_02[0], i);
            if (a0 == 0xFF) {
                return;
            }
            m = (BattleMon *)((u8 *) sBattleTeams[side] + (u32)a0 * yoff + 0x18);
            if (m->maxHp > 0) {
                s0 = (m->hp * sHpBarMaxWidth) / m->maxHp;
                if (s0 == 0 && m->hp != 0) {
                    s0++;
                }
                BattleUi_SetHpBarPrimColor(m->hp, m->maxHp);
                BattleUi_DrawHpBarMeter(arg0->unk_12 + D_84186CF0 + xoff, arg0->unk_14 + D_84186CF4, sHpBarMaxWidth, s0);
            }
            xoff += 0x43;
        }
        break;
    case 0xC:
        for (i = 0; i < sBattleTeams[side]->pickedCount; i++) {
            m = &sBattleTeams[side]->party[i];
            if (m->maxHp > 0) {
                s0 = (m->hp * sHpBarMaxWidth) / m->maxHp;
                if (s0 == 0 && m->hp != 0) {
                    s0++;
                }
                BattleUi_SetHpBarPrimColor(m->hp, m->maxHp);
                BattleUi_DrawHpBarMeter(arg0->unk_12 + D_84186CF0 + xoff, arg0->unk_14 + D_84186CF4 + (yoff << 0), sHpBarMaxWidth, s0);
            }
            xoff += 0x43;
            if (i == 2) {
                xoff = 0;
                yoff = 0x2E;
            }
        }
        break;
    case 0xD:
        yoff = sizeof(BattleMon);

        m = &sBattleTeams[side]->party[arg0->unk_04];
        if (m->maxHp > 0) {
            s0 = (m->hp * sHpBarMaxWidth) / m->maxHp;
            if (s0 == 0 && m->hp != 0) {
                s0++;
            }
            BattleUi_SetHpBarPrimColor(m->hp, m->maxHp);
            BattleUi_DrawHpBarMeter(arg0->unk_0A + D_84186D5C, arg0->unk_0C + D_84186D58, sHpBarMaxWidth, s0);
        }
        break;
    }
}

/* mkdraft:BattleUi_DrawStatusBadgeWidget begin */
// The two-entry party pointer table. The fragment-wide declaration above types
// the symbol as one pointer, so the table entries are read through a cast.
extern s16 D_84186CFC;
extern s16 D_84186D64;
extern s32 func_80064650(u16, u8);

// One 24-byte battle-snapshot display record per side. name (0x0) and value
// (0x4) agree with struct BattleSnapshotDisplayState in the fragment 79
// snapshot file; that file stores a u16 status at 0xA, whereas this function
// passes the status byte at 0xB to func_80064650.
//@{src/fragments/79/fragment79_3A4030.c}

// BattleTeam member (0x58 bytes), reached from offset 0x18 of the party record.
// status (0x24) and hp (0x26) are the two arguments func_80064650 turns into
// an icon; the hp/status offsets match BattleMon further down this file.

// BattleTeam record: member count at 0x8, members from 0x18, as in the
// BattleTeam view declared further down this file.

// Draw the battle-snapshot readouts for one side: the stat change (case 1), the
// three resolved party-list slots (case 11), the party grid (case 12) and a
// single changed party member (case 13). state[8] gates all four cases; state[0]
// selects the case and state[1] the side.

/* Draws status condition badges (OK/FNT/SLP/PSN/BRN/FRZ/PAR) for widgets 1, 11, 12, and 13. */
void BattleUi_DrawStatusBadgeWidget(unk_3ADCA0 *state) {
    // Declaration order matters for the match: IDO assigns stack slots by live
    // range, so reordering these declarations changes where the case-12 index
    // spills (0x44 in the retail frame, 0x40 for most other orders).
    u8 side;
    u16 column_offset;
    u16 row_offset;
    u8 value;
    s32 i;
    BattleMon *pokemon;

    column_offset = 0;
    row_offset = 0;
    if (!(state->unk_08 & 1) && !(state->unk_08 & 2) && !(state->unk_08 & 0x10)) {
        side = state->unk_01;
        switch (state->unk_00) {
        case 1:
            BattleUi_DrawStatusBadge(state->unk_0A + D_84186BD8,
                          state->unk_0C + D_84186BDC,
                          func_80064650((u16)sSideDisplayStates[side].displayedHp,
                                        sSideDisplayStates[side].status));
            break;
        case 11:
            // At most three slots are listed; 0xFF ends the list early.
            for (i = 0; i != 3; i++) {
                value = BattleUi_ResolvePartySlotIndex(side, state->unk_02[0], i);
                if (value == 0xFF) break;
                pokemon = &((BattleTeam *)sBattleTeams[side])->party[(s32)value];
                BattleUi_DrawStatusBadge(state->unk_12 + D_84186CF8 + column_offset,
                              state->unk_14 + D_84186CFC,
                              func_80064650(pokemon->hp, pokemon->statusCondition));
                column_offset += 67;
            }
            break;
        case 12:
            // Three slots per row; the fourth member wraps to the next row.
            for (i = 0; i < sBattleTeams[side]->pickedCount; i++) {
                pokemon = &((BattleTeam *)sBattleTeams[side])->party[i];
                BattleUi_DrawStatusBadge(state->unk_12 + D_84186CF8 + column_offset,
                              state->unk_14 + D_84186CFC + row_offset,
                              func_80064650(pokemon->hp, pokemon->statusCondition));
                column_offset += 67;
                if (i == 2) {
                    column_offset = 0;
                    row_offset = 46;
                }
            }
            break;
        case 13:
            pokemon = &((BattleTeam *)sBattleTeams[side])->party[state->unk_04];
            BattleUi_DrawStatusBadge(state->unk_0A + D_84186D60,
                          state->unk_0C + D_84186D64,
                          func_80064650(pokemon->hp, pokemon->statusCondition));
            break;
        default:
            break;
        }
    }
}
/* mkdraft:BattleUi_DrawStatusBadgeWidget end */

extern s16 D_84186CC0, D_84186CC4;
extern s16 D_84186EB4, D_84186EB8, D_84186EBC, D_84186EC0;
/* Draws auxiliary icon pairs for widget 10 (power/accuracy labels), widget 19 (move R-hint), widget 20 (roster R-hint), and widget 21 (TIME + colon). */
void BattleUi_DrawAuxIconsWidget(void *arg0)
{
    Candidate84142B78Record *p = arg0;
    if (!(p->flags & 1)) {
        switch (p->kind) {
        case 10:
            if (!(p->flags & 2)) {
                BattleUi_DrawArchiveTexture((s16)(p->x + D_84186CC0), (s16)(p->y + D_84186CC4), 32, 8);
                BattleUi_DrawArchiveTexture((s16)(p->x + D_84186CC0), (s16)(p->y + D_84186CC4 + 11), 32, 0);
            }
            break;
        case 19:
            BattleUi_SetPrimColor(p->r, p->g, p->b, p->a);
            BattleUi_DrawHoldRHintIcon(p->x1 + p->x, p->y1 + p->y);
            BattleUi_DrawMoveHintIcon(p->x2 + p->x, p->y2 + p->y);
            break;
        case 20:
            BattleUi_SetPrimColor(p->r, p->g, p->b, p->a);
            BattleUi_DrawHoldRHintIcon(p->x1 + p->x, p->y1 + p->y);
            BattleUi_DrawRosterHintIcon(p->x2 + p->x, p->y2 + p->y);
            break;
        case 21:
            BattleUi_SetPrimColor(p->r, p->g, p->b, p->a);
            BattleUi_DrawTimerLabelIcon(p->x + D_84186EB4, p->y + D_84186EB8);
            BattleUi_DrawTimerColonIcon(p->x + D_84186EBC, p->y + D_84186EC0);
            break;
        }
    }
}

/* Draws the hand cursor at the selected NO or YES option inside widget 14 (QUIT? confirmation dialog). */
void BattleUi_DrawQuitCursorWidget(unk_3ADCA0 *arg0) {
    u8 index = (u8)arg0->unk_04;
    u8 *entry = (u8 *)arg0;
    entry += index << 2;
    if ((arg0->unk_08 & 1) == 0 && (arg0->unk_08 & 2) == 0 && arg0->unk_00 == 14) {
        BattleUi_DrawHandCursor(arg0->unk_0A + *(s16 *)(entry + 18), arg0->unk_0C + *(s16 *)(entry + 20));
    }
}

/* Draws the REPLAY indicator badge (archive 0x21, entry 2) for widget 25 when visible. */
void BattleUi_DrawReplayBadgeWidget(unk_3ADCA0 *arg0) {
    if (!(arg0->unk_08 & 1) && (arg0->unk_00 == 0x19)) {
        BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23, arg0->unk_24, arg0->unk_25);
        BattleUi_DrawArchiveTexture((s32) arg0->unk_0A, (s32) arg0->unk_0C, 0x21, 2);
    }
}

/* Draws the demo-mode Pokemon Stadium 2 logo (archive 0x139, entry 0) for widget 26. */
void BattleUi_DrawDemoLogoWidget(unk_3ADCA0 *arg0) {
    if (arg0->unk_00 == 0x1A) {
        BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23, arg0->unk_24, arg0->unk_25);
        BattleUi_DrawArchiveTexture((s32) arg0->unk_0A, (s32) arg0->unk_0C, 0x139, 0);
    }
}

/* Draws level (L + digits) and displayed HP / max HP numbers for widget 1 from BattleHud_GetSideDisplayState. */
void BattleUi_DrawActiveHpBoxNumbers(unk_3ADCA0 *arg0) {
    s32 var_s0;
    BattleSnapshotDisplayState *sp20;

    sp20 = BattleHud_GetSideDisplayState(arg0->unk_01);
    var_s0 = arg0->unk_0C + D_84186BDC;
    BattleUi_DrawDigitGlyph(arg0->unk_0A + D_84186BCC, var_s0, 11);
    BattleUi_DrawNumberLeftAligned(arg0->unk_0A + D_84186BCC + 6, var_s0, 0, sp20->level);
    var_s0 = arg0->unk_0C + D_84186BEC;
    BattleUi_DrawNumberRightAligned(arg0->unk_0A + D_84186BE0, var_s0, 0, sp20->displayedHp);
    BattleUi_DrawDigitGlyph(arg0->unk_0A + D_84186BE4, var_s0, 10);
    BattleUi_DrawNumberLeftAligned(arg0->unk_0A + D_84186BE8, var_s0, 0, sp20->maxHp);
}

extern u8 Move_GetMaxPp(u8, u8);
/* Draws current PP / max PP numbers in lime green (#96FF00) for all active moves in widget 9 (4-move overlay). */
void BattleUi_DrawMoveMenuPpNumbers(unk_3ADCA0 *arg0) {
    u8 **table;
    u8 index;
    s32 i;
    u8 color;
    u16 y;
    s16 sy;
    s16 *x1;
    s16 *x2;
    s16 *x3;
    index = arg0->unk_01;
    table = &sBattleActiveMons[index];
    i = 0; do {
        color = (*table)[i + 5];
        if (color == 0) break;
        y = arg0->unk_0C + D_84186C4C[i];
        x1 = &D_84186C64[i];
        x2 = &D_84186C6C[i];
        x3 = &D_84186C74[i];
        BattleUi_SetPrimColor(sMovePpNumberRgb[0], sMovePpNumberRgb[1], sMovePpNumberRgb[2], 0xFF);
        sy = y;
        BattleUi_DrawNumberRightAligned((s16)(arg0->unk_0A + *x1), sy, 0, (*table)[i + 9] & 0x3F);
        BattleUi_DrawDigitGlyph((s16)(arg0->unk_0A + *x2), sy, 0xA);
        BattleUi_DrawNumberLeftAligned((s16)(arg0->unk_0A + *x3), sy, 0, Move_GetMaxPp(color, (*table)[i + 9]) & 0x3F);
        BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
        i++;
    } while (i != 4);
}

/* mkdraft:BattleUi_DrawMoveDetailNumbers begin */
extern u8 Move_GetPower(u8);
extern u8 Move_GetAccuracy(u8);
extern u8 Move_GetMaxPp(u8, u8);

/* Draws PP / max PP, base power (--- if < 2), and rounded accuracy percentage for the selected move in widget 10. */
void BattleUi_DrawMoveDetailNumbers(Unk8414327C *arg0) {
    u8 move;
    u8 pp;
    u16 x;
    u16 y;
    u16 power;
    u8 index;
    index = arg0->index;
    move = sBattleActiveMons[index]->moves[arg0->unk4];
    pp = sBattleActiveMons[index]->pp[arg0->unk4];

    y = arg0->unkC + D_84186CA0;
    BattleUi_SetPrimColor(sMovePpNumberRgb[0], sMovePpNumberRgb[1], sMovePpNumberRgb[2], 0xFF);
    BattleUi_DrawNumberRightAligned(arg0->unkA + D_84186CA4, y, 0, pp & 0x3F);
    BattleUi_DrawDigitGlyph(arg0->unkA + D_84186CA8, y, 10);
    BattleUi_DrawNumberLeftAligned(arg0->unkA + D_84186CAC, y, 0, Move_GetMaxPp(move, pp) & 0x3F);
    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
    x = arg0->unkA + D_84186CB0;
    power = Move_GetPower(move);
    if (power < 2) {
        BattleUi_DrawDigitGlyph(x - 18, arg0->unkC + D_84186CB4, 12);
        BattleUi_DrawDigitGlyph(x - 12, arg0->unkC + D_84186CB4, 12);
        BattleUi_DrawDigitGlyph(x - 6, arg0->unkC + D_84186CB4, 12);
    } else {
        BattleUi_DrawNumberRightAligned(x, arg0->unkC + D_84186CB4, 0, power);
    }
    BattleUi_DrawNumberRightAligned((s16)x, y, 0, BattleUi_RoundFloatToInt((f32)Move_GetAccuracy(move) * 100.0f / 255.0f));
}
/* mkdraft:BattleUi_DrawMoveDetailNumbers end */

extern s16 D_84186CFC,D_84186D04,D_84186D08,D_84186D0C,D_84186D10,D_84186D14;
/* Draws level and HP / max HP numbers across up to 3 columns of widget 11 (<=3 or co-op roster). */
void BattlePanel_DrawPartyLevelHpColumns(unk_3ADCA0 *state) {
    s32 column;
    u16 column_offset;
    u8 side;
    s32 slot;
    BattleMon *pokemon;
    u16 y;
    column_offset = 0;
    side = state->unk_01;
    for (column = 0; column != 3; column++) {
        slot = BattleUi_ResolvePartySlotIndex(side, state->unk_02[0], column);
        if (slot == 255) break;
        pokemon = &sBattleTeams[side]->party[slot];
        y = state->unk_14 + D_84186CFC;
        BattleUi_DrawDigitGlyph(state->unk_12 + D_84186D04 + column_offset, y, 11);
        BattleUi_DrawNumberLeftAligned(state->unk_12 + D_84186D04 + column_offset + 6, y, 0, pokemon->level);
        y = state->unk_14 + D_84186D14;
        BattleUi_DrawNumberRightAligned(state->unk_12 + D_84186D08 + column_offset, y, 0, pokemon->hp);
        BattleUi_DrawDigitGlyph(state->unk_12 + D_84186D0C + column_offset, y, 10);
        BattleUi_DrawNumberLeftAligned(state->unk_12 + D_84186D10 + column_offset, y, 0, pokemon->maxHp);
        column_offset = column_offset + 67;
    }
}

extern s16 D_84186CFC,D_84186D04,D_84186D08,D_84186D0C,D_84186D10,D_84186D14;
/* Draws level and HP / max HP numbers across the 2x3 grid of widget 12 (4-6 mon roster). */
void BattlePanel_DrawPartyLevelHpGrid(unk_3ADCA0 *state)
{
  u8 side;
  u16 x;
  u16 row;
  s32 party_slot;
  BattleMon *pokemon;
  side = state->unk_01;
  x = 0;
  row = 0;
  for (party_slot = 0; party_slot < ((BattleTeam **) sBattleTeams)[side]->pickedCount; party_slot++)
  {
    u16 y;
    pokemon = &((BattleTeam **) sBattleTeams)[side]->party[party_slot];
    y = ((state->unk_14) + D_84186CFC) + row;
    BattleUi_DrawDigitGlyph(((state->unk_12) + D_84186D04) + x, y, 11);
    BattleUi_DrawNumberLeftAligned((((state->unk_12) + D_84186D04) + x) + 6, y, 0, pokemon->level);
    y = ((state->unk_14) + D_84186D14) + row;
    BattleUi_DrawNumberRightAligned(((state->unk_12) + D_84186D08) + x, y, 0, pokemon->hp);
    BattleUi_DrawDigitGlyph(((state->unk_12) + D_84186D0C) + x, y, 10);
    BattleUi_DrawNumberLeftAligned(((state->unk_12) + D_84186D10) + x, y, 0, pokemon->maxHp);
    x += 67;
    if (party_slot == 2)
    {
      x = 0;
      row = 46;
    }
  }

}

extern s16 D_84186D54,D_84186D64,D_84186D68,D_84186D6C,D_84186D70,D_84186D74,D_84186D84,D_84186D88,D_84186D8C,D_84186D90;
extern u8 Move_GetMaxPp(u8,u8);
/* Draws level, HP / max HP, and 4 moves' PP / max PP for the inspected party Pokemon in widget 13. */
void BattlePanel_DrawSelectedLevelHpAndPp(unk_3ADCA0 *state) {
    u8 side;
    u16 y;
    s32 move_slot;
    u16 row_offset;
    u8 move_id;
    u8 move_pp;
    BattleMon *pokemon;
    side = state->unk_01;
    pokemon = &((BattleTeam *)sBattleTeams[side])->party[state->unk_04];
    y = state->unk_0C + D_84186D64;
    row_offset = 0;
    BattleUi_DrawDigitGlyph(state->unk_0A + D_84186D54, y, 11);
    BattleUi_DrawNumberLeftAligned(state->unk_0A + D_84186D54 + 6, y, 0, pokemon->level);
    y = state->unk_0C + D_84186D74;
    BattleUi_DrawNumberRightAligned(state->unk_0A + D_84186D68, y, 0, pokemon->hp);
    BattleUi_DrawDigitGlyph(state->unk_0A + D_84186D6C, y, 10);
    BattleUi_DrawNumberLeftAligned(state->unk_0A + D_84186D70, y, 0, pokemon->maxHp);
    BattleUi_SetPrimColor(sMovePpNumberRgb[0],sMovePpNumberRgb[1],sMovePpNumberRgb[2],255);
    for (move_slot = 0; move_slot != 4; move_slot++) {
        if (state->unk_04 == sBattleTeams[side]->activePartyIndex) {
            move_id = sBattleActiveMons[side]->moves[move_slot];
            move_pp = sBattleActiveMons[side]->pp[move_slot];
        } else {
            move_id = pokemon->moves[move_slot];
            move_pp = pokemon->pp[move_slot];
        }
        if (move_id == 0) break;
        y = state->unk_0C + D_84186D84 + row_offset;
        BattleUi_DrawNumberRightAligned(state->unk_0A + D_84186D88, y, 0, move_pp & 63);
        BattleUi_DrawDigitGlyph(state->unk_0A + D_84186D8C, y, 10);
        BattleUi_DrawNumberLeftAligned(state->unk_0A + D_84186D90, y, 0, Move_GetMaxPp(move_id,move_pp) & 63);
        row_offset = row_offset + 23;
    }
    BattleUi_SetPrimColor(255,255,255,255);
}

/* Draws 2-digit MM and SS match timer numbers (unk_04 / 100 seconds) inside widget 21. */
void BattleUi_DrawMatchTimerNumbers(unk_3ADCA0 *arg0) {
    u16 sp26;

    sp26 = (u16)((u32)arg0->unk_04 / 100U);
    BattleUi_SetPrimColor(0xFFU, 0xFFU, 0xFFU, arg0->unk_25);
    BattleUi_DrawNumberLeftAligned(
        (s16)(arg0->unk_0A + D_84186EC4),
        (s16)(arg0->unk_0C + D_84186ECC),
        2,
        (u16)((s32)sp26 / 60) & 0xFFFF);
    BattleUi_DrawNumberLeftAligned(
        (s16)(arg0->unk_0A + D_84186EC8),
        (s16)(arg0->unk_0C + D_84186ECC),
        2,
        (u16)((s32)sp26 % 60) & 0xFFFF);
    BattleUi_SetPrimColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
}

/* Draws 2-digit per-turn countdown seconds (unk_04 / 100) inside widget 22. */
void BattleUi_DrawTurnTimerNumbers(unk_3ADCA0 *arg0) {
    u16 sp1E;

    sp1E = (u16) ((u32) arg0->unk_04 / 100U);
    BattleUi_SetPrimColor(0xFFU, 0xFFU, 0xFFU, arg0->unk_25);
    BattleUi_DrawNumberLeftAligned((s16) (arg0->unk_0A + sTurnTimerDigitsOffsetX), (s16) (arg0->unk_0C + D_84186EA0), 2, sp1E);
    BattleUi_SetPrimColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
}

/* Dispatches HUD digit-sheet numeric rendering for widgets 1, 9, 10, 11, 12, 13, 21, and 22. */
void BattleUi_DrawNumbersWidget(unk_3ADCA0 *arg0) {
    if (arg0->unk_08 & 1) {
        return;
    }
    if (arg0->unk_08 & 2) {
        return;
    }
    if (arg0->unk_08 & 0x10) {
        return;
    }
    switch (arg0->unk_00) {
        case 1:
            BattleUi_DrawActiveHpBoxNumbers(arg0);
            break;
        case 9:
            BattleUi_DrawMoveMenuPpNumbers(arg0);
            break;
        case 10:
            BattleUi_DrawMoveDetailNumbers(arg0);
            break;
        case 11:
            BattlePanel_DrawPartyLevelHpColumns(arg0);
            break;
        case 12:
            BattlePanel_DrawPartyLevelHpGrid(arg0);
            break;
        case 13:
            BattlePanel_DrawSelectedLevelHpAndPp(arg0);
            break;
        case 21:
            BattleUi_DrawMatchTimerNumbers(arg0);
            break;
        case 22:
            BattleUi_DrawTurnTimerNumbers(arg0);
            break;
    }
}

extern s32 func_80064474(u8, u16);
extern void _bcopy(const void *, void *, s32);
#ifndef VERSION_JP
/* Draws a centered 12-byte Pokemon nickname and appends the male (169) or female (190) gender glyph computed from species and DVs. */
void BattleUi_DrawNicknameWithGender(u16 arg0, u16 arg1, s32 arg2, u16 arg3, s32 arg4) {
    u8 color;
    char buf[12];

    color = func_80064474(*((u8 *)&arg2 + 3), arg3); // FAKE
    if (arg4 != 0) {
        _bcopy((void *)arg4, buf, 12);
        Font_PrintfAligned(arg0, arg1, 1, buf);
        if (color != 0) {
            Font_DrawChar(arg0 + 21, arg1 + 10, (color == 1) ? 169 : (color == 2) ? 190 : 0);
        }
    }
}
#endif

extern s32 func_80064474(u8, u16);
/* Draws a centered species name with gender glyph appended, suppressing duplicate gender symbols on Nidoran species 29 and 32. */
void BattleUi_DrawNameLabel(u16 x, u16 y, u8 kind, u16 id, char *name) {
    u8 color;
    char buf[12];
    color = func_80064474(kind, id);
    if (name != NULL) {
        if (kind == 29 || kind == 32) {
            if (HAL_Strcmp((s8 *)name, (s8 *)Text_CopySpeciesName((s32)buf, kind)) == 0) {
                Font_PrintfAligned(x, y, 1, name);
                return;
            }
        }
#ifdef VERSION_JP
        Font_PrintfAligned(x, y, 1, "%s%s", name, color == 1 ? "$" : color == 2 ? "@" : "");
#else
        Font_PrintfAligned(x, y, 1, D_8418B1C4, name, color == 1 ? 169 : color == 2 ? 190 : 0);
#endif
    }
}

/* Draws the trainer's name in widget 0, tinting it magenta (#FF64FF) when the active Pokemon has an illegal move. */
void BattleUi_DrawTrainerNameText(unk_3ADCA0 *arg0) {
    u8 sp1F[4];
    u8 temp_a0;
    BattleSnapshotDisplayState *temp_v0;

    temp_a0 = arg0->unk_01;
    sp1F[3] = temp_a0;
    temp_v0 = BattleHud_GetSideDisplayState(temp_a0);
    if (temp_v0->hasIllegalMove != 0) {
        Font_SetEnvColor(sIllegalMovesetTextRgb[0], sIllegalMovesetTextRgb[1], sIllegalMovesetTextRgb[2], 0xFF);
    } else {
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    Font_PrintfAligned(
        arg0->unk_0A + D_84186BBC,
        arg0->unk_0C + D_84186BC0,
        1,
        sBattleTeams[sp1F[3]]->trainerName);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
}

/* Draws the active Pokemon's nickname and gender glyph in widget 1 from sSideDisplayStates. */
void BattleUi_DrawActiveMonNameText(unk_3ADCA0 *arg0) {
    BattleSnapshotDisplayState *temp_v0;

    temp_v0 = BattleHud_GetSideDisplayState(arg0->unk_01);
    BattleUi_DrawNicknameWithGender((arg0->unk_0A + D_84186BBC) & 0xFFFF, (arg0->unk_0C + D_84186BC0) & 0xFFFF, temp_v0->species, temp_v0->dvs, temp_v0->name);
}

extern s32 Move_GetName(u8);

/* Draws up to 4 move names in widget 9, tinting illegal move slots magenta (#FF64FF) per illegalMoveMasks. */
void BattleUi_DrawMoveMenuNamesText(unk_3ADCA0 *arg0) {
    s32 i;
    u8 index;
    u8 move_id;
    u8 bit_byte;
    u8 bit_offset;
    BattleSnapshotDisplayState *slot;

    index = arg0->unk_01;
    slot = BattleHud_GetSideDisplayState(index);
    for (i = 0; i != 4; i++) {
        move_id = sBattleActiveMons[index]->moves[i];
        if (move_id == 0) {
            break;
        }
        bit_byte = (u8)((s32)(sBattleTeams[index]->activePartyIndex) / 2);
        bit_offset = (u8)(((s32)(sBattleTeams[index]->activePartyIndex) % 2) * 4);
        if (slot->illegalMoveMasks[bit_byte] & (1 << (bit_offset + i))) {
            Font_SetEnvColor(sIllegalMovesetTextRgb[0], sIllegalMovesetTextRgb[1], sIllegalMovesetTextRgb[2], 0xFF);
        } else {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
        Font_PrintfAligned(arg0->unk_0A + D_84186C7C[i], arg0->unk_0C + D_84186C84[i], 1, Move_GetName(move_id));
    }
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
}

extern s32 Move_GetName(u8);
extern void Font_DrawString(void *, s32, s32, s32, s32);
/* Draws the selected move's name and drop-shadowed cached description string inside widget 10. */
void BattleUi_DrawMoveDetailText(unk_3ADCA0 *arg0)
{
    u8 id;
    s32 text;
    u8 index;

    index = arg0->unk_01;
    id = sBattleActiveMons[index]->moves[arg0->unk_04];
    Font_DrawString(sBattleHudFontHandle, arg0->unk_0A + D_84186CB8, arg0->unk_0C + D_84186CBC, Move_GetName(id), 1);
    Font_SetActive(1, 0);
    text = BattleUi_GetCachedMoveDescription(id);
    Font_SetLineHeight(D_84186CD0);
    Font_SetEnvColor(20, 20, 20, 255);
    Font_DrawString(sBattleHudFontHandle, arg0->unk_0A + D_84186CC8 + 1, arg0->unk_0C + D_84186CCC + 1, text, 1);
    Font_SetEnvColor(255, 255, 255, 255);
    Font_DrawString(sBattleHudFontHandle, arg0->unk_0A + D_84186CC8, arg0->unk_0C + D_84186CCC, text, 1);
    Font_SetActive(2, -1);
}

/* Draws up to 3 party Pokemon nicknames with gender glyphs across widget 11's columns. */
void BattleUi_DrawNameRow(unk_3ADCA0 *row) {
    s32 i;
    u16 x;
    u8 kind;
    s32 slot;
    BattleMon *mon;
    x = 0;
    kind = row->unk_01;
    for (i = 0; i < 3; i++) {
        slot = BattleUi_ResolvePartySlotIndex(kind, row->unk_02[0], i);
        if (slot == 0xFF) break;
        mon = &sBattleTeams[kind]->party[slot];
        BattleUi_DrawNicknameWithGender(row->unk_12 + D_84186D18 + x, row->unk_14 + D_84186D1C, mon->species, mon->dvs, (s32)mon->nickname);
        x += 67;
    }
}

/* mkdraft:BattleUi_DrawFullRosterNamesText begin */

/* Draws up to 6 party Pokemon nicknames with gender glyphs in widget 12's 2x3 grid. */
void BattleUi_DrawFullRosterNamesText(unk_3ADCA0 *arg0) {
    s32 var_s2;
    u16 var_s3;
    s32 var_s4;
    BattleTeam *var_v1;
    BattleTeam **var_t0;

    var_s3 = 0;
    var_s4 = 0;
    // karodo: empty if on the arg0 byte re-walks uopt's GPR pool -- the extra dead
    // value web (lbu arg0+1) is colored ahead of the table-base computation, so the
    // entry webs land on v0/t6/t7 and the loop-body webs shift one slot (ring
    // rotation). 135 -> 0, no code emitted (condition CSEs into the real load).
    if (arg0->unk_01 == 0) {
    }
    var_t0 = &sBattleTeams[arg0->unk_01];
    var_v1 = *var_t0;
    for (var_s2 = 0; var_s2 < (s32) var_v1->pickedCount; var_s2++) {
        BattleUi_DrawNicknameWithGender((arg0->unk_12 + D_84186D18 + var_s3) & 0xFFFF, (arg0->unk_14 + D_84186D1C + var_s4) & 0xFFFF, var_v1->party[var_s2].species, var_v1->party[var_s2].dvs, (s32)var_v1->party[var_s2].nickname);
        var_s3 = (var_s3 + 0x43) & 0xFFFF;
        if (var_s2 == 2) {
            var_s3 = 0;
            var_s4 = 0x2E;
        }
        var_v1 = *var_t0;
    }
}
/* mkdraft:BattleUi_DrawFullRosterNamesText end */

/* mkdraft:BattleUi_DrawMonDetailText begin */
extern void Font_DrawString(void *, s32, s32, s32, s32);
extern s32 Move_GetName(u8);

// Draws the selected party Pokemon panel: the text blob at pokemon+0x34, one
// row per move slot, then the name label and image at +1,+1 in dark gray and
// again at the origin in white. Move ids come from sBattleActiveMons when the selected
// slot is the active battler, and from the party record otherwise.

/* Draws nickname, 4 move names, drop-shadowed species name with gender, and held item name inside widget 13. */
void BattleUi_DrawMonDetailText(unk_3ADCA0 *state) {
    u8 side;
    u16 row;
    s32 i;
    u8 move;
    u8 name;
    s32 *image;
    BattleMon *pokemon;

    side = state->unk_01;
    pokemon = &((BattleTeam *)sBattleTeams[side])->party[state->unk_04];
    row = 0;
    Font_PrintfAligned(state->unk_0A + D_84186D98, state->unk_0C + D_84186D9C, 1, pokemon->nickname);
    for (i = 0; i != 4; i++) {
        if (state->unk_04 == sBattleTeams[side]->activePartyIndex) {
            move = sBattleActiveMons[side]->moves[i];
        } else {
            move = pokemon->moves[i];
        }
        Font_DrawString(sBattleHudFontHandle, state->unk_0A + D_84186DA8, state->unk_0C + D_84186DAC + row, Move_GetName(move), 1);
        row = row + 23;
    }
    Font_SetActive(1, 0);
    if (state->unk_04 == sBattleTeams[side]->activePartyIndex) {
        name = sBattleActiveMons[side]->species;
    } else {
        name = pokemon->species;
    }
    image = Item_GetName(pokemon->heldItem);
    Font_SetEnvColor(20, 20, 20, 255);
    BattleUi_DrawNameLabel((state->unk_0A + D_84186DA0 + 1) & 0xFFFF,
                           (state->unk_0C + D_84186DA4 + 1) & 0xFFFF,
                           pokemon->species, pokemon->dvs, (char *)Pokemon_GetSpeciesName(name));
    Font_PrintfAligned(state->unk_0A + D_84186DB0 + 1, state->unk_0C + D_84186DB4 + 1, 1, (void *)image);
    Font_SetEnvColor(255, 255, 255, 255);
    BattleUi_DrawNameLabel((state->unk_0A + D_84186DA0) & 0xFFFF,
                           (state->unk_0C + D_84186DA4) & 0xFFFF,
                           pokemon->species, pokemon->dvs, (char *)Pokemon_GetSpeciesName(name));
    Font_PrintfAligned(state->unk_0A + D_84186DB0, state->unk_0C + D_84186DB4, 1, (void *)image);
    Font_SetActive(2, -1);
}
/* mkdraft:BattleUi_DrawMonDetailText end */

extern void Font_DrawString(void *, s32, s32, s32, s32);
/* Draws the QUIT? confirmation prompt (bank 0x10, entry 7) and NO/YES option labels (entries 5-6) inside widget 14. */
void BattleUi_DrawQuitDialogText(struct R { u8 pad[10]; s16 x; s16 y; } *arg0) {
    s32 image;
    image = Text_GetString(0x10, 7);
    Font_PrintfAligned(arg0->x + D_84186DF0, arg0->y + D_84186DF4, 1, (void *)image);
    image = Text_GetString(0x10, 5);
    Font_DrawString(sBattleHudFontHandle, arg0->x + sQuitOptionOffsetsX[0], arg0->y + D_84186DF8, image, 1);
    image = Text_GetString(0x10, 6);
    Font_DrawString(sBattleHudFontHandle, (s32)sQuitYesOptionOffsetX + arg0->x, arg0->y + D_84186DF8, image, 1);
}

/* Formats and draws the active choice error string (bank 0x10 via sChoiceErrorTextIds) with the active Pokemon's nickname inside widget 15. */
void BattleUi_DrawChoiceErrorText(unk_3ADCA0 *arg0) {
    u8 index;
    u8 sp20[0x28];

    index = arg0->unk_01;
    func_8004C54C(0x1A, (u8 *) sBattleActivePartyMons[index]->nickname);
    Text_FormatString(
        sp20 + 4,
        0x28,
        0x10,
        sChoiceErrorTextIds[arg0->unk_04]);
    Font_PrintfAligned(
        arg0->unk_0A + D_84186DF0,
        arg0->unk_0C + D_84186DFC,
        1,
        sp20 + 4);
}

/* mkdraft:BattleUi_DrawBattleText begin */
extern s16 D_84186E10, D_84186E14;

/* Draws up to 3 lines of the active BattleSnapshotText narration block inside widget 16. */
void BattleUi_DrawBattleText(unk_3ADCA0 *arg0) {
    BattleSnapshotText *pool;
    u32 acc;
    s32 cnt;
    s32 i;
    s32 ret;

    i = 0;
    acc = 0;
    cnt = 0;
    pool = BattleSnapshot_GetActiveTextBlock();
    Font_SetLineHeight(sMessageBoxLineHeight);
    for (; i < pool->entryCount; acc += ret, i++) {
        ret = Text_CountLines(pool->lines[i]);
        cnt += ret;
        if (cnt < 4) {
            Font_Printf(arg0->unk_0A + D_84186E10,
                          arg0->unk_0C + D_84186E14 + acc * sMessageBoxLineHeight,
                          (s32 *)pool->lines[i]);
        }
    }
}
/* mkdraft:BattleUi_DrawBattleText end */

extern s16 D_84186E10, D_84186E14;
/* Draws the active BattleSnapshotDialogue text string inside widget 17. */
void BattleUi_DrawTrainerDialogueText(unk_3ADCA0 *arg0) {
    struct S {
        BattleSnapshotDialogue *resource;
        s32 pad;
    } local;

    local.resource = BattleSnapshot_GetActiveDialogue();
    Font_SetLineHeight(sMessageBoxLineHeight);
    Font_Printf(arg0->unk_0A + D_84186E10, arg0->unk_0C + D_84186E14, local.resource->text);
}

#ifndef VERSION_JP
/* Scrolls and wraps the demo-mode no-controller notice (bank 0x16, entry 0) horizontally across widget 27. */
void BattleUi_DrawDemoNoControllerMarquee(unk_3ADCA0 *arg0) {
    s32 resource = Text_GetString(0x16, 0);
    arg0->unk_0A = arg0->unk_0A - 1;
    if (arg0->unk_0A < -(s32)sDemoMarqueeWrapWidth) {
        arg0->unk_0A = 0;
    }
    Font_Printf(arg0->unk_0A, arg0->unk_0C, (s32 *)resource);
    Font_Printf(arg0->unk_0A + sDemoMarqueeWrapWidth, arg0->unk_0C, (s32 *)resource);
}
#endif

/* mkdraft:BattleUi_DrawTextWidget begin */

/* Dispatches text rendering for HUD widgets 0, 1, 4-17, and 27 when visible and not faded or static-masked. */
void BattleUi_DrawTextWidget(unk_3ADCA0 *arg0) {
    u8 flags;

    flags = arg0->unk_08;
    if ((flags & 1) == 0 && (flags & 2) == 0 && (flags & 0x10) == 0) {
        switch (arg0->unk_00) {
        case 0:
            BattleUi_DrawTrainerNameText(arg0);
            break;
        case 1:
            BattleUi_DrawActiveMonNameText(arg0);
            break;
        case 4:
            Font_Printf(arg0->unk_0A + D_84186C20,
                          arg0->unk_0C + D_84186C28,
                          Text_GetString(0x10, 0));
            break;
        case 5:
            Font_Printf(arg0->unk_0A + D_84186C20,
                          arg0->unk_0C + D_84186C28,
                          Text_GetString(0x10, 4));
            break;
        case 6:
            Font_Printf(arg0->unk_0A + D_84186C20,
                          arg0->unk_0C + D_84186C28,
                          Text_GetString(0x10, 3));
            break;
        case 7:
            Font_Printf(arg0->unk_0A + D_84186C24,
                          arg0->unk_0C + D_84186C28,
                          Text_GetString(0x10, 1));
            break;
        case 8:
            Font_Printf(arg0->unk_0A + D_84186C24,
                          arg0->unk_0C + D_84186C28,
                          Text_GetString(0x10, 2));
            break;
        case 9:
            BattleUi_DrawMoveMenuNamesText(arg0);
            break;
        case 10:
            BattleUi_DrawMoveDetailText(arg0);
            break;
        case 11:
            BattleUi_DrawNameRow(arg0);
            break;
        case 12:
            BattleUi_DrawFullRosterNamesText(arg0);
            break;
        case 13:
            BattleUi_DrawMonDetailText(arg0);
            break;
        case 14:
            BattleUi_DrawQuitDialogText(arg0);
            break;
        case 15:
            BattleUi_DrawChoiceErrorText(arg0);
            break;
        case 16:
            BattleUi_DrawBattleText(arg0);
            break;
        case 17:
            BattleUi_DrawTrainerDialogueText(arg0);
            break;
#ifndef VERSION_JP
        case 27:
            BattleUi_DrawDemoNoControllerMarquee(arg0);
            break;
#endif
        }
    }
}
/* mkdraft:BattleUi_DrawTextWidget end */

extern s16 D_84186D20, D_84186D24, D_84186D28;
/* Draws the two shadowed 1px vertical column dividers inside widget 11 (<=3 or co-op roster). */
void BattlePanel_DrawVerticalBorders(unk_3ADCA0 *state) {
    u16 x;
    u16 y;
    x = state->unk_12 + D_84186D20;
    y = state->unk_14 + D_84186D24;
    BattleUi_SetFillColor(0, 0, 0, 1);
    gDPFillRectangle(D_800D0510++, x, y, x, y + D_84186D28 - 1);
    gDPFillRectangle(D_800D0510++, x + 67, y, x + 67, y + D_84186D28 - 1);
    BattleUi_SetFillColor(state->unk_22, state->unk_23, state->unk_24, 1);
    x++;
    gDPFillRectangle(D_800D0510++, x, y, x, y + D_84186D28 - 1);
    gDPFillRectangle(D_800D0510++, x + 67, y, x + 67, y + D_84186D28 - 1);
}

extern s16 D_84186D20, D_84186D24, D_84186D2C, D_84186D30, D_84186D34, D_84186D38;
/* Draws the shadowed 1px vertical column and horizontal row dividers inside widget 12 (4-6 mon roster). */
void BattlePanel_DrawColumnAndRowBorders(unk_3ADCA0 *state) {
    u16 x;
    u16 horizontal_x;
    u16 y;
    u16 horizontal_y;

    x = state->unk_12 + D_84186D20;
    y = state->unk_14 + D_84186D24;
    horizontal_x = state->unk_12 + D_84186D30;
    horizontal_y = state->unk_14 + D_84186D34;
    BattleUi_SetFillColor(0, 0, 0, 1);
    gDPFillRectangle(D_800D0510++, x, y, x, y + D_84186D2C - 1);
    gDPFillRectangle(D_800D0510++, x + 67, y, x + 67, y + D_84186D2C - 1);
    gDPFillRectangle(D_800D0510++, horizontal_x, horizontal_y, horizontal_x + D_84186D38 - 1, horizontal_y);
    BattleUi_SetFillColor(state->unk_22, state->unk_23, state->unk_24, 1);
    x++;
    horizontal_y++;
    gDPFillRectangle(D_800D0510++, x, y, x, y + D_84186D2C - 1);
    gDPFillRectangle(D_800D0510++, x + 67, y, x + 67, y + D_84186D2C - 1);
    gDPFillRectangle(D_800D0510++, horizontal_x, horizontal_y, horizontal_x + D_84186D38 - 1, horizontal_y);
}

extern s16 D_84186DB8, D_84186DBC, D_84186DC0, D_84186DC4, D_84186DC8, D_84186DCC, D_84186DD0, D_84186DD4;
/* Draws the shadowed vertical and 3 horizontal divider lines inside widget 13 (party Pokemon detail card). */
void BattlePanel_DrawGridBorders(unk_3ADCA0 *state) {
    enum { VERTICAL_Y, FIRST_ROW_Y, SECOND_ROW_Y, THIRD_ROW_Y, VERTICAL_X, HORIZONTAL_X };
    u16 coordinates[6];
    coordinates[VERTICAL_X] = state->unk_0A + D_84186DB8;
    coordinates[VERTICAL_Y] = state->unk_0C + D_84186DBC;
    coordinates[HORIZONTAL_X] = state->unk_0A + D_84186DC4;
    coordinates[FIRST_ROW_Y] = state->unk_0C + D_84186DC8;
    coordinates[SECOND_ROW_Y] = state->unk_0C + D_84186DCC;
    coordinates[THIRD_ROW_Y] = state->unk_0C + D_84186DD0;
    BattleUi_SetFillColor(0, 0, 0, 1);
    gDPFillRectangle(D_800D0510++, coordinates[VERTICAL_X], coordinates[VERTICAL_Y],
                     coordinates[VERTICAL_X], coordinates[VERTICAL_Y] + D_84186DC0 - 1);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[FIRST_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[FIRST_ROW_Y]);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[SECOND_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[SECOND_ROW_Y]);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[THIRD_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[THIRD_ROW_Y]);
    BattleUi_SetFillColor(state->unk_22, state->unk_23, state->unk_24, 1);
    coordinates[VERTICAL_X]++;
    coordinates[FIRST_ROW_Y]++;
    coordinates[SECOND_ROW_Y]++;
    coordinates[THIRD_ROW_Y]++;
    gDPFillRectangle(D_800D0510++, coordinates[VERTICAL_X], coordinates[VERTICAL_Y],
                     coordinates[VERTICAL_X], coordinates[VERTICAL_Y] + D_84186DC0 - 1);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[FIRST_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[FIRST_ROW_Y]);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[SECOND_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[SECOND_ROW_Y]);
    gDPFillRectangle(D_800D0510++, coordinates[HORIZONTAL_X], coordinates[THIRD_ROW_Y],
                     coordinates[HORIZONTAL_X] + D_84186DD4 - 1, coordinates[THIRD_ROW_Y]);
}

/* Dispatches 1px interior divider line drawing for widgets 11, 12, and 13 under fill mode D_80094DE0. */
void BattleUi_DrawPanelDividersWidget(unk_3ADCA0 *arg0) {
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = arg0->unk_08;
    if (!(temp_v0 & 1) && !(temp_v0 & 2)) {
        temp_v0_2 = arg0->unk_00;
        switch (temp_v0_2) {                        /* irregular */
        case 11:
            BattlePanel_DrawVerticalBorders(arg0);
            return;
        case 12:
            BattlePanel_DrawColumnAndRowBorders(arg0);
            return;
        case 13:
            BattlePanel_DrawGridBorders(arg0);
            break;
        }
    }
}

/* Sets prim color and draws widget 18's trainer dialogue portrait when visible. */
void BattleUi_DrawTrainerPortraitWidget(unk_3ADCA0 *arg0) {
    if (!(arg0->unk_08 & 1) && (arg0->unk_00 == 0x12)) {
        BattleUi_SetPrimColor(arg0->unk_22, arg0->unk_23, arg0->unk_24, arg0->unk_25);
        BattleUi_DrawTrainerPortrait(arg0->unk_0A, arg0->unk_0C, arg0->unk_0E, arg0->unk_10);
    }
}

void BattleUi_DrawWindowFrameClearRects(arg0) void *arg0;
{
    Gfx *temp_v1;
    Gfx *temp_v2;
    Gfx *temp_v3;
    struct {
        s16 pad0[5];
        s16 x;
        s16 y;
        s16 w;
        s16 h;
    } *state;
    state = arg0;
    temp_v1 = D_800D0510++;
    temp_v1->words.w0 = ((((state->x + state->w) & 0x3FF) << 14) | 0xF6000000) | ((state->y & 0x3FF) << 2);
    temp_v1->words.w1 = (((state->x - 2) & 0x3FF) << 14) | (((state->y - 1) & 0x3FF) << 2);
    temp_v2 = D_800D0510++;
    temp_v2->words.w0 = ((((state->x) & 0x3FF) << 14) | 0xF6000000) | (((state->y + state->h) & 0x3FF) << 2);
    temp_v2->words.w1 = (((state->x - 2) & 0x3FF) << 14) | (((state->y - 1) & 0x3FF) << 2);
    temp_v3 = D_800D0510++;
    temp_v3->words.w0 =
        ((((state->x + state->w) & 0x3FF) << 14) | 0xF6000000) | (((state->y + state->h + 4) & 0x3FF) << 2);
    temp_v3->words.w1 = (((state->x - 2) & 0x3FF) << 14) | (((state->y + state->h + 2) & 0x3FF) << 2);
    temp_v1 = D_800D0510++;
    temp_v1->words.w0 =
        ((((state->x + state->w + 4) & 0x3FF) << 14) | 0xF6000000) | (((state->y + state->h + 4) & 0x3FF) << 2);
    temp_v1->words.w1 = (((state->x + state->w) & 0x3FF) << 14) | (((state->y - 1) & 0x3FF) << 2);
}

void BattleUi_DrawButtonEdgeClearRects(arg0) void *arg0;
{
    struct {
        s16 pad[5];
        s16 x;
        s16 y;
    } *state = arg0;
    gDPFillRectangle(D_800D0510++, state->x - 1, state->y - 1, state->x + 0x40, state->y);
    gDPFillRectangle(D_800D0510++, state->x - 1, state->y + 0xE, state->x + 0x40, state->y + 0x10);
}

void BattleUi_DrawMoveMenuClearRect(arg0) void *arg0;
{
    Gfx *temp_v1;
    struct {
        s16 pad0[5];
        s16 x;
        s16 y;
    } *state;
    state = arg0;
    temp_v1 = D_800D0510++;
    temp_v1->words.w0 = ((((state->x + 0xDC) & 0x3FF) << 14) | 0xF6000000) | (((state->y + 0x3C) & 0x3FF) << 2);
    temp_v1->words.w1 = (((state->x - 0x14) & 0x3FF) << 14) | (((state->y - 0xA) & 0x3FF) << 2);
}

/* Empty stub function. */
void func_84145B24(void) {
}

/* Dispatches edge/coverage fill rectangles for visible widgets (0-2, 4-18) before panel dividers. */
void BattleUi_DrawWidgetClearRects(unk_3ADCA0 *arg0) {
    if (arg0->unk_08 & 1) return;
    switch (arg0->unk_00) {
    case 0:
    case 1:
    case 2:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        BattleUi_DrawWindowFrameClearRects();
        break;
    case 9:
        BattleUi_DrawMoveMenuClearRect();
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        BattleUi_DrawButtonEdgeClearRects();
        break;
    }
}

/* mkdraft:BattleHud_Render begin */

/* Top-level per-frame HUD render pass drawing screen wipe, demo overlay when demo mode is active, or all 52 battle HUD widgets across batched RDP passes. */
void BattleHud_Render(u8 arg0) {
    s32 i;

    BattleUi_DrawScreenWipeWidget(sScreenWipeWidget);
    if (arg0) {
        gSPDisplayList(D_800D0510++, D_84186A60);
        BattleUi_DrawDemoLogoWidget(sDemoLogoWidget);
#ifndef VERSION_JP
        Font_ResetDrawState();
        Font_SetActive(2, -1);
        BattleUi_DrawTextWidget(sDemoMarqueeWidget);
        Font_EndDraw();
#endif
        return;
    }
    gSPDisplayList(D_800D0510++, sBattleHudOpaDecalDL);
    BattleUi_DrawPortraitWidget(sSide0PortraitWidget);
    BattleUi_DrawPortraitWidget(sSide1PortraitWidget);
    gSPDisplayList(D_800D0510++, sBattleHudFaintedNoiseDL);
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawFaintedStaticWidget(&sBattleHudWidgets[i]);
    }
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_LoadPanelBgTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawPanelBgWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_LoadBorderTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawBorderWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_LoadCommandButtonTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawCommandButtonWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_LoadMoveButtonTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawMoveButtonsWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawTypeBadgesWidget(&sBattleHudWidgets[i]);
    }
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawButtonIconsWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_LoadHpBarTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawHpBarWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_LoadHpLabelTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawHpLabelWidget(&sBattleHudWidgets[i]);
    }
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawStatusBadgeWidget(&sBattleHudWidgets[i]);
    }
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawAuxIconsWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
    BattleUi_LoadHandCursorTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawQuitCursorWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_DrawReplayBadgeWidget(sReplayBadgeWidget);
    BattleUi_LoadDigitSheetTexture();
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawNumbersWidget(&sBattleHudWidgets[i]);
    }
    BattleUi_SetFillColor(0, 0, 0, 0);
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawWidgetClearRects(&sBattleHudWidgets[i]);
    }
    gSPDisplayList(D_800D0510++, D_80094DE0);
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawPanelDividersWidget(&sBattleHudWidgets[i]);
    }
    gSPDisplayList(D_800D0510++, D_84186A60);
    BattleUi_DrawPokeBallRowWidget(sSide0PokeBallRowWidget);
    BattleUi_DrawPokeBallRowWidget(sSide1PokeBallRowWidget);
    BattleUi_DrawTrainerPortraitWidget(sTrainerPortraitWidget);
    Font_ResetDrawState();
    Font_SetActive(2, -1);
    for (i = 0; i < US_JP(52, 51); i++) {
        BattleUi_DrawTextWidget(&sBattleHudWidgets[i]);
    }
    Font_EndDraw();
}
/* mkdraft:BattleHud_Render end */

/* Phase-6 end-of-battle overlay render pass drawing screen wipe (widget 23), replay badge (25), and END BATTLE banner (24). */
void BattleHud_RenderEndOverlay(void) {
    BattleUi_DrawScreenWipeWidget(sScreenWipeWidget);
    gSPDisplayList(D_800D0510++, sBattleHudXluModulateDL);
    BattleUi_DrawReplayBadgeWidget(sReplayBadgeWidget);
    BattleUi_DrawEndBannerWidget(sEndBannerWidget);
}

/* mkdraft:BattleUi_GetWidget begin */

/* Returns a pointer to the 0x28-byte widget descriptor in sBattleHudWidgets for (widgetKind, side, subIndex), or NULL if unlisted. */
u8 *BattleUi_GetWidget(u8 arg0, u8 arg1, u8 arg2) {
    u8 *result = NULL;

    // Selects a table from the shared blob at sBattleHudWidgets: area arg0, slot arg1,
    // and for case 11 a record selected by arg2. Cases 0 and 1 stride by 5 and 3
    // records (0xC8 and 0x78 bytes), the other blob cases by one 0x28-byte record;
    // cases 16-29 return fixed tables outside the blob. Unlisted areas return NULL.
    switch (arg0) {
    case 0:
        result = &sBattleHudWidgets[arg1 * 5];
        break;
    case 1:
        result = &sBattleHudWidgets[arg1 * 3 + 1];
        break;
    case 2: result = &sBattleHudWidgets[arg1 + 2]; break;
    case 3: result = &sBattleHudWidgets[arg1 + 6]; break;
    case 4: result = &sBattleHudWidgets[arg1 + 8]; break;
    case 5: result = &sBattleHudWidgets[arg1 + 10]; break;
    case 6: result = &sBattleHudWidgets[arg1 + 12]; break;
    case 7: result = &sBattleHudWidgets[arg1 + 14]; break;
    case 8: result = &sBattleHudWidgets[arg1 + 16]; break;
    case 9: result = &sBattleHudWidgets[arg1 + 18]; break;
    case 10: result = &sBattleHudWidgets[arg1 + 20]; break;
    case 11:
        result = &sBattleHudWidgets[arg1 + arg2 * 2 + 22];
        break;
    case 12: result = &sBattleHudWidgets[arg1 + 26]; break;
    case 13: result = &sBattleHudWidgets[arg1 + 28]; break;
    case 14: result = &sBattleHudWidgets[arg1 + 30]; break;
    case 15: result = &sBattleHudWidgets[arg1 + 32]; break;
    case 16: result = sBattleTextBoxWidget; break;
    case 17: result = D_84186700; break;
    case 18: result = sTrainerPortraitWidget; break;
    case 19: result = &sBattleHudWidgets[arg1 + 37]; break;
    case 20: result = &sBattleHudWidgets[arg1 + 39]; break;
    case 21: result = D_841867F0; break;
    case 22: result = &sBattleHudWidgets[arg1 + 42]; break;
    case 23: result = sScreenWipeWidget; break;
    case 24: result = sEndBannerWidget; break;
    case 25: result = sReplayBadgeWidget; break;
#ifndef VERSION_JP
    case 27: result = sDemoMarqueeWidget; break;
#endif
    case US_JP(29, 28): result = D_84186930; break;
    case US_JP(28, 27): result = &sBattleHudWidgets[arg1 + US_JP(50, 49)]; break;
    }
    return result;
}
/* mkdraft:BattleUi_GetWidget end */

/* Sets default screen rect (23/230, 17/207, 69x18) for widget 0 (trainer nameplate). */
void BattleUi_InitNameplateLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sSideBoxBaseX[index];
    arg0->unk_0C = sNameplateBaseY[index];
    arg0->unk_0E = D_84186BB4;
    arg0->unk_10 = D_84186BB8;
}

/* Sets selection-mode screen rect (23/230, 32/162, 69x48) for widget 1 (active Pokemon HP box). */
void BattleUi_InitHpBoxLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sSideBoxBaseX[index];
    arg0->unk_0C = D_84186BC4[index];
    arg0->unk_0E = D_84186BB4;
    arg0->unk_10 = D_84186BC8;
}

/* Sets default screen rect (23/261, 77/127, 38x38) for widget 2 (3D Pokemon portrait frame). */
void BattleUi_InitPortraitLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sPortraitBaseX[index];
    arg0->unk_0C = D_84186BA4[index];
    arg0->unk_0E = D_84186BA8;
    arg0->unk_10 = D_84186BA8;
}

/* Sets default screen origin (23/256, 115/119) for widget 3 (party Poke Ball indicator row). */
void BattleUi_InitPokeBallRowLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sPokeBallRowBaseX[index];
    arg0->unk_0C = D_84186BF8[index];
}

/* Sets default screen origin (x, y) for command pill widgets 4-8 by column slot (0-2) and side. */
void BattleUi_InitCommandButtonLayout(unk_3ADCA0 *arg0, u8 arg1) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sCommandButtonBaseX[arg1][index];
    arg0->unk_0C = sCommandButtonBaseY[index];
}

/* Sets default screen origin (106/36, 17/167) and 4 move-pill relative offsets for widget 9 (4-move overlay). */
void BattleUi_InitMoveMenuLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sMoveMenuBaseX[index];
    arg0->unk_0C = D_84186C30[index];
    arg0->unk_12 = sMoveMenuPillOffsetX;
    arg0->unk_14 = D_84186C3C;
    arg0->unk_16 = D_84186C36;
    arg0->unk_18 = D_84186C3E;
    arg0->unk_1A = D_84186C38;
    arg0->unk_1C = D_84186C40;
    arg0->unk_1E = D_84186C3A;
    arg0->unk_20 = D_84186C42;
}

/* Sets default screen rect (94/53, 17/159, 175x66) for widget 10 (move detail popup). */
void BattleUi_InitMoveDetailLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sMoveDetailBaseX[index];
    arg0->unk_0C = D_84186C90[index];
    arg0->unk_0E = D_84186C94;
    arg0->unk_10 = D_84186C98;
}

/* Sets default screen rect (207x52) and anchor coordinates for widget 11 (<=3 or co-op roster), adjusting Y for 1v1 side 1 vs 2v2 co-op. */
void BattleUi_InitSmallRosterLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    u8 subindex = arg0->unk_02[0];
    arg0->unk_0A = sRosterPanelBaseX[index];
    if (index == 1 && subindex == 0 && sBattleTeams[index]->trainerType == 1) {
        arg0->unk_0C = D_84186CDE;
    } else {
        arg0->unk_0C = D_84186CD8[index * 2 + subindex];
    }
    arg0->unk_12 = arg0->unk_0A;
    arg0->unk_14 = arg0->unk_0C;
    arg0->unk_0E = D_84186CE4;
    arg0->unk_10 = D_84186CE8;
}

/* Sets default screen rect (92/23, 17/127, 207x98) and anchor coordinates for widget 12 (4-6 mon roster grid). */
void BattleUi_InitFullRosterLayout(unk_3ADCA0 *arg0) {
    s32 index;

    index = arg0->unk_01;
    arg0->unk_0A = sRosterPanelBaseX[index];
    arg0->unk_0C = D_84186CE0[index];
    arg0->unk_0E = D_84186CE4;
    arg0->unk_10 = D_84186CEC;
    arg0->unk_12 = arg0->unk_0A;
    arg0->unk_14 = arg0->unk_0C;
}

/* Sets default screen rect (94/67, 17/125, 161x100) for widget 13 (party Pokemon detail card). */
void BattleUi_InitMonDetailLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sMonDetailBaseX[index];
    arg0->unk_0C = D_84186D40[index];
    arg0->unk_0E = D_84186D44;
    arg0->unk_10 = D_84186D48;
}

/* Sets default screen rect (92/26, 17/175, 204x50) and NO/YES cursor positions for widgets 14 (QUIT?) and 15 (choice error). */
void BattleUi_InitDialogLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sDialogPanelBaseX[index];
    arg0->unk_0C = D_84186DDC[index];
    arg0->unk_0E = sDialogPanelWidth;
    arg0->unk_10 = D_84186DE4;
    arg0->unk_12 = sQuitOptionOffsetsX[0] - sQuitCursorWidth;
    arg0->unk_14 = D_84186DF8;
    arg0->unk_16 = sQuitOptionOffsetsX[1] - sQuitCursorWidth;
    arg0->unk_18 = D_84186DF8;
}

/* Sets default screen rect (32, 172, 258x50) for widgets 16 (battle text box) and 17 (trainer dialogue box). */
void BattleUi_InitMessageBoxLayout(unk_3ADCA0 *arg0) {
    arg0->unk_0A = sMessageBoxBaseX;
    arg0->unk_0C = D_84186E04;
    arg0->unk_0E = D_84186E08;
    arg0->unk_10 = D_84186E0C;
}

/* Sets default screen rect (94/180, 69/162, 48x11) and icon offsets for widget 19 (move menu R-button hint box). */
void BattleUi_InitMoveHintLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sMoveHintBaseX[index];
    arg0->unk_0C = D_84186E30[index];
    arg0->unk_0E = D_84186E34;
    arg0->unk_10 = D_84186E38;
    arg0->unk_12 = D_84186E3C;
    arg0->unk_14 = D_84186E40[index];
    arg0->unk_16 = D_84186E44;
    arg0->unk_18 = D_84186E48[index];
}

/* Sets default screen rect and icon offsets for widget 20 (roster R-button hint box), adapting to 1v1 (<=3 vs 4-6) or 2v2 co-op. */
void BattleUi_InitRosterHintLayout(unk_3ADCA0 *arg0) {
    u8 temp_v0;
    BattleTeam **temp_v1;
    s32 temp_a1;
    s32 temp_a1_2;

    temp_v0 = arg0->unk_01;
    temp_v1 = &sBattleTeams[temp_v0];
    temp_a1 = temp_v0 * 2;
    if ((*temp_v1)->trainerType == 1) {
        temp_a1_2 = temp_v0 * 2;
        arg0->unk_0A = sRosterHint1v1BaseX[temp_v0];
        if ((*temp_v1)->pickedCount < 4) {
            arg0->unk_0C = D_84186E50[temp_v0];
        } else {
            arg0->unk_0C = D_84186E54[temp_v0];
        }
        arg0->unk_0E = D_84186E60;
        arg0->unk_10 = D_84186E38;
        arg0->unk_12 = D_84186E6C;
        arg0->unk_14 = D_84186E70[temp_v0];
        arg0->unk_16 = D_84186E74;
        arg0->unk_18 = D_84186E78[temp_v0];
        return;
    }
    arg0->unk_0A = sRosterHintCoopBaseX[temp_v0];
    arg0->unk_0C = D_84186E5C[temp_v0];
    arg0->unk_0E = D_84186E64;
    arg0->unk_10 = D_84186E68;
    arg0->unk_12 = D_84186E7C;
    arg0->unk_14 = D_84186E80;
    arg0->unk_16 = D_84186E84;
    arg0->unk_18 = D_84186E88;
}

/* Sets default screen rect (61/230, 81/152, 31x9) for widget 22 (per-turn countdown timer). */
void BattleUi_InitTurnTimerLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sTurnTimerBaseX[index];
    arg0->unk_0C = D_84186E90[index];
    arg0->unk_0E = D_84186E94;
    arg0->unk_10 = D_84186E98;
}

/* Sets default screen rect (264, 96, 35x17) for widget 21 (total match timer). */
void BattleUi_InitMatchTimerLayout(unk_3ADCA0 *arg0) {
    arg0->unk_0A = sMatchTimerBaseX;
    arg0->unk_0C = D_84186EA8;
    arg0->unk_0E = D_84186EAC;
    arg0->unk_10 = D_84186EB0;
}

/* Sets default screen rect (42/230, 124, 48x48) for widget 18 (trainer dialogue portrait). */
void BattleUi_InitTrainerPortraitLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sTrainerPortraitBaseX[index];
    arg0->unk_0C = D_84186E20;
    arg0->unk_0E = D_84186E24;
    arg0->unk_10 = D_84186E28;
}

/* Sets default screen rect (91/21, 17/125, 210x100) for unused side-colored backdrop widget 28. */
void BattleUi_InitAuxBackdropLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sAuxBackdropBaseX[index];
    arg0->unk_0C = D_84186EF4[index];
    arg0->unk_0E = D_84186EF8;
    arg0->unk_10 = D_84186EFC;
}

extern u16 sReplayBadgeBaseX, D_84186EDC;

/* Sets default screen origin (24, 196) for widget 25 (REPLAY indicator badge). */
void BattleUi_InitReplayBadgeLayout(unk_3ADCA0 *arg0) {
    arg0->unk_0A = sReplayBadgeBaseX;
    arg0->unk_0C = D_84186EDC;
}

extern u16 sDemoLogoBaseX, D_84186EE4;

/* Sets default screen origin (30, 23) for widget 26 (demo-mode Pokemon Stadium 2 logo). */
void BattleUi_InitDemoLogoLayout(unk_3ADCA0 *arg0) {
    arg0->unk_0A = sDemoLogoBaseX;
    arg0->unk_0C = D_84186EE4;
}

extern u16 sDemoMarqueeBaseX, D_84186EEC;

#ifndef VERSION_JP
/* Sets default screen origin (160, 200) for widget 27 (demo-mode no-controller scrolling marquee). */
void BattleUi_InitDemoMarqueeLayout(unk_3ADCA0 *arg0) {
    arg0->unk_0A = sDemoMarqueeBaseX;
    arg0->unk_0C = D_84186EEC;
}
#endif

/* Dispatches default selection-mode layout initialization for widget kinds 0-22 and 25-28; arg1 shifts CHECK button slot when CANCEL is hidden. */
void BattleUi_InitWidgetLayout(unk_3ADCA0 *arg0, s32 arg1) {
    switch (arg0->unk_00) {
    case 0: BattleUi_InitNameplateLayout(arg0); break;
    case 1: BattleUi_InitHpBoxLayout(arg0); break;
    case 2: BattleUi_InitPortraitLayout(arg0); break;
    case 3: BattleUi_InitPokeBallRowLayout(arg0); break;
    case 4: BattleUi_InitCommandButtonLayout(arg0, 0); break;
    case 5: BattleUi_InitCommandButtonLayout(arg0, 1); break;
    case 6: BattleUi_InitCommandButtonLayout(arg0, 2); break;
    case 7: BattleUi_InitCommandButtonLayout(arg0, arg0->unk_01); break;
    case 8: BattleUi_InitCommandButtonLayout(arg0, arg0->unk_01 ? 2 : (arg1 ? 0 : 1)); break;
    case 9: BattleUi_InitMoveMenuLayout(arg0); break;
    case 10: BattleUi_InitMoveDetailLayout(arg0); break;
    case 11: BattleUi_InitSmallRosterLayout(arg0); break;
    case 12: BattleUi_InitFullRosterLayout(arg0); break;
    case 13: BattleUi_InitMonDetailLayout(arg0); break;
    case 14:
    case 15:
        BattleUi_InitDialogLayout(arg0);
        break;
    case 16:
    case 17:
        BattleUi_InitMessageBoxLayout(arg0);
        break;
    case 19: BattleUi_InitMoveHintLayout(arg0); break;
    case 20: BattleUi_InitRosterHintLayout(arg0); break;
    case 21: BattleUi_InitMatchTimerLayout(arg0); break;
    case 22: BattleUi_InitTurnTimerLayout(arg0); break;
    case 18: BattleUi_InitTrainerPortraitLayout(arg0); break;
    case US_JP(28, 27): BattleUi_InitAuxBackdropLayout(arg0); break;
    case 25: BattleUi_InitReplayBadgeLayout(arg0); break;
    case 26: BattleUi_InitDemoLogoLayout(arg0); break;
#ifndef VERSION_JP
    case 27: BattleUi_InitDemoMarqueeLayout(arg0); break;
#endif
    }
}

/* Sets battle-phase top-edge screen rect (23/230, 17, 69x48) for widget 1 (active Pokemon HP box during combat). */
void BattleUi_InitBattleHpBoxLayout(unk_3ADCA0 *arg0) {
    u8 index = arg0->unk_01;
    arg0->unk_0A = sSideBoxBaseX[index];
    arg0->unk_0C = sNameplateBaseY[0];
    arg0->unk_0E = D_84186BB4;
    arg0->unk_10 = D_84186BC8;
}

/* Resets widget geometry to battle-phase layout (cmd 2): top-edge HP box for widget 1 and bottom box for widgets 16/17. */
void BattleUi_InitBattlePhaseLayout(unk_3ADCA0 *arg0) {
    switch (arg0->unk_00) {
        case 1:
            BattleUi_InitBattleHpBoxLayout(arg0);
            break;
        case 0x10:
        case 0x11:
            BattleUi_InitMessageBoxLayout(arg0);
            break;
        case 0x12:
            return;
        default:
            return;
    }
}

/* Copies an RGB triple into widget fields unk_22..unk_24 and sets alpha (unk_25) to 0xFF. */
void BattleUi_SetWidgetColor(unk_3ADCA0 *arg0, u8 *arg1) {
    arg0->unk_22 = arg1[0];
    arg0->unk_23 = arg1[1];
    arg0->unk_24 = arg1[2];
    arg0->unk_25 = 0xFF;
}

/* Applies the player port, command button, neutral white, or turn-timer threshold RGB palette to a HUD widget. */
void BattleUi_UpdateElementColor(unk_3ADCA0 *element, s32 palette_index) {
    switch (element->unk_00) {
    case 0:
        BattleUi_SetWidgetColor(element, sNameplatePortRgbTable + BattleHud_GetSideControllerPort(element->unk_01, element->unk_02[0]) * 3);
        break;
    case 1:
    case 2:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case US_JP(28, 27):
        BattleUi_SetWidgetColor(element, sPanelPortRgbTable + BattleHud_GetSideControllerPort(element->unk_01, element->unk_02[0]) * 3);
        break;
    case 16:
    case 17:
        BattleUi_SetWidgetColor(element, sPanelPortRgbTable + element->unk_02[0] * 3);
        break;
    case 4:
        BattleUi_SetWidgetColor(element, sAButtonHighlightRgb);
        break;
    case 5:
        BattleUi_SetWidgetColor(element, D_84186F6C);
        break;
    case 6:
        BattleUi_SetWidgetColor(element, D_84186F78);
        break;
    case 7:
    case 8:
        BattleUi_SetWidgetColor(element, D_84186F74);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
    case 26:
        BattleUi_SetWidgetColor(element, sBattleUiWhiteRgb);
        break;
    case 22:
        BattleUi_SetWidgetColor(element, sTurnTimerStateRgbTable + palette_index * 3);
        break;
    }
}

/* Configures widget animation countdown unk_09 and animation command unk_02[1] (10-13) with optional start delay arg1. */
void BattleUi_StartWidgetAnim(unk_3ADCA0 *arg0, s32 arg1, u8 arg2) {
    switch (arg0->unk_00) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 18: case 19:
            arg0->unk_09 = sHudSlideFadeAnimFrames + arg1 - arg0->unk_09;
            break;
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 20:
            arg0->unk_09 = sHudPanelOpenAnimFrames + arg1 - arg0->unk_09 + 1;
            if (arg2 == 10) {
                if (sHudPanelOpenAnimFrames < arg0->unk_09) {
                    arg0->unk_09 = sHudPanelOpenAnimFrames;
                }
            } else if (sHudPanelCloseAnimFrames < arg0->unk_09) {
                arg0->unk_09 = sHudPanelCloseAnimFrames;
            }
            break;
        case 23:
            arg0->unk_09 = sScreenWipeAnimFrames + arg1;
            break;
        case 24:
            arg0->unk_09 = 32;
            break;
        default:
            arg0->unk_09 = sHudSlideFadeAnimFrames + arg1;
            break;
    }
    arg0->unk_02[1] = arg2;
}

/* Shifts slideable widgets (0-8, 16-18) by +-100px horizontally or +-30px vertically for offscreen staging (cmd 15) or return (cmd 14). */
void BattleUi_OffsetWidgetOffscreen(unk_3ADCA0 *arg0, u8 arg1) {
    s32 var0;
    s32 var1;

    var0 = (arg1 == 0xF) ? 1 : -1;
    var1 = (arg0->unk_01 != 0) ? 1 : -1;
    switch (arg0->unk_00) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 16:
    case 17:
    case 18:
        arg0->unk_0A += sHudHorizontalSlideDist * var0 * var1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        arg0->unk_0C += sHudVerticalSlideDist * var0 * var1;
        break;
    }
}

/* Executes widget control command 1-17 (init layout, battle layout, recolor, set/clear flags, set side/value/subIndex, stop/start anim, offset, shake, flash). */
void BattleUi_ApplyWidgetCommand(unk_3ADCA0 *arg0, u8 arg1, u32 arg2) {
  if (arg0 == NULL) return;
  switch (arg1) {
  case 1:
    BattleUi_InitWidgetLayout(arg0, arg2);
    break;
  case 2:
    BattleUi_InitBattlePhaseLayout(arg0);
    break;
  case 3:
    BattleUi_UpdateElementColor(arg0, arg2);
    break;
  case 4:
    arg0->unk_08 |= arg2;
    break;
  case 5:
    arg0->unk_08 &= ~arg2;
    break;
  case 6:
    arg0->unk_01 = arg2;
    break;
  case 7:
    arg0->unk_04 = arg2;
    break;
  case 8:
    arg0->unk_02[0] = arg2;
    break;
  case 9:
    arg0->unk_09 = 0;
    arg0->unk_02[1] = 0;
    break;
  case 10:
  case 13:
    BattleUi_StartWidgetAnim(arg0, arg2, arg1);
    arg0->unk_08 &= 0xFFF7;
    break;
  case 11:
  case 12:
    BattleUi_StartWidgetAnim(arg0, arg2, arg1);
    arg0->unk_08 |= 8;
    break;
  case 14:
    BattleUi_OffsetWidgetOffscreen(arg0, arg1);
    break;
  case 15:
    BattleUi_OffsetWidgetOffscreen(arg0, arg1);
    break;
  case 16:
    arg0->unk_02[1] = arg1;
    if (arg2 >= 8) arg0->unk_09 = 7;
    else arg0->unk_09 = arg2;
    break;
  case 17:
    arg0->unk_02[1] = arg1;
    arg0->unk_09 = sHpBoxFlashAnimFrames;
    break;
  default:
    break;
  }
}

/* Public HUD command dispatcher: resolves widget (arg0, arg1, arg2) via BattleUi_GetWidget and applies command arg3 with parameter arg4. */
void BattleHud_SendWidgetCommand(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    BattleUi_ApplyWidgetCommand(BattleUi_GetWidget(arg0, arg1, arg2), arg3, arg4);
}

/* Interpolates widget alpha (unk_25) across an animation duration and toggles content-hidden flag bit 1 at threshold arg2. */
void BattleUi_StepWidgetAlpha(unk_3ADCA0 *arg0, u8 arg1, s16 arg2) {
    if (arg2 > 0) {
        arg0->unk_25 = ((arg1 - arg0->unk_09) * 0xFF + 0xFF) / arg1;
        if (arg2 == arg0->unk_09) arg0->unk_08 &= ~2;
    } else if (arg2 < 0) {
        arg0->unk_25 = (arg0->unk_09 * 0xFF) / arg1;
        if (arg0->unk_09 == -arg2) arg0->unk_08 |= 2;
    } else arg0->unk_08 &= ~2;
}

/* Advances horizontal slide animation (eased via sHorizSlideEaseSteps or linear) and alpha fade for side-sliding widgets (0-3, 18). */
void BattleUi_StepHorizontalSlide(unk_3ADCA0 *arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4)
{
    s32 direction;
    s32 sign;
    s32 value;

    value = arg0->unk_01;
    direction = value ? -1 : 1;
    if (arg1 > 0) {
        sign = 1;
    } else {
        sign = -1;
    }
    value = arg3;
    if (value >= arg0->unk_09) {
        arg0->unk_08 &= ~1;
        if (arg2 < 0) {
            arg0->unk_0A += sign * direction * sHorizSlideEaseStepsBase1[arg0->unk_09];
        } else if (arg2 > 0) {
            arg0->unk_0A += sign * direction * sHorizSlideEaseSteps[value + arg0->unk_09 * -1];
        } else {
            arg0->unk_0A += arg1 * direction / value;
        }
        BattleUi_StepWidgetAlpha(arg0, arg3, arg4);
    }
}

/* mkdraft:BattleUi_StepVerticalSlide begin */

/* Advances vertical slide animation (eased via sVertSlideEaseSteps or linear) and alpha fade for command pill widgets (4-8). */
void BattleUi_StepVerticalSlide(unk_3ADCA0 *arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4)
{
    s32 direction;
    s32 sign;
    s32 value;

    value = arg0->unk_01;
    direction = value ? -1 : 1;
    if (arg1 > 0) {
        sign = 1;
    } else {
        sign = -1;
    }
    value = arg3;
    if (value >= arg0->unk_09) {
        arg0->unk_08 &= ~1;
        if (arg2 < 0) {
            arg0->unk_0C += sign * direction * sVertSlideEaseStepsBase1[arg0->unk_09];
        } else if (arg2 > 0) {
            arg0->unk_0C += sign * direction * sVertSlideEaseSteps[value + arg0->unk_09 * -1];
        } else {
            arg0->unk_0C += arg1 * direction / value;
        }
        BattleUi_StepWidgetAlpha(arg0, arg3, arg4);
    }
}
/* mkdraft:BattleUi_StepVerticalSlide end */

/* Animates widget 9's four move pill offsets spreading open or collapsing via ease tables sMoveMenuSpreadEaseY and sMoveMenuSpreadEaseX. */
void BattleUi_StepMoveMenuSpread(unk_3ADCA0 *arg0, s16 arg1, u8 arg2, s16 arg3) {
    u8 index;
    if (arg2 < arg0->unk_09) return;
    index = (arg1 > 0) ? (arg2 - arg0->unk_09) : (arg0->unk_09 - 1);
    arg0->unk_12 = sMoveMenuPillOffsetX + sMoveMenuSpreadEaseX[index];
    arg0->unk_18 = ((s16 *)&D_84186C3C)[1] + sMoveMenuSpreadEaseY[index];
    arg0->unk_1A = ((s16 *)&sMoveMenuPillOffsetX)[2] - sMoveMenuSpreadEaseX[index];
    arg0->unk_20 = ((s16 *)&D_84186C3C)[3] - sMoveMenuSpreadEaseY[index];
    arg0->unk_08 &= 0xFFFE;
    BattleUi_StepWidgetAlpha(arg0, arg2, arg3);
}

/* mkdraft:BattleUi_StepPanelZoom begin */

/* Animates windowed panels (widgets 10-17) zooming open or closed by scaling width and height about their center. */
void BattleUi_StepPanelZoom(unk_3ADCA0 *arg0, s16 arg1, u8 arg2, u8 arg3, s32 arg4) {
    if (arg3 >= arg0->unk_09) {
        s16 divisor = 30;
        s16 x_step;
        s16 y_step;
        u8 step_count;

        BattleUi_InitWidgetLayout(arg0, 0);
        x_step = *(s16 *)&arg0->unk_0E / divisor;
        y_step = *(s16 *)&arg0->unk_10 / divisor;
        if (arg2 < arg0->unk_09) {
            if (arg1 > 0) {
                step_count = arg0->unk_09 - arg2;
            } else {
                step_count = arg3 - arg0->unk_09 + 1;
            }
            arg0->unk_0A += x_step * step_count;
            arg0->unk_0C += y_step * step_count;
            *(s16 *)&arg0->unk_0E -= x_step * step_count * 2;
            *(s16 *)&arg0->unk_10 -= y_step * step_count * 2;
        }
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, arg3, arg4);
    }
}
/* mkdraft:BattleUi_StepPanelZoom end */

// Sets the rectangle of the record at arg0 (x, y, width, height as s16 at 0xA, 0xC, 0xE and
// 0x10) from the width and height that Texture_GetWidth and Texture_GetHeight read from entry 0 of
// resource 343 (ResourceManager_GetTexture), shifted by a step taken from byte 9 (counted from 1 when
// arg1 > 0, back from sScreenWipeAnimFrames otherwise). The shift count is step + 30, which sllv takes
// modulo 32, so a step of 2 or more scales by 2^(step - 2). The width is multiplied by arg2
// (BattleUi_StepWipeClose and BattleUi_StepWipeOpen pass 1.33f) and the rectangle is centered on the 320x240
// screen.
void BattleUi_StepIrisWipe(unk_3ADCA0 *arg0, s16 arg1, f32 arg2) {
    u8 step;
    u16 *image;
    u16 width;
    s32 height;
    s32 scaledWidth;

    if (arg1 > 0) {
        step = arg0->unk_09 - 1;
    } else {
        step = sScreenWipeAnimFrames - arg0->unk_09;
    }
    image = ResourceManager_GetTexture(343, 0);
    width = Texture_GetWidth(image);
    height = Texture_GetHeight(image);
    if (step > 0) {
        scaledWidth = width << (step + 30);
    } else {
        scaledWidth = 0;
    }
    *(s16 *)&arg0->unk_0E = (f32)scaledWidth * arg2;
    if (step > 0) {
        *(s16 *)&arg0->unk_10 = (u16)height << (step + 30);
    } else {
        *(s16 *)&arg0->unk_10 = 0;
    }
    arg0->unk_25 = 0xFF;
    arg0->unk_22 = 0;
    arg0->unk_23 = 0;
    arg0->unk_24 = 0;
    arg0->unk_08 &= ~3;
    arg0->unk_0A = (320 - *(s16 *)&arg0->unk_0E) / 2;
    arg0->unk_0C = (240 - *(s16 *)&arg0->unk_10) / 2;
}

/* Advances mode-1 horizontal curtain wipe aperture X and width across 7 frames. */
void BattleUi_StepHorizontalWipe(unk_3ADCA0 *arg0, s16 arg1) {
    s32 var_v0;

    if (arg1 > 0) {
        var_v0 = sScreenWipeAnimFrames - arg0->unk_09;
    } else {
        var_v0 = arg0->unk_09 - 1;
    }
    arg0->unk_0A = (s16) ((var_v0 * 0xC5) / 6 - 0x25);
    arg0->unk_0C = 0;
    *(s16 *)&arg0->unk_0E = (s16) (0x140 - (arg0->unk_0A << 1));
    *(s16 *)&arg0->unk_10 = 0xF0;
    arg0->unk_22 = 0;
    arg0->unk_23 = 0;
    arg0->unk_24 = 0;
    arg0->unk_25 = 0xFF;
    arg0->unk_08 = arg0->unk_08 & 0xFFFC;
}

/* Advances mode-2 vertical curtain wipe aperture Y and height across 7 frames. */
void BattleUi_StepVerticalWipe(unk_3ADCA0 *arg0, s16 arg1) {
    s32 var_v0;

    if (arg1 > 0) {
        var_v0 = sScreenWipeAnimFrames - arg0->unk_09;
    } else {
        var_v0 = arg0->unk_09 - 1;
    }
    arg0->unk_0C = (s16) ((var_v0 * 0xB8) / 6 - 0x1E);
    arg0->unk_0A = 0;
    *(s16 *)&arg0->unk_0E = 0x140;
    *(s16 *)&arg0->unk_10 = (s16) (0xF0 - (arg0->unk_0C << 1));
    arg0->unk_22 = 0;
    arg0->unk_23 = 0;
    arg0->unk_24 = 0;
    arg0->unk_25 = 0xFF;
    arg0->unk_08 = arg0->unk_08 & 0xFFFC;
}

/* Advances widget 23 screen wipe closing animation (cmd 10) for iris (0), horizontal (1), or vertical (2) mode. */
void BattleUi_StepWipeClose(unk_3ADCA0 *arg0) {
    s32 temp_v0;

    if (sScreenWipeAnimFrames >= arg0->unk_09) {
        temp_v0 = arg0->unk_04;
        switch (temp_v0) {
        case 0:
            BattleUi_StepIrisWipe(arg0, 1, 1.33f);
            return;
        case 1:
            BattleUi_StepHorizontalWipe(arg0, 1);
            return;
        case 2:
            BattleUi_StepVerticalWipe(arg0, 1);
            break;
        }
    }
}

/* Advances widget 23 screen wipe opening animation (cmd 11) for iris (0), horizontal (1), or vertical (2) mode. */
void BattleUi_StepWipeOpen(unk_3ADCA0 *arg0) {
    s32 temp_v0;

    if (sScreenWipeAnimFrames >= arg0->unk_09) {
        temp_v0 = arg0->unk_04;
        switch (temp_v0) {
        case 0:
            BattleUi_StepIrisWipe(arg0, -1, 1.33f);
            return;
        case 1:
            BattleUi_StepHorizontalWipe(arg0, -1);
            return;
        case 2:
            BattleUi_StepVerticalWipe(arg0, -1);
            break;
        }
    }
}

/* mkdraft:BattleUi_StepEndBannerReveal begin */

// Sets the element's x and y (0xA and 0xC) from sEndBannerBaseX and D_84186ED4, fills the four s16
// values at 0x12, 0x16, 0x1A and 0x1E, then clears bit 0 of the flags byte at 8. BattleUi_StepShowAnimation
// calls this for state 24.
//
// The four values come from the s16 table at sEndBannerRevealRamp, which the function copies onto the
// stack first. The lookup value is the step byte at offset 9 plus 0 (first pass) or 6 (second
// pass): 22..31 and 19..28 select entry value - 22 and value - 19, values at or above 32 and 29
// select entry 10, and values below 22 and 19 select entry 0. The copy holds ten entries (entry
// 0 is 0, entries 1..9 rise from 0x3C to 0x13D), and the fields are written in the order 0x1E,
// 0x1A, 0x16, 0x12: the loop's offset starts at 12 and drops by 8 while the index rises by 6,
// so the second pass writes the lower pair.
//!bug: the clamp value 10 is one s16 past the ten copied entries, so those writes read the
// stack word above the copy instead of entry 10 of sEndBannerRevealRamp (which is 0 in the retail data).

/* Positions widget 24 at (52, 140), populates 4 ramp offsets from sEndBannerRevealRamp, and unhides the END BATTLE banner. */
void BattleUi_StepEndBannerReveal(unk_3ADCA0 *arg0) {
    union SavedTable {
        s32 words[5];
        s16 entries[10];
    };
    s32 offset;
    s32 index;
    union SavedTable saved_table = *(union SavedTable *)&sEndBannerRevealRamp;
    s32 value;
    s32 entry;

    arg0->unk_0A = sEndBannerBaseX;
    arg0->unk_0C = D_84186ED4;
    for (offset = 12, index = 0; index != 12; index += 6, offset -= 8) {
        value = arg0->unk_09 + index;
        if (value >= 32) {
            entry = 10;
        } else if (value >= 22) {
            entry = value - 22;
        } else {
            entry = 0;
        }
        *(s16 *)((u8 *)arg0 + offset + 0x12) = saved_table.entries[entry];
        value = arg0->unk_09 + index;
        if (value >= 29) {
            entry = 10;
        } else if (value >= 19) {
            entry = value - 19;
        } else {
            entry = 0;
        }
        *(s16 *)((u8 *)arg0 + offset + 0xE) = saved_table.entries[entry];
    }

    arg0->unk_08 &= ~1;
}
/* mkdraft:BattleUi_StepEndBannerReveal end */

/* mkdraft:BattleUi_StepShowAnimation begin */

/* Dispatches one frame of the show/open animation (cmd 10) across widgets 0-24. */
void BattleUi_StepShowAnimation(unk_3ADCA0 *arg0) {
    switch (arg0->unk_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        BattleUi_StepHorizontalSlide(arg0, sHudHorizontalSlideDist, -1, sHudSlideFadeAnimFrames, 0);
        break;
    case 18:
        BattleUi_StepHorizontalSlide(arg0, sHudHorizontalSlideDist, 0, sHudSlideFadeAnimFrames, 1);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        BattleUi_StepVerticalSlide(arg0, sHudVerticalSlideDist, 0, sHudSlideFadeAnimFrames, 1);
        break;
    case 9:
        BattleUi_StepMoveMenuSpread(arg0, 1, sHudSlideFadeAnimFrames, (s16)sHudSlideFadeAnimFrames);
        break;
    case 10:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        BattleUi_StepPanelZoom(arg0, 1, sHudPanelOpenAnimFrames - sHudPanelCloseAnimFrames, sHudPanelOpenAnimFrames, sHudPanelOpenAnimFrames - sHudPanelCloseAnimFrames);
        break;
    case 11:
    case 12:
        BattleUi_StepPanelZoom(arg0, 1, sHudPanelOpenAnimFrames - sHudPanelCloseAnimFrames, sHudPanelOpenAnimFrames, sHudPanelOpenAnimFrames);
        break;
    case 19:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudSlideFadeAnimFrames, 1);
        break;
    case 21:
    case 22:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudSlideFadeAnimFrames, (s16)sHudSlideFadeAnimFrames);
        break;
    case 20:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudPanelOpenAnimFrames, 1);
        break;
    case 23:
        BattleUi_StepWipeClose(arg0);
        break;
    case 24:
        BattleUi_StepEndBannerReveal(arg0);
        break;
    }
}
/* mkdraft:BattleUi_StepShowAnimation end */

/* Dispatches one frame of the hide/close animation (cmd 11) across widgets 0-23. */
void BattleUi_StepHideAnimation(unk_3ADCA0 *arg0) {
    switch (arg0->unk_00) {
    case 0:
    case 1:
    case 2:
    case 3:
        BattleUi_StepHorizontalSlide(arg0, -sHudHorizontalSlideDist, 1, sHudSlideFadeAnimFrames, 0);
        break;
    case 18:
        BattleUi_StepHorizontalSlide(arg0, -sHudHorizontalSlideDist, 0, sHudSlideFadeAnimFrames, -1);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        BattleUi_StepVerticalSlide(arg0, -sHudVerticalSlideDist, 0, sHudSlideFadeAnimFrames, -sHudSlideFadeAnimFrames);
        break;
    case 9:
        BattleUi_StepMoveMenuSpread(arg0, -1, sHudSlideFadeAnimFrames, -sHudSlideFadeAnimFrames);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        BattleUi_StepPanelZoom(arg0, -1, 0, sHudPanelCloseAnimFrames, -sHudPanelCloseAnimFrames);
        break;
    case 19:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudSlideFadeAnimFrames, -sHudSlideFadeAnimFrames);
        break;
    case 21:
    case 22:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudSlideFadeAnimFrames, -1);
        break;
    case 20:
        arg0->unk_08 &= ~1;
        BattleUi_StepWidgetAlpha(arg0, sHudPanelCloseAnimFrames, -sHudPanelCloseAnimFrames);
        break;
    case 23:
        BattleUi_StepWipeOpen(arg0);
        break;
    }
}

/* Advances command buttons 4-8 sliding inward while fading out when entering a submenu (cmd 12). */
void BattleUi_StepSubMenuOutAnimation(unk_3ADCA0 *arg0) {
    switch (arg0->unk_00) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        BattleUi_StepVerticalSlide(arg0, sHudVerticalSlideDist, 0, sHudSlideFadeAnimFrames, -sHudSlideFadeAnimFrames);
        break;
    }
}

/* Advances command buttons 4-8 sliding back into place while fading in when returning to the root menu (cmd 13). */
void BattleUi_StepSubMenuInAnimation(unk_3ADCA0 *arg0) {
    switch (arg0->unk_00) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        BattleUi_StepVerticalSlide(arg0, -(s16)sHudVerticalSlideDist, 0, sHudSlideFadeAnimFrames, 1);
    }
}

/* Applies a decaying alternating horizontal shake offset to widget 1 (active HP box) on taking damage (cmd 16). */
void BattleUi_StepHpBoxShake(unk_3ADCA0 *arg0) {
    u8 value = arg0->unk_09;
    if (arg0->unk_00 == 1) {
        BattleUi_InitBattlePhaseLayout(arg0);
        if (value >= 2) {
            arg0->unk_0A += value * (((value & 1) << 1) - 1);
        }
    }
}

/* Alternates widget 1 (active HP box) color between white (sBattleUiWhiteRgb) and the side's port color every 4 frames (cmd 17). */
void BattleUi_StepHpBoxFlash(unk_3ADCA0 *arg0) {
    s32 temp_v1;

    temp_v1 = BattleHud_GetSideControllerPort(arg0->unk_01, arg0->unk_02[0]) & 0xFF;
    if (arg0->unk_00 == 1) {
        if (((s32) arg0->unk_09 / 4) & 1) {
            BattleUi_SetWidgetColor(arg0, sBattleUiWhiteRgb);
            return;
        }
        BattleUi_SetWidgetColor(arg0, (temp_v1 * 3) + sPanelPortRgbTable);
    }
}

/* Steps one widget's active animation timer (cmds 10-13, 16-17), blocks side uiReady while flag 4 is set, and hides on completion when flag 8 is set. */
void BattleUi_UpdateWidget(void *arg0) {
    u8 *state = arg0;

    if (state[9] == 0) {
        return;
    }
    switch (state[3]) {
        case 10:
            BattleUi_StepShowAnimation(state);
            break;
        case 11:
            BattleUi_StepHideAnimation(state);
            break;
        case 12:
            BattleUi_StepSubMenuOutAnimation(state);
            break;
        case 13:
            BattleUi_StepSubMenuInAnimation(state);
            break;
        case 16:
            BattleUi_StepHpBoxShake(state);
            break;
        case 17:
            BattleUi_StepHpBoxFlash(state);
            break;
    }
    if (state[8] & 4) {
        BattleSelection_SetSideUiReady(state[1], 0);
    }
    if (--state[9] == 0) {
        state[3] = 0;
        if (state[8] & 8) {
            state[8] |= 1;
            state[8] &= ~8;
        }
    }
}

/* Resets both sides' uiReady flags to 1 and steps all 52 HUD widgets in sBattleHudWidgets..sBattleHudOpaDecalDL each frame. */
void BattleHud_UpdateAllWidgets(void) {
    u8 *p;
    u8 *end;
    u8 *next;
    BattleSelection_SetSideUiReady(0, 1);
    BattleSelection_SetSideUiReady(1, 1);
    p = sBattleHudWidgets; end = sBattleHudOpaDecalDL;
    do { BattleUi_UpdateWidget(p); next = p + 0x28; p = next; } while (p != end);
}

/* Initializes HUD font, loads text banks and texture archives, computes QUIT? layout, initializes and hides all 52 widgets, and enables the demo no-controller marquee if Controller 1 is unplugged. */
void BattleHud_Init(u8 arg0) {
    s32 offset;

    sBattleHudFontHandle = Font_Init(3, 0);
    BattleUi_LoadHudTextBanks(arg0);
    BattleUi_LoadHudTextures(arg0);
    BattleUi_ComputeQuitOptionLayout();
    // For each of the 52 entries at sBattleHudWidgets: BattleUi_InitWidgetLayout,
    // BattleUi_UpdateElementColor, then set bits 0 and 1 of unk_08.
    offset = 0;
    do {
        BattleUi_InitWidgetLayout(&sBattleHudWidgets[offset], 0);
        BattleUi_UpdateElementColor(&sBattleHudWidgets[offset], 0);
        offset++;
        sBattleHudWidgets[offset - 1].unk_08 |= 1;
        sBattleHudWidgets[offset - 1].unk_08 |= 2;
    } while (offset != US_JP(52, 51)); // sBattleHudOpaDecalDL ends the array
#ifndef VERSION_JP
    if (arg0 != 0 && func_800061EC() == 0) {
        sDemoMarqueeWrapWidth = Font_MeasureTextExtent(2, -1, Text_GetString(22, 0)) + 80;
        sBattleHudWidgets[48].unk_08 &= ~1;
        sBattleHudWidgets[48].unk_08 &= ~2;
    }
#endif
}

/* Frees active battle HUD texture archives (0x1E-0x24, 0x7A) and loads the END BATTLE banner archive 0x131. */
void BattleHud_SwapToEndBannerTextures(void) {
    func_8004C948(0x7A);
    func_8004C948(0x22);
    func_8004C948(0x1F);
    func_8004C948(0x21);
    func_8004C948(0x20);
    func_8004C948(0x23);
    func_8004C948(0x1E);
    func_8004C948(0x24);
    ResourceManager_LoadTextureFile(0x131);
}

/* Returns the co-op partner sub-index (unk_02[0]) stored on widget 13 (party detail card) for side arg0 via sMonDetailPartnerSlots. */
u8 BattleHud_GetDetailPartnerSlot(u8 arg0) {
    return sMonDetailPartnerSlots[arg0 * 40];
}

/* Returns the s32 value field (unk_04) of widget (arg0, arg1, arg2), used for QUIT? cursor, error ID, and timer readbacks. */
s32 BattleHud_GetWidgetValue(u8 arg0, u8 arg1, u8 arg2) {
    return *(s32 *)(BattleUi_GetWidget(arg0, arg1, arg2) + 4);
}

/* Returns 1 if any bit in mask arg3 is set on widget (arg0, arg1, arg2)'s flags byte (unk_08), else 0. */
s32 BattleHud_TestWidgetFlags(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 *value;
    value = BattleUi_GetWidget(arg0, arg1, arg2);
    return (value[8] & arg3) != 0;
}
